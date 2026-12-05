# Gam8

A standalone software-rendered Bit Corporation Gamate emulator for RetroArch. The machine and CPU follow the pinned MAME driver. The LCD runs at 160 × 150 and 60.8093 Hz. The core supplies 48 kHz stereo audio, one RetroPad, save states, rewind and run-ahead. [Validation results](docs/compatibility.md) · [Build matrix](docs/platforms.md) · [Upstream revisions](docs/revisions.txt)

## Start a game

1. Choose the release folder for your RetroArch platform and architecture. Copy its contents into the RetroArch folder, merging `cores/`, `info/` and `licenses/`. If your installation uses different paths, check **Settings → Directory** for the Cores and Core Info locations. For a protected cores directory, use **Load Core → Install or Restore a Core** to install the library.
2. Extract at least one of the following 4096-byte BIOS files into RetroArch's **System/BIOS** directory. Gam8 and Gam82P accept either filename listed for each revision.
3. Select **Load Core → Bit Corporation - Gamate (Gam8)**, then **Load Content** and select a cartridge `.bin` or its single-game ZIP. RetroArch handles archive extraction. Supported ROM sizes are 16, 32, 64, 128, 256 and 512 KiB.

| BIOS | No-Intro filename | MAME filename | SHA-1 |
|---|---|---|---|
| UMC | `[BIOS] Gamate (World).bin` | `gamate_bios_umc.bin` | `ea449dc607601f9a68d855ad6ab53800d2e99297` |
| BIT | `[BIOS] Gamate (World) (Rev 1).bin` | `gamate_bios_bit.bin` | `4e9dfbfe916ca485530ef4221593ab68738e2217` |

**Quick Menu → Core Options** provides the following settings:

| Setting | Behaviour |
|---|---|
| Color palette | MAME (default), Pico, Grayscale, Game Boy DMG, Game Boy Pocket, Super Game Boy (1-A), game.com, TV-Link, TV-Link Inverted or Custom (INI). Changes apply while playing. |
| LCD ghosting | Off by default. Light, medium and strong retain 25%, 50% and 75% of the previous displayed pixel respectively. |
| BIOS | Auto tries UMC, then BIT. An explicit choice requires that revision. Reload the content after changing BIOS. |
| Cartridge board | Auto detects the original 4-in-1 by checksum. For a patched 128 KiB 4-in-1, select **4-in-1**, save the option for that game and reload the content. Known dumps always use their original board. |

Use the D-pad, A, B, Start/Pause and Select on RetroPad port 1. Save states require the same cartridge image, BIOS and board.

### Link multiplayer

- **Gam82P** runs two linked Gamates side by side in one RetroArch instance. Load one cartridge as usual and assign a RetroPad to each RetroArch input port. Port 1 controls the left screen and port 2 controls the right screen.
- **Gam8** uses RetroArch Netplay to link two players, each with a single screen and their own port 1 controls. Both players need the same game, BIOS revision and cartridge board setting. Start or join the room before entering the game's two-player mode. The pair boots when the connection is established. Use a RetroArch build with the libretro netpacket interface.

See the [link guide](docs/link.md) for game setup, BIOS entry points and the protocols used by the cartridges.

### Custom palette files

Select **Custom (INI)** under **Quick Menu → Core Options → Color palette**. Under RetroArch's **System/BIOS** directory, the core uses the first valid palette in this order.

1. `gamate/palettes/<cartridge basename>.ini`, such as `gamate/palettes/Cube Up (World).ini` for `Cube Up (World).bin`.
2. `gamate/palettes/default.ini`, which supplies a shared custom palette for games without a valid matching file.
3. The built-in MAME palette.

Both INI files use the pico-gamate format. Start with `[palette]` and write `rgb0` through `rgb3` in order, one entry per line. Each value is six hexadecimal digits in `RRGGBB` order, with either upper- or lowercase digits. The indices are the four raw LCD shades, with `rgb0` normally the background and `rgb3` the darkest shade. You can reverse the colors for an inverted palette. Save as plain text with LF or CRLF line endings and omit the BOM, comments, spaces around `=` and prefixes such as `#` or `0x`.

```ini
[palette]
rgb0=CCFFFF
rgb1=FFB266
rgb2=CC0066
rgb3=663300
```

To select a built-in palette for just one game, choose it in **Core Options** and use **Manage Core Options → Save Game Options**. After editing a custom file, switch away from **Custom (INI)** and back, or reload the game.

## Upgrading from the Gamate core

Install the `gam8_libretro` library and its matching info file, then select Gam8 for playlists that point to the old core. To reuse per-core settings, copy `config/Gamate/` to `config/Gam8/` and rename `Gamate.opt` and `Gamate.cfg` there to `Gam8.opt` and `Gam8.cfg` if present. If RetroArch sorts saves or states by core name, copy the files from each `Gamate/` save or state folder into its sibling `Gam8/` folder. Existing BIOS files and palette presets use the same paths.

## Build

Use `build/` for build trees and test workspaces. Publish finished files under `dist/<target>/`. See the [project layout and cleanup rules](AGENTS.md).

For a release rebuild, install Python 3, Zig and the Android NDK outside the checkout, then run:

```sh
python tools/build_release.py
```

Use `py` in place of `python` if your Windows installation uses the Python launcher. Put `zig` and `ndk-build` on `PATH` or pass their paths with `--zig` and `--ndk-build`. One run builds Gam8 and Gam82P for Windows x86/x64, Linux x86/x64/ARMv6 hard-float/ARMv7 hard-float/ARM64 and Android armeabi-v7a/arm64-v8a/x86/x86_64. It publishes the whole matrix after all builds succeed, plus three handheld packages, each with a `README.txt`: `dist/rk3326-arkos/`, an SD card overlay for ArkOS-style RK3326 handhelds with a Ports installer script; `dist/rocknix/`, a roms folder overlay for ROCKNIX with a Ports installer script; and `dist/muos/`, a `Gam8.muxupd` archive for the muOS 2601, 2606 and 2612 Archive Manager. To repackage the existing binaries, run `python tools/build_release.py --repack`.

For a native development build with a C compiler and CMake:

```sh
cmake -S . -B build/native -DCMAKE_BUILD_TYPE=Release
cmake --build build/native --config Release
cmake --install build/native --config Release --prefix dist/native
```

GNU Make is also supported. Run `make platform=unix` for Linux or BSD, `make platform=osx` for macOS, or `make platform=win` under MinGW. A static frontend can use `-DGAM8_STATIC=ON` and its SDK toolchain file with CMake. Android uses the NDK's `ndk-build NDK_OUT=build/android NDK_LIBS_OUT=dist/android` from the project root. Platform names and SDK-specific commands are listed in the [build matrix](docs/platforms.md).

## Test

```sh
cmake -S . -B build/tests -DGAM8_TESTS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build/tests --config Release
ctest --test-dir build/tests -C Release --output-on-failure
```

The two device and presentation tests generate their own programs and video data. For the optional private comparison, supply No-Intro ZIPs and a MAME binary built from the revision in `docs/revisions.txt`. Place the matching MAME `hash/gamate.xml` beside that binary in its `hash` directory.

```sh
python tests/run_comparison.py "/path/to/No-Intro" /path/to/mame/mame build/tests/gam8_frontend build/comparison.json
```

On Windows, pass the built `gam8_frontend.exe` including its configuration subdirectory if applicable. The runner removes extracted games, raw frames, audio and traces when it exits. The JSON report goes to the path supplied as the last argument.

## Source and license

The core is licensed under GPL-2.0-or-later. Attribution and component licenses are listed in [NOTICE](NOTICE). Normal builds use the checked-in CPU decoder. To regenerate it, run `python tools/generate_cpu.py <MAME source>/src/devices/cpu/m6502` with the pinned source revision. Core release packages contain no BIOS or cartridge images. The [BIOS analysis project](analysis/gamate-bios/README.md) contains the Ghidra databases and cartridge-call reference.
