# Developer Changelog - v3.2.2

Range: `7eda2bc`..the latest commit on Patch-3.2.2 (`7eda2bc` = the v3.2.1 merge, PR #137).
Branch: Patch-3.2.2
Date: 2026-12-18

---

## Scope Summary

- Total files changed: 7 (2 added, 5 modified, 0 deleted, 0 renamed). Compiled script output (`.ecl`, `.lst`, `.dbg`, `.dep`) is not counted.
- Net textual delta: +406 / -899 lines (`git diff --numstat 7eda2bc`, new files counted whole), most of it the replaced copies `developer-changelog.md` and `launchernotes.md`
- Largest shifts:
  - `scripts/include/teleporters.inc`: 38 Ter Mur destinations moved one tile (section 1); 17 lines fixed, 23 taken out and 2 added (section 3)
  - `pkg/opt/areaspawner/config/spawnplans.cfg`: the six Bonecrusher level gates out, the Zento pair moved (section 2)
- Non-merge commits in range:
  - `0dbbe20`: sections 1 and 2 and these four documents
  - the second Patch-3.2.2 commit: section 3 (the teleporter list) and these documents
- Merge commits: none.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `patchnotes/developer-changelog-v3.2.2.md` |
| A | `patchnotes/patch-v3.2.2.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| M | `scripts/include/teleporters.inc` |
| M | `scripts/items/dungtele.src` |

---

## Detailed Changes By Theme

### 1. Ter Mur teleporters that froze the server

Files involved:
- `scripts/items/dungtele.src`, `scripts/include/teleporters.inc`

Notable functional changes:
- Found by the teleporter audit of the beta world (2026-12-18). 19 pairs of Ter Mur teleporters (38 entries: the Stygian Dragon Lair and its two copies further south, the Underworld steps at 1183-1187,1173-1190 and 1006-1012,1071-1144, Lost settlement and Talon Point) each sent the player exactly onto the other one. Arriving on a teleporter runs its walk-on at once (`MoveObjectToLocation` with `MOVEOBJECT_FORCELOCATION` calls `walk_on`), so the player bounced back and forth without end and the script thread held the world lock: the whole server stopped. Reproduced twice on a copy of the server.
- `dungtele.src`: before moving anyone, the script sets `#Teleported` on the mobile to `ReadMillisecondClock()`, and it does nothing for a mobile teleported less than 800 ms ago (`DungTele_JustTeleported`). Same mark and window as `JustTeleported()` in `pkg/opt/moongates`, so a teleporter and a moongate can't bounce a player between them either. This also covers the teleporters already standing in a world: they keep their old destinations until they are made again.
- `teleporters.inc`: the 38 destinations now point one tile off the partner teleporter, on that level's floor, each with a dated comment holding the old value. For the short Underworld steps the new tile continues in the direction of travel.

Expected impact:
- Stepping on these Ter Mur teleporters takes you where they lead instead of freezing the shard.
- A player who lands on another teleporter stays there until they step off and on again; no teleporter passes anyone straight on to a second one any more.

---

### 2. Bonecrusher Stronghold: the teleporter list joins the levels

Files involved:
- `pkg/opt/areaspawner/config/spawnplans.cfg`

Notable functional changes:
- The teleporter audit found two sets of connections for Bonecrusher's openings: the 24 Bonecrusher lines in `scripts/include/teleporters.inc` (added 2026-09-27, never created on beta) and the six level gates of the spawn plan (3.2.1 section 22). They used the same Warforge openings but sent each one somewhere else (list: 7013 743 to the Caves, 7050 733 to the Bone Pit, 7093 689 to the throne room; gates: Throne, Caves, Bone Pit), and the gates stood on or next to the list's teleporters. User decision 2026-12-18: keep the list.
- Removed the PlanGates `bonecrusher_gate_caves_fort`, `_fort_caves`, `_fort_pit`, `_pit_fort`, `_fort_throne` and `_throne_fort`. `SP_RemovePlan` works from the saved record of what was built, so Remove or Rebuild on a server also takes away the six gates already standing.
- `bonecrusher_gate_cavesout` (back to Zento) moved from 6762 609 -20 to 6764 607 -20: the Ogre Cave teleporters set players down at 6762 609 and 6762 610.
- `bonecrusher_gate_zento` now leads to 6764 607 -20, onto the return gate, as before the move. The moongate walk-on (`ynwalkOnmoon.src`) sets `JustGated` on the traveller and clears it only in the walk-on of the next gate; landing beside a gate left the mark set, so the next gate the player stepped on anywhere did nothing, once (seen in the test).
- Removed `Skip 6868 6871 564 567` from `bonecrusher_caves`. Its comment called it a sealed pocket; a character walks from 6869 567 to the cave floor at 6869 573 and back. The earlier verdict came from a long-range `FindPath` check that failed on distance. The list's Caves teleporters stand there (6868-6869 566, arriving at 6868-6869 567).
- `teleporters.inc` is unchanged for Bonecrusher. Its lines: Ogre Cave 5726 967/968 to and from the Caves entrance 6761-6762 609/610; Caves 6868-6869 566 to and from the Warforge 7012-7015 744; a cave in Sosaria 6008 2740/2741 to and from the Warforge 7004 713/714; Warforge 7049-7050 733 to and from the Bone Pit 6823-6825 670; Warforge 7092-7094 689 to and from the throne room 6932-6933 742.

Expected impact:
- One way between each pair of levels, by teleporter, once `.createdungteles` has placed the list on the server. Until then the stronghold's levels are only reachable by staff.
- The Zento moongate works as before; its gate back stands two tiles from the Ogre Cave arrival.

---

### 3. The teleporter list is the master

Files involved:
- `scripts/include/teleporters.inc`

Notable functional changes:
- Goal (user, 2026-12-18): at launch the world is wiped and `.createdungteles` builds every dungeon teleporter from this list alone, so the list has to be complete and right by itself. A teleporter that is only in a world and not in the list is gone after the wipe. Findings from the teleporter audit, each checked on a copy of the server.
- Added: Aetherfall Mine 7062 2108-2109 to Aetherfall Bridge 3824 1624-1625. It was on beta only; the list had the way in (line 1019, from 3823 1626) and no way out.
- Fixed, 17 lines, each with a dated comment holding the old value:
  - Ter Mur 1126 1076: height 15 to -117, like the one beside it. The floor is at -120; nobody could trigger it.
  - Underworld 6736-6737 3966-3967 to Sosaria (4 lines): they landed on the Sosaria to Underworld teleporter at 178 397; now 179 397.
  - Necropolis of Nagash: the two teleporters were one tile into the wall at 5162 2659-2660; now on the floor at 5163 (height -23). The way back (5906 1256-1257) now lands at 5164 instead of on them.
  - Tokuno to the Yomotsu Mines (4 lines): landed at Malas 5 129, in the wall; now 5 128.
  - The last of a row landed on a wall tile; now where its neighbour lands: Nexus to Nexus Mine 5938 1992, Wisp Dungeon 893 1451, Kaz Darak Ruins 5543 1051, Underworld to Tartarus 7111 3954.
- Taken out, 23 lines, commented out with the reason (not deleted):
  - Stuck in a wall while the rest of the row works: Cyclops 904 1363, Ki-rin 351 1427, Ter Mur 1079 885, Coven of the Eclipse 5332 415, Trial of the Gilded Accord 6440 2624. User rule 2026-12-18: a teleporter that does nothing in the world is removed.
  - Rikktor's Lair 5226 620 (line 917): black. Line 1037 already has the real one at 5226 650.
  - Ninja Event Area 330 706: inside a solid object.
  - Nexus Outpost to and from the Underworld (8 lines, 942-949): both ends are empty map since the new map.
  - Second copies of a tile already listed: 982 (Solen Hive), 1132 (Tartarus), 1573 (Sosaria to a Cave), 1586-1588 (Poison Dungeon), 2344 and 2346 (Ter Mur). `CreateTeleporters` skips a tile that already holds a teleporter at that height, so only the first line was ever built; the Poison Dungeon copies were 2 higher and stacked a second teleporter on each tile.
- Lines 46-458 sit in a `/* */` block (the old britannia map) and are not built; unchanged.
- Left for the map editor, on the teleporter audit page: the Ter Mur Underworld and Stygian Abyss links to Sosaria (no line in the list, so no link after the wipe), new spots for Nexus Outpost to the Underworld, Winterwyn's way into its mine (its lines are marked "BAD TELEPORTER - REMOVE"), the Ninja Event Area's entrance and exit, line 2358 landing on the teleporter of the last Ter Mur line, and the named dungeons with no way in.

Expected impact:
- A world built from the list has 1,660 dungeon teleporters, none in a wall or the black, none landing a player in a wall or on another teleporter (except line 2358, left open), and none twice on one tile.
- Aetherfall Mine has a way out. The Necropolis of Nagash entrance at 5163 2659 can be used.
- After the wipe Ter Mur has no teleporter to Sosaria, and Nexus Outpost none to the Underworld, until new lines are added.

---

## Validation Notes

- Diff range: `git diff --name-status 7eda2bc` on Patch-3.2.2. `config/npcdesc.cfg` also differs in the working tree; those changes are not part of this patch (not made here, left uncommitted).
- Branch `Patch-3.2.2` was created from `origin/develop` at `7eda2bc` (PR #137 merged). Section 1 was written on Patch-3.2.1 first and moved here uncommitted.
- Section 1, 2026-12-18, on a copy of the server: the old destinations froze it twice (Stygian Dragon Lair). With the new destinations all 38 teleporters set the player down at the new spot and the player walked away; with the old destinations and the new `dungtele` script the player stayed on the partner teleporter, no bounce and no "stopped making progress". Ordinary teleporters still fire. `dungtele.src` compiled there with 0 errors and 0 warnings; not compiled in the repo.
- Section 2, 2026-12-18, same copy: all 24 Bonecrusher lines placed exactly as listed and walked onto; every one fired and every arrival was floor the player could walk away from. The plan was rebuilt from the new file (7 spawners, 2 gates, 0 problems) and the gates walked: Zento to the caves, the caves back to Zento (Yes/No window), and Zento to the caves again.
- Section 3, 2026-12-18, on a copy of the server, the way launch does it: every dungeon teleporter removed from the world (a test-only sweep), then `.createdungteles` once. It built 1,660 teleporters for the 1,660 active lines, each on its listed tile with its listed destination; none missing, none extra, none stacked, no errors. The 20 changed and added lines were walked onto with a character. `createdungteles`, `deletedungteles`, `goteles` and `start` compiled there with the new list (0 errors, 0 warnings).
- Not seen in the real client.
- On a server:
  - The compiled `dungtele` script makes every teleporter already standing safe; nothing needs to be recreated for that.
  - `.spawnplans`, Rebuild on Bonecrusher Stronghold: removes the eight gates of 3.2.1 and builds the two of this patch. It also clears and respawns the stronghold's monsters.
  - Teleporters: `.deletedungteles` only removes teleporters standing on tiles the list names, so it can't clear what the list no longer has. Before this goes to beta, the beta data is brought over and every old dungeon teleporter is taken out of a copy of it; then `.createdungteles` builds them all from the list, as at launch.
