# Developer Changelog - v3.2.4

Range: `d9e2257`..the latest commit on Patch-3.2.4 (`d9e2257` = the last v3.2.3 merge into develop, PR #143).
Branch: Patch-3.2.4
Date: 2026-12-28

---

## Scope Summary

- Files changed: 472 (196 added, 222 modified, 54 deleted), these documents included. The folders with working notes are left out.
- Net textual delta without these documents: +10,003 / -9,049 lines in the files that were there before, most of it moved coordinates, plus about 27,300 lines in new files.
- Largest shifts:
  - `pkg/opt/townlife`: the war bands, seven new files, about 3,340 lines, 1,130 of them the roads in `bandplaces.cfg`
  - `pkg/opt/quests`: the town jobs and the thief jobs, about 4,000 new lines, 2,300 of them jobs, spots and boards in config files
  - `pkg/opt/records`: the record book, about 3,200 new lines
  - `pkg/opt/poker`: Texas hold'em, about 3,560 new lines
  - Twelve more new packages: `achievements`, `astronomy`, `bugreports`, `bulletinboards`, `distillery`, `goldsplit`, `halloween`, `hazards`, `insurance`, `invasion`, `quivers` and `vendorsearch`
  - `pkg/opt/areaspawner/include/spawnplangump.inc`: the `.spawnplans` window written new
  - `scripts/textcmd/player/showclasse.src` (376 changed lines): its list of firsts moved to the record book
- Commits in range: `e299043` Fix for poison console error, `0c41dfc` Latest nightly, `ca6d765` Animxlate update from latest nightly, `a61b929` Increase malas size, `bf05b5e` uoconvert changes (PR #145 to #147). Everything else is the working tree.
- After the update staff have to: type `.townboards place`; open `.hazards` and press "Place missing"; check that the towns with money boxes are guarded; switch on the war bands they want. Item insurance stays off until `.insurance on`. Town invasions only come when staff start one in `.invasion`; the weekly timer is off. Type `.astronomy place` for the public observatory in Arcanus, and `.removeloosedoors` once on every server. Put up the card tables with `.poker place low`, `.poker place middle` and `.poker place high`; none stands in the world yet. The big Malas map has its own list of steps (section 32).

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `config/seasons.cfg` |
| A | `patchnotes/developer-changelog-v3.2.4.md` |
| A | `patchnotes/patch-v3.2.4.md` |
| A | `pkg/items/currency/commands/gm/makePlatinum.src` |
| A | `pkg/items/currency/config/syshook.cfg` |
| A | `pkg/items/currency/include/platinum.inc` |
| A | `pkg/items/currency/syshook/tradeplatinum.src` |
| A | `pkg/multis/boat/include/boatClick.inc` |
| A | `pkg/multis/boat/include/boatSight.inc` |
| A | `pkg/multis/house/include/signtooltip.inc` |
| A | `pkg/opt/achievements/config/goals.cfg` |
| A | `pkg/opt/achievements/include/achcount.inc` |
| A | `pkg/opt/achievements/include/achkill.inc` |
| A | `pkg/opt/achievements/include/achrecords.inc` |
| A | `pkg/opt/achievements/killcount.src` |
| A | `pkg/opt/achievements/pkg.cfg` |
| A | `pkg/opt/achievements/textcmd/player/goals.src` |
| A | `pkg/opt/astronomy/ai/astronomer.src` |
| A | `pkg/opt/astronomy/book.src` |
| A | `pkg/opt/astronomy/chart.src` |
| A | `pkg/opt/astronomy/config/observatory.cfg` |
| A | `pkg/opt/astronomy/config/settings.cfg` |
| A | `pkg/opt/astronomy/include/astro.inc` |
| A | `pkg/opt/astronomy/include/observatory.inc` |
| A | `pkg/opt/astronomy/include/skywindow.inc` |
| A | `pkg/opt/astronomy/itemdesc.cfg` |
| A | `pkg/opt/astronomy/makesky.src` |
| A | `pkg/opt/astronomy/npcdesc.cfg` |
| A | `pkg/opt/astronomy/pkg.cfg` |
| A | `pkg/opt/astronomy/start.src` |
| A | `pkg/opt/astronomy/talk.src` |
| A | `pkg/opt/astronomy/telescope.src` |
| A | `pkg/opt/astronomy/textcmd/admin/astronomy.src` |
| A | `pkg/opt/bugreports/config/settings.cfg` |
| A | `pkg/opt/bugreports/include/bugstore.inc` |
| A | `pkg/opt/bugreports/include/bugwindow.inc` |
| A | `pkg/opt/bugreports/logon.src` |
| A | `pkg/opt/bugreports/pkg.cfg` |
| A | `pkg/opt/bugreports/reconnect.src` |
| A | `pkg/opt/bugreports/report.src` |
| A | `pkg/opt/bugreports/textcmd/coun/bugs.src` |
| A | `pkg/opt/bugreports/textcmd/player/bug.src` |
| A | `pkg/opt/bulletinboards/bbhook.src` |
| A | `pkg/opt/bulletinboards/boarddestroy.src` |
| A | `pkg/opt/bulletinboards/boarduse.src` |
| A | `pkg/opt/bulletinboards/config/builtboard.cfg` |
| A | `pkg/opt/bulletinboards/config/settings.cfg` |
| A | `pkg/opt/bulletinboards/include/boards.inc` |
| A | `pkg/opt/bulletinboards/itemdesc.cfg` |
| A | `pkg/opt/bulletinboards/moderate.src` |
| A | `pkg/opt/bulletinboards/pkg.cfg` |
| A | `pkg/opt/bulletinboards/textcmd/gm/boardname.src` |
| A | `pkg/opt/bulletinboards/uopacket.cfg` |
| A | `pkg/opt/decoratefacets/commands/test/removeloosedoors.src` |
| A | `pkg/opt/distillery/barrel.src` |
| A | `pkg/opt/distillery/config/liquors.cfg` |
| A | `pkg/opt/distillery/config/settings.cfg` |
| A | `pkg/opt/distillery/distill.src` |
| A | `pkg/opt/distillery/include/dstcommon.inc` |
| A | `pkg/opt/distillery/itemdesc.cfg` |
| A | `pkg/opt/distillery/liquor.src` |
| A | `pkg/opt/distillery/pkg.cfg` |
| A | `pkg/opt/goldsplit/include/goldsplit.inc` |
| A | `pkg/opt/goldsplit/pkg.cfg` |
| A | `pkg/opt/goldsplit/share.src` |
| A | `pkg/opt/goldsplit/textcmd/player/split.src` |
| A | `pkg/opt/halloween/bossfight.src` |
| A | `pkg/opt/halloween/carve.src` |
| A | `pkg/opt/halloween/carveuse.src` |
| A | `pkg/opt/halloween/config/halloween.cfg` |
| A | `pkg/opt/halloween/include/hwcarve.inc` |
| A | `pkg/opt/halloween/include/hwcore.inc` |
| A | `pkg/opt/halloween/itemdesc.cfg` |
| A | `pkg/opt/halloween/keeper.src` |
| A | `pkg/opt/halloween/logon.src` |
| A | `pkg/opt/halloween/pick.src` |
| A | `pkg/opt/halloween/pkg.cfg` |
| A | `pkg/opt/halloween/reconnect.src` |
| A | `pkg/opt/halloween/start.src` |
| A | `pkg/opt/halloween/textcmd/admin/season.src` |
| A | `pkg/opt/halloween/trick.src` |
| A | `pkg/opt/hazards/config/settings.cfg` |
| A | `pkg/opt/hazards/config/spots.cfg` |
| A | `pkg/opt/hazards/include/hzcore.inc` |
| A | `pkg/opt/hazards/include/hzstrike.inc` |
| A | `pkg/opt/hazards/include/hzthief.inc` |
| A | `pkg/opt/hazards/include/hzwindow.inc` |
| A | `pkg/opt/hazards/itemdesc.cfg` |
| A | `pkg/opt/hazards/keeper.src` |
| A | `pkg/opt/hazards/pkg.cfg` |
| A | `pkg/opt/hazards/setoff.src` |
| A | `pkg/opt/hazards/start.src` |
| A | `pkg/opt/hazards/textcmd/admin/hazards.src` |
| A | `pkg/opt/hazards/textcmd/seer/hazard.src` |
| A | `pkg/opt/hazards/use.src` |
| A | `pkg/opt/insurance/config/settings.cfg` |
| A | `pkg/opt/insurance/death.src` |
| A | `pkg/opt/insurance/include/insurance.inc` |
| A | `pkg/opt/insurance/pkg.cfg` |
| A | `pkg/opt/insurance/textcmd/admin/insurance.src` |
| A | `pkg/opt/insurance/textcmd/player/insure.src` |
| A | `pkg/opt/invasion/ai/march.src` |
| A | `pkg/opt/invasion/ai/militia.src` |
| A | `pkg/opt/invasion/config/families.cfg` |
| A | `pkg/opt/invasion/config/settings.cfg` |
| A | `pkg/opt/invasion/config/towns.cfg` |
| A | `pkg/opt/invasion/director.src` |
| A | `pkg/opt/invasion/include/invcore.inc` |
| A | `pkg/opt/invasion/include/invdeath.inc` |
| A | `pkg/opt/invasion/include/invheal.inc` |
| A | `pkg/opt/invasion/include/invshops.inc` |
| A | `pkg/opt/invasion/include/invstart.inc` |
| A | `pkg/opt/invasion/keeper.src` |
| A | `pkg/opt/invasion/npcdesc.cfg` |
| A | `pkg/opt/invasion/pkg.cfg` |
| A | `pkg/opt/invasion/start.src` |
| A | `pkg/opt/invasion/textcmd/admin/invasion.src` |
| A | `pkg/opt/poker/ai/dealer.src` |
| A | `pkg/opt/poker/chips.src` |
| A | `pkg/opt/poker/config/room.cfg` |
| A | `pkg/opt/poker/config/settings.cfg` |
| A | `pkg/opt/poker/config/tables.cfg` |
| A | `pkg/opt/poker/include/cards.inc` |
| A | `pkg/opt/poker/include/engine.inc` |
| A | `pkg/opt/poker/include/pokermoney.inc` |
| A | `pkg/opt/poker/include/pokertable.inc` |
| A | `pkg/opt/poker/include/pokerwindow.inc` |
| A | `pkg/opt/poker/itemdesc.cfg` |
| A | `pkg/opt/poker/npcdesc.cfg` |
| A | `pkg/opt/poker/payback.src` |
| A | `pkg/opt/poker/pkg.cfg` |
| A | `pkg/opt/poker/ranks.src` |
| A | `pkg/opt/poker/seat.src` |
| A | `pkg/opt/poker/start.src` |
| A | `pkg/opt/poker/table.src` |
| A | `pkg/opt/poker/textcmd/admin/poker.src` |
| A | `pkg/opt/poker/use.src` |
| A | `pkg/opt/quests/ai/thiefbuyer.src` |
| A | `pkg/opt/quests/config/jobs.cfg` |
| A | `pkg/opt/quests/config/thiefjobs.cfg` |
| A | `pkg/opt/quests/config/townboards.cfg` |
| A | `pkg/opt/quests/include/jobboardgump.inc` |
| A | `pkg/opt/quests/include/jobhook.inc` |
| A | `pkg/opt/quests/include/jobstore.inc` |
| A | `pkg/opt/quests/include/thiefjobs.inc` |
| A | `pkg/opt/quests/jobboard.src` |
| A | `pkg/opt/quests/jobkill.src` |
| A | `pkg/opt/quests/npcdesc.cfg` |
| A | `pkg/opt/quests/start.src` |
| A | `pkg/opt/quests/textcmd/admin/townboards.src` |
| A | `pkg/opt/quests/thiefdeal.src` |
| A | `pkg/opt/quests/thiefkeeper.src` |
| A | `pkg/opt/quests/thiefsteal.src` |
| A | `pkg/opt/quivers/ammoonly.src` |
| A | `pkg/opt/quivers/ammosound.src` |
| A | `pkg/opt/quivers/include/quiver.inc` |
| A | `pkg/opt/quivers/itemdesc.cfg` |
| A | `pkg/opt/quivers/pkg.cfg` |
| A | `pkg/opt/records/config/bosses.cfg` |
| A | `pkg/opt/records/config/settings.cfg` |
| A | `pkg/opt/records/event.src` |
| A | `pkg/opt/records/include/reccatalog.inc` |
| A | `pkg/opt/records/include/recgather.inc` |
| A | `pkg/opt/records/include/recnpcdeath.inc` |
| A | `pkg/opt/records/include/recpublic.inc` |
| A | `pkg/opt/records/include/recstore.inc` |
| A | `pkg/opt/records/include/rectrained.inc` |
| A | `pkg/opt/records/include/recwindow.inc` |
| A | `pkg/opt/records/keeper.src` |
| A | `pkg/opt/records/logoff.src` |
| A | `pkg/opt/records/logon.src` |
| A | `pkg/opt/records/pkg.cfg` |
| A | `pkg/opt/records/server/ZHO-RecordsUpload.ps1` |
| A | `pkg/opt/records/start.src` |
| A | `pkg/opt/records/textcmd/admin/recordsadmin.src` |
| A | `pkg/opt/records/textcmd/player/records.src` |
| A | `pkg/opt/townlife/ai/bandmember.src` |
| A | `pkg/opt/townlife/bandkeeper.src` |
| A | `pkg/opt/townlife/config/bandplaces.cfg` |
| A | `pkg/opt/townlife/config/bands.cfg` |
| A | `pkg/opt/townlife/include/bands.inc` |
| A | `pkg/opt/townlife/include/bandsmenu.inc` |
| A | `pkg/opt/townlife/include/walking.inc` |
| A | `pkg/opt/vendorsearch/arrow.src` |
| A | `pkg/opt/vendorsearch/board.src` |
| A | `pkg/opt/vendorsearch/include/vsindex.inc` |
| A | `pkg/opt/vendorsearch/itemdesc.cfg` |
| A | `pkg/opt/vendorsearch/pkg.cfg` |
| A | `pkg/packethooks/mapsize/mapsize.src` |
| A | `pkg/packethooks/mapsize/pkg.cfg` |
| A | `pkg/packethooks/mapsize/uopacket.cfg` |
| A | `pkg/systems/accounts/start.src` |
| A | `scripts/include/lands.inc` |
| A | `scripts/include/season.inc` |
| A | `scripts/include/trashcount.inc` |
| A | `scripts/textcmd/admin/clearoldmaps.src` |
| M | `.gitignore` |
| M | `config/command_synopses.cfg` |
| M | `config/equip.cfg` |
| M | `config/fileaccess.cfg` |
| M | `config/golocs_by_id.cfg` |
| M | `config/golocstokuno.cfg` |
| M | `config/gorealm.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `config/servspecopt.cfg` |
| M | `core-changes.txt` |
| M | `patchnotes/developer-changelog-v3.0.6.md` |
| M | `patchnotes/developer-changelog-v3.0.7.md` |
| M | `patchnotes/developer-changelog-v3.1.0.md` |
| M | `patchnotes/developer-changelog-v3.1.1.md` |
| M | `patchnotes/developer-changelog-v3.1.2.md` |
| M | `patchnotes/developer-changelog-v3.1.3.md` |
| M | `patchnotes/developer-changelog-v3.1.4.md` |
| M | `patchnotes/developer-changelog-v3.1.5.md` |
| M | `patchnotes/developer-changelog-v3.1.6.md` |
| M | `patchnotes/developer-changelog-v3.1.7.md` |
| M | `patchnotes/developer-changelog-v3.1.8.md` |
| M | `patchnotes/developer-changelog-v3.1.9.md` |
| M | `patchnotes/developer-changelog-v3.2.0.md` |
| M | `patchnotes/developer-changelog-v3.2.1.md` |
| M | `patchnotes/developer-changelog-v3.2.2.md` |
| M | `patchnotes/developer-changelog-v3.2.3.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/items/celestial/config/itemdesc.cfg` |
| M | `pkg/items/containers/container/onInsert.src` |
| M | `pkg/items/currency/chequepay.src` |
| M | `pkg/items/currency/coins/methods.src` |
| M | `pkg/items/currency/config/itemdesc.cfg` |
| M | `pkg/items/currency/include/cheque.inc` |
| M | `pkg/items/deed/built/distillery.cfg` |
| M | `pkg/mobiles/npcs/config/specialNPCs.cfg` |
| M | `pkg/multis/boat/config/itemdesc.cfg` |
| M | `pkg/multis/boat/plank/use.src` |
| M | `pkg/multis/boat/rope/use.src` |
| M | `pkg/multis/customhousing/decaywatcher.src` |
| M | `pkg/multis/customhousing/include/house.inc` |
| M | `pkg/multis/customhousing/scripts/customhousedeed.src` |
| M | `pkg/multis/house/include/signcommon.inc` |
| M | `pkg/multis/house/multiDeed/changeOwner.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/multis/house/multiSign/control.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/staticHousing/logoff.src` |
| M | `pkg/multis/staticHousing/sign/control.src` |
| M | `pkg/opt/areas/areas.cfg` |
| M | `pkg/opt/areas/EnterAreaDelay.src` |
| M | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnerwindow.inc` |
| M | `pkg/opt/areaspawner/include/spawnplangump.inc` |
| M | `pkg/opt/areaspawner/include/spawnplans.inc` |
| M | `pkg/opt/areaspawner/textcmd/admin/spawnplans.src` |
| M | `pkg/opt/botanik/harvest.src` |
| M | `pkg/opt/champspawns/config/itemdesc.cfg` |
| M | `pkg/opt/champspawns/include/rewards.inc` |
| M | `pkg/opt/decoratefacets/commands/test/decoratefacets.src` |
| M | `pkg/opt/decoratefacets/commands/test/undecoratefacets.src` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg` |
| M | `pkg/opt/decoratefacets/decorations/termur/blockers.cfg` |
| M | `pkg/opt/decoratefacets/decorations/termur/decorations.cfg` |
| M | `pkg/opt/decoratefacets/decorations/termur/doors.cfg` |
| M | `pkg/opt/decoratefacets/decorations/termur/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/blockers.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/decorations.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/signs.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` |
| M | `pkg/opt/dyteitems/dyeitems.cfg` |
| M | `pkg/opt/earth/earthportal.src` |
| M | `pkg/opt/earth/naturestouch.src` |
| M | `pkg/opt/farming/farming.src` |
| M | `pkg/opt/holybook/angelicaura.src` |
| M | `pkg/opt/holybook/apocalypse.src` |
| M | `pkg/opt/holybook/astralstorm.src` |
| M | `pkg/opt/holybook/removecurse.src` |
| M | `pkg/opt/moongates/moongate/ynwalkOnmoon.src` |
| M | `pkg/opt/moongates/moongates.inc` |
| M | `pkg/opt/moongates/systemmoongate.src` |
| M | `pkg/opt/quests/config/itemdesc.cfg` |
| M | `pkg/opt/quests/include/questjournal.inc` |
| M | `pkg/opt/quests/include/queststate.inc` |
| M | `pkg/opt/quests/questlogs/FishingQuests.md` |
| M | `pkg/opt/raceplaza/config/guides.cfg` |
| M | `pkg/opt/raceplaza/include/guides.inc` |
| M | `pkg/opt/raceplaza/include/placing.inc` |
| M | `pkg/opt/raceplaza/include/raceplaza.inc` |
| M | `pkg/opt/raceplaza/pkg.cfg` |
| M | `pkg/opt/raceplaza/textcmd/admin/raceplaza.src` |
| M | `pkg/opt/shilitems/trashcanofwonders.src` |
| M | `pkg/opt/songbook/songoflife.src` |
| M | `pkg/opt/spawnpoint/spawnpointmanager.src` |
| M | `pkg/opt/Staff/include/staff.inc` |
| M | `pkg/opt/Staff/logbackup.src` |
| M | `pkg/opt/Staff/logoff.src` |
| M | `pkg/opt/Staff/logon.src` |
| M | `pkg/opt/Staff/RecordXYZ.src` |
| M | `pkg/opt/summoning/processpoisonmod.src` |
| M | `pkg/opt/townlife/ai/adventurer.src` |
| M | `pkg/opt/townlife/ai/shadyvendor.src` |
| M | `pkg/opt/townlife/config/outfits.cfg` |
| M | `pkg/opt/townlife/config/shady.cfg` |
| M | `pkg/opt/townlife/config/talk.cfg` |
| M | `pkg/opt/townlife/config/towns.cfg` |
| M | `pkg/opt/townlife/include/shady.inc` |
| M | `pkg/opt/townlife/include/townlife.inc` |
| M | `pkg/opt/townlife/include/townlifemenu.inc` |
| M | `pkg/opt/townlife/itemdesc.cfg` |
| M | `pkg/opt/townlife/keeper.src` |
| M | `pkg/opt/townlife/npcdesc.cfg` |
| M | `pkg/opt/townlife/pkg.cfg` |
| M | `pkg/opt/townlife/start.src` |
| M | `pkg/opt/townlife/textcmd/admin/townlife.src` |
| M | `pkg/opt/townstones/textcmd/admin/cleartownmembers.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/Life_Balance.src` |
| M | `pkg/packethooks/chathook/ChatHook.src` |
| M | `pkg/packethooks/doubleclick/doubleclick.src` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/packethooks/megacliloc/toolTips.src` |
| M | `pkg/packethooks/pickupitem/pickupitem.src` |
| M | `pkg/packethooks/speech/receivespeechhook.src` |
| M | `pkg/std/alchemy/alchemyfunctions.inc` |
| M | `pkg/std/blacksmithy/blacksmithgump.inc` |
| M | `pkg/std/bowcraft/bowcraft.src` |
| M | `pkg/std/carpentry/carpentry.cfg` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/cartography/cartography.src` |
| M | `pkg/std/cartography/makemap.src` |
| M | `pkg/std/cooking/cooking.src` |
| M | `pkg/std/daynight/daynight.src` |
| M | `pkg/std/fishing/catchtable.cfg` |
| M | `pkg/std/fishing/crustaceansweeper.src` |
| M | `pkg/std/fishing/crustaceantrap.inc` |
| M | `pkg/std/fishing/fishing.inc` |
| M | `pkg/std/healing/healing.src` |
| M | `pkg/std/help/help.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/lumberjacking/lumberjack.src` |
| M | `pkg/std/mining/mining.src` |
| M | `pkg/std/removetrap/removetrap.src` |
| M | `pkg/std/runebook/runebook.src` |
| M | `pkg/std/runebook/runebookactions.inc` |
| M | `pkg/std/runebook/runeoninsert.src` |
| M | `pkg/std/runebook/runicatlas.src` |
| M | `pkg/std/spells/gate.src` |
| M | `pkg/std/spells/gheal.src` |
| M | `pkg/std/spells/heal.src` |
| M | `pkg/std/spells/mark.src` |
| M | `pkg/std/spells/recall.src` |
| M | `pkg/std/spells/start.src` |
| M | `pkg/std/stealing/stealing.src` |
| M | `pkg/std/tailoring/tailoring.cfg` |
| M | `pkg/std/tailoring/tailoringfunctions.inc` |
| M | `pkg/std/taming/taming.src` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/training/archery_butte.src` |
| M | `pkg/std/treasuremap/decodemap.src` |
| M | `pkg/std/treasuremap/digtreasure.src` |
| M | `pkg/std/treasuremap/textcmd/admin/gototreasuremap.src` |
| M | `pkg/std/treasuremap/treasure.cfg` |
| M | `pkg/systems/accounts/acctWatcher/acctWatcher.src` |
| M | `pkg/systems/accounts/config/settings.cfg` |
| M | `pkg/systems/accounts/hook/onLogin.src` |
| M | `pkg/systems/accounts/include/accounts.inc` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` |
| M | `pkg/systems/combat/config/enchantableitems.cfg` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/paragon/include/paragondeath.inc` |
| M | `pkg/systems/playervendor/commands/test/migratevendorstorage.src` |
| M | `pkg/systems/playervendor/playermerchant.src` |
| M | `pol.cfg.example` |
| M | `pol.exe` |
| M | `poltool.exe` |
| M | `regions/clay.cfg` |
| M | `regions/fish.cfg` |
| M | `regions/light.cfg` |
| M | `regions/ore.cfg` |
| M | `regions/regions.cfg` |
| M | `regions/sand.cfg` |
| M | `regions/wood.cfg` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/banker.src` |
| M | `scripts/ai/bankerbalancegump.src` |
| M | `scripts/ai/bankerorder.src` |
| M | `scripts/ai/merchant.src` |
| M | `scripts/control/trashControl.src` |
| M | `scripts/control/trashInsert.src` |
| M | `scripts/control/trashRemove.src` |
| M | `scripts/ecompile.exe` |
| M | `scripts/include/areas.inc` |
| M | `scripts/include/constants/propids.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/mapfacets.inc` |
| M | `scripts/include/realmcolors.inc` |
| M | `scripts/include/teleporters.inc` |
| M | `scripts/items/bladed.src` |
| M | `scripts/items/dungtele.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/oncreate.src` |
| M | `scripts/modules/uo.em` |
| M | `scripts/runecl.exe` |
| M | `scripts/textcmd/admin/mkaccount.src` |
| M | `scripts/textcmd/coun/go.src` |
| M | `scripts/textcmd/gm/cleartrashlb.src` |
| M | `scripts/textcmd/player/arrows.src` |
| M | `scripts/textcmd/player/movebankcoin.src` |
| M | `scripts/textcmd/player/showclasse.src` |
| M | `scripts/textcmd/player/trashlb.src` |
| M | `scripts/textcmd/seer/info.src` |
| M | `scripts/textcmd/seer/mark.src` |
| M | `scripts/textcmd/test/unbanacc.src` |
| M | `uoconvert.exe` |
| M | `uoconvert.txt` |
| M | `uotool.exe` |
| D | `packets.zip` |
| D | `pkg/items/celestial/telescope/telescopeUse.src` |
| D | `pkg/items/containers/Extra containers.zip` |
| D | `pkg/items/deed/redeed.zip` |
| D | `pkg/mobiles/npcs.zip` |
| D | `pkg/multis/staticHousing/staticHousing.zip` |
| D | `pkg/opt/champspawns/scripts/walkOnChampReject.src` |
| D | `pkg/opt/champspawns/scripts/walkOnChampRejectDestard.src` |
| D | `pkg/opt/customhousing.zip` |
| D | `pkg/opt/decoratefacets/decorations/britannia/decorations.zip` |
| D | `pkg/opt/guilds/include/guilds.rar` |
| D | `pkg/opt/powerscrolls.zip` |
| D | `pkg/opt/statichousing.zip` |
| D | `pkg/opt/sysbook.zip` |
| D | `pkg/packethooks/deletedhooks.rar` |
| D | `pkg/packethooks/megacliloc.zip` |
| D | `pkg/packethooks/OpenDoor/config/icp.cfg` |
| D | `pkg/packethooks/OpenDoor/config/uopacket.cfg` |
| D | `pkg/packethooks/OpenDoor/openDoor.src` |
| D | `pkg/packethooks/OpenDoor/pkg.cfg` |
| D | `pkg/packethooks/packethook/dropitem.rar` |
| D | `pkg/packethooks/RazorNegotiate.rar` |
| D | `pkg/packethooks/SingleClick/config/icp.cfg` |
| D | `pkg/packethooks/SingleClick/config/uopacket.cfg` |
| D | `pkg/packethooks/SingleClick/pkg.cfg` |
| D | `pkg/packethooks/SingleClick/singleClick.src` |
| D | `pkg/packethooks/uosteamfix.zip` |
| D | `pkg/packethooks/versionHook/versionhook.rar` |
| D | `pkg/std/boat.zip` |
| D | `pkg/std/cooking/hunger.rar` |
| D | `pkg/std/doors.zip` |
| D | `pkg/std/housing.zip` |
| D | `pkg/std/mining/mining up to peachblue.rar` |
| D | `scripts/ai/bankerold Nov2025.zip` |
| D | `scripts/ai/chaosmultikillpcs.rar` |
| D | `scripts/ai/combat/fight.rar` |
| D | `scripts/ai/firebreather.rar` |
| D | `scripts/ai/main/mainloop.rar` |
| D | `scripts/ai/main/sleepmode.rar` |
| D | `scripts/ai/merchant.zip` |
| D | `scripts/bankwipe.zip` |
| D | `scripts/control/skilladvance.rar` |
| D | `scripts/include/constants/objtypes.zip` |
| D | `scripts/include/constants/storageareas.zip` |
| D | `scripts/include/npcbackpacks.zip` |
| D | `scripts/include/rituals.zip` |
| D | `scripts/items/key.zip` |
| D | `scripts/misc/news.rar` |
| D | `scripts/textcmd/admin/flip.zip` |
| D | `scripts/textcmd/player/setemail.src` |
| D | `scripts/textcmd/test/wipebank.zip` |
| D | `scripts/util/bank.zip` |
| D | `scripts/util/key.zip` |
| D | `scripts/www/www.rar` |

---

## Detailed Changes By Theme

### 1. War bands

Files involved:
- New in `pkg/opt/townlife`: `bandkeeper.src`, `ai/bandmember.src`, `include/bands.inc`, `include/bandsmenu.inc`, `include/walking.inc`, `config/bands.cfg`, `config/bandplaces.cfg`
- Changed in `pkg/opt/townlife`: `ai/adventurer.src`, `config/outfits.cfg`, `config/talk.cfg`, `include/townlifemenu.inc`, `itemdesc.cfg`, `npcdesc.cfg`, `pkg.cfg`, `start.src`, `textcmd/admin/townlife.src`
- `scripts/misc/death.src`, `config/command_synopses.cfg`

Notable functional changes:
- Bands of five in `bands.cfg`, nine of them (the seven new ones are in section 2): two fighters (warrior, paladin or bladesinger), two ranged (ranger, mystic archer or thief) and one healer (mage or bard). Never the same class twice among the fighters or among the ranged. Any race but gargoyle.
- Three templates: `bandfighter` (450 hits), `bandranged` (350) and `bandhealer` (320). All have `noloot`, `NoSpawner 1` and `provoke 0`. Their weapons and the healer's robe are 0x39710 to 0x39719, made for them only.
- `bandkeeper.src` looks at each band once a second: `TLD_Home`, `TLD_Call`, `TLD_Out`, `TLD_Fight` and `TLD_Back` are the five phases. `start.src` starts it.
- A trip every `Hours`, moved by `Offset`: every 6 hours, Umbra 3 hours after Luna. The time comes from the game clock, so a restart doesn't move it. The place of the last trip is kept in the global property `TownLifeBandsLast`, and is never picked twice in a row.
- Places in `bandplaces.cfg`: the road as points at most 13 tiles apart, `Reach` (how far from the end they look for a fight), `Clan` (whom they go for) and `Avoid` (a template they leave alone; Urgath at the orc fort and the outpost).
- With a player within 22 tiles of the band or of its next point they walk every step. With nobody near they are put from point to point at walking pace, 6 seconds each. They go and fight in both cases.
- The fight ends when the camp has been empty for 60 seconds, after `FightMinutes` (15), with fewer than three alive, or when none of them has hurt a monster for 90 seconds (the last one is behind a wall). In town a missing member is replaced after `RespawnMinutes` (5), and before a trip the band is always filled up.
- The healer heals whoever is below 60%, or 95% when there is no fight, cures poison, and gives strength, dexterity and armor for 5 minutes. Only band members get any of it. Paladins heal themselves a little, mystic archers have an elemental shot about every 12 seconds, and thieves poison.
- They never start a fight with a player. Whoever attacks one member is a foe of all five for 20 seconds after the last hit. A player under resurrection protection is no foe.
- `death.src`: a monster a band fought ("#TLFought") gets `noloot` when no player is on its hit list. Not for a creature with a master.
- `.townlife` has two tabs now, Townsfolk and War Bands. A band has Turn on or off, Send now, Call home, Refresh and Go. "All on", "All off" and "Refresh all" work on the open tab. Typed: `.townlife band <its id, like luna or khazdarak> on`, `off`, `send`, `home`, `refresh` or `go`.
- **All bands are off until staff switch them on.** Luna and Umbra need the Malas spawn plan, or the camps are empty.
- `ai/adventurer.src`: the walking code is in `include/walking.inc` now. No change in how the townsfolk walk.
- Review: six findings and two found in testing, all fixed. See `war-bands-review-fixlog-20261227.md`.

Expected impact:
- No gameplay change until a band is switched on. Players can fight along with a band that is on.

### 2. War bands of the seven starting towns

Files involved:
- `pkg/opt/townlife`: `config/bands.cfg`, `config/bandplaces.cfg`, `config/talk.cfg`, `bandkeeper.src`, `ai/bandmember.src`, `include/bands.inc`, `include/bandsmenu.inc`

Notable functional changes:
- Seven new bands with three places each: `shandalaar`, `khazdarak`, `winterwyn`, `faymoor`, `hathor`, `mountaintown` and `nexus`. Their offsets spread them over the six hours, at most two leave in the same hour.
- A `Road` line may end with `jump`: a cave entrance, a teleporter or a moongate lies between it and the point before. Those don't work for NPCs, so `TLD_IsJump` puts the whole band through, on the way out and on the way home.
- A place may have more than one `Clan` line.
- `TLB_PickPlace` only takes places with monsters in reach. With none at any of them the band stays at home and tries again at its next time; the War Bands tab says so.
- `bandkeeper.src`: a band whose last monster can't be reached no longer stands at the camp for the full 15 minutes ("#TLWHurt", `TLD_STUCK_SECONDS`).

Expected impact:
- Off until switched on, like Luna and Umbra. The new bands need the areas of their camps in the plans "Sosaria: forts and ruins" and the Sosaria dungeons.

### 3. Spawn plans: every area has its own switch, and two kobold camps

Files involved:
- `pkg/opt/areaspawner`: `include/spawnplangump.inc`, `include/spawnplans.inc`, `config/spawnplans.cfg`, `textcmd/admin/spawnplans.src`
- `config/command_synopses.cfg`

Notable functional changes:
- `.spawnplans`: pick a plan, and every area and gate pair in it has a row with an on/off tick, its name, how many monsters are up, Go and a page with details. "All on", "All off", "Rebuild" and a search are for the whole plan.
- What is off stays off: a restart or "Rebuild" doesn't bring it back, also not when staff deleted the area's spawner by hand in `.areaspawner`. On means the area's spawner exists and is enabled, so nothing new is saved and areas that stood before show as on.
- An area whose lines in `spawnplans.cfg` changed after it was built shows "Not as in the file". One with a mistake in its lines shows "Problem in the file", and its old spawner stays.
- The box of an area is read from `areas.cfg` once and kept (`SP_AreaBox`): opening the biggest plan takes 0.04 seconds instead of 1.85.
- Two new areas in "Sosaria: forts and ruins": Northern and Eastern Kobold Camp on the Isle of Vernix, 13 monsters each from groups 2210 and 2211. The island's own spawn skips their ground.

Expected impact:
- Nothing changes in game by itself. To get the camps, tick both on, and tick the Isle of Vernix in the Sosaria land plan off and on once so it leaves their ground free.

### 4. Goals and titles (`.goals`)

Files involved:
- New package `pkg/opt/achievements`
- One line each in the scripts that gather, craft and tame: `pkg/std` mining, lumberjacking, fishing, alchemy, blacksmithy, bowcraft, carpentry, cartography, cooking, inscription, tailoring, tinkering and taming, `pkg/opt/farming/farming.src`, `pkg/opt/botanik/harvest.src`, `scripts/items/bladed.src`
- `scripts/misc/death.src`, `pkg/opt/areas/EnterAreaDelay.src`

Notable functional changes:
- `.goals` has five groups: hunting, gathering, crafting, skills and places. A finished step gives a tick, and most give a title. Nothing else, no items and no bonus. The goals are per character and stand in `config/goals.cfg`.
- `ACH_Count( who, word, amount )` keeps the numbers on the character (`AchCount`, `AchDone`). Staff are not counted.
- Kills of all monsters, super bosses, champion spawns, deaths, class level, skills and gold are read from the record book (section 18).
- `ACH_NpcDeath` counts for everybody on the hit list, and a pet counts for its owner. It stands before `AdviseAttackers`, which erases that list.
- `ACH_Visit` counts a place once, when the region name changes.

Expected impact:
- Players have goals to work on and titles to wear. No effect on balance.

### 5. Message boards in towns and houses

Files involved:
- New package `pkg/opt/bulletinboards`
- `pkg/std/carpentry/carpentry.cfg` (Bulletin Board Deed)

Notable functional changes:
- The client's own bulletin board window, through a hook on packet 0x71. The posts are in the datafile `boards`, one element per board. No items are made for them.
- A post goes after 60 days. 100 posts per board, a subject of 60 letters, 10 lines of 200 letters, one post a minute (`config/settings.cfg`).
- Only the writer, staff and, on a house board, the owner and co-owners can take a post down.
- Item types 0x30500 and 0x30501 (town), 0x30502 and 0x30503 (house), 0x30504 (deed). The deed takes 30 logs and Carpentry 65. In a house the board uses one lockdown.
- `.boardname` (GM) gives a town board its town. Boards with the same name share their posts.
- Known limit: the engine drops the connection on a packet of more than 2,560 bytes, about 400 words in one post.

Expected impact:
- Players can leave messages for each other. The town boards hang after `.townboards place` (section 6).

### 6. Town job boards

Files involved:
- New in `pkg/opt/quests`: `jobboard.src`, `jobkill.src`, `include/jobstore.inc`, `include/jobboardgump.inc`, `include/jobhook.inc`, `config/jobs.cfg`, `config/townboards.cfg`, `textcmd/admin/townboards.src`
- Changed: `pkg/opt/quests/config/itemdesc.cfg`, `include/questjournal.inc`, `scripts/misc/death.src`

Notable functional changes:
- 20 towns. A board offers three hunting jobs, two for raw goods and two for crafted or brewed goods, and rolls new ones every hour. Three jobs at a time, 48 hours for each, 20 paid jobs a day, and 30 minutes without a new job after giving one up.
- A hunting job asks for 8 to 20 monsters of a slay type that lives near the town. The pay per monster follows its loot level, 5 to 110 gold (`Setup killpay`). A monster counts for everybody who hit it in the last 5 minutes, and a pet counts for its owner.
- Crafted goods must be exceptional. Any town's board pays for a finished job, but the town points go to the town that gave it.
- Town points buy a lantern, a banner, a wall shield, a bust or the town's own statue, 30 to 200 points.
- The quest journal has a page for the jobs. "Give up" is there too.
- `.townboards place`, `remove` or `list`, with a town behind it for only that one. It hangs the message, job and vendor search board of each town, 60 in all, from `config/townboards.cfg`. A board that already hangs stays.

Expected impact:
- Steady work for hunters, gatherers and crafters. The boards are not there until staff type `.townboards place`.

### 7. The Shady Vendor's jobs for thieves

Files involved:
- New in `pkg/opt/quests`: `start.src`, `thiefkeeper.src`, `thiefsteal.src`, `thiefdeal.src`, `ai/thiefbuyer.src`, `npcdesc.cfg`, `include/thiefjobs.inc`, `config/thiefjobs.cfg`
- Changed: `pkg/opt/townlife/ai/shadyvendor.src`, `pkg/std/stealing/stealing.src`, `scripts/include/areas.inc`, `pkg/opt/moongates/moongate/ynwalkOnmoon.src`, `config/nlootgroup.cfg` (loot group 30590)

Notable functional changes:
- Anybody with Stealing 60 gets a note, one an hour: steal a money box in a town (56 spots) or a treasure in a dungeon (32 spots) within two hours, and bring it to a buyer in another town within 30 minutes. Nothing is ever taken from a player.
- The pay is 500 to 2,000 gold by difficulty, with a 15% chance of a magic throwing weapon. Nobody gets a job more than 20 above their skill.
- A failed try in a town makes the thief a criminal, and a townsman calls the guards. In a dungeon a trap takes a quarter of full health, never the last hit point. Then one minute of waiting.
- From the theft until the job is over (`QJobCarry`) the thief can't recall, and the gates of the Gate spell and the runebook refuse them. The same goes for anybody with stolen goods in the pack. The fixed moongates work.
- The boxes, the buyers and the goods are never saved. After a restart `thiefkeeper.src` makes the boxes again and gives the thief the goods back, once.
- None in Tokuno: it has only one town.

Expected impact:
- Thieves have work that harms no player. The guards only come in a guarded town, so check that the towns with money boxes are guarded.

### 8. Vendor search

Files involved:
- New package `pkg/opt/vendorsearch`
- `pkg/systems/playervendor/playermerchant.src`

Notable functional changes:
- A board finds goods on player vendors by a part of the name, at least three letters. Cheapest first, at most 100 rows. "Map" gives a map with a pin and, on the same land, an arrow. The board doesn't sell or teleport.
- The list is the datafile `goods`, one element per vendor. The vendor writes its own when it starts, takes stock, sells, is stripped, moves or closes (`VS_VendorChanged`, `VS_VendorGone`). Every row shown is checked against the live stock.
- The owner says "search" to a vendor to keep it off the boards, and again to put it back.

Expected impact:
- Buyers find goods without walking past every vendor. The boards hang after `.townboards place`.

### 9. The distillery

Files involved:
- New package `pkg/opt/distillery`
- `pkg/items/deed/built/distillery.cfg`, `pkg/std/carpentry/carpentry.cfg`, `config/nlootgroup.cfg`

Notable functional changes:
- The distillery deed (0xDEED05F) could not be made before. Now it takes Carpentry 90, Tinkering 60, 60 logs and 40 ingots. The brewing barrel takes 30 logs and Carpentry 50.
- Eight liquors, Cooking 50 to 120, from farm goods and yeast. Every orc has a 5% chance of one or two yeast. A failed brew costs half of the ingredients.
- A barrel fills 20 bottles. It ages in real time: ready after one day, best after seven. A bottle keeps its kind, its age and the maker's own label.
- A drink makes drunk like any other, and gives the bottle back. No bonus. The job boards ask for liquor too.

Expected impact:
- A new trade for cooks and farmers.

### 10. Quivers

Files involved:
- New package `pkg/opt/quivers`
- `pkg/systems/combat/hooks/omegaattack.inc`, `pkg/std/training/archery_butte.src`, `scripts/textcmd/player/arrows.src`, `config/nlootgroup.cfg`, `pkg/systems/combat/config/enchantableitems.cfg`, `pkg/std/tailoring/tailoring.cfg`, `pkg/opt/dyteitems/dyeitems.cfg`

Notable functional changes:
- Two elven quivers (0x30590, 0x30591), worn in the place of a cloak. They hold arrows and bolts only, all five kinds.
- Bows and crossbows take from the worn quiver first, then from the backpack (`QV_FindAmmo`). The archery butte does the same, and `.arrows` counts both.
- They drop where cloaks drop and roll the same magic, both looks together as often as one cloak. Tailoring 90 and 12 hides make a plain one.

Expected impact:
- Archers carry their ammunition on their back, and pay for it with the cloak's place.

### 11. Sharing coins with the party (`.split`)

Files involved:
- New package `pkg/opt/goldsplit`
- `pkg/packethooks/pickupitem/pickupitem.src`, `pkg/items/containers/container/onInsert.src`

Notable functional changes:
- `.split` is off until a player switches it on, and only counts for the coins that player picks up.
- Coins from a monster's corpse or a chest in the wild are shared equally with the party members within 12 tiles as soon as they land in the pack. Never coins from a player's corpse, a pet's corpse, a house, a bank box or a bag.
- A share is taken out of the pack before it is made in the other one. When somebody's pack is full, the share stays with the one who looted.

Expected impact:
- No more counting coins after a fight. Nothing changes for players who don't use it.

### 12. Dangerous spots in dungeons

Files involved:
- New package `pkg/opt/hazards`
- `pkg/std/removetrap/removetrap.src`

Notable functional changes:
- Five kinds: falling rocks, steam, swamp gas, fire and lightning. The ground gives a warning about two seconds before it goes off. A hit takes 12% of full health, less with the matching protection, and never the last hit point. Gas only poisons.
- Players and pets are hit, monsters and staff are not.
- A thief can switch a spot off for 10 minutes with Remove Trap, by clicking the ground near it. A failed try sets it off. Trapped chests work as before.
- One keeper script for all spots. `config/spots.cfg` has 254 spots. `.hazards` lists them and places the missing ones, `.hazard` makes a new one.

Expected impact:
- Dungeons ask for some care where people stand. There are no spots until staff open `.hazards` and press "Place missing".

### 13. Halloween

Files involved:
- New package `pkg/opt/halloween`, new `scripts/include/season.inc` and `config/seasons.cfg`
- `scripts/ai/merchant.src`, `scripts/items/bladed.src`

Notable functional changes:
- `SN_IsOn( name )` tells whether a season is on. Halloween runs from October 24 to November 15. `.season halloween on`, `off` or `auto` overrides the dates and survives a restart.
- Say "trick or treat" within 3 tiles of a shopkeeper, once a day for each: a sweet, or a trick one time in four. Every tenth shopkeeper gives a decoration. A shopkeeper still hears everything else only from 1 tile.
- Up to 30 pumpkins lie in the fields around Shandalaar. A blade makes a light out of a picked one.
- The Pumpkin King stands in those fields. He throws burning pumpkins that burst after 3 seconds, and comes back 2 to 4 hours after his death. Everybody who fought him has a 25% chance of a decoration.

Expected impact:
- Nothing until October 24, unless staff switch the season on.

### 14. Item insurance (switched off)

Files involved:
- New package `pkg/opt/insurance`
- `scripts/misc/chrdeath.src`

Notable functional changes:
- `.insure` keeps up to three worn or held pieces at death, for 200 to 2,000 gold each by their magic, out of the bank box. A player who kills gets half. A piece that can't be paid drops.
- `Enabled 0` in `config/settings.cfg`. `.insurance on`, `off` or `status` overrides it in game.

Expected impact:
- None while it is off: deaths work as before, and `.insure` says it is not available. Left out of the player notes for that reason.

### 15. Bug reports (`.bug`)

Files involved:
- New package `pkg/opt/bugreports`
- `pkg/std/help/help.src`

Notable functional changes:
- `.bug`, or "Report a bug" in the help window: five lines of text and, if wanted, the thing it is about. Five open reports a day for each account, one a minute.
- `.bugs` (counselor): the open and the done ones, go there, mark as done with a note, open again. The player hears it at once or at the next login. Done reports go after 90 days.

Expected impact:
- Reports reach staff with the place and the thing in them.

### 16. The Wisp maze

Files involved:
- `scripts/items/dungtele.src`

Notable functional changes:
- The short wait after a teleport let a running player cross the tiles that should send them back. The 129 tiles of the maze skip that wait now (`DungTele_IsWispMaze`). None of them lands on another teleporter.

Expected impact:
- A wrong step in the maze sends a player back every time.

### 17. Quest rewards

Files involved:
- `pkg/opt/quests/include/queststate.inc`, `pkg/opt/quests/questlogs/FishingQuests.md`

Notable functional changes:
- `QP_TakeBackRewards`: when a quest could not be handed in because the pack was full or something was missing, only the reward goes back. It destroyed the whole pile the reward had joined, the player's own coins with it.

Expected impact:
- Nobody loses coins at a quest giver.

### 18. The record book (`.records`)

Files involved:
- New package `pkg/opt/records`, new `scripts/include/trashcount.inc`
- `config/fileaccess.cfg`, `.gitignore`, `scripts/textcmd/player/showclasse.src`, `scripts/misc/death.src`, `scripts/misc/chrdeath.src`
- One line each in `pkg/multis/house/multiDeed/use.src`, `pkg/multis/customhousing/scripts/customhousedeed.src`, `pkg/opt/champspawns/include/rewards.inc`, `pkg/std/fishing/fishing.inc`, `pkg/std/fishing/crustaceantrap.inc`, `pkg/std/taming/taming.src`, `pkg/std/treasuremap/digtreasure.src`, `pkg/systems/paragon/include/paragondeath.inc`
- Trash: `pkg/opt/shilitems/trashcanofwonders.src`, `scripts/control/trashControl.src`, `trashInsert.src`, `trashRemove.src`, `scripts/textcmd/player/trashlb.src`, `scripts/textcmd/gm/cleartrashlb.src`

Notable functional changes:
- Seven groups: class levels, skill masters, gold, boss slayers, shard firsts, best ever and right now. Everybody who reaches a class level, a skill step, a gold step or a boss is kept with the date. New entries are announced.
- Class levels count trained skill only, gear doesn't help. `.showclasse` says so when the two differ. Its own list of firsts is gone; the names went into the book.
- `keeper.src` looks at everybody online every 5 minutes, and at karma and fame every 30 seconds. `event.src` takes everything that happens: kills, catches, chests, houses, champions, tamed bosses, Gold Paragons.
- `.recordsadmin`: hide, fix or remove an entry, and close the beta book at launch.
- The public part is written to `records.json` for the website. `server/ZHO-RecordsUpload.ps1` sends it, and runs outside the game.
- Trashed items are counted now (`CountTrashed`). Nothing ever wrote that number, so `.trashlb` was always empty.

Expected impact:
- Players see who was first, who is best and what they did themselves. `.trashlb` works.

### 19. Accounts, bans, character slots and the staff log

Files involved:
- `pkg/systems/accounts`: `start.src` (new), `acctWatcher/acctWatcher.src`, `config/settings.cfg`, `hook/onLogin.src`, `include/accounts.inc`
- `pkg/systems/adminpanel/include/adminactions.inc`, `textcmd/coun/adminpanel.src`
- `scripts/textcmd`: `admin/mkaccount.src`, `test/unbanacc.src`, `seer/info.src`, `player/setemail.src` (deleted)
- `scripts/include/constants/propids.inc`, `pkg/multis/staticHousing/logoff.src`, `pkg/opt/townstones/textcmd/admin/cleartownmembers.src`
- `pkg/opt/Staff`: `include/staff.inc`, `logon.src`, `logoff.src`, `logbackup.src`, `RecordXYZ.src`; `pkg/packethooks/speech/receivespeechhook.src`

Notable functional changes:
- Ban account asks for 1 to 365 days or "forever", and the admin panel shows the end date (`BanRelease`, real time). `acctWatcher.src` lifts the ban when it is over.
- `acctWatcher.src` is new and runs every 15 minutes. It also deletes accounts without characters after 60 unused days. Never one with a character, a staff account or a banned one.
- Ban in `.info` and `.unbanacc` go through the admin panel's own functions: the highest staff level on the account counts, and there is an account note and a log line. `.mkaccount` writes a log line too.
- Commands that go through all characters read all 7 slots.
- The last login in the admin panel is right again; static housing wrote the game clock over it at every logout.
- Household addresses are kept once, in the one file every script reads.
- The email address is gone from the shard, `.setemail` with it.
- The staff log keeps every line of one second, also after a world save: its keys have no spaces any more, because the engine cuts a saved name at the first space. The backup of the log finds the right file after version 9.

Expected impact:
- No gameplay change. Staff can give a ban with an end date.

### 20. Ropes and gangplanks of ships

Files involved:
- `pkg/multis/boat`: `include/boatSight.inc` and `include/boatClick.inc` (new), `config/itemdesc.cfg`, `rope/use.src`, `plank/use.src`
- `pkg/packethooks/doubleclick/doubleclick.src`

Notable functional changes:
- Both work from 20 tiles. Ropes worked from 9 (3 to 6 to get aboard), planks from 4 (3 to get aboard).
- A rope puts a player ashore on high ground too. It looked no higher than 10 above the rope.
- A gangplank puts a player on deck, halfway to the middle of the ship, and no longer on the plank itself.
- Neither works through a wall or a closed door (`BoatWayBlocked`).
- The engine drops a double-click from more than 8 tiles across the border of a 64 by 64 map block, without a message. `BoatClickOutOfReach` in the double-click hook takes those for ropes and planks.

Expected impact:
- Getting on and off a ship works along cliffs and high islands.

### 21. Poison console error

Files involved:
- `pkg/opt/summoning/processpoisonmod.src` (commit `e299043`)

Notable functional changes:
- `PoisonTick` stops when the tick killed the monster. It read the health of a creature that was gone.

Expected impact:
- No gameplay change.

### 22. Old files out of the repository

Files involved:
- 42 old .zip and .rar archives, the packages `pkg/packethooks/OpenDoor` and `pkg/packethooks/SingleClick`, the older developer changelogs, one comment in `config/npcdesc.cfg`

Notable functional changes:
- The archives were old copies of scripts. `ConfigPath.zip` stays, a new install needs it.
- Both packages were switched off, nothing used them.
- The older changelogs had wording changes only. The folders with working notes are no longer in the repository and are left out of the inventory.
- `pkg/opt/champspawns`: the items `0x9B09` and `0x9B0A` (Pad of champ rejection) and their two scripts are gone. Nothing placed them.

Expected impact:
- No gameplay change.

### 23. Platinum Coins

Files involved:
- New in `pkg/items/currency`: `include/platinum.inc`, `config/syshook.cfg`, `syshook/tradeplatinum.src`, `commands/gm/makePlatinum.src`
- `pkg/items/currency`: `config/itemdesc.cfg`, `include/cheque.inc`, `chequepay.src`, `coins/methods.src`
- `scripts/ai/banker.src`, `bankerorder.src`, `bankerbalancegump.src`, `scripts/textcmd/player/movebankcoin.src`
- `config/servspecopt.cfg`, `config/command_synopses.cfg`, `pkg/opt/records/config/settings.cfg`

Notable functional changes:
- New item `0x305D0` (`platinumcoin`), worth 100,000 gold (`PLATINUM_WORTH`), colour 5049. It has no melt script and no `VendorBuysFor`, and it is in no loot group.
- Banker: "convert gold" makes 1 to 100 coins from gold in the bank box, for a fee of 10 gold. "convert platinum" gives a gold cheque without a fee. Deposit, withdraw, balance, the vault and `.movebankcoin` know the coin.
- `GoldCheque_Pay` and `GoldCheque_ToCoins` take gold first, then cheques, then platinum. Platinum is only used for a price of 100,000 or more, and what is left over comes back as gold. When the change has no room, nothing is taken.
- `chequepay.src` also covers player vendors, so they take gold cheques now, and platinum by the same rule.
- Trade window: `TradePlatinum_Balance` and `TradePlatinum_Complete` count and move platinum offered in its own box. This needs the core of 2026-12-27 or newer and `EnableTradeCurrency=1`. Both are in this patch. An older core prints two lines "Unknown SystemHook" at the start and goes on.
- `.makeplatinum` for game masters. The record book looks for the first Platinum Coin.

Expected impact:
- Large sums fit in one small pile. Insurance paid from the bank box does not count platinum.

### 24. The mouse-over of house signs

Files involved:
- `pkg/multis/house`: `include/signtooltip.inc` (new), `include/signcommon.inc`, `multiDeed/changeOwner.src`, `multiSign/control.src`, `multiSign/use.src`
- `pkg/multis/customhousing`: `decaywatcher.src`, `include/house.inc`
- `pkg/multis/staticHousing/sign/control.src`
- `pkg/packethooks/megacliloc`: `toolTips.src`, `itemdata.src`

Notable functional changes:
- One text a line for deed, custom and static houses: name, "Owner:", "Guild house:" if it is one, "Condition:" in five colours, "Vendors:" if there are any, and what the house is to the one who looks (`HouseTip_ViewerLine`). A static house for sale shows price, lockdowns and secures. The general item lines are left out for house signs.
- It was one line with the condition in brackets behind the name. Custom and static signs had no owner line.
- The owner is looked up by serial, so a renamed owner shows right. The stored name is only for an owner that no longer exists.
- After a transfer of a deed house `lastownername` kept the old owner. It holds the new one now.
- `HouseTip_Refresh` tells the clients to ask for the tooltip again when something on it changed. The sign loops call it every 2 minutes; a new name or a transfer calls it at once.
- `GetGuildHouseName` moved from `signcommon.inc` to `signtooltip.inc`. The name of the sign item itself still carries the condition.

Expected impact:
- Players read on the sign whose house it is and what state it is in. New vendors, friends, bans, guild houses and a changed condition can take 2 minutes to show.

### 25. The message window at every login

Files involved:
- `pkg/packethooks/chathook/ChatHook.src`

Notable functional changes:
- `HandleChatPacket` ignores packet 0xB5 without a chat name. TazUO sends one by itself at every login, and since v3.1.8 that opened the `.msg` window.
- The Chat button of TazUO opens the client's own chat window and sends nothing, so the note of v3.1.8 about it was wrong for TazUO.

Expected impact:
- No window at login. `.msg` and the alert for a new message work as before.

### 26. Town invasions (`.invasion`)

Files involved:
- `pkg/opt/invasion` (new)
- `pkg/opt/townlife/include/townlife.inc`, `keeper.src`, `ai/adventurer.src`, `config/talk.cfg`, `pkg.cfg`
- `scripts/include/damages.inc`, `scripts/misc/death.src`, `scripts/ai/merchant.src`, `scripts/ai/animaltrainer.src`
- `pkg/std/healing/healing.src`, `pkg/std/spells/heal.src`, `gheal.src`, `pkg/opt/holybook/angelicaura.src`, `pkg/opt/earth/naturestouch.src`, `pkg/opt/songbook/songoflife.src`, `pkg/opt/versebook/include/versefunctions.inc`, `pkg/opt/versebook/Life_Balance.src`

Notable functional changes:
- `.invasion` (admin): choose the town, the attackers and a strength from 1 to 5, start, watch and stop. The first version has one town (Delmere). Only one invasion at a time.
- `config/families.cfg` has 16 kinds of attackers, one for each slay type (`SlayType`), each fought by one clan where the type has clans: the orc clans, the dragons of Destard, the terathans, the daemons of the horde, the dead of the crypts, the gargoyle usurpers, the Longtooth trolls, the Bonecrusher ogres (Valley giants from strength 4), the brigands, the golems, the treefolk, the giant spiders, the ratmen, the elementals, the slimes and the gazers. Only the orc clans have been tested so far.
- `director.src` runs it: a warning to everybody online (2 minutes), scouts, 3 to 5 waves, the leader. The next wave comes when a fifth of the last one is left, or after 5 minutes. The waves and the health of the leader grow with the number of players in town. Never more than 40 invaders at once.
- The leader dead = the town is saved. The leader alive an hour after the scouts came = the town falls: the invaders leave and the merchants there do no business for an hour (`InvasionShut`, asked by `merchant.src` and `animaltrainer.src`). Bankers and stables stay open; an animal trainer only stops buying, selling and teaching.
- The invaders are the normal monsters. On the road they run `ai/march.src`, which walks the points of `config/towns.cfg`; when one meets somebody, is hit or arrives, its own AI goes on. The director sends an idle one further and brings a stray one back. They can't be tamed or provoked, `.guards` leaves them alone, and they leave only a few silver coins.
- A town watch (`ai/militia.src`, 4 to 8 guards) fights along; the fallen are replaced with every wave.
- The pot goes into the bank boxes when the town is saved: 2,000 gold and 500 more for each defender (10 at most), times the strength. A fifth is split evenly, the rest by damage and half of the healing done to others; whoever is in town at the end gets a fifth more points. 100 points are the least. `damages.inc` counts the damage, `INV_Healed` the healing by bandages, spells, the Song of Life and the verses Lesser Healing and Life Balance (what somebody gains by it). Staff don't count.
- The townlife people of the town go inside (`TL_SetInside`) and come back when it is over.
- The weekly timer is built and off. When it is on: 6 to 8 days apart, at least 5 players online, the strength by the number of players, never the same town twice in a row once there are more.
- Nothing of an invasion is saved: after a restart it is over. Only the timer and the closed shops are kept.

Expected impact:
- Nothing happens until staff start one. All numbers are in `config/settings.cfg`.

### 27. Three small spell faults

Files involved:
- `pkg/opt/holybook/astralstorm.src`, `apocalypse.src`, `removecurse.src`

Notable functional changes:
- Astral Storm asked whether the target was held already before a reflection could change the target. It asks afterwards now.
- Apocalypse: the damage of the meteors is worked out as an area spell, like its other hits.
- Remove Curse only works on things in reach: your own, on the ground within two tiles, or worn by somebody within two tiles.

Expected impact:
- A reflected Astral Storm goes by the one it really hits.
- The meteors of Apocalypse do less damage than before: an area spell counts as three circles lower.
- Remove Curse on something in a bank box or in another player's pack is refused.

### 28. Astronomy

Files involved:
- `pkg/opt/astronomy` (new)
- `pkg/items/celestial/config/itemdesc.cfg`, `telescope/telescopeUse.src` (deleted)
- `pkg/packethooks/doubleclick/doubleclick.src`, `config/equip.cfg`, `pkg/opt/achievements/config/goals.cfg`

Notable functional changes:
- The telescope (0xA12C, 0xA12D) opens a window with two dials, 0 to 24 and 0.0 to 90.0 in steps of 0.2. It showed one fixed picture before. It works locked down in a house and in the public observatory.
- 1,000 constellations without a name, 250 for each quarter of the night (22:00 to 6:00, 5 real minutes a quarter). `makesky.src` makes them at the first start of the server and saves them (`sky`); after that it only makes what is missing. By day there is nothing to see.
- Within three steps on the second dial the telescope shows a glimmer. One empty look in five shows a comet, a moon, a galaxy or a planet.
- Drawing a constellation takes a blank scroll and gives a star chart (0x305E0). Its owner writes a name on it: 3 to 30 letters, digits, spaces, ' and -, and no name twice.
- The astronomer takes the charts. The first chart of a constellation goes into the book of stars (0x305E1, saved in `names`) with the name and the finder; a later one is given back. The book also shows the dials, so only first finds count.
- The sky refills. When a constellation gets a name, `AST_Refill` makes a new one without a name in the same quarter of the night, so the titles stay in reach for new players. If it finds no free spot, `makesky.src` makes it at the next start. Named ones keep their place. The glimmer and the distance between two constellations only look at those without a name, which leaves room for tens of thousands.
- The first find gives a copy of the book, the 50th an orrery (0x305E2) that can't be crafted. Goal `stars.named` in `.goals` has titles at 1, 10, 50 and 100.
- `.astronomy` (admin): `place` builds the public observatory on the east coast of Arcanus (1963 550): a marble house of two floors in the style of the lighthouse there. The astronomer and the book, on a golden dragon stand (0xA588), are on the ground floor. Stairs go up to the top floor, which is open to the sky and holds the big telescope of 65 pieces (0x305E3), used from its rim. Red, blue, green and purple lamps with light of the same colour stand on both floors; nobody can put them out (0x305E4). The house is 744 placed pieces (0x305E5), the map is not changed. Spots and pieces are in `config/observatory.cfg`. `place here` asks for other spots and builds no house, `remove` takes it all away, `go`, `book`, and `rename <number> <new name>`.

Expected impact:
- Telescopes that stand in houses already work like the new ones.
- Nobody can record a constellation before `.astronomy place` was used: there is no astronomer until then.
- The numbers are in `config/settings.cfg`. `Constellations` is the number without a name. More are added at the next start; fewer take none away.

### 29. Loose doors

Files involved:
- `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg`
- `pkg/opt/decoratefacets/commands/test/removeloosedoors.src` (new)

Notable functional changes:
- 54 of the 2,857 doors on the list of the Britannia map are gone. They stood where there is no building: 41 in the black void, 8 gates in a graveyard with no fence, 3 on bare rock, 1 on the pier of Arcanus, and 1 of two in the same doorway (6113 3794). The other one there stays.
- `.removeloosedoors` takes the same doors out of a world that has them already. It only touches doors placed by `.decoratefacets`.

Expected impact:
- Run it once on every server. A second run finds nothing.

### 30. Texas hold'em (`.poker`)

Files involved:
- `pkg/opt/poker` (new)
- `pkg/packethooks/doubleclick/doubleclick.src`, `config/equip.cfg`, `config/command_synopses.cfg`
- `pkg/opt/achievements/config/goals.cfg`, `pkg/opt/records/include/reccatalog.inc`, `pkg/opt/records/event.src`

Notable functional changes:
- No-limit Texas hold'em for 2 to 10 players at a table that stands in the world: 8 table pieces (0x305E6), 10 chairs (0x305E7), the deck and the pile of the pot (0x305E8), and a dealer (template `pokerdealer`). A double-click on any of them, or a word to the dealer, opens the window.
- Three kinds in `config/tables.cfg`, all with other blinds and amounts to bring: low 10/20 with 400 to 2,000 gold, middle 100/200 with 4,000 to 20,000, high 1,000/2,000 with 40,000 to 200,000.
- `table.src` runs one table and is the only script that knows the deck. `seat.src` is the window of one person and only gets what that person may see. `include/engine.inc` has the rules without any window or gold in it: blinds, raises, side pots, the odd chip and the 5% of each pot for the house, which leaves the game. A bet that nobody called goes back whole.
- Turns take 20 seconds, with a warning at 10. No answer checks, or folds if there is a bet. Two in a row and the player sits out. Sitting out for 5 minutes, or being away for 60 seconds (more than 8 tiles, dead or logged out), gives the seat up and pays the chips out.
- When the last card is out and more than one player is still in, all their hands are shown for 20 seconds with the five winning cards marked. Folded hands are never shown. Up to 6 people can watch, and they see no player's cards before that.
- Gold is taken with the shared payment code (coins, cheques, platinum) and paid into the bank box. What does not fit there stays in the datafile until the player talks to a dealer. The datafile also holds what everybody had before the hand, so after a restart in the middle of one `payback.src` pays that back, to people who are offline too.
- One person has one seat at a table, also with a second character. A character has chips at one table only.
- Every hand has to add up to the gold that came in. If it does not, the table stops, pays what everybody had before the hand and prints it on the console.
- `.poker` (admin): a window with all tables: go there, read the last 50 hands, close the game, take the table away. `.poker place low|middle|high` asks for the corner of the table top. It needs 6 by 4 tiles.
- Goal `poker.won` in `.goals` has titles at 10, 100 and 1,000 hands won. The biggest pot is a line in the record book (`best.pot`), announced from 10,000 gold.

Expected impact:
- Nothing changes in the world until staff place a table.
- The times, the distances and the share of the house are in `config/settings.cfg`.

### 31. The race plaza on Malas, and the size of the map

Files involved:
- `pkg/opt/raceplaza`: `pkg.cfg`, `config/guides.cfg`, `include/guides.inc`, `include/placing.inc`, `include/raceplaza.inc`, `textcmd/admin/raceplaza.src`
- `pkg/packethooks/mapsize` (new)
- `regions/regions.cfg`, `regions/light.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`

Notable functional changes:
- The plaza has its own square of 232 by 240 tiles at 136 1192 on Malas. Every spot is the old one on Britannia with x + 112 and y - 2400. The start stone is at 249 1312.
- `.raceplaza build` also clears the old plaza on Britannia. Without the new map, or before the build, new characters use the old race room.
- `mapsize` sends packet 0x3F, command 0x10, when a character is chosen or made: map 3 is 7168 by 4096. Map files hold no size, and without the packet the client reads the new Malas as 2560 by 2048. A server with the small Malas sends nothing.

Expected impact:
- Nothing the shard needs is left on Britannia for new characters.

### 32. Tokuno, Ter Mur and the new land on the Malas map

Files involved:
- New: `scripts/include/lands.inc`, `scripts/textcmd/admin/clearoldmaps.src`
- Coordinates: `regions/*.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`, `golocstokuno.cfg`, `gorealm.cfg`, `pkg/opt/decoratefacets/decorations/tokuno` and `termur`, `pkg/opt/areaspawner/config/spawnplans.cfg`, `pkg/opt/townlife/config/towns.cfg` and `shady.cfg`, `pkg/opt/quests/config/thiefjobs.cfg` and `townboards.cfg`, `pkg/std/treasuremap/treasure.cfg`, `pkg/mobiles/npcs/config/specialNPCs.cfg`, `scripts/include/teleporters.inc`
- Scripts: `pkg/opt/moongates`, `pkg/opt/areaspawner/include`, `pkg/opt/decoratefacets/commands/test`, `pkg/opt/townlife/include`, `pkg/opt/vendorsearch`, `pkg/opt/earth/earthportal.src`, `pkg/opt/spawnpoint/spawnpointmanager.src`, `pkg/std/cartography`, `daynight`, `fishing`, `runebook`, `spells` and `treasuremap`, `scripts/include/mapfacets.inc`, `realmcolors.inc`, `scripts/textcmd/coun/go.src`, `scripts/textcmd/seer/mark.src`

Notable functional changes:
- Realm `malas` is 7168 by 4096. Malas itself keeps its coordinates. Tokuno is x + 2600 with the same y. Ter Mur came over in 11 pieces with their own shifts; the table is in `OldSpotToNew` in `lands.inc`. Everything from y 2048 and from x 6048 on is the new land.
- `LandAt( realm, x, y )` says which land a spot is on: `malas`, `tokuno`, `termur` or `newland`. Scripts that looked at the realm for the name of the land, the rune colour or the kind of fish ask it now. `tokuno` and `termur` stay as names of lands in the fish tables, `shady.cfg` and the spawn plans.
- `OldMarksToNew` changes old runes and runebooks on first use, `OldSpotToNew` old treasure maps. A spot in a part that did not come along becomes the moongate of Royal City.
- Not taken over: a few empty dungeon parts of Ter Mur, so 9 areas without a name and 16 teleporter lines (encounter rooms 2 and 3 of the Stygian Dragon) are gone.
- `scripts/misc/oncreate.src`: the message of the old race room no longer speaks of a boost stone.
- The new land has daylight, mining, wood, sand, clay and fish with the numbers of Malas, the areas `newland` and `newlandislands`, a row in `.go` and moongate 19 at 2600 3096.
- `.clearoldmaps` (admin) counts what the old maps hold. `.clearoldmaps yes` moves characters, pets and hirelings to the same spot on Malas, copies the area rules, and deletes area spawners, houses, boats, items and NPCs there, and teleporters elsewhere that lead there.

Steps for staff, once on every server:
1. With the old files still running: undecorate Tokuno and Ter Mur.
2. Stop the server. Put the three new files of map 3 into `mul`, run the three malas lines of `uoconvert.txt`, compile everything, start.
3. `.raceplaza build`, then `.clearoldmaps`, then `.clearoldmaps yes`. Whatever still stands on the old maps is deleted. On beta the houses, vendors and characters of Tokuno were moved in the save before the start, and all 1,727 system teleporters were taken out.
4. `.createdungteles`, `.decoratefacets` for Tokuno and Ter Mur, the Tokuno plans in `.spawnplans`, `.townboards place`, and the townstone of Zento City again.

Expected impact:
- The client needs the new map files, and `facet03.mul` for the pictures of treasure maps and vendor search maps.
- The map slots of Tokuno and Ter Mur are free.

### 33. New core

Files involved:
- `pol.exe`, `poltool.exe`, `uoconvert.exe`, `uotool.exe`, `scripts/ecompile.exe`, `scripts/runecl.exe`, `core-changes.txt`, `pol.cfg.example`, `uoconvert.txt`, `scripts/modules/uo.em`
- `config/servspecopt.cfg`

Notable functional changes:
- Core of 2026-12-27. `EnableTradeCurrency` is 1: the trade window has its boxes for gold and platinum.
- The core update had brought the stock `config/animxlate.cfg`, without 810 bodies of ours. Our file is back, the same as in v3.2.3.

Expected impact:
- Every script has to be compiled again with the new `ecompile.exe`.

---

## Validation Notes

- Diff range: `git diff --name-status d9e2257` on Patch-3.2.4, plus `git ls-files -o --exclude-standard`. Written from the working tree on 2026-12-27, before the commit. The inventory is the whole tree.
- Section 1: all 1,601 scripts compiled in a copy on 2026-12-27, 0 errors. Played on a test shard with scripted players, all passed: classes and gear of both bands, trips to all five places with nobody near, one trip with somebody watching, the healer's work, players attacking, a player just resurrected, loot with and without help, the pet of a player, both tabs of the window, and a restart. The brigand camps and the outpost cost no members. At the full orc fort (46 orcs) the band killed about 20, lost three and went home. Not provoked on purpose: a road fight of more than 4 minutes, and a healer meeting the same foe again. Nothing was looked at in the real client.
- Sections 2 and 3: compiled in a copy on 2026-12-27, 0 errors in the files of these sections, and played there with scripted staff, all passed. All 21 roads can be walked both ways. All seven bands went to all three of their camps and came home, with one death in total. One trip was watched through a teleporter in both directions. A band without monsters at its camps stayed at home. A band whose last monster was behind a cave wall went home. Luna and Umbra each made a trip too. For `.spawnplans`: ticks, "All on", "All off", "Rebuild", gates, a changed file, a broken line and a restart. Not tested: a real player walking through a teleporter or moongate with a band. Nothing was looked at in the real client.
- Sections 4 to 17: compiled in a copy on 2026-12-27, 0 errors, and played on a test shard with scripted players, a restart included. What was found there is fixed. Not tested: how the windows, boards and items look in the real client, moving a placed distillery and the age of a barrel over a restart, insurance in the arena and in areas without looting, and most of the wrong tiles of the Wisp maze (about 10 of 113 were walked, they share one script).
- Section 18: compiled and played in a copy on 2026-12-26 and again on 2026-12-27 after a review. Not tested: records from crab and lobster traps, deaths in the arena, treasure chests of level 2 to 7, the platinum first (the coin came later, section 23), and sending to the real website.
- Section 19: 1,602 scripts compiled in a copy on 2026-12-27, 0 errors, and every item tried there.
- Section 20: compiled and played in a copy on 2026-12-27, and filmed in the real client. Not tested: a town building between the player and the rope, and the messages while frozen or paralyzed.
- Section 21: seen on the console, not reproduced in a test.
- Changed after those tests and played again in a copy on 2026-12-27, all passed: `.split` leaves coins from the bank box and the vault alone (section 11), and "Rebuild" leaves out an area whose spawner was deleted or switched off by hand (section 3). The old code failed the same tests.
- Section 23: compiled in a copy on 2026-12-27 with the core of that day, 0 errors, and played there with scripted players, all passed: trades with platinum (lowered, cancelled, full pack), 600 random payments with every coin counted, the banker with odd amounts, house and player vendors, a death, a save and a restart. The trade window was looked at in the real client. After that only the colour, the text of `.makeplatinum` and the switch in `servspecopt.cfg` changed. Not tested: the coin on the older core, and the platinum first of the record book.
- Section 24: compiled in a copy on 2026-12-27, 0 errors, and played there with scripted players, all passed: the three kinds of house, all five conditions, friend, co-owner, banned and owner, the three kinds of vendor, a guild house, a new name, a transfer, taking over with the deed, a static house for sale and bought, and the refresh. The tooltip of a deed house and of a static house for sale was looked at in the real client. Not tested: a custom house in the real client.
- Section 25: compiled in a copy on 2026-12-27, 0 errors. Not tested; the cause was found by reading the source of TazUO.
- Section 26: compiled in a copy on 2026-12-27, 0 errors, and played there with scripted players, all passed: strengths 1, 2, 3 and 5, all three roads, scouts, waves and leader, a town saved and a town that fell, the shares of three defenders with one of them offline, healing by bandage, spells, song and both verses, closed shops, the people going inside and coming back, stopping it, a broken-off script and a restart in the middle. Filmed in the real client. Not tested: the weekly timer starting one by itself, strength 4, and a fight with many real players.
- Section 27: compiled in the same copy, 0 errors, and tried there against the old scripts. The whole of Apocalypse does about 14% less damage at circle 8.
- Section 28: compiled in a copy on 2026-12-28 with the whole tree, 0 errors, and played there with scripted players, all passed: the sky at the first and the second start, `place` twice, `place here`, `remove`, `go`, `book` and `rename`, the walk from the town square to both floors with every tile of the top floor stepped on, the telescope from six sides and refused from the ground floor, both dials to their ends, daylight and the four parts of the night, the glimmer, drawing without a scroll, refused and taken names, two finders of one constellation, charts and other things dropped on the astronomer, the gifts at 1 and 50, and a save with a restart. Filmed in the real client. Found and fixed there: the astronomer wore nothing, the portrait could not be seen on the dark window, a message ran over a button, and the text of the first goal. Not tested: a telescope locked down in a house. The refill of the sky was written after that: compiled with the whole tree, 1,647 scripts, 0 errors, but not tested in the game.
- Section 29: tried in the same copy: all 54 doors gone, one left at 6113 3794, an open door taken too, a door that was not placed by `.decoratefacets` left alone, and nothing left for a second run.
- Section 30: compiled in a copy on 2026-12-28 with the whole tree, 1,667 scripts, 0 errors. The judging of hands was compared with a separate program on 20,000 random hands, and the betting with side pots on 5,614 random hands: no difference. Played there with scripted players, all passed: 12 people at ten seats for 7 minutes without one gold too much or too little, both misses and the warning, sitting out and back, more gold, standing up in a hand, walking off, logging out, dying, a full bank box, a second character of the same person, the limit of watchers, the dealer by word and by double-click, every button of the staff window, a restart in the middle of a hand, the record and the counting of the goal. The windows were looked at in the real client. Found and fixed there: a player whose connection was lost was never paid out. Not tested: the stop when a hand does not add up, which never happened, the titles at 10 and more hands won, the high table, and real people.
- The town invasion families added on 2026-12-28 (section 26): compiled in the same copy, 0 errors, not played.
- The sections were tested at different moments of the same day. The whole tree together was compiled once more after section 27, 0 errors; the few files changed after that were compiled one by one.
- Sections 31 to 33, played on a copy with the beta save, its moved houses and the new core on 2026-12-28, without the monsters of Sosaria, all passed: 8 houses with their signs and contents, vendors, `.raceplaza build` and a new character, `.clearoldmaps yes`, 1,711 teleporters made again, the decorations of Malas, Tokuno and Ter Mur, a save and a restart.
- Sections 31 to 33: the whole tree compiled in a copy on 2026-12-28 with the new `ecompile.exe`, 1,658 scripts, 0 errors. Section 31 was played on an earlier copy with the new map: the plaza was built and a new character started there. Section 32 was only compared by script: 2,905 moved spots have the same ground tile and height as on the old maps. Not tested: `.clearoldmaps` with houses still on the old maps, walking through the moved teleporters and moongates, recalling with an old runebook, and the spawn plans of Tokuno.
