# Include cleanup, patch 3.2.3

Written 2026-12-24. Branch `Patch-3.2.3`. The owner's picks from the page "Include cleanup picks" (whole-repo include and loop audit, 2026-12-23).

**Status: in the working tree, not committed.** Built in a copy, compiled after every step (1,566 scripts, 0 errors, the same 4 old warnings), then written to the repo; the repo equals the tested copy. Backup from before: `D:\Claude Backups\2026-12-23 before include cleanup`.

The line changes are in `include-cleanup-fixlog-20261223.diff`; the deleted files are listed below and left out of the diff.

| Pick | Done | Check |
|---|---|---|
| Old packages | `oldadminpanel`, `oldmobedit`, `pkg/std/snooping/stealing.src` deleted | no other script changed |
| Dead files | 91 includes nothing used, 11,804 lines | no script changed |
| Dead lines | 484 include lines in 309 files | 1,409 scripts identical; the other 159 only lost setup lines of the dropped includes |
| Paths | 91 `../` lines in 82 files are `:package:file` now (the other 71 went with the dead lines, 9 stay) | every script identical |
| Settings re-read | `UnloadConfigFile` out of `multihouse_settings.inc` | after an edit of `:house:settings`, use `.unloadcfg` |
| House signs | `:house:signcommon`, 15 functions for the deed, custom and static sign | played on a test shard |
| Sutek and Soul Whisperer | `ai/combat/soulwhispererfight.inc`; the two scripts keep the names and the start | Sutek identical; both played |
| CloseDistance | 31 exact copies share 7 `ai/combat/close_*.inc`; the others stay | every script identical |
| Other exact doubles | life stones, vendor training, WalkHome, gates, key ring windows; `mmethodmoon` and `nmethodmoon` were copies of `methodmoon`, the two gates use that one now | every script identical |
| Four include rules | in the escript-gotchas skill and the subagent briefing | |

**House re-check, finding withdrawn.** The page said deed houses miss a check when a co-owner or permission is changed. That code sat in an old window the deed sign no longer opens; the window it does open has the check. The dead copies are gone from the deed sign. Static houses use that window and had the check.

**Test shard, 2026-12-23, all passed.** Deed house: ban, ban list, lift ban, friend, co-owner, both lists, both removals, friends window. Custom house: ban, ban list, lift ban, friends window, add friend, co-owner on and off. Static house: the same as the deed house, plus all five permissions on and off, the overview, co-owner on and off, and refused when the ownership changes while the cursor is open. Both bosses: portal at 75% health, a boss comes out, the portal goes away.

## Second part, 2026-12-24

**`grabblocker` and `grabloot` removed**, with everything that only served them: `ai/main/loot.inc`, `ai/main/lootblockers.inc`, `imalooter`, the `#NoNpcLooting` line in `start.src` (it had switched looting off on every start anyway) and the `tmonster` mark in `digtreasure.src`. 59 scripts changed, all of them only lost code. The Humuc keeps its own `grabloot`, that one works and is meant to.

**The "ran too long" switch left `starteqp.inc`.** Measured on the test shard with the limit at 100,000 steps instead of 500,000: 13 monster scripts in a fight, loot (under 4,000 steps a time), all 8 spawn plans built. Only `.spawnplans`, `.aslist`, `.aserrorall` and `.testarena` passed it, so these four set the switch themselves. Digging, fishing, lockpicking, the two rituals and the shrine window were only read. The warnings go to `log/script.log`.

Backup: `D:\Claude Backups\2026-12-24 before grab and switch`. Not touched: the fight files' own round.

## Deleted files

- `pkg/items/containers/include/insertSound.inc`
- `pkg/items/containers/include/settings.inc`
- `pkg/items/containers/include/useCorpse.inc`
- `pkg/multis/staticHousing/include/coownerlayout.inc`
- `pkg/multis/staticHousing/include/defaultlayout.inc`
- `pkg/multis/staticHousing/include/friendlayout.inc`
- `pkg/multis/staticHousing/include/ownerlayout.inc`
- `pkg/multis/staticHousing/include/signSelectionFunctions.inc`
- `pkg/multis/staticHousing/include/staticlayout.inc`
- `pkg/multis/staticHousing/include/staticlayout_2.inc`
- `pkg/opt/decoratefacets/include/gump.inc`
- `pkg/opt/lootlottery/include/storedamage.inc`
- `pkg/opt/moongates/include/moongate.inc`
- `pkg/opt/moongates/moongate/mmethodmoon.src`
- `pkg/opt/moongates/moongate/nmethodmoon.src`
- `pkg/opt/songbook/songdata.inc`
- `pkg/std/help/help.inc`
- `pkg/std/snooping/stealing.src`
- `pkg/systems/oldadminpanel/pkg.cfg`
- `pkg/systems/oldadminpanel/textcmd/admin/admin.src`
- `pkg/systems/oldadminpanel/textcmd/test/testadminpanel.src`
- `pkg/systems/oldmobedit/pkg.cfg`
- `pkg/systems/oldmobedit/textcmd/admin/mobedit.src`
- `pkg/systems/oldmobedit/textcmd/admin/newmobedit.src`
- `pkg/utils/datafile/include/datafile_ex.inc`
- `pkg/utils/itemUtils/include/canAccess.inc`
- `pkg/utils/itemUtils/include/colors.inc`
- `pkg/utils/itemUtils/include/desc.inc`
- `pkg/utils/itemUtils/include/itemProps.inc`
- `pkg/utils/itemUtils/include/itemUtil_ex.inc`
- `pkg/utils/itemUtils/include/layers.inc`
- `pkg/utils/itemUtils/include/offsets.inc`
- `pkg/utils/itemUtils/include/toolWear.inc`
- `pkg/utils/mdgumps/include/gumpCaching.inc`
- `pkg/utils/mdgumps/include/playerSelectionGump.inc`
- `pkg/utils/mdgumps/include/textConsts.inc`
- `pkg/utils/security/include/attributesReport.inc`
- `pkg/utils/security/include/commandReport.inc`
- `pkg/utils/security/include/damageReport.inc`
- `pkg/utils/security/include/speechReport.inc`
- `scripts/ai/combat/clonecombatevent.inc`
- `scripts/ai/combat/combatevents.inc`
- `scripts/ai/combat/dgangercombatevent.inc`
- `scripts/ai/combat/raidcombatevent.inc`
- `scripts/ai/combat/raiderfight.inc`
- `scripts/ai/main/animalsetup.inc`
- `scripts/ai/main/criersetup.inc`
- `scripts/ai/main/mainloop.inc`
- `scripts/ai/main/mainloopquestie.inc`
- `scripts/ai/main/mainloopraider.inc`
- `scripts/ai/main/mainloopslime.inc`
- `scripts/ai/main/meanloop.inc`
- `scripts/ai/main/setup.inc`
- `scripts/include/alchemy.inc`
- `scripts/include/animal.inc`
- `scripts/include/buddies.inc`
- `scripts/include/cfglogging.inc`
- `scripts/include/change.inc`
- `scripts/include/chaoseffects.inc`
- `scripts/include/chests.inc`
- `scripts/include/constants/anims.inc`
- `scripts/include/constants/colors.inc`
- `scripts/include/constants/facings.inc`
- `scripts/include/constants/fonts.inc`
- `scripts/include/constants/fxs.inc`
- `scripts/include/constants/landtiles.inc`
- `scripts/include/constants/layers.inc`
- `scripts/include/constants/onhitscripts.inc`
- `scripts/include/constants/sfxs.inc`
- `scripts/include/constants/skillids.inc`
- `scripts/include/createnpc.inc`
- `scripts/include/creatureRoutines.inc`
- `scripts/include/creature_spellcast.inc`
- `scripts/include/datafile.inc`
- `scripts/include/events.inc`
- `scripts/include/fix.inc`
- `scripts/include/listex.inc`
- `scripts/include/multicommands.inc`
- `scripts/include/multiutil.inc`
- `scripts/include/names.inc`
- `scripts/include/parsewords.inc`
- `scripts/include/randomreg.inc`
- `scripts/include/selchar.inc`
- `scripts/include/skilllists.inc`
- `scripts/include/spawn.inc`
- `scripts/include/spawnpoint.inc`
- `scripts/include/statmod.inc`
- `scripts/include/std.inc`
- `scripts/include/stringarrays.inc`
- `scripts/include/tempmod.inc`
- `scripts/include/uo_extend.inc`
- `scripts/include/weather.inc`
- `scripts/items/frogpotion.inc`
- `scripts/util/buddies.inc`
- `scripts/util/creature.inc`
- `scripts/util/homeTurf.inc`
- `scripts/util/lookForTrouble_AI.inc`
- `scripts/util/loot.inc`
- `scripts/util/potion_stuff.inc`
- `scripts/util/spawn.inc`
- `scripts/ai/main/loot.inc`
- `scripts/ai/main/lootblockers.inc`

## Third part, 2026-12-24: the fight files

`fight.inc` and `chaosfight.inc` share `ai/combat/fightcore.inc`, `killpcsloop.inc` and `chaoskillpcsloop.inc` share `ai/main/killpcsloopcore.inc`; each old name sets one constant and includes the shared file. 1,551 of 1,566 scripts compile to the same file as before; the 15 chaos scripts only gained lines. 12 bosses played on a test shard, 72 of 72 checks passed. Backup: `D:\Claude Backups\2026-12-24 before fight files and loot`.
