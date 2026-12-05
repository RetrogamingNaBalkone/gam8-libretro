"""Reproduce the atlas sheets with a local UMC BIOS, Zig and Pillow."""
import argparse
import ctypes
import os
from pathlib import Path
import shutil
import subprocess
import sys
from uuid import uuid4

from PIL import Image, ImageDraw

from decode import BONUS_STAGES, ROOMS, load_rom


HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
UMC_BIOS = "ea449dc607601f9a68d855ad6ab53800d2e99297"
DOWN, A, START = 2, 16, 64


def build_probe(work):
    source = ROOT / "src"
    fetch = "c->IR=read_bus(m,c->PC);"
    cpu = (source / "cpu_ops.inc").read_text(encoding="utf-8")
    assert cpu.count(fetch) > 160
    (work / "cpu_ops.inc").write_text(cpu.replace(fetch, "instruction(m); " + fetch),
                                      encoding="utf-8")
    (work / "machine.c").write_bytes((source / "machine.c").read_bytes())
    library = work / "capture.dll"
    env = dict(os.environ, ZIG_LOCAL_CACHE_DIR=str(work / "zig-local"),
               ZIG_GLOBAL_CACHE_DIR=str(work / "zig-global"))
    subprocess.run(["zig", "cc", "-O2", "-shared", "-I", str(work), "-I", str(source),
                    str(HERE / "capture.c"), str(source / "psg.c"), "-o", str(library)],
                   env=env, check=True)
    return library


def tap(probe, key, held, delay):
    probe.run(held, key)
    probe.run(delay, 0)


def start_game(probe, rom, bios, bonus=False):
    probe.boot(rom, bios)
    probe.run(2600, 0)
    tap(probe, START, 5, 950)
    tap(probe, START, 5, 400)
    tap(probe, DOWN, 50, 20)
    tap(probe, START, 50, 20)
    tap(probe, DOWN, 7, 70)
    if bonus:
        probe.enter_bonus()
    probe.run(70, START)


def frame(pointer):
    if not pointer:
        raise RuntimeError("The cartridge did not reach the LCD capture point")
    data = ctypes.string_at(pointer, 160 * 150)
    return Image.frombytes("L", (160, 150), data).point(lambda i: 255 - 85 * min(i, 3))


def generate(probe, rom, bios, out):
    for symbol in ("lcd", "room_screen", "bonus_screen"):
        getattr(probe, symbol).restype = ctypes.c_void_p
    start_game(probe, rom, bios)
    for _ in range(10):
        probe.run(600, 0)
        tap(probe, A, 5, 20)
        if probe.scene() == 0x26:
            break
    else:
        raise RuntimeError("The normal Start sequence did not reach the campaign")
    probe.run(160, DOWN)
    probe.run(150, 0)
    atlas = Image.new("L", (9 * 166, 10 * 124), 235)
    labels = ImageDraw.Draw(atlas)
    for room in range(len(ROOMS) + 1):
        shot = frame(probe.room_screen(room)).crop((0, 0, 160, 103))
        x, y = room % 9 * 166, room // 9 * 124
        labels.text((x + 3, y + 1), f"{room:02X}", fill=0)
        atlas.paste(shot, (x + 3, y + 17))
    atlas.save(out / "atlas.png")

    start_game(probe, rom, bios, bonus=True)
    probe.run(550, 0)
    title = frame(probe.lcd())
    tap(probe, START, 60, 1000)
    bonus = Image.new("L", (8 * 166, 7 * 174), 235)
    labels = ImageDraw.Draw(bonus)
    for stage, (start, end) in enumerate(zip(BONUS_STAGES, BONUS_STAGES[1:])):
        for room in range(start, end):
            shot = frame(probe.bonus_screen(room, stage))
            index = room - start
            x, y = index % 8 * 166, (2 * stage + index // 8) * 174
            labels.text((x + 3, y + 1), f"Stage {stage + 1}  |  {room:02X}", fill=0)
            bonus.paste(shot, (x + 3, y + 17))
    bonus.save(out / "bonus-atlas.png")
    title.save(out / "bonus-title.png")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("bios", type=Path)
    parser.add_argument("--out", type=Path, default=HERE)
    args = parser.parse_args()
    rom, bios = load_rom(args.rom), load_rom(args.bios, UMC_BIOS)
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    args.out.mkdir(parents=True, exist_ok=True)
    work = build / f"one-million-whys-capture-{uuid4().hex}"
    work.mkdir()
    try:
        probe = ctypes.CDLL(str(build_probe(work)))
        try:
            generate(probe, rom, bios, args.out)
        finally:
            kernel = ctypes.WinDLL("kernel32", use_last_error=True)
            kernel.FreeLibrary.argtypes = [ctypes.c_void_p]
            kernel.FreeLibrary(probe._handle)
    except (Exception, KeyboardInterrupt) as error:
        print(f"Capture stopped: {error or type(error).__name__}", file=sys.stderr)
        raise
    finally:
        shutil.rmtree(work)


if __name__ == "__main__":
    main()
