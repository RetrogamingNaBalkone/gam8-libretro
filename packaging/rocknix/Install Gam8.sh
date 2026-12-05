#!/bin/bash
# Installs the Gam8 and Gam82P cores on ROCKNIX and adds a Gamate system to
# EmulationStation. Run it from Ports. Rerun to update.
DIR="$(cd "$(dirname "$0")" && pwd)"
PKG="$DIR/gam8-install"
ROMS=/storage/roms
LOG="$DIR/gam8_install_log.txt"
ES_API=http://127.0.0.1:1234
REPORT=

say() { echo "$*" | tee -a "$LOG"; REPORT="$REPORT$*"$'\n'; }

# Ports run inside EmulationStation's service, so the result is shown as a
# message box once the script returns instead of on a terminal.
es_message() {
  curl -s -m 5 -o /dev/null -X POST -H "Content-Type: text/plain" --data-binary "$1" "$ES_API/messagebox"
}

fail() {
  say "ERROR: $*"
  es_message "Gam8 installer"$'\n'"$REPORT"
  sync
  exit 1
}

: > "$LOG"
say "Gam8 installer"
ARCH="$(uname -m)"
SRC="$PKG/$ARCH"
[ -f "$SRC/gam8_libretro.so" ] || fail "no Gam8 build for $ARCH"

# /tmp/cores is an overlay of the bundled cores with /storage/cores on top.
# Writing through the mount keeps the overlay consistent.
CORES=/tmp/cores
grep -qs " $CORES " /proc/mounts || CORES=/storage/cores
mkdir -p "$CORES" || fail "create $CORES"
cp "$SRC"/gam8*_libretro.so "$SRC"/gam8*_libretro.info "$CORES"/ || fail "copy cores to $CORES"
chmod 644 "$CORES"/gam8*_libretro.*
say "Cores installed to $CORES"

ES_CFG=/storage/.config/emulationstation
mkdir -p "$ES_CFG" || fail "create $ES_CFG"
cp "$PKG/es_systems_gamate.cfg" "$ES_CFG/es_systems_gamate.cfg" || fail "write $ES_CFG/es_systems_gamate.cfg"
say "Gamate system added to EmulationStation"

mkdir -p "$ROMS/gamate" "$ROMS/bios"
ls "$ROMS/bios" | grep -qiE '^(gamate_bios_(umc|bit)\.bin|\[BIOS\] Gamate \(World\)( \(Rev 1\))?\.bin)$' ||
  say "Put a Gamate BIOS into roms/bios (see README.txt)"
say "Done"
sync

# Both requests are queued and run after the script returns to the menu.
# The reload rebuilds the system list, so the message box must come second.
curl -s -m 5 -o /dev/null "$ES_API/reloadgames"
es_message "Gam8 installer"$'\n'"$REPORT"
exit 0
