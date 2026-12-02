"""Replay Fortune 'n Luck through an instrumented Gamate machine."""
import ctypes as C
import hashlib
import os
from pathlib import Path
import subprocess
from zipfile import ZipFile

from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
WORK = ROOT / "build" / HERE.name
COLLECTION = Path(os.environ.get(
    "GAMATE_COLLECTION", r"E:\Emulation\ROMS\Bit Corporation - Gamate\No-Intro"))
ROM_SHA1 = "8719418a6b30c2cc9d013d35d1baacde86016da3"
BIOS_SHA1 = {"umc": "ea449dc607601f9a68d855ad6ab53800d2e99297",
             "bit": "4e9dfbfe916ca485530ef4221593ab68738e2217"}
PAD = dict(zip("UDLRABTS", (1, 2, 4, 8, 16, 32, 64, 128)))


def image_data(digest):
    for path in COLLECTION.glob("*.zip"):
        if not path.name.startswith(("[BIOS]", "Fortune ")):
            continue
        with ZipFile(path) as archive:
            for name in archive.namelist():
                if name.endswith(".bin"):
                    data = archive.read(name)
                    if hashlib.sha1(data).hexdigest() == digest:
                        return data
    raise FileNotFoundError(f"{digest} in {COLLECTION}")


def compile_probe():
    source = ROOT / "src"
    WORK.mkdir(parents=True, exist_ok=True)
    (WORK / "machine.c").write_bytes((source / "machine.c").read_bytes())
    code = (source / "cpu_ops.inc").read_text()
    fetch = "c->IR=read_bus(m,c->PC);"
    assert code.count(fetch) > 160
    (WORK / "cpu_ops.inc").write_text(code.replace(fetch, "instruction(m); " + fetch))
    cache = WORK / "zig-cache"
    subprocess.run(["zig", "cc", "-O2", "-shared", "-I", str(WORK), "-I", str(source),
                    str(HERE / "probe.c"), str(source / "psg.c"), "-o", str(WORK / "probe.dll")],
                   check=True, env=dict(os.environ, ZIG_LOCAL_CACHE_DIR=str(cache / "local"),
                                        ZIG_GLOBAL_CACHE_DIR=str(cache / "global")))


class Probe:
    def __init__(self, linked=False, bios="umc"):
        self.linked = linked
        self.rom = image_data(ROM_SHA1)
        self.bios = image_data(BIOS_SHA1[bios])
        self.dll = C.CDLL(str(WORK / "probe.dll"))
        for name in ("screen", "ram"):
            getattr(self.dll, name).restype = C.c_void_p
        self.dll.boot(self.rom, self.bios)

    def run(self, frames, keys="", other=""):
        self.dll.run(frames, sum(PAD[k] for k in keys), sum(PAD[k] for k in other), self.linked)

    def tap(self, keys, wait=30, other=""):
        self.run(5, keys, other)
        self.run(wait)

    def snap(self):
        state = C.create_string_buffer(self.dll.state_size())
        self.dll.snapshot(state, 0)
        return state.raw

    def load(self, state):
        self.dll.snapshot(state, 1)

    def memory(self, side=0):
        return C.string_at(self.dll.ram(side), 1024)

    def poke(self, address, value, side=0):
        C.c_uint8.from_address(self.dll.ram(side) + address).value = value

    def screen(self, side=0):
        pixels = C.string_at(self.dll.screen(side), 160 * 150)
        return Image.frombytes("L", (160, 150), pixels).point(lambda i: 255 - 85 * min(i, 3))

    def trace(self, path=None, lo=0x6000, hi=0xdfff):
        self.dll.start_trace(os.fsencode(path) if path else None, lo, hi)


def sheet(path, shots, columns=4):
    rows = (len(shots) + columns - 1) // columns
    image = Image.new("RGB", (columns * 326, rows * 324), "#d8d8d8")
    draw = ImageDraw.Draw(image)
    for index, (label, screen) in enumerate(shots):
        x, y = index % columns * 326, index // columns * 324
        draw.text((x + 4, y + 3), label, fill="#000000")
        image.paste(screen.resize((320, 300), Image.Resampling.NEAREST), (x + 3, y + 20))
    image.save(path)


if __name__ == "__main__":
    compile_probe()
