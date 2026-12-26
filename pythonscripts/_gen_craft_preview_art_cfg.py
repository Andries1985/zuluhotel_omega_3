#!/usr/bin/env python
"""
Generate pkg/systems/crafting/previewart.cfg: the visible bounds of EVERY
item graphic in the client art, so a gump TilePic preview can be centred.
Read by the crafting detail gump (craftmenu.inc, CraftMenu_GetPreviewArt)
and the Omega Dye confirm gump (vanityshop/customitemdye.src). A gump
TilePic draws the whole art bitmap from its top-left corner, and the bitmaps
carry empty padding, so the gump needs to know where the visible pixels
actually are.

Reads the CLIENT's artLegacyMUL.uop (what players see), not the server's
mul/ copy. Re-run only when the client art changes (2026-12-11: was limited
to crafting-recipe graphics; now covers all item art, so new recipes and
items need no re-run). A graphic with no entry (no art, or fully blank art)
just falls back to a fixed position in the gump.

2026-12-24: also writes previewpieces.cfg: the full bitmap size of every piece
a deeded add-on is built from (pkg/items/deed/built), which the crafting detail
gump needs to put the pieces together. Re-run after adding an add-on made of
several pieces; until then its preview shows one piece.

Run from the POL root directory:
    python pythonscripts/_gen_craft_preview_art_cfg.py ["<path to artLegacyMUL.uop>"]
"""

import glob
import os
import re
import struct
import sys
import zlib

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(SCRIPT_DIR) if os.path.basename(SCRIPT_DIR).lower() == "pythonscripts" else SCRIPT_DIR
OUT = os.path.join(ROOT, "pkg", "systems", "crafting", "previewart.cfg")
OUT_PIECES = os.path.join(ROOT, "pkg", "systems", "crafting", "previewpieces.cfg")
DEFAULT_ART = r"D:\Zuluhotel2\Zuluhotel Omega\artLegacyMUL.uop"

# Item graphics are 16-bit; the client art currently ends at 0xD263.
MAX_GRAPHIC = 0xFFFF


# --- artLegacyMUL.uop ------------------------------------------------------

def _rot(x, k):
    return ((x << k) | (x >> (32 - k))) & 0xFFFFFFFF


def hashlittle2(s):
    """Bob Jenkins' lookup3 hashlittle2: the UOP file-name hash."""
    data = s.encode("ascii")
    length = len(data)
    M = 0xFFFFFFFF
    a = b = c = (0xDEADBEEF + length) & M
    i = 0
    while length > 12:
        a = (a + struct.unpack_from("<I", data, i)[0]) & M
        b = (b + struct.unpack_from("<I", data, i + 4)[0]) & M
        c = (c + struct.unpack_from("<I", data, i + 8)[0]) & M
        a = (a - c) & M; a ^= _rot(c, 4);  c = (c + b) & M
        b = (b - a) & M; b ^= _rot(a, 6);  a = (a + c) & M
        c = (c - b) & M; c ^= _rot(b, 8);  b = (b + a) & M
        a = (a - c) & M; a ^= _rot(c, 16); c = (c + b) & M
        b = (b - a) & M; b ^= _rot(a, 19); a = (a + c) & M
        c = (c - b) & M; c ^= _rot(b, 4);  b = (b + a) & M
        length -= 12
        i += 12
    if length == 0:
        return (b << 32) | c
    tail = data[i:] + b"\0" * (12 - length)
    a = (a + struct.unpack_from("<I", tail, 0)[0]) & M
    b = (b + struct.unpack_from("<I", tail, 4)[0]) & M
    c = (c + struct.unpack_from("<I", tail, 8)[0]) & M
    c ^= b; c = (c - _rot(b, 14)) & M
    a ^= c; a = (a - _rot(c, 11)) & M
    b ^= a; b = (b - _rot(a, 25)) & M
    c ^= b; c = (c - _rot(b, 16)) & M
    a ^= c; a = (a - _rot(c, 4)) & M
    b ^= a; b = (b - _rot(a, 14)) & M
    c ^= b; c = (c - _rot(b, 24)) & M
    return (b << 32) | c


def read_uop_index(f):
    f.seek(0)
    magic, _version, _sig, next_block, _block_size, _count = struct.unpack("<IIIQII", f.read(28))
    if magic != 0x50594D:
        raise SystemExit("not a UOP file")
    entries = {}
    while next_block:
        f.seek(next_block)
        files, next_block = struct.unpack("<IQ", f.read(12))
        raw = f.read(files * 34)
        for n in range(files):
            off, hlen, clen, _dlen, h, _adler, flag = struct.unpack_from("<qiiiQIh", raw, n * 34)
            if off:
                entries[h] = (off + hlen, clen, flag)
    return entries


def art_bounds(f, entries, graphic):
    """(x0, y0, w, h) of the visible pixels of item art `graphic`, or None."""
    e = entries.get(hashlittle2("build/artlegacymul/%08d.tga" % (0x4000 + graphic)))
    if not e:
        return None
    off, clen, flag = e
    f.seek(off)
    data = f.read(clen)
    if flag == 1:
        data = zlib.decompress(data)
    width, height = struct.unpack_from("<HH", data, 4)
    if not (0 < width <= 1024 and 0 < height <= 1024):
        return None
    lookup = struct.unpack_from("<%dH" % height, data, 8)
    start = 8 + height * 2
    minx, miny, maxx, maxy = width, height, -1, -1
    for y in range(height):
        p = start + lookup[y] * 2
        x = 0
        while True:
            xoff, run = struct.unpack_from("<HH", data, p)
            p += 4
            if xoff == 0 and run == 0:
                break
            x += xoff
            if run:
                minx = min(minx, x)
                maxx = max(maxx, x + run - 1)
                miny = min(miny, y)
                maxy = max(maxy, y)
            x += run
            p += run * 2
    if maxx < 0:
        return None
    return minx, miny, maxx - minx + 1, maxy - miny + 1


def art_size(f, entries, graphic):
    """(width, height) of the whole art bitmap, or None."""
    e = entries.get(hashlittle2("build/artlegacymul/%08d.tga" % (0x4000 + graphic)))
    if not e:
        return None
    off, clen, flag = e
    f.seek(off)
    data = f.read(clen)
    if flag == 1:
        data = zlib.decompress(data)
    return struct.unpack_from("<HH", data, 4)


def deed_piece_graphics():
    """The graphic of every Component in pkg/items/deed/built."""
    pieces = set()
    for path in glob.glob(os.path.join(ROOT, "pkg", "items", "deed", "built", "*.cfg")):
        with open(path, encoding="latin-1") as cfg:
            for line in cfg:
                m = re.match(r"\s*Component\s+(0x[0-9a-fA-F]+|\d+)", line)
                if m:
                    pieces.add(int(m.group(1), 0))
    graphics = {}
    for path in glob.glob(os.path.join(ROOT, "pkg", "**", "itemdesc.cfg"), recursive=True):
        with open(path, encoding="latin-1") as cfg:
            text = cfg.read()
        for objtype, body in re.findall(r"(?ms)^\w+\s+(0x[0-9a-fA-F]+)[^\n]*\n\{(.*?)^\}", text):
            if int(objtype, 16) in pieces:
                m = re.search(r"(?im)^\s*Graphic\s+(0x[0-9a-f]+|\d+)", body)
                if m:
                    graphics[int(objtype, 16)] = int(m.group(1), 0)
    return sorted({graphics.get(p, p) for p in pieces})


def main():
    art_path = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_ART
    out = [
        "// GENERATED by pythonscripts/_gen_craft_preview_art_cfg.py -- do not hand-edit.",
        "// Visible-pixel bounds of every item graphic's art (from the client's",
        "// artLegacyMUL.uop), used to centre gump item previews (crafting detail",
        "// gump, Omega Dye confirm gump).",
        "// X/Y = top-left of the visible pixels inside the art bitmap, W/H = their size.",
        "",
    ]
    written = 0
    blank = 0
    with open(art_path, "rb") as f:
        entries = read_uop_index(f)
        for graphic in range(MAX_GRAPHIC + 1):
            if hashlittle2("build/artlegacymul/%08d.tga" % (0x4000 + graphic)) not in entries:
                continue
            b = art_bounds(f, entries, graphic)
            if not b:
                blank += 1
                continue
            out += ["PreviewArt 0x%04X" % graphic, "{",
                    "\tX\t%d" % b[0], "\tY\t%d" % b[1], "\tW\t%d" % b[2], "\tH\t%d" % b[3],
                    "}", ""]
            written += 1
        sizes = [
            "// GENERATED by pythonscripts/_gen_craft_preview_art_cfg.py -- do not hand-edit.",
            "// Full art bitmap size of every piece the deeded add-ons are built from, used",
            "// to put the pieces together in the crafting detail gump's preview.",
            "",
        ]
        piece_count = 0
        for graphic in deed_piece_graphics():
            size = art_size(f, entries, graphic)
            if size:
                sizes += ["PieceSize 0x%04X" % graphic, "{", "\tW\t%d" % size[0], "\tH\t%d" % size[1], "}", ""]
                piece_count += 1
    with open(OUT, "w", newline="\r\n") as f:
        f.write("\n".join(out))
    with open(OUT_PIECES, "w", newline="\r\n") as f:
        f.write("\n".join(sizes))
    print("wrote %d entries to %s" % (piece_count, OUT_PIECES))
    print("wrote %d entries to %s (%d art entries blank or unreadable, skipped)" % (written, OUT, blank))


if __name__ == "__main__":
    main()
