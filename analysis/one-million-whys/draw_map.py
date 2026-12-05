"""Draw the room graph using the backgrounds rendered into atlas.png."""
import argparse
from collections import defaultdict
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from decode import START, load_rom, room_rows


HERE = Path(__file__).resolve().parent
GRID = """
.. .. .. .. 05 06 .. .. .. ..
.. .. 19 00 04 07 0D 0F .. ..
16 17 18 02 03 .. 0C 0E .. ..
15 1A 1B 08 1D 0A 0B 14 .. ..
21 22 23 1C 2A 1E 1F 20 .. ..
24 4F 50 25 26 27 28 .. .. ..
31 35 3B 3C 09 2B 2C 2F .. 49
32 .. .. .. 3D 3E 2D 2E 46 48
.. .. .. 40 41 42 43 44 45 47
"""
ANNEX = """
01 29 30 .. 11 10 .. 33 34 ..
.. .. .. .. 13 12 .. .. .. ..
.. .. 36 37 38 39 3A .. .. ..
.. 3F 4A 4B 4C 4D 4E 51 .. ..
"""
W, H = 146, 117
LEFT, TOP, ANNEX_TOP = 40, 155, 1300
CARD_W, CARD_H = 116, 94
PAPER = "#f6f5f0"
INK = "#20302a"
LINE = "#6b8074"
BLUE = "#255c85"
OCHRE = "#8b4d21"
ARROWS = ("↑", "↓", "←", "→", "*")


def font(size, bold=False):
    family = "segoeuib.ttf" if bold else "segoeui.ttf"
    return ImageFont.truetype(family, size)


def positions():
    points = {}
    for grid, top in ((GRID, TOP), (ANNEX, ANNEX_TOP)):
        for y, row in enumerate(grid.strip().splitlines()):
            for x, label in enumerate(row.split()):
                if label != "..":
                    points[int(label, 16)] = (LEFT + x * W, top + y * H)
    assert set(points) == set(range(82))
    return points


def thumbnail(atlas, room):
    x = room % 9 * 166 + 3
    y = room // 9 * 124 + 17
    return atlas.crop((x, y, x + 160, y + 103)).resize((CARD_W, 75), Image.Resampling.LANCZOS)


def arrow(draw, start, end, color, width=3):
    sx, sy = start
    ex, ey = end
    draw.line((sx, sy, ex, ey), fill=color, width=width)
    length = max(abs(ex - sx), abs(ey - sy))
    dx, dy = (ex - sx) / length, (ey - sy) / length
    draw.polygon(((ex, ey), (ex - 8 * dx + 4 * dy, ey - 8 * dy - 4 * dx),
                  (ex - 8 * dx - 4 * dy, ey - 8 * dy + 4 * dx)), fill=color)


def draw_map(rows, atlas, output):
    xy = positions()
    deltas = ((0, -H), (0, H), (-W, 0), (W, 0))
    links = defaultdict(list)
    for source, row in enumerate(rows):
        for direction, target in enumerate(row[:5]):
            if target != 255:
                links[tuple(sorted((source, target)))].append((source, direction, target))
    plot = Image.new("RGB", (1530, 2145), PAPER)
    draw = ImageDraw.Draw(plot)
    draw.text((40, 30), "One Million Whys", fill=INK, font=font(46, True))
    draw.text((42, 94), "Карта кампании  ·  81 игровой экран  ·  точка старта 26",
              fill=LINE, font=font(25))
    draw.text((42, 1223), "Ответвления, интерьеры и финал", fill=INK, font=font(27, True))
    draw.text((42, 1260), "Координаты условные. Направление выхода указано рядом с номерами переходов.",
              fill=LINE, font=font(19))

    badges = defaultdict(list)
    remote = []
    for (a, b), entries in sorted(links.items()):
        local = all(direction < 4 and
                    tuple(v - u for u, v in zip(xy[src], xy[dst])) == deltas[direction]
                    for src, direction, dst in entries)
        if not local:
            number = len(remote) + 1
            remote.append(entries)
            for room in (a, b):
                badges[room].append((number, any(edge[1] == 4 for edge in entries)))
            continue
        x, y = xy[a]
        u, v = xy[b]
        if x == u:
            top, bottom = sorted((y, v))
            start, end = (x + CARD_W // 2, top + CARD_H), (x + CARD_W // 2, bottom)
            order = a if y == top else b
        else:
            left, right = sorted((x, u))
            start, end = (left + CARD_W, y + CARD_H // 2), (right, y + CARD_H // 2)
            order = a if x == left else b
        if len(entries) == 1:
            if order != entries[0][0]:
                start, end = end, start
            arrow(draw, start, end, LINE)
        else:
            draw.line((start, end), fill=LINE, width=3)

    x, y = xy[0x4E]
    u, _ = xy[0x51]
    arrow(draw, (x + CARD_W, y + CARD_H // 2), (u, y + CARD_H // 2), OCHRE)

    for room, (x, y) in xy.items():
        accent = "#176448" if room == START else OCHRE if room == 0x51 else INK
        plot.paste(thumbnail(atlas, room), (x, y + 19))
        draw.rectangle((x, y, x + CARD_W, y + 19), fill=accent)
        draw.rectangle((x, y, x + CARD_W, y + CARD_H), outline=accent)
        label = f"{room:02X}"
        if room == START:
            label += "  СТАРТ"
        elif room == 0x51:
            label += "  ФИНАЛ"
        draw.text((x + 5, y), label, fill="white", font=font(14, True))
        for index, (tag, special) in enumerate(badges[room]):
            width = 21
            right = x + CARD_W - 3 - index * (width + 2)
            draw.rounded_rectangle((right - width, y + 22, right, y + 40), radius=3,
                                   fill=OCHRE if special else BLUE)
            draw.text((right - width / 2, y + 22), str(tag), fill="white",
                      anchor="mt", font=font(12, True))

    y = 1790
    draw.text((42, y), "Переходы по номерным меткам", fill=INK, font=font(26, True))
    draw.text((42, y + 39), "Стрелка — направление выхода.   * — особый выход.   Линия без стрелки — проход в обе стороны.",
              fill=LINE, font=font(19))
    for i, entries in enumerate(remote):
        x = 43 + 295 * (i % 5)
        y = 1873 + 34 * (i // 5)
        color = OCHRE if any(edge[1] == 4 for edge in entries) else BLUE
        draw.rounded_rectangle((x, y, x + 25, y + 23), radius=4, fill=color)
        draw.text((x + 13, y + 1), str(i + 1), fill="white", anchor="mt", font=font(15, True))
        tags = "   ".join(f"{src:02X} {ARROWS[direction]} {dst:02X}"
                          for src, direction, dst in entries)
        draw.text((x + 32, y - 1), tags, fill=INK, font=font(18))
    foot = 1881 + 34 * ((len(remote) + 4) // 5)
    assert foot + 60 < plot.height
    draw.text((43, foot), "Случайные переносы по сценарию перечислены отдельно. Кадры показаны без героя и диалогов.",
              fill=LINE, font=font(18))
    plot.crop((0, 0, plot.width, foot + 57)).save(output, optimize=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("rom", type=Path)
    parser.add_argument("--atlas", type=Path, default=HERE / "atlas.png")
    parser.add_argument("--output", type=Path, default=HERE / "map.png")
    args = parser.parse_args()
    with Image.open(args.atlas) as atlas:
        draw_map(room_rows(load_rom(args.rom)), atlas, args.output)


if __name__ == "__main__":
    main()
