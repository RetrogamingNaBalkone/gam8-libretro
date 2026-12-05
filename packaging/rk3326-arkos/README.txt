Gam8 for ArkOS-style RK3326 handhelds (R36S, RG351 and similar clones)

1. Copy the contents of this folder onto the EASYROMS partition of the SD
   card, merging the ports/ and bios/ folders. On two-card setups use the
   card with your ROMs (mounted as /roms2).
2. Copy one Gamate BIOS file into bios/. Accepted names:
     gamate_bios_umc.bin, gamate_bios_bit.bin,
     [BIOS] Gamate (World).bin, [BIOS] Gamate (World) (Rev 1).bin
3. Copy cartridge .bin files or single-game ZIPs into gamate/.
4. On the handheld open Ports and run "Install Gam8". The script copies the
   cores into RetroArch, adds a Gamate system to EmulationStation and
   restarts it. A log is written to ports/gam8_install_log.txt.

To update, overwrite ports/gam8-install/ on the card and run the script
again. The original es_systems.cfg is kept as
/etc/emulationstation/es_systems.cfg.gam8-backup.

Gam82P (two linked Gamates on one screen) is installed too. Start it from
RetroArch with Load Core, then Load Content.
