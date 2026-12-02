# Gamate link cable

## Play in RetroArch

Load the same cartridge on both endpoints. **Gam82P** loads it once, runs two Gamates in one instance and displays a 320 × 150 image. Connect two controllers and assign them to ports 1 and 2. Local save states include both consoles and the cable endpoints.

For **Gam8** over the network, start Netplay as host with the game loaded and have the second player join. Both sides use port 1 in their own frontend. Use the same core build, cartridge image, BIOS revision and cartridge board setting. The host sees the first Gamate and the guest sees the second. When the second player joins, the pair starts from power-on. Netplay supports two participants. Saving, loading and rewinding the pair through one peer would desynchronize the session, so save states are disabled during play.

On RetroArch 1.22.2, disable second-instance run-ahead before loading a cartridge for link play. That version's secondary instance can replace the primary instance's netpacket callbacks.

| Cartridge | Starting a linked game |
|---|---|
| Baseball / Super Baseball (C1-048) | Select **2 PLAYER**. Press Start on one side first and wait for both team menus. Each side picks its team and confirms with Start. |
| Fortune ’n Luck (C1-047) | Choose a language on each side, select **2 PLAYER**, then press Start on one side first. Select a character and starting money on each side. Use B on the roulette screen to advance to the board. |
| Mighty Boxer (C1-041) | Select **2 PLAY** and press Start on one side to launch the linked introduction. Wait for **BOXER SELECT** on both screens. Pick the boxers and press Start on both controllers to advance to the ring. |
| World Cup Soccer (C1-045) | When the title menu is visible, select the second row on both sides. Press Start on one side. Both should enter the game-time menu, skipping the solo team selection. |
| Tennis (C1-023) | Select **2 PLAYERS** on both sides, then press Start on either side. Both should see the two-player level table before the court appears. |

### Pipemania (C1-022)

The link startup is timing-sensitive. In paired emulation, wait for the full **PUSH START** prompt on both screens. Hold Down on **one** controller for about half a second, then release it and press Start on **that same controller**. The intended result is **PLAY 01** and **PLAY 02**, followed by two boards with **YOU** and **OPP** scores. If a board has only one score or the other console stays on the title screen, reset the pair and retry.

A quick tap can assign both link roles and still leave one board in solo mode. Starting from the other controller can leave both consoles at the title screen. Pressing Down on both controllers can make their role selection collide. The ROM has a linked round and restart path, but original-console play has not been verified.

Fantasy Travel (C1-057) contains link code and calls its dispatch routine during play. The ordinary startup path stays in solo mode. A player-accessible way to set the link roles has not been verified. Kiki Inland (C1-046) starts a solo stage and had no serial activity in the checked paths. Bomb Blaster and Brick Blaster use alternating players on one console.

## Console interface

Production Gamate units have a five-contact `EXT` port. Contemporary coverage announced a link cable, but no retail sale or production cable is documented in the sources below. In 2013, a collector reported reaching the Baseball title screen on two Gamates with a homemade cable. Pressing Start froze the game. A working two-console match remains undocumented in these sources. The BIOS and cartridge code establish the byte interface seen by the CPU. The pinout, signal levels, bit order and hardware timing remain unverified. [Hardware photos](https://fuji.12bit.club/gamate/hardware/) · [Contemporary announcement](https://www.backoldgaming.com/data/medias/files/player-one-n7/Player_One_numero_07.pdf#page=8) · [Collector's test report](https://www.tapatalk.com/groups/pgc_forums/gamate-discussion-t693-s30.html)

| 6502 access | Observed use |
|---|---|
| Read `$4400` | Read the eight active-low buttons. Bits 0–7 are Up, Down, Left, Right, A, B, Start and Select. |
| Write `$4400` | Load a transmit byte. BIOS diagnostics and game routines follow the write with eight reads from `$4C00`. |
| Read `$4C00` | Games discard the read values. Gam8 models each read as one transmit clock and delivers the byte after the eighth. |
| Read `$4800` | Read the received byte. Both BIOS revisions do this in the NMI handler. Some games also poll the register directly, so Gam8 retains the byte across reads. |
| Write `$4800` | Mighty Boxer and Tennis write to this address. The electrical effect is unknown. The emulated receive latch retains its byte until another byte arrives. |

For example, the sender loads the byte into A, runs `STA $4400` and executes eight consecutive `LDA $4C00` instructions. The receiver takes an NMI and reads `$4800`. The two CPUs continue to run during the transfer. MAME labels the read at `$4800` as serial and returns zero. Gam8 clocks the two emulated CPUs one cycle at a time and presents the byte to the peer after both have executed the transfer cycle. [MAME driver](https://github.com/mamedev/mame/blob/master/src/mame/bitcorp/gamate.cpp#L86-L122) · [Gam8 implementation](../src/machine.c)

## BIOS functions

Addresses below use the `$F000` mapping of the 4 KiB BIOS. The cartridge-facing jump table and the delay routines have identical addresses in the two known dumps.

| Interface | BIT | UMC | Operation |
|---|---|---|---|
| NMI vector at `$FFFA` | `$FFD9` | `$FFC1` | Save A and status. Read `$4800` into zero-page `$0A` and set `$E8` to `$FF`. If `$0C` is nonzero, call the cartridge NMI entry at `$6023`. Restore registers and return with `RTI`. |
| IRQ vector at `$FFFE` | `$FFB5` | `$FF9D` | Increment the tick at `$0B` and a separate counter at `$0E–$11`. If `$0C` is nonzero, call the cartridge IRQ entry at `$6026`. |
| `JSR $F003` | `$F2E0` | `$F2E0` | Wait until `$0B` is at least 8, then clear it. |
| `JSR $F006` | `$F2EB` | `$F2EB` | Wait until the count reaches 5, then clear it. |
| `JSR $F009` | `$F2F6` | `$F2F6` | Wait until the count reaches 24, then clear it. |
| Internal diagnostic | `$FD5E` | `$FD63` | Transmit test bytes `$55` and `$AA`, wait on `$E8`, then compare `$0A` with the transmitted byte. |

The delay calls share their counter. A call may return early if ticks have already accumulated. In Gam8 a timer tick is 16,384 CPU cycles, about 7.4 ms. Cartridges use their own transmit routines and use the BIOS for interrupt dispatch and pacing. The [BIOS analysis project](../analysis/gamate-bios/README.md) lists the rest of the jump table.

## Game protocols

These are examples from the No-Intro ROMs and CPU traces. Addresses are shown in the cartridge's mapped address space.

| Cartridge CRC-32 | Transmit routine | Framing and handshake |
|---|---|---|
| Baseball `DAF715C5` | `$79F1` | The follower repeatedly sends `$FC` and looks for `$F3`. The leader looks for `$FC` and answers `$F3`. The NMI path reads the byte at `$876F` and recognizes both control bytes. Subsequent exchanges include game input and setup data. |
| Fortune ’n Luck `39660803` | `$6F15` | Uses the same `$FC` and `$F3` exchange. The NMI path reads the byte at `$8801`, branches on those values and stores receive state for the game loop. |
| Fantasy Travel `A542C61F` | `$865B` | The dispatcher at `$6731` branches on RAM `$0111`. Zero reads local controls, role 2 sends `$FC`, and the other link role responds with `$F3`. The receiver is at `$8B5A`. |
| Mighty Boxer `515E78B9` | `$968F` | Both title loops probe with `$AA`. Start initiates role selection with `$99`. The NMI path reads the byte at `$962B`, identifies `$AA` and `$55` and routes other bytes according to the player role in `$0202`. |
| World Cup Soccer `C165094F` | `$88AC` | The title menu recognizes `$AA`, then exchanges `$99` to assign roles. The two sides run complementary send and receive routines at `$88E5` and `$890F`. The sender repeats a byte and compares the returned echo. |
| Tennis `93ADEFB1` | `$9A18` | The exchange at `$95C3` sends `$5A` and a value from RAM. It also sends `$55` before some state transfers. The game recognizes `$5A` at `$6166`. |
| Pipemania `AE5978BD` | `$8E26` | Both sides advertise `$F0`. Code at `$A9F2` exchanges directional input and negotiates opposite roles. RAM `$023E` holds the local role and `$0243` the peer role. The NMI handler at `$80D2` handles link bytes and recognizes markers such as `$BB` and `$CC` during play. |

Tennis can miss the opening exchange when only one console sees Start. For the known cartridge CRC, Gam8 shares Start only while both title cursors show **2 PLAYERS** and at least one console has yet to accept the launch. After the handshake, each player controls their own console.

## Gam8 network transport

RetroArch carries a separate protocol called `gam8-link-1` via `RETRO_ENVIRONMENT_SET_NETPACKET_INTERFACE`. Its hello contains the cartridge CRC, BIOS CRC and cartridge board compatibility value. Each frame packet contains a little-endian frame number, one active-low RetroPad byte and a reset flag. Both peers emulate both Gamates and apply inputs in frame order. The core queues input six frames ahead and waits for missing input without advancing the CPUs. This lets the original game protocols use the same emulated cycle timing over the network as in Gam82P. [Network implementation](../src/netplay.inc) · [libretro callback definitions](../third_party/libretro.h)

## Verification

The five games in the table reached linked gameplay with the UMC BIOS and the listed No-Intro images. Tennis also reached gameplay through two Windows x64 RetroArch 1.22.2 processes connected over localhost. Pipemania reached the linked boards in a scripted localhost run. Follow-up paired-emulation tests with both BIOS revisions reached **GAME OVER** on both boards and restarted the round. They also reproduced failed starts with short taps and with Start on the non-initiating controller. The synthetic device test exercises byte transfer in both directions with normal IRQs masked and checks that a single console receives no link interrupt. [Device test](../tests/devices.c)
