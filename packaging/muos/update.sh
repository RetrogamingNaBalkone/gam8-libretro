#!/bin/sh
# Archive Manager runs this once after it extracts Gam8.muxupd to /.
# It installs the Gam8 and Gam82P cores and registers a Gamate system in the
# layout of the running muOS release: 2601 (Jacaranda), 2606 (Andromeda) or
# 2612 (Supernova).
STAGE=/opt/gam8-install
SYSTEM="Bit Corporation Gamate"

# shellcheck disable=SC1091
[ -r /opt/muos/script/var/func.sh ] && . /opt/muos/script/var/func.sh >/dev/null 2>&1
SHARE="${MUOS_SHARE_DIR:-/opt/muos/share}"
STORE="${MUOS_STORE_DIR:-/run/muos/storage}"

say() { printf 'Gam8: %s\n' "$*"; }

cleanup() {
	rm -rf "$STAGE"
	# muOS 2601 extracts the archive checksum list to / as well.
	grep -q ' opt/gam8-install/' /manifest.sha256 2>/dev/null && rm -f /manifest.sha256
}

fail() {
	say "ERROR: $*"
	cleanup
	exit 1
}

install_cores() {
	mkdir -p "$1" || fail "create $1"
	cp "$SRC"/gam8_libretro.so "$SRC"/gam82p_libretro.so "$1"/ || fail "copy cores to $1"
	chmod 755 "$1"/gam8_libretro.so "$1"/gam82p_libretro.so
	say "Cores installed to $1"
}

# muOS 2601 lists each system as a folder with global.ini and one ini per core.
install_assign() {
	DEST="$1/$SYSTEM"
	mkdir -p "$DEST" || fail "create $DEST"
	cp "$STAGE"/assign/*.ini "$DEST"/ || fail "copy core assignment to $DEST"
	say "Gamate system added to $1"
}

refresh() {
	for SCRIPT in assign catalogue; do
		/opt/muos/script/system/$SCRIPT.sh >/dev/null 2>&1 ||
			say "WARNING: $SCRIPT.sh failed, it runs again at the next boot"
	done
}

ARCH="$(uname -m)"
SRC="$STAGE/$ARCH"
[ -f "$SRC/gam8_libretro.so" ] || fail "no Gam8 build for $ARCH"

if [ -f /opt/muos/script/var/manifest.sh ]; then
	# 2612: one definition file per system. Files in the user folder add
	# systems to the bundled ones and survive system updates.
	install_cores "$SHARE/core"
	DEST="$STORE/info/manifest/core/Portable Consoles"
	mkdir -p "$DEST" || fail "create $DEST"
	cp "$STAGE/$SYSTEM.json" "$DEST/" || fail "copy core definition to $DEST"
	say "Gamate system added to $DEST"
	refresh
elif [ -f "$SHARE/info/manifest/core.json" ]; then
	# 2606: every system lives in one core.json. A copy in the user folder,
	# made by the core assignment editor, replaces the bundled file, so the
	# system is added to each copy that exists.
	install_cores "$SHARE/core"
	ENTRY="$STAGE/entry.json"
	jq --arg n "$SYSTEM" '{name: $n, namespace: "Portable Consoles"} + del(.runtime)
		| .libretro |= map_values(del(.config))' "$STAGE/$SYSTEM.json" >"$ENTRY" ||
		fail "prepare the core definition"
	for CORE_JSON in "$SHARE/info/manifest/core.json" "$STORE/info/manifest/core.json"; do
		[ -f "$CORE_JSON" ] || continue
		jq --arg n "$SYSTEM" --slurpfile e "$ENTRY" '.[$n] = $e[0]' "$CORE_JSON" >"$CORE_JSON.gam8" &&
			mv -f "$CORE_JSON.gam8" "$CORE_JSON" || {
			rm -f "$CORE_JSON.gam8"
			fail "add the system to $CORE_JSON"
		}
		say "Gamate system added to $CORE_JSON"
	done
	refresh
elif [ -d "$SHARE/info/assign" ]; then
	# 2601 keeps one folder of ini files per system on internal storage.
	install_cores "$SHARE/core"
	install_assign "$SHARE/info/assign"
	refresh
else
	fail "unsupported muOS release, use 2601, 2606 or 2612"
fi

cleanup
say "Put a Gamate BIOS into MUOS/bios and games into ROMS/Gamate"
sync
exit 0
