Gam8 for muOS / MustardOS 2601 (Jacaranda), 2606 (Andromeda) and
2612 (Supernova) on 64-bit ARM

1. Copy Gam8.muxupd into the ARCHIVE folder at the root of the SD1 card
   (SD2 and USB also work). Create the folder if it does not exist.
2. Copy one Gamate BIOS file into MUOS/bios on the SD card. Accepted names:
     gamate_bios_umc.bin, gamate_bios_bit.bin,
     [BIOS] Gamate (World).bin, [BIOS] Gamate (World) (Rev 1).bin
3. Copy cartridge .bin files or single-game ZIPs into ROMS/Gamate.
4. On the device open Archive Manager and install Gam8.muxupd. The
   installer copies the cores and adds a "Bit Corporation Gamate" system.
   muOS assigns the Gamate folder to it automatically. If it asks for a
   system instead, pick "Bit Corporation Gamate" and the Gam8 core.

Where the files go:
  2612   cores in /opt/muos/share/core, system definition in
         MUOS/info/manifest/core/Portable Consoles/
  2606   cores in /opt/muos/share/core, system entry added to
         /opt/muos/share/info/manifest/core.json and, if you saved core
         assignments in the web editor, to MUOS/info/manifest/core.json
  2601   cores in /opt/muos/share/core, assignment in
         /opt/muos/share/info/assign/Bit Corporation Gamate/

The system runs on RetroArch by default. Gam82P (two linked Gamates on one
screen) is installed as a second core for the same system.

A system update can replace the files in /opt/muos/share. Install
Gam8.muxupd again after updating muOS.
