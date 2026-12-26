# Developer Changelog - v3.2.3

Range: `0ce18f6`..the latest commit on Patch-3.2.3 (`0ce18f6` = the last v3.2.2 merge into develop, PR #141).
Branch: Patch-3.2.3
Date: 2026-12-26

---

## Scope Summary

- Total files changed: 883 (77 added, 696 modified, 110 deleted, 0 renamed). One binary, `pkg/opt/townstones/upgrades.xlsx`. Compiled script output (`.ecl`, `.lst`, `.dbg`, `.dep`) is not counted.
- Net textual delta without these documents: +26262 / -39525 lines in 803 text files, plus 19356 lines in the new files and 7977 in the generated `previewpieces.cfg` (the fix logs in `ainotes` left out)
- Largest shifts:
  - The include cleanup (section 8): almost all of the deleted lines, and most of the files below
  - `pkg/systems/combat/config/itemdesc.cfg` (+4351 / -89): 124 new weapons, 23 new element prizes, 28 metal armor pieces, Speed of 20 throwing weapons
  - `pkg/opt/alryc/config/itemdesc.cfg` (+179 / -1468), `pkg/std/tailoring/itemdesc.cfg` (+1144): 104 test pieces moved out to become real armor and clothes
  - `pkg/std/blacksmithy/blacksmithy.cfg` (+735), `pkg/std/tailoring/tailoring.cfg` (+738): 157 recipes
  - `pkg/opt/townlife` (new, 20 files): town adventurers for 20 towns and the one Shady Vendor, off until staff switch them on
  - `pkg/opt/decoratefacets` spawnpoints (+1491 / -197 with the rest of the package): shopkeepers and healers in Malas, Tokuno and Ter Mur
  - `config/nlootgroup.cfg` (+543 / -261): the new weapons, armor and clothes, and one rule for all weapon chances
  - `config/npcdesc.cfg` (+583 / -1003): 96 animals to neutral, ten townsfolk templates removed
  - `pkg/systems/combat/config/enchantableitems.cfg` (+279): the 48 throwing weapons, the 124 new ones and the new armor
  - `scripts/include/onlinetime.inc` (new): one counter for played time
  - `pkg/opt/omegacache/omegacache.inc`, `cachestore.inc` (new), `housereset.inc`: caches in static houses
  - `fightcore.inc`, `killpcsloopcore.inc` (new): one copy of the monster fight and main loop in place of two
  - Prices and coins (section 39): one line in 1,007 item blocks, 3,273 coin lines in `config/nlootgroup.cfg`, 3,476 in `pkg/std/snooping/stealme.cfg`
  - `config/townsuits.cfg` (new, 1,289 lines), and the four files of the old clothes lists removed (section 46)
  - The mines (section 47): 70 region and area blocks for the 27 rooms of the big mine, eight working mines out of the spawn plans
  - The live review round (sections 33 to 38): 120 small changes in about 160 files
- Non-merge commits in range: one with the code and config, one with the notes and fix logs (both merged with PR #142), and one with sections 47 to 49, the fixes to section 46 and these notes.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `ainotes/class-test-fixlog-20261224.diff` |
| A | `ainotes/class-test-fixlog-20261224.md` |
| A | `ainotes/crafting-recipes-fixlog-20261224.diff` |
| A | `ainotes/crafting-recipes-fixlog-20261224.md` |
| A | `ainotes/house-test-fixlog-20261224.diff` |
| A | `ainotes/house-test-fixlog-20261224.md` |
| A | `ainotes/include-cleanup-fixlog-20261223.diff` |
| A | `ainotes/include-cleanup-fixlog-20261223.md` |
| A | `ainotes/item-hireling-test-fixlog-20261224.diff` |
| A | `ainotes/item-hireling-test-fixlog-20261224.md` |
| A | `ainotes/live-review-fixlog-20261224.diff` |
| A | `ainotes/live-review-fixlog-20261224.md` |
| A | `config/badhues.cfg` |
| A | `config/townsuits.cfg` |
| A | `patchnotes/developer-changelog-v3.2.3.md` |
| A | `patchnotes/patch-v3.2.3.md` |
| A | `pkg/items/keys/include/keyringgump.inc` |
| A | `pkg/items/LifeStones/include/lifestone.inc` |
| A | `pkg/multis/customhousing/include/housedeed.inc` |
| A | `pkg/multis/house/include/househeight.inc` |
| A | `pkg/multis/house/include/recount.inc` |
| A | `pkg/multis/house/include/signcommon.inc` |
| A | `pkg/opt/alryc/textcmd/test/gospot.src` |
| A | `pkg/opt/botanik/felltree.src` |
| A | `pkg/opt/moongates/include/justteleported.inc` |
| A | `pkg/opt/omegacache/cachestore.inc` |
| A | `pkg/opt/shilitems/itemdestroyer.src` |
| A | `pkg/opt/spawnpoint/include/nospawner.inc` |
| A | `pkg/opt/Staff/logbackup.src` |
| A | `pkg/opt/Staff/start.src` |
| A | `pkg/opt/townlife/ai/adventurer.src` |
| A | `pkg/opt/townlife/ai/guard.src` |
| A | `pkg/opt/townlife/ai/shadyvendor.src` |
| A | `pkg/opt/townlife/closedoor.src` |
| A | `pkg/opt/townlife/config/outfits.cfg` |
| A | `pkg/opt/townlife/config/races.cfg` |
| A | `pkg/opt/townlife/config/scenes.cfg` |
| A | `pkg/opt/townlife/config/shady.cfg` |
| A | `pkg/opt/townlife/config/talk.cfg` |
| A | `pkg/opt/townlife/config/towns.cfg` |
| A | `pkg/opt/townlife/include/looks.inc` |
| A | `pkg/opt/townlife/include/shady.inc` |
| A | `pkg/opt/townlife/include/townlife.inc` |
| A | `pkg/opt/townlife/include/townlifemenu.inc` |
| A | `pkg/opt/townlife/itemdesc.cfg` |
| A | `pkg/opt/townlife/keeper.src` |
| A | `pkg/opt/townlife/npcdesc.cfg` |
| A | `pkg/opt/townlife/pkg.cfg` |
| A | `pkg/opt/townlife/start.src` |
| A | `pkg/opt/townlife/textcmd/admin/townlife.src` |
| A | `pkg/opt/townstones/ondelete.src` |
| A | `pkg/std/cooking/cookspots.inc` |
| A | `pkg/systems/crafting/previewpieces.cfg` |
| A | `pkg/systems/playervendor/askowner.src` |
| A | `scripts/ai/combat/close_caster.inc` |
| A | `scripts/ai/combat/close_dragonking.inc` |
| A | `scripts/ai/combat/close_guard.inc` |
| A | `scripts/ai/combat/close_run.inc` |
| A | `scripts/ai/combat/close_run_nodelay.inc` |
| A | `scripts/ai/combat/close_walk.inc` |
| A | `scripts/ai/combat/close_walk_killpcs.inc` |
| A | `scripts/ai/combat/fightcore.inc` |
| A | `scripts/ai/combat/soulwhispererfight.inc` |
| A | `scripts/ai/main/killpcsloopcore.inc` |
| A | `scripts/ai/main/vendortraining.inc` |
| A | `scripts/ai/main/walkhome.inc` |
| A | `scripts/include/fixedsuit.inc` |
| A | `scripts/include/forgetmount.inc` |
| A | `scripts/include/harvesttiles.inc` |
| A | `scripts/include/npcdesc.inc` |
| A | `scripts/include/npcdescnames.inc` |
| A | `scripts/include/onlinetime.inc` |
| A | `scripts/include/pvparena.inc` |
| A | `scripts/include/pvpcleanup.inc` |
| A | `scripts/include/pvprule.inc` |
| A | `scripts/include/randomhue.inc` |
| A | `scripts/include/townsuits.inc` |
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/equip.cfg` |
| M | `config/fileaccess.cfg` |
| M | `config/golocs_by_id.cfg` |
| M | `config/itemdesc.cfg` |
| M | `config/mrcspawn.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `config/stacking.cfg` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/commands/commands/gm/reducephysical.src` |
| M | `pkg/commands/commands/gm/reducepoison.src` |
| M | `pkg/items/benches/config/itemdesc.cfg` |
| M | `pkg/items/chairs/config/itemdesc.cfg` |
| M | `pkg/items/commcrystals/commCrystal.src` |
| M | `pkg/items/containers/bookshelf/canInsert.src` |
| M | `pkg/items/containers/bookshelf/canRemove.src` |
| M | `pkg/items/containers/bookshelf/onDestroy.src` |
| M | `pkg/items/containers/config/itemdesc.cfg` |
| M | `pkg/items/containers/container/canInsert.src` |
| M | `pkg/items/containers/container/canRemove.src` |
| M | `pkg/items/containers/container/use.src` |
| M | `pkg/items/containers/noView.src` |
| M | `pkg/items/crystalThemePack/config/itemdesc.cfg` |
| M | `pkg/items/currency/coins/methods.src` |
| M | `pkg/items/curtains/curtains/method.src` |
| M | `pkg/items/curtains/curtains/use.src` |
| M | `pkg/items/decorativeArmor/config/itemdesc.cfg` |
| M | `pkg/items/decorativeShields/config/itemdesc.cfg` |
| M | `pkg/items/decorativeWeapons/config/itemdesc.cfg` |
| M | `pkg/items/deed/built/carpentryDartBoard.cfg` |
| M | `pkg/items/deed/built/carpentryMusicStand.cfg` |
| M | `pkg/items/deed/built/rusticBench.cfg` |
| M | `pkg/items/deed/built/shadowBanner.cfg` |
| M | `pkg/items/deed/built/smallTable.cfg` |
| M | `pkg/items/deed/built/yewStyleTablePieces.cfg` |
| M | `pkg/items/deed/carpetDeed/use.src` |
| M | `pkg/items/deed/commands/player/redeed.src` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| M | `pkg/items/deed/deed/use.src` |
| M | `pkg/items/evilHomeDecor/config/itemdesc.cfg` |
| M | `pkg/items/gargishFurniture/config/itemdesc.cfg` |
| M | `pkg/items/gothicThemePack/config/itemdesc.cfg` |
| M | `pkg/items/houseExtras/hteleporter/houseTeleporterKit.src` |
| M | `pkg/items/houseExtras/hteleporter/teleporterFunctions.src` |
| M | `pkg/items/houseExtras/hteleporter/walkOn.src` |
| M | `pkg/items/interiordecoratortool/decoratorpanel.inc` |
| M | `pkg/items/keys/include/key.inc` |
| M | `pkg/items/keys/keyRing/use.src` |
| M | `pkg/items/keys/textcmd/gm/showKeyRing.src` |
| M | `pkg/items/kingsCollection/config/itemdesc.cfg` |
| M | `pkg/items/LifeStones/config/itemdesc.cfg` |
| M | `pkg/items/LifeStones/healthstone.src` |
| M | `pkg/items/LifeStones/manastone.src` |
| M | `pkg/items/LifeStones/staminastone.src` |
| M | `pkg/items/lighting/brazier/method.src` |
| M | `pkg/items/lighting/config/itemdesc.cfg` |
| M | `pkg/items/lighting/oven/method.src` |
| M | `pkg/items/musicStand/config/itemdesc.cfg` |
| M | `pkg/items/statues/config/itemdesc.cfg` |
| M | `pkg/items/sysbook/books/readOnly.src` |
| M | `pkg/items/sysbook/bookShelfMonitor.src` |
| M | `pkg/items/sysbook/commands/admin/addtomasterlibrary.src` |
| M | `pkg/items/sysbook/commands/admin/addtoshardlibrary.src` |
| M | `pkg/items/sysbook/commands/admin/createshardlibrary.src` |
| M | `pkg/items/sysbook/commands/admin/removefromshardlibrary.src` |
| M | `pkg/items/sysbook/commands/admin/setbooktonotspawn.src` |
| M | `pkg/items/sysbook/commands/admin/setbooktospawn.src` |
| M | `pkg/items/sysbook/commands/gm/addspawnshelf.src` |
| M | `pkg/items/sysbook/commands/gm/findbook.src` |
| M | `pkg/items/sysbook/commands/gm/removespawnshelf.src` |
| M | `pkg/items/sysbook/commands/seer/titletoname.src` |
| M | `pkg/items/sysbook/commands/test/shelfclear.src` |
| M | `pkg/items/sysbook/commands/test/shelfstock.src` |
| M | `pkg/items/sysbook/commands/test/spawnshelfdatawipe.src` |
| M | `pkg/items/sysbook/start.src` |
| M | `pkg/items/tables/config/itemdesc.cfg` |
| M | `pkg/items/tokunoFurniture/config/itemdesc.cfg` |
| M | `pkg/multis/boat/boat/use.src` |
| M | `pkg/multis/boat/config/worldWrap.cfg` |
| M | `pkg/multis/boat/include/boatHelpers.inc` |
| M | `pkg/multis/boat/multi/listener.src` |
| M | `pkg/multis/boat/rope/use.src` |
| M | `pkg/multis/customhousing/include/house.inc` |
| M | `pkg/multis/customhousing/scripts/customhousedeed.src` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/house/include/multihouse_settings.inc` |
| M | `pkg/multis/house/include/utility.inc` |
| M | `pkg/multis/house/multiDeed/changeOwner.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/multis/house/multiSign/control.src` |
| M | `pkg/multis/house/multiSign/method.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/house/secureCont.src` |
| M | `pkg/multis/staticHousing/include/housereset.inc` |
| M | `pkg/multis/staticHousing/lockunlock.src` |
| M | `pkg/multis/staticHousing/logoff.src` |
| M | `pkg/multis/staticHousing/securecontainer/staticSecureCont.src` |
| M | `pkg/multis/staticHousing/sign/control.src` |
| M | `pkg/multis/staticHousing/sign/use.src` |
| M | `pkg/opt/alchemyplus/alchemyplus toad.src` |
| M | `pkg/opt/alchemyplus/alchemyplus.inc` |
| M | `pkg/opt/alchemyplus/itemdesc.cfg` |
| M | `pkg/opt/alchemyplus/kegvat.inc` |
| M | `pkg/opt/alchemyplus/newpotions.src` |
| M | `pkg/opt/alryc/config/itemdesc.cfg` |
| M | `pkg/opt/alryc/textcmd/test/clearmount.src` |
| M | `pkg/opt/alryc/textcmd/test/createinbag.src` |
| M | `pkg/opt/alryc/textcmd/test/editcharacter.src` |
| M | `pkg/opt/alryc/textcmd/test/testarena.src` |
| M | `pkg/opt/alryc/textcmd/test/testprotroll.src` |
| M | `pkg/opt/arcomage/ai/arcomagenpc.src` |
| M | `pkg/opt/areas/EnterArea.src` |
| M | `pkg/opt/areas/EnterAreaDelay.src` |
| M | `pkg/opt/areas/areas.cfg` |
| M | `pkg/opt/areas/callguards.src` |
| M | `pkg/opt/areas/LeaveArea.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnerwindow.inc` |
| M | `pkg/opt/areaspawner/include/spawnplans.inc` |
| M | `pkg/opt/areaspawner/textcmd/admin/aserrorall.src` |
| M | `pkg/opt/areaspawner/textcmd/admin/aslist.src` |
| M | `pkg/opt/areaspawner/textcmd/admin/spawnplans.src` |
| M | `pkg/opt/ArtifactSystem/artifact.inc` |
| M | `pkg/opt/botanik/awake.src` |
| M | `pkg/opt/botanik/botanik.inc` |
| M | `pkg/opt/botanik/harvest.src` |
| M | `pkg/opt/botanik/maketree.src` |
| M | `pkg/opt/broodkin/cavein.src` |
| M | `pkg/opt/broodkin/rift.src` |
| M | `pkg/opt/capper/capper.src` |
| M | `pkg/opt/champspawns/config/itemdesc.cfg` |
| M | `pkg/opt/champspawns/include/rewards.inc` |
| M | `pkg/opt/champspawns/scripts/control.src` |
| M | `pkg/opt/champspawns/textcmd/test/createchampionspawn.src` |
| M | `pkg/opt/christmas/giftopen.src` |
| M | `pkg/opt/crafterboost/refinement_gump.src` |
| M | `pkg/opt/decoratefacets/commands/test/decoratefacets.src` |
| M | `pkg/opt/decoratefacets/commands/test/undecoratefacets.src` |
| M | `pkg/opt/decoratefacets/decorations/malas/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/termur/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/include/decorate.inc` |
| M | `pkg/opt/Donator/donatorrecall.src` |
| M | `pkg/opt/dyteitems/itemdesc.cfg` |
| M | `pkg/opt/earth/earthportal.src` |
| M | `pkg/opt/Events/include/bag.inc` |
| M | `pkg/opt/Events/textcmd/seer/createEventBag.src` |
| M | `pkg/opt/farming/farming.src` |
| M | `pkg/opt/farming/seed.src` |
| M | `pkg/opt/farming/spinning.src` |
| M | `pkg/opt/GMItems/cains_exploder.src` |
| M | `pkg/opt/GMItems/cains_usescript.src` |
| M | `pkg/opt/GMItems/cutlass_usescript.src` |
| M | `pkg/opt/GMItems/grarkshep.src` |
| M | `pkg/opt/GMItems/jouster_usescript.src` |
| M | `pkg/opt/GMItems/warfork_usescript.src` |
| M | `pkg/opt/guilds/commands/player/c.src` |
| M | `pkg/opt/guilds/commands/player/guilds.src` |
| M | `pkg/opt/guilds/commands/test/changeguildownership.src` |
| M | `pkg/opt/guilds/guild_uniform.src` |
| M | `pkg/opt/guilds/include/guildconstants.inc` |
| M | `pkg/opt/guilds/include/guildlists.inc` |
| M | `pkg/opt/holybook/angelicgate.src` |
| M | `pkg/opt/holybook/astralstorm.src` |
| M | `pkg/opt/holybook/removecurse.src` |
| M | `pkg/opt/holybook/summonguardian.src` |
| M | `pkg/opt/holybook/wrathofgod.src` |
| M | `pkg/opt/ipban/textcmd/admin/ipban.src` |
| M | `pkg/opt/karmafame/karmafame.inc` |
| M | `pkg/opt/karmafame/textcmd/admin/setkf.src` |
| M | `pkg/opt/karmafame/textcmd/player/karma.src` |
| M | `pkg/opt/karmafame/textcmd/test/resetkf.src` |
| M | `pkg/opt/karmafame/textcmd/test/updatekf.src` |
| M | `pkg/opt/loot/antiloot.inc` |
| M | `pkg/opt/loot/lootgump.src` |
| M | `pkg/opt/lootlottery/include/lootlottery.inc` |
| M | `pkg/opt/MagicWands/golem.src` |
| M | `pkg/opt/MagicWands/toxiccloud.src` |
| M | `pkg/opt/MagicWands/wallofdeath.src` |
| M | `pkg/opt/moongates/itemdesc.cfg` |
| M | `pkg/opt/moongates/moongate/mwalkOnmoon.src` |
| M | `pkg/opt/moongates/moongate/nwalkOnmoon.src` |
| M | `pkg/opt/moongates/moongate/walkOnmoon.src` |
| M | `pkg/opt/moongates/moongates.inc` |
| M | `pkg/opt/moongates/systemmoongate.src` |
| M | `pkg/opt/moons/itemdesc.cfg` |
| M | `pkg/opt/msg/commands/player/msg.src` |
| M | `pkg/opt/msg/commands/player/reply.src` |
| M | `pkg/opt/msg/include/message.inc` |
| M | `pkg/opt/msg/msgalert.src` |
| M | `pkg/opt/necro/animatedead.src` |
| M | `pkg/opt/necro/controlundead.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/opt/necro/itemdesc.cfg` |
| M | `pkg/opt/necro/raisedead.src` |
| M | `pkg/opt/necro/release.src` |
| M | `pkg/opt/necro/sorcerersbane.src` |
| M | `pkg/opt/necro/spellbind.src` |
| M | `pkg/opt/necro/wraithbreath.src` |
| M | `pkg/opt/omegacache/destroycache.src` |
| M | `pkg/opt/omegacache/omegacache.inc` |
| M | `pkg/opt/omegacache/placecache.src` |
| M | `pkg/opt/omegamounts/include/omegamounts.inc` |
| M | `pkg/opt/orcs/orcdeath.src` |
| M | `pkg/opt/OrionClient/logon.src` |
| M | `pkg/opt/OrionClient/reconnect.src` |
| M | `pkg/opt/pillar/pillar.src` |
| M | `pkg/opt/powerscrolls/statpotion.src` |
| M | `pkg/opt/powerscrolls/textcmd/player/showcaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/lowerallchosencaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/lowerallchosenstatcaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/lowercaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/raiseallchosencaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/raiseallchosenstatcaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/raisecaps.src` |
| M | `pkg/opt/quests/ai/sutek.src` |
| M | `pkg/opt/quests/config/quests.cfg` |
| M | `pkg/opt/quests/include/questspawncheck.inc` |
| M | `pkg/opt/quests/include/questtemplatekill.inc` |
| M | `pkg/opt/rituals/altar/gump.inc` |
| M | `pkg/opt/rituals/altar/use.src` |
| M | `pkg/opt/rituals/captor/control.src` |
| M | `pkg/opt/rituals/chantbook/use.src` |
| M | `pkg/opt/rituals/include/chantbook.inc` |
| M | `pkg/opt/rituals/include/rituals.inc` |
| M | `pkg/opt/rituals/rituals/advancedTheurgy.src` |
| M | `pkg/opt/rituals/rituals/attunement.src` |
| M | `pkg/opt/rituals/rituals/bloodSeeking.src` |
| M | `pkg/opt/rituals/rituals/consecration.src` |
| M | `pkg/opt/rituals/rituals/createFocus.src` |
| M | `pkg/opt/rituals/rituals/cursing.src` |
| M | `pkg/opt/rituals/rituals/demonstration.src` |
| M | `pkg/opt/rituals/rituals/disenchantment.src` |
| M | `pkg/opt/rituals/rituals/elementalWard.src` |
| M | `pkg/opt/rituals/rituals/enhancement.src` |
| M | `pkg/opt/rituals/rituals/freeMovement.src` |
| M | `pkg/opt/rituals/rituals/hardening.src` |
| M | `pkg/opt/rituals/rituals/manaDimissal.src` |
| M | `pkg/opt/rituals/rituals/manaFlux.src` |
| M | `pkg/opt/rituals/rituals/perilousTheurgy.src` |
| M | `pkg/opt/rituals/rituals/physicalWard.src` |
| M | `pkg/opt/rituals/rituals/planardWard.src` |
| M | `pkg/opt/rituals/rituals/protectiveAura.src` |
| M | `pkg/opt/rituals/rituals/purification.src` |
| M | `pkg/opt/rituals/rituals/quickHealing.src` |
| M | `pkg/opt/rituals/rituals/racialTheurgy.src` |
| M | `pkg/opt/rituals/rituals/resilience.src` |
| M | `pkg/opt/rituals/rituals/restoration.src` |
| M | `pkg/opt/rituals/rituals/spellBouncing.src` |
| M | `pkg/opt/rituals/rituals/spellWarding.src` |
| M | `pkg/opt/rituals/rituals/venomBane.src` |
| M | `pkg/opt/rituals/rituals/venomMastery.src` |
| M | `pkg/opt/rituals/rituals/vitalInfusion.src` |
| M | `pkg/opt/rituals/scroll/use.src` |
| M | `pkg/opt/rituals/textcmd/test/chantbook.src` |
| M | `pkg/opt/rituals/textcmd/test/ritualbag.src` |
| M | `pkg/opt/rituals/textcmd/test/ritualbooks.src` |
| M | `pkg/opt/roleplaying/randoringate.src` |
| M | `pkg/opt/roleplaying/rper.inc` |
| M | `pkg/opt/roleplaying/rperstone.src` |
| M | `pkg/opt/roleplaying/textcmd/admin/fixstartgear.src` |
| M | `pkg/opt/roleplaying/textcmd/coun/macrotest.src` |
| M | `pkg/opt/shilitems/infinitegems.src` |
| M | `pkg/opt/shilitems/infinitenormals.src` |
| M | `pkg/opt/shilitems/infinitepagans.src` |
| M | `pkg/opt/shilitems/infiniteregs.src` |
| M | `pkg/opt/shilitems/spellcastingitem.src` |
| M | `pkg/opt/shilitems/trashcanofwonders.src` |
| M | `pkg/opt/shilitems/wandofid.src` |
| M | `pkg/opt/shrinelords/include/shrinepieces.inc` |
| M | `pkg/opt/shrinelords/shrinewindow.src` |
| M | `pkg/opt/shrink/textcmd/test/shrink.src` |
| M | `pkg/opt/songbook/frightai.src` |
| M | `pkg/opt/songbook/songofair.src` |
| M | `pkg/opt/songbook/songofbeckon.src` |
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
| M | `pkg/opt/songbook/songwriting.src` |
| M | `pkg/opt/spawnpoint/checkpoint.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/spawnpoint/defaultdelay.src` |
| M | `pkg/opt/spawnpoint/include/customnpc.inc` |
| M | `pkg/opt/spawnpoint/spawndeath.src` |
| M | `pkg/opt/spawnpoint/spawnpoint.src` |
| M | `pkg/opt/spawnpoint/spawnpointmanager.src` |
| M | `pkg/opt/spawnpoint/spawntriggerwalkon.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/createspawntrigger.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/despawn.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/forcespawnarea.src` |
| M | `pkg/opt/Staff/logoff.src` |
| M | `pkg/opt/Staff/logon.src` |
| M | `pkg/opt/Staff/RecordXYZ.src` |
| M | `pkg/opt/summoning/npcsummoning.src` |
| M | `pkg/opt/summoning/processpoisonmod.src` |
| M | `pkg/opt/summoning/summoning.src` |
| M | `pkg/opt/sunshine/itemdesc.cfg` |
| M | `pkg/opt/sunshine/silverhit.src` |
| M | `pkg/opt/testbed/include/testbed.inc` |
| M | `pkg/opt/testbed/include/testbedbuild.inc` |
| M | `pkg/opt/testbed/include/testbedmenu.inc` |
| M | `pkg/opt/timer/timers.src` |
| M | `pkg/opt/townstones/citizens.inc` |
| M | `pkg/opt/townstones/electionwatch.src` |
| M | `pkg/opt/townstones/start.src` |
| M | `pkg/opt/townstones/textcmd/admin/resetpoll.src` |
| M | `pkg/opt/townstones/tstone.inc` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/townstones/upgrades.xlsx` |
| M | `pkg/opt/vanityshop/customitemdye.src` |
| M | `pkg/opt/vanityshop/customitemname.src` |
| M | `pkg/opt/vanityshop/vanityshop.src` |
| M | `pkg/opt/versebook/ai_beastal_bond.src` |
| M | `pkg/opt/versebook/ai_spirit_flock.src` |
| M | `pkg/opt/versebook/Beast_Bond_Cancel.src` |
| M | `pkg/opt/versebook/Beastal_Bond.src` |
| M | `pkg/opt/versebook/Dragon_Skin.src` |
| M | `pkg/opt/versebook/explode_corpse.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/include/verseinfo.inc` |
| M | `pkg/opt/versebook/versebook.src` |
| M | `pkg/opt/warriorforhire/include/wfhescrow.inc` |
| M | `pkg/opt/warriorforhire/warrior.src` |
| M | `pkg/opt/zuluitems/bagrenamer.src` |
| M | `pkg/opt/zuluitems/cannon.src` |
| M | `pkg/opt/zuluitems/catapult.src` |
| M | `pkg/opt/zuluitems/frenziedeggs.src` |
| M | `pkg/opt/zuluitems/trashdeed.src` |
| M | `pkg/packethooks/doubleclick/doubleclick.src` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/packethooks/packethook/ForceMove.src` |
| M | `pkg/packethooks/packethook/packethook.src` |
| M | `pkg/packethooks/packethook/uopacket.cfg` |
| M | `pkg/packethooks/pickupitem/pickupitem.src` |
| M | `pkg/packethooks/wearitem/equipitem_delay.src` |
| M | `pkg/packethooks/wearitem/wearitem.src` |
| M | `pkg/std/alchemy/alchemyfunctions.inc` |
| M | `pkg/std/alchemy/blackpotion.src` |
| M | `pkg/std/alchemy/bluepotion.src` |
| M | `pkg/std/alchemy/exploder.src` |
| M | `pkg/std/alchemy/explosion_potion.src` |
| M | `pkg/std/alchemy/greenpotion.src` |
| M | `pkg/std/alchemy/orangepotion.src` |
| M | `pkg/std/alchemy/redpotion.src` |
| M | `pkg/std/alchemy/whitepotion.src` |
| M | `pkg/std/alchemy/yellowpotion.src` |
| M | `pkg/std/animallore/animallore.src` |
| M | `pkg/std/armslore/armslore.src` |
| M | `pkg/std/begging/begging.src` |
| M | `pkg/std/blacksmithy/blacksmithgump.inc` |
| M | `pkg/std/blacksmithy/blacksmithy.cfg` |
| M | `pkg/std/blacksmithy/blacksmithy.src` |
| M | `pkg/std/blacksmithy/itemdesc.cfg` |
| M | `pkg/std/blacksmithy/meltdown.src` |
| M | `pkg/std/blacksmithy/repair_table_use.src` |
| M | `pkg/std/bowcraft/bowcraft.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorders.cfg` |
| M | `pkg/std/camping/camping.src` |
| M | `pkg/std/carpentry/carpentry.cfg` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/carpentry/itemdesc.cfg` |
| M | `pkg/std/cartography/cartography.src` |
| M | `pkg/std/cartography/itemdesc.cfg` |
| M | `pkg/std/cartography/makemap.src` |
| M | `pkg/std/cooking/cooking.src` |
| M | `pkg/std/cooking/eat.src` |
| M | `pkg/std/cooking/fillpitcher.src` |
| M | `pkg/std/cooking/itemdesc.cfg` |
| M | `pkg/std/detecthidden/detecthidden.src` |
| M | `pkg/std/dundee/lifecrystal.src` |
| M | `pkg/std/evalint/evalint.src` |
| M | `pkg/std/fishing/fishing.inc` |
| M | `pkg/std/fishing/fishing.src` |
| M | `pkg/std/fishing/itemdesc.cfg` |
| M | `pkg/std/fishing/magicfish.src` |
| M | `pkg/std/fishing/sosbottle.src` |
| M | `pkg/std/healing/cleanbandages.src` |
| M | `pkg/std/healing/npchealing.src` |
| M | `pkg/std/help/help.src` |
| M | `pkg/std/herding/herd.src` |
| M | `pkg/std/hiding/hiding.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/itemid/itemid.inc` |
| M | `pkg/std/lumberjacking/itemdesc.cfg` |
| M | `pkg/std/lumberjacking/lumberjack.src` |
| M | `pkg/std/meditation/meditation.src` |
| M | `pkg/std/mining/itemdesc.cfg` |
| M | `pkg/std/mining/mining.src` |
| M | `pkg/std/musicianship/musicianship.src` |
| M | `pkg/std/peacemaking/peacemaking.src` |
| M | `pkg/std/provocation/provocation.src` |
| M | `pkg/std/runebook/customspells.inc` |
| M | `pkg/std/runebook/runeconversion.src` |
| M | `pkg/std/runebook/runicatlas.src` |
| M | `pkg/std/salvage/salvage.src` |
| M | `pkg/std/snooping/removepack.src` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/blade_spirit.src` |
| M | `pkg/std/spells/dispel.src` |
| M | `pkg/std/spells/gate.src` |
| M | `pkg/std/spells/magictrap.src` |
| M | `pkg/std/spells/mark.src` |
| M | `pkg/std/spells/massdispel.src` |
| M | `pkg/std/spells/meteor_swarm.src` |
| M | `pkg/std/spells/recall.src` |
| M | `pkg/std/spells/teleport.src` |
| M | `pkg/std/spells/vortex.src` |
| M | `pkg/std/spiritspeak/spiritspeak.src` |
| M | `pkg/std/stealing/stealing.src` |
| M | `pkg/std/tailoring/itemdesc.cfg` |
| M | `pkg/std/tailoring/scissors.src` |
| M | `pkg/std/tailoring/tailoring.cfg` |
| M | `pkg/std/tailoring/tailoring.src` |
| M | `pkg/std/tailoring/tailoringfunctions.inc` |
| M | `pkg/std/tailoring/unstitch.src` |
| M | `pkg/std/taming/taming.src` |
| M | `pkg/std/taunt/enticeai.src` |
| M | `pkg/std/taunt/taunt.src` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/tracking/tracking.src` |
| M | `pkg/std/training/archery_butte.src` |
| M | `pkg/std/training/dummy.src` |
| M | `pkg/std/traps/traps.src` |
| M | `pkg/std/treasuremap/digtreasure.src` |
| M | `pkg/std/veterinary/vet.src` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/adminpanel/include/adminpanel.inc` |
| M | `pkg/systems/adminpanel/pkg.cfg` |
| M | `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` |
| M | `pkg/systems/attributes/hooks/shilhook.src` |
| M | `pkg/systems/attributes/hooks/vitalInit.src` |
| M | `pkg/systems/attributes/include/npcvitals.inc` |
| M | `pkg/systems/combat/banishonhit.src` |
| M | `pkg/systems/combat/config/enchantableitems.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/dualplanaronhit.src` |
| M | `pkg/systems/combat/dualplanarscript.src` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/combat/manadrainonhit.src` |
| M | `pkg/systems/combat/staminadrainonhit.src` |
| M | `pkg/systems/combat/trielementalonhit.src` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/systems/npceditor/pkg.cfg` |
| M | `pkg/systems/npceditor/textcmd/admin/npcedit.src` |
| M | `pkg/systems/npcpanel/include/npcinfo.inc` |
| M | `pkg/systems/onlineCount/cheatCount.src` |
| M | `pkg/systems/paragon/include/paragon.inc` |
| M | `pkg/systems/paragon/include/paragondeath.inc` |
| M | `pkg/systems/paragon/include/paragonspawn.inc` |
| M | `pkg/systems/playervendor/commands/player/escrow.src` |
| M | `pkg/systems/playervendor/commands/test/migratevendorstorage.src` |
| M | `pkg/systems/playervendor/playermerchant.src` |
| M | `pkg/utils/clilocs/commands/test/clilocTest.src` |
| M | `pkg/utils/mdgumps/commands/test/gumppic.src` |
| M | `pkg/utils/mdgumps/commands/test/resizepic.src` |
| M | `pkg/utils/timeutils/include/time.inc` |
| M | `pythonscripts/_gen_command_synopses_cfg.py` |
| M | `pythonscripts/_gen_craft_preview_art_cfg.py` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/alchemistkillpcs.src` |
| M | `scripts/ai/animal.src` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/archerkillpcs.src` |
| M | `scripts/ai/assassinkillpcs.src` |
| M | `scripts/ai/banker.src` |
| M | `scripts/ai/bardkillpcs.src` |
| M | `scripts/ai/bardok.src` |
| M | `scripts/ai/barker.src` |
| M | `scripts/ai/barracoon.src` |
| M | `scripts/ai/cat.src` |
| M | `scripts/ai/chaosexplosionkillpcs.src` |
| M | `scripts/ai/chaosfirebreather.src` |
| M | `scripts/ai/chaoskillpcs.src` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/chaosspellkillpcs.src` |
| M | `scripts/ai/chicken.src` |
| M | `scripts/ai/clocks.src` |
| M | `scripts/ai/combat/bardcombatevent.inc` |
| M | `scripts/ai/combat/chaosfight.inc` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/crier.src` |
| M | `scripts/ai/critterhealer.src` |
| M | `scripts/ai/cstguard.src` |
| M | `scripts/ai/daves_healer.src` |
| M | `scripts/ai/doppel.src` |
| M | `scripts/ai/dragonking.src` |
| M | `scripts/ai/dumbkillpcs.src` |
| M | `scripts/ai/explosionkillpcs.src` |
| M | `scripts/ai/fastkillpcs.src` |
| M | `scripts/ai/firebreather.src` |
| M | `scripts/ai/formationkillpcs.src` |
| M | `scripts/ai/formationleader.src` |
| M | `scripts/ai/gambler.src` |
| M | `scripts/ai/glutton.src` |
| M | `scripts/ai/goodcaster.src` |
| M | `scripts/ai/helppcs.src` |
| M | `scripts/ai/highpriest.src` |
| M | `scripts/ai/humuc.src` |
| M | `scripts/ai/immobile.src` |
| M | `scripts/ai/instakillguard.src` |
| M | `scripts/ai/kappa.src` |
| M | `scripts/ai/killany.src` |
| M | `scripts/ai/killpcs.src` |
| M | `scripts/ai/killpcsclock.src` |
| M | `scripts/ai/ladenanimal.src` |
| M | `scripts/ai/legendaryhunter.src` |
| M | `scripts/ai/listener.src` |
| M | `scripts/ai/loke.src` |
| M | `scripts/ai/main/barracoon.inc` |
| M | `scripts/ai/main/chaoskillpcsloop.inc` |
| M | `scripts/ai/main/dumbkillpcsloop.inc` |
| M | `scripts/ai/main/killpcsloop.inc` |
| M | `scripts/ai/main/mainloopbarker.inc` |
| M | `scripts/ai/main/mainloopcat.inc` |
| M | `scripts/ai/main/mainloophelp.inc` |
| M | `scripts/ai/main/mainloopmeek.inc` |
| M | `scripts/ai/main/npcinfo.inc` |
| M | `scripts/ai/main/vortexloopkill.inc` |
| M | `scripts/ai/meek.src` |
| M | `scripts/ai/menogguard.src` |
| M | `scripts/ai/merchant.src` |
| M | `scripts/ai/mimickillpcs.src` |
| M | `scripts/ai/newbiemultikillpcs.src` |
| M | `scripts/ai/noble.src` |
| M | `scripts/ai/performer.src` |
| M | `scripts/ai/person.src` |
| M | `scripts/ai/poisonkillpcs.src` |
| M | `scripts/ai/quagkillpcs.src` |
| M | `scripts/ai/rikktor.src` |
| M | `scripts/ai/rockthrower.src` |
| M | `scripts/ai/setup/animalsetup.inc` |
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/criersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/modsetup.inc` |
| M | `scripts/ai/setup/nameoption.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| M | `scripts/ai/sheep.src` |
| M | `scripts/ai/slime.src` |
| M | `scripts/ai/soulwhisperer.src` |
| M | `scripts/ai/spellkillpcs.src` |
| M | `scripts/ai/spiderlord.src` |
| M | `scripts/ai/spiders.src` |
| M | `scripts/ai/stormkillpcs.src` |
| M | `scripts/ai/sum.src` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/ai/thor.src` |
| M | `scripts/ai/throwkillpcs.src` |
| M | `scripts/ai/titlemaster1.src` |
| M | `scripts/ai/townguard.src` |
| M | `scripts/ai/townperson.src` |
| M | `scripts/ai/triwolf.src` |
| M | `scripts/ai/vanityvendor.src` |
| M | `scripts/ai/vortexai.src` |
| M | `scripts/ai/waterdragonking.src` |
| M | `scripts/ai/wolf.src` |
| M | `scripts/console/about.src` |
| M | `scripts/console/shutdown.src` |
| M | `scripts/control/lockchests.src` |
| M | `scripts/control/skilladvancerequip.src` |
| M | `scripts/control/skilladvancerunequip.src` |
| M | `scripts/control/trashControl.src` |
| M | `scripts/control/wordofpowergate.src` |
| M | `scripts/include/all.inc` |
| M | `scripts/include/anchors.inc` |
| M | `scripts/include/attributes.inc` |
| M | `scripts/include/classes.inc` |
| M | `scripts/include/client.inc` |
| M | `scripts/include/constants.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dismount.inc` |
| M | `scripts/include/drinkpotion.inc` |
| M | `scripts/include/furnituredeed.inc` |
| M | `scripts/include/holdmonster.inc` |
| M | `scripts/include/housecheck.inc` |
| M | `scripts/include/housetravel.inc` |
| M | `scripts/include/housing.inc` |
| M | `scripts/include/itemutil.inc` |
| M | `scripts/include/magicbind.inc` |
| M | `scripts/include/managers.inc` |
| M | `scripts/include/mrcspawn.inc` |
| M | `scripts/include/NameChecker.inc` |
| M | `scripts/include/namingbyenchant.inc` |
| M | `scripts/include/nohealing.inc` |
| M | `scripts/include/npccast.inc` |
| M | `scripts/include/npccastspells.inc` |
| M | `scripts/include/npcdifficulty.inc` |
| M | `scripts/include/omegacache_utils.inc` |
| M | `scripts/include/orchurt.inc` |
| M | `scripts/include/resourcemanager.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/include/townsfolk.inc` |
| M | `scripts/include/townsfolkrace.inc` |
| M | `scripts/items/bladed.src` |
| M | `scripts/items/moongate.src` |
| M | `scripts/items/newbieGate.src` |
| M | `scripts/items/pvp.src` |
| M | `scripts/items/pvp2vs2.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/deathgate.src` |
| M | `scripts/misc/dressme.src` |
| M | `scripts/misc/logoff.src` |
| M | `scripts/misc/logon.src` |
| M | `scripts/misc/npcdoor.src` |
| M | `scripts/playermanager.src` |
| M | `scripts/start.src` |
| M | `scripts/textcmd/admin/colorrect.src` |
| M | `scripts/textcmd/admin/deathgate.src` |
| M | `scripts/textcmd/admin/destroyomegacache.src` |
| M | `scripts/textcmd/admin/dress.src` |
| M | `scripts/textcmd/admin/dyerect.src` |
| M | `scripts/textcmd/admin/gcmds.src` |
| M | `scripts/textcmd/admin/removerper.src` |
| M | `scripts/textcmd/admin/resetpw.src` |
| M | `scripts/textcmd/admin/setname.src` |
| M | `scripts/textcmd/admin/status.src` |
| M | `scripts/textcmd/coun/goob.src` |
| M | `scripts/textcmd/coun/home.src` |
| M | `scripts/textcmd/coun/jail.src` |
| M | `scripts/textcmd/coun/light.src` |
| M | `scripts/textcmd/coun/notes.src` |
| M | `scripts/textcmd/coun/page.src` |
| M | `scripts/textcmd/coun/privs.src` |
| M | `scripts/textcmd/coun/refreshme.src` |
| M | `scripts/textcmd/coun/releaseinfo.src` |
| M | `scripts/textcmd/coun/resme.src` |
| M | `scripts/textcmd/coun/visit.src` |
| M | `scripts/textcmd/gm/chatglobaltimeout.src` |
| M | `scripts/textcmd/gm/createtourneybag.src` |
| M | `scripts/textcmd/gm/getobjproperty.src` |
| M | `scripts/textcmd/gm/raiserect.src` |
| M | `scripts/textcmd/gm/setobjproperty.src` |
| M | `scripts/textcmd/gm/setprop.src` |
| M | `scripts/textcmd/gm/silence.src` |
| M | `scripts/textcmd/player/arm.src` |
| M | `scripts/textcmd/player/cast.src` |
| M | `scripts/textcmd/player/chat.src` |
| M | `scripts/textcmd/player/clearmsglog.src` |
| M | `scripts/textcmd/player/hairshop.src` |
| M | `scripts/textcmd/player/hungry.src` |
| M | `scripts/textcmd/player/move.src` |
| M | `scripts/textcmd/player/movebag.src` |
| M | `scripts/textcmd/player/movebankcoin.src` |
| M | `scripts/textcmd/player/password.src` |
| M | `scripts/textcmd/player/prots.src` |
| M | `scripts/textcmd/player/suicide.src` |
| M | `scripts/textcmd/player/trashlb.src` |
| M | `scripts/textcmd/player/undressme.src` |
| M | `scripts/textcmd/player/where.src` |
| M | `scripts/textcmd/player/whereboat.src` |
| M | `scripts/textcmd/seer/bank.src` |
| M | `scripts/textcmd/seer/distance.src` |
| M | `scripts/textcmd/seer/findboat.src` |
| M | `scripts/textcmd/seer/info.src` |
| M | `scripts/textcmd/seer/mtele.src` |
| M | `scripts/textcmd/seer/npclist.src` |
| M | `scripts/textcmd/seer/tele.src` |
| M | `scripts/textcmd/seer/teleto.src` |
| M | `scripts/textcmd/seer/thawme.src` |
| M | `scripts/textcmd/seer/vault.src` |
| M | `scripts/textcmd/test/checksys.src` |
| M | `scripts/textcmd/test/householdmanager.src` |
| M | `scripts/textcmd/test/makestaff.src` |
| M | `scripts/textcmd/test/setglobal.src` |
| M | `scripts/textcmd/test/skillstest.src` |
| M | `scripts/textcmd/test/unloadcfg.src` |
| M | `scripts/textcmd/test/wipemods.src` |
| M | `scripts/util/repair.inc` |
| D | `config/cloths.cfg` |
| D | `config/colors.cfg` |
| D | `config/equip2.cfg` |
| D | `pkg/items/containers/include/insertSound.inc` |
| D | `pkg/items/containers/include/settings.inc` |
| D | `pkg/items/containers/include/useCorpse.inc` |
| D | `pkg/multis/staticHousing/include/coownerlayout.inc` |
| D | `pkg/multis/staticHousing/include/defaultlayout.inc` |
| D | `pkg/multis/staticHousing/include/friendlayout.inc` |
| D | `pkg/multis/staticHousing/include/ownerlayout.inc` |
| D | `pkg/multis/staticHousing/include/signSelectionFunctions.inc` |
| D | `pkg/multis/staticHousing/include/staticlayout.inc` |
| D | `pkg/multis/staticHousing/include/staticlayout_2.inc` |
| D | `pkg/opt/botanik/regrow.src` |
| D | `pkg/opt/botanik/treedeath.src` |
| D | `pkg/opt/decoratefacets/include/gump.inc` |
| D | `pkg/opt/lootlottery/include/storedamage.inc` |
| D | `pkg/opt/moongates/include/moongate.inc` |
| D | `pkg/opt/moongates/moongate/mmethodmoon.src` |
| D | `pkg/opt/moongates/moongate/nmethodmoon.src` |
| D | `pkg/opt/songbook/songdata.inc` |
| D | `pkg/std/help/help.inc` |
| D | `pkg/std/snooping/stealing.src` |
| D | `pkg/systems/oldadminpanel/pkg.cfg` |
| D | `pkg/systems/oldadminpanel/textcmd/admin/admin.src` |
| D | `pkg/systems/oldadminpanel/textcmd/test/testadminpanel.src` |
| D | `pkg/systems/oldmobedit/pkg.cfg` |
| D | `pkg/systems/oldmobedit/textcmd/admin/mobedit.src` |
| D | `pkg/systems/oldmobedit/textcmd/admin/newmobedit.src` |
| D | `pkg/utils/datafile/include/datafile_ex.inc` |
| D | `pkg/utils/itemUtils/include/canAccess.inc` |
| D | `pkg/utils/itemUtils/include/colors.inc` |
| D | `pkg/utils/itemUtils/include/desc.inc` |
| D | `pkg/utils/itemUtils/include/itemProps.inc` |
| D | `pkg/utils/itemUtils/include/itemUtil_ex.inc` |
| D | `pkg/utils/itemUtils/include/layers.inc` |
| D | `pkg/utils/itemUtils/include/offsets.inc` |
| D | `pkg/utils/itemUtils/include/toolWear.inc` |
| D | `pkg/utils/mdgumps/include/gumpCaching.inc` |
| D | `pkg/utils/mdgumps/include/playerSelectionGump.inc` |
| D | `pkg/utils/mdgumps/include/textConsts.inc` |
| D | `pkg/utils/security/include/attributesReport.inc` |
| D | `pkg/utils/security/include/commandReport.inc` |
| D | `pkg/utils/security/include/damageReport.inc` |
| D | `pkg/utils/security/include/speechReport.inc` |
| D | `scripts/ai/combat/clonecombatevent.inc` |
| D | `scripts/ai/combat/combatevents.inc` |
| D | `scripts/ai/combat/dgangercombatevent.inc` |
| D | `scripts/ai/combat/raidcombatevent.inc` |
| D | `scripts/ai/combat/raiderfight.inc` |
| D | `scripts/ai/main/animalsetup.inc` |
| D | `scripts/ai/main/criersetup.inc` |
| D | `scripts/ai/main/loot.inc` |
| D | `scripts/ai/main/lootblockers.inc` |
| D | `scripts/ai/main/mainloop.inc` |
| D | `scripts/ai/main/mainloopquestie.inc` |
| D | `scripts/ai/main/mainloopraider.inc` |
| D | `scripts/ai/main/mainloopslime.inc` |
| D | `scripts/ai/main/meanloop.inc` |
| D | `scripts/ai/main/setup.inc` |
| D | `scripts/ai/minstrel.src` |
| D | `scripts/include/alchemy.inc` |
| D | `scripts/include/animal.inc` |
| D | `scripts/include/buddies.inc` |
| D | `scripts/include/cfglogging.inc` |
| D | `scripts/include/change.inc` |
| D | `scripts/include/chaoseffects.inc` |
| D | `scripts/include/chests.inc` |
| D | `scripts/include/constants/anims.inc` |
| D | `scripts/include/constants/colors.inc` |
| D | `scripts/include/constants/facings.inc` |
| D | `scripts/include/constants/fonts.inc` |
| D | `scripts/include/constants/fxs.inc` |
| D | `scripts/include/constants/landtiles.inc` |
| D | `scripts/include/constants/layers.inc` |
| D | `scripts/include/constants/onhitscripts.inc` |
| D | `scripts/include/constants/sfxs.inc` |
| D | `scripts/include/constants/skillids.inc` |
| D | `scripts/include/createnpc.inc` |
| D | `scripts/include/creature_spellcast.inc` |
| D | `scripts/include/creatureRoutines.inc` |
| D | `scripts/include/datafile.inc` |
| D | `scripts/include/events.inc` |
| D | `scripts/include/fix.inc` |
| D | `scripts/include/listex.inc` |
| D | `scripts/include/multicommands.inc` |
| D | `scripts/include/multiutil.inc` |
| D | `scripts/include/names.inc` |
| D | `scripts/include/parsewords.inc` |
| D | `scripts/include/randomreg.inc` |
| D | `scripts/include/selchar.inc` |
| D | `scripts/include/skilllists.inc` |
| D | `scripts/include/spawn.inc` |
| D | `scripts/include/spawnpoint.inc` |
| D | `scripts/include/statmod.inc` |
| D | `scripts/include/std.inc` |
| D | `scripts/include/stringarrays.inc` |
| D | `scripts/include/tempmod.inc` |
| D | `scripts/include/uo_extend.inc` |
| D | `scripts/include/vetement.inc` |
| D | `scripts/include/weather.inc` |
| D | `scripts/items/frogpotion.inc` |
| D | `scripts/textcmd/coun/cwstone.src` |
| D | `scripts/util/buddies.inc` |
| D | `scripts/util/creature.inc` |
| D | `scripts/util/homeTurf.inc` |
| D | `scripts/util/lookForTrouble_AI.inc` |
| D | `scripts/util/loot.inc` |
| D | `scripts/util/potion_stuff.inc` |
| D | `scripts/util/spawn.inc` |

---

## Detailed Changes By Theme

### 1. Thieves: the weapon does the damage

Files involved:
- `pkg/systems/combat/include/hitscriptinc.inc`
- `pkg/packethooks/megacliloc/itemdata.src`

Notable functional changes:
- `CalcPhysicalDamage`, Throwing branch: removed the Thief multiplier `basedamage *= 1 + PoisonLevel( defender )` against a poisoned target (up to x7 at poison level 6).
- In its place a player Thief gets `ClasseSmallBonusByLevel( max( 0, level-3 ) )`: x1.15 / x1.30 / x1.45 at class level 4 / 5 / 6. Rangers and Mystic Archers have the same bonus in the Archery branch. It applies against monsters and players.
- The debug line "Poison Bonus" is now "Class Bonus".
- `Calcdamage` in `itemdata.src` (the weapon tooltip) has the same bonus. It had left the poison multiplier out, because a tooltip has no target.
- Unchanged: the poison itself (`processpoisonmod.src`), its x5 against monsters, and the skill bonus of average( Throwing, Tactics ) * 0.007.

Expected impact:
- A thief's hit depends on the weapon, skills, DEX and class level, not on the target being poisoned. Poison only adds its ticks.
- With a plain weapon, hits on poisoned targets are smaller than before.

### 2. Throwing weapons: 10% more damage, five faster

Files involved:
- `pkg/systems/combat/include/hitscriptinc.inc`
- `pkg/packethooks/megacliloc/itemdata.src`
- `pkg/systems/combat/config/itemdesc.cfg`

Notable functional changes:
- Throwing branch, players only: `basedamage *= 1.10` after the DEX term, in the hit formula and in the tooltip. NPCs that throw are not changed.
- Speed of the throwing dagger, executioner's axe, cleaver, hatchet and short spear: plain and Mystical 45 to 50 (+11%), Swift and Stygian 60 to 66 (+10%). 20 entries.
- Speed and not dice: the gain is the same at every quality and damage mod, and it works on weapons that already exist.

Expected impact:
- Existing weapons change as well. A Powerplayer gets the 10% and the faster swings too, but not the Thief bonus of section 1.
- Measured on a copy of the server, damage per second of one level 6 Thief with Stygian weapons of Devastation, 39 per second from poison included. The bosses were frozen and did not fight back; 30 second rounds, one per weapon, so gaps of 2 to 3% mean nothing.

| Weapon | Putrefier, slayer | Putrefier, no slayer | Spider Lord, slayer | Spider Lord, no slayer |
|---|---|---|---|---|
| Skull Glaive (2nd version) | 394 | 217 | 252 | 148 |
| Skull Glaive | 388 | 217 | 256 | 146 |
| Short Spear | 363 | 201 | 238 | 137 |
| Large Battle Axe | 355 | 199 | 235 | 138 |
| Dagger | 352 | 197 | 234 | 136 |
| Ornate Axe | 347 | 193 | 223 | 130 |
| Battle Axe | 344 | 188 | 221 | 133 |
| Executioner's Axe | 344 | 194 | 230 | 133 |
| Hatchet | 340 | 187 | 224 | 130 |
| Cleaver | 339 | 188 | 223 | 130 |
| Throwing Axe | 338 | 188 | 222 | 129 |
| Sai | 335 | 187 | 220 | 129 |
| For comparison: a warrior, Swift Katana | 554 | 279 | 343 | 172 |
| For comparison: a second fighter, Swift Bokuto | 412 | 206 | 253 | 126 |
| For comparison: an archer, Stygian Fire Bow | 378 | 190 | 231 | 115 |

### 3. Throwing weapons roll magic in loot

Files involved:
- `pkg/systems/combat/config/enchantableitems.cfg`
- `scripts/include/starteqp.inc`

Notable functional changes:
- All 48 throwing weapons (12 plain, 12 Mystical, 12 Swift, 12 Stygian) are in Group 1. They were left out on purpose in 3.1.6, because a damage mod was multiplied by the poison level; section 1 removes that reason.
- `config/nlootgroup.cfg` already dropped them. Their chances changed later, see section 26.
- `starteqp.inc`: comment only. `ParagonChestBaseItem` skipped the throwing weapons because they were not in the file, and can pick them now.

Expected impact:
- Throwing weapons drop with damage mods up to +30 and as slayers, at about the rate of other weapons. 150 Putrefiers and 150 Spider Lords killed on the copy: 367 throwing weapons, 315 with a damage mod (86%; other weapons 82%), 31 slayers, best +30.
- Weapons that dropped before the patch stay as they are.

### 4. Throwing set to 0 by the hourly cap check

Files involved:
- `pkg/opt/capper/capper.src`

Notable functional changes:
- An old 49-slot `pScrollMatrix` has no slot for Throwing. `SKILLCAP + matrix[slot]` gave an error as the cap, and the check set the skill to 0. The slot is read through `CInt` now, so a missing slot counts as no bonus.
- 12 beta characters have such an old list.

Expected impact:
- Those characters keep Throwing up to the normal cap. Skill already lost is not given back.

### 5. Bosses keep their shield after a restart

Files involved:
- `scripts/control/skilladvancerequip.src`

Notable functional changes:
- The class check for prohibited gear is for players only (`!who.npctemplate`). The script runs again for all worn gear when the world loads, and refused the shield (Shield20) of the three bosses with the CProp `IsMage`: Argentyr, Aurelian and Zorgathrax.

Expected impact:
- The three bosses keep their shield, and the "not equippable" messages at start are gone.

### 6. Played time

Files involved:
- `scripts/include/onlinetime.inc` (new)
- `scripts/playermanager.src`, `scripts/misc/logoff.src`, `pkg/multis/staticHousing/logoff.src`, `pkg/opt/timer/timers.src`

Notable functional changes:
- `staticHousing/logoff.src` read `logontime`; the property is `#logontime`. Every logout added the whole game clock to `onlinetimer`, until the total overflowed to a negative number. That script no longer counts.
- `StartOnlineTime( who )` at login sets `#onlinesince`; `CountOnlineTime( who )` adds the time since the last count and moves the mark, so no time is counted twice. `misc/logoff.src` counts at logout.
- The old totals can't be repaired: `onlinetimer` starts from 0 once per character (CProp `OnlineTimerReset`), and `decaylongcountat` is erased with it.
- `timers.src` uses the same function. `pkg/opt/timer` itself is still switched off (`Enabled 0`).
- The activity log line at logout has the real login time and session length.

Expected impact:
- No player-visible effect. `onlinetimer` is correct from the first login after the patch.

### 7. Small guards

Files involved:
- `pkg/items/deed/deed/use.src`
- `pkg/std/spells/meteor_swarm.src`

Notable functional changes:
- `BuildItem`: `GetStandingHeight` gives an error where nobody can stand, and the parts were then placed at a wrong height. A player is refused with "You cannot place this there!" and keeps the deed; staff build at the height of the tile they picked.
- `cast_meteor`: stops when the target is gone, which happens when the weapon hit that set off the spell also killed it.

Expected impact:
- No add-on at a wrong height, and fewer script errors in the log.

### 8. Include cleanup

The full record, with every deleted file, is `ainotes/include-cleanup-fixlog-20261223.md`, and the line changes are in the `.diff` next to it.

Files involved:
- Deleted: `pkg/systems/oldadminpanel`, `pkg/systems/oldmobedit`, `pkg/std/snooping/stealing.src` and the include files nothing used
- New shared files: `pkg/multis/house/include/signcommon.inc`, `scripts/ai/combat/soulwhispererfight.inc`, the seven `scripts/ai/combat/close_*.inc`, `scripts/ai/main/vendortraining.inc`, `scripts/ai/main/walkhome.inc`, `pkg/items/LifeStones/include/lifestone.inc`, `pkg/items/keys/include/keyringgump.inc`, `pkg/opt/moongates/include/justteleported.inc`
- The scripts that only lost an unused `include` line, or got a `:package:file` path instead of a `../` one

Notable functional changes:
- `multihouse_settings.inc` no longer calls `UnloadConfigFile` on every use. After an edit of `:house:settings`, use `.unloadcfg`.
- The deed, custom and static house signs share 15 functions in `signcommon.inc`.
- `mmethodmoon.src` and `nmethodmoon.src` were copies of `methodmoon.src`; the two gates use that one.
- `grabblocker` and `grabloot` are gone with `ai/main/loot.inc`, `ai/main/lootblockers.inc`, `imalooter` and the `#NoNpcLooting` line in `start.src`, which had switched monster looting off on every start anyway. The Humuc keeps its own `grabloot`.
- `starteqp.inc` no longer sets `SCRIPTOPT_NO_RUNAWAY` for every script that includes it. `.spawnplans`, `.aslist`, `.aserrorall` and `.testarena` set it themselves. Other scripts that run too long show up in `log/script.log` now.

Expected impact:
- No player-visible effect.

### 9. A dead rider's client forgets the mount

Files involved:
- `scripts/include/forgetmount.inc` (new)
- `scripts/misc/chrdeath.src`, `pkg/opt/alryc/textcmd/test/clearmount.src`

Notable functional changes:
- Death moves the mount item to the corpse before `Dismount()` destroys it. TazUO clears `Mobile.Mount` only when the item is removed while it is still on the mobile, so the record stayed. `IsMounted` has a check for a dead player, so the riding pose and speed came back with the resurrection.
- `ClientForgetMount( who, mount := 0 )` sends that player's own client 0x2E (the mount on layer 0x19) and then 0x1D for the same serial. `chrdeath.src` calls it before `Dismount()`.
- `.clearmount` calls it with a stand-in serial, when no mount is left on the player.
- The fault itself is in TazUO: PR #923 fixed it on 2026-08-08 and PR #928 took half of that out the same day. Reported as PlayTazUO/TazUO issue #1327. The 3.0.7 changelog credits the core update for this fix; that was wrong.

Expected impact:
- A resurrected player walks. Nothing changes for the walking pet the mount leaves behind.

### 10. Calm animals are neutral

Files involved:
- `config/npcdesc.cfg`

Notable functional changes:
- 84 templates of slayer type Animal went from `alignment evil` to `neutral`, with `Karma 0`; Fame is unchanged. They are the ones that run `animal`, `barker` or `ladenanimal`: they flee, and fight back only when hurt.
- 12 more went from `good` to `neutral`, with `Karma 0`: `clydsdale`, `palomino`, `boura`, `capybara`, `rainbowostard`, `Guarddog` and the dogs `russianterrier`, `saintbernard`, `greatdane`, `malamute`, `newfoundland`, `rottweiler`.
- `unicorn`, `heavenlyostard` and `heavenlyfrenziedostard` have `KarmaLoss 2000` and `FameLoss 800`, `kirin` 250 and 100; all four were 0, so killing one gave fame.
- Left evil: `babydoomrabbit`, `doomrabbit`, the Omega mounts `dllama` and `dhorse`, `stormwolf`, `giantbeetle2`, `frostmite`, `tarantula`, `serpentinedragon`, the four `horseelemental*`, and every animal with an attacking AI.

Expected impact:
- No karma for killing them, and their names show in the neutral colour. A player's holy bolt still harms them: it treats neutral like evil.

### 11. The placement window of a deed

Files involved:
- `pkg/items/deed/deed/use.src`
- `pkg/items/deed/built/carpentryMusicStand.cfg`, `pkg/items/deed/built/carpentryDartBoard.cfg`

Notable functional changes:
- The row was `multiplier % 4`, so choice 5 and up were drawn over the first four. Every choice has its own row and the window grows with them. `"Facing " + multiplier + 1` was joined as text ("Facing 01"); it is the row number now.
- A `Build` block can have a `Label`, which is shown instead of South/East/North/West; the window is 50 wider then. The music stand and dart board have one for each choice.
- The four cardinal choices of the music stand were in the wrong order: the real pairs are 0x0EB5/0x0EB7 (with music) and 0x0EB6/0x0EB8 (without).

Expected impact:
- All eight stands and six boards can be told apart and picked.

### 12. Omega Caches in static houses

Files involved:
- `scripts/include/omegacache_utils.inc`, `pkg/opt/omegacache/omegacache.inc`, `pkg/opt/omegacache/cachestore.inc` (new)
- `pkg/opt/omegacache/placecache.src`, `pkg/opt/omegacache/destroycache.src`, `scripts/textcmd/admin/destroyomegacache.src`
- `pkg/multis/staticHousing/include/housereset.inc`, `pkg/multis/staticHousing/sign/use.src`

Notable functional changes:
- A static house has no multi, so `who.multi` was 0 and the deed was refused. Its sign stands in for the house now: `houseserial` on the cache, `numomegacache`/`maxnumomegacache` and the DataFile `house_<serial>` all use the sign's serial. `IsStaticOmegaCacheHouse( house )` tells the two apart.
- `GetMaxOmegaCacheSlots( house )`: a static house goes by `MaxSecures`, 0-4 = 1, 5-19 = 2, 20 and up = 3. Every other house still uses `GetMaxOmegaCacheForHouse( objtype )`.
- `ListPlacedOmegaCaches( house )` replaces three separate loops over `house.items`. It counts only caches that carry this house's serial.
- `FindAccessibleContainer`, `ValidateDepositTarget` and `ValidateWithdrawDestination` ask `IsInOmegaCacheHouse` and `IsThingInOmegaCacheHouse`, which use the sign's footage for a static house. Crafting, alchemy, `.cache` and `.cachecount` follow from that.
- `FindAccessibleContainer` lists only caches (`ListItemsNearLocationOfType`), because it no longer returns early for a player who stands in no house multi.
- `MayUseSecureAround` also knows `:statichousing:securecontainer/staticSecureCont` and its `SecuredLevel` ("O" owner, "C" co-owners).
- `placecache.src` checks the rights and the free slots a second time after the direction menu, for every house type. Two people placing at once could go over the limit. A static house that is for sale or being emptied is refused.
- Giving up, decay and removal by staff: `STH_PackCache` moves the store to escrow stack by stack, each stack debited and created in one critical step, then turns the cache into its deed. If something is left the cache stays and is tried again with the rest of the house. Leases of a running craft are dropped. An entry whose objtype no longer exists is deleted with a line in `pol.log`.
- `cachestore.inc` holds the debit and recreate functions, moved out of `omegacache.inc` unchanged, so the static house scripts do not need the window code.

Expected impact:
- Caches work in static houses. In other houses only the second check when placing is new.

### 13. Boats

Files involved:
- `pkg/multis/boat/boat/use.src`, `pkg/multis/boat/include/boatHelpers.inc`, `pkg/multis/boat/multi/listener.src`
- `pkg/items/containers/config/itemdesc.cfg`, `pkg/items/keys/include/key.inc`
- `scripts/ai/main/mainloopbarker.inc`, `scripts/ai/main/mainloopcat.inc`

Notable functional changes:
- Row boat: the owner was put on tile (1,1), the side of the hull. Nothing can be stood on there, so the engine did not count them as aboard and the boat left without them. It is (0,0) now, the middle seat.
- Cargo hold: `GetPreferredHoldOffset` was a fixed 3 or 4 tiles east of the wheel, right only for a ship facing east. It counts towards the bow now (`GetPreferredHoldSpot`). `MoveMisplacedHold` puts existing holds on the deck when the ship's listener starts.
- Script-made cargo holds (Orc, Gargoyle, Tokuno) are `0x303D8` (`boatcargohold`) now and cannot be moved. They were `0x1F01A`, which the engine loads as a built-in ship part at start and then refuses to register, so after any restart the ship sailed off without its hold. Players could also pick the whole hold up. `ConvertOldHold` swaps an existing one when the ship's listener starts and keeps the contents and the lock. `KP_HasKeyToHold` lists the new type.
- `GetMobileBoat` loops over `boat.mobiles`. It searched near the ship with `ListMobilesNearLocation`, which missed anybody 19 or more above the water, more than 12 tiles from the middle, or hidden, so the ship stopped after every tile.
- Wild animals (`barker` and `cat`) make their greeting noise at most once every 10 seconds. At a ship move the engine compares the old position of a player with the new one of the animal, so anybody exactly at the edge of its range (5 tiles) entered it again at every step. Measured on a test shard before the change: 175 noises in 81 ship moves with nobody walking.

Expected impact:
- Nobody is left behind by a row boat, holds stand on the deck and stay with the ship after a restart, and ships keep sailing. Animals on deck are no longer noisy the whole trip.

### 14. Trapped boxes and Dispel

Files involved:
- `pkg/std/spells/magictrap.src`, `pkg/std/tinkering/tinkeringfunctions.inc`, `pkg/std/traps/traps.src`
- `pkg/std/spells/dispel.src`

Notable functional changes:
- `Trap_Type` was stored as text, which matched none of the numbered cases in `traps.src`, so every trap ended in "You narrowly avoid the trap!". It is stored as a number, and `traps.src` reads old boxes with `CInt`.
- `dispel.src` multiplied by the Mage class bonus after `ModifyWithMagicEfficiency` had already done so. The second one is gone, for summoned and animated creatures. The Paladin bonus stays; it is not in that function.

Expected impact:
- Traps go off. Summons can resist a Mage's Dispel.

### 15. Loot lists

Files involved:
- `config/nlootgroup.cfg`

Notable functional changes:
- Loot groups 202 and 302 asked for the item group `MagicWeapon`, which does not exist; it is `MagicWeapons`. Group 302 fills one in five of the chests placed by spawnpoints and area spawners, so those never held magic weapons. No NPC uses 202 or 302.
- `MassShuriken` and `ArtisansHammerofSignus` are out of `GMWeapon`: neither item exists any more, so a roll on one of them gave nothing.
- Every loot group an NPC template asks for exists. Templates without one are mounts, summons, townsfolk, helpers, and four first forms (`kappa`, `theratking`, `phoenix`, `emberphoenix`) whose second form carries the loot.

Expected impact:
- A few more magic weapons from chests.

### 16. One fight file and one main loop

Files involved:
- `scripts/ai/combat/fightcore.inc` (new), `fight.inc`, `chaosfight.inc`
- `scripts/ai/main/killpcsloopcore.inc` (new), `killpcsloop.inc`, `chaoskillpcsloop.inc`

Notable functional changes:
- `fight.inc` and `chaosfight.inc` were two copies that had drifted apart, and so were the two main loops. The code is in the two `core` files now; the old names set one constant and include it, so no AI script had to change.
- `FIGHT_LOOKS_AGAIN` (chaos 1): now and then the monster drops its target and looks for another. `LOOP_CALM_IN_SAFE_AREA` (chaos 1): in a safe area it attacks nobody who comes near, but answers a hit.
- The chaos scripts gain what only the other copy had: rival sides (`Feud`), flying up to a target (`Flies`), monsters marked `NPCAttack`, and no console error when the target vanishes during a step. No chaos template uses the first two today.
- `dumbkillpcsloop.inc` and the animal loops are not part of this.

Expected impact:
- No direct gameplay change expected.

### 17. Snooping, stolen goods, carving, wand of identification

Files involved:
- `pkg/std/snooping/snooping.src`, `pkg/std/stealing/stealing.src`, `scripts/items/bladed.src`, `pkg/opt/shilitems/wandofid.src`

Notable functional changes:
- Snooping added its bonus (skill / 10, plus 4 for a Thief) to a roll that had to be low, so skill lowered the loot. The bonus raises each item's chance by that many percent now.
- A stolen item keeps only the `stolen` property (merchants pay half for it). The other marks differed from one victim to the next and kept stacks apart.
- `bladed.src` asked `IsFish` about the picture number, which fits 13 of the 98 fish. It asks the item itself now.
- The wand of identification says "That's not an item!" for a creature; the reach check in front of it answered first.

Expected impact:
- Better snooping pays off, stolen goods stack, and every fish can be carved.

### 18. Staff command `.gospot`

Files involved:
- `pkg/opt/alryc/textcmd/test/gospot.src` (new), `pkg/opt/alryc/config/itemdesc.cfg`, `config/command_synopses.cfg`

Notable functional changes:
- `.gospot` puts a flag, invisible to players, where `.go` should arrive in the region you stand in; `list` and `remove` manage the flags. It does not change `.go` by itself.

Expected impact:
- No direct gameplay change expected.

### 19. Monster scripts that ended in a long fight

Files involved:
- `scripts/ai/combat/fightcore.inc`

Notable functional changes:
- Every change of target nests `Fight`, `post_combat` and `look_around` once more, and the engine ends a script at `MaxCallDepth` (100). After about 31 changes in one fight the monster had no script left and stood there until a restart.
- `Fight` restarts the monster's script when the call depth is over 60, with the short start `flee()` already uses, so health, gear and name stay as they are.

Expected impact:
- Monsters and bosses keep fighting, however long it takes.

### 20. Faults from the Ranger, Powerplayer and Bard tests

Files involved:
- `scripts/ai/tamed.src`, `scripts/ai/animaltrainer.src`, `scripts/include/npccast.inc`
- `pkg/std/training/archery_butte.src`, `pkg/std/fishing/magicfish.src`
- `pkg/std/cooking/eat.src`, `cooking.src`, `cookspots.inc` (new), `itemdesc.cfg`
- `pkg/opt/versebook/explode_corpse.src`, `pkg/opt/versebook/include/versefunctions.inc`, `pkg/opt/songbook/songofsalvation.src`
- `scripts/include/spelldata.inc`

Notable functional changes:
- **Pets.** `EVID_ALL_GUARD_CMD` set `guarding` but not `following`, so the pet stood still and dropped the order beyond 15 tiles. The three `following` lines of ZH2.5 are in now, `Guard()` included. "Come" clears `following` and `guarding`; said during a fight it sets `comecalled`, so `Fight()` does not bring the old target back (`FollowAfterFight()`). `AllCommand()` no longer sends the order to the pet itself twice.
- **Casting pets** (from ZH2.5 1.1.6). The caster branch of `Fight()` tests `#lastbreath`, so a tamed caster waits 2 seconds after a spell; it tested `nextbreath`, which nothing sets there, and could cast on every turn. `castspell()` charges mana for the special spells of a tamed caster (`PaysForSpecialSpells()`, `NpcSpecialSpellManaID()`): Phoenix, Phoenix Reborn and Water Dragon. Wild monsters still cast those for free.
- **Butte.** The ammunition, swing and flying picture come from the weapon's own `ProjectileType`, `Anim` and `ProjectileAnim`; three weapon types were hard-coded. Arrows and bolts still come back by half, other ammunition does not. `NonConsumingProjectile` weapons need none.
- **Cooking.** Wine (recipe 62), green tea (69) and the pitcher of cider (72) had no ingredient whose script is `cooking`. Green tea leaves use it now. Grapes (0x09D1) and apples keep `eat`, which asks "Eat it" or "Cook with it" when the rest of the recipe is in the pack and a fire or oven is next to the player. The fire and oven search moved from `cooking.src` to `cookspots.inc`. `cooking.src` unpacks its first parameter when it is an array, because `Run_Script()` hands both values over as one.
- **Bard.** Corpse Distention skips its own caster; `SmartSongAoE` is unchanged, since other verses use it. Song of Salvation checks the lost health after the wind-up instead of before it. `InterruptedPlaying()` checks for death first.
- **Scrolls.** `TryToCast()` checks the hands before it clears the casting options when a scroll is used, so `ScrollSpellReachedCast()` keeps the scroll. The check is one function now, `HandsBlockCasting()`.
- **Texts.** `SendBoostMessage()` shows minutes with one decimal at most. The buff scrolls from fishing no longer say "dex fish".
- **Animal trainer.** Listens for "stable" within 3 tiles, in any letters. Buying, selling and training still need the player next to the trainer.

Expected impact:
- Guarding pets keep up with the one they guard, and "come" brings a pet back for good.
- Tamed casters cast less often than before and can run out of mana.
- Every bow and crossbow trains at a butte, and three recipes can be cooked at last.
- Song of Salvation can be interrupted by damage, like the other songs.

### 21. Houses, boats and player vendors: faults from the test round

Files involved:
- `pkg/multis/house` (`multiSign`, `multiDeed`, `secureCont.src`, `include/househeight.inc` new), `pkg/multis/customhousing` (`include/housedeed.inc` new), `pkg/multis/staticHousing`
- `pkg/opt/guilds`, `pkg/opt/omegacache/omegacache.inc`, `scripts/include/housing.inc`, `omegacache_utils.inc`
- `pkg/items/containers`, `pkg/items/keys/include/key.inc`, `pkg/items/curtains/curtains`, `pkg/items/deed/deed/use.src`, `pkg/items/interiordecoratortool/decoratorpanel.inc`, `pkg/packethooks/doubleclick/doubleclick.src`, `pkg/packethooks/packethook/packethook.src`, `pkg/std/tinkering/itemdesc.cfg`
- `pkg/multis/boat` (`boat/use.src`, `multi/listener.src`, `config/worldWrap.cfg`), `whereboat.src`, `findboat.src`
- `pkg/systems/playervendor/playermerchant.src`, `askowner.src` (new)

Notable functional changes:
- **Permissions.** Six keys: `secure_view`, `secure_add`, `secure_remove`, `travel_recall`, `travel_gateto`, `travel_gatefrom`, on the sign as `perm_secview`, `perm_secadd`, `perm_secremove`, `perm_recall`, `perm_gateto`, `perm_gatefrom`. The old group permission still counts as all three, so nobody loses a right. `HouseSecureAccessAllowed()` takes the key as its third parameter. Guild ranks have the same six. Without `secure_remove`, a double-click on a non-container item in a secure is refused, and so is every target click on anything in it (`OnTarget` in `packethook.src`, the click counts as cancelled). So nobody crafts from a secure or casts on its contents with View only.
- **Custom house deed.** `housedeed.inc` puts a 0x14EF deed in the owner's bank (sign property `builtdeed`), at building or with the owner's next use of the sign. `changeOwner.src` accepts custom signs, and only the deed the sign knows. A transfer moves the deed first and is refused when it does not fit; demolishing and decay destroy it. Changing the owner by deed wipes the permission lists too.
- **Sign picture.** `GetSignPictures()` holds 64 pairs, one picture per facing. A static house gets its first picture back when it goes on sale.
- **Height.** `HouseHeight_WhyNot()` checks each part at its own spot: 20 above the floor below it, no roof tile between, not floating. `HouseHeight_NextStorey()` also stops it below the floor of the storey above. House boxes that end too low are raised once (`AreaRaised`).
- **Omega Cache.** `IsLastFilledOmegaCache()`: only the last cache of a house has to be empty to be removed.
- **Boats.** Dry dock also searches holds, deck items and the secures of the owner's houses. `KP_DestroyKeysForLockIDsInContainer()` destroys keys only; it used to destroy a box with the same `LockID`, contents included. A new hold never contains a key. `KP_HasKeyToHold()` lets the holder of the boat key add and take without unlocking. World wrap has an entry for britannia_alt.
- **Player vendors.** `SendTextEntryGump` gets no answer when the client's window is closed with a right-click, so the vendor's script waited until the owner logged out. `AskOwner()` runs `askowner.src`, a normal window that answers when closed and closes after 60 seconds, as do the vendor's Yes and No windows.
- **Curtains, sconces, Turn Item, names.** See the fix log.

Expected impact:
- House owners decide exactly what a friend may do. Vendors keep listening. Ships have no spare keys lying about.

---

### 22. Random colours

Files involved:
- `scripts/include/randomhue.inc` (new)
- `pkg/opt/Events/include/bag.inc`, `pkg/opt/Events/textcmd/seer/createEventBag.src`, `pkg/opt/champspawns/include/rewards.inc`, `pkg/opt/shrinelords/shrinewindow.src`
- `scripts/ai/combat/soulwhispererfight.inc`, `pkg/opt/alryc/textcmd/test/createinbag.src`

Notable functional changes:
- `Random( 3000 )` was written when the client had 3,000 colours. Since patch 3.2.2 there are 5,997: 564 of the first 3,000 are empty slots that show as black, and our own colours start at 3001. So about one random colour in five was black, and ours never came up.
- `RandomHue( low, high )` picks from the whole table and skips the black slots. The list of black slots is in the include and has to follow `hues.mul`.
- The event, champion and shrine reward bags use every colour. The colour shared by the Soul Whisperer (or Sutek) and the bosses called up uses 3001 and up, and so does the chest of `.createinbag`.
- It also leaves out the colours in `config/badhues.cfg` (section 42).

Expected impact:
- Reward bags are no longer black by accident, and can have any colour of the client.

---

### 23. Gathering checks the real map tile

Files involved:
- `scripts/include/harvesttiles.inc` (new), `scripts/include/itemutil.inc`
- `pkg/std/lumberjacking/lumberjack.src`, `pkg/std/mining/mining.src`, `scripts/items/bladed.src`
- `pkg/std/fishing/fishing.src`, `pkg/std/fishing/fishing.inc`, `pkg/std/healing/cleanbandages.src`, `pkg/std/cooking/fillpitcher.src`, `pkg/opt/farming/seed.src`

Notable functional changes:
- Chopping, kindling, mining, fishing, cleaning bandages, filling pitchers and glasses, and planting seeds read the tile from the map: `IsRealTree()`, `RealCaveFloor()`, `IsRealWater()`, `IsWaterHolder()` and `IsRealDirt()`. The lists of trees, ore, water and dirt are the same as before.
- Trees, troughs, tubs and barrels placed as items still work. An item counts by its own picture and only where it stands.
- The tree is found at any height on the tile. The axe and the blade searched one and two steps up and down, and went on without a word when nothing was there; they say so now.
- One water check replaces the three copies of `check_for_water()`. `IsWater()` in `itemutil.inc` is about land tiles only now.
- A blade carves a corpse only when the item is a corpse.

Expected impact:
- Clicking a tile without a tree gives a message. No other change for normal play.

---

### 24. Element prizes of the Shrine Lords

Files involved:
- `pkg/opt/shrinelords/include/shrinepieces.inc`, `pkg/opt/shrinelords/shrinewindow.src`
- `pkg/systems/combat/config/itemdesc.cfg`, `scripts/include/itemutil.inc`

Notable functional changes:
- `ShrineSetData()` returns `prizes`, four single prizes per element with their label, picture and text, in place of `weapon`. The window shows a regular weapon, a ranged weapon, a shield, a cloak, the leather set and the plate set. One pick per full pentagram, as before. Stygian still gives its bag.

| Element | Regular weapon | Ranged weapon | Cloak |
|---|---|---|---|
| Water | War Fork (as before) | Harpoon, Archery, 4d6+25 | +4 dexterity |
| Earth | War Hammer (as before) | Halberd, reaches 2 tiles, 5d8+25 | +4 strength |
| Air | Radiant Scimitar, 4d6+25 | Bow (as before) | +4 dexterity |
| Fire | War Cleaver, 1d20+25 | Composite Bow, 4d6+35 | +4 strength |
| Shadow | Skull Axe, 4d6+30 | Skull Crossbow, 4d6+35 | +4 intelligence |
| Poison | Kryss (as before) | Throwing Dagger, 2d6+24, poison level 4 | +4 intelligence |
| Holy | Paladin Sword, 4d6+30 | Heavy Crossbow, 4d6+35 | +4 intelligence |

- 23 new items, 0x303D9 to 0x303EF. Every element has a shield like the one of Holy: armour 40 and 65% of its element, poison immunity level 4 for Poison.
- Every element has one colour: Water 4123, Earth 4183, Air 5681, Fire 5636, Shadow 5998, Poison 4716, Holy 4054. The plate of Shadow, Poison and Holy and the Holy shield have new pictures.
- The Fire Katana (0xf096) and the Shadow Pitchfork (0xf118) stay defined for their owners, but are no prizes any more.
- The new element plate (0xB923 to 0xB949) and kite shields were in none of the lists in `itemutil.inc`. They are in the plate, shield and metal lists now.
- **Needs the client:** colour 5998 is new in `hues.mul` (client update of 2026-12-24, the only slot that changed). Shadow items have no colour in an older client. The local `mul/hues.mul`, which is not in the repo, is still the one of 2026-12-22.

Expected impact:
- Four new kinds of choice at the Shrine Lords. Items already owned keep their picture and colour.
- Bards, Mages, Mystic Archers, Rangers and Thieves can't wear the new element plate any more. They never should have.
- The launcher notes ask players to delete `TazUO\ExternalImages` and start the launcher again: loose pictures in it (`gumps/61999.png` to `62026.png`) covered the women's paperdoll pictures of the Earth, Water and Fire plate. The client update has them under other numbers, but the old files stay until the folder is deleted.

---

### 25. 31 new weapons, and swords that slash

Files involved:
- `pkg/systems/combat/config/itemdesc.cfg`, `pkg/systems/combat/config/enchantableitems.cfg`
- `config/nlootgroup.cfg`, `config/animxlate.cfg`
- `scripts/include/classes.inc`, `scripts/include/itemutil.inc`

Notable functional changes:
- 31 weapons, each as plain, Mystical, Swift and Stygian: 124 entries. The numbers above the pictures are 0x303F0 to 0x3044D. All of them can be enchanted.

| Skill | One hand | Two hands |
|---|---|---|
| Swords | Radiant Scimitar, War Cleaver, Wakizashi, Elven Machete, Bone Harvester, Tachi, Bladed Whip (reach 2) | Rune Blade, Scythe |
| Fencing | Leafblade, Assassin Spike, Tanto, Skull Blade, Lance, Spiked Whip (reach 2) | Elven Spellblade, Bladed Staff (reach 2), Double Bladed Staff, Pike (reach 2), Javelin, Kama, Tekagi |
| Mace | Scepter, Diamond Mace, Skull Mace, Escrima, Barbed Whip (reach 2) | Wild Staff, Tessen, Nunchaku, Bo Staff |

- The Pike is called `PikeWeapon` inside, because a fish is called `Pike`. The plain Tekagi is 0x3043B; 0x27AB is the Omega one.
- They are in the `NormalWeapons`, `MagicWeapons` and `StygianShrine` lists. The plain ones have recipes, see section 30.
- The Wild Staff and the Bo Staff are in the weapon list of the Mage class.
- `animxlate.cfg`: `NewAnim9` of humans was 0, the punch, so every one-handed sword punched. It is `0 4` now, the slash. Bare hands and the Omega Tekagi moved to `Anim 0x1f` and still punch.

Expected impact:
- More kinds of weapons in loot, for all three melee skills.

---

### 26. Weapon chances in loot

Files involved:
- `config/nlootgroup.cfg`

Notable functional changes:
- The number behind an item is the chance that it drops once its line is picked; a miss gives nothing. In `NormalWeapons` and `MagicWeapons` it follows one rule now: average damage times speed of the plain weapon, the stronger the rarer. A Stygian weapon with speed 80 or more is one step rarer.
- On average a roll gives a weapon 65% of the time in `NormalWeapons` (was 70%) and 51% in `MagicWeapons` (was 57%).
- `StygianShrine` has 94 weapons instead of 63 and still always gives one.
- A new weapon has to get its number from the same rule.

Expected impact:
- A few weapons less in total, spread over 31 more kinds, so most of the old ones come up less often. No-Dachis, Tetsubos and Daishos come up about a quarter as often as before, Krysses a third, Fire and Ice Bows and Ornate Axes under half. Battle axes, staves, cleavers and most throwing weapons stay about the same.

---

### 27. Faults from the Economy, Magic items and Hirelings tests

Files involved:
- `pkg/opt/rituals/include/rituals.inc`, `pkg/opt/rituals/rituals/demonstration.src`
- `pkg/opt/crafterboost/refinement_gump.src`
- `pkg/opt/sunshine/itemdesc.cfg`, `pkg/opt/sunshine/silverhit.src`, `pkg/systems/combat/config/itemdesc.cfg`
- `pkg/std/begging/begging.src`, `pkg/std/snooping/snooping.src`, `pkg/systems/playervendor/commands/test/migratevendorstorage.src`
- `pkg/opt/warriorforhire/warrior.src`, `scripts/ai/merchant.src`, `pkg/items/commcrystals/commCrystal.src`, `pkg/opt/ArtifactSystem/artifact.inc`, `pkg/opt/townstones/tstone.inc`

Notable functional changes:
- **Rituals.** A number plus a missing config value is an error since the September core, so the chant ended at the first step without `Xmod` or `Ymod`. Both are read with `CInt()` now. `CheckRitualEquip()` looked for the oak staff in the second hand only; the young oak staff is in the first.
- **Refinement Generator.** `RefinementMaterialQuality()` gives Refining Alloy, Varnish and Compound and all Mending Oils the quality of their ingot, log or hide. They always came out at quality 1. What was made before stays as it is.
- **`Damage 1`** can't be read by the core, so the Silver Bow and the Wand of Wonders could not be created. The bow has the dice of an ordinary one (4d4+6), the wand `1d1`. `silverhit.src` left out the armour when it called `RecalcDmg()`, so the bow never did any damage either; it hits like an ordinary bow now.
- **Player vendors.** Begging, snooping and `.migratevendorstorage` knew only the human vendor. They ask `IsPlayerVendorNpc()` now.
- **Hireling.** After "stop" he looks every 5 seconds whether his master needs healing; it was every 4 minutes.
- **Merchants** do not buy items marked as made by staff when they are offered one by one either. The sell window left them out already.
- **Communication crystal.** Counts the linked receivers without the empty mark of a new crystal: the number shown was one low, and an 11th receiver was accepted.
- **Artifact box.** An empty store gives nothing instead of an error.
- **Townstones.** Mines are cities for the guards since 3.2.2, and are left out of the list of towns that can be run, like the test beds, Race Plaza, Prison of Alcatraz, the bank of Shandalaar and the places of The Dark Brotherhood (`TownCanBeRun()`).

Expected impact:
- Rituals can be finished again, good material gives good mending oil, and the Silver Bow does damage.

---

### 28. Doors and the way home for NPCs

Files involved:
- `scripts/misc/npcdoor.src`, `scripts/include/anchors.inc`

Notable functional changes:
- `npcdoor.src` handed the door script only the door, where it expects the user first, so no NPC ever opened one. It passes both now and leaves sound and closing to the door script. Left out: locked and secret doors, doors of player houses, and hidden monsters.
- `EnforceTownBounds()` used `CInt()` on the struct of `GetStandingHeight()`, which is 0. Townsfolk could not be put back in any town above height 0. `PlaceAtHome()` reads the height, and refuses a spot more than 10 above home.

Expected impact:
- Monsters follow through closed doors. Townsfolk who strayed go home.

---

### 29. Town adventurers

Files involved:
- `pkg/opt/townlife` (new package), `config/command_synopses.cfg`
- `pkg/opt/spawnpoint/include/nospawner.inc` (new), `pkg/opt/spawnpoint/spawnpoint.src`, `checkpoint.src`
- `pkg/opt/areaspawner/include` (`areaspawner.inc`, `areaspawnergump.inc`, `areaspawnerwindow.inc`, `spawnplans.inc`)

Notable functional changes:
- Adventurers walk between the bank, the tavern and the shops of a town, greet players, answer simple questions and talk with each other. They call a guard on whoever hits them, are never saved, and nothing they wear can be looted.
- 20 towns, 222 adventurers with all of them on: Khaz Darak, Shandalaar, Nexus, Hathor, Winterwyn, Faymoor, Mountain Town, Zento City, Dracham, Arcanus, Umbra, Luna, Wintercoast, Aelcoast, Sanctuary, Delmere, Icewind Ridge, Janacres, Royal City and Holy City. Each has its own network of stops in `towns.cfg`. `Race Any` = all races alike (Luna, Umbra, Aelcoast, Janacres, Zento City).
- Royal City (14 adventurers) and Holy City (10) have 22 stops each and are three quarters gargoyles. Zento City got six more stops. The stops of Umbra and Luna were worked out again after their shopkeepers moved (section 43). **When shopkeepers of a town move, its stops in `towns.cfg` have to follow.**
- Gargoyles: a race in `races.cfg` with 60 names. `TL_LooksBlock()` in `looks.inc` takes the outfit `<name>_gargoyle` when there is one, `TL_Piece()` the man's or the woman's piece. The guard they call is dressed the same way. The package's own `itemdesc.cfg` has 17 gargish plate pieces and weapons, plain items for these NPCs only.
- Horns 0x42ad to 0x42b1 are left out of `outfits.cfg`: they use the hair layer, so nobody with head horns can wear them.
- 1,046 lines in `talk.cfg` and 247 conversations in `scenes.cfg`. `TLA_SayFrom()` adds the lines of `<block>_<town>` and `<block>_<town>_<race>` to those of the block.
- Walking: they get past an open door that stands in the way, go around shopkeepers, and tell floors apart.
- `.townlife` (Administrator) opens a window with a row per town: number of adventurers, on, off, refresh and go, and the same for all towns at once (`include/townlifemenu.inc`). The typed forms `on`, `off`, `refresh`, `go`, `size <number>` and `list` do the same. **Off until staff switch a town on.**
- The package includes nothing from outside its folder.
- A template with `NoSpawner 1` can't be used by spawnpoints, area spawners or spawn plans (`SpawnerBarred()`). All templates of the package have it.

Expected impact:
- No direct gameplay change expected until a town is switched on.

---

### 30. Recipes for the new weapons, armor and clothes

Files involved:
- `pkg/std/blacksmithy/blacksmithy.cfg`, `blacksmithgump.inc`, `repair_table_use.src`
- `pkg/std/carpentry/carpentry.cfg`, `carpentry.src`, `pkg/std/tailoring/tailoring.cfg`, `tailoringfunctions.inc`, `pkg/std/tailoring/itemdesc.cfg`
- `pkg/opt/alryc/config/itemdesc.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/systems/combat/config/enchantableitems.cfg`
- `scripts/include/itemutil.inc`, `scripts/util/repair.inc`, `pkg/systems/crafting/include/craftingfunctions.inc`
- `pkg/opt/guilds/include/guildlists.inc`, `config/nlootgroup.cfg`
- `pkg/std/bulkorders/bulkorders.cfg`, `bulkorder.inc`

Notable functional changes:
- 53 weapon recipes, 49 in Blacksmithy and 4 in Carpentry. The numbers are ingots or logs @ skill.

| Category | Recipes |
|---|---|
| Weapons - Elven (Soulforge) | Machete 16@73, Radiant Scimitar 12@75, Leafblade 9@76, Assassin Spike 18@77, War Cleaver 17@80, Spellblade 15@81, Diamond Mace 10@82, Rune Blade 19@88, Ornate Axe 27@104 |
| Weapons - Skull and Bone (plus bones) | Bone Harvester 18@63, Skull Blade 10@68, Skull Axe 12@69, Skull Mace 13@72 |
| Weapons - Throwing | Hatchet 5@48, Cleaver 9@53, Executioner's Axe 11@55, Sai 7@62, Ornate Axe 5@63, Short Spear 11@65, Dagger 8@68, Axe 7@70, Battle Axe 7@72, Large Battle Axe 7@83, Skull Glaive 6@101 (plus bones) |
| Weapons - Tokuno | Wakizashi 15@45, Lajatang 11@55, Sai 9@57, Tanto 17@60, Kama 22@68, Tessen 18@71, Tachi 16@72, Nunchaku 24@73, Tekagi 14@82, Daisho 30@95, No-Dachi 24@150, Tetsubo 27@150 |
| Weapons - Whips (plus hides) | Barbed 15@53, Bladed 18@62, Spiked 11@63 |
| Existing categories | Pitchfork 20@45, Scepter 12@61, Javelin 17@67, Lance 18@69, Bladed Staff 16@70, Pike 17@71, Double Bladed Staff 22@76, Crescent Blade 23@77, Paladin Sword 11@80, Scythe 23@81 |
| Log: Weaponry (Carpentry) | Wild Staff 9@65, Escrima 6@67, Bo Staff 8@73, Bokuto 12@81 |

- 108 armor and clothing recipes: 30 in Blacksmithy (new categories Armor - Samurai 14 and Armor - Elven 10, two shields, three chain and ring pieces, Winged Plate Helm), 78 in Tailoring (new categories Samurai Armor 11, Ninja Clothes 9, Elven Armor 13, Tiger Fur Armor 8, Arcane Armor 5; the other 32 in the old ones).
- 104 of them were test clothing in `pkg/opt/alryc`. They moved to `pkg/systems/combat` (28 metal) and `pkg/std/tailoring` (76 leather and cloth) with the numbers of their family. The other 40 test pieces stay there: virtue, Dark Dragon, Chaos Reaver, event pieces and element cloaks have no recipe and are in no loot list.
- The new pieces are in the class, metal, wood and leather lists of `itemutil.inc`, in the hat and helm lists for Fortify, in the guild uniform list and in `enchantableitems.cfg`.
- Loot: 70 armor names in `NormalArmor`, 34 in `Clothes`. The nine shields stand in `NormalArmor` three times on purpose: they are 19% of the armor picks now, 18% before, and would have dropped to 7%. Every other older armor piece comes up about a third as often as before, an older piece of clothing about two thirds.
- "Weapons - Elven" and "Armor - Elven" need a Soulforge within 2 tiles, checked when the item is made. `NearASoulforge()` knows the standalone Soulforge (0x2DB0) now.
- Only the category "Bone Armor" gives the undead ward. Skull weapons and whips have a second material too and would have got it.
- A failure takes the same share of the second material as of the ingots. It took the number of ingots, so a failed whip could cost more hides than the recipe asks for.
- `CanRepairFrom()` in `repair.inc` finds the recipe by the picture or by the item type. Items whose picture has another number than their recipe (Tekagi, throwing weapons) were not found by the picture alone.
- Bulk orders: the elven weapons, the woodland, leaf and hide sets and the Elven Cloak are left out. `BOD_CanBeExceptional` never asks for an exceptional item from a blacksmith recipe at skill 150.

Expected impact:
- At recipe skill 150 an exceptional comes about 1 time in 100 finished pieces without skill gear, in any ingot. New Zulu ingots bring every recipe of skill 100 or more to the same odds.

---

### 31. The crafting window

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`, `pkg/systems/crafting/previewpieces.cfg` (new, generated)
- `pythonscripts/_gen_craft_preview_art_cfg.py`
- `blacksmithgump.inc`, `tailoringfunctions.inc`, `carpentry.src`, `tinkeringfunctions.inc`, `bowcraft.src`, `alchemyfunctions.inc`, `alchemyplus.inc`, `refinement_gump.src`

Notable functional changes:
- Categories and recipes are sorted by name; smelting keeps the order of the config file.
- When every category reads "Material: Category" (Carpentry, Tinkering), the menu lists the materials first (`CraftMenu_GetGroups()`).
- The last category and page of each craft are kept in the property `#CraftMenuSpot` until the server restarts.
- Every craft opens its menu again afterwards (`CraftMenu_StayOpen()`), not when the crafter died, logged out or moved. Moving is also how a loop is stopped.
- `CraftMenu_PackDefault()`: the material page starts with what the backpack holds, if that is enough for one item: the plain material first, otherwise the biggest pile the crafter is skilled enough for. If not, the old rules for backpack and Omega Cache decide.
- The preview of a deeded add-on draws every piece from its build config. The sizes are in `previewpieces.cfg`; run the Python script again after adding an add-on of several pieces, until then the preview shows one piece.

Expected impact:
- Same recipes and costs, fewer clicks.

---

### 32. Furniture deeds and looting

Files involved:
- `pkg/items/deed/built/smallTable.cfg`, `yewStyleTablePieces.cfg`, `rusticBench.cfg`, `shadowBanner.cfg`
- `pkg/opt/loot/antiloot.inc`

Notable functional changes:
- The small table and the yew-style table (East) and the shadow banner (South) had their two halves in each other's place. The halves of the rustic bench (South) stood side by side along the wrong axis: 0x0E52 is at 0 1 now instead of 1 0.
- `antiloot.inc` compared an unset RPer property with 0, which is never equal, so an RPer could loot a non-RPer. Both sides go through `CInt()` now, and looting is refused both ways.

Expected impact:
- Furniture that is already placed stays as it is until its owner takes it up and places it again.

---

### 33. Live review: spells, combat and creatures

Sections 33 to 38 are one round: faults known from the live shard were checked against this code, and 120 of them changed here. The list per item is in `ainotes/live-review-fixlog-20261224.md`.

Files involved:
- `scripts/include/spelldata.inc`, `npccast.inc`, `damages.inc`, `pvpcleanup.inc` (new), `dismount.inc`, `pkg/opt/summoning/processpoisonmod.src`, `summoning.src`
- `pkg/std/spells/massdispel.src`, `blade_spirit.src`, `vortex.src`, `pkg/opt/songbook/songofcloaking.src`, `pkg/opt/versebook/include/versefunctions.inc`, `pkg/opt/holybook/astralstorm.src`
- `pkg/systems/combat`: `manadrainonhit.src`, `staminadrainonhit.src`, `dualplanarscript.src`, `dualplanaronhit.src`, `trielementalonhit.src`
- `scripts/ai`: `tamed.src`, `humuc.src`, `menogguard.src`, `soulwhisperer.src`, `combat/soulwhispererfight.inc`, `townperson.src`, `main/vortexloopkill.inc`, `main/dumbkillpcsloop.inc`, `setup/modsetup.inc`, `setup/spellsetup.inc`
- `pkg/opt/spawnpoint`, `pkg/opt/champspawns/scripts/control.src`, `pkg/opt/warriorforhire`

Notable functional changes:
- **Interruption.** `TryToCast` compared the caster's health with itself. `HurtWhileCasting()` compares it with the last look, in every step of the wind-up, for players and for every spell except Recall and Gate, which keep their own rule. `PoisonTick()` adds up what poison took in `#PoisonLoss`, which is left out.
- **Mass Dispel** had `ClasseBonus` on top of `ModifyWithMagicEfficiency`. The second one is gone.
- **Summoning** asks `FindHouseAtSpot` instead of the multi under the tile, so static houses and courtyards count. This goes for NPC summons too.
- **Song of Cloaking** stamps `#InvisPid` and only reveals when the stamp is still its own. `SmartSongAoE` skips the pets of party members.
- **On-hit scripts.** The two drains run on `absorbed > 0`. `ApplyPlanarDamage` gets the attacker first. `trielementalonhit` rolls `Random( 3 )`, so the water spell can come up.
- **Holds after a restart.** Astral Storm and Wind's Breath mark a held NPC with `AbilityHeld` = 2, and `modsetup` lets it go at a full AI start.
- **Guild wars.** `damages.inc` compares the real guilds (`by_who.guild`, `who.guild`) instead of a property nothing sets.
- **Arena.** `PvP_ClearMatchState()` was in `logoff.src` only. `logon.src` calls it too, for a match cut off by a restart.
- **Pets.** "Stay" ends following and guarding, also when said in a fight. An attack order on the owner is obeyed idle or in a fight. `freetime` is copied on dismount while it lies in the future. The totem no longer resets its Dexterity mod, moves its items instead of making plain copies, and drops what it carries when released.
- **NPCs.** Castle guards fight (`ev.source`, tamed pets left out), and warn for two minutes. The Soul Whisperer's search lists hidden players, and it is named once. `ResProtection` is respected by the vortex and dumb loops. Ammunition is given at the first start only. A townsperson dresses once. `runrandom` of the hireling uses both axes.
- **Spawn points.** 100 tries for a spot, then the point is switched off with "Invalid spawning location". Item points stop as well. The number limit counts real spawns. The hours work with frequency 0 and past midnight. `.createspawntrigger` and `.forcespawnarea` remove the old tiles.
- **Champion altars** recount only creatures with their own `sAltarSerial`, on all heights, hidden ones too.
- **Hireling gear.** A swap that fails puts the old weapon back on. `WFH_EscrowCorpseGear` opens more packs when one is full, under one fee.

Expected impact:
- Casting while being hit is harder. Fewer things go wrong after a restart, and a spawn point can't hang the server.

---

### 34. Live review: planted trees

Files involved:
- `pkg/opt/botanik`: `awake.src`, `botanik.inc`, `harvest.src`, `maketree.src`, `felltree.src` (new); `regrow.src` and `treedeath.src` deleted
- `pkg/std/lumberjacking/lumberjack.src`

Notable functional changes:
- Fruit is worked out from the time since the last pick, one per `regrown` seconds up to `maxamount` (225 or 450 seconds in `tree.cfg`), so it needs no running script and survives a restart.
- `NextStage()` puts each size in place of the last. Banana trees reach their last size.
- `felltree.src`, started by the axe, removes every piece of a planted tree, or the three parts of a grapevine, after one question. It needs `PlacedBy`, so trees of the map and of staff are left alone.

Expected impact:
- A planted tree is worth keeping, and one that is in the way goes with one cut, by anybody.

---

### 35. Live review: items, crafting and merchants

Files involved:
- `pkg/systems/playervendor/playermerchant.src`, `scripts/ai/merchant.src`, `gambler.src`, `titlemaster1.src`
- `pkg/std`: `alchemy`, `blacksmithy`, `bowcraft`, `carpentry`, `healing/cleanbandages.src`, `herding/herd.src`, `inscription/inscription.src`, `musicianship`, `salvage`, `tailoring`, `tinkering`, `training/archery_butte.src`, `traps/traps.src`
- `pkg/opt`: `alchemyplus`, `christmas/giftopen.src`, `loot/lootgump.src`, `roleplaying`, `shilitems` (`itemdestroyer.src` new), `shrink`
- `scripts/control`: `skilladvancerequip.src`, `skilladvancerunequip.src`, `trashControl.src`; `scripts/include`: `itemutil.inc`, `namingbyenchant.inc`, `furnituredeed.inc`, `drinkpotion.inc`, `starteqp.inc`; `config/stacking.cfg`

Notable functional changes:
- **Vendor stock.** `StockItem` adds the amount to a stack that `CanStack` accepts, with `MergeStackAmount`, instead of building a new stack. `GiveBackToOwner` returns the rest to the pack or the owner's feet. The branch that hid the vendor for 90 seconds is gone.
- **Half cost.** Goods made in the half-cost hour carry `HalfCost`, and smelting, unstitching and salvaging give back half for them.
- **Full pack.** Presents, sand and ore, merchant gold and blackjack winnings go to the feet when the pack refuses them. `cleanbandages.src` makes the clean ones first.
- **Corpse window.** `LootCorpse` counts what could not be moved, says so, and leaves the window on. Hair and beard don't count.
- **Merchants** pay for what they took. The blackjack dealer pays out of its own gold, and an empty bet keeps the old one.
- **Potions** do nothing when the potion could not be taken. A pile on the ground runs one blast at a time (`#Exploding`). The Rebirth Potion checks the corpse again.
- **Kegs and vats** that are locked down ask `KegVat_MayTake`.
- **Scroll writing** makes its material request after the loop box.
- **Charged items.** Taking one off looks for another worn item with the same protection.
- **Names.** `RenamebySkill` turns a shield's 2 to 15 into the name levels 1 to 6. `IsLeatherEquipment` has shoes and masks again.
- **RPer start.** Bags for Paladin, Mystic Archer and Bladesinger, at the stone and in `.fixstartgear`. The hammer's bonus is stored where the skill code reads it. The food is a cooked fish steak.
- Savage Kin Paint is removed; its use script never existed.

Expected impact:
- Fewer lost items. Breaking down goods from the half-cost hour returns less.

---

### 36. Live review: guilds, towns and houses

Files involved:
- `pkg/opt/guilds/commands/player/guilds.src`, `guild_uniform.src`
- `pkg/opt/townstones`: `tstone.inc`, `citizens.inc`, `electionwatch.src`, `start.src`, `ondelete.src` (new), `resetpoll.src`
- `pkg/multis/house` (`include/recount.inc` new, `multiSign/control.src`, `multiSign/use.src`), `pkg/multis/staticHousing`, `pkg/items/houseExtras/hteleporter/walkOn.src`, `pkg/items/deed`

Notable functional changes:
- **Guild windows.** They called each other and grew deeper with every click. `GuildQueueScreen` queues the next one and one loop opens it. The browsing mark holds the script's pid, so it only blocks while that script runs. A recruit gets one question.
- **Towns.** A poll needs two options and closes at its deadline with a winner, a tie or no votes. `start.src` starts the election watcher. `ondelete.src` takes a deleted character off every town stone, and `LoadCitizenList` drops characters that no longer exist. `.resetpoll` refuses while an election runs.
- **Houses.** `recount.inc` is shared by static and deed houses: a deed house recounts its free lockdowns and secures when its sign starts. The teleporter limit is counted again right before the pair is made. A pet uses its owner's teleporter access. `.redeed` looks at the owner again after the cursor.

Expected impact:
- The first start on the beta server can change the free lockdowns and secures shown on some signs.

---

### 37. Live review: staff commands

Files involved:
- `scripts/textcmd`, `pkg/opt/msg/include/message.inc`, `pkg/systems/adminpanel/include/adminactions.inc`, `pkg/opt/alryc/textcmd/test/editcharacter.src`, `pkg/opt/karmafame`, `pkg/opt/Events`, `scripts/misc/death.src`, `deathgate.src`

Notable functional changes:
- **Rank rule.** The name, prefix, suffix and gender buttons of `.info`, and `.setname`, follow the rule of `.changename`: not on staff of your own level or higher, yourself is fine. `.setprop` follows it too. `.changename` and the panel also check a player's new name.
- **`.info`.** Escape cancels the gender question. The cage is the panel's cage, so `.uncage` takes it down. An empty account note clears the old one. The jail text says character.
- **`.reducephysical`** works: the number set, else 0.5, for blows between players, pets included.
- **`.chatglobaltimeout`** stores the end time, so chat opens again after the stated minutes, also over a restart.
- **`.silence`** has a box for `.msg` and `.reply`. The box for `.barter` is gone.
- **`.page`** has previous and next buttons.
- **Death gates** open for a creature without a spawn point too, and remember the map of their destination.
- **`.wipemods`** asks for a target. `.setobjproperty`, `.setglobal` and the event bag stop when they get no answer or can't make the item. `.setkf` without a number shows its usage. `.editcharacter` writes the body and colour only when they were changed. `.dress` lists the classes for an unknown word.
- **`.resetpw`** is written to the staff log, without the password. `.hungry` and `.makestaff` have small text fixes.
- `.cwstone` is removed.

Expected impact:
- Staff only.

---

### 38. Live review: server work and logs

Files involved:
- `pkg/opt/Staff` (`logbackup.src`, `start.src` new), `config/fileaccess.cfg`
- `scripts/include/starteqp.inc`, `NameChecker.inc`, `pkg/opt/vanityshop/vanityshop.src`, `scripts/textcmd/test/unloadcfg.src`, `scripts/textcmd/player/trashlb.src`, `pkg/systems/adminpanel/include/adminpanel.inc`, `pkg/systems/onlineCount`
- `pkg/packethooks/packethook` (`packethook.src`, `ForceMove.src`, `uopacket.cfg`), `pkg/packethooks/wearitem`, `pkg/packethooks/megacliloc/mobiledata.src`, `scripts/misc/chrdeath.src`

Notable functional changes:
- **Staff logs.** Every server start moves them to `log/staff/<date>_<time>_<account>.log`, so writes stay quick. The panel's Staff Log then shows the time since the last start. The first line of a new staff account is written too.
- **Loot list.** `MakeLoot` no longer reads `nlootgroup.cfg` from disk for every corpse. After an edit, use `.unloadcfg ::nlootgroup`.
- **Vanity shop.** The item list is built once and kept until a restart or any `.unloadcfg`.
- **Logins.** The name is compared with all characters only when it changed (`NameChecked`).
- **Poison history.** The same poisoner on the same victim is written at most once a minute.
- **`.trashlb`** sorts when the list is built.
- **Targets.** [RPer]s and others are only kept apart for harmful targets. Checks on targets, on equipping and on dropped items were tidied.
- Dropping one pile on another compares the properties only above 60,000. Dropping an item on a person no longer logs a script error.
- The "Paralyzed" tooltip and the death music have the right values.

Expected impact:
- Less work for the server at logins, kills and staff commands.

### 39. Prices, coins and merchants that pay silver

Files involved:
- 32 `itemdesc.cfg` files (`VendorBuysFor`), `config/nlootgroup.cfg`, `pkg/std/snooping/stealme.cfg`
- `scripts/ai/merchant.src`, `scripts/include/mrcspawn.inc`
- `pkg/opt/champspawns/include/rewards.inc`, `pkg/std/begging/begging.src`

Notable functional changes:
- **Silver prices.** New `itemdesc.cfg` line `VendorBuysForSilver`: what a merchant pays for one, in silver. It goes before `VendorBuysFor`, which is 0 on those 227 items. `BuyAll` and `BuyBag` count in silver (`SilverPrice`), pay gold and silver (`PaySale`) and name both (`SaleText`). The limit of 50,000 gold for each command is the same.
- **The "sell" window** belongs to the engine and knows whole gold only. `ModifyPCSellList` leaves silver goods out, and the merchant points to "sell all" and "sell bag" when nothing is left.
- **Raw goods.** Ore, ingots, logs, hides, cloth, clay, sand and glass: the old number, in silver. Fish, crabs, lobsters and the cooked fish steak 2 silver, the ten fished-up scrolls 4 silver.
- **Crafted goods.** 672 items sell for at most their materials plus about 10 gold for the work. Six dishes come down too (garlic bread 45 to 21, baked ham 18 to 15, cookies 32 to 28, the cake and pies by 1 to 3).
- **Loot.** The nine gemstones a fifth, Ebon Sapphire, Dark Ruby and Radiant Diamond a tenth, bones and vials of blood 3 to 1, taxidermy kit 20,000 to 1,000. Artifacts: 20,000 (Shield of Alryc 16,667, Codex Damnorum 25,000) to 2,000, and 6,667 to 1,000.
- **Coins.** Every gold, silver and copper stack in the loot groups and every pocket in `stealme.cfg` has half its old average. Loot group 206, the level 6 treasure chest, goes from 2d2000+7500 to 2d260+980.
- **Champion gold rain** 34 to 170 a pile, about 45,000 gold a champion. **Begging** pays a quarter.
- The Tambourine 0x0E9E has a shop price, 100 gold like the other instruments.
- No drop chance changed. Shop prices, house, boat and vendor deeds, the teleporter kit, bulk orders, quests, merchant jobs and pet sales are as before.

Expected impact (worked out with a model of loot, respawn and loop times, best gear):
- Work that can be repeated in a loop: about 200 to 4,000 gold an hour, up to 45,000 before. Endgame hunting 80,000 to 33,000, bosses 59,000 to 25,000, super bosses 81,000 to 37,000, level 6 treasure maps 96,000 to 26,500.
- Money hunting can bring into the world: about 7.6 to 2.9 million gold an hour.

---

### 40. PvP matches in the Grand Arena

Files involved:
- `scripts/items/pvp.src`, `scripts/include/pvparena.inc` (new), `pvprule.inc` (new), `pvpcleanup.inc`, `scripts/start.src`, `config/itemdesc.cfg`
- `scripts/include/damages.inc`, `spelldata.inc`, `nohealing.inc`, `pkg/opt/versebook/include/versefunctions.inc`
- `pkg/opt/moongates/moongates.inc`, `systemmoongate.src`
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`, `pkg/opt/areaspawner/config/spawnplans.cfg`

Notable functional changes:
- The fighters started on 775 1467 and 775 1492 in Ilshenar, two teleporters of the Wisp Dungeon, so every match was cancelled at once. Matches are in the Grand Arena now (Malas 940 637). All spots are constants in `pvparena.inc`.
- `start.src` places the stone 0xa394 at 955 633 -90 at every server start; it has `SaveOnExit 0`.
- `CloseArena()` puts invisible walls (0x21a3) around the pit for the match, `MakeFence()` the two cages. Neither is saved. `EmptyPit()` sends everybody but the fighters and staff to the exit, animals too before the start.
- `PvP_KeepsOut( by, who )` is 1 when exactly one of two players is in a match. Damage, spells, healing and Bard songs ask it. **Every new way for one player to hurt or heal another has to ask it too.** NPCs are not covered, so a fighter's own summons can be fought.
- `PvP_ClearMatchState()` is the one way out of a match: at its end, at logout and at login.
- The referee is gone. Both fighters see the countdown above themselves.
- Main moongate destination 18, "Grand Arena", at 973 643 -90.
- Areas in Malas: Luna ends at y 603. The Grand Arena is its own City area (872 604 to 1107 679), without guards. The Moonward Fields, the Crystal Fens and Broken Mountains were moved to fit.
- The spawn plan of the Coliseum was removed. Spawners already made from it stay until staff delete them.

Expected impact:
- PvP matches work again, and nobody outside can interfere.

---

### 41. One Shady Vendor

Files involved:
- `pkg/opt/townlife/include/shady.inc`, `ai/shadyvendor.src`, `config/shady.cfg` (new), `npcdesc.cfg`, `keeper.src`, `include/townlifemenu.inc`, `textcmd/admin/townlife.src`
- `config/npcdesc.cfg`, `config/mrcspawn.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/townstones/upgrades.cfg`, `upgrades.xlsx`, `scripts/ai/merchant.src`, `scripts/misc/dressme.src`, `pkg/std/snooping/snooping.src`

Notable functional changes:
- The keeper of the package sees to it that there is exactly one. He stays 6 hours on one map and 30 to 45 minutes at one of 168 places, then moves on. The places are in the wild and in dungeons, at least 45 tiles from any city or mine, and he turns back 8 tiles before a city.
- State in the global property `TownLifeShady`, so a restart changes neither his place nor his time. His stock (2 tomes, 50 scrolls) is filled up every hour.
- `.townlife shady on`, `off`, `go`, `place`, `map`, and a row in the window. **Off until staff switch him on.**
- Removed: the eight `...merchantmysteryvendor` templates, their spawn group lines, the merchant type `Shady`, the product group `powertomes` and the town upgrade.

Expected impact:
- No Shady Vendor in any city. One in the wild, once staff switch him on.
- A save that still holds one of the old vendors, a minstrel or a referee has to be cleaned before the server starts with these files.

---

### 42. Townsfolk clothes, minstrel and referee

Files involved:
- `scripts/include/fixedsuit.inc` (new), `config/equip.cfg`, `scripts/ai/titlemaster1.src`, `vanityvendor.src`, `townguard.src`, `merchant.src`, `scripts/misc/dressme.src`, `pkg/opt/warriorforhire/warrior.src`
- `scripts/include/randomhue.inc`, `config/badhues.cfg` (new)
- `scripts/ai/minstrel.src` (deleted), `config/npcdesc.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `spawnplans.cfg`, `pkg/opt/townstones/upgrades.cfg`

Notable functional changes:
- `WearFixedSuit( who, set )` dresses an NPC once in one set of `equip.cfg`, also one that was already in the world. The Title Master and the Vanity Vendor wear `titlevanity`.
- Town guards wear the same breastplate, men and women.
- `dressme` style `hireling`: a Warrior for Hire starts in an undyed shirt, long pants and boots, without a weapon. It was random leather and a weapon.
- `badhues.cfg` lists 384 colours that come out dotted on cloth and 130 that look black. `RandomHue()` skips them, and `dressme` uses it for clothes and hair in place of `Random( 3000 )`.
- The templates `minstrel` and `referee`, the minstrel's script and town upgrade, and the referee's equipment are gone.

Expected impact:
- Townsfolk no longer wear black or dotted clothes, and a new hireling has to be equipped.

---

### 43. Shopkeepers and healers

Files involved:
- `pkg/opt/decoratefacets/decorations` (`malas`, `tokuno`, `termur`: `spawnpoints.cfg`), `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/spawnpoint/checkpoint.src`

Notable functional changes:
- Spawnpoints: Malas 46 to 72, Tokuno 48 to 60, Ter Mur 1 to 77. 47 of the new ones are healers in the open (25, 14 and 8), the rest mostly Royal City (43) and Holy City (26). Ilshenar and Sosaria are as before.
- 43 new groups, 4001 to 4043, one per trade with all eight races. 81 points use them, and roll a new race at every spawn.
- `CreateSpawnPointNpcFromGroup()` makes the stock boxes of a vendor too. Vendors from a group had nothing to sell.
- A point that uses a height nobody can stand at switches itself off. On a slope that height is lower than the map height of the tile.
- `.undecoratefacets` finds what it removes by the spots in the file. **On a decorated world: undecorate Malas, Tokuno and Ter Mur with the old files, then restart with the new ones and decorate again.**

Expected impact:
- Shopkeepers in both cities of Ter Mur, and healers near dungeons, forts and other places with many monsters.

---

### 44. Every npcdesc.cfg

Files involved:
- `scripts/include/npcdesc.inc`, `npcdescnames.inc` (new)
- `pkg/systems/attributes/include/npcvitals.inc`, `hooks/vitalInit.src`
- About 65 more scripts that read a template: combat, AI setup, taming and pets, Bard skills, tracking, veterinary, karma and fame, death, paragons, quests, area spawner, spawnpoints, test bed, `.npclist`, `.npcpanel`, `.info`
- `pkg/opt/townlife/npcdesc.cfg`

Notable functional changes:
- An NPC from a package has the template name `:package:name`. Scripts looked it up in `config/npcdesc.cfg`, where it isn't, so it had no vitals, no karma and no skill difficulties, and the console got a warning for each one.
- `NpcDescElem( template )` returns the block from the right file, or an error. `NpcDescNames()` lists every template of every file. Use these two in place of `ReadConfigFile( "::npcdesc" )`.
- The three townlife templates have `HITS`, `MANA` and `STAM` now. Town adventurers can't be provoked.
- `.npclist` and `.npcpanel` show package NPCs too. The area spawner still leaves out templates with `NoSpawner 1`.

Expected impact:
- Killing a town adventurer costs karma and fame, and area spells of monsters and pets leave them alone. No other gameplay change expected.

---

### 45. Console errors, and two places in Ter Mur and Tokuno

Files involved:
- `scripts/include/damages.inc`, `npccastspells.inc`, `pkg/opt/necro/sorcerersbane.src`
- `pkg/opt/decoratefacets/include/decorate.inc`
- `regions/regions.cfg`, `config/golocs_by_id.cfg`
- `pkg/std/cartography/itemdesc.cfg`, `makemap.src`

Notable functional changes:
- Damage to somebody who died a moment before returns 0 (`damages.inc`). The poison hit script asked for the health of a target that was gone.
- Sorcerer's Bane steals no mana when the caster or the target died on the way, for players and for NPCs.
- `decorate.inc` names a decoration only when its block has a `Name` line. The old test, `!= ""`, was also true without one.
- The go spot of Royal City is 790 3455 -13. It was 755 3423 -73.
- The cartographer's map is called "Map of Zento City", in the item and in the map window.

Expected impact:
- No more console errors from these scripts. Players only see the new name of the map.

---

### 46. Townsfolk wear the clothes of their job

Files involved:
- `config/townsuits.cfg`, `scripts/include/townsuits.inc` (new)
- `scripts/misc/dressme.src`, `scripts/include/townsfolkrace.inc`
- `scripts/ai/animaltrainer.src`, `banker.src`, `daves_healer.src`, `gambler.src`, `highpriest.src`, `meek.src`, `merchant.src`, `noble.src`, `performer.src`, `person.src`, `townperson.src`
- `pkg/systems/combat/config/itemdesc.cfg`
- `scripts/include/vetement.inc`, `config/equip2.cfg`, `cloths.cfg`, `colors.cfg` (deleted)

Notable functional changes:
- `townsuits.cfg` holds 510 suits, ten for each of 51 jobs. A suit is for a man, a woman, either, or a gargoyle, and each piece has a colour of its own, a random one, or the colour of the first coloured piece. The format is explained at the top of the file.
- `TS_Wear( who )` finds the job by the template name without the race word (`humanmerchantbaker` and `elfmerchantbaker` are both `merchantbaker`) and puts on one of the suits that fit, picked at random. `dressme` calls it first; a job without suits still gets the old style.
- `TFR_CheckSuit( who )`: townsfolk that are already in the world change into a suit once, when their script starts, and keep their hair (CProp `TownSuit`). Player vendors that are already placed keep their clothes.
- The animal trainer, banker, gambler, noble and performer had one fixed outfit each; they use the suits now.
- 11 pieces only NPCs carry (0x39184 to 0x3918E: staffs, books, a garland, a bottle, gargoyle tools), all marked noloot.
- `vetement.inc` and its three config files were not used by anything any more.
- The first version (PR #142) did not compile: a variable and a parameter in `townsuits.inc` had the names of its functions `TS_Lines` and `TS_Objtype`. They are `ts_found` and `ts_type` now.
- `TS_Wear()` runs in one go (`set_critical`). A new actor or artist starts two dressings, its own and the check, and on a busy server start both worked on the same person: 14 pieces were refused because the other suit was already on that layer.

Expected impact:
- A baker looks like a baker and a smith like a smith, in different clothes from one shop to the next. The six NPCs with a fixed suit (section 42) do not change.

### 47. The mines of Sosaria

Files involved:
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`
- `pkg/opt/areaspawner/config/spawnplans.cfg`
- `pkg/opt/townstones/tstone.inc`

Notable functional changes:
- Eight working mines have no monsters any more: Khaz Darak, Winterwyn, Dracham, Fangwood (`needsaname5`), Shandalaar, Faymoor, Stonemoor and Icewind Ridge. Their PlanArea blocks are gone from the plan `sosaria_dungeons`. The mine behind Rime (`needsaname47`) keeps its monsters.
- The big mine (`needsaname48`, 5728 1912 to 6127 2247) was one region over 27 rooms with no way between them on foot. Each room is a place of its own now, 70 boxes in all: 15 rooms open into Tartarus, 2 into the Underworld, 8 onto Rime, and 2 belong to Nexus. A room of several boxes has the same name and texts in each, with the ids x, x2, x3.
- Nexus Mine and Outpost Passage are Type City, the other 25 rooms are Type Dungeon. The old region `needsaname48` is gone, and with it its `.go` entry; there are 70 new ones.
- The spawn plan area `sosaria_endgame_needsaname48` uses a Box in place of the old Area, skips the two Nexus rooms, and has about 12% fewer monsters (170 to 185, it was 193 to 210), so the other rooms are as full as before.
- `TownCanBeRun()`: Outpost Passage counts as a city for the guards, but is not a town players can run.

Expected impact:
- Miners are left alone in the working mines and in the mine of Nexus.
- `.go`, `.areas` and the entry message name the room. Rules ticked in `.areas` for the old Mine do not carry over to the rooms.
- On a running shard: a restart for the regions, then in `.spawnplans` "Reload the file" and Rebuild for "Sosaria: dungeons and mines" and "Sosaria: the Underworld and Tartarus".

### 48. The guard message inside one place

Files involved:
- `pkg/opt/areas/EnterArea.src`, `EnterAreaDelay.src`

Notable functional changes:
- A place made of several boxes ran the enter script again at every border between its own boxes, so "This is NOT a guarded area." (or the SAFE or NO-PK line) came again and again. 94 places in the region file are made that way, before the rooms of section 47.
- `EnterArea` hands the name of the region left to `EnterAreaDelay`. When name and rules are the same, no message is sent; the SAFE and NO-PK marks are still set. The last rules are kept in the CProp `#AreaRules`, which is not saved.

Expected impact:
- The message comes when a player enters another place, logs in, or crosses into a part with other rules.

### 49. A mace blow on a target that is gone

Files involved:
- `pkg/systems/combat/include/hitscriptinc.inc`

Notable functional changes:
- `MaceHit()` stops when the target died and vanished in the middle of the blow. It wrote "Operator / not supported for Error and Integer" to the console.

Expected impact:
- No direct gameplay change expected.

---

## Validation Notes

- Diff range: `git diff --name-status 0ce18f6` on Patch-3.2.3, plus `git ls-files -o --exclude-standard`. Written from the working tree. The first commit holds all of it but these documents and the fix logs.
- Sections 1 to 3: `pkg/systems/combat` (60 scripts) and `pkg/packethooks` (22 scripts) compiled in a copy of the server, 0 errors, 0 warnings. The numbers were measured there with scripted players. Not tried: thief against player, and nobody has seen it in the real client.
- Section 4: on a copy, Throwing went from 100 to 0 before the fix.
- Section 5: on a copy all 4,007 NPC templates were spawned, saved and loaded again: 3 refusals before the fix, 0 after.
- Section 6: tested on a copy with a scripted client.
- Section 7: a player using an add-on deed on a spot without a height has not been tried in game.
- Section 8: 1,566 scripts compiled in a copy, 0 errors. House signs, both portal bosses and 13 monster scripts were played on a test shard. Digging, fishing, lockpicking, two rituals and the shrine window were not.
- Section 9: played in a real TazUO (`dev` build 33e07eb2) on a test shard. Before the change the client still said it was mounted after the resurrection; after it, five deaths out of five ended on foot (three on a horse, two on Omega Mounts). `.clearmount` was tried on a client that wrongly thought it was riding.
- Section 10: twelve of the sixteen good creatures were killed on a test shard: the unicorn, the kirin and both heavenly ostards cost karma and fame, the eight neutral ones cost none. The 84 that were evil are not tested in game.
- Section 11: both windows opened and several choices placed on the test shard, before the labels; the labelled music stand window was then looked at in TazUO.
- Section 12: played on a test shard with a scripted owner, friend and stranger, in static houses and in one small classic house: placing, limits, depositing, withdrawing, secure levels, crafting stock, removing, giving up, decay with the owner offline, and removal by staff. About 2.5 million stored items came back from escrow to the last one. The first run packed gold one coin at a time (30 seconds for 250,000); fixed, now 0.1 seconds. Not looked at in the real client.
- Section 13: the row boat was tried on all four facings with a scripted player: 12 of 12 checks passed, and all 12 failed with the old spot put back. The cargo holds were tried on the three ship types on all four facings, with sailing, turning, the key, dry dock and two server restarts, old holds included. The ship that stopped after every tile sailed on. A locked hold was opened, filled and emptied with the boat key in the pack, a bag inside it too, and refused without the key: 11 of 11 checks. The limit on animal noises is not tested.
- Section 14: the code was read for these notes, nothing was run for them.
- Section 15: every group and item name in the file was checked against the item lists. Not tested in game.
- Section 16: 1,566 scripts compiled in a copy, 0 errors. 1,551 of them, every normal monster included, were byte for byte what they had been (before section 19, which changes the 57 scripts that use the fight). The other 15 only gained the code named above. 12 bosses that use them were played on a test shard with two scripted players: each attacked on sight, did damage, went for the second player when the first hid, and died, with a clean console. `chaosexplosionkillpcs`, `newbiemultikillpcs`, `formationleader` and `waterdragonking` have no template and were only compiled.
- Section 17: compiled and tried on a test shard with scripted players.
- Section 18: listed from its own description, not tested for these notes.
- Section 19: measured on a test shard. Before, a monster's script ended after 31 changes of target. After, a normal monster went through 68 and a boss through 71, and both kept fighting with the same health. All scripts compiled again, 0 errors.
- Section 20: all scripts compiled in a copy, 0 errors. Played on a test shard with scripted players, all passed: guarding a friend who walks off or is attacked, "come" after following, guarding and in a fight, three pets on one order; 12 bows and crossbows at a butte; the three recipes at a fire and an oven; Song of Salvation (7 of 7 interrupted when hurt, 4 of 4 sung when not); Corpse Distention alone and in a party; the scrolls; the trainer. A tamed Water Dragon cast 9 times in 60 seconds, never less than 2.8 seconds apart, and not at all without mana. Not tried: a weapon with ammunition that never runs out, and nothing was looked at in the real client.
- Section 21: all 1,587 scripts compiled in a copy, 0 errors. Played on a test shard with a scripted owner and customer: the human, elf and gargoyle vendor obeyed every order, also after a window was closed or left open (31 of 31 checks), and paid out to the bank when released. Eleven ship types were placed: no key in any hold, one key named "A boat key" in the pack. Then the rest, all passed: the six friend permissions in a classic, a custom and a static house, and the six for a guild rank; the deed of a custom house at building, use, transfer, demolishing and decay; the sign pictures; two Omega Caches in all three kinds of house; raising items in five houses; curtains, sconces, Turn Item and names; dry dock keys, `.whereboat`, `.findboat` and all four edges of britannia_alt. Target clicks into a secure: classic house 29 of 29, custom house 16 of 16, static house 22 of 22, guild rank 16 of 16. Nothing was looked at in the real client.
- Section 22: all 1,568 scripts compiled in a copy, 0 errors. The colours of townsfolk clothes were tested with section 42; the reward bags were not tried in game.
- Section 23: all 1,601 scripts compiled in a copy, 0 errors. Played on a test shard with a scripted client: trees, cave floor, rock, sand, swamp, sea, water and dirt laid on the map, trees placed as items, troughs, tubs, barrels, a cow and a corpse all work, and plain grass is refused by all eight actions. Three rounds of chopping, mining and fishing put logs, ore and fish in the pack. Not tried: fishing from a boat, water and trees that are part of a house, and the real client.
- Sections 24 to 29: all 1,601 scripts compiled in a copy on 2026-12-24, 0 errors, and the server started with them; the loot list was changed once more after that.
- Section 24: the weapons were measured on a test shard in 70 fights. The final Throwing Dagger of Poison, the prize window, the shields, the cloaks and the class rules are not tested, and nothing was looked at in the real client.
- Sections 25 and 26: not tested in game.
- Section 27: the changed scripts compiled in a copy, 0 errors, 0 warnings. Played on a test shard with scripted players, all passed: every ritual and the practice one done by an ordinary player with robe and staff worn, the robe and staff messages, the Silver Bow, the Wand of Wonders (created), three ways of selling a staff-made item, twelve of the sixteen creatures killed, the warrior's healing in five situations, begging and snooping on every kind of vendor, 11 crystal receivers, the empty artifact store and the town list. `.migratevendorstorage` was only compiled, and the mending oil is not tested. Nothing was looked at in the real client.
- Section 28: the way home was proven on a test shard, with the old code as control. The doors are not tested.
- Section 29: all 18 towns were on at once on a test shard: 2,552 walks, 2 of them failed, the server at 1.2 GB of memory. The three templates are refused by the spawners. `.townlife size` is not tested.
- Section 29, evening of 2026-12-25: all 1,605 scripts compiled in a copy, 0 errors. All 20 towns were on at once for 8 minutes: 3,212 walks arrived, 3 failed. Everybody wore the whole outfit, and nothing on them could be looted. Guards came when called in Royal City, Holy City and Zento City. 155 of the 247 conversations were heard, none in the wrong town; the other 92 only passed a check of the file. The window was opened and leafed through. Nothing was looked at in the real client.
- Sections 30 and 31: 1,593 scripts compiled in a copy, 0 errors. Played on a test shard with scripted players: all 108 pieces put on by a man and by a woman, nine classes against every kind of armor, 161 of 161 recipes made through the window at the right cost, the Soulforge refusal, a failed whip, six repairs, two fortified hats, the bulk order pools and the loot groups. In the window: sorting, material lists, Back, opening again, walking away, and the backpack against an Omega Cache in four cases. The drawings of 21 previews were looked at. Nothing was looked at in the real client.
- Section 32: the four deeds were drawn from the client art before and after; not placed in game. The looting rule was compiled in a copy, not played.
- Sections 33 to 38: all 1,611 scripts compiled in a copy on 2026-12-24, 0 errors. Every item was played on a test shard with scripted players and passed, the full backpack cases with a pack limited for the test. Read only: the spell number of the summon shout and a totem that can't be made. Partly: the end of Song of Cloaking while hidden by skill, castle courtyards for summoning, and the hireling's sidestep. The rank rule on the gender button of `.info` was added after that: not compiled, not tested. Nothing was looked at in the real client.
- Section 39: the old and the new files were compared line by line: only prices and coin lines changed, and all 3,273 coin stacks average half of before (group 206 less). All 1,610 scripts compiled in a copy of the shard without errors (2026-12-25). Tested there in game: "sell all" and "sell bag" with silver and gold goods, the 50,000 gold limit, the "sell" window at two merchants, coins from 360 real kills (six monsters, half of before), a level 6 map (1,215 gold, 150 filled chests average 1,235), champion gold (44,537 in 441 piles), begging, and the Tambourine in the Bard's shop. Pickpocket coins are checked in the file only.
- Section 40: played on a test shard with scripted players: countdown, cages, walls, win, draw, leaving, disconnecting, a restart during a match, outsiders and their pets, own pets, karma, fame and score, and the moongate both ways. Not looked at in the real client.
- Section 41: played on a test shard: all 168 places, walking, change of map, shop, attack, snooping, the window and a restart.
- Section 42: played on a test shard, with NPCs from an old save and a restart.
- Section 43: all 43 trades were spawned and bought from on a test shard. Malas, Tokuno and Ter Mur were decorated there: all 209 points have the right NPC with its script running, and the merchants have stock. A healer in the open country brought a dead player back.
- Section 44: all 1,592 scripts compiled in a copy on 2026-12-25; the one mistake found was fixed and compiled again. All 4,000 templates were spawned there: hits, mana and stamina as in the file (only `animationtest` asks for more than the limit of 100,000). Provoking, tracking, karma and fame with a town adventurer, `.npclist`, `.npcpanel` and the search of the area spawner were tried. The other changed scripts were compiled only.
- Section 45: played on a test shard with a dead and a living target: no console errors, and a living target still loses its mana. The go spot and the names of decorations were tried there too. The name of the map was only compiled.
- Section 46, 2026-12-26: all 1,576 scripts compiled in a copy, 0 errors. On two server starts there 816 townsfolk wore a whole suit and no piece was refused (14 before the fix). Nothing was looked at in the real client.
- Section 47: played on a copy with the world of the local server. Both plans were rebuilt through the window: the eight mines and the two Nexus rooms were empty, every other room had monsters, and it stayed so after a restart. The server was asked for the region and the area of every tile a player can reach in the 27 rooms and 11 other mines: one place each, the same in both files. The copy held only the two dungeon plans.
- Section 48: a scripted player entered all 42 places and crossed 46 inner borders back and forth: 184 extra lines before the change, none after. New place, login, guarded and unguarded places and a box with other rules still give the message.
- Section 49: compiled only.
