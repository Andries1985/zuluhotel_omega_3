# Developer Changelog - v3.2.1

Range: `335e104f`..the latest commit on Patch-3.2.1 (`335e104f` = the v3.2.0 merge, PR #134). Sections 1 and 2 went into develop with PR #135 (`eae0ee4`); sections 3 to 15 are in `a675de1` (PR #136); sections 16 to 21 are in `e825dae`; sections 22 and 23 come after it.
Branch: Patch-3.2.1
Date: 2026-12-16

---

## Scope Summary

- Total files changed: 221 (69 added, 150 modified, 2 deleted, 0 renamed). One binary: `pkg/opt/townstones/upgrades.xlsx`. Compiled script output (`.ecl`, `.lst`, `.dbg`, `.dep`) is not counted.
- Net textual delta: about +94,500 / -37,400 lines in tracked files (`git diff --shortstat 335e104f`), plus the new files; these documents included
- Largest shifts:
  - The orc clans: `config/npcdesc.cfg` (about +19,000, a new "Slayer Type sOrc" section), `pkg/systems/combat/config/itemdesc.cfg` (274 weapons), `config/nlootgroup.cfg` (267 loot groups), `stealme.cfg`, `corpses.cfg`, `equip.cfg`, `areagroups.cfg` and `groups.cfg` (80 groups each), and the new `scripts/ai/combat/orcabilities.inc` (about 2,300 lines)
  - `pkg/opt/raceplaza/config/guides.cfg` (+1,247, new): everything the eight guides say
  - `regions/regions.cfg`, `config/golocs_by_id.cfg` and `pkg/opt/areas/areas.cfg`: the 49 "Test Bed N Center" regions and areas are gone, Race Plaza is added
  - `config/nlootgroup.cfg` and `pkg/std/snooping/stealme.cfg`: coin lines of the reworked monsters
  - `config/npcdesc.cfg`: 11 retired templates out, 8 guides in, 1 renamed
  - `pkg/opt/areaspawner`: creatures per timer, saved due times, no more lost updates
  - Spawn plans (section 22): `pkg/opt/areaspawner/include/spawnplans.inc` and `spawnplangump.inc` (new), `pkg/opt/areaspawner/config/spawnplans.cfg` (new, the Bonecrusher Stronghold plan with 47 Skip boxes)
  - The troll tribes (section 16): `config/npcdesc.cfg` (a rebuilt "Slayer Type sTroll" section, 104 templates), `pkg/systems/combat/config/itemdesc.cfg` (104 weapons), `config/nlootgroup.cfg` (104 loot groups), `equip.cfg`, `stealme.cfg`, `corpses.cfg`, `areagroups.cfg` and `groups.cfg` (42 groups each), and the new `scripts/ai/combat/trollabilities.inc`
- Non-merge commits already in develop:
  - `c157aa2`: starts the 3.2.1 documents
  - `4e8e544`: `itemid.inc` and the documents
- Merge commits: PR #135 (`eae0ee4`), no changes of its own.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `ainotes/code-review-fixlog-20261217.diff` |
| A | `ainotes/code-review-fixlog-20261217.md` |
| A | `patchnotes/developer-changelog-v3.2.1.md` |
| A | `patchnotes/patch-v3.2.1.md` |
| A | `pkg/items/containers/commands/admin/storagesweep.src` |
| A | `pkg/items/containers/include/storageSweep.inc` |
| A | `pkg/items/containers/storagesweep.src` |
| A | `pkg/multis/customhousing/designwatch.src` |
| A | `pkg/opt/areas/textcmd/gm/showregion.src` |
| A | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| A | `pkg/opt/areaspawner/include/spawnplangump.inc` |
| A | `pkg/opt/areaspawner/include/spawnplans.inc` |
| A | `pkg/opt/areaspawner/textcmd/admin/spawnplans.src` |
| A | `pkg/opt/broodkin/crack.src` |
| A | `pkg/opt/orcs/blast.src` |
| A | `pkg/opt/orcs/broadside.src` |
| A | `pkg/opt/orcs/cloud.src` |
| A | `pkg/opt/orcs/dreamspread.src` |
| A | `pkg/opt/orcs/fairyring.src` |
| A | `pkg/opt/orcs/helperlife.src` |
| A | `pkg/opt/orcs/include/clans.inc` |
| A | `pkg/opt/orcs/itemdesc.cfg` |
| A | `pkg/opt/orcs/jackopen.src` |
| A | `pkg/opt/orcs/markflash.src` |
| A | `pkg/opt/orcs/orcdeath.src` |
| A | `pkg/opt/orcs/pkg.cfg` |
| A | `pkg/opt/orcs/pool.src` |
| A | `pkg/opt/orcs/shockrings.src` |
| A | `pkg/opt/orcs/slowswing.src` |
| A | `pkg/opt/orcs/strip.src` |
| A | `pkg/opt/orcs/thing.src` |
| A | `pkg/opt/orcs/trollsleep.src` |
| A | `pkg/opt/raceplaza/ai/guide.src` |
| A | `pkg/opt/raceplaza/blessing.src` |
| A | `pkg/opt/raceplaza/config/guides.cfg` |
| A | `pkg/opt/raceplaza/include/guides.inc` |
| A | `pkg/opt/raceplaza/include/placing.inc` |
| A | `pkg/opt/raceplaza/include/racebook.inc` |
| A | `pkg/opt/raceplaza/include/raceplaza.inc` |
| A | `pkg/opt/raceplaza/include/racial.inc` |
| A | `pkg/opt/raceplaza/itemdesc.cfg` |
| A | `pkg/opt/raceplaza/logon.src` |
| A | `pkg/opt/raceplaza/pkg.cfg` |
| A | `pkg/opt/raceplaza/racereminder.src` |
| A | `pkg/opt/raceplaza/showgate.src` |
| A | `pkg/opt/raceplaza/talk.src` |
| A | `pkg/opt/raceplaza/textcmd/admin/raceplaza.src` |
| A | `pkg/opt/raceplaza/textcmd/player/race.src` |
| A | `pkg/opt/raceplaza/textcmd/player/racial.src` |
| A | `pkg/opt/raceplaza/walkgate.src` |
| A | `pkg/opt/raceplaza/walkrpgate.src` |
| A | `pkg/opt/testbed/gatelist.src` |
| A | `pkg/opt/testbed/include/testbedmenu.inc` |
| A | `pkg/opt/zuluitems/raceset.inc` |
| A | `pkg/systems/combat/backstabhit.src` |
| A | `pkg/systems/combat/chillhit.src` |
| A | `pkg/systems/combat/coalshit.src` |
| A | `pkg/systems/combat/markhit.src` |
| A | `scripts/ai/combat/heldtarget.inc` |
| A | `scripts/ai/combat/orcabilities.inc` |
| A | `scripts/ai/combat/trollabilities.inc` |
| A | `scripts/ai/throwkillpcs.src` |
| A | `scripts/include/holdmonster.inc` |
| A | `scripts/include/nohealing.inc` |
| A | `scripts/include/orcclan.inc` |
| A | `scripts/include/orcdamage.inc` |
| A | `scripts/include/orchurt.inc` |
| A | `scripts/include/racepowers.inc` |
| A | `scripts/misc/virtuebutton.src` |
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| M | `config/fileaccess.cfg` |
| M | `config/golocs_by_id.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/items/containers/commands/test/wipestoragearea.src` |
| M | `pkg/multis/customhousing/decaywatcher.src` |
| M | `pkg/multis/customhousing/designhooks.src` |
| M | `pkg/multis/customhousing/include/house.inc` |
| M | `pkg/multis/customhousing/scripts/customhousedeed.src` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/customhousing/uopacket.cfg` |
| M | `pkg/multis/house/banwatch.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/opt/alchemyplus/alchemyplus.inc` |
| M | `pkg/opt/alryc/textcmd/test/testclothing.src` |
| M | `pkg/opt/areas/areas.cfg` |
| M | `pkg/opt/areas/include/areapolicy.inc` |
| M | `pkg/opt/areas/itemdesc.cfg` |
| M | `pkg/opt/areaspawner/areaspawnerentrytick.src` |
| M | `pkg/opt/areaspawner/areaspawnerfullrespawn.src` |
| M | `pkg/opt/areaspawner/areaspawnermanager.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| M | `pkg/opt/broodkin/cavein.src` |
| M | `pkg/opt/broodkin/itemdesc.cfg` |
| M | `pkg/opt/broodkin/pkg.cfg` |
| M | `pkg/opt/earth/naturestouch.src` |
| M | `pkg/opt/holybook/angelicaura.src` |
| M | `pkg/opt/holybook/apocalypse.src` |
| M | `pkg/opt/holybook/holybolt.src` |
| M | `pkg/opt/omegamounts/include/omegagumps.inc` |
| M | `pkg/opt/roleplaying/rperstone.src` |
| M | `pkg/opt/songbook/songofair.src` |
| M | `pkg/opt/songbook/songofcloaking.src` |
| M | `pkg/opt/songbook/songofdefense.src` |
| M | `pkg/opt/songbook/songofdismissal.src` |
| M | `pkg/opt/songbook/songofearth.src` |
| M | `pkg/opt/songbook/songoffire.src` |
| M | `pkg/opt/songbook/songoffright.src` |
| M | `pkg/opt/songbook/songofglory.src` |
| M | `pkg/opt/songbook/songofhaste.src` |
| M | `pkg/opt/songbook/songoflife.src` |
| M | `pkg/opt/songbook/songoflight.src` |
| M | `pkg/opt/songbook/songofremedy.src` |
| M | `pkg/opt/songbook/songofsalvation.src` |
| M | `pkg/opt/songbook/songofsirens.src` |
| M | `pkg/opt/songbook/songofwater.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/spawnpoint/spawnpointmanager.src` |
| M | `pkg/opt/testbed/gate.src` |
| M | `pkg/opt/testbed/include/testbed.inc` |
| M | `pkg/opt/testbed/include/testbedbuild.inc` |
| M | `pkg/opt/testbed/itemdesc.cfg` |
| M | `pkg/opt/testbed/keeper.src` |
| M | `pkg/opt/testbed/pkg.cfg` |
| M | `pkg/opt/testbed/textcmd/player/testbed.src` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/townstones/upgrades.xlsx` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/zuluitems/itemdesc.cfg` |
| M | `pkg/opt/zuluitems/use_racegate.src` |
| M | `pkg/opt/zuluitems/walkon_racegate.src` |
| M | `pkg/packethooks/doubleclick/doubleclick.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/std/alchemy/alchemyfunctions.inc` |
| M | `pkg/std/begging/begging.src` |
| M | `pkg/std/blacksmithy/blacksmithgump.inc` |
| M | `pkg/std/bowcraft/bowcraft.src` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/cartography/cartography.src` |
| M | `pkg/std/cooking/cooking.src` |
| M | `pkg/std/fishing/itemdesc.cfg` |
| M | `pkg/std/healing/healing.src` |
| M | `pkg/std/help/help.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/itemid/itemid.inc` |
| M | `pkg/std/runebook/customspells.inc` |
| M | `pkg/std/runebook/runebookactions.inc` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/dispel_field.src` |
| M | `pkg/std/spells/earthquake.src` |
| M | `pkg/std/spells/gheal.src` |
| M | `pkg/std/spells/heal.src` |
| M | `pkg/std/spells/recall.src` |
| M | `pkg/std/spells/teleport.src` |
| M | `pkg/std/stealing/stealing.src` |
| M | `pkg/std/tailoring/itemdesc.cfg` |
| M | `pkg/std/tailoring/tailoringfunctions.inc` |
| M | `pkg/std/taming/taming.src` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/attributes/hooks/vitalInit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `pkg/systems/combat/coilhit.src` |
| M | `pkg/systems/combat/config/enchantableitems.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/crafting/include/multicraft.inc` |
| M | `pkg/systems/playervendor/escrowsweep.src` |
| M | `pkg/systems/playervendor/include/escrow.inc` |
| M | `regions/light.cfg` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/combat/broodabilities.inc` |
| M | `scripts/ai/combat/chaosfight.inc` |
| M | `scripts/ai/combat/dgangercombatevent.inc` |
| M | `scripts/ai/combat/doppelcombatevent.inc` |
| M | `scripts/ai/combat/explosioncombatevent.inc` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/healercombatevent.inc` |
| M | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/ai/combat/raiderfight.inc` |
| M | `scripts/ai/combat/spellcombatevent.inc` |
| M | `scripts/ai/explosionkillpcs.src` |
| M | `scripts/ai/merchant.src` |
| M | `scripts/ai/setup/animalsetup.inc` |
| M | `scripts/ai/setup/sheepsetup.inc` |
| M | `scripts/include/areas.inc` |
| M | `scripts/include/bard.inc` |
| M | `scripts/include/brooddamage.inc` |
| M | `scripts/include/creature_spellcast.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dotempmods.inc` |
| M | `scripts/include/mrcspawn.inc` |
| M | `scripts/include/npcboosts.inc` |
| M | `scripts/include/objtype.inc` |
| M | `scripts/include/paragonread.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/res.inc` |
| M | `scripts/include/resourcemanager.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/items/facewhitener.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/oncreate.src` |
| M | `scripts/start.src` |
| M | `scripts/textcmd/coun/resme.src` |
| M | `scripts/textcmd/seer/info.src` |
| D | `scripts/misc/runalways.src` |
| D | `scripts/storagewipe.zip` |

---

## Detailed Changes By Theme

### 1. Correction to the 3.2.0 notes: how low the decorating panel goes

Files involved:
- none in code; the behaviour is in `pkg/items/interiordecoratortool/decoratorpanel.inc` and is unchanged since v3.2.0

Notable functional changes:
- `patch-v3.2.0.md` ("Lower down to 5 below") and section 2 of `developer-changelog-v3.2.0.md` ("Lower down to z -5") describe the first version of the panel. `DecoMove()` was changed on 2026-12-14, before 3.2.0 was merged, and the notes were not.
- The rule in the code: the lowest height is the player's own `z`. In a custom house it is never below the ground floor (`house.z + DECO_FLOOR_Z`), also when the player stands on the front steps. Below that the panel answers "You can't lower that any further."
- The upper limit in the 3.2.0 notes is right: the player's `z` + 20 (`DECO_UP_LIMIT`).
- The 3.2.0 documents are left as they were published.

Expected impact:
- No player-visible change. Only the description is corrected.

### 2. Item Identification: stand-in skills for Paladin, Bladesinger and Mystic Archer

Files involved:
- `pkg/std/itemid/itemid.inc`

Notable functional changes:
- `ItemIDClassSkillId()` returns `SKILLID_EVALINT` for Paladin and Mystic Archer and `SKILLID_ANATOMY` for Bladesinger. All three fell through to `SKILLID_ITEMID`, which is in none of their class skill lists; level 6 needs 100% of the skill points in class skills, so they could never reach the 100 needed for a container.
- The class now comes from `GetPrimaryClasseId()` (highest level, ties in `GetClasseIds()` order). It was an if-chain that took the first held class in the order Bard, Warrior, Thief, Crafter, Ranger. Only characters holding more than one class can see a difference.
- The three callers are unchanged and follow along: the 10 second wait in `itemid.src`, the container gate in `SelectItemToID()` (100 skill and 100 Intelligence) and the roll in `ItemID()`.
- As for the other stand-in classes, the roll awards 0 points. These three classes no longer gain Item ID by identifying.
- Unchanged: Bard, Warrior, Thief, Crafter and Ranger keep their skills; Mage, Powerplayer and characters without a class stay on Item ID.
- `SelectItemToID()` tests `IsA(POLCLASS_ITEM)` before `Accessible()`. `Accessible()` is false for a mobile, so a person or creature answered "You can't reach that." instead of "That's not an item!" (test book ID07, 2026-12-17).

Expected impact:
- A level 6 Paladin, Bladesinger or Mystic Archer identifies a whole corpse with 100 Intelligence.

### 3. Race plaza: the new starting area

Files involved:
- `pkg/opt/raceplaza/` (new package): `include/raceplaza.inc`, `include/guides.inc`, `include/placing.inc`, `ai/guide.src`, `talk.src`, `showgate.src`, `walkgate.src`, `walkrpgate.src`, `config/guides.cfg`, `textcmd/admin/raceplaza.src`, `textcmd/player/race.src`, `logon.src`, `racereminder.src`, `itemdesc.cfg`, `pkg.cfg`
- `pkg/std/help/help.src`, `pkg/opt/testbed/textcmd/player/testbed.src`
- `pkg/opt/zuluitems/raceset.inc` (new), `walkon_racegate.src`, `use_racegate.src`
- `scripts/misc/oncreate.src`, `pkg/packethooks/doubleclick/doubleclick.src`, `pkg/opt/roleplaying/rperstone.src`
- `config/npcdesc.cfg`, `config/equip.cfg`, `config/command_synopses.cfg`, `config/golocs_by_id.cfg`
- `pkg/opt/areas/areas.cfg`, `regions/regions.cfg`, `regions/light.cfg`

Notable functional changes:
- The scenery is part of the `britannia` map (25-250 x 3600-3825) and is not in the repo: the map files are gitignored. `PLAZA_IsInstalled()` recognises the map by the void landtile 0x1FA at its corner.
- `.raceplaza` (admin) goes there. `.raceplaza build` places 2 keep doors, the roleplayers' gate, 7 hidden race gates and 8 guides, sets the area rules if nobody has set any (safe, anti-magic, no recall in or out, no marking, no looting) and sets the global property `RacePlazaBuilt`. `.raceplaza remove` takes it all away; `.raceplaza reset` clears your own race and what the guides remember, for testing. `.raceplaza send` takes a targeted player to the plaza and refuses anybody who has a race or is in jail.
- `PLAZA_Build()` clears `RacePlazaBuilt` again when a guide or a gate could not be placed. The mark of an earlier complete build used to stay, so the command reported success and new characters kept arriving.
- `oncreate.src` sends a new character to 137,3712,0 only when the map is there **and** every guide has been placed (`PLAZA_IsReady()`). Until then the old race room is used.
- Every word the guides say is in `config/guides.cfg` (pages, replies, moods, call-outs, portraits, spots, gates, home spots, hues). `talk.src` runs one conversation per player, so a guide can talk to several players at once.
- A conversation starts on a greeting within 4 tiles, when a new character stops beside a guide, or on a double-click: the double-click packet hook handles an NPC with CProp `PlazaGuide` before anything else and no longer opens a paperdoll for it.
- The race gates are invisible to everybody but the player a guide opened one for (`showgate.src`). `walkgate.src` checks that the gate belongs to that guide and that the player has no race, moves them to the home city on `britannia_alt`, then sets race and colour.
- A player without a race can get back: `.race` (`textcmd/player/race.src`) moves them to the stone circle after 30 seconds of standing still, not from jail, while dead, hurt or in a duel or color war. Inside the plaza it works at once. `logon.src` starts `racereminder.src`, which mentions the command 10 seconds after login to a raceless player outside the plaza (never to staff).
- Two ways out of the plaza without a race are closed: the help menu's "My character is physically stuck" now ends at the stone circle for them instead of Shandalaar, and `.testbed` refuses. `PLAZA_Contains()` and `PLAZA_SendToStart()` are in `raceplaza.inc`.
- `walkrpgate.src` runs the existing roleplayer stone twice: join, then starting class. The stone no longer claims to have sent the player to Randorin.
- `SetRace()` and `SetRaceColour()` moved from `walkon_racegate.src` to `raceset.inc`, shared by the old gates and the plaza.
- The Omega race is gone from both old race gate scripts, with its first generation check.
- `LightRegion RacePlaza`, level 0. It is a region of its own, so the day/night script never darkens it.

Expected impact:
- New characters start in the plaza once the map is installed and `.raceplaza build` has been run on that server.

### 4. Coins of the reworked monsters

Files involved:
- `config/nlootgroup.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/std/stealing/stealing.src`, `scripts/include/starteqp.inc`

Notable functional changes:
- The orc clans (section 11) were built with the same rule. The numbers below leave them out.
- 241 coin stacks of the Elementals, Ratkin, Slimes, Gazers and Broodkin: tiers 1 and 2 drop copper, tiers 3 and 4 silver, tier 5 and up gold. Lesser bosses, bosses and super bosses always drop gold. Gold amounts are halved.
- Averages by rank, counted over the templates that have a loot group:

| Rank | Before | After |
|---|---|---|
| Tier 1 | 87 copper | 26,080 copper (2.6 gold) |
| Tier 2 | 51 silver | 44,451 copper (4.4 gold) |
| Tier 3 | 148 gold | 9,347 silver (93 gold) |
| Tier 4 | 277 gold | 13,866 silver (139 gold) |
| Tier 5 | 451 gold | 226 gold |
| Tier 6 | 606 gold | 303 gold |
| Tier 7 | 723 gold | 361 gold |
| Lesser boss | 902 gold | 451 gold |
| Boss | 2,932 gold | 1,466 gold |
| Super boss | 7,158 gold | 3,580 gold |

- 238 coin lines in `stealme.cfg` follow the same rule, 45,000 coins at most.
- `stealing.src`: `STEAL_COINS` (gold, silver, copper) replaces the test for gold alone. All three lose `cansteal`, `stealdiff` and `victimserial`; before, stolen silver and copper were marked `stolen`, would not stack with clean coins and were refused as stolen goods.
- `CreateFromStackString()` splits a stack of more than 60,000 into several. The largest rolls now reach about 90,000 before a paragon's `CoinMult`, and `CreateItemInContainer` refuses more than 60,000 in one go.

Expected impact:
- Less gold from tier 3 and up, more than before from tiers 1 and 2. Item loot is unchanged.

### 5. Area spawner: creatures per timer, and timers that hold

Files involved:
- `pkg/opt/areaspawner/include/areaspawner.inc`, `include/areaspawnergump.inc`, `areaspawnerentrytick.src`, `areaspawnerfullrespawn.src`, `areaspawnermanager.src`

Notable functional changes:
- New entry field `per_spawn`, 1 to 50 (`ClampEntryBatch()`, `AREASPAWNER_BATCH_MAX_CAP`). Entries saved earlier do not have it and count as 1. `PlaceAreaSpawnerBatch()` places up to that many per timer, each with its own template roll and spot, and never past the entry's target. If some of a batch found room, a miss no longer counts toward the pause threshold.
- "How many per timer" box in the normal and the Custom NPC entry editor. The entry list shows `@5m x2`, the facet census `every 300s x2`.
- `RemoveAreaSpawnerSerial()` writes `next_spawn_time` at the death. Before, only a spawn or a failed try wrote it, so the saved value was usually long past.
- The 4 hour safety sweep and the boot priming called `AreaSpawnerResetEntryCooldowns()`, which set every due time to 0: one creature per short entry came back at once, whatever its timer. They now call `AreaSpawnerReleaseStuckEntries()`, which keeps the due time. It clears the `refilling` mark of every entry at boot, and during a sweep only of entries more than 300 seconds past due (`AREASPAWNER_STUCK_GRACE`).
- `areaspawnerentrytick.src` sleeps for what is left of the timer (`AreaSpawnerEntryWait()`) instead of a full one.
- Due times are in game clock seconds, so time while the server is down does not count.
- **Lost updates.** A spawner is saved as one property, and several scripts loaded it, waited (placing a creature sleeps 100 ms per failed try, a staff window stays open for minutes) and then saved their old copy. Deaths, other entries' new creatures and due times saved in between were lost: creatures nobody counted any more, entries past their target, entries that stopped refilling. `set_critical` does not prevent this, the engine runs other scripts while a critical one sleeps. Rule now: load again after anything that waits, and load, change and save inside `set_critical( 1 )`.
  - `areaspawnerentrytick.src` claims the timer (`next_spawn_time`) and saves it before it places anything. `RegisterAreaSpawnerObject()` puts each creature on a freshly loaded record the moment it stands. It refuses, and the creature is removed, when the entry is full or gone, the spawner was switched off, or the due time is no longer the claimed one because staff stepped in. `TickAreaSpawnerEntry()` is gone.
  - `FullRespawnAreaSpawner()` works entry by entry on fresh records. An entry that is still short afterwards gets its timer; it used to wait for the next death or sweep.
  - The staff windows save through `AS_SaveLocation()`, `AS_SaveEntry()` and `AS_RemoveEntry()`, which apply only what was changed. The list toggle and the 4 hour sweep load and save in one go.
- Despawning: the serials leave the record before the creatures are removed (`TakeAreaSpawnerSerials()`, `DespawnAreaSpawnerSerials()`). A chest reports itself gone while `DestroyItem` runs and started a refill for a spawner that was being deleted.
- `config_error`, `paused_reason` and `fail_cycles` are cleared by a staff edit, by switching the spawner on and by a full entry. An old error on an entry that was already fixed switched the spawner off again.
- A paused entry that is kicked early waits out its timer; it used to stop until the next sweep.
- `AreaSpawnerRealmBounds()`: Ter Mur is 1280 x 4096 and had Ilshenar's 2304 x 1600, which pushed every box south of y 1600 onto that one row. The other realms now end on their last tile.
- Staff actions still fill at once: saving an entry, saving the spawner, switching it on, Full Respawn.

Expected impact:
- A creature on a 6 hour timer returns after 6 hours. Existing spawners keep bringing back one at a time until staff change the number.

### 6. Taming takes a creature off its spawner for good

Files involved:
- `pkg/std/taming/taming.src`

Notable functional changes:
- A successful tame calls `LeaveSpawnersForGood()` instead of `WarnManagerOfNpcDeath()`: the spawner is told once, then the `SpawnPoint`, `AreaSpawner` and `Anchor` CProps are erased. Control Undead and Spellbind already worked this way.
- Before, the pet's own death reported it gone a second time. On a spawnpoint with a maximum of 1, `spawndeath.src` then set `NextSpawn` a full timer ahead again. A spawnpoint with `GateOnDeath` could also open its gate when the pet died.
- Pets tamed before this patch still carry the marks and can do it once more.

Expected impact:
- The respawn timer of a tamed creature runs from the tame.

### 7. Monster test bed, layout 2

Files involved:
- `pkg/opt/testbed/`: `include/testbed.inc`, `include/testbedbuild.inc`, `gatelist.src` (new), `keeper.src`, `textcmd/player/testbed.src`, `itemdesc.cfg`, `pkg.cfg`
- `pkg/opt/areas/areas.cfg`, `regions/regions.cfg`, `config/golocs_by_id.cfg`

Notable functional changes:
- Portal colours (`TB_PaintGate()`, `TB_FamilyHue()`, `TB_SlayTypeOf()` in `testbed.inc`): the look of a gate follows from where it leads. The main center is a white ring (0x33DF, hue 1153), a family's square the red moongate 0x0DDA in the hue of its slay type, Shandalaar stays the blue moongate. Goblins, kobolds and minotaurs have hues of their own although their slay type is Orc. A slay type without a hue gets the plain red gate.
- `keeper.src` paints every gate once at each server start (`TB_PaintAllGates()`), so gates that already stand need no rebuild.
- The teleport sound 0x1FE is gone from `gate.src`, `gatelist.src` and `.testbed`.
- New words for `.testbed build`: `orcs`, `goblins`, `kobolds`, `minotaurs`, and the name of any clan.
- A square holds 8 rows of 14 pens (112, was 24). The north, west and east sides are iron bars 20 high, which block sight on the server; the south side is a low fence. The side bars run on for 8 tiles, so each pen has a booth only its own monster sees into.
- `TB_PlanSquares()` fills a square from the entry up, weak to strong. Bosses come last, in rows of their own with an empty stall between them, because some of their area attacks ignore walls. All sections of a family share squares.
- One moongate per family in the main center. A double-click lists its monsters, 45 to a page (`gatelist.src`).
- Healer, bank and shops are in the main center only. The 49 "Test Bed N Center" areas and regions are gone.
- Square records carry `layout := 2`. `.testbed build` refuses while squares of the old layout exist.

Expected impact:
- A server with the old test bed needs `.testbed remove all`, then `.testbed build` for every family.

### 8. Retired monsters and the barber

Files involved:
- `config/npcdesc.cfg`, `config/nlootgroup.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/spawnpoint/spawnpointmanager.src`, `pkg/opt/townstones/upgrades.cfg`, `pkg/opt/townstones/upgrades.xlsx`, `pkg/systems/combat/config/swingactions.cfg`

Notable functional changes:
- Templates deleted: `terathaneldermatriarch`, `red_solen_queen`, `mosquitos`, `insect_lord`, `barber`. No spawn group used them; comments that named them are corrected.
- `RemoveRetiredPoints()` is gone from `spawnpointmanager.src`. It removed leftover barber spawnpoints at every start.
- The `barber` town stone upgrade is gone. Equipment `barber` stays in `equip.cfg`, `person.src` uses it.

Expected impact:
- None in play. A world that still holds one of these NPCs stops POL from starting, see Validation Notes.

### 9. Swing animations and Broodkin cracks

Files involved:
- `config/animxlate.cfg`, `pkg/systems/combat/config/swingactions.cfg`
- `pkg/opt/broodkin/crack.src` (new), `pkg/opt/broodkin/itemdesc.cfg`, `pkg/opt/broodkin/pkg.cfg`

Notable functional changes:
- `animxlate.cfg`: 122 bodies added that were missing. Each printed "undefined animXlate.cfg entry" on the console.
- `swingactions.cfg`: swings for bodies 1427 (`memoryofthedeep`), 1431 (`worldpillar`) and 1432 (`firstbreath`), and for 334, 723, 739, 1575 and 1576, which nothing in this patch uses yet.
- The cracked ground (0x4000D4) has a control script that removes it after 6 seconds. A burrower that died in the second after making one left it behind until the next restart.

Expected impact:
- Three elemental super bosses show their attacks, the console is quieter, and cracks do not stay.

### 10. Skin colours

Files involved:
- `pkg/opt/zuluitems/raceset.inc`, `pkg/systems/adminpanel/include/adminactions.inc`, `scripts/textcmd/seer/info.src`, `pkg/opt/raceplaza/textcmd/admin/raceplaza.src`
- `scripts/include/res.inc`, `scripts/include/creature_spellcast.inc`, `scripts/include/dotempmods.inc`, `scripts/textcmd/coun/resme.src`, `scripts/items/facewhitener.src`
- `scripts/ai/setup/animalsetup.inc`, `scripts/ai/setup/sheepsetup.inc`

Notable functional changes:
- `SetRaceColour()` keeps the skin picked at character creation in the CProp `OriginalSkin`. The new `RemoveRace()` gives it back; `.adminpanel`, `.info` and `.raceplaza reset` use it. Before, `truecolor` held the race's colour, so a removed race left its skin behind, and a former orc who chose human kept it for good. Somebody who got their race before this patch has no saved skin and gets hue 1002.
- `FixColor()` (resurrection), `.resme` and the creature resurrection spell set `color := truecolor`. They each had a list of race colours with 1056 for an Orc instead of 2212, and it never matched "Dark Elf" or a race with an age behind it.
- `Form_RestoreBody()` gives a player their `truecolor` back, unless a tint is still running. It restored the colour from before the form, which could be a tint that had worn off since. Undoing a "color" mod no longer writes the old value back for a player, because that could be the form's colour. Ghosts keep no hue.
- Editing the colour in `.info` and the Heart of Evil also set `truecolor`; the change used to be gone at the next death or dispel.
- Rare coloured horses and black sheep keep their colour through a dispel.

Expected impact:
- A character's skin changes only through a race, staff, or an effect that ends by itself.

### 11. The orc clans

Files involved:
- `config/npcdesc.cfg`, `config/nlootgroup.cfg`, `config/equip.cfg`, `config/corpses.cfg`, `config/animxlate.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`
- `scripts/ai/combat/orcabilities.inc` (new), `broodabilities.inc`, `npcabilities.inc`, `fight.inc`, `explosioncombatevent.inc`, `scripts/ai/throwkillpcs.src` (new), `scripts/ai/explosionkillpcs.src`
- `scripts/include/orcdamage.inc`, `orchurt.inc`, `orcclan.inc`, `nohealing.inc` (all new), `brooddamage.inc`, `damages.inc`, `areas.inc`, `bard.inc`, `objtype.inc`, `randname.inc`
- `pkg/opt/orcs/` (new package): `include/clans.inc`, `itemdesc.cfg`, `pkg.cfg`, `pool.src`, `thing.src`, `jackopen.src`, `blast.src`, `strip.src`, `fairyring.src`, `cloud.src`, `shockrings.src`, `slowswing.src`, `markflash.src`, `orcdeath.src`, `helperlife.src`
- `pkg/systems/combat/`: `chillhit.src`, `markhit.src`, `backstabhit.src`, `coalshit.src` (all new), `blindingscript.src`, `coilhit.src`, `hooks/omegaattack.inc`
- `scripts/misc/death.src`, `pkg/opt/broodkin/cavein.src`, `pkg/packethooks/megacliloc/mobiledata.src`, `pkg/std/snooping/snooping.src`
- `pkg/std/spells/`: `teleport.src`, `gheal.src`, `heal.src`, `dispel_field.src`, `earthquake.src`; `pkg/std/healing/healing.src`
- `pkg/opt/holybook/`: `holybolt.src`, `angelicaura.src`, `apocalypse.src`; `pkg/opt/earth/naturestouch.src`, `pkg/opt/versebook/include/versefunctions.inc`, 15 songs in `pkg/opt/songbook/`

Notable functional changes:
- 267 monsters in 24 groups (20 clans and 4 rulers), plus their summons and two helper templates (`yarraswolf`, `voicecopy`). Spawn groups and area groups 2000 to 2398, 80 of each; loot groups 20000 to 23980, one for each monster; weapons 0x388CF to 0x389E0; items 0x4000F0 to 0x4000F7.
- CProp `Clan` on each of them. `OrcClan()` in `:orcs:clans` gives the name, colour and race, and `mobiledata.src` shows it on mouse-over.
- Abilities are words of the CProp `Tricks`, as for the Broodkin. A word can carry numbers behind colons (`sgores:20:3:7:40:60:2,shieldblow`), read into `brood_args` and fetched with `OrcArg()`. Every word and its numbers are listed at the top of `orcabilities.inc`. An ability takes its own spoken words from CProp `Say<Word>`.
- Other new CProps: `HitHook` (the monster's abilities answer hits), `OneHit`, `PotDamage` and `PotCloud` (thrown bombs with their own damage, or spore clouds), `Instrument` (drum, lute, tambourine or flute instead of a harp), `CaveMark` and `CaveHue`, `DigHue`, `AcidPools i2` (the pool lands under whoever hit it). Weapon CProp `DarkSeconds` sets how long a blinding hit lasts.
- `fight.inc` reads `NpcAbilNewTarget()` once a turn, so an ability can change the target, and `NpcAbilHoldsTarget()`, so a duel is kept. Before, `opponent` could not be changed from outside the loop.
- Damage rules are in `orcdamage.inc`, called from `brooddamage.inc` and `ApplyTheDamage()`. Bonuses of the same kind do not add up, the highest counts.
- Items that can be attacked: itemdesc `Attackable 1` plus the item branch `OmegaAttackItem()` in the attack hook. A swing always lands and takes 1 of the item's health, without skill gain, hit script or wear; a bow still uses its ammunition. `thing.src` looks after the red banner, powder kegs, fire bowls, walls and the jack in the box.
- The Threadcutter's walls also give way to spells: Dispel Field takes one piece, a player's Earthquake or Apocalypse the whole ring. Near him nobody can recall, gate or teleport (`#NoTravelUntil`).
- `HealBlocked()` in `nohealing.inc`: after the Weeping Bull's wail nobody can heal somebody else for a few seconds. It is in every bandage, heal spell, song and prayer.
- No ability takes anything out of a player's pack or off their body. Only the shield blow costs a shield durability, 1 a minute.
- New AI `throwkillpcs`: throws while it walks in, then fights with a club.
- `explosionkillpcs.src` rewritten for every monster that uses it. It read `theammo`, which is only set the first time the AI starts, so after one restart the monster ran from anybody within 4 tiles for good and made a new halberd with every step. Now it backs off, takes one halberd when cornered for 50 steps, and goes back to its bow.
- `ReflectEvery`: the first mirror is up at once. It used to come N seconds into the first fight. This changes every template that uses it.
- Burrowing monsters, Broodkin included, show dust and cracks where they dig in, a trail on the way and a burst where they come up.
- Deleted templates: `goblinbow`, `goblinswordandaxe`, `gretchenaxe`, `gretchenbow`, `kobold2`, `kobold4`. Renamed: `Koboldhorseman` to `koboldhorseman`. Deleted spawn groups: 10 to 13, 30 to 32, 78, 115 and 206. Deleted area groups: 800, 801, 802 and 804.
- Orcs and kobolds that became bosses or much stronger are out of the mixed dungeon groups 37, 39, 83, 88, 89, 98, 104, 105 and 200.

Expected impact:
- The clans are in the test bed, and templates that kept their name show the new version in the mixed dungeon groups. The new groups are used nowhere until staff place them. A spawner that was set to one of the deleted groups needs a new one.

### 12. Monsters notice being hit

Files involved:
- `scripts/ai/combat/fight.inc`, `chaosfight.inc`, `raiderfight.inc`, `spellcombatevent.inc`, `healercombatevent.inc`, `doppelcombatevent.inc`, `dgangercombatevent.inc`
- `scripts/include/paragonread.inc`, `scripts/include/npcboosts.inc`, `scripts/ai/setup/animalsetup.inc`
- `config/npcdesc.cfg`

Notable functional changes:
- `EnableCombatEvents()` added `EVID_PEACEMADE` (0x206) to `SYSEVENT_ENGAGED` (0x2) and `SYSEVENT_DAMAGED` (0x8). The bits overlap and the sum is 0x210, so the bit for damage was off in every fight since the first commit. `EVID_` events arrive without being switched on, so the constant is left out. Never add an `EVID_` constant in `EnableEvents()`.
- That wakes up code that was always there: the 1 in 6 switch to whoever hits the monster, running away below `flee_point` (10%), casters healing themselves, slimes splitting, `AcidPools`, `FleesFire` and the acid spit on a hit.
- Limits, because the plain fix played badly in tests:
  - `ParagonFleePoint()` returns 0 for `LesserBoss`, `Boss`, `SuperBoss` and `Champion`, and for a monster that has fled once (CProp `#HasFled`, set in `flee()`). A boss with 8,000 health ran through its last 10% without fighting back. `animalsetup.inc`, used by the fire breathers, now asks it too.
  - `MayHealItself()`: a caster heals itself at most once every 10 seconds when hit. One caster boss cast 23 heals in 45 seconds and about 6 attack spells; it is now 4 and 9.
  - `flee()` no longer erases `killme`, so a split slime still cannot split again and still dies off.
- The eight `evil...shrine` templates have CProp `Boss`.

Expected impact:
- Every fight on the shard is livelier. Damage dealers draw monsters away from a tank.

### 13. What the races can do

Files involved:
- `scripts/include/racepowers.inc` (new), `pkg/opt/zuluitems/raceset.inc`, `walkon_racegate.src`
- `pkg/opt/raceplaza/`: `include/racial.inc`, `include/racebook.inc`, `blessing.src`, `textcmd/player/racial.src`, `logon.src`, `walkgate.src`, `config/guides.cfg`
- `scripts/misc/virtuebutton.src` (new), `pkg/systems/attributes/hooks/vitalInit.src`, `scripts/include/damages.inc`, `pkg/systems/combat/hooks/omegaattack.inc`
- `scripts/ai/combat/heldtarget.inc`, `scripts/include/holdmonster.inc` (both new), `fight.inc`, `chaosfight.inc`, `scripts/ai/chaosmultikillpcs.src`
- `scripts/include/resourcemanager.inc`, `pkg/systems/crafting/include/multicraft.inc`, `pkg/opt/alchemyplus/alchemyplus.inc`, and the crafting scripts of Alchemy, Blacksmithy, Bowcraft, Carpentry, Cartography, Cooking, Inscription, Tailoring and Tinkering

Notable functional changes:
- `racepowers.inc` holds the numbers and the passive abilities. `RaceOf()` reads the start of `title_race`, so any age of a race matches.
- Stats: `RaceStatsGive()` adds them once, up to the normal cap plus stat potions, and keeps what was really given in CProp `RaceStats`. It runs at the race gate, and at login for somebody who chose earlier. `RemoveRace()` takes exactly that away.
- Vitals: `vitalInit.src` adds 12% (or 6% + 6%) of the trained stat to the maximum, and the race's percentage to the whole regeneration rate.
- One wait of 300 seconds for the abilities that have one (`RACE_WAIT`, CProp `RacialNext`). Hex and Rally are also limited for the one who receives them.
- `RaceDamage()` in `ApplyTheDamage()` handles First Blood, Rally, Hex and Nature's Blessing. `RaceSlips()` in `CheckHitChance()` handles Slippery, for weapon hits only.
- `CraftCharge()` replaces `ConsumeResource()` for the materials of a finished craft. `RaceFreeCraft()` is asked once per craft, and a whole batch is one craft. Smelting ore and the refinement stone are left out.
- War Cry: `HoldMonster()` writes `#HeldBy` = { serial, end }, and the fight loops keep the monster on that player, spells included. CProp `TauntResist` on a template is the chance in percent to ignore it. Peacemaking and provocation end it. The monsters on `stormkillpcs` pick their own targets and are not held.
- The engine starts `misc/virtuebutton` when a player double-clicks the virtue symbol. It opens the race book.

Expected impact:
- Every race has a purpose against monsters. Nothing in it works against players, except that the extra stats and vitals always count.

### 14. Houses

Files involved:
- `scripts/start.src`, `scripts/misc/runalways.src` (deleted), `pkg/multis/house/banwatch.src`, `pkg/multis/house/multiDeed/use.src`
- `pkg/multis/customhousing/`: `decaywatcher.src`, `designwatch.src` (new), `designhooks.src`, `uopacket.cfg`, `sign.src`, `include/house.inc`, `scripts/customhousedeed.src`
- `pkg/systems/playervendor/include/escrow.inc`, `escrowsweep.src`
- `scripts/include/spelldata.inc`, `pkg/std/spells/recall.src`, `teleport.src`, `pkg/std/runebook/customspells.inc`, `runebookactions.inc`

Notable functional changes:
- `misc/runalways.src` was meant to start `:house:banwatch` and `:customhousing:decaywatcher`, but nothing started it. `scripts/start.src` starts both now.
- The decay sweep had never run, so it refreshes each house once (CProp `DecayStarted` on the sign) before it may demolish it. `Abandoned_Timeout` is one year.
- `.escrow` lists: a datafile without a package in its name opens in the folder of the running script, so a static house wrote its list where `.escrow` never looked. `ESCROW_LIST_PACKAGE` names the folder. `Escrow_RelistHousePackages()` puts packages that were already filed wrongly back on their owner's list, 10 minutes after a start and then once a day. Warrior for Hire keeps its own lists.
- `customhousedeed.src` asks "Buy it?" before it creates anything, then checks the house limit and the spot again.
- Design tool: `HookDesignErase` is gone, and floor tiles may go on the front-steps row. TazUO PRs #1300 and #1303 fixed both in the client. The north and west borders are still refused.
- No spells, recalls, gates or runebooks while `house_editing` is set. `designwatch.src` cleans up when something else moves the player out, which the engine does not do.
- `multiDeed/use.src` shows the engine's reason when a placement fails.

Expected impact:
- Bans hold in static houses, unused custom houses decay, and goods from a house that was given up can be collected.

### 15. Smaller fixes

Files involved:
- `pkg/opt/omegamounts/include/omegagumps.inc`, `pkg/opt/alryc/textcmd/test/testclothing.src`

Notable functional changes:
- `OM_ApplyHue()`: "None" shows the type's own colour at once (`OM_EffectiveHue()`).
- `.testclothing` (staff): `GetConfigIntArray` reads one number per line, so every bag held only its first piece. It now splits the line.

Expected impact:
- As described. `.testclothing` is for staff only.

### 16. The troll tribes

Files involved:
- `config/npcdesc.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `config/equip.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`
- `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/std/treasuremap/guardians.cfg`
- `scripts/ai/combat/trollabilities.inc` (new), `scripts/ai/combat/orcabilities.inc`, `scripts/include/orcdamage.inc`, `scripts/include/damages.inc`
- `pkg/opt/orcs/trollsleep.src`, `pkg/opt/orcs/dreamspread.src`, `pkg/opt/orcs/broadside.src` (new), `pkg/opt/orcs/include/clans.inc`
- `pkg/opt/testbed/include/testbedmenu.inc`, `pkg/opt/testbed/include/testbedbuild.inc`

Notable functional changes:
- The Trolls designer was written into the repo by a generator (kept with the backups, `implement_trolls.py`): 104 templates in ten tribes, Longtooth 1300 to the Wakened 1390. Each has its own weapon (objtypes 0x389E1-0x38A48), gear set, loot group (13010-13980), snoop pack and carving. CProp `Clan` names the tribe; `clans.inc` has the ten tribes with race "troll", shown on mouse-over.
- Retired: `finntroll`, `omegatroll`, `troll_lord` (its place is `longtoothsergeant`). Spawnpoint groups 25-28 and 210 are deleted; area groups 1300-1304 are replaced by 1300-1398 in both files. The mixed dungeon groups keep the rung 1-3 trolls they had; the retired ones, the chiefs and the trolls that moved to the harder rungs were taken out (as for the orcs). Treasure map guardian `creature26` is `rubyjaw` instead of `finntroll`.
- Four gear sets other monsters also wear got a copy for the trolls (`trollarchertribe`, `troll6tribe`, `trollwarlordtribe`, `trollkingtribe`); the old `troll_lord` set stays because `mongrel` wears it.
- Every troll: CProp `Tricks` starts with `moss` (troll blood: 1% every 2 s, fire stops it for 15 s), `BroodHook i1`, `SayMoss`. Hit hooks on the two plate wearers and the Hoardkeeper. Throwers use `throwkillpcs`; the Stonecasters' markers use `:combat:markhit`.
- New words in `trollabilities.inc`, called from the switches in `orcabilities.inc`: `rime`, `freezebreath`, `remembersfire`, `children`, `oath`, `bellow`, `hoardcarrier`, `hoardfever`, `everythingred` (a red-hue table from the client's hues.mul), `rubies`, `stew`, `earthshaker`, `twoatonce`, `dream`, `longsleep`, `oldmagic`, `theywere`, `broadside`, `rally`, `toll`, `game`. Their numbers are listed at the top of the file.
- `TrollCall()`: helpers of CProp `CallTemplate` get `noloot`, `LeaderSerial` and `saveonexit 0`, and fall back to the caller's own tile when the spot beside it is blocked.
- `trollsleep.src` (sleep and stun): sets `paralyzed` only when the player is not already held, keeps a sleeper down when a "p" temp mod runs out, and at the end frees only what it held itself and never while a "p" mod still runs.
- `orcdamage.inc`: `#SleepUntil` (Meltzar asleep) takes all damage away; `TrollNoteFire()` keeps who burned the Frozen Mother (CProp `RemembersFire`), called from the fire stamp in `damages.inc`.
- `OrcStepsIn()`: a guard whose Type is Troll also guards any chief of its tribe (LesserBoss, Boss, SuperBoss); the orc Elite Guard still guards only the captain and the king.
- Coins follow the smoothed curve (section 17). Ordinary trolls of tiers 5-8 and the lesser bosses have MagicItemChance 10 points higher than the orcs, for their extra health. Rubyjaw has `Item 2d4+2 Ruby` in his loot group; Hoard fever no longer puts rubies in his pack during a fight.
- Test bed: "troll" is a reworked type (`TBM_ReworkedTypes`), and the window shows "Brigant's Crew" and "The Wakened".
- Numbers the cards did not give, picked here: slam t7 70-100 / t8 90-130, boulder t4 30-45 / t6 50-75 / t8 90-120 / t9 120-160, volley t5 40-60 / t6 50-70, hurl t6 30-45 / t7 40-60 / t8 50-70, shockline 110-150, old magic 120-160, broadside 90-120, powder pots 40-60, runs you down 50-75, charge 60-90.

Expected impact:
- 104 new trolls in the test bed and the troll spawn groups. Fire is their weak spot. The Finntroll and the Omega Troll are gone.

### 17. The gold curve, smoothed, and cheaper treasure

Files involved:
- `config/nlootgroup.cfg`, `pkg/std/snooping/stealme.cfg`
- `pkg/opt/zuluitems/itemdesc.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/std/tailoring/itemdesc.cfg`, `pkg/std/fishing/itemdesc.cfg`

Notable functional changes:
- The coin stacks of all 520 reworked loot groups were scaled by MagicItemLevel to a smooth curve (about 50,000 gold an hour at tier 8 and 75,000 at tier 9, coins and sold drops together): t4 x1.093, t5 x0.728, t6 x0.656, t7 x0.685, t8 x0.684, t9 x0.724; tiers 1-3 unchanged. The steal packs in `stealme.cfg` follow the same factors.
- `VendorBuysFor` of all 144 items in the loot groups Pentagrams, GMArmor and GMWeapon is a third of what it was (a pentagram piece 9 sells for 3,000, most GM pieces for 6,667, the Shield of Alryc for 16,667). Their drop chances are unchanged.

Expected impact:
- Less gold from tier 5 and up and from bosses; tier 4 slightly more. Selling pentagrams and GM pieces pays a third.

### 18. Vendor stock boxes and the storage sweep

Files involved:
- `pkg/items/containers/storagesweep.src`, `pkg/items/containers/include/storageSweep.inc`, `pkg/items/containers/commands/admin/storagesweep.src` (new), `scripts/start.src`, `scripts/storagewipe.zip` (deleted)
- `scripts/ai/merchant.src`, `scripts/include/mrcspawn.inc`, `pkg/items/containers/commands/test/wipestoragearea.src`, `config/fileaccess.cfg`

Notable functional changes:
- `start.src` starts `:containers:storagesweep` at every boot (it replaces the disabled old storage wipe): vendor stock boxes and pet packs whose NPC no longer exists are removed; totals go to the console and every box to `log/storagesweep.log`. `.storagesweep` (admin) reports the same list, `.storagesweep now` removes them.
- `merchant.src`: a vendor still without its boxes after 30 seconds builds them itself (`box_waits`); before it waited forever. `mrcspawn.inc`: a brand-new vendor first clears boxes under its serial, which an earlier NPC left (POL reuses serials after an NPC wipe).
- `fileaccess.cfg`: every package and core script may append `.log` files; until now only spawnpoint could, so the account, activity, loot, datafile, sysbook, magery and storage sweep logs were refused. `wipestoragearea.src` writes to a `.log` file to match.

Expected impact:
- Vendors keep or rebuild their stock, and a new vendor no longer sells an old one's goods. Staff logs are written again.

### 19. Roleplayers, begging, healers and smaller items

Files involved:
- `pkg/opt/raceplaza/walkgate.src`, `pkg/opt/raceplaza/config/guides.cfg`, `pkg/opt/roleplaying/rperstone.src`
- `pkg/std/begging/begging.src`, `scripts/ai/combat/healercombatevent.inc`
- `pkg/systems/combat/config/enchantableitems.cfg`, `pkg/std/tailoring/itemdesc.cfg`

Notable functional changes:
- `walkgate.src`: a player with CProp `IsRPer` wakes up in Randorin (6292, 2623, 35, britannia_alt) whatever race gate they take. The guide's line names Randorin and the ivy wall.
- `rperstone.src`: the class stats (100s) wiped the race's +10 while CProp `RaceStats` still said it was given; it is now erased and `RaceStatsGive()` runs again.
- `begging.src`: skill / 4 (was / 3) and 25 coins a Bard level (was 10).
- `healercombatevent.inc`: the healer is in its own friend list, so healing itself there skipped the 10-second self-heal limit; it now checks `MayHealItself()`.
- `enchantableitems.cfg`: `furcape`. `tailoring/itemdesc.cfg`: `Armor 0x2683 HoodedShroud`, so the present shrouds (9859) and the race plaza guide's shroud are real items.

Expected impact:
- As described.

### 20. Test bed window, and documents for helpers

Files involved:
- `pkg/opt/testbed/include/testbedmenu.inc` (new), `pkg/opt/testbed/textcmd/player/testbed.src`, `pkg/opt/testbed/gatelist.src`, `pkg/opt/testbed/include/testbed.inc`, `pkg/opt/testbed/include/testbedbuild.inc`, `pkg/opt/testbed/keeper.src`, `pkg/opt/testbed/pkg.cfg`, `config/command_synopses.cfg`
- `.claude/skills/escript-gotchas/SKILL.md`, `.claude/subagent-briefing.md`

Notable functional changes:
- `.testbed` without words, and a double click on any test bed moongate, open the test bed window (`testbedmenu.inc`): one row per slay type, reworked ones first; Go, a list of pens with Go and Respawn, the main center. A player may respawn only a pen whose monster is dead and waiting; staff always. Administrators and developers also get Build, Rebuild and Remove per type, Build all and Remove all. The travel, build and remove code moved there from `testbed.src`.
- `TBM_RemoveType()` returns -1 when another build or remove is running; Remove and Rebuild then say so instead of "Removed".
- The escript gotchas skill and the subagent briefing gained notes on reserved words as member names, arrays without `.join()`, and a missing cfg property being an error.

Expected impact:
- BETA: the window and player respawn are open to every player on purpose (see the release checklist).

### 21. Named regions and areas in every realm

Files involved:
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg` (generated by `pythonscripts/generate_golocs_by_id.py`)
- `pkg/opt/areas/include/areapolicy.inc`, `pkg/opt/areas/itemdesc.cfg`, `pkg/opt/areas/textcmd/gm/showregion.src` (new)

Notable functional changes:
- `regions.cfg`: 312 -> 535 regions; new ones in Ilshenar (91), Ter Mur (49), Malas (47) and Britannia (37), each with `Type`, `EnterText`/`LeaveText`, `:areas:EnterArea`/`LeaveArea` and a `GoLoc`. The duplicate `TokunoDungeons` block (no `Id`) is gone; `Tokuno Dungeons` stays as the background of the dojos and the Yomotsu Mines, which now have regions of their own. Regions with an active enter text: 246 -> 477 (Luna, Umbra, Royal City, Gargoyle Palace, Gargoyle Queen, Holy City and Ter Mur Shrine Of Singularity had theirs commented out). Cities outside the old `britannia` map: 62 -> 89.
- `areas.cfg`: an area for every region (311 -> 535 ids).
- Both files are sorted by size (the user's rule): `regions.cfg` lists each realm's regions biggest to smallest after its World region (the later region wins), `areas.cfg` smallest to biggest with the World area last (the first rectangle that matches wins). The smaller area always wins any overlap. This also fixed `Sosaria Dungeon Area` (type Dungeon) hiding every Sosaria dungeon and Rikktor's Lair.
- `golocs_by_id.cfg`: 75 -> 535 entries, read by `.go`, `.info` and the test runebook. Every region has a `GoLoc`: the hand-placed spot from `config/golocs<realm>.cfg` that falls inside it, else the standable tile nearest the middle of its largest walkable patch, worked out from the map files. Existing `GoLoc`s were kept.
- Box fixes (user, 2026-12-18): The Crystal Fens min X 1108 (out of Luna); Luna max Y 659 so the Grand Arena sits inside it; Umbra min Y 1248, the Corrupted Forest max Y 1247 and its second box min Y 1248; Raptor Island max X 851 and Spider Island max Y 3775 (out of Holy City Island); Slith Valley 1008 3096 1239 3503 (out of Spider Guarde and Royal City: Residental); Shandalaar: South 1432 1960 1543 2039 (its min Y was above its max Y); Shandalaar Bank 1392 1852 1415 1875, the bank building at 1405 1865 32 (it had the Farmlands' box), and new Shandalaar Bank Basement 6532 120 6571 147 (City, go 6535 141 11), where the teleporter at 1396 1866 inside the bank lands; Janacres 3028 2536 3371 2887 and Janacres Town 2904 2620 3027 2727 (their boxes were the wrong way round and the wrong size); Isle of Dreams 2948 3072 3223 3331 (it was only 20 tiles tall); Doom Gauntlet and Stygian Abyss: East back on the map boxes. Deep-Forge Bastion 74/74A/74B are named Lvl1/Lvl2/Lvl3. New: Aetherfall Mine 7032 2096 7063 2135 (go 7061 2109 25, where the Faymoor Island teleporter lands); `a Cave` (acave5) ends at y 2039.
- `Type City` (blocks house placement) on Stonemoor, Stonemoor Mine, Shandalaar Mine, Ley-Forge Sanctum, Nexus Suburbs, Winterwyn Mine, Faymoor Mine and both areas named Mine (77, 78).
- `areapolicy.inc`: `ResolveInheritedMask()`. An area whose own mask is 0 takes the mask of the next area around it, in the same first-match order, so a name-only area inside a city keeps the city's rules. A deliberately rule-free spot inside a ruled area is no longer possible.
- `.showregion` (GM): names the engine's region at your spot, prints its `regions.cfg` block and the `areas.cfg` entry, warns when they disagree, and lays edge markers (item 0x6902, `SaveOnExit 0`) within 40 tiles for 3 minutes; green = the region as the engine paints it (whole 4x4 zones), red = the area box when it differs. `.showregion off` clears them.

Expected impact:
- Many more "You have entered ..." messages; town rules hold inside the places within them.
- No houses can be placed in Stonemoor and the eight mines and halls set to City.

---

### 22. Spawn plans, and Bonecrusher Stronghold filled

Files involved:
- `pkg/opt/areaspawner/config/spawnplans.cfg` (new): the plan file, with the Bonecrusher Stronghold plan
- `pkg/opt/areaspawner/include/spawnplans.inc` (new): reading, checking, building and removing plans
- `pkg/opt/areaspawner/include/spawnplangump.inc` (new): the `.spawnplans` windows
- `pkg/opt/areaspawner/textcmd/admin/spawnplans.src` (new): `.spawnplans` (Admin), `config/command_synopses.cfg` regenerated
- `pkg/opt/areaspawner/include/areaspawner.inc`: Skip boxes
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`: the four Bonecrusher Stronghold areas renamed

Notable functional changes:
- A spawn plan fills a whole place with area spawners and moongates from `spawnplans.cfg`, which staff edit outside the game. Blocks: `SpawnPlan <plan>` (Title), `PlanArea <plan>_<area>` (Plan, Title, Order, Realm, then `Area <areas.cfg id>`, `Box <min_x> <max_x> <min_y> <max_y>` or `Point <x> <y>`, any number of `Skip` boxes, and `Line <group|npc> <ref> <fewest> <most> <minutes> <at once>`), `PlanGate <plan>_<gate>` (Plan, Name, `At` and `To` as `<realm> <x> <y> <z>`, optional Color). The file header explains every line.
- A plan's spawners are ordinary area spawners named `plan_<block name>` (`.areaspawner` shows and edits them), of the Area kind, or Individual for a `Point`. Their records carry two new fields, `plan` and `plan_area`. Build creates the record, sets the box, adds the lines (minutes stored as seconds), switches it on and starts `:areaspawner:areaspawnerfullrespawn`, so every line fills at once and the timers take over from there.
- Gates are blue moongates (0x7010, `bluemoongate2`), the same item and CProps (`GateDestX/Y/Z/Realm`, `IgnoreCheck 1`) as the staff gates in the Zento plaza, plus `SpawnPlan` and `SpawnPlanGate`. A pair is two gates whose `To` stands on the other gate: `scripts/items/moongate.src`'s JustGated flag stops the bounce, which only clears when the gate's z is the real ground height, so every gate stands at the height a character stands at there.
- What a plan built is kept in the datafile `:areaspawner:spawnplans` (one element per plan: spawners, gate serials, a signature of the plan's text, when and by whom). Remove takes exactly that away (spawners with their monsters through `DeleteAreaSpawner()`, gates only when they carry the plan's name), also parts no longer in the file. Nothing a plan did not build is touched.
- A plan is checked before anything is built: unknown realm, area id, group or npc template, a bad Box, Point, Skip or Line, all listed in red in the window; a plan with any problem builds nothing.
- `.spawnplans` (Admin): the list of plans with their state (not built, or areas built, monsters up and gates placed), "the file changed since it was built" when the plan's text no longer matches the signature, and Build, Remove, Rebuild (remove, then build from the current file, with a yes/no question) and "Reload the file" (`UnloadConfigFile`, so an edit needs no restart). The plan window lists every area with its box, Skip count, lines and how many are up, with Build, Remove and Go each, and every gate with Go.
- `areaspawner.inc`: `ResolveAreaSpawnerBox()` and `ClampBoxToRealm()` carry the record's `skip` boxes; the new `AreaSpawnerRollSpot()` rolls a spot again (up to 30 times) when it falls in one, and all four placement routines (critters, items, chests, custom NPCs) use it. A record without `skip` behaves as before.
- The Bonecrusher Stronghold plan, from the plan page picks of 2026-12-18: Caves (Marrowmaw harder medium 41-46 every 15 min, harder high 14-16 every 30), Warforge (Pitforge harder medium 28-31, harder high 9-10, Forgemaster Drozh every 90), the arena (The Orc Brute every 90, box 7012-7022 x 706-718 on the arena floor), Bone Pit (Marrowmaw harder high 16-18), the altar (Great Grummuk every 90, beside the altar platform), Throne of Urgoth (both clans' harder high, 7-8 each) and Urgoth (every 120, in the hall at the foot of the throne stairs). Head counts: one ordinary monster per 75 floor tiles, as in live's tougher dungeons (measured on the live save of 2026-12-18); timers follow the area spawner rules, a harder rung timing like rung 1, 2 or 3.
- Gates: Zento plaza 743 1264 30 (tokuno, in the row of staff gates below the Testbed gate) and the caves at 6762 609 -20; caves 6869 570 -40 and the Warforge at 7050 733 -19; Warforge 7094 689 -65 and the Bone Pit at 6824 670 0; Warforge 7014 743 -40 and the throne room at 6933 742 -20. The cave end of the Warforge pair is on the cave floor: the opening at 6869 567 is a sealed nook.
- 47 Skip boxes keep monsters out of sealed pockets (rock seams, the blood-pool hollow, the fort's back room, nooks in the pit), found by comparing every walkable piece of the map with the server's pathfinding.
- Area names: Bonecrusher Stronghold: Caves / Warforge / Bone Pit / Throne of Urgoth (ids `bonecrusherstronghold4`, `bonecrusherstronghold`, `bonecrusherstronghold3`, `bonecrusherstronghold2` unchanged), with their enter and leave texts, also on the Regions page.

Expected impact:
- Bonecrusher Stronghold is a full orc dungeon once `.spawnplans` builds it on a server: about 135 monsters of tier 6 to 8, four bosses and Urgoth, reached by a moongate in the Zento plaza.
- No change to any existing area spawner.

---

### 23. Malas filled for new characters

Files involved:
- `pkg/opt/areaspawner/config/spawnplans.cfg`: the `malas` plan (31 areas, 2 gates)

Notable functional changes:
- From the Malas plan page picks of 2026-12-18. Only reworked families, tier by distance from Luna and Umbra: tier 1 near the towns (330 to 368 monsters), tier 2 further out (789 to 877), tier 3 in the far places (173 to 192); 1,292 to 1,437 in all. Dungeons (Doom, the Labyrinth, Bedlam, the Citadel, the Tokuno and Ninja areas), the Tomb of Maabus, Hanse's Hostel and the places inside Luna are not part of it, and the Luna and Umbra outskirts were left out by the user's pick.
- Tier 1: Crystal Fens west of 1475 (Slime and Ratkin Peons), the Crystal Cave (Beholder Peons, 30), Albino Tree (Slime Peons), the Corrupted Forest west of 2183 (Slime and Beholder Peons, Ratkin Warband), the Umbra Brigand Camp (Deepdelve kobolds), and the five orc outposts (Ratkin Peons, group 400: Crystal Fens 9-10, Northern 14-16, Desert 12-13, Orc Fort 3-4, Crags 2; one per 75 floor tiles, every 5 minutes). Tier 2: Crystal Fens east (Ophidian and Naga Peons), the Isle of the Divide (Naga Peons and Warband), the Living Forest (Terathan Peons, Ratkin Horde), the Malas Orc Fort (Bloodspike 2000-2002), the Dry Highlands (Red Solen), Gravewater Lake (Mirefang), the Corrupted Forest east of Umbra (Black Solen), the Crags, Broken Mountains and Desert brigand camps (Deepdelve and Rattletrap kobolds). Tier 3: the Corrupted Forest east of 2184 (Beholder and Slime Warbands), the Bridge of the Divide (Bridgewarden trolls), the Coliseum (Longtooth and Stonecaster trolls), the Pyramid camp (Gutterknife goblins), the Eastern camp (Ridge Riders), the Forgotten Pyramid and the Grimswind Ruins (Elemental Peons), the White Stone Platform (Elemental Lights).
- Counts: open land one monster per 650 tiles of area (the median of live's surface regions on the 18 December save), with every town and named place inside the area skipped; camps, the fort and the cave one per 75 floor tiles; open-air ruins (Coliseum, Pyramid, Grimswind, the bridge) one per 150. Timers by the area spawner rules (rung 1 5 minutes, rung 2 15, rung 3 30, one at a time).
- Gravewater Lake west is nearly all water (13% of its box can be stood on), so its two shores have boxes of their own, 26 monsters together.
- The Isle of the Divide had no way across: a moongate pair joins the Crystal Fens shore (1692 736 -90) and the island (1710 989 -77), and an Individual spawner keeps the town healer (`healer`, invulnerable, never a paragon) beside the island's gate. Small Skip boxes keep both gate spots clear.
- 55 Skip boxes: the nested places and towns, the Dry Highlands' sand shelves cut off by rock and the mountainside on its north edge, the snow plateau over the Crystal Cave, and a nook in the Grimswind Ruins.

Expected impact:
- Malas fills with about 1,350 monsters once `.spawnplans` builds the plan: easy ones near Luna and Umbra, harder ones further out.
- The Isle of the Divide can be reached by moongate, with a healer there.

---

### 24. Monster regeneration smoothed, and troll snooping

Files involved:
- `config/npcdesc.cfg`, `pkg/std/snooping/snooping.src`

Notable functional changes:
- Regeneration follows one table for ordinary reworked monsters (the user's rule of 2026-12-18): HITSREGEN = STAMREGEN 10 / 15 / 25 / 45 / 70 / 100 / 120 / 130 at tiers 1-8, caster MANAREGEN 40 / 45 / 50 / 55 / 60 / 65 / 70 / 75. Only templates still on the old ladder moved (Orc 92, Broodkin 28, Troll 27, Beholder 3, Slime 3; caster mana Orc 48, Broodkin 19, Troll 10), and the gaps were filled: 32 elementals got HITSREGEN, 46 elementals, 7 gazers and 11 slimes STAMREGEN. 255 templates in all. Lesser bosses, bosses and super bosses, the ratkin and the elementals' own ladder are untouched. A template may still regenerate faster or slower on purpose; the designer check flags only one outside half to double the table.
- `snooping.src`: "Troll" added to `SNOOPABLE_MONSTER_TYPES`. Without it the troll tribes' snoop packs could not be snooped.

Expected impact:
- Reworked monsters recover health, stamina and mana at a steady rate by tier; bosses keep their own.
- Thieves can snoop the troll tribes.

---

## Validation Notes

- Diff range: `git diff --name-status 335e104f` on Patch-3.2.1, plus `git ls-files -o --exclude-standard` for files not committed yet. Sections 3 to 15 were written from the working tree, before their commit.
- Branch `Patch-3.2.1` was created from `origin/develop` at `335e104f` with a clean working tree.
- Section 1: the corrected rule was read from `DecoMove()` in the current code.
- Section 2: `itemid.inc` is included by `pkg/std/itemid/itemid.src` and `pkg/packethooks/megacliloc/itemdata.src`, so both need a recompile.
- 2026-12-17: every script was compiled with `ecompile -A -b -f`: 1,455 scripts, 0 errors, 4 warnings. All 4 are the known one in `scripts/include/townsfolk.inc` (`HALT_THRESHOLD`), left as it is. That was before the `.race` command, the lost update fixes in section 5 and section 10; those have only been through a static check.
- Section 5: a model of the old and the new refill logic was run 6,000 times each with random deaths, staff edits, sweeps and restarts. The old logic lost count of creatures in many runs, the new one in none. Full Respawn was not part of the model.
- Also checked: every template in `groups.cfg` (1,379) and `areagroups.cfg` (830) exists in `npcdesc.cfg`, no template is defined twice, and nothing refers to the five deleted templates.
- Section 3: the map and the guides were walked in game. Sections 2 and 4 to 10, `.race` and the closed ways out of the plaza have not been tested in game yet.
- Before this patch goes on the beta server:
  - Make sure no saved NPC uses one of the deleted templates. Either remove them in game while the server still runs the old version and save, or stop the server, back up the data folder and run `clean_old_npcs.py <data folder>`. That script is not in the repo; it is kept with the patch day tools. POL does not start while a saved NPC has no template.
  - The race plaza needs the new `britannia` map files on the server and in the client. Then run `.raceplaza build` once.
  - Run `.testbed remove all`, then `.testbed build <family>` for every family.
- 2026-12-17, later: the complete working tree compiled with `ecompile -b -A -f`: 1,478 scripts, 0 errors, the same 4 warnings. A copy of it started without script errors, and all 1,830 templates could be created.
- Sections 11, 12 and the portals of section 7 were played through on a copy of the server with scripted players: the abilities, all 267 pens, a restart in mid-fight, and the same fights before and after the change of section 12. Nobody has seen them in the real client, so pictures, sounds and colours are unchecked. Not tried: snooping an orc, and healing against the wail.
- Before this patch goes to a server that has run an earlier one: stop it, back up the data, and run the cleaning script for retired templates (sections 8 and 11). POL does not start with a saved NPC that has no template.
- 2026-12-18: the complete working tree compiled with `ecompile -b -A -f`: 1,484 scripts, 0 errors, the same 4 warnings. A copy of it started without config or script errors, and all 104 troll templates could be created with their weapons. The trolls were not played (user: implement only).
- Section 21: the overlaps and masks are settled (size order, the box fixes above, `ResolveInheritedMask`). The area files are generated from the Regions page; not compiled, and in game only `.showregion`, Luna, Doom Gauntlet and the Malas markers were tried. After areas change on a server that has area rules set, refresh the area policy cache (`AreaPolicyCache_<realm>`).
- Before this patch goes to a server that has run an earlier one: also the retired trolls (section 16) need the cleaning script, and `.testbed build troll` adds their pens.
- Section 22, 2026-12-18: the area spawner package and every script including `areaspawner.inc` compiled in a copy of the server (0 errors, 0 warnings), and the plan was played there: built and rebuilt ten times (131 to 138 monsters, 7 spawners, 8 gates), Remove and Rebuild, the plan file changed and reloaded, the windows read by a scripted Admin with Build, Remove and Go of one area, and all eight gates walked in a row. After the Skip boxes, the last four builds had no monster that the server's pathfinding (both ways, chained from the arrival gate, as `FindPath` stops at 50 tiles) could not reach. Not seen in the real client.
- Before building Bonecrusher on a server: the server needs this patch's `areas.cfg` (the four ids). Then `.spawnplans`, Build. A server where the plan was built before keeps its spawners and gates; after editing the file, Reload and Rebuild.
- Section 23, 2026-12-18: the Malas plan was built and rebuilt on a copy of the server (1,322 to 1,334 monsters, every line full, 26 spawners, 2 gates) and checked for reachability: every monster chained by `FindPath` to its area's `.go` spot through a grid of standable points every 12 tiles, 60 tiles past the box. The last build found none stuck except 5 trolls on the Bridge of the Divide, where direct paths along the bridge and onto both shores work both ways (the grid points there are over water). Both island gates walked both ways, and the healer stands. The five orc outposts were added afterwards and the plan rebuilt (1,371 monsters, every line full); all 43 ratkin in them reach open ground. Not seen in the real client.
- 2026-12-18, last: the complete working tree compiled with `ecompile -b -r -f`: 1,500 scripts, 0 errors, the same 4 warnings (`HALT_THRESHOLD` in `townsfolk.inc`).
