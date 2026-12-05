# One Million Whys — map and questions

The story game has **81 game screens plus a separate final scene**. Peel starts by the big tree on screen `26` and searches for Alice. Bonus mode launches a built-in version of **Pharaoh Revenger** with the title «古墓の謎». It has **4 stages and 51 screen sections**. The analysis covers the 512 KiB K1-001 image with SHA-1 `beae4f3365031f4e8ae192a5e6d27a28979ef84b`. [MAME software list](https://raw.githubusercontent.com/mamedev/mame/master/hash/gamate.xml)

## Campaign map

[Map with transitions](map.png) · [Atlas of 82 scenes](atlas.png) · [Exit table](connections.md)

The map is made of separate screens. The starting clearing is surrounded by forest forks, a shore, fields and houses. Branches leave the main route: an underwater branch from the pond, a descent underground, a cliff-top path and the way to the last room. Screen numbers on the map are hexadecimal. The layout is schematic; exit directions come from the ROM.

- The four directions form 211 directed links. Walking them from `26` at the graph level reaches 69 screens.
- Seven more links use the fifth exit slot. With them the graph covers all 81 IDs. For example, `0F → 10` leads from the pond into the underwater branch, and `32 → 33` into the rope descent.
- The event code holds three copies of a random-warp table with 16 destinations each. Targets in index order: `1C 25 3C 26 1F 3E 16 17 18 43 23 35 1E 00 2F 03`. The tables are at bank 19 `$D41E`, bank 21 `$DA55` and bank 23 `$D0CC`. These warps act on top of the exit graph.
- The `4E` handler can return `$FD`, after which the dispatcher starts the ending. The final scene `51` is opened by separate code, outside the exit table.

The dispatcher reads the current ID from RAM `$0259`. A new game writes `$26` there at `$647F`. In bank 0 the table starts at `$7493`, holds 81 records of 26 bytes and ends before the transition-handling code at `$7CCD`. The first five bytes of each record are the up, down, left, right and special exits. `$FF` means no exit. Frames were captured with the game's own background loader at `$8F80`, with the ID substituted in an instrumented copy of the emulator.

## Questions

| Mode | ROM records | Distinct wordings |
| --- | ---: | ---: |
| English | 141 | 134 texts |
| Chinese | 200 in tables | 184 glyph sequences |

English banks 24–27 hold 33, 38, 39 and 31 records respectively. Seven wordings are duplicated across banks. The screen pointers reference 124 records with 122 distinct texts. Another 17 records sit in banks outside these lists. The dispatcher for the English bank and question index is in bank 0 at `$6D08`.

Chinese mode uses a catalog at `$A00F` in bank 9: 46 lists with 200 records. Counting list reuse, the catalog has 340 screen and question-index pairs. Glyphs are recovered from the per-screen string dictionary in banks 5 and 14. Line breaks and empty cells are ignored when comparing glyph sequences.

The two modes contain both equivalent and different questions. For example, with the same index 0 on screen `0F`, Chinese mode asks which part of the lotus its edible rootstock is, while English mode asks whether rice is afraid of flooding. So 134 and 184 describe two separate modes and do not add up to a shared count of unique topics. The counts cover ROM data. How many questions a player actually sees depends on the scene, the route and the game's choice of index.

## Bonus Game and Pharaoh Revenger

[Title screen of the built-in version](bonus-title.png) · [Atlas of all bonus sections](bonus-atlas.png)

The built-in program occupies the last two banks of K1-001 and has SHA-1 `a7ebc2a575f408f8b335efd7c1b29d00e5638a13`. The standalone Pharaoh Revenger C1-012 has SHA-1 `a1b2846613341fe7d92e4ceb40e5525fce5c1cdd`. The match was established from level data: **51 of 51 decoded backgrounds** match at the corresponding positions in both versions. For 50 sections the layout addresses are identical too. The last one moved from `$C366` to `$C383`, but its unpacked background matches. The title graphics and part of the code differ.

The four stages start at sections `00`, `10`, `1E` and `2B` and have 16, 14, 13 and 8 sections. The layout table is read by the handler at `$B35C` from `$6171`, and stage bounds are checked by code starting at `$B2D7`.

The normal menu asks for a password to enter Bonus Game. For verification I forced the bonus branch after returning from the menu and allowed lower-bank switching in a diagnostic emulator instance. I then confirmed the title and the first stage, and captured all sections through the platformer's own loader with the index substituted. Entry by password and a full playthrough of the bonus were not tested.

## Reproduction

The scripts take local images. Static checks need only Python 3.10 or newer. Frames also need the UMC BIOS, Zig and Pillow.

```powershell
py -3 -B decode.py "One Million Whys (World).zip" --pharaoh "Pharaoh Revenger (World).zip" --connections connections.md
py -3 -B capture.py "One Million Whys (World).zip" "[BIOS] Gamate (World).zip"
py -3 -B draw_map.py "One Million Whys (World).zip"
```
