#!/bin/bash
# Installs the Gam8 and Gam82P cores on ArkOS-style RK3326 handhelds and adds
# a Gamate system to EmulationStation. Run it from Ports. Rerun to update.
DIR="$(cd "$(dirname "$0")" && pwd)"
PKG="$DIR/gam8-install"
ROMS="$(dirname "$DIR")"
TTY=/dev/tty1
[ -w "$TTY" ] || TTY=/dev/null
[ "$(id -u)" = 0 ] && SUDO= || SUDO=sudo
USER_HOME=/home/ark
[ -d "$USER_HOME" ] || USER_HOME="$HOME"
OWNER="$(stat -c %U:%G "$USER_HOME")"

say() { echo "$*" | tee -a "$DIR/gam8_install_log.txt" > "$TTY"; }
fail() { say "ERROR: $*"; sync; sleep 5; exit 1; }

install_cores() {
  local src="$PKG/$1" dst="$USER_HOME/.config/$2/cores"
  [ -d "$dst" ] || return 0
  cp "$src"/gam8*_libretro.so "$src"/gam8*_libretro.info "$dst"/ || fail "copy to $dst"
  $SUDO chown "$OWNER" "$dst"/gam8*_libretro.* 2>/dev/null
  say "Cores installed to $dst"
}

: > "$DIR/gam8_install_log.txt"
say "== Gam8 installer"
install_cores aarch64 retroarch
install_cores armhf retroarch32
[ -f "$USER_HOME/.config/retroarch/cores/gam8_libretro.so" ] ||
  [ -f "$USER_HOME/.config/retroarch32/cores/gam8_libretro.so" ] ||
  fail "no RetroArch cores folder under $USER_HOME/.config"

mkdir -p "$ROMS/gamate" "$ROMS/bios"
ls "$ROMS/bios" | grep -qiE '^(gamate_bios_(umc|bit)\.bin|\[BIOS\] Gamate \(World\)( \(Rev 1\))?\.bin)$' ||
  say "Put a Gamate BIOS into $ROMS/bios (see README.txt)"

CFG=/etc/emulationstation/es_systems.cfg
CHANGED=
if [ ! -f "$CFG" ]; then
  say "No $CFG, skipped EmulationStation setup"
elif grep -q "<name>gamate</name>" "$CFG"; then
  say "EmulationStation already lists Gamate"
else
  RA=/usr/local/bin/retroarch
  [ -x "$RA" ] || RA="$(command -v retroarch)"
  CORE="$USER_HOME/.config/retroarch/cores/gam8_libretro.so"
  if [ ! -f "$CORE" ]; then
    RA=/usr/local/bin/retroarch32
    CORE="$USER_HOME/.config/retroarch32/cores/gam8_libretro.so"
  fi
  [ -n "$RA" ] || fail "RetroArch executable not found"
  BACKUP="$CFG.gam8-backup"
  [ -f "$BACKUP" ] || $SUDO cp "$CFG" "$BACKUP" || fail "backup $CFG"
  TMP="$(mktemp)"
  sed '/<\/systemList>/,$d' "$CFG" > "$TMP"
  cat >> "$TMP" <<EOF
  <system>
    <name>gamate</name>
    <fullname>Bit Corporation Gamate</fullname>
    <path>$ROMS/gamate/</path>
    <extension>.bin .BIN .zip .ZIP</extension>
    <command>$RA -L $CORE %ROM%</command>
    <platform>gamate</platform>
    <theme>gamate</theme>
  </system>
EOF
  sed -n '/<\/systemList>/,$p' "$CFG" >> "$TMP"
  grep -q "</systemList>" "$TMP" || { rm -f "$TMP"; fail "unexpected $CFG format"; }
  $SUDO cp "$TMP" "$CFG" && $SUDO chmod 644 "$CFG" || { rm -f "$TMP"; fail "write $CFG"; }
  rm -f "$TMP"
  CHANGED=1
  say "Added Gamate to EmulationStation (backup: $BACKUP)"
fi

say "== done"
sync
sleep 3
[ -n "$CHANGED" ] && $SUDO systemctl restart emulationstation
exit 0
