# Developer Changelog - v3.2.2

Range: `7eda2bc`..the latest commit on Patch-3.2.2 (`7eda2bc` = the v3.2.1 merge, PR #137).
Branch: Patch-3.2.2
Date: 2026-12-18

---

## Scope Summary

- Total files changed: 82 (12 added, 70 modified, 0 deleted, 0 renamed). Compiled script output (`.ecl`, `.lst`, `.dbg`, `.dep`) is not counted.
- Net textual delta: about +85,800 / -52,900 lines (`git diff --numstat 7eda2bc --ignore-cr-at-eol`, plus 655 lines of new files), nearly all of it generated config: the race and giant templates, their snoop packs and the race name lists
- Largest shifts:
  - `config/npcdesc.cfg`: 1,907 to 2,279 templates. 352 race merchants and townsfolk replace 44 old ones (section 7), 78 new giants and 24 reworked ones replace 14 deleted (section 6), ten monsters change type (section 6), 42 ratkin regen values (section 9), ten ritual bosses lose `Boss` (section 10), six town people get `RandomRace` (section 7)
  - `pkg/std/snooping/stealme.cfg`: snoop packs for every race copy and every giant (sections 6 and 7)
  - `config/names.cfg`: 14 new name lists of 400 names each (section 7)
  - `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg`, `decor_items.txt`: 63 doors and gates out, entries renumbered (section 12)
  - `pkg/systems/combat/config/itemdesc.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `config/equip.cfg`: giant weapons, loot, carving and gear (section 6)
  - `scripts/include/teleporters.inc`: 38 Ter Mur destinations moved one tile (section 1); 17 lines fixed, 23 taken out and 2 added (section 3); 67 lines added, the Winterwyn pair swapped and the Great Maze fixed (section 4)
  - `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`: six Sosaria regions renamed (section 5)
  - `pkg/opt/areaspawner/config/spawnplans.cfg`: the six Bonecrusher level gates out, the Zento pair moved (section 2)
- Non-merge commits in range:
  - `0dbbe20`: sections 1 and 2 and these four documents
  - `0087bff`: section 3 (the teleporter list) and these documents
  - not committed yet: sections 4 to 13 and these documents
- Merge commits: none.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `ainotes/code-review-fixlog-20261219.diff` |
| A | `ainotes/code-review-fixlog-20261219.md` |
| A | `patchnotes/developer-changelog-v3.2.2.md` |
| A | `patchnotes/patch-v3.2.2.md` |
| A | `pkg/opt/alryc/textcmd/test/gargwardrobe.src` |
| A | `pkg/opt/alryc/wardrobestand.src` |
| A | `pkg/opt/orcs/giantflood.src` |
| A | `pkg/opt/orcs/giantstorm.src` |
| A | `scripts/ai/combat/giantabilities.inc` |
| A | `scripts/include/oneeye.inc` |
| A | `scripts/include/racebody.inc` |
| A | `scripts/include/townsfolkrace.inc` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| M | `config/golocs_by_id.cfg` |
| M | `config/names.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/opt/areas/areas.cfg` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| M | `pkg/opt/decoratefacets/decor_items.txt` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/filtered_items.txt` |
| M | `pkg/opt/necro/darkcloak.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/opt/orcs/blast.src` |
| M | `pkg/opt/orcs/include/clans.inc` |
| M | `pkg/opt/orcs/strip.src` |
| M | `pkg/opt/quests/ai/sutek.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/testbed/include/testbedbuild.inc` |
| M | `pkg/opt/testbed/include/testbedmenu.inc` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/zuluitems/raceset.inc` |
| M | `pkg/std/begging/begging.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorder_matching.inc` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/snooping/stealing.src` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/incognito.src` |
| M | `pkg/std/spells/recall.src` |
| M | `pkg/std/stealing/stealing.src` |
| M | `pkg/std/tailoring/itemdesc.cfg` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` |
| M | `pkg/systems/combat/blindingonhit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/banker.src` |
| M | `scripts/ai/combat/orcabilities.inc` |
| M | `scripts/ai/daves_healer.src` |
| M | `scripts/ai/gambler.src` |
| M | `scripts/ai/merchant.src` |
| M | `scripts/ai/noble.src` |
| M | `scripts/ai/performer.src` |
| M | `scripts/ai/person.src` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/soulwhisperer.src` |
| M | `scripts/ai/townperson.src` |
| M | `scripts/include/chaoseffects.inc` |
| M | `scripts/include/orcdamage.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/randname_util.inc` |
| M | `scripts/include/teleporters.inc` |
| M | `scripts/include/vetement.inc` |
| M | `scripts/items/dungtele.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/dressme.src` |
| M | `scripts/misc/oncreate.src` |
| M | `scripts/textcmd/admin/dress.src` |
| M | `scripts/textcmd/player/hairshop.src` |
| M | `scripts/textcmd/seer/bow.src` |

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
  - Tokuno to the Yomotsu Mines (4 lines): landed at Malas 5 129, in the wall; now 5 127 (first set to 5 128, which is the Yomotsu to Tokuno row; corrected in section 4).
  - The last of a row landed on a wall tile; now where its neighbour lands: Nexus to Nexus Mine 5938 1992, Wisp Dungeon 893 1451, Kaz Darak Ruins 5543 1051, Underworld to Tartarus 7111 3954.
- Taken out, 23 lines, commented out with the reason (not deleted):
  - Stuck in a wall while the rest of the row works: Cyclops 904 1363, Ki-rin 351 1427, Ter Mur 1079 885, Coven of the Eclipse 5332 415, Trial of the Gilded Accord 6440 2624. User rule 2026-12-18: a teleporter that does nothing in the world is removed.
  - Rikktor's Lair 5226 620 (line 917): black. Line 1037 already has the real one at 5226 650.
  - Ninja Event Area 330 706: inside a solid object.
  - Nexus Outpost to and from the Underworld (8 lines, 942-949): both ends are empty map since the new map.
  - Second copies of a tile already listed: 982 (Solen Hive), 1132 (Tartarus), 1573 (Sosaria to a Cave), 1586-1588 (Poison Dungeon), 2344 and 2346 (Ter Mur). `CreateTeleporters` skips a tile that already holds a teleporter at that height, so only the first line was ever built; the Poison Dungeon copies were 2 higher and stacked a second teleporter on each tile.
- Lines 46-458 sit in a `/* */` block (the old britannia map) and are not built; unchanged.
- Left for the map editor, on the teleporter audit page: the Ter Mur Underworld and Stygian Abyss links to Sosaria (no line in the list, so no link after the wipe; deleted for good in section 4), new spots for Nexus Outpost to the Underworld, Winterwyn's way into its mine (its lines are marked "BAD TELEPORTER - REMOVE"; done in section 4), the Ninja Event Area's entrance and exit, line 2358 landing on the teleporter of the last Ter Mur line, and the named dungeons with no way in.

Expected impact:
- A world built from the list has 1,660 dungeon teleporters, none in a wall or the black, none landing a player in a wall or on another teleporter (except line 2358, left open), and none twice on one tile.
- Aetherfall Mine has a way out. The Necropolis of Nagash entrance at 5163 2659 can be used.
- After the wipe Ter Mur has no teleporter to Sosaria (its own moongates still join it to the other lands), and Nexus Outpost none to the Underworld (it gets one to the Underdark in section 4).

---

### 4. New teleporters from the map editor's sheet

Files involved:
- `scripts/include/teleporters.inc`

Notable functional changes:
- Source: the staff map editor's teleporter sheet (Google Sheet, read 2026-12-19) and his review of the teleporter audit page. Every row was checked against the list first: none uses a tile the list already has, and each pair sets the player down beside the way back, never on it.
- Added 67 lines in one block at the end of the Sosaria section, headed with a dated comment and grouped by connection (69 rows of the sheet; two taken out after the walk test, below):
  - Great Maze way out: 2784 1985 to 2786 1955 (1).
  - Nexus Outpost to the Underdark: 5793-5796 457 to 5489-5492 64 (4). The way back (5489-5492 63) was already in the list; the old way in was commented out as "BAD TELEPORTER - REMOVE".
  - Sosaria to the Mine (region `needsaname5`, section 5): 1888 2424-2426 to 5709 562-564, back from 5708 562-564 to 1887 (6).
  - Sosaria to a Cave: 3846-3847 3148 to 7048-7049 1953, back from 7048-7049 1954 to 3846-3847 3149 (4).
  - Fangbreaker Cave and Rebellion Island: 6325 1308-1309 to 426 2633-2634, back from 427 2633-2634 to 6326 1308-1309 (4).
  - Sunken Ship: to The Bone Siren from 6958 590 and back from 2893 1745-1746 (3), and 13 between its decks (16 in all).
  - The Ash-Sunken Oubliette: Underworld 6184 3769-3771 to level 1 at 7109 977-979 and back from 7110; level 1 7008 956-958 to level 2 at 7070 857-859 and back from 7071; level 2 6988 843 to the Cave (region `needsaname6`) at 5670 849 and back from 5673 850 (14).
  - Ash-Skin Sanctum: Underworld 6356 3966-3967 to level 1 at 6683 953-954 and back from 6684; level 1 6586 897-898 to level 2 at 6608 995-996 and back from 6609 (8).
  - The cave at 5896 2772 6131 2855 ("a Cave"): to and from Mountain Town 4654 2358-2359 and Wayfarer's Abyss 6745 1198-1199, 4 each, and in from the Underdark 5235-5236 107 to 6080-6081 2851 (10).
- Taken out after the walk test: the cave's two teleporters back to the Underdark, 6080-6081 2852. That row is wall, nobody can step on it; the corridor ends at 2851, where the way in lands. Commented out with the reason, for the map editor to place again (likely the teleporters at 2851 and the way in landing at 2850).
- Changed:
  - Great Maze way in (line 585): lands at 2783 1985 instead of 2784 1985, the tile of the way back.
  - Winterwyn: lines 550/551 (1068-1069 629 to the Lair of Golaroth 5183-5184 1160, where the player was stuck) taken out. The Winterwyn to Winterwyn Mine lines (1068-1069 629 to 5539-5540 2110) are back in; they had been commented out as "BAD TELEPORTER - REMOVE" while the old pair was built instead. The way back (5539-5540 2111) was already in.
- Held back: two sheet rows that both stand on Sunken Ship 7001 526 (only the first line for a tile is ever built, and one lands on the teleporter at 7127 559). Their way back (7127 558-559 to 7002 526-527) is in. The map editor fixes the rows.
- Deleted: the commented-out Ter Mur <-> Sosaria lines (the Stygian Abyss "Felucca" four, the Underworld's fourteen to 4194 3261 and the eight Sosaria entrances at 4194 3260 and 7149-7153 756), with their 2026-09-29 notes; one dated note stands in each place. User 2026-12-19: teleporters may cross realms, but the map these led to no longer exists. None of them was built, so the active list is unchanged.
- The audit (teleporter audit page) was redone on the list itself (1,727 lines and the 4 spawn-plan gates, floors measured at 3,462 points on a server copy): no teleporter in rock or the black, none landing a player in rock, none to a missing realm, no freeze. It found the four Tokuno to Yomotsu Mines lines (1759-1762) landing on the Yomotsu to Tokuno row at 3-8 128, put there by the 18 December fix (section 3); they now land at 5 127, the floor one row in. Left: line 2445 in Ter Mur lands on another teleporter (for the map editor). With the list as launch builds it, 23 named places have no way in.

Expected impact:
- A world built from the list has 1,727 dungeon teleporters (was 1,660).
- New ways into the Mine, Fangbreaker Cave, both levels of the Ash-Sunken Oubliette and of Ash-Skin Sanctum, the Cave at 5572 772, The Bone Siren, and a cave joined to Mountain Town, the Underdark and Wayfarer's Abyss. Nexus Outpost gets its way down to the Underdark, Winterwyn its way into its mine.

---

### 5. Region names from the map editor

Files involved:
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`

Notable functional changes:
- The map editor named and corrected areas in the areas sheet (2026-12-19). The records were changed on the Regions page and the Sosaria part of both files written from it with the same writer as 3.2.1 section 21; only these six regions changed. Ids, boxes and go locations are unchanged, so area policies keyed by id carry over.
  - `needsaname5` (5704 520 5787 631): Nexus Suburbs, City, is now Mine, Dungeon. The Sosaria to Mine teleporters of section 4 land here.
  - `needsaname6` (5572 772 5679 859): Solen Hive is now Cave. No Solen Hive teleporter reaches it; the Ash-Sunken Oubliette's level 2 teleporter does. On 2026-12-18 it had been joined to the Solen Hive by its sheet colour; the hive is `needsaname12` (5740 2280 6035 2547) alone, page number 33 again.
  - `needsaname30` (6580 860 6703 1007): Ash-Skin Sanctum.
  - `needsaname51` (6320 1212 6707 1415): Fangbreaker Cave.
  - `needsaname59` (7004 900 7119 999) and `needsaname60` (6984 772 7115 879): The Ash-Sunken Oubliette Lvl1 and Lvl2 (page numbers 104 and 104A). Both enter texts read "You have entered The Ash-Sunken Oubliette."
- `config/golocs_by_id.cfg` rebuilt with `pythonscripts/generate_golocs_by_id.py` (535 entries; five names and one type changed).

Expected impact:
- Walking into these places names them. The Mine at 5704 520 counts as a dungeon, not a town, for the scripts that read a region's type (house placement, town stones).

---

### 6. The giant tribes

Files involved:
- `config/npcdesc.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `config/equip.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`
- `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/std/treasuremap/guardians.cfg`
- `scripts/ai/combat/giantabilities.inc` (new), `scripts/include/oneeye.inc` (new), `scripts/ai/combat/orcabilities.inc`, `scripts/include/orcdamage.inc`
- `pkg/opt/orcs/giantflood.src` (new), `pkg/opt/orcs/giantstorm.src` (new), `pkg/opt/orcs/blast.src`, `pkg/opt/orcs/strip.src`, `pkg/opt/orcs/include/clans.inc`
- `pkg/opt/necro/darkness.src`, `pkg/opt/necro/darkcloak.src`, `pkg/systems/combat/blindingscript.src`, `pkg/systems/combat/blindingonhit.src`
- `pkg/std/snooping/snooping.src`, `pkg/opt/testbed/include/testbedmenu.inc`, `pkg/opt/testbed/include/testbedbuild.inc`, `scripts/ai/soulwhisperer.src`, `pkg/opt/quests/ai/sutek.src`

Notable functional changes:
- The Giantkin designer was written into the repo by a generator (kept with the backups, `implement_giants.py`): 102 templates in ten tribes, Stoneflank's Host 1400 to the Kin of Pyros 1490 (78 new, 24 existing giants reworked in place). Each has its own weapon (objtypes 0x38A49-0x38AAE), gear set, loot group (14000-14980), snoop pack and carving (hides, ribs, bones, vials of blood). CProp `Clan` names the tribe; `clans.inc` has the ten tribes with race "giant", shown on mouse-over.
- Tiers: Stoneflank 1-2 (lesser boss Stoneflank the Younger, tier 3), Bonecrusher Ogres and Kin of Lithos 2-4 (lesser bosses Gorvash and Lithgar, tier 5), Everwinter Yeti 3-5 (lesser boss Hoarfang, tier 6), Valley Cyclopes and Ironheart Clan 4-6 (bosses Argoth and Tarsis), Kin of Hydros and Kin of Stratos 5-7 (bosses Skath and Cirrus, super bosses Hydrael and Aeolon), Stormcrown Titans and Kin of Pyros 6-8 (bosses Thalor and Ember Jarl Hrokk, super bosses The Last Stormcrown and Ignarr). Ordinary giants have about 0.82 of the troll health per tier (20-38% above orcs); coins are the orc medians per tier.
- Retired and deleted: `hulk`, `hunchback`, `thor`, `loke`, `scourgegladiator`, `scourgecommander`, `umberhulk`, `titanwarmaster`, `fat_giant_with_weapon`, `fire_giant`, `giant_with_cauldron`, `ice_giant`, `stone_giant`, `titan_lord`; their weapons (0x7CD3, 0x7CD4, 0x7CD9, 0x9B0B, 0x9ED3), the `thor`, `loke` and `hulk` gear sets and the six corpse entries of the named ones. `ogre` and `ogrelord` gear is shared with other monsters, so the tribes got copies (`ogretribe`, `ogrelordtribe`). 34 weapon names with the tribe doubled (`EverwinterEverwinterYetiWeapon`) were fixed in itemdesc and equip; the four super boss weapons are 12d14+110.
- Moved out of Giantkin into their own type sections, with CProp `Type` changed: `forestwraith`, `bog` to Plant; `sphinx`, `blueslaad`, `babyblue` to Animal; `vortexbeast`, `klock`, `klock2`, `klock3`, `klock4` to Animated. The quest giants (`thragg`, `grukthar`, `mogrash`, `krugnak`) are untouched.
- Spawns: spawnpoint group 211 deleted and 1400-1498 added (41 groups); area groups 1402, 1404, 1405 deleted, 1400/1401 rewritten and 1406-1498 added (39 groups). Swaps where a retired giant spawned: spawnpoint 67 `hunchback` to `argoth`, 68 `hulk` to `ignarr`, 119 `thor`/`loke` to `laststormcrown`/`hydrael`, 37/117/200 `umberhulk` to `ironheartwarrior`; mixed spawnpoint group 44 no longer spawns `titan` (now a tier 6 Valley Cyclops). Area groups 501, 600, 601, 605 take the movers (`bog`/`forestwraith` 501, `babyblue` 600, `sphinx` 601, `blueslaad` 605). Treasure map guardians: block 5 has 71 creatures and block 6 has 46, every reworked boss and super boss except the Tainted Shrines, risers (CProp `rise`) and rise targets; the Glutton moved to block 5.
- The Soul Whisperer and Sutek summoning pools: `hydrael`, `aeolon`, `laststormcrown`, `ignarr` take the six places of the deleted giants.
- New words in `giantabilities.inc`, called from `OrcAlways()` and `OrcTimed()` in `orcabilities.inc`: `twominds` (Stoneflank: turns on another player within 8 tiles, or stands still), `oneeye` (Valley: for 5 s after `#OneEyeUntil` it goes for the nearest player), `rockfall` (Lithos: three marked spots, rocks 2 s later through `:broodkin:cavein`), `tideline` (Hydros: a water line through `:orcs:strip`, which pushes each mob it hit once, right after the damage: its new optional 9th parameter; code review), `stormcrown` (Stormcrown: lightning on the furthest player through `:orcs:blast` kind "lightning"). Super boss stages at 75/50/25% through `BroodStage`: `tidesrise` (Hydrael, `giantflood.src`: 5 rounds of water damage, 33% swing slow, 2% self heal), `healingword` (Aeolon: tribe mates within 12 and itself heal 15%), `eyeofstorm` (The Last Stormcrown, `giantstorm.src`: lightning every 2 s on everyone 2 tiles or more away), `burningground` (Ignarr: fire under every player within 10 after 2 s). Their numbers are listed at the top of the file.
- `oneeye.inc` `OneEyeBlind()` sets `#OneEyeUntil` on an NPC with CProp `OneEye`; called wherever a target is blinded: Darkness, the dark cloak, blinding weapons (`blindingscript.src`) and blinding armour (`blindingonhit.src`).
- `orcdamage.inc`: CProp `StoneSkin` (Kin of Lithos) takes a quarter off physical damage from Swordsmanship, Fencing, Archery and Throwing weapons.
- `blast.src`: kind "lightning" (a shadow first, then Air damage with a bolt on everyone reached); `strip.src`: water splash effect for Water strips.
- `OrcStepsIn()`: a guard whose Type is Giantkin guards any chief of its tribe, like the trolls.
- Snooping: "Giantkin" in `SNOOPABLE_MONSTER_TYPES`. Test bed: "giantkin" is a reworked type and the window shows the ten tribe names.

Expected impact:
- 102 giants in the test bed and the giant spawn groups; 14 old giant templates gone; 10 monsters count as Plant, Animal or Animated for slayers. Saved monsters of the deleted templates stop POL from starting (see Validation Notes).

---

### 7. Townsfolk of every race

Files involved:
- `config/npcdesc.cfg`, `config/names.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/opt/townstones/upgrades.cfg`, `pkg/std/tailoring/itemdesc.cfg`
- `scripts/include/townsfolkrace.inc` (new), `scripts/include/randname.inc`, `scripts/include/randname_util.inc`
- `scripts/ai/merchant.src`, `scripts/ai/banker.src`, `scripts/ai/animaltrainer.src`, `scripts/ai/gambler.src`, `scripts/ai/performer.src`, `scripts/ai/noble.src`, `scripts/ai/person.src`, `scripts/ai/townperson.src`, `scripts/ai/daves_healer.src`, `scripts/ai/setup/setup.inc`
- `scripts/misc/dressme.src`, `pkg/opt/testbed/include/testbedbuild.inc`
- `pkg/opt/alryc/textcmd/test/gargwardrobe.src` (new), `pkg/opt/alryc/wardrobestand.src` (new), `config/command_synopses.cfg`
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`, `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg`, `pkg/std/begging/begging.src`, `pkg/std/snooping/stealing.src`, `pkg/std/stealing/stealing.src` (code review)

Notable functional changes:
- Generator kept with the backups (`gen_townsfolk.py`, originals in `before/`). The 38 merchant templates are renamed `humanmerchant<job>` and copied as `<race>merchant<job>` for barbarian, darkelf, dwarf, elf, goblin, orc and gargoyle (304). `Banker`, `AnimalTrainer`, `gambler`, `performer`, `actor` and `artist` become `<race>townsfolk<job>` (48). The 44 old template names are gone. Every copy has CProp `Race`, the race plaza skin as hue (Human 33784, Barbarian 33804, Dark Elf 33877, Dwarf 33888, Elf 770, Goblin 34186, Orc 2212, Gargoyle 0) and the race word in its title ("the Dwarven Blacksmith"; Human included).
- `noblemale`, `noblefemale`, `peasant`, `townperson`, `person` and `healer` get CProp `RandomRace i1`: `TFR_RollRace()` picks one of the eight races with equal chance when they spawn.
- `townsfolkrace.inc`: `TFR_Races`, `TFR_Race`, `TFR_IsGargoyle`, `TFR_Hue`, `TFR_Word`, `TFR_NameList`, `TFR_SetBody` (through `racebody.inc`, section 8), `TFR_RollRace`, `TFR_Worded` (puts the race word after " the " or ", "), `TFR_Dress`.
- `names.cfg` lists 14-27: 400 names per gender for Barbarian, Dark Elf, Dwarf, Elf, Goblin, Orc and Gargoyle (Ultima seeds plus built names, no repeats across lists or with the human lists); human lists 5 and 6 deduplicated (1518 to 1499, 2206 to 2191). `randname_util.inc` has the constants; `RandomName()` takes `TFR_NameList()` first, so a townsperson of a race gets that race's names whatever its body.
- AI: every townsfolk script sets the gender before the body and the name (`performer.src` named before it picked the body, so a woman could get a man's name); gargoyles are dressed through `TFR_Dress()`. `merchant.src` identifies for any race's mage and scribe (by `merchant_type`, not template name). `animaltrainer.src` reads its own template's merchant type (`FindMerchantType("AnimalTrainer")` named the old template). `setup.inc` keeps a race townsperson's body and dresses gargoyles in the template's dress style.
- `healer` (`daves_healer.src`): random gender and race, "X, Dwarven Healer of ..." titles, dressme style "healer" (`DressHealer`: robe 0x1F03 and wizard hat 0x1718 in one random colour, a black, gnarled or quarter staff, shoes or boots).
- `dressme.src`: `DressGargoyle()` and `GargPiece()` give every dress style a gargish outfit (poor, mage, healer, warrior, weakwarrior, rich and the rest); `pickFrom()` fixed (it used `Random(n)` as a 1-based index, so 1 pick in n came back empty and the last entry never came up); a 0 at the front of the human beard and gargoyle facial horn lists keeps some men clean-shaven on purpose.
- `tailoring/itemdesc.cfg`: 27 gargish pieces (cloth and leather kilt, chest, arms and legs, robe, fancy robe, sash, glasses, men's and women's graphics; earrings 0x4213, gnarled staff 0x48B8, talwar 0x0908). The men's and women's pairs follow the ServUO convention.
- `stealme.cfg`: the 36 old merchant packs copied to every race's copy; `townstones/upgrades.cfg`: the 39 upgrade blocks spawn the `human...` names; test bed services spawn the renamed templates.
- Code review fixes (log: `ainotes/code-review-fixlog-20261219.md`): the decoration spawnpoints of Sosaria (447) and Tokuno (40) name the `human...` templates instead of the deleted ones (packed `S<len>:` strings rewritten with their lengths); `banker.src` sets a random gender and the race body, and gargoyle bankers wear one fixed outfit (dressme style "banker": fancy robe 0x2F1, sash 0x2); begging and both thieves' guard calls accept any human, elf or gargoyle body (`RB_FamilyOfBody`), and begging reads "Lady" and "Poor woman" from `.gender`; `person.src` dresses a gargoyle only on its first spawn.
- `.gargwardrobe` (developer): lines up gargoyles in every gargish piece and every dress style to check them in the client; a second run removes them. They stand still (`wardrobestand.src`) and are never saved.

Expected impact:
- New merchants and townsfolk show their race in body, skin, name and title. Today's town spawners use the human merchants; staff place the other races. Saved NPCs and spawnpoints with the old template names need renaming on patch day.

---

### 8. Elf body for Elf, Dark Elf and Orc

Files involved:
- `scripts/include/racebody.inc` (new), `pkg/opt/zuluitems/raceset.inc`, `scripts/misc/chrdeath.src`, `scripts/misc/oncreate.src`
- `scripts/textcmd/player/hairshop.src`, `scripts/misc/dressme.src`, `scripts/include/townsfolkrace.inc`, `scripts/ai/setup/setup.inc`
- `pkg/systems/adminpanel/include/adminactions.inc`, `pkg/systems/adminpanel/textcmd/coun/adminpanel.src`, `scripts/include/chaoseffects.inc`
- `pkg/std/spells/incognito.src`, `scripts/include/vetement.inc`, `scripts/textcmd/seer/bow.src`, `scripts/textcmd/admin/dress.src`

Notable functional changes:
- `racebody.inc`: `RB_FamilyOfRace` (Elf, Dark Elf, Orc: elf; Gargoyle: gargoyle; others human), `RB_FamilyOfBody`, `RB_BodyFor`, `RB_GhostOf` (605/606 to 607/608), `RB_RaceNumber`, `RB_IsPersonBody`, `RB_SetBody` (sets `trueobjtype` and `.race`; shows the body at once unless a spell or racial form is on, gives the dead the ghost of the new body), `RB_SetRaceBody`, `RB_HairItems`, `RB_BeardItems`.
- `SetRace()` gives the race's body (`RB_SetRaceBody`); `RemoveRace()` puts an elf body back to human. Only new race choices change a body; nobody is converted.
- `chrdeath.src`: the ghost is `RB_GhostOf(trueobjtype)` (it forced 402/403, so the engine brought elves back human); a monster form or staff body still gets the human ghost.
- Hair: every human and elf style is open to both bodies, except elf style 0x2FD2 for women (its women's paperdoll picture is an OSI art error). `hairshop.src` reads the race from `trueobjtype`, shows one list of 29 rows (window 620 high), gives elf men beards, and maps the Long and Short beards (50801/50802), which were never mapped (the shop tried to create item 50801/50802). `dressme.src` takes the same lists (`RB_HairItems`, `RB_BeardItems`), with about 1 man in 14 bald and 1 in 12 clean-shaven.
- Gender from `.gender`, not graphic 400/401: `incognito.src` (elf women got men's names), `dress.src`; elf bodies count as man and woman in `vetement.inc` and bow in `bow.src`. The admin panel's change sex and body, and the chaos gender swap, keep the body family. The admin panel's body prompt lists 605 and 606.
- `oncreate.src`: comment only; an elf or gargoyle picked on the creation screen is still made human (the shard's TazUO fork hides both buttons).

Expected impact:
- Elf, Dark Elf and Orc characters chosen from now on wear the elf body, die as elf ghosts and come back as elves; the hair shop sells every human and elf style and the Long and Short beards.

---

### 9. Ratkin on the regeneration table

Files involved:
- `config/npcdesc.cfg`

Notable functional changes:
- The 42 ratkin left out of the 3.2.1 smoothing (section 24 of 3.2.1) are on the table now, with a small step inside each tier: HITSREGEN and STAMREGEN 5 to 10 (tier 1), 6 to 12, 8 to 15, elders 10 to 18, 12 to 21, 16 to 25. Bards keep STAMREGEN 30 and only gained HITSREGEN.
- MANAREGEN: `ratmage`, `ratmanwarlock` 30 to 40, `ratmansorcerer` 38 to 45; `elderratmage`, `elderratmanwarlock` 60 to 45, `elderratmansorcerer` 76 to 50 (down to the caster table).

Expected impact:
- Ratkin heal and recover stamina faster; elder casters get mana back slower.

---

### 10. Ritual bosses: one boss flag

Files involved:
- `config/npcdesc.cfg`

Notable functional changes:
- CProp `Boss` removed from the ten tier-9 ritual bosses that also had `SuperBoss`: `korrathironscaled`, `vraxthelselfmending`, `ashkelonsoulrent`, `nethrazulbloodwyrm`, `malacharbonesovereign`, `vhareshdeathlesstyrant`, `argentyrunbroken`, `aurelianguildedscale`, `maelithratidewarden`, `zorgathraxworldeater`.

Expected impact:
- Their mouse-over shows "Super Boss" only (`mobiledata.src` listed both). Every check that reads `SuperBoss` first is unchanged.

---

### 11. Bulk orders: less gold

Files involved:
- `pkg/std/bulkorders/bulkorder.inc`, `pkg/std/bulkorders/bulkorder_matching.inc`

Notable functional changes:
- `BOD_GOLD_BASE` 350 to 280 and `BOD_GOLD_FLAT` 1000 to 800 (20% less for Smalls).
- `BOD_LARGE_REWARD_MULT` (3.0) split into `BOD_LARGE_GOLD_MULT` 1.5 and `BOD_LARGE_POINTS_MULT` 3.0, used in `BOD_TurnIn()`. The aim is the gold-per-hour rates: mining with bulk orders about 15k an hour, about 22k through Larges.

Expected impact:
- Smalls pay 20% less gold; Larges pay 1.5x their Smalls' gold instead of 3x. Points are unchanged.

---

### 12. Sosaria doors and gates out of the decoration files

Files involved:
- `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg`, `pkg/opt/decoratefacets/decor_items.txt`, `pkg/opt/decoratefacets/filtered_items.txt`

Notable functional changes:
- 63 entries removed from all three files, from the map editor's lists: 15 metal doors at 6177-6261 139-234 (z 4 and 34), 44 metal doors at 6506-6595 206-331 (z 0), and four iron gates at 6963 1455, 6963 1462, 6964 1448 and 6964 1454 (the Brimstone Catacombs of Alryc). Each matched exactly one entry per file.
- `Decor N` renumbered without gaps: `doors.cfg` 0-2856 (was 0-2919), `decor_items.txt` 0-3125 (was 0-3188). `filtered_items.txt` has no numbers. The mapgen dumps in `mapgen/` and `data/` are not changed.

Expected impact:
- A world decorated from these files has no doors or gates at those spots. The live world keeps them until it is rebuilt.

---

### 13. Recall: an error on scroll casts

Files involved:
- `pkg/std/spells/recall.src`

Notable functional changes:
- The unused `var shp := GetHP(caster)` is gone. It ran before the scroll path turns the `array{caster, spell_id}` parameter into the caster, and logged "Operator / not supported for Error and Integer" on every scroll recall.

Expected impact:
- No gameplay change; no error in the log.

---

## Validation Notes

- Diff range: `git diff --name-status 7eda2bc` on Patch-3.2.2 plus `git ls-files --others --exclude-standard`; the working tree's uncommitted changes are included (sections 4 to 13). Config files were compared block by block against `HEAD` (templates, loot groups, gear sets, spawn groups added, removed and changed), because `config/npcdesc.cfg` and others were reordered.
- Branch `Patch-3.2.2` was created from `origin/develop` at `7eda2bc` (PR #137 merged). Section 1 was written on Patch-3.2.1 first and moved here uncommitted.
- Section 1, 2026-12-18, on a copy of the server: the old destinations froze it twice (Stygian Dragon Lair). With the new destinations all 38 teleporters set the player down at the new spot and the player walked away; with the old destinations and the new `dungtele` script the player stayed on the partner teleporter, no bounce and no "stopped making progress". Ordinary teleporters still fire. `dungtele.src` compiled there with 0 errors and 0 warnings; not compiled in the repo.
- Section 2, 2026-12-18, same copy: all 24 Bonecrusher lines placed exactly as listed and walked onto; every one fired and every arrival was floor the player could walk away from. The plan was rebuilt from the new file (7 spawners, 2 gates, 0 problems) and the gates walked: Zento to the caves, the caves back to Zento (Yes/No window), and Zento to the caves again.
- Section 3, 2026-12-18, on a copy of the server, the way launch does it: every dungeon teleporter removed from the world (a test-only sweep), then `.createdungteles` once. It built 1,660 teleporters for the 1,660 active lines, each on its listed tile with its listed destination; none missing, none extra, none stacked, no errors. The 20 changed and added lines were walked onto with a character. `createdungteles`, `deletedungteles`, `goteles` and `start` compiled there with the new list (0 errors, 0 warnings).
- Sections 4 and 5, 2026-12-19, on a copy of the server like launch: every dungeon teleporter removed from the world (1,660), then `.createdungteles` once. It built 1,729 teleporters for the 1,729 active lines, each on its listed tile and height with its listed destination; none missing, none extra, none stacked. Then a character stepped onto each of the 72 new and changed teleporters: 70 fired, set the character down where listed, and it walked on from there. The two cave to Underdark teleporters at 6080-6081 2852 stand on wall, so nobody can step on them; they were taken out after the test, leaving 1,727 active lines. The whole script tree compiled there with the new list and regions: 1,496 scripts, 0 errors.
- Section 6, 2026-12-19, on a copy of the server: 1,500 scripts compiled with 0 errors, the shard started, and all 102 giants spawned with their weapons. Not fought in game.
- Section 7, 2026-12-19, on a copy of the server: compiled with 0 errors. Not tested in game; `.gargwardrobe` is there to check the gargish men's and women's pieces in the client.
- Section 8, 2026-12-19: tested on a copy of the server and in a copy of TazUO. Elves are drawn with clothes and elf paperdoll art; every human and elf hairstyle and beard draws on both bodies except 0x2FD2 on women; elf ghosts look like the human ghost and come back as elves; a polymorph ends on the elf body.
- Sections 9 to 13: not compiled or tested here. Section 12 was checked by matching all 63 spots before and after: each was in each file once before, and none is after.
- Not seen in the real client.
- On a server:
  - Templates deleted or renamed (sections 6 and 7): `hulk`, `hunchback`, `thor`, `loke`, `scourgegladiator`, `scourgecommander`, `umberhulk`, `titanwarmaster`, the six underscore giants, and the 44 old merchant and townsfolk names (`Banker`, `AnimalTrainer`, `mage`, `blacksmith`, ...). A saved NPC of one of them stops POL from starting: clean the beta save on patch day, and rename the saved merchants and spawnpoints to the `human...` templates. Saved animal trainers still on the old template log an error until renamed.
  - The new giant spawn groups (1406-1498) spawn only where an area or spawnpoint is set to them; staff place the tribes, as for the trolls.
  - The compiled `dungtele` script makes every teleporter already standing safe; nothing needs to be recreated for that.
  - `.spawnplans`, Rebuild on Bonecrusher Stronghold: removes the eight gates of 3.2.1 and builds the two of this patch. It also clears and respawns the stronghold's monsters.
  - Teleporters: `.deletedungteles` only removes teleporters standing on tiles the list names, so it can't clear what the list no longer has. Before this goes to beta, the beta data is brought over and every old dungeon teleporter is taken out of a copy of it; then `.createdungteles` builds them all from the list, as at launch.
