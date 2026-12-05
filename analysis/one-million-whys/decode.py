"""Audit the K1-001 campaign from a local .bin or No-Intro .zip."""
import argparse
from collections import Counter
from hashlib import sha1
from pathlib import Path
from struct import unpack_from
from zipfile import ZipFile


ROM_SHA1 = "beae4f3365031f4e8ae192a5e6d27a28979ef84b"
PHARAOH_SHA1 = "a1b2846613341fe7d92e4ceb40e5525fce5c1cdd"
ROOMS = range(0x51)
START = 0x26
BANK_SIZE = 0x4000
ENGLISH = ((24, 16, 0x90), (25, 20, 0x98), (26, 23, 0xB6), (27, 22, 0x64))
BONUS_STAGES = (0x00, 0x10, 0x1E, 0x2B, 0x33)


def load_rom(path, digest=ROM_SHA1):
    if path.suffix.casefold() == ".zip":
        with ZipFile(path) as archive:
            name, = (name for name in archive.namelist() if name.lower().endswith(".bin"))
            rom = archive.read(name)
    else:
        rom = path.read_bytes()
    if sha1(rom).hexdigest() != digest:
        raise ValueError(f"Unexpected ROM checksum for {path.name}")
    return rom


def bank(rom, number):
    return rom[number * BANK_SIZE:(number + 1) * BANK_SIZE]


def word(data, address):
    return unpack_from("<H", data, address - 0xA000)[0]


def room_rows(rom):
    table = 0x7493 - 0x6000
    end = table + 26 * len(ROOMS)
    assert rom[end:end + 3] == bytes.fromhex("8d 04 02")
    rows = [rom[offset:offset + 26] for offset in range(table, end, 26)]
    assert all(value in ROOMS or value == 0xFF for row in rows for value in row[:5])
    return rows


def reachable(rows, slots):
    pending = [START]
    visited = {START}
    while pending:
        for target in rows[pending.pop()][:slots]:
            if target != 0xFF and target not in visited:
                pending.append(target)
                visited.add(target)
    return visited


def english_questions(rom):
    records, indexed = Counter(), Counter()
    counts = []
    for number, rooms, first in ENGLISH:
        data = bank(rom, number)
        # This contiguous pointer area follows the per-room directory.
        refs = set(unpack_from("<" + "H" * ((first - 2 * rooms) // 2), data, 2 * rooms))
        found = {}
        for offset in range(first, len(data) - 8):
            width, height, x, y, correct, last = data[offset:offset + 6]
            if not (8 <= width <= 28 and 2 <= height <= 14 and x in (8, 16, 24)
                    and y in (8, 16) and correct <= last <= 4):
                continue
            start = offset + 6
            end = data.find(b"\xfe", start, start + 254)
            if end < 0:
                continue
            question = data[start:end]
            if not question.endswith(b"/") or question.count(b"/") < 2:
                continue
            first_answer = unpack_from("<H", data, end + 1)[0] - 0xA000
            if end + 5 <= first_answer <= end + 161:
                found[0xA000 + offset] = question
        assert refs <= found.keys()
        counts.append((number, len(found), len(refs)))
        records.update(found.values())
        indexed.update(found[address] for address in refs)
    return counts, records, indexed


def chinese_line(rom, room, line):
    data = bank(rom, 5 if room < 0x26 else 14)
    local_room = room if room < 0x26 else room - 0x26
    table = word(data, 0xA000 + 2 * local_room)
    offset = word(data, table + 2 * line) - 0xA000
    count = data[offset] & 127
    for position in range(offset + 1, offset + 1 + 2 * count, 2):
        index, selector = data[position:position + 2]
        if selector < 128:
            font = bank(rom, (6, 8, 11)[selector // 2])
            address = 0xC000 if selector & 1 else 0xA000
        else:
            font = bank(rom, 15)
            address = word(font, 0xDFF0)
        start = address - 0xA000 + 32 * index
        glyph = font[start:start + 32]
        assert len(glyph) == 32
        if len(set(glyph)) > 1:
            yield glyph


def chinese_questions(rom):
    data = bank(rom, 9)
    records = set()
    sequences = Counter()
    pairings = set()
    for room in ROOMS:
        directory = word(data, 0xA00F + 2 * room)
        first = word(data, directory)
        for entry in range(directory, first, 2):
            address = word(data, entry)
            records.add(address)
            start = address - 0xA000 + 8
            end = data.index(0xFE, start)
            key = tuple(glyph for line in data[start:end]
                        for glyph in chinese_line(rom, room, line))
            sequences[key] += 1
            pairings.add((address, key))
    return records, sequences, pairings


def bonus_backgrounds(rom):
    backgrounds = []
    for room in range(BONUS_STAGES[-1]):
        layout = unpack_from("<H", rom, 0x171 + 2 * room)[0]
        strips = []
        for pointer in unpack_from("<19H", rom, layout - 0x6000):
            position = pointer - 0x6000
            pixels = bytearray()
            while rom[position] != 255:
                value, count = rom[position:position + 2]
                pixels.extend(bytes([value]) * count)
                position += 2
            strips.append(bytes(pixels))
        backgrounds.append(tuple(strips))
    return backgrounds


def write_connections(path, rows):
    def room_id(value):
        return "—" if value == 0xFF else f"`{value:02X}`"

    lines = [
        "# Screen transitions",
        "",
        "Directions are relative to the source screen. The last column holds "
        "the fifth exit from the room record. Scripted warps and the jump from "
        "`4E` to the final scene `51` are handled separately in code.",
        "",
        "| Screen | ↑ | ↓ | ← | → | Special exit |",
        "| --- | --- | --- | --- | --- | --- |",
    ]
    for room, row in enumerate(rows):
        lines.append("| " + " | ".join(room_id(value) for value in (room, *row[:5])) + " |")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("--connections", type=Path)
    parser.add_argument("--pharaoh", type=Path, help="Local C1-012 .bin or No-Intro .zip")
    args = parser.parse_args()
    rom = load_rom(args.rom)
    rows = room_rows(rom)
    print(f"Campaign rooms: {len(rows)}")
    for slots in (4, 5):
        links = sum(value != 255 for row in rows for value in row[:slots])
        print(f"Slots 0-{slots - 1}: {links} directed links, {len(reachable(rows, slots))} reachable rooms")
    counts, english, indexed = english_questions(rom)
    for number, stored, refs in counts:
        print(f"English bank {number}: {stored} stored records, {refs} with pointers")
    print(f"English total: {english.total()} records, {len(english)} distinct prompts")
    print(f"English indexed: {indexed.total()} records, {len(indexed)} distinct prompts")
    chinese, sequences, pairings = chinese_questions(rom)
    print(f"Chinese: {len(chinese)} records, {sequences.total()} room slots, "
          f"{len(pairings)} record/bitmap pairs, {len(sequences)} distinct glyph sequences")
    bonus_rom = rom[-2 * BANK_SIZE:]
    bonus = bonus_backgrounds(bonus_rom)
    lengths = [end - start for start, end in zip(BONUS_STAGES, BONUS_STAGES[1:])]
    print(f"Bonus: {len(bonus)} sections, stage lengths {lengths}")
    if args.pharaoh:
        pharaoh = load_rom(args.pharaoh, PHARAOH_SHA1)
        matches = sum(a == b for a, b in zip(bonus, bonus_backgrounds(pharaoh)))
        print(f"Pharaoh Revenger: {matches}/{len(bonus)} identical decoded backgrounds")
        print(f"Embedded program SHA-1: {sha1(bonus_rom).hexdigest()}")
    if args.connections:
        write_connections(args.connections, rows)


if __name__ == "__main__":
    main()
