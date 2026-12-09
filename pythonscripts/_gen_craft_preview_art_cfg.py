#!/usr/bin/env python
"""
Generate pkg/systems/crafting/previewart.cfg: the visible bounds of the item
art every crafting recipe makes, so the crafting detail gump
(craftmenu.inc, CraftMenu_ShowDetailGump) can centre its item preview.
A gump TilePic draws the whole art bitmap from its top-left corner, and the
bitmaps carry empty padding, so the gump needs to know where the visible
pixels actually are.

Reads the CLIENT's artLegacyMUL.uop (what players see), not the server's
mul/ copy. Re-run after adding recipes or changing item art; a graphic with
no entry just falls back to a fixed top-left position in the gump.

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
DEFAULT_ART = r"D:\Zuluhotel2\Zuluhotel Omega\artLegacyMUL.uop"

# Every recipe cfg handed to CraftMenu_ShowDetailGump. Only blocks with a
# Category are recipes (blacksmithy.cfg also holds ingot data blocks).
RECIPE_CFGS = [
    "pkg/std/carpentry/carpentry.cfg",
    "pkg/std/blacksmithy/blacksmithy.cfg",
    "pkg/std/bowcraft/bowcraft.cfg",
    "pkg/std/tailoring/tailoring.cfg",
    "pkg/std/tinkering/tinker.cfg",
    "pkg/std/alchemy/alchemymenu.cfg",
    "pkg/opt/alchemyplus/alchemyplusmenu.cfg",
    "pkg/opt/crafterboost/crafterboost_recipes.cfg",
]

HEADER_RE = re.compile(r"^\s*(\w+)\s+(\S+)\s*$")
PROP_RE = re.compile(r"^\s*(\w+)\s+(.*?)\s*$")


def to_int(text):
    try:
        return int(text, 0)
    except ValueError:
        return None


def read_cfg_blocks(path):
    """Yield (key, {prop: first value}) for each block of a POL cfg file."""
    with open(path, "r", encoding="latin-1") as f:
        lines = f.read().splitlines()
    key = None
    props = None
    for raw in lines:
        line = raw.split("//", 1)[0].split("#", 1)[0].strip()
        if not line:
            continue
        if props is None:
            if line == "{":
                props = {}
                continue
            m = HEADER_RE.match(line)
            key = m.group(2) if m else None
            continue
        if line == "}":
            yield key, props
            key, props = None, None
            continue
        m = PROP_RE.match(line)
        if m and m.group(1).lower() not in props:
            props[m.group(1).lower()] = m.group(2)


def itemdesc_graphics():
    """objtype -> Graphic, from every itemdesc.cfg that sets one."""
    graphics = {}
    paths = glob.glob(os.path.join(ROOT, "pkg", "**", "itemdesc.cfg"), recursive=True)
    paths.append(os.path.join(ROOT, "config", "itemdesc.cfg"))
    for path in paths:
        if not os.path.isfile(path):
            continue
        for key, props in read_cfg_blocks(path):
            objtype = to_int(key or "")
            graphic = to_int(props.get("graphic", ""))
            if objtype is not None and graphic:
                graphics[objtype] = graphic
    return graphics


def recipe_graphics(graphics):
    """Same resolution as CraftMenu_GetPreviewArt in craftmenu.inc."""
    wanted = set()
    for rel in RECIPE_CFGS:
        path = os.path.join(ROOT, rel)
        if not os.path.isfile(path):
            print("missing recipe cfg:", rel)
            continue
        for key, props in read_cfg_blocks(path):
            if "category" not in props:
                continue
            made = to_int(props.get("resultobjtype", "")) or to_int(key or "")
            if made is None:
                continue
            graphic = graphics.get(made) or (made if 0 < made <= 0xFFFF else None)
            if graphic:
                wanted.add(graphic)
    return wanted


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


def main():
    art_path = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_ART
    wanted = recipe_graphics(itemdesc_graphics())
    out = [
        "// GENERATED by pythonscripts/_gen_craft_preview_art_cfg.py -- do not hand-edit.",
        "// Visible-pixel bounds of each crafted item's art (from the client's",
        "// artLegacyMUL.uop), used to centre the crafting detail gump's preview.",
        "// X/Y = top-left of the visible pixels inside the art bitmap, W/H = their size.",
        "",
    ]
    missing = []
    with open(art_path, "rb") as f:
        entries = read_uop_index(f)
        for graphic in sorted(wanted):
            b = art_bounds(f, entries, graphic)
            if not b:
                missing.append(graphic)
                continue
            out += ["PreviewArt 0x%04X" % graphic, "{",
                    "\tX\t%d" % b[0], "\tY\t%d" % b[1], "\tW\t%d" % b[2], "\tH\t%d" % b[3],
                    "}", ""]
    with open(OUT, "w", newline="\r\n") as f:
        f.write("\n".join(out))
    print("wrote %d entries to %s" % (len(wanted) - len(missing), OUT))
    if missing:
        print("no art for:", " ".join("0x%04X" % g for g in missing))


if __name__ == "__main__":
    main()
