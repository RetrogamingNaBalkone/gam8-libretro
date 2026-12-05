"""Build and package all supported Gam8 release targets."""

import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
from uuid import uuid4
import zipfile


ROOT = Path(__file__).resolve().parents[1]
DESKTOP_TARGETS = (
    ("windows-x86", "x86-windows-gnu", "dll"),
    ("windows-x64", "x86_64-windows-gnu", "dll"),
    ("linux-x86", "x86-linux-gnu.2.17", "so"),
    ("linux-x64", "x86_64-linux-gnu.2.17", "so"),
    ("linux-armv6", "arm-linux-gnueabihf.2.17", "so"),
    ("linux-armv7", "arm-linux-gnueabihf.2.17", "so"),
    ("linux-arm64", "aarch64-linux-gnu.2.17", "so"),
)
# Hard-float ARM baselines. ARMv6 + VFPv2 covers the oldest boards (ARM1176,
# Raspberry Pi 1/Zero). ARMv7 is the Debian armhf baseline: ARMv7-A, Thumb-2
# and VFPv3-D16 without NEON or hardware divide, so it also runs on Cortex-A9.
CPU_FLAGS = {
    "linux-armv6": "-mcpu=arm1176jzf_s",
    "linux-armv7": "-mcpu=generic+v7a+vfp3d16-neon-d32",
}
ANDROID_ABIS = ("armeabi-v7a", "arm64-v8a", "x86", "x86_64")
CORE_NAMES = ("gam8", "gam82p")
LICENSE_FILES = ("LICENSE", "NOTICE", "third_party/MAME-BSD.txt")
LICENSE_BUNDLE = Path("licenses/gam8/COPYING.txt")
RK3326_PACKAGE = "rk3326-arkos"
RK3326_ARCHES = (("aarch64", "linux-arm64"), ("armhf", "linux-armv7"))
ROCKNIX_PACKAGE = "rocknix"
ROCKNIX_ARCHES = (("aarch64", "linux-arm64"), ("x86_64", "linux-x64"))
MUOS_PACKAGE = "muos"
MUOS_ARCHES = (("aarch64", "linux-arm64"),)
MUOS_ARCHIVE = "Gam8.muxupd"
# Fixed timestamp so identical inputs give an identical archive.
ZIP_DATE = (2026, 1, 1, 0, 0, 0)


def build_desktop(zig, scratch, packages):
    for name, target, extension in DESKTOP_TARGETS:
        print(f"Building {name}", flush=True)
        package = packages / name
        package.mkdir(parents=True)
        flags = []
        if extension == "so":
            flags.extend(("-fPIC", "-Wl,-z,defs", "-Wl,--version-script=link.T"))
        if name in CPU_FLAGS:
            flags.append(CPU_FLAGS[name])
        for core in CORE_NAMES:
            library = package / f"{core}_libretro.{extension}"
            variant = ["-DGAM8_TWO_PLAYER"] if core == "gam82p" else []
            subprocess.run(
                [zig, "cc", "-std=c11", "-O2", "-DNDEBUG", "-fvisibility=hidden",
                 "-target", target, "-shared", *flags, *variant, "src/core.c",
                 "src/machine.c", "src/psg.c", "-o", library],
                cwd=ROOT, check=True,
                env=dict(os.environ, ZIG_GLOBAL_CACHE_DIR=str(scratch / "zig-global"),
                         ZIG_LOCAL_CACHE_DIR=str(scratch / "zig-local")),
            )
            yield Path(name), core, library


def build_android(ndk_build, scratch, packages):
    print("Building Android", flush=True)
    libraries = scratch / "android-libs"
    subprocess.run(
        [ndk_build, f"NDK_OUT={(scratch / 'android-obj').relative_to(ROOT).as_posix()}",
         f"NDK_LIBS_OUT={libraries.relative_to(ROOT).as_posix()}",
         "APP_SUPPORT_FLEXIBLE_PAGE_SIZES=true"],
        cwd=ROOT, check=True,
    )
    for abi in ANDROID_ABIS:
        name = Path("android") / abi
        package = packages / name
        package.mkdir(parents=True)
        for core, module in zip(CORE_NAMES, ("retro", "gam82p")):
            library = package / f"{core}_libretro_android.so"
            shutil.copy2(libraries / abi / f"lib{module}.so", library)
            yield name, core, library


def existing_builds():
    targets = [(Path(name), ext) for name, _, ext in DESKTOP_TARGETS]
    targets.extend((Path("android") / abi, "so") for abi in ANDROID_ABIS)
    for name, extension in targets:
        suffix = "_android" if name.parts[0] == "android" else ""
        destination = ROOT / "dist" / name
        for core in CORE_NAMES:
            filename = f"{core}_libretro{suffix}.{extension}"
            library = destination / "cores" / filename
            yield name, core, library if library.is_file() else destination / filename


def publish(builds, staging):
    licenses = "\n\n".join(
        filename + "\n\n" + (ROOT / filename).read_text(encoding="utf-8").rstrip()
        for filename in LICENSE_FILES
    ) + "\n"
    for name, core_name, library in builds:
        if not library.is_file() or not library.stat().st_size:
            raise OSError(f"Missing build output for {name}: {library}")
        package = staging / name
        info_file = Path(f"info/{core_name}_libretro.info")
        for folder in ("cores", info_file.parent, LICENSE_BUNDLE.parent):
            (package / folder).mkdir(parents=True, exist_ok=True)
        shutil.copy2(library, package / "cores" / library.name)
        shutil.copy2(ROOT / info_file, package / info_file)
        (package / LICENSE_BUNDLE).write_text(licenses, encoding="utf-8")

    for name, core_name, library in builds:
        destination = ROOT / "dist" / name
        core = Path("cores") / library.name
        info_file = Path(f"info/{core_name}_libretro.info")
        for relative_path in (core, info_file):
            output = destination / relative_path
            output.parent.mkdir(parents=True, exist_ok=True)
            (staging / name / relative_path).replace(output)
        staged_license = staging / name / LICENSE_BUNDLE
        if staged_license.is_file():
            license_path = destination / LICENSE_BUNDLE
            license_path.parent.mkdir(parents=True, exist_ok=True)
            staged_license.replace(license_path)
        # Retire only known outputs of the flat package layout.
        obsolete = [library.name, info_file.name, *LICENSE_FILES]
        if library.suffix == ".dll":
            obsolete.append(f"lib{core_name}_libretro.dll.a")
        for filename in obsolete:
            (destination / filename).unlink(missing_ok=True)
        third_party = destination / "third_party"
        if third_party.is_dir() and not any(third_party.iterdir()):
            third_party.rmdir()
        print(f"Published dist/{name.as_posix()}/{core.as_posix()}", flush=True)


def copy_cores(package_name, arches, install, with_info=True):
    """Copy the Linux cores into install/<arch>/ for an on-device installer."""
    for arch, source in arches:
        (install / arch).mkdir(parents=True)
        for core in CORE_NAMES:
            relative_paths = [f"cores/{core}_libretro.so"]
            if with_info:
                relative_paths.append(f"info/{core}_libretro.info")
            for relative_path in relative_paths:
                library = ROOT / "dist" / source / relative_path
                if not library.is_file() or not library.stat().st_size:
                    raise OSError(f"Missing build output for {package_name}: {library}")
                shutil.copy2(library, install / arch / Path(relative_path).name)


def copy_text(source, target):
    """Copy a text file with LF line endings, as the device shells expect."""
    text = source.read_text(encoding="utf-8").replace("\r\n", "\n")
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(text.encode("utf-8"))


def move_package(package, package_name):
    destination = ROOT / "dist" / package_name
    destination.mkdir(parents=True, exist_ok=True)
    for path in sorted(package.rglob("*")):
        output = destination / path.relative_to(package)
        if path.is_dir():
            output.mkdir(parents=True, exist_ok=True)
        else:
            path.replace(output)
    print(f"Published dist/{package_name}", flush=True)


def publish_rk3326(staging):
    """Assemble an SD card overlay for ArkOS-style RK3326 handhelds from the Linux ARM builds."""
    template = ROOT / "packaging" / RK3326_PACKAGE
    package = staging / RK3326_PACKAGE
    install = package / "ports" / "gam8-install"
    for directory in ("gamate", "bios"):
        (package / directory).mkdir(parents=True)
    copy_cores(RK3326_PACKAGE, RK3326_ARCHES, install)
    shutil.copy2(ROOT / "dist" / "linux-arm64" / LICENSE_BUNDLE, install / LICENSE_BUNDLE.name)
    copy_text(template / "Install Gam8.sh", package / "ports" / "Install Gam8.sh")
    copy_text(template / "README.txt", package / "README.txt")
    move_package(package, RK3326_PACKAGE)


def publish_rocknix(staging):
    """Assemble a roms folder overlay for ROCKNIX from the Linux ARM64 and x64 builds."""
    template = ROOT / "packaging" / ROCKNIX_PACKAGE
    package = staging / ROCKNIX_PACKAGE
    install = package / "ports" / "gam8-install"
    for directory in ("gamate", "bios"):
        (package / directory).mkdir(parents=True)
    copy_cores(ROCKNIX_PACKAGE, ROCKNIX_ARCHES, install)
    shutil.copy2(ROOT / "dist" / "linux-arm64" / LICENSE_BUNDLE, install / LICENSE_BUNDLE.name)
    copy_text(template / "es_systems_gamate.cfg", install / "es_systems_gamate.cfg")
    copy_text(template / "Install Gam8.sh", package / "ports" / "Install Gam8.sh")
    copy_text(template / "README.txt", package / "README.txt")
    move_package(package, ROCKNIX_PACKAGE)


def publish_muos(staging):
    """Build a muOS Archive Manager update that installs the cores through /opt/update.sh."""
    template = ROOT / "packaging" / MUOS_PACKAGE
    package = staging / MUOS_PACKAGE
    payload = staging / "muos-payload"
    install = payload / "opt" / "gam8-install"
    copy_cores(MUOS_PACKAGE, MUOS_ARCHES, install, with_info=False)
    for ini in sorted((template / "assign").glob("*.ini")):
        copy_text(ini, install / "assign" / ini.name)
    copy_text(template / "Bit Corporation Gamate.json", install / "Bit Corporation Gamate.json")
    copy_text(template / "update.sh", payload / "opt" / "update.sh")

    # muOS 2606 and later check every file of a .muxupd against manifest.sha256.
    files = sorted(path for path in payload.rglob("*") if path.is_file())
    names = [path.relative_to(payload).as_posix() for path in files]
    manifest = "".join(
        f"{hashlib.sha256(path.read_bytes()).hexdigest()}  {name}\n" for path, name in zip(files, names)
    )
    package.mkdir(parents=True)
    with zipfile.ZipFile(package / MUOS_ARCHIVE, "w", zipfile.ZIP_STORED) as archive:
        for name, data in [("manifest.sha256", manifest.encode("utf-8")),
                           *((name, path.read_bytes()) for path, name in zip(files, names))]:
            entry = zipfile.ZipInfo(name, ZIP_DATE)
            entry.create_system = 3
            mode = 0o755 if name.endswith((".sh", ".so")) else 0o644
            entry.external_attr = (0o100000 | mode) << 16
            archive.writestr(entry, data)
    copy_text(template / "README.txt", package / "README.txt")
    shutil.copy2(ROOT / "dist" / "linux-arm64" / LICENSE_BUNDLE, package / LICENSE_BUNDLE.name)
    move_package(package, MUOS_PACKAGE)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repack", action="store_true", help="Package the existing dist binaries without recompiling")
    parser.add_argument("--zig", default="zig", help="Zig executable (default: zig on PATH)")
    ndk_command = "ndk-build.cmd" if os.name == "nt" else "ndk-build"
    parser.add_argument(
        "--ndk-build", default=ndk_command, help="NDK build executable (default: use PATH)",
    )
    args = parser.parse_args()
    zig = shutil.which(args.zig)
    ndk_build = shutil.which(args.ndk_build)
    if not args.repack and (not zig or not ndk_build):
        parser.error("Zig and Android ndk-build are required. Set PATH or pass --zig and --ndk-build.")

    build_dir = ROOT / "build"
    build_dir.mkdir(exist_ok=True)
    scratch = build_dir / f"release-{uuid4().hex}"
    scratch.mkdir()
    try:
        if args.repack:
            builds = list(existing_builds())
        else:
            packages = scratch / "packages"
            builds = list(build_desktop(Path(zig).resolve(), scratch, packages))
            builds.extend(build_android(Path(ndk_build).resolve(), scratch, packages))
        publish(builds, scratch / "release")
        publish_rk3326(scratch / "release")
        publish_rocknix(scratch / "release")
        publish_muos(scratch / "release")
    except (OSError, subprocess.CalledProcessError, KeyboardInterrupt) as error:
        print(f"Release build failed: {error or type(error).__name__}", file=sys.stderr)
        return 1
    finally:
        shutil.rmtree(scratch)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
