"""Write the Mount Dye tier lists from the .mountdyerarity labels (2026-12-03).

    python pythonscripts/_export_mountdye_tiers.py [--dry-run]

Reads the labels datafile :omegamounts:dyerarity (the version data/datastore.txt
marks as current), element "Labels", prop "Pairs" (hue, code, hue, code ...;
only hues that are not Common: 0 = doesn't drop, 2 = Rare, 3 = Legendary),
and rewrites the three DyeTier blocks in pkg/opt/omegamounts/mountdyes.cfg:

    DyeTier 1  every hue 1..MAX_HUE with no label (Common)
    DyeTier 2  hues labelled Rare
    DyeTier 3  hues labelled Legendary

Hues labelled "doesn't drop" are left out. Everything else in mountdyes.cfg
(the header comments, the HueNames Custom block) is kept as it is. Run it with
the server shut down or after a world save, so the datafile on disk is current.
"""
import os
import re
import sys
import datetime

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DATA = os.path.join(REPO, "data")
CFG = os.path.join(REPO, "pkg", "opt", "omegamounts", "mountdyes.cfg")
MAX_HUE = 3000  # OM_MAX_HUE in include/omegamounts.inc
DESCRIPTOR = ":omegamounts:dyerarity"


def parse_packed(s, i=0):
    """POL packed value: i<int>, S<len>:<str>, a<n>:<values>."""
    c = s[i]
    if c == "i":
        j = i + 1
        if j < len(s) and s[j] == "-":
            j += 1
        while j < len(s) and s[j].isdigit():
            j += 1
        return int(s[i + 1:j]), j
    if c == "S":
        j = s.index(":", i)
        n = int(s[i + 1:j])
        return s[j + 1:j + 1 + n], j + 1 + n
    if c == "a":
        j = s.index(":", i)
        n = int(s[i + 1:j])
        k = j + 1
        out = []
        for _ in range(n):
            v, k = parse_packed(s, k)
            out.append(v)
        return out, k
    raise ValueError("unsupported packed type %r at %d" % (c, i))


def current_datafile():
    text = open(os.path.join(DATA, "datastore.txt"), encoding="latin1").read()
    for block in re.findall(r"DataFile\s*\{(.*?)\}", text, re.S):
        fields = dict(re.findall(r"^\s*(\w+)\s+(.+?)\s*$", block, re.M))
        if fields.get("Descriptor") == DESCRIPTOR:
            pkg = fields.get("Package", "omegamounts")
            return os.path.join(DATA, "ds", pkg, "%s.%s.txt" % (fields["Name"], fields["Version"]))
    sys.exit("No %s datafile in data/datastore.txt - label some hues with .mountdyerarity and save the world first." % DESCRIPTOR)


def read_labels(path):
    text = open(path, encoding="latin1").read()
    m = re.search(r"Element\s+Labels\s*\{(.*?)\n\}", text, re.S | re.I)
    if not m:
        return {}
    pm = re.search(r"^\s*Pairs\s+(\S+)\s*$", m.group(1), re.M)
    if not pm:
        return {}
    pairs, end = parse_packed(pm.group(1))
    if end != len(pm.group(1)) or len(pairs) % 2:
        sys.exit("Pairs in %s didn't parse cleanly; nothing written." % path)
    return {pairs[k]: pairs[k + 1] for k in range(0, len(pairs), 2)}


def main():
    dry = "--dry-run" in sys.argv
    df = current_datafile()
    labels = read_labels(df)
    tiers = {1: [], 2: [], 3: []}
    no_drop = 0
    for hue in range(1, MAX_HUE + 1):
        code = labels.get(hue, 1)
        if code in tiers:
            tiers[code].append(hue)
        else:
            no_drop += 1

    raw = open(CFG, encoding="utf-8", newline="").read()
    nl = "\r\n" if "\r\n" in raw else "\n"
    text = raw.replace("\r\n", "\n")
    # Drop every existing DyeTier block; keep the rest (header, HueNames Custom).
    kept = re.sub(r"(?m)^DyeTier\s+\d+\s*\n\{.*?\n\}\s*\n?", "", text, flags=re.S)
    # ...and the two comment lines a previous export put above them.
    kept = re.sub(r"(?m)^// (DyeTier blocks below written by|from data/ds/).*\n", "", kept).rstrip("\n")
    stamp = datetime.date.today().isoformat()
    blocks = ["", "// DyeTier blocks below written by pythonscripts/_export_mountdye_tiers.py on %s" % stamp,
              "// from %s: %d Common, %d Rare, %d Legendary, %d left out (doesn't drop)."
              % (os.path.relpath(df, REPO).replace("\\", "/"), len(tiers[1]), len(tiers[2]), len(tiers[3]), no_drop)]
    for tier in (1, 2, 3):
        blocks += ["", "DyeTier %d" % tier, "{"]
        blocks += ["\tHue\t%d" % h for h in tiers[tier]]
        blocks.append("}")
    out = kept + "\n" + "\n".join(blocks) + "\n"

    print("datafile: %s" % df)
    print("Common %d, Rare %d, Legendary %d, doesn't drop %d" % (len(tiers[1]), len(tiers[2]), len(tiers[3]), no_drop))
    if dry:
        print("--dry-run: mountdyes.cfg not written")
        return
    open(CFG, "w", encoding="utf-8", newline="").write(out.replace("\n", nl))
    print("wrote %s" % CFG)


if __name__ == "__main__":
    main()
