Gam8 for ROCKNIX (64-bit ARM and x86-64 devices)

1. Copy the contents of this folder into the roms folder of ROCKNIX: the
   GAMES/ROMS partition of the SD card, or the "roms" network share. Merge
   the ports/ and bios/ folders with the existing ones.
2. Copy one Gamate BIOS file into bios/. Accepted names:
     gamate_bios_umc.bin, gamate_bios_bit.bin,
     [BIOS] Gamate (World).bin, [BIOS] Gamate (World) (Rev 1).bin
3. Copy cartridge .bin files or single-game ZIPs into gamate/.
4. On the device open Ports and run "Install Gam8". The script copies the
   cores into /storage/cores and adds a Gamate system to EmulationStation
   with /storage/.config/emulationstation/es_systems_gamate.cfg. When it
   returns, EmulationStation reloads the system list and shows the result.
   A log is written to ports/gam8_install_log.txt.

To update, overwrite ports/gam8-install/ and run the script again. To remove
Gam8, delete es_systems_gamate.cfg and /storage/cores/gam8*_libretro.*.

Gam82P (two linked Gamates on one screen) is installed too. Select it per
game or for the whole system in the EmulationStation emulator settings.
