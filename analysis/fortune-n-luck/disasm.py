"""Bank-aware 6502 listings from an address range or probe coverage."""
import argparse
import re
from pathlib import Path

from probe import ROOT, ROM_SHA1, image_data


MODES = {
    "aba": ("$%04X", 3), "abx": ("$%04X,X", 3), "aby": ("$%04X,Y", 3),
    "ind": ("($%04X)", 3), "adr": ("$%04X", 3), "imm": ("#$%02X", 2),
    "idx": ("($%02X,X)", 2), "idy": ("($%02X),Y", 2), "zpg": ("$%02X", 2),
    "zpx": ("$%02X,X", 2), "zpy": ("$%02X,Y", 2), "rel": ("$%04X", 2),
    "acc": ("A", 1), "imp": ("", 1), "non": ("", 1),
}


def opcode_table():
    code = (ROOT / "src" / "cpu_ops.inc").read_text()
    decode = re.search(r"decode\[256\]=\{(.*?)\};", code, re.S)[1]
    names = {int(number): name for number, name in
             re.findall(r"case (\d+): /\* (\w+) \*/", code)}
    return [names[int(number)].rsplit("_", 1) for number in re.findall(r"\d+", decode)]


def instruction(rom, table, bank, pc):
    offset = bank * 0x4000 + pc - (0x6000 if pc < 0xa000 else 0xa000)
    data = rom[offset:offset + 3]
    mnemonic, mode = table[data[0]]
    fmt, length = MODES[mode]
    operand = int.from_bytes(data[1:length], "little")
    if mode == "rel":
        operand = pc + 2 + int.from_bytes(data[1:2], "little", signed=True)
    assembly = mnemonic.upper() + " " + (fmt % operand if length > 1 else fmt)
    return length, f"{bank}:{pc:04X}  {data[:length].hex(' '):8}  {assembly.rstrip()}"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("addresses", nargs="*", help="bank, start and exclusive end in hex")
    parser.add_argument("--coverage", type=Path, action="append", default=[])
    args = parser.parse_args()
    rom, table = image_data(ROM_SHA1), opcode_table()
    if args.coverage and not args.addresses:
        seen = bytearray(9 * 65536)
        for path in args.coverage:
            data = path.read_bytes()
            if len(data) != len(seen):
                parser.error(f"unexpected coverage size in {path}")
            for i, visited in enumerate(data):
                seen[i] |= visited
        for bank in range(8):
            for pc in range(0x6000 if bank == 0 else 0xa000, 0xe000):
                if seen[bank * 65536 + pc]:
                    print(instruction(rom, table, bank, pc)[1])
        return
    if len(args.addresses) != 3 or args.coverage:
        parser.error("use three hex addresses or --coverage")
    bank, pc, end = (int(value, 16) for value in args.addresses)
    if not (0 <= bank <= 7 and 0x6000 <= pc < end <= 0xe000):
        parser.error("address range is outside the cartridge")
    if not (end <= 0xa000 and bank == 0 or pc >= 0xa000):
        parser.error("use one CPU window at a time")
    while pc < end:
        length, listing = instruction(rom, table, bank, pc)
        print(listing)
        pc += length


if __name__ == "__main__":
    main()
