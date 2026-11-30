# Gamate BIOS reverse engineering

Open `project/Gamate-BIOS.gpr` with Ghidra 12.1.2. The project contains both BIOS programs as NMOS 6502 raw binaries at `$F000–$FFFF`, with named vectors, hardware ports, cartridge entry points and BIOS calls. The same folder contains `BIT.bin.c.txt` and `UMC.bin.c.txt` (Ghidra pseudocode), plus `*.asm.txt` (instruction listings).

The checked-in `project/` directory contains the Ghidra project databases for both BIOS images and their listings. To generate a fresh copy from extracted images, run the following from the repository root. Add `-GhidraHome` or `-JavaHome` for installations outside the script's defaults.

```powershell
& ./analysis/gamate-bios/Build-Project.ps1 -BitBios 'path/to/BIT.bin' -UmcBios 'path/to/UMC.bin' -OutputDirectory ./build/gamate-bios
```

The script checks the 4 KiB dumps against their SHA-1 fingerprints and accepts a new `-OutputDirectory` if a project already exists. BIT is No-Intro's `[BIOS] Gamate (World) (Rev 1)` and UMC is `[BIOS] Gamate (World)`. The source for the board memory map and ROM identifiers is the [MAME Gamate driver](https://github.com/mamedev/mame/blob/master/src/mame/bitcorp/gamate.cpp).

## Cartridge-callable BIOS routines

Both revisions expose the same 19 three-byte `JMP` entries. Cartridge code can call either address in the first column with `JSR` and return via `RTS`. Hardware mirrors `$E000–$EFFF` at `$F000–$FFFF`. Call the table address when targeting both BIOS versions. The BIT and UMC columns are implementation addresses for use in Ghidra.

Names and arguments are recovered from the two ROMs. The table covers the BIOS jump table and gives the inputs and results established from the instructions. Treat processor flags, A/X/Y and zero-page scratch as volatile unless stated. Keep the BIOS routines that use shared RAM or the LCD registers from interrupting each other.

| Call or mirror | BIT target | UMC target | Routine and inputs |
|---|---|---|---|
| `$F000 / $E000` | `$F301` | `$F301` | Draw the built-in 32×8 BIT logo at LCD coordinates X=`$40`, Y=`$8C`. The routine supplies the coordinates and bitmap itself. |
| `$F003 / $E003` | `$F2E0` | `$F2E0` | Wait until the IRQ counter `$0B` reaches at least **8**, then zero it. |
| `$F006 / $E006` | `$F2EB` | `$F2EB` | Same wait with threshold **5**. |
| `$F009 / $E009` | `$F2F6` | `$F2F6` | Same wait with threshold **24**. |
| `$F00C / $E00C` | `$F590` | `$F590` | Zero 32 byte-columns across rows `$00–$C7` of both LCD bitplanes. Leaves LCD auto-increment set to advance vertically. |
| `$F00F / $E00F` | `$FB67` | `$FB67` | Zero 31 byte-columns across rows `$E6–$FE` in bitplane 0. This clears most of the auxiliary area used by the tilemap loaders. |
| `$F012 / $E012` | `$F31D` | `$F31D` | Draw length-prefixed text into bitplane 1. `$00/$01` points to a nonzero length byte followed by character codes. X and Y are LCD pixel coordinates. Glyphs are read from cartridge memory. |
| `$F015 / $E015` | `$F5C7` | `$F5C7` | Draw a two-plane bitmap. `$00/$01` and `$02/$03` point to the plane 0 and plane 1 bytes. X and Y give the LCD position, `$1C` is pixel width and `$1D` is pixel height. |
| `$F018 / $E018` | `$F3AE` | `$F3AE` | Draw a run-length tilemap into both bitplanes. `$00/$01` points to the map stream, `$06/$07` and `$08/$09` to the two tilesets. |
| `$F01B / $E01B` | `$F4F7` | `$F4F7` | Expand a run-length tilemap into tile IDs in auxiliary VRAM. `$00/$01` points to the stream. Clears the auxiliary area first. |
| `$F01E / $E01E` | `$F47B` | `$F47B` | Draw an uncompressed tilemap into both bitplanes. Same pointers as `$F018`. |
| `$F021 / $E021` | `$F54A` | `$F54A` | Copy an uncompressed tilemap into auxiliary VRAM. `$00/$01` points to the stream. Clears the auxiliary area first. |
| `$F024 / $E024` | `$F61A` | `$F61A` | Initialize the sprite table at `$21–$A0`. Writes `$FF` to offsets 2 and 7 of each of the 16 eight-byte records. |
| `$F027 / $E027` | `$F62F` | `$F62F` | Restore sprite backgrounds from auxiliary VRAM and composite active sprites. Uses the table at `$21–$A0`, tilesets at `$06/$07` and `$08/$09`, and scratch at `$0300–$03C7`. Preserves A, X and Y. |
| `$F02A / $E02A` | `$FF18` | `$FF00` | Fill a rectangle in bitplane 0. A is the repeated byte pattern, X and Y are LCD pixel coordinates, and `$1C/$1D` are pixel width/height. |
| `$F02D / $E02D` | `$FF21` | `$FF09` | Same rectangle fill in bitplane 1. |
| `$F030 / $E030` | `$FB79` | `$FB79` | Advance the pseudorandom shift register at `$12/$13`. A returns the new low byte. X and Y are preserved. An all-zero state is seeded with `$FFFF` before advancing. |
| `$F033 / $E033` | `$FF5A` | `$FF42` | Format A, X and Y into a six-character, length-prefixed text buffer at `$A1–$A7`, suitable for `$F012`. |
| `$F036 / $E036` | `$FBA9` | `$FBA9` | Clear the main bitmap area, reset LCD scroll and display the 16-bit additive checksum of cartridge addresses `$7000–$7FFF` at X=16, Y=16 using the cartridge font. |

### Calling details

- **IRQ delays.** Leave IRQ enabled while waiting. The counter measures BIOS IRQs. The routines wait for a threshold from the current count, and a call can return immediately if the count has already reached it.
- **LCD parameters.** The graphics routines commonly OR `$15` into the LCD mode register. Keep that mode byte valid. The bitmap and fill calls truncate X and width to byte columns for the LCD. Use X and width aligned to eight pixels, with nonzero width and height. The bitmap call consumes each plane column by column and indexes each source with an eight-bit offset. Keep each plane at or below 256 bytes per call. It replaces `$1C` with the width in byte-columns and replaces the first plane pointer with the second.
- **Text.** The font lookups use cartridge addresses `$6029`, `$6081` and `$6151` for the low character codes, uppercase and lowercase ranges. Each character uses eight bytes. `$F033` writes two characters per byte in A, X, Y order. The glyph code for each nibble is `$30 | nibble`, so values 10–15 become codes `$3A–$3F`. Leading zero glyphs become spaces while the final glyph position remains. Input Y=`$FF` makes the final two characters spaces.
- **Tile streams.** Each row begins with a tile-row index and ends with `$FF`. The byte `$FE` in the row-index position ends the map. Raw rows consist of tile IDs. Run-length rows consist of tile ID, count pairs with a nonzero count. Draw calls skip tile ID 0 while advancing the column. Load calls store the IDs in bitplane 0 beginning at row `$E6 + rowIndex`. The two load calls clear all 32 byte-columns in rows `$E6–$FE` before writing the stream.
- **Sprites.** For record `i` at `$21 + 8*i`, offsets 0, 1 and 2 hold the current X, Y and tile index. Offsets 5, 6 and 7 hold the previous X, Y and a flag used for background restoration. `$FF` marks an inactive current or previous entry. The first eight records draw 16×16 sprites, the second eight draw 8×8 sprites. `$F027` reads these records without updating them.
- **Cartridge callbacks.** `$6020` is the game entry point. The BIOS calls `$6023` for NMI and `$6026` for IRQ when `$0C` is nonzero. These three addresses belong to the cartridge.

The two firmware images were analyzed statically. The Ghidra decompiler marks the exits into cartridge code and into the runtime copy at `$0200` as unavailable. The instruction listings identify those transfers, and the cartridge code is outside these two BIOS programs.
