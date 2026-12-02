"""Reproduce the rules probes and generate screenshots, states and a text log."""
import argparse
import csv
import os
from pathlib import Path

from probe import Probe, WORK, sheet


SPECIAL = {0x28: "Fight", 0x29: "Super Market", 0x2a: "Event"}


def cart(data, bank, address, count):
    base = 0x6000 if address < 0xa000 else 0xa000
    offset = bank * 0x4000 + address - base
    return data[offset:offset + count]


def route(p, path):
    ids = cart(p.rom, 1, 0xc0ff, 40)
    xy = cart(p.rom, 0, 0x674b, 80)
    prices = cart(p.rom, 1, 0xc128, 24)
    with path.open("w", newline="", encoding="utf-8") as file:
        writer = csv.writer(file, delimiter="\t")
        writer.writerow(("step", "x", "y", "id_hex", "tile", "land", "house", "hotel"))
        for step, tile in enumerate(ids):
            if tile in SPECIAL:
                name = SPECIAL[tile]
                amounts = ("", "", "")
            else:
                name = cart(p.rom, 6, 0xa424 + 12 * tile, 11).decode().strip()
                price = prices[tile] * 10
                amounts = (price, price * 4 // 10, price * 4 // 10) if tile else ("", "", "")
            writer.writerow((step, *xy[2 * step:2 * step + 2], f"{tile:02x}", name, *amounts))


def money(ram, player):
    start = 0x242 + 3 * player
    return sum(value * 100**i for i, value in enumerate(ram[start:start + 3]))


def set_money(p, player, amount):
    for i in range(3):
        p.poke(0x242 + 3 * player + i, amount // 100**i % 100)


def solo_setup(p, capture):
    p.run(500)
    capture("language")
    for tag in ("mode", "character", "capital", "roulette"):
        p.tap("T", 100)
        capture(tag)
        if tag != "roulette":
            p.tap("B", 100)
    for i in range(7):
        p.tap("B" if i % 2 == 0 else "A", 120)
        if i == 3:
            assert p.memory()[0x20b] == 5
            before_map = p.snap()
    assert p.memory()[0x20b:0x20d] == bytes((8, 0))
    assert p.memory()[0x21f] == 3
    capture("australia-map")
    return p.snap(), before_map


def check_solo(p, capture):
    arrival, before_map = solo_setup(p, capture)

    def buttons(keys, wait=45):
        for key in keys:
            p.tap(key, wait)

    def land(tile=3, balance=3000, plots=(), delay=95, card=None, player=0):
        p.load(arrival)
        p.run(12)
        p.poke(0x21f, tile)
        p.poke(0x22f, player)
        p.poke(0x209, player)  # Solo checkpoint selected Van for player 1.
        set_money(p, player, balance)
        for plot_id, property_byte in plots:
            p.poke(0x3db + plot_id, property_byte)
        for owner in range(2):
            buildings = [value & 0x0f for _, value in plots if ((value >> 6) & 1) == owner]
            start = 0x254 + 6 * owner
            p.poke(start, len(buildings))
            p.poke(start + 1, sum(level for level in buildings if level < 4))
            p.poke(start + 2, buildings.count(4))
        if card is not None:
            p.dll.force_a(1, 0xb4f3, card)
        if player == 0:
            p.tap("B", delay)
        else:
            p.run(delay)
        p.dll.force_a(0, 0, 0)

    # Unmodified first landing and real controller input for a purchase.
    p.load(arrival)
    p.run(12)
    p.tap("B", 95)
    capture("australia-land")
    buttons("DA")
    capture("inventory")
    p.tap("A", 170)
    buttons("RAA", 65)
    assert money(p.memory(), 0) == 1600
    assert p.memory()[0x3de] == 0x80
    capture("australia-bought")

    for houses in range(5):
        land(balance=9000, plots=((3, 0x80 + houses),), delay=180)
        buttons("RA")
        capture(f"build-menu-{houses}")
        p.tap("A", 110)
        assert p.memory()[0x3de] == 0x80 + min(houses + 1, 4)
        assert money(p.memory(), 0) == (8440 if houses < 4 else 9000)

    for level, fee in enumerate((280, 420, 560, 700, 840)):
        land(plots=((3, 0xc0 + level),))
        p.run(420)
        assert money(p.memory(), 0) == 3000 - fee
        assert money(p.memory(), 1) == 3000 + fee
        capture(f"rent-level-{level}")

    for i, (price, address, quantity) in enumerate(((500, 0x259, 6),
                                                     (200, 0x258, 4),
                                                     (800, 0x257, 1))):
        land(7)
        buttons("RA")
        capture(f"market-item-{i}")
        buttons("R" * i + "A", 70)
        assert p.memory()[address] == quantity
        assert money(p.memory(), 0) == 3000 - price

    for name, keys, hp, stock in (("knife", "UA", 197, (0, 1)),
                                  ("gun", "URA", 198, (1, 0)),
                                  ("fists", "DRA", 195, (1, 1)),
                                  ("leave", "DA", 200, (1, 1))):
        land(4)
        p.poke(0x258, 1)
        p.poke(0x259, 1)
        buttons(keys, 65)
        p.run(490)
        assert p.memory()[0x263] == hp
        assert tuple(p.memory()[0x258:0x25a]) == stock
        capture(f"fight-{name}")

    land(4)
    capture("fight-menu")
    for _ in range(5):
        buttons("DRA", 65)
        p.run(490)
    assert money(p.memory(), 0) == 3800
    assert p.memory()[0x263] == 180
    capture("fight-reward")

    for steps, payout in ((1, 0), (2, 2000)):
        p.load(before_map)
        p.run(1)
        p.poke(0x21f, 39)
        p.poke(0x223, 216)
        p.poke(0x224, 152)
        p.poke(0x20c, steps)
        p.run(700)
        p.tap("B", 80)
        assert p.memory()[0x21f] == steps - 1
        assert money(p.memory(), 0) == 3000 + payout
        capture(f"station-{steps}-steps")

    deltas = (-300, -500, 0, 300, 300, 500, -500, 300,
              500, 0, 800, -800, 200, -500, -500, 300)
    for i, delta in enumerate(deltas):
        land(9, card=i)
        buttons("RDA", 300)
        capture(f"card-{i:02d}")
        p.run(1175)
        assert money(p.memory(), 0) == 3000 + delta, (i, p.memory()[0x242:0x245])
        assert p.memory()[0x257] == int(i == 2)
        assert bool(p.memory()[0x274]) == (i == 9)
        if i == 9:
            jail_turns = []
            for _ in range(500):
                ram = p.memory()
                state = (ram[0x274], ram[0x22f])
                if not jail_turns or jail_turns[-1] != state:
                    jail_turns.append(state)
                if not state[0]:
                    break
                p.run(30)
            assert jail_turns == [(2, 1), (3, 1), (4, 1), (5, 1), (0, 0)], jail_turns
            capture("after-jail")

    land(9, card=1)
    p.tap("A", 360)
    assert money(p.memory(), 0) == 3000
    capture("event-skipped")

    land(9, card=9)
    p.poke(0x257, 1)
    buttons("RDA", 300)
    p.run(1175)
    assert p.memory()[0x257] == p.memory()[0x274] == 0
    capture("release-document-used")

    land(balance=0, plots=((2, 0x80), (3, 0xc0)))
    p.run(350)
    p.tap("A", 100)
    capture("sale-offer")
    buttons("RAR", 75)
    p.tap("A", 1300)
    assert p.memory()[0x3dd] == 0
    assert money(p.memory(), 0) == 220
    assert money(p.memory(), 1) == 3280
    capture("sold-to-bank")

    land(balance=0, plots=((3, 0xc0),))
    p.run(3000)
    assert p.memory()[0x27a] == 1
    capture("defeat")
    p.tap("T", 300)
    assert p.memory()[0x20b] == 0
    land(balance=0, plots=((3, 0x80),), player=1)
    p.run(3505)
    assert p.memory()[0x27a] == 1
    capture("victory")

    land(4)
    p.poke(0x263, 5)
    buttons("DRA", 65)
    p.run(1700)
    assert p.memory()[0x263] == 0 and p.memory()[0x27a] == 1
    capture("zero-hp")
    land(4)
    p.poke(0x263, 4)
    buttons("DRA", 65)
    p.run(450)
    assert p.memory()[0x263] == 255 and p.memory()[0x27a] == 0
    capture("hp-underflow")


def check_link(p, capture):
    p.run(500)
    for key in ("T", "D"):
        p.tap(key, 80, key)
    p.tap("T", 300)
    assert [p.memory(i)[0x111] for i in range(2)] == [1, 2]
    capture("link-characters")
    p.tap("T", 80)
    p.tap("D", 60)
    p.tap("", 60, "D")
    p.tap("", 60, "D")
    capture("link-capital")
    p.tap("T", 220)
    assert [money(p.memory(i), player) for i in range(2) for player in range(2)] == [5000] * 4
    capture("link-roulette-1")
    for _ in range(9):
        p.tap("B", 130)
    assert [p.memory(i)[0x22f] for i in range(2)] == [1, 1]
    capture("link-roulette-2")
    for _ in range(9):
        p.tap("", 130, "B")
    assert [p.memory(i)[0x22f] for i in range(2)] == [0, 0]
    assert all(p.memory(0)[i] == p.memory(1)[i] for i in (0x220, 0x221, 0x242, 0x245))
    assert p.memory()[0x220] and p.memory()[0x221]
    capture("link-two-turns")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name", help="new directory name under build/fortune-n-luck")
    parser.add_argument("--bios", choices=("umc", "bit"), default="umc")
    parser.add_argument("--link", action="store_true")
    args = parser.parse_args()
    if Path(args.name).name != args.name or args.name in (".", ".."):
        parser.error("use a single directory name")
    folder = WORK / args.name
    folder.mkdir()
    p = Probe(linked=args.link, bios=args.bios)
    shots = []

    def capture(name):
        (folder / f"{name}.state").write_bytes(p.snap())
        for i in range(2 if args.link else 1):
            (folder / f"{name}-{i}.ram.bin").write_bytes(p.memory(i))
            frame = p.screen(i)
            frame.save(folder / f"{name}-{i}.png")
            shots.append((name + (f" P{i+1}" if args.link else ""), frame))
        ram = p.memory()
        print(f"{p.dll.counter():5} {name:24} turn={ram[0x22f]} "
              f"position={ram[0x21f]:2} cash={money(ram, 0)}/{money(ram, 1)} "
              f"HP={ram[0x263]}/{ram[0x264]} jail={ram[0x274]} end={ram[0x27a]}", flush=True)

    route(p, folder / "route.tsv")
    (check_link if args.link else check_solo)(p, capture)
    sheet(folder / "screens.png", shots, 6)
    p.dll.coverage(os.fsencode(folder / "executed.coverage.bin"))
    print("All checks passed.")


if __name__ == "__main__":
    main()
