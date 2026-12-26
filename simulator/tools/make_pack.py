#!/usr/bin/env python3
"""Builds the art pack: the pictures and large fonts a board keeps outside its firmware.

The firmware reads the pack in place from its own area of flash (ASSETS.md). A pack holds
named entries; which ones depends on the kind of board:

  handheld   art, city, cjk2x
  viewer     art, city, cjk1x, cjk1xm, cjkview
  all        everything (the simulator)

Layout, little-endian:
  0   "BIRBPACK"
  8   u16 format (1), u16 entry count
  12  u32 length of the whole pack
  16  8 bytes: the pack's id, the start of the SHA-256 of everything from byte 32 on
  24  8 bytes, zero
  32  one 16-byte record per entry: 8-byte name padded with zeros, u32 offset, u32 length
  ..  the entries, each starting on a multiple of four

art     u16 sheets, u16 zero, then per sheet: u16 width, height, cell width, cell height,
        u32 cells, u32 offset of its table. A table has cells + 1 u32 offsets, one per cell
        in reading order and one past the last. Offsets count from the start of the entry.
        A cell is its pixels in reading order, run-length packed. Each pixel is five bits:
        tone (0 black .. 3 paper) | covered << 2 | ink << 3 | mask << 4 (see make_art.py).
        A byte below 0xE0 is (run - 1) << 5 | pixel, for runs of 1 to 7. A byte from 0xE0
        is a run of (byte & 31) + 8 of the pixel in the byte after it.

city    u16 tiles, u16 zero, then per tile: u16 width, height, frames, zero, u32 offset of
        its table. A table has frames * height + 1 u32 offsets, one per row. A row is
        bytes of (run - 1) << 4 | code, the 4-bit codes of ui/city/big_city.c.

cjk*    the glyph bitmap of that font, exactly as in its .c file under ui/fonts.

Usage: make_pack.py <kind> <repo root> <out dir>
Writes pack.bin, px_pack_want.h (the id this build expects) and big_city_tables.inc.
"""
import hashlib, os, re, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_art import read_png, TONES

KINDS = {
    'handheld': ['art', 'city', 'cjk2x'],
    'viewer': ['art', 'city', 'cjk1x', 'cjk1xm', 'cjkview'],
    'all': ['art', 'city', 'cjk1x', 'cjk1xm', 'cjk2x', 'cjkview'],
}
FONTS = {'cjk1x': 'px_font_cjk_1x.c', 'cjk1xm': 'px_font_cjk_1x_more.c', 'cjk2x': 'px_font_cjk_2x.c', 'cjkview': 'px_font_cjk_view.c'}


def runs(values):
    """Yields (value, length) for each run."""
    i, n = 0, len(values)
    while i < n:
        j = i + 1
        while j < n and values[j] == values[i]: j += 1
        yield values[i], j - i
        i = j


def pack_cell(pixels):
    out = bytearray()
    for v, n in runs(pixels):
        while n:
            if n >= 8:
                k = min(n, 39); out += bytes((0xE0 | (k - 8), v))
            else:
                k = n; out.append((k - 1) << 5 | v)
            n -= k
    return out


def pack_row(codes):
    out = bytearray()
    for v, n in runs(codes):
        while n:
            k = min(n, 16); out.append((k - 1) << 4 | v); n -= k
    return out


def table_entry(count_fmt, heads, blobs_per_head):
    """Lays out: a head record per item, then each item's offset table and data."""
    head_size = struct.calcsize(count_fmt[1])
    out = bytearray(struct.pack(count_fmt[0], len(heads), 0)) + bytearray(head_size * len(heads))
    for i, (head, blobs) in enumerate(zip(heads, blobs_per_head)):
        while len(out) % 4: out.append(0)
        table = len(out)
        out += bytearray(4 * (len(blobs) + 1))
        for j, b in enumerate(blobs):
            struct.pack_into('<I', out, table + 4 * j, len(out)); out += b
        struct.pack_into('<I', out, table + 4 * len(blobs), len(out))
        struct.pack_into(count_fmt[1], out, 4 + head_size * i, *head, table)
    return out


def art_entry(root):
    art = f"{root}/assets/art"
    header = open(f"{art}/pixeon_emoji.h").read()
    sheets = re.findall(r'\{"(sheets/[^"]+)","(mono/[^"]+)","(masks/[^"]+)",(\d+),(\d+),(\d+),(\d+)\}', header)
    assert sheets, 'no sheets found in pixeon_emoji.h'
    heads, blobs = [], []
    for color, ink, mask, cw, ch, cols, rows in sheets:
        cw, ch, cols, rows = int(cw), int(ch), int(cols), int(rows)
        w, h, px = read_png(f"{art}/{color}")
        assert w == cw * cols and h == ch * rows, color
        _, _, ink_px = read_png(f"{art}/{ink}")
        _, _, mask_px = read_png(f"{art}/{mask}")
        code = []
        for y in range(h):
            line = []
            for x in range(w):
                r, g, b, a = px[y][x]
                assert a in (0, 255) and (a == 0 or (r, g, b) in TONES), f"{color}: colour outside the palette"
                v = (TONES[(r, g, b)] | 4) if a else 3
                if ink_px[y][x][3]: v |= 8
                if mask_px[y][x][3]: v |= 16
                line.append(v)
            code.append(line)
        cells = []
        for r in range(rows):
            for c in range(cols):
                cells.append(pack_cell([code[r * ch + y][c * cw + x] for y in range(ch) for x in range(cw)]))
        heads.append((w, h, cw, ch, len(cells))); blobs.append(cells)
    return table_entry(('<HH', '<HHHHII'), heads, blobs)


def c_bytes(text, name):
    m = re.search(r'\b' + name + r'\[\w*\]\s*=\s*\{(.*?)\};', text, re.S)
    assert m, name + ' not found'
    body = re.sub(r'/\*.*?\*/', '', m.group(1), flags=re.S)
    return bytes(int(t, 0) for t in re.findall(r'0[xX][0-9a-fA-F]+|\d+', body))


def city_entry(root, out_dir):
    text = open(f"{root}/assets/city/big_city_data.inc").read()
    tiles = re.search(r'static const Tile tiles\[\] = \{(.*?)\n\};', text, re.S)
    heads, blobs = [], []
    for name, w, h in re.findall(r'\{(\w+),(\d+),(\d+)\}', tiles.group(1)):
        w, h = int(w), int(h)
        assert w <= 240, name + ': wider than the row buffer in big_city.c'
        data = c_bytes(text, name)
        pitch = (w * h + 1) // 2
        assert len(data) % pitch == 0, name
        frames, rows = len(data) // pitch, []
        for f in range(frames):
            for y in range(h):
                row = []
                for x in range(w):
                    i = y * w + x
                    row.append((data[pitch * f + i // 2] >> (0 if i % 2 else 4)) & 15)
                rows.append(pack_row(row))
        heads.append((w, h, frames, 0)); blobs.append(rows)
    # What is not pictures stays in the firmware: where things stand, and the hats' names.
    rest = text[text.index('static const int8_t mount'):]
    open(f"{out_dir}/big_city_tables.inc", 'w').write(
        '/* Generated by tools/make_pack.py from assets/city/big_city_data.inc. Do not edit. */\n' + rest)
    return table_entry(('<HH', '<HHHHI'), heads, blobs)


def main(kind, root, out_dir):
    os.makedirs(out_dir, exist_ok=True)
    entries = []
    city = city_entry(root, out_dir)                      # the tables are wanted by every build
    for name in KINDS[kind]:
        if name == 'art': data = art_entry(root)
        elif name == 'city': data = city
        else: data = c_bytes(open(f"{root}/ui/fonts/{FONTS[name]}").read(), 'glyph_bitmap')
        entries.append((name, bytes(data)))
    pack = bytearray(32 + 16 * len(entries))
    for i, (name, data) in enumerate(entries):
        while len(pack) % 4: pack.append(0)
        struct.pack_into('<8sII', pack, 32 + 16 * i, name.encode(), len(pack), len(data))
        pack += data
    while len(pack) % 4: pack.append(0)
    struct.pack_into('<8sHHI', pack, 0, b'BIRBPACK', 1, len(entries), len(pack))
    pack[16:24] = hashlib.sha256(pack[32:]).digest()[:8]
    ident = pack[16:24]

    def write_if_changed(path, data, mode):
        try:
            if open(path, 'r' + mode).read() == data: return
        except OSError: pass
        open(path, 'w' + mode).write(data)
    write_if_changed(f"{out_dir}/pack.bin", bytes(pack), 'b')
    write_if_changed(f"{out_dir}/px_pack_want.h",
        '/* Generated by tools/make_pack.py. Do not edit. */\n'
        f'#define PX_PACK_WANT {{ {", ".join("0x%02x" % b for b in ident)} }}\n'
        f'#define PX_PACK_WANT_HEX "{ident.hex()}"\n'
        f'#define PX_PACK_KIND "{kind}"\n', '')
    print(f"pack {ident.hex()} ({kind}): {len(pack)} bytes; " + ', '.join(f"{n} {len(d)}" for n, d in entries))


if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2], sys.argv[3])
