#!/usr/bin/env python
"""
One-time cleanup for patch 3.1.8 (2026-12-10): the admin panel's history datafiles moved from the
old "admin" package to the new "adminpanel" package (pkg/systems/adminpanel). The old package is
gone, so POL would refuse to start while data/datastore.txt still lists ":admin:" datafiles
("datafile ... does not exist, but should due to 'datastore.txt' entry").

This removes every DataFile block whose Package is "admin" from data/datastore.txt and deletes the
data/ds/admin/ folder. The old history is not kept (the panel starts fresh).

RUN IT WITH THE SERVER STOPPED (POL rewrites datastore.txt on every save), once per server, from
the POL root:
    python pythonscripts/_remove_old_admin_datafiles.py
It makes a backup first: data/datastore.txt.pre-adminpanel-<time>. Running it again does nothing.
"""

import os
import re
import shutil
import subprocess
import sys
import time

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(SCRIPT_DIR) if os.path.basename(SCRIPT_DIR).lower() == "pythonscripts" else SCRIPT_DIR
DATA = os.path.join(ROOT, "data")
DATASTORE = os.path.join(DATA, "datastore.txt")
OLD_FOLDER = os.path.join(DATA, "ds", "admin")


def pol_running():
    if os.name != "nt":
        return False
    try:
        out = subprocess.run(["tasklist", "/FI", "IMAGENAME eq pol.exe"], capture_output=True, text=True).stdout
    except Exception:
        return False
    return "pol.exe" in out.lower()


def main():
    if pol_running():
        print("pol.exe is running. Stop the server first, then run this again.")
        return 1
    if not os.path.isfile(DATASTORE):
        print("No data/datastore.txt here; nothing to do.")
        return 0

    with open(DATASTORE, "r", encoding="latin-1", newline="") as f:
        text = f.read()
    nl = "\r\n" if "\r\n" in text else "\n"

    # Each entry: "DataFile" line, "{", key/value lines, "}", then a blank line.
    pattern = re.compile(r"DataFile[ \t]*\r?\n\{\r?\n(.*?)\r?\n\}\r?\n(\r?\n)?", re.S)
    removed = []

    def drop_admin(match):
        body = match.group(1)
        package = re.search(r"^\s*Package\s+(\S+)\s*$", body, re.M)
        if package and package.group(1).lower() == "admin":
            descriptor = re.search(r"^\s*Descriptor\s+(\S+)", body, re.M)
            removed.append(descriptor.group(1) if descriptor else "?")
            return ""
        return match.group(0)

    new_text = pattern.sub(drop_admin, text)

    if removed:
        backup = DATASTORE + ".pre-adminpanel-" + time.strftime("%Y%m%d-%H%M%S")
        shutil.copy2(DATASTORE, backup)
        with open(DATASTORE, "w", encoding="latin-1", newline="") as f:
            f.write(new_text)
        print("Removed %d old admin datafile entries from datastore.txt (backup: %s):" % (len(removed), os.path.basename(backup)))
        for name in removed:
            print("  " + name)
    else:
        print("datastore.txt has no admin package entries.")

    if os.path.isdir(OLD_FOLDER):
        shutil.rmtree(OLD_FOLDER)
        print("Deleted data/ds/admin/.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
