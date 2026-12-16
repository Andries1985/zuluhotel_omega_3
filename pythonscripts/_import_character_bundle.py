#!/usr/bin/env python3
"""
Put a ZH2.5 (live) character into a ZH3 (beta) world save.

First extract the character with the ZH2.5 repo's pythonscripts/_extract_character_bundle.py, then run this on the
extracted folder. THE TARGET SERVER MUST BE STOPPED. Nothing is written without --write, and --write first copies the four
files it changes to a backup folder.

  python _import_character_bundle.py --bundle <extracted folder> --live-repo <ZH2.5 repo> --data-dir data
         --account pone [--password pone] [--discord xxx] [--pin 2222] [--write]

Or save the converted character as a package first (--prepare <new folder>, with --bundle and --live-repo). Importing a
package needs only Python and the target data folder, not the two repos:

  python _import_character_bundle.py --bundle <package> --data-dir data --account pone [...] [--write]

What it does, and why:
- Items are matched by their itemdesc name. One that got a new objtype in ZH3 gets that number and its picture; one ZH3 does
  not have stays out and goes on the list in the report (an unknown type loads as a plain object and loses its stats).
- Map "britannia" (live) becomes "britannia_alt": on ZH3 "britannia" is the empty test map.
- Keys and talismans stay behind, and so do runebooks and key rings (--skip "" brings those two, runes on britannia_alt).
- Timers are erased: they count from the live server's clock, years ahead of a beta world's.
- Links to things that stay behind (house, boat, guild title, henchman, mount) are erased. Guild uniforms stay behind too,
  and gear with a uniform woven into it gets its own colour back.
- Serials already in use in the target world are replaced.
"""

from __future__ import annotations

import argparse
import datetime
import hashlib
import os
import re
import shutil
import sys
from pathlib import Path

LIVE_REALM, BETA_REALM = "britannia", "britannia_alt"
START = ("1675", "2008", "0")  # beside the Shandalaar moongate

# The magic fish of ZH2.5 are the spell scrolls of ZH3 (same script, new look): live objtype -> ZH3 objtype.
RENAMED = {
    0xA368: 0x2270,  # Bless
    0xA369: 0x2271,  # Agility
    0xA36A: 0x2272,  # Cunning
    0xA36B: 0x2273,  # Strength
    0xA36C: 0x2274,  # Cure
    0xA36D: 0x2275,  # Heal
    0xA36E: 0x2276,  # Invisibility
    0xA36F: 0x2277,  # Night Sight
    0xA370: 0x2278,  # Teleport
}
# Same number and same thing, only the itemdesc name differs: backpack, pouch, key ring, marked and blank
# recall rune, pet ticket.
SAME_THING = {0xE75, 0xE79, 0x1011, 0x1F14, 0x1F17, 0xDF0C}
MARKED_RUNE = 0x1F14
# Pieces ZH3 does not have, turned into the nearest one it does have: live objtype -> (ZH3 objtype, old words, new words).
# The magic stays; name, picture and the penalties of the material become those of the new piece, and the hit points are
# scaled, because armour counts for hp / maximum hp.
CONVERTED = {
    0x2641: (0x1415, "Dragon Breastplate", "Platemail Breastplate"),
    0x2643: (0x1414, "Dragon Gloves", "Platemail Gloves"),
    0x2647: (0x1411, "Dragon Legs", "Platemail Legs"),
    0x2657: (0x1410, "Dragon Sleeves", "Platemail Arms"),
    0x3175: (0x1517, "Elven Male Shirt", "Shirt"),
    0x3177: (0x1517, "Elven Female Shirt", "Shirt"),
    0x3178: (0x1517, "Elven Female Shirt", "Shirt"),
    0x3179: (0x1539, "Elven Pants", "Long Pants"),
    0x317A: (0x170B, "Elven Boots", "Boots"),
    0x3173: (0x1F03, "Elven Robe", "Robe"),
    0x3174: (0x1F03, "Elven Robe", "Robe"),
    0x25EA: (0x1517, "Checkered Shirt", "Shirt"),
    0x3172: (0x153F, "Elven Glasses", "Bandana"),  # the plain head piece with the same armour
    # samurai clothes: the normal piece worn in the same slot
    0x2782: (0x1F03, "Male Kimono", "Robe"),
    0x279C: (0x1F03, "Hakama-Shita", "Robe"),
    0x279A: (0x1537, "Hakama", "Kilt"),
    0x27A0: (0x153B, "Obi", "Half Apron"),
    0x27A1: (0x1FFD, "Jin-Baori", "Surcoat"),
}
# House, boat and chest keys: their locks are on live.
KEYS = {0x100E, 0x100F, 0x1010, 0x1012, 0x1013}

# Class skills that differ: a ZH3 Thief needs these two where ZH2.5 counted Detecting Hidden and Snooping.
# Skill -> its slot in pScrollMatrix, which lifts the cap of 130 (attributes.inc, NormalizeSkillAndSlot).
CAP_SLOTS = {"Tactics": 27, "Throwing": 50}

PACKAGE_MARK = "converted.txt"  # in the folder of a package; holds the report

CHAR_DROP_FIELDS = {"CmdLevel", "RegisteredMulti", "TitleGuild", "TitleRace"}
CHAR_DROP_CPROPS = {
    # clocks of the live server
    "ExplosionCD", "Hitlist", "LastPlanted", "LastShovel", "LastShuriken", "ResProtection", "StealthCD", "TrackingCounter", "bpTime", "death", "deathx", "deathy", "deathz",
    "nextguard", "suicide",
    # links to things that stay on live
    "BoatOwned", "DMountSerial", "DonatorMounted", "GuildChat", "GuildTitle", "Houses", "KillerSerial", "KillerAcct",
    "PoisonedBySerial", "ShrinkLogoff", "henchman", "old_colah",
    "badpackets",
    # something they were in the middle of: a gate, a deal with the high priest
    "JustGated", "PriestDemand", "PriestPrice", "TargetedItem",
    # the safe area they logged out in, with its protection
    "InSafeArea", "NOPKAREA", "c",
}


def read(path):
    return Path(path).read_text(encoding="utf-8", errors="surrogateescape")


def write(path, text):
    with open(path, "w", encoding="utf-8", errors="surrogateescape", newline="") as handle:
        handle.write(text)


def parse_blocks(text):
    """[(kind, [[key, value], ...]), ...] of a POL save file."""
    blocks = []
    for match in re.finditer(r"(?m)^(Character|Item|Account)[ \t]*\r?\n\{\r?\n(.*?)^\}", text, re.S):
        fields = []
        for line in match[2].splitlines():
            if line.strip():
                parts = line.strip().split(None, 1)
                fields.append([parts[0], parts[1] if len(parts) > 1 else ""])
        blocks.append((match[1], fields))
    return blocks


def render(kind, fields):
    return kind + "\n{\n" + "".join(f"\t{k}\t{v}\n" if v != "" else f"\t{k}\n" for k, v in fields) + "}\n\n"


def get(fields, key, default=""):
    return next((v for k, v in fields if k == key), default)


def put(fields, key, value):
    for field in fields:
        if field[0] == key:
            field[1] = value
            return
    fields.append([key, value])


def cprop_name(value):
    return value.split(None, 1)[0]


def put_cprop(fields, name, value):
    """After the last CProp, where the server writes them too."""
    last = 0
    for i, (k, v) in enumerate(fields):
        if k == "CProp":
            if cprop_name(v) == name:
                fields[i][1] = f"{name} {value}"
                return
            last = i + 1
    fields.insert(last or len(fields), ["CProp", f"{name} {value}"])


def read_itemdescs(repo):
    """objtype -> dict of its itemdesc block, keys in lower case; '_kind' is Item, Weapon, Armor ..."""
    found = {}
    for folder, folders, files in os.walk(repo):
        folders[:] = [f for f in folders if f not in (".git", "data", "realm", "mul", "log")]
        for name in files:
            if name.lower() != "itemdesc.cfg":
                continue
            text = (Path(folder) / name).read_text(encoding="latin-1")
            for m in re.finditer(r"(?m)^[ \t]*(\w+)[ \t]+(0x[0-9a-fA-F]+|\d+)[^\n{]*\r?\n\s*\{(.*?)^\s*\}", text, re.S):
                block = {"_kind": m[1].lower(),
                         "_props": re.findall(r"(?m)^[ \t]*CProp[ \t]+(\w+)[ \t]+([^\r\n/]*[^\r\n/\s])", m[3], re.I),
                         "_cprops": {k.lower(): re.sub(r"\s*//.*", "", v) for k, v in
                                     re.findall(r"(?m)^[ \t]*CProp[ \t]+(\w+)[ \t]+(.*?)[ \t]*\r?$", m[3], re.I)}}
                for key, value in re.findall(r"(?m)^[ \t]*(\w+)[ \t]+(.*?)[ \t]*\r?$", m[3]):
                    block.setdefault(key.lower(), re.sub(r"\s*//.*", "", value))
                found[int(m[2], 0)] = block
    return found


def graphic_of(objtype, block):
    try:
        return int((block or {}).get("graphic", str(objtype)), 0)
    except ValueError:
        return objtype


def unentwine(item):
    """What UnEntwine (guilduniform.inc) does: without a guild the piece could never be put on again."""
    colour = next((v.split(None, 1)[1] for k, v in item if k == "CProp" and cprop_name(v) == "OriginalColour"), "i0")
    put(item, "Color", hexid(int(colour[1:])))
    put(item, "Name", get(item, "Name").replace(" [Entwined]", ""))
    item[:] = [f for f in item if f[0] != "OnUseScript"
               and not (f[0] == "CProp" and cprop_name(f[1]) in ("Entwined", "OriginalColour"))]


def convert(item, old, new, words, new_words):
    for field in item:
        if field[0] == "Name" or (field[0] == "CProp" and cprop_name(field[1]) in ("BaseName", "IsGMItem")):
            field[1] = field[1].replace(words, new_words)
    for name in ("DefaultDex", "MagicPenalty"):
        if name.lower() in new["_cprops"]:
            put_cprop(item, name, new["_cprops"][name.lower()])
        else:
            item[:] = [f for f in item if not (f[0] == "CProp" and cprop_name(f[1]) == name)]
    if get(item, "Hp"):
        mod = int(get(item, "MaxHp_mod", "0"))
        was, now = int(old["maxhp"]) + mod, int(new["maxhp"]) + mod
        put(item, "Hp", str(max(1, min(now, round(int(get(item, "Hp")) * now / was)))))


def hexid(number):
    return hex(number)


def describe(fields, live, worn):
    objtype = int(get(fields, "ObjType"), 0)
    block = live.get(objtype, {})
    name = get(fields, "Name") or block.get("desc") or block.get("name") or "?"
    amount = get(fields, "Amount")
    facts = []
    if "ar" in block:
        facts.append(f"AR {block['ar']}" + (f" {int(get(fields, 'AR_mod')):+d}" if get(fields, "AR_mod") else ""))
    skip = {"BaseName", "FromLoot", "IDed", "EquippedAlready", "CraftedBy", "IsGMItem", "Undyeable", "EnchantColor", "isRare",
            "isUncommon", "isLegendary", "isRareProt"}
    facts += [v for k, v in fields if k == "CProp" and cprop_name(v) not in skip and len(v) < 40]
    where = "worn" if worn else "in the backpack"
    return f"- {name}{' x' + amount if amount else ''} | {where} | live type {hexid(objtype)} | {', '.join(facts) or 'no extra stats'}"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bundle", required=True)
    ap.add_argument("--live-repo", help="not needed for a package")
    ap.add_argument("--prepare", help="write the converted character to this new folder and stop")
    ap.add_argument("--beta-repo", default=str(Path(__file__).resolve().parent.parent))
    ap.add_argument("--data-dir")
    ap.add_argument("--account")
    ap.add_argument("--password", help="needed only when the account does not exist yet")
    ap.add_argument("--discord")
    ap.add_argument("--pin")
    ap.add_argument("--backup-dir", help="default: next to the data folder")
    ap.add_argument("--report", help="default: transfer-report.txt next to the data folder")
    ap.add_argument("--raise-skills", default="",
                    help=f"set these to 150, cap included, with commas (possible: {', '.join(CAP_SLOTS)})")
    ap.add_argument("--skip", default="runebook,keyring",
                    help="live itemdesc names to leave behind, with commas (default: runebook,keyring)")
    ap.add_argument("--write", action="store_true")
    args = ap.parse_args()

    if not args.prepare and not (args.data_dir and args.account):
        sys.exit("ERROR: give --data-dir and --account (or --prepare).")
    source = Path(args.bundle) / "data"
    packaged = (Path(args.bundle) / PACKAGE_MARK).exists()
    live, beta = {}, {}  # a package is converted already: nothing to look up
    if not packaged:
        if not args.live_repo:
            sys.exit("ERROR: --live-repo is needed for a character that is not a package yet.")
        live, beta = read_itemdescs(args.live_repo), read_itemdescs(args.beta_repo)
        if not live or not beta:
            sys.exit("ERROR: no itemdesc.cfg found in one of the two repos.")
    beta_by_name = {}
    for objtype, block in beta.items():
        if block.get("name"):
            beta_by_name.setdefault(block["name"].lower(), []).append(objtype)

    pcs = parse_blocks(read(source / "pcs.txt"))
    chars = [f for k, f in pcs if k == "Character"]
    if len(chars) != 1:
        sys.exit("ERROR: the bundle must hold exactly one character.")
    char = chars[0]
    attached = [f for k, f in pcs if k == "Item"]
    carried = [f for k, f in parse_blocks(read(source / "pcequip.txt")) if k == "Item"]
    char_serial = int(get(char, "Serial"), 0)

    # ---------------------------------------------------------------- items
    left_out, renumbered, converted, notes = [], [], [], []
    skip_names = {n.strip().lower() for n in args.skip.split(",") if n.strip()}
    dropped = set()
    uniforms = 0
    for group in (attached, carried):
        kept = []
        for item in group:
            objtype = int(get(item, "ObjType"), 0)
            worn = int(get(item, "Container"), 0) == char_serial
            if worn and get(item, "Layer") == "25":
                notes.append("- The mount being ridden is not copied; the character arrives on foot.")
                dropped.add(int(get(item, "Serial"), 0))
                continue
            old, new = live.get(objtype), beta.get(objtype)
            target = objtype
            live_name = (old or {}).get("name", "").lower()
            if objtype in KEYS or live_name.startswith("talisman") or live_name == "glowingbrain" or live_name in skip_names:
                notes.append(f"- Left behind on purpose: {get(item, 'Name') or (old or {}).get('desc') or 'a key'}")
                dropped.add(int(get(item, "Serial"), 0))
                continue
            if any(k == "CProp" and cprop_name(v) == "GuildUniform" for k, v in item):
                uniforms += 1
                dropped.add(int(get(item, "Serial"), 0))
                continue
            if any(k == "CProp" and cprop_name(v) == "Entwined" for k, v in item):
                unentwine(item)
                notes.append(f"- {get(item, 'Name')}: the guild uniform woven into it is taken out, colour as before.")
            if objtype in CONVERTED:
                target, words, new_words = CONVERTED[objtype]
                before = get(item, "Name") or old.get("desc")
                convert(item, old, beta[target], words, new_words)
                put(item, "Graphic", hexid(graphic_of(target, beta[target])))
                converted.append(f"- {before} -> {get(item, 'Name') or beta[target].get('desc')}")
            elif objtype in RENAMED:
                target = RENAMED[objtype]
                item[:] = [f for f in item if f[0] not in ("CProp", "Color", "Name")]
                for name, value in beta[target]["_props"]:
                    put_cprop(item, name, value)
                if beta[target].get("color"):
                    put(item, "Color", hexid(int(beta[target]["color"], 0)))
            elif old and objtype not in SAME_THING:
                name = old.get("name", "").lower()
                # Hair has no name on live, only a description.
                same = new and (new.get("name", "").lower() == name if name else new.get("desc") == old.get("desc"))
                if not same:
                    found = [t for t in beta_by_name.get(name, []) if beta[t]["_kind"] == old["_kind"]]
                    if len(found) != 1:
                        left_out.append(describe(item, live, worn))
                        dropped.add(int(get(item, "Serial"), 0))
                        continue
                    target = found[0]
            if objtype in CONVERTED:
                put(item, "ObjType", hexid(target))
            elif target != objtype:
                renumbered.append(f"- {get(item, 'Name') or (old or {}).get('desc') or (old or {}).get('name')}: "
                                  f"{hexid(objtype)} -> {hexid(target)} ({beta[target].get('desc')})")
                put(item, "ObjType", hexid(target))
            # The mount crystals of ZH2.5 are Omega Mount certificates now. Those start fresh.
            if target != objtype and "mountkind" in beta[target]["_cprops"]:
                item[:] = [f for f in item if f[0] not in ("CProp", "Name", "Color")]
                put_cprop(item, "MountKind", beta[target]["_cprops"]["mountkind"])
                put(item, "Graphic", hexid(graphic_of(target, beta[target])))
            # A picture that was only the default one follows ZH3's default.
            if old and target in beta and int(get(item, "Graphic"), 0) in (graphic_of(objtype, old), objtype):
                put(item, "Graphic", hexid(graphic_of(target, beta[target])))
            if old and old.get("name", "").lower() == "runebook":
                put(item, "Graphic", hexid(graphic_of(target, beta[target])))
            if objtype == MARKED_RUNE:
                put_cprop(item, "realm", "s" + BETA_REALM)
            for field in item:
                if field[0] == "CProp" and cprop_name(field[1]) == "RuneDefs":
                    field[1] = re.sub(r"t6:(S6:defloc.*?)(S3:tox)",
                                      lambda m: f"t7:{m[1]}S7:torealmS{len(BETA_REALM)}:{BETA_REALM}{m[2]}", field[1])
            kept.append(item)
        group[:] = kept
    if uniforms:
        notes.append(f"- Left behind on purpose: {uniforms} uniform(s) of the live guild.")
    # What was inside something that stayed behind goes to the backpack.
    pack = next(get(i, "Serial") for i in attached if get(i, "Layer") == "21")
    for item in carried:
        if int(get(item, "Container"), 0) in dropped:
            put(item, "Container", pack)
            notes.append(f"- {get(item, 'Name') or hexid(int(get(item, 'ObjType'), 0))} moved to the backpack, its container stayed behind.")
    for item in attached + carried:
        item[:] = [f for f in item if f[0] != "DecayAt"]
        put(item, "Realm", BETA_REALM)

    # ---------------------------------------------------------------- character
    char[:] = [f for f in char if f[0] not in CHAR_DROP_FIELDS
               and not (f[0] == "CProp" and cprop_name(f[1]) in CHAR_DROP_CPROPS)]
    for key in ("Privs", "Settings"):
        put(char, key, " ".join(w for w in get(char, key).split() if w != "invul"))
    for skill in [n.strip() for n in args.raise_skills.split(",") if n.strip()]:
        if skill not in CAP_SLOTS:
            sys.exit(f"ERROR: --raise-skills does not know {skill}.")
        put(char, skill, "150")
        matrix = next((v.split(None, 1)[1] for k, v in char if k == "CProp" and cprop_name(v) == "pScrollMatrix"), "a0:")
        slots = re.findall(r"i(\d+)", matrix.split(":", 1)[1])
        slots += ["0"] * (50 - len(slots))
        slots[CAP_SLOTS[skill] - 1] = "20"
        put_cprop(char, "pScrollMatrix", f"a{len(slots)}:" + "".join("i" + v for v in slots))
        notes.append(f"- {skill} set to 150, with its cap raised to 150.")
    for key, value in zip("XYZ", START):
        put(char, key, value)
    put(char, "Realm", BETA_REALM)
    put(char, "CreatedAt", "1")
    put_cprop(char, "CreatedAt", "i1")

    details = ["LEFT OUT (ZH3 has no such item)", *(left_out or ["- nothing"]), "",
               "CONVERTED", *(converted or ["- nothing"]), "",
               "NEW NUMBER IN ZH3", *(renumbered or ["- nothing"]), "",
               "NOTES", *(notes or ["- nothing"])]
    if args.prepare:
        out = Path(args.prepare)
        (out / "data").mkdir(parents=True, exist_ok=False)
        put(char, "Account", "unset")
        write(out / "data" / "pcs.txt", render("Character", char) + "".join(render("Item", i) for i in attached))
        write(out / "data" / "pcequip.txt", "".join(render("Item", i) for i in carried))
        text = "\n".join([f"{get(char, 'Name')}, {len(attached) + len(carried)} items, converted for ZH3", "", *details]) + "\n"
        (out / PACKAGE_MARK).write_text(text, encoding="utf-8")
        print(text + f"\nPackage written to {out}.")
        return 0

    # ---------------------------------------------------------------- the target world
    data = Path(args.data_dir)
    put(char, "Account", args.account)
    texts = {n: read(data / n) for n in ("pcs.txt", "pcequip.txt", "accounts.txt")}
    used = set()
    for name in ("pcs", "pcequip", "npcs", "npcequip", "items", "storage", "multis"):
        path = data / f"{name}.txt"
        if path.exists():
            used |= {int(s, 0) for s in re.findall(r"(?m)^\s*Serial\s+(0x[0-9a-fA-F]+|\d+)", read(path))}
    here = [f for k, f in parse_blocks(texts["pcs.txt"]) if k == "Character"]
    if any(get(c, "Name") == get(char, "Name") for c in here):
        sys.exit(f"ERROR: a character named {get(char, 'Name')} is already in this world.")
    taken = {int(get(c, "CharIdx", "0")) for c in here if get(c, "Account").lower() == args.account.lower()}
    free = [i for i in range(5) if i not in taken]
    if not free:
        sys.exit(f"ERROR: account {args.account} has no free character slot.")
    put(char, "CharIdx", str(free[0]))

    everything = [char] + attached + carried
    mine = {int(get(f, "Serial"), 0) for f in everything}
    new_serial = {}
    next_item = max([s for s in used | mine if s >= 0x40000000] + [0x40000000]) + 1
    next_char = max([s for s in used | mine if s < 0x40000000] + [1]) + 1
    for serial in sorted(mine & used):
        if serial >= 0x40000000:
            new_serial[serial], next_item = next_item, next_item + 1
        else:
            new_serial[serial], next_char = next_char, next_char + 1
    if new_serial:
        for fields in everything:
            for field in fields:
                if field[0] in ("Serial", "Container") and int(field[1], 0) in new_serial:
                    field[1] = hexid(new_serial[int(field[1], 0)])
                elif field[0] == "CProp":
                    field[1] = re.sub(r"(?<=i)(\d{6,10})(?!\d)",
                                      lambda m: str(new_serial.get(int(m[1]), int(m[1]))), field[1])

    # ---------------------------------------------------------------- account
    accounts = parse_blocks(texts["accounts.txt"])
    account = next((f for _, f in accounts if get(f, "Name").lower() == args.account.lower()), None)
    if account is None:
        if not args.password:
            sys.exit(f"ERROR: account {args.account} does not exist; give --password to make it.")
        account = [["Name", args.account], ["Password", args.password],
                   ["PasswordHash", hashlib.md5((args.account + args.password).encode()).hexdigest()],
                   ["Enabled", "1"], ["Banned", "0"], ["UOExpansion", "TOL"]]
        put_cprop(account, "Notes", "s<none>")
        put_cprop(account, "Release", "i0")
        accounts.append(("Account", account))
        notes.append(f"- Account {args.account} is new.")
    if args.discord:
        put_cprop(account, "DiscordID", "s" + args.discord)
        put_cprop(account, "DiscordIDNorm", "s" + args.discord.strip().lower())
    discord = next((v.split(None, 1)[1] for k, v in account if k == "CProp" and cprop_name(v) == "DiscordID"), "")
    if discord:
        put_cprop(char, "DiscordID", discord)
    if args.pin:
        put_cprop(account, "Pin", "i" + str(int(args.pin)))

    # ---------------------------------------------------------------- report
    lines = [f"{get(char, 'Name')} -> account {args.account}, slot {free[0] + 1}",
             f"Items copied: {len(attached) + len(carried)}   left out: {len(left_out)}   new serials: {len(new_serial)}", "",
             *details]
    report = Path(args.report) if args.report else data.parent / "transfer-report.txt"
    report.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))

    if not args.write:
        print("\nNothing written (no --write).")
        return 0
    stamp = datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    backup = Path(args.backup_dir) if args.backup_dir else data.parent / f"data-before-transfer-{stamp}"
    backup.mkdir(parents=True, exist_ok=False)
    for name in texts:
        shutil.copy2(data / name, backup / name)
    write(data / "pcs.txt", texts["pcs.txt"].rstrip("\n") + "\n\n" + render("Character", char)
          + "".join(render("Item", i) for i in attached))
    write(data / "pcequip.txt", texts["pcequip.txt"].rstrip("\n") + "\n\n" + "".join(render("Item", i) for i in carried))
    write(data / "accounts.txt", "".join(render(k, f) for k, f in accounts))
    print(f"\nWritten to {data}. The old files are in {backup}.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
