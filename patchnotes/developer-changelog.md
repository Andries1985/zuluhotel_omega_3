# Developer Changelog - v3.2.5

Range: `e00ba3b`..the latest commit on Patch-3.2.5 (`e00ba3b` = the last v3.2.4 merge into develop, PR #149).
Branch: Patch-3.2.5
Date: 2026-12-30

---

## Scope Summary

- Files changed: 33 (3 added, 30 modified), these documents included. The folders with working notes are left out.
- Net textual delta without these documents: +631 / -148 lines in 20 files, plus the new core (seven rebuilt binaries and archives, +41 / -1 lines of text).
- Largest shifts:
  - `pkg/opt/quests/textcmd/admin/townboards.src` (339 changed lines): the `.townboards` window
  - `pkg/opt/areas/include/areapolicy.inc` (164 changed lines): the area lookup by map squares
  - `config/npcdesc.cfg`: 40 monsters with another body number, one line and one note each
  - `pkg/multis/boat/plank/walkOn.src` (64 changed lines): the diagonal step off a gangplank
- Commits in range: `76a0873` Latest nightly (PR #150). Everything else is the working tree.
- After the update: the new `pol.exe`, a full compile with the new `ecompile.exe` and a restart. The includes `dotempmods.inc`, `starteqp.inc`, `rituals.inc`, `adminactions.inc`, `areapolicy.inc` and `moongates.inc` changed, so the scripts that use them have to be compiled too, `pkg/opt/moongates/start.src` among them. The players need the current client files for sections 6 and 10. The new Malas map goes on the server and into the client at the same time, the steps are in section 10.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `patchnotes/developer-changelog-v3.2.5.md` |
| A | `patchnotes/patch-v3.2.5.md` |
| A | `packets.zip` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/npcdesc.cfg` |
| M | `core-changes.txt` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/multis/boat/plank/walkOn.src` |
| M | `pkg/opt/areas/include/areapolicy.inc` |
| M | `pkg/opt/moongates/moongates.inc` |
| M | `pkg/opt/moongates/systemmoongate.src` |
| M | `pkg/opt/quests/textcmd/admin/townboards.src` |
| M | `pkg/opt/rituals/include/rituals.inc` |
| M | `pkg/opt/rituals/rituals/hardening.src` |
| M | `pkg/opt/summoning/checkboost.src` |
| M | `pkg/opt/summoning/polymorphing.src` |
| M | `pkg/opt/summoning/processtempmod.src` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pol.exe` |
| M | `poltool.exe` |
| M | `scripts/control/skilladvancerequip.src` |
| M | `scripts/control/skilladvancerunequip.src` |
| M | `scripts/ecompile.exe` |
| M | `scripts/include/dotempmods.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/modules/os.em` |
| M | `scripts/runecl.exe` |
| M | `scripts/textcmd/test/unloadcfg.src` |
| M | `uoconvert.exe` |
| M | `uotool.exe` |

---

## Detailed Changes By Theme

### 1. The moongates of Nexus and Arcanus

Files involved:
- `pkg/opt/moongates/moongates.inc` (where the gates are made)
- `pkg/opt/moongates/systemmoongate.src` (where they lead to)

Notable functional changes:
- Nexus 5277 1983: z 25 -> 22. Arcanus 1874 501: z 7 -> 4. The same in both lists.
- The core starts a walk-on script only when the walker stands at the z of the item or 1 above it (`find_walkon_item`). Both gates stand on stairs, where the standing height is the z of the stair plus half its height, so they hung 3 too high and never fired.
- The gates are not saved (`SaveOnExit 0`). `start.src` makes them at every start.

Expected impact:
- All 19 gates stand at the standing height of their tile.

### 2. The armor bonus of loot and of the Hardening ritual

Files involved:
- `scripts/include/starteqp.inc`
- `pkg/opt/rituals/rituals/hardening.src`, `pkg/opt/rituals/include/rituals.inc`

Notable functional changes:
- `ApplyARMod` stored the tier (1 to 6) as `ar_mod`. It stores tier x 5 now, like `dmg_mod` and `maxhp_mod`. Item names, `.iteminfo`, shields and insurance count in fives already.
- Hardening: +5 up to 30 (was +1 up to 6). `RitualIsAlreadyMaxed` and `RITUAL_GetNextTier` follow the new scale. Without this the ritual would refuse nearly every armor drop that has a bonus.

Expected impact:
- Dropped armor can be "of Guarding" to "of Invincibility" again.
- Armor that dropped with 1 to 6 keeps that value. Hardening adds 5 to it.

### 3. The armor of Shapeshift

Files involved:
- `pkg/opt/summoning/polymorphing.src`, `pkg/opt/summoning/processtempmod.src`
- `scripts/include/dotempmods.inc`

Notable functional changes:
- Shapeshift gives its full stat bonus as armor. It was half.
- The armor amount travels in the fourth value of the `poly` entry in `#mods`, the slot of Liche, as a struct with `armor`. The new `Form_Armor` in `dotempmods.inc` reads it when the form starts and when it ends, so both use the same amount.
- Polymorph, the polymorph potion and Wraithform stay at half. Liche is unchanged. A form still keeps every other armor buff off.

Expected impact:
- Shapeshift gives less of each stat than Earth Blessing with an armor buff, but more armor. Classes with the same bonus on both spells get the same stats from both: 78 of each and 78 armor (was 39) at 150 Magery.

### 4. No dexterity loss from the gear of a Mage

Files involved:
- `scripts/control/skilladvancerequip.src`, `scripts/control/skilladvancerunequip.src`
- `pkg/opt/summoning/checkboost.src`
- `pkg/systems/adminpanel/include/adminactions.inc`

Notable functional changes:
- When a player with the Mage class puts on a piece with a negative `DefaultDex`, nothing is taken off and the piece gets the CProp `MageNoDex`. Taking it off gives nothing back and removes the mark. The mark is set anew at every equip.
- The two places that count worn gear again skip marked pieces: `DoubleCheckMod` in `checkboost.src` (every 5 seconds) and `AP_DoClearMods` in the admin panel.
- Monsters and all other classes are unchanged. A `dex` bonus still counts.

Expected impact:
- A Mage loses no dexterity from armor or clothes. A class gained or lost with the gear on counts from the next equip or the next restart.

### 5. Diagonal steps off a gangplank

Files involved:
- `pkg/multis/boat/plank/walkOn.src`

Notable functional changes:
- The search for a tile to stand on is a function of its own now (`PlankStepOff`) and takes a direction. When the way the player faces has nothing to stand on and they are still on the plank, it tries once more straight across (`PlankStraightAcross`), away from the ship or onto it, whichever way they were going.
- `GetCoordsInFrontOf` became `GetCoordsInDirection`. Walls and closed houses still end the search.

Expected impact:
- Nobody is left standing on the plank after a diagonal step.

### 6. Body numbers of 40 monsters

Files involved:
- `config/npcdesc.cfg`, `config/animxlate.cfg`
- `pkg/systems/combat/config/swingactions.cfg`

Notable functional changes:
- Seven templates follow the art that moved in the client, because the old numbers are equipment numbers there: `mindflayer` and `voidmender` 634 -> 2030, `swamplord` and `bogbeast` 640 -> 2031, `siren` 641 -> 2032, `blackcrystalmonster` and `shardthrower` 642 -> 2033. `animxlate.cfg` lists the four new numbers in place of the old ones, and `swingactions.cfg` has 2031 and 2032 in place of 640 and 641.
- 33 templates used a second number for art that has another number too. They use the other one now:

| Old | New | Templates |
|---|---|---|
| 19 | 11 | `boneweaver` |
| 172 | 797 | `coiledreddragon` |
| 269 | 1855 | `lesserchimera` |
| 747 | 310 | `wailingbanshee` |
| 785 | 746 | `hordejuggernaut`, `hordechampion`, `hordemaster` |
| 798 | 46 | `tiamat` |
| 854 | 1978 | `lizardman16`, `swampgascarrier` |
| 1097 | 104 | `bonewyvern`, `bonedrake`, `greatbonewyrm`, `vhareshdeathlesstyrant`, `skeletaldragon2`, `drgbonemarshal`, `rattlingdrake`, `plaguewyrm` |
| 1111 | 1018 | `blackorcdefender`, `fangbreakerstandard` |
| 1131 | 792 | `chaosspawn` |
| 1189 | 859 | `bladespiderfemale` |
| 1233 | 778 | `gazerlarva` |
| 1329 | 354 | `younggoatman`, `goatkid` |
| 1345 | 1092 | `blackscaledrake`, `blackdrake` |
| 1755 | 207 | `sheep3` |
| 1760 | 225 | `timberwolf` |
| 1794 | 1942 | `smallelephant` |
| 1847 | 1809 | `skeletonaxe2` |
| 1849 | 223 | `sheepshorn` |
| 1954 | 1781 | `jellyfish2` |

Expected impact:
- The seven monsters match the current client files. The other 33 look the same as before.
- Monsters that are in the world already keep the old number until they spawn again.

### 7. The window of `.townboards`

Files involved:
- `pkg/opt/quests/textcmd/admin/townboards.src`, `config/command_synopses.cfg`

Notable functional changes:
- `.townboards` alone, or `.townboards list`, opens a window with a row for each town: Go, and Place or Take down, for the message, job and vendor search board, and one button for the whole town. A red Place is a board that is missing.
- Below it: place all that are missing, take down all (asks first), refresh.
- `.townboards place` and `.townboards remove`, with or without a town, work as before.

Expected impact:
- Staff only, no direct gameplay change.

### 8. New core

Files involved:
- `pol.exe`, `poltool.exe`, `uoconvert.exe`, `uotool.exe`, `packets.zip`, `core-changes.txt`
- `scripts/ecompile.exe`, `scripts/runecl.exe`, `scripts/modules/os.em`

Notable functional changes (`core-changes.txt`, 12-27 to 12-30):
- When a player loses connection with a script gump open, the script is told at once. `SendDialogGump` blocked until the logout delay was over.
- When a boat moves or turns, NPCs and scripted items on it no longer get `SYSEVENT_ENTEREDAREA` and `SYSEVENT_LEFTAREA` for others on the same boat.
- Fixed: two possible server crashes (a character logged in again while its old connection was open, a corrupt `.ecl` file), system hooks and method scripts that got stuck or returned too early after an `exit`, clients that stayed counted as connected, and swapped bytes in `client.clientinfo`.
- Calling a script function is up to a third faster.
- New: `os::Run_Benchmark` and the member `run_time_us` of a script. No script of ours has that name.

Expected impact:
- Shopkeepers and other NPCs are free again right after a player drops at their window. Creatures on a moving ship stay quiet.

### 9. The area lookup by map squares

Files involved:
- `pkg/opt/areas/include/areapolicy.inc`
- `scripts/textcmd/test/unloadcfg.src`

Notable functional changes:
- The map is cut into squares of 64 by 64 tiles. A square keeps only the areas that touch it, in the order of `areas.cfg`, each with its own rules. `ResolveAreaKeyAtLocation`, `ResolveAreaMatchAtLocation` and `ResolvePolicyAtLocation` look in the square of the spot (`SelectAreaCell`, `FindInAreaCell`). They walked the whole list of the map, and every new script, so every spell, unpacked that list and all rules first.
- A square is made the first time somebody asks there and kept in the global property `#AreaCell_<realm>_<x>_<y>`, which is never saved. It carries `AreaPolicyCacheVer_<realm>`, so a changed rule counts at once.
- After making a square a script forgets the whole lists (`ForgetRealmLists`). A monster carried them for its whole life.
- The old functions stay as `...Old`. They are used only when a line in `areas.cfg` or the rules can't be read.
- `.unloadcfg` erases the squares too.

Expected impact:
- The same answers, 7 to 115 times faster depending on the map, and about 1.7 GB less memory with half of the spawn plan loaded. No direct gameplay change.

### 10. The new Malas map

Files involved:
- None in the repository. The map files are not in git: `map3LegacyMUL.uop`, `staidx3.mul` and `statics3.mul` for the client and the server, `facet03.mul` (the map picture) for the client only. Version of 2026-12-30, flat shores and beach ponds. It replaces the files of 2026-12-28.

Notable changes:
- New Land: shores and ponds go down to the height of the water one step per square, with dirt, sand or snow at the edge. 17 pools have their water back. Snow, grass, forest, jungle and sand are level. Trees, rocks and logs are whole. Mountains have edge pieces and closed tops. Seven stone bridges. No loose rocks or grass on the level ice.
- Old Malas, Tokuno and Ter Mur: 170 places to drop into and not get out of are closed or have a slope, and so are ten squares under the floor of the race plaza. Nothing else changed there.

Steps on the server, on the day the client gets the files:
- Stop the server and put the three files in `mul`.
- `uoconvert map realm=malas mapid=3 usedif=1 width=7168 height=4096`, `uoconvert statics realm=malas`, `uoconvert maptile realm=malas`. Then start it.
- Houses that players have put up on the New Land since v3.2.4 stay at their old height. Look at them once, the ground under them can be a little higher or lower now.

Expected impact:
- Client and server have to match. With only one of them updated, players walk into things they can't see.

---

## Validation Notes

- Diff range: `git diff --name-status e00ba3b` on Patch-3.2.5, plus `git ls-files -o --exclude-standard`. Written from the working tree on 2026-12-30, before the commit. The inventory is the whole tree.
- Section 1: the heights of all 19 gates were compared by script with the map data of the server, all at standing height. Not compiled and not tried in the game.
- Section 5: played on a test copy on 2026-12-29 with a scripted player: 124 of 124 diagonal steps got off. With the old script 9 of 9 failed.
- Section 6: all 40 new numbers are in `animxlate.cfg`, checked by script. Not looked at in the client.
- Sections 2, 3, 4 and 7: not tested in the game.
- Section 8: written from `core-changes.txt`. This build was not run or compiled with here.
- Section 9: this version was compiled with all 1,674 scripts and played on a test copy on 2026-12-29 with the nightly core of that day and the area rules of the beta. The old and the new way gave the same answer on 32,733 spots, all corners of the areas among them, and to 36,000 questions asked while a visible player went to 99 areas with the whole spawn plan loaded in two halves. Only comments and the line in `.unloadcfg` came after that, and those were not compiled.
- Section 10: the map of 2026-12-29 was played on a test copy: 394 of 394 guild plots and 887 of 887 single clearings take their house, no place to get stuck, all bridges both ways, ships along the shores. The shores and ponds of 2026-12-30 came after that and were only checked by calculation. Not seen in the client yet. The moongates on Malas stand at the right height on the new map too.
