# Developer Changelog - v3.2.2

Range: `7eda2bc`..the latest commit on Patch-3.2.2 (`7eda2bc` = the v3.2.1 merge, PR #137).
Branch: Patch-3.2.2
Date: 2026-12-23

---

## Scope Summary

- Total files changed: 612 (115 added, 492 modified, 5 deleted, 0 renamed). Compiled script output (`.ecl`, `.lst`, `.dbg`, `.dep`) is not counted.
- Net textual delta: about +485,000 / -104,000 lines (`git diff --numstat 7eda2bc --ignore-cr-at-eol` without `patchnotes/`), nearly all of it generated config and the fix log diffs
- Largest shifts:
  - `config/npcdesc.cfg`: 1,907 to 4,007 templates. The giant tribes (section 6), race townsfolk (section 7), Animated, Plant, Undead, Animal, Daemon, Gargoyle, Human and Dragonkin families and the mounts (sections 14 to 20, 37, 42 and 46)
  - `pkg/systems/combat/config/itemdesc.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `config/equip.cfg`, `pkg/std/snooping/stealme.cfg`: natural weapons, loot, carving, gear and theft packs of all these monsters
  - `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`: one spawn group per family and rung
  - `config/names.cfg`: 14 new name lists of 400 names each (section 7)
  - `scripts/include/teleporters.inc`: Ter Mur, broken lines and new ways in (sections 1, 3, 4 and 22)
  - `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg`, `decor_items.txt`: 63 doors and gates out, entries renumbered (section 12)
  - 236 script and config files touched by the whole-repo review (sections 23 to 31)
  - 158 config and script files with new colour numbers for the new `hues.mul` (section 45)
  - `pkg/opt/areaspawner/config/spawnplans.cfg`: the spawn of three maps, about 9,000 lines (section 62)
  - `pkg/multis/house/config/itemdesc.cfg`: price, lockdowns, secures and teleporters of 124 house deeds (section 58)
- Non-merge commits in range:
  - `0dbbe20`: sections 1 and 2
  - `0087bff`: section 3 (the teleporter list)
  - `2976380`: sections 4 to 13, and the first build of sections 14 (without the two bosses below) and 15
  - `5a8169b`: the Brazen Warden and the Clockwork Champion (section 14)
  - `0449868`: sections 16 to 65, and the later changes to sections 14 and 15
  - `60dfdd6`: these documents and the fix logs
  - `dd61e55`, `8ad7d58` and `081e646`: pack animal and summon loads (section 65); the change to `death.src` in the first one was taken out again
  - the commit after `081e646`: section 66
- Merge commits: none.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `ainotes/code-review-fixlog-20261219.diff` |
| A | `ainotes/code-review-fixlog-20261219.md` |
| A | `ainotes/code-review-fixlog-20261221-full-review.diff` |
| A | `ainotes/code-review-fixlog-20261221-full-review.md` |
| A | `ainotes/code-review-fixlog-20261221.diff` |
| A | `ainotes/code-review-fixlog-20261221.md` |
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/colors.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| D | `config/golocs.cfg` |
| M | `config/golocs_by_id.cfg` |
| M | `config/itemdesc.cfg` |
| A | `config/ladenanimal.cfg` |
| M | `config/names.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `config/repsys.cfg` |
| M | `config/servspecopt.cfg` |
| A | `patchnotes/developer-changelog-v3.2.2.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.2.2.md` |
| M | `pkg/items/beds/bed/use.src` |
| M | `pkg/items/beds/config/itemdesc.cfg` |
| M | `pkg/items/containers/backPack/use.src` |
| M | `pkg/items/containers/bookshelf/canInsert.src` |
| M | `pkg/items/containers/bookshelf/canRemove.src` |
| M | `pkg/items/containers/commands/test/storageareas.src` |
| M | `pkg/items/containers/commands/test/wipestoragearea.src` |
| M | `pkg/items/containers/container/use.src` |
| A | `pkg/items/currency/chequepay.src` |
| M | `pkg/items/currency/config/itemdesc.cfg` |
| A | `pkg/items/currency/include/cheque.inc` |
| A | `pkg/items/currency/uopacket.cfg` |
| M | `pkg/items/deed/carpetDeed/use.src` |
| M | `pkg/items/deed/commands/player/redeed.src` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| M | `pkg/items/deed/harpsichord/create.src` |
| M | `pkg/items/deed/include/carpet.inc` |
| M | `pkg/items/donationbox/include/donationbox.inc` |
| M | `pkg/items/doors/include/settings.inc` |
| M | `pkg/items/evilHomeDecor/items/bedOfNails/walkOn.src` |
| M | `pkg/items/houseExtras/hteleporter/houseTeleporterKit.src` |
| M | `pkg/items/houseExtras/hteleporter/teleporterFunctions.src` |
| M | `pkg/items/houseExtras/include/settings.inc` |
| M | `pkg/items/keys/include/key.inc` |
| M | `pkg/items/keys/keyRing/use.src` |
| M | `pkg/items/kingsCollection/config/itemdesc.cfg` |
| M | `pkg/items/LifeStones/config/itemdesc.cfg` |
| M | `pkg/items/miscItems/config/itemdesc.cfg` |
| M | `pkg/items/shadowThemePack/config/itemdesc.cfg` |
| M | `pkg/items/sysbook/bookShelfMonitor.src` |
| M | `pkg/items/sysbook/commands/test/shelfstock.src` |
| M | `pkg/items/tools/config/itemdesc.cfg` |
| M | `pkg/mobiles/npcs/animaltrainer/config/itemdesc.cfg` |
| M | `pkg/mobiles/npcs/include/NPCBackpacks.inc` |
| M | `pkg/multis/boat/commands/gm/whereBoat.src` |
| M | `pkg/multis/boat/multi/listener.src` |
| M | `pkg/multis/boat/navigator/navigator.src` |
| M | `pkg/multis/boat/plank/walkOn.src` |
| M | `pkg/multis/customhousing/config/itemdesc.cfg` |
| M | `pkg/multis/customhousing/include/house.inc` |
| M | `pkg/multis/customhousing/scripts/customhousedeed.src` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/customhousing/signcontrol.src` |
| M | `pkg/multis/house/config/itemdesc.cfg` |
| M | `pkg/multis/house/include/placement.inc` |
| M | `pkg/multis/house/multiDeed/changeOwner.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/multis/house/multiSign/control.src` |
| M | `pkg/multis/house/multiSign/method.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/multiCommands/include/multicommands.inc` |
| M | `pkg/multis/staticHousing/commands/gm/housefinder.src` |
| M | `pkg/multis/staticHousing/commands/gm/staticDeed.src` |
| M | `pkg/multis/staticHousing/config/settings.cfg` |
| M | `pkg/multis/staticHousing/documentation/How to use this staticHousing package.txt` |
| M | `pkg/multis/staticHousing/include/housepanel.inc` |
| M | `pkg/multis/staticHousing/include/settings.inc` |
| M | `pkg/multis/staticHousing/lockunlock.src` |
| M | `pkg/multis/staticHousing/sign/control.src` |
| M | `pkg/multis/staticHousing/sign/use.src` |
| M | `pkg/opt/alchemyplus/alchemyplus.cfg` |
| M | `pkg/opt/alchemyplus/itemdesc.cfg` |
| M | `pkg/opt/alchemyplus/kegvat.inc` |
| M | `pkg/opt/alchemyplus/newpotions.src` |
| M | `pkg/opt/alryc/config/itemdesc.cfg` |
| A | `pkg/opt/alryc/deedchest/canInsert.src` |
| A | `pkg/opt/alryc/deedchest/onRemove.src` |
| M | `pkg/opt/alryc/textcmd/test/editcharacter.src` |
| A | `pkg/opt/alryc/textcmd/test/gargwardrobe.src` |
| A | `pkg/opt/alryc/textcmd/test/housedeeds.src` |
| M | `pkg/opt/alryc/textcmd/test/mounttest.src` |
| A | `pkg/opt/alryc/wardrobestand.src` |
| M | `pkg/opt/arcomage/include/arcocards.inc` |
| M | `pkg/opt/arcomage/pvpmatch.src` |
| M | `pkg/opt/areas/areas.cfg` |
| M | `pkg/opt/areas/include/areapolicy.inc` |
| M | `pkg/opt/areas/start.src` |
| M | `pkg/opt/areas/textcmd/admin/areas.src` |
| D | `pkg/opt/areaspawner/areaspawnerchestbrowser.src` |
| M | `pkg/opt/areaspawner/areaspawnergroupbrowser.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/config/spawnplans.cfg` |
| D | `pkg/opt/areaspawner/eventareaspawnerchestbrowser.src` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| A | `pkg/opt/areaspawner/include/areaspawnerwindow.inc` |
| M | `pkg/opt/areaspawner/include/spawnplangump.inc` |
| M | `pkg/opt/areaspawner/textcmd/admin/areaspawner.src` |
| M | `pkg/opt/areaspawner/textcmd/admin/eventareaspawner.src` |
| M | `pkg/opt/ArtifactSystem/commands/admin/destroyartifact.src` |
| M | `pkg/opt/ArtifactSystem/commands/admin/makeartifact.src` |
| M | `pkg/opt/ArtifactSystem/itemdesc.cfg` |
| M | `pkg/opt/astralfights/itemdesc.cfg` |
| M | `pkg/opt/botanik/itemdesc.cfg` |
| M | `pkg/opt/broodkin/rift.src` |
| M | `pkg/opt/champspawns/config/itemdesc.cfg` |
| M | `pkg/opt/champspawns/config/spawns.cfg` |
| M | `pkg/opt/champspawns/include/rewards.inc` |
| M | `pkg/opt/champspawns/include/spawning.inc` |
| M | `pkg/opt/champspawns/include/titles.inc` |
| M | `pkg/opt/champspawns/scripts/control.src` |
| M | `pkg/opt/champspawns/scripts/oncreate.src` |
| M | `pkg/opt/christmas/Christmasgifts.src` |
| M | `pkg/opt/crafterboost/itemdesc.cfg` |
| M | `pkg/opt/crafterboost/make_crafter_boosts.src` |
| M | `pkg/opt/crafterboost/mendingoil.src` |
| M | `pkg/opt/crafterboost/refiningitem.src` |
| M | `pkg/opt/decoratefacets/decor_items.txt` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/malas/decorations.cfg` |
| A | `pkg/opt/decoratefacets/decorations/malas/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/filtered_items.txt` |
| M | `pkg/opt/Donator/donatorrecall.src` |
| M | `pkg/opt/earth/earthportal.src` |
| M | `pkg/opt/earth/itemdesc.cfg` |
| M | `pkg/opt/earth/summonmammals.src` |
| M | `pkg/opt/Events/include/bag.inc` |
| M | `pkg/opt/farming/clean.src` |
| M | `pkg/opt/farming/gethoney.src` |
| M | `pkg/opt/farming/itemdesc.cfg` |
| M | `pkg/opt/farming/seed.src` |
| M | `pkg/opt/GMItems/bowofshadows_usescript.src` |
| M | `pkg/opt/GMItems/cains_usescript.src` |
| M | `pkg/opt/GMItems/cutlass_usescript.src` |
| M | `pkg/opt/GMItems/grarkshep.src` |
| M | `pkg/opt/GMItems/jouster_usescript.src` |
| M | `pkg/opt/GMItems/staffofnagash_usescript.src` |
| M | `pkg/opt/GMItems/warfork_usescript.src` |
| M | `pkg/opt/guilds/commands/player/guilds.src` |
| M | `pkg/opt/guilds/guild_uniform.src` |
| M | `pkg/opt/guilds/include/guildchat.inc` |
| M | `pkg/opt/guilds/include/guildconstants.inc` |
| A | `pkg/opt/guilds/include/guildlists.inc` |
| M | `pkg/opt/guilds/include/guilds.inc` |
| M | `pkg/opt/guilds/include/guildstonepicker.inc` |
| M | `pkg/opt/guilds/include/guilduniform.inc` |
| M | `pkg/opt/holybook/angelicaura.src` |
| M | `pkg/opt/holybook/itemdesc.cfg` |
| M | `pkg/opt/ipban/textcmd/admin/ipban.src` |
| M | `pkg/opt/karmafame/textcmd/player/karma.src` |
| M | `pkg/opt/loot/antiloot.inc` |
| M | `pkg/opt/lootlottery/include/lootlottery.inc` |
| M | `pkg/opt/lootlottery/itemdesc.cfg` |
| M | `pkg/opt/lootlottery/use_lootbag.src` |
| M | `pkg/opt/MagicWands/magicwands.src` |
| M | `pkg/opt/moongates/systemmoongate.src` |
| M | `pkg/opt/necro/darkcloak.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/opt/necro/liche.src` |
| M | `pkg/opt/necro/sorcerersbane.src` |
| M | `pkg/opt/necro/wraith_breath_delay.src` |
| M | `pkg/opt/necro/wraithform.src` |
| M | `pkg/opt/omegacache/itemdesc.cfg` |
| M | `pkg/opt/omegacache/omegacache.inc` |
| M | `pkg/opt/omegacache/placecache.src` |
| M | `pkg/opt/omegamounts/huenames.cfg` |
| M | `pkg/opt/omegamounts/include/omegagumps.inc` |
| M | `pkg/opt/omegamounts/include/omegamounts.inc` |
| M | `pkg/opt/omegamounts/mountdyes.cfg` |
| M | `pkg/opt/omegamounts/textcmd/test/fillwhistle.src` |
| M | `pkg/opt/omegamounts/textcmd/test/mountdyerarity.src` |
| A | `pkg/opt/orcs/airbubble.src` |
| A | `pkg/opt/orcs/baddreams.src` |
| A | `pkg/opt/orcs/barrels.src` |
| A | `pkg/opt/orcs/barreltap.src` |
| M | `pkg/opt/orcs/blast.src` |
| A | `pkg/opt/orcs/bloodmist.src` |
| A | `pkg/opt/orcs/brambles.src` |
| A | `pkg/opt/orcs/burnnests.src` |
| A | `pkg/opt/orcs/clutch.src` |
| A | `pkg/opt/orcs/cocoon.src` |
| A | `pkg/opt/orcs/contagion.src` |
| A | `pkg/opt/orcs/countdown.src` |
| A | `pkg/opt/orcs/crimsonmeteor.src` |
| A | `pkg/opt/orcs/daemonmark.src` |
| A | `pkg/opt/orcs/doomchain.src` |
| A | `pkg/opt/orcs/duststorm.src` |
| A | `pkg/opt/orcs/echo.src` |
| A | `pkg/opt/orcs/elcharges.src` |
| A | `pkg/opt/orcs/elcoal.src` |
| A | `pkg/opt/orcs/elorbit.src` |
| A | `pkg/opt/orcs/elshare.src` |
| A | `pkg/opt/orcs/elwaves.src` |
| A | `pkg/opt/orcs/faeriefire.src` |
| A | `pkg/opt/orcs/frozensolid.src` |
| A | `pkg/opt/orcs/gargchampion.src` |
| A | `pkg/opt/orcs/giantflood.src` |
| A | `pkg/opt/orcs/giantstorm.src` |
| A | `pkg/opt/orcs/headwind.src` |
| A | `pkg/opt/orcs/heartfire.src` |
| A | `pkg/opt/orcs/heelshadow.src` |
| A | `pkg/opt/orcs/hibernate.src` |
| A | `pkg/opt/orcs/holdgate.src` |
| M | `pkg/opt/orcs/include/clans.inc` |
| A | `pkg/opt/orcs/include/strikes.inc` |
| M | `pkg/opt/orcs/itemdesc.cfg` |
| A | `pkg/opt/orcs/judgement.src` |
| A | `pkg/opt/orcs/kindle.src` |
| A | `pkg/opt/orcs/lamps.src` |
| A | `pkg/opt/orcs/latecut.src` |
| A | `pkg/opt/orcs/lightbeam.src` |
| A | `pkg/opt/orcs/longwinter.src` |
| A | `pkg/opt/orcs/loosebones.src` |
| A | `pkg/opt/orcs/lordweb.src` |
| A | `pkg/opt/orcs/manacle.src` |
| A | `pkg/opt/orcs/mimicchest.src` |
| A | `pkg/opt/orcs/mimicopen.src` |
| A | `pkg/opt/orcs/minecarts.src` |
| A | `pkg/opt/orcs/mirrorhide.src` |
| A | `pkg/opt/orcs/moltentrail.src` |
| A | `pkg/opt/orcs/ninewords.src` |
| A | `pkg/opt/orcs/orbroll.src` |
| A | `pkg/opt/orcs/ordanord.src` |
| A | `pkg/opt/orcs/powderkegs.src` |
| A | `pkg/opt/orcs/quarantine.src` |
| A | `pkg/opt/orcs/rifts.src` |
| A | `pkg/opt/orcs/samegrave.src` |
| A | `pkg/opt/orcs/sporebloom.src` |
| A | `pkg/opt/orcs/striketap.src` |
| M | `pkg/opt/orcs/strip.src` |
| A | `pkg/opt/orcs/swallow.src` |
| A | `pkg/opt/orcs/thedance.src` |
| A | `pkg/opt/orcs/thegong.src` |
| A | `pkg/opt/orcs/thehunt.src` |
| A | `pkg/opt/orcs/thehush.src` |
| A | `pkg/opt/orcs/thepull.src` |
| M | `pkg/opt/orcs/thing.src` |
| A | `pkg/opt/orcs/thinice.src` |
| A | `pkg/opt/orcs/threeanswers.src` |
| A | `pkg/opt/orcs/tookind.src` |
| A | `pkg/opt/orcs/tworifts.src` |
| A | `pkg/opt/orcs/unseen.src` |
| A | `pkg/opt/orcs/veiltear.src` |
| A | `pkg/opt/orcs/virtuebane.src` |
| A | `pkg/opt/orcs/wellofsouls.src` |
| A | `pkg/opt/orcs/whirlpool.src` |
| A | `pkg/opt/orcs/wingbeats.src` |
| A | `pkg/opt/orcs/wolfbite.src` |
| M | `pkg/opt/powerhour/include/powerhour.inc` |
| M | `pkg/opt/powerhour/textcmd/player/setph.src` |
| M | `pkg/opt/powerscrolls/textcmd/player/showcaps.src` |
| M | `pkg/opt/quests/ai/broodkinenvoy.src` |
| M | `pkg/opt/quests/ai/sutek.src` |
| A | `pkg/opt/quests/giverwindow.src` |
| M | `pkg/opt/quests/include/questdeath.inc` |
| M | `pkg/opt/quests/include/questnpcgump.inc` |
| M | `pkg/opt/quests/include/queststate.inc` |
| M | `pkg/opt/raceplaza/itemdesc.cfg` |
| M | `pkg/opt/rituals/altar/create.src` |
| M | `pkg/opt/rituals/altar/gump.inc` |
| M | `pkg/opt/rituals/captor/control.src` |
| M | `pkg/opt/rituals/config/itemdesc.cfg` |
| M | `pkg/opt/rituals/include/altarquest.inc` |
| M | `pkg/opt/rituals/include/chantbook.inc` |
| M | `pkg/opt/rituals/include/rituals.inc` |
| M | `pkg/opt/rituals/textcmd/test/ritualbag.src` |
| M | `pkg/opt/roleplaying/itemdesc.cfg` |
| M | `pkg/opt/roleplaying/macrotimer.src` |
| M | `pkg/opt/roleplaying/randoringate.src` |
| M | `pkg/opt/roleplaying/rperstone.src` |
| M | `pkg/opt/roleplaying/textcmd/admin/fixstartgear.src` |
| M | `pkg/opt/roleplaying/textcmd/coun/macrotest.src` |
| M | `pkg/opt/roleplaying/textcmd/player/rc.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/makerpergate.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/rperoff.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/rperon.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/setrper.src` |
| M | `pkg/opt/roleplaying/walk_on_rpergate.src` |
| M | `pkg/opt/shilitems/itemdesc.cfg` |
| M | `pkg/opt/shilitems/trashcanofwonders.src` |
| M | `pkg/opt/shrinelords/include/shrinepieces.inc` |
| M | `pkg/opt/shrinelords/shrinewindow.src` |
| M | `pkg/opt/shrink/itemdesc.cfg` |
| M | `pkg/opt/songbook/itemdesc.cfg` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/spawnpoint/despawner.src` |
| M | `pkg/opt/spawnpoint/destroypoint.src` |
| M | `pkg/opt/spawnpoint/spawnpointmanager.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/createspawntrigger.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/despawn.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/forcespawn.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/primespawn.src` |
| M | `pkg/opt/summoning/checkclasse.src` |
| M | `pkg/opt/summoning/processpoisonmod.src` |
| M | `pkg/opt/summoning/processtempmod.src` |
| M | `pkg/opt/sunshine/itemdesc.cfg` |
| M | `pkg/opt/testbed/include/testbed.inc` |
| M | `pkg/opt/testbed/include/testbedbuild.inc` |
| M | `pkg/opt/testbed/include/testbedmenu.inc` |
| M | `pkg/opt/testbed/keeper.src` |
| M | `pkg/opt/townstones/itemdesc.cfg` |
| M | `pkg/opt/townstones/textcmd/admin/fixstone.src` |
| M | `pkg/opt/townstones/textcmd/admin/gettowngold.src` |
| M | `pkg/opt/townstones/textcmd/admin/removetownmember.src` |
| M | `pkg/opt/townstones/textcmd/player/playerruntowns.src` |
| M | `pkg/opt/townstones/tstone.inc` |
| M | `pkg/opt/townstones/tstone.src` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/vanityshop/itemdesc.cfg` |
| M | `pkg/opt/vanityshop/vanityshop.src` |
| M | `pkg/opt/versebook/ai_spirit_flock.src` |
| M | `pkg/opt/versebook/Bardic_Boulders.src` |
| M | `pkg/opt/versebook/Dragon_Skin.src` |
| M | `pkg/opt/versebook/explode_corpse.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/itemdesc.cfg` |
| M | `pkg/opt/versebook/Life_Balance.src` |
| M | `pkg/opt/versebook/Not_Implemented.src` |
| M | `pkg/opt/versebook/Spirit_Flock.src` |
| M | `pkg/opt/warriorforhire/include/wfhescrow.inc` |
| M | `pkg/opt/warriorforhire/itemdesc.cfg` |
| M | `pkg/opt/warriorforhire/resetwfhdeaths.src` |
| M | `pkg/opt/warriorforhire/warrior.src` |
| M | `pkg/opt/warriorforhire/warriorforhire.src` |
| M | `pkg/opt/zulugames/chessboard.src` |
| M | `pkg/opt/zuluitems/booststone.src` |
| M | `pkg/opt/zuluitems/classbooststone.src` |
| M | `pkg/opt/zuluitems/dragoneggs.src` |
| M | `pkg/opt/zuluitems/fireworks.src` |
| M | `pkg/opt/zuluitems/hairdye.src` |
| M | `pkg/opt/zuluitems/infernotrap.src` |
| M | `pkg/opt/zuluitems/itemdesc.cfg` |
| M | `pkg/opt/zuluitems/raceset.inc` |
| M | `pkg/opt/zuluitems/TestBoostStone.src` |
| M | `pkg/opt/zuluitems/Testclassbooststone.src` |
| M | `pkg/packethooks/doubleclick/doubleclick.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/packethooks/megacliloc/toolTips.src` |
| M | `pkg/packethooks/packethook/packethook.src` |
| M | `pkg/std/begging/begging.src` |
| M | `pkg/std/blacksmithy/blacksmithy.src` |
| A | `pkg/std/blacksmithy/include/coinmelt.inc` |
| M | `pkg/std/blacksmithy/meltdown.src` |
| M | `pkg/std/bowcraft/bowcraft.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorder_generation.inc` |
| M | `pkg/std/bulkorders/bulkorder_matching.inc` |
| M | `pkg/std/bulkorders/bulkorder_templates.cfg` |
| M | `pkg/std/bulkorders/bulkorderbook.src` |
| M | `pkg/std/bulkorders/bulkorderdeed.src` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/cartography/cartography.src` |
| M | `pkg/std/cartography/itemdesc.cfg` |
| M | `pkg/std/cartography/makemap.src` |
| M | `pkg/std/cooking/cooking.src` |
| M | `pkg/std/cooking/grinding.src` |
| M | `pkg/std/cooking/itemdesc.cfg` |
| M | `pkg/std/daynight/daynight.src` |
| M | `pkg/std/dundee/globeofsosaria.src` |
| M | `pkg/std/fishing/crustaceantrap.inc` |
| M | `pkg/std/fishing/crustaceantrap.src` |
| M | `pkg/std/fishing/fishing.inc` |
| M | `pkg/std/fishing/fishing.src` |
| M | `pkg/std/fishing/fishingnet.src` |
| M | `pkg/std/fishing/itemdesc.cfg` |
| M | `pkg/std/fishing/magicfish.src` |
| M | `pkg/std/fishing/taxidermy.src` |
| M | `pkg/std/itemid/itemid.inc` |
| M | `pkg/std/lumberjacking/itemdesc.cfg` |
| M | `pkg/std/mining/itemdesc.cfg` |
| M | `pkg/std/runebook/customspells.inc` |
| M | `pkg/std/runebook/runeconversion.src` |
| M | `pkg/std/salvage/salvage.src` |
| M | `pkg/std/snooping/itemdesc.cfg` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/snooping/stealing.src` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/blade_spirit.src` |
| M | `pkg/std/spells/gate.src` |
| M | `pkg/std/spells/incognito.src` |
| M | `pkg/std/spells/magiclock.src` |
| M | `pkg/std/spells/magictrap.src` |
| M | `pkg/std/spells/mindblast.src` |
| M | `pkg/std/spells/recall.src` |
| M | `pkg/std/spells/SpellBook_Can_Insert.src` |
| A | `pkg/std/spells/start.src` |
| M | `pkg/std/spells/teleport.src` |
| M | `pkg/std/spells/vortex.src` |
| M | `pkg/std/stealing/stealing.src` |
| M | `pkg/std/tailoring/itemdesc.cfg` |
| M | `pkg/std/tailoring/scissors.src` |
| M | `pkg/std/tailoring/tailoringfunctions.inc` |
| M | `pkg/std/tailoring/unstitch.src` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/tinkering/tinker.cfg` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/training/archery_butte.src` |
| M | `pkg/std/training/dummy.src` |
| A | `pkg/std/traps/include/canSetTrap.inc` |
| M | `pkg/std/traps/include/traps.inc` |
| M | `pkg/std/traps/trapScripts/setTrap.src` |
| M | `pkg/std/treasuremap/decodemap.src` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| M | `pkg/std/veterinary/vet.src` |
| M | `pkg/systems/accounts/hook/onLogin.src` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| M | `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` |
| M | `pkg/systems/attributes/textcmd/admin/setglobalmultipliers.src` |
| M | `pkg/systems/attributes/textcmd/admin/setplayermultipliers.src` |
| M | `pkg/systems/combat/blackrockscript.src` |
| M | `pkg/systems/combat/blindingonhit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/modenchantdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/systems/combat/crithit.src` |
| M | `pkg/systems/combat/critstaminahit.src` |
| M | `pkg/systems/combat/dualplanaronhit.src` |
| D | `pkg/systems/combat/herd.src` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/combat/lifedrainscript.src` |
| M | `pkg/systems/combat/manadrainscript.src` |
| M | `pkg/systems/combat/poisonhit.src` |
| M | `pkg/systems/combat/staminadrainscript.src` |
| M | `pkg/systems/combat/voidscript.src` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/systems/npcpanel/openareaspawner.src` |
| M | `pkg/systems/npcpanel/textcmd/coun/npcpanel.src` |
| M | `pkg/systems/oldmobedit/textcmd/admin/newmobedit.src` |
| M | `pkg/systems/onlineCount/commands/dev/restartCheatCount.src` |
| M | `pkg/systems/playervendor/playermerchant.src` |
| M | `pkg/systems/playervendor/vendordeed.src` |
| M | `pkg/utils/itemUtils/include/itemUtil.inc` |
| M | `pkg/utils/mdgumps/commands/test/samplegump.src` |
| M | `pkg/utils/mdgumps/include/gumps_ex.inc` |
| M | `pkg/utils/security/include/report.inc` |
| M | `pkg/utils/timeutils/commands/player/serverTime.src` |
| M | `pol.exe` |
| M | `poltool.exe` |
| M | `pythonscripts/_export_mountdye_tiers.py` |
| M | `regions/light.cfg` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/banker.src` |
| A | `scripts/ai/bankerorder.src` |
| A | `scripts/ai/bossprop.src` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/chaosspellkillpcs.src` |
| M | `scripts/ai/combat/broodabilities.inc` |
| M | `scripts/ai/combat/chaosfight.inc` |
| A | `scripts/ai/combat/daemonabilities.inc` |
| A | `scripts/ai/combat/dragonabilities.inc` |
| A | `scripts/ai/combat/elementalabilities.inc` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/firecombatevent.inc` |
| A | `scripts/ai/combat/gargoyleabilities.inc` |
| A | `scripts/ai/combat/giantabilities.inc` |
| A | `scripts/ai/combat/humanabilities.inc` |
| M | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/ai/combat/orcabilities.inc` |
| A | `scripts/ai/combat/plantabilities.inc` |
| A | `scripts/ai/combat/predatorabilities.inc` |
| M | `scripts/ai/combat/trollabilities.inc` |
| A | `scripts/ai/combat/undeadabilities.inc` |
| M | `scripts/ai/daves_healer.src` |
| D | `scripts/ai/doppelganger.src` |
| M | `scripts/ai/dragonking.src` |
| M | `scripts/ai/fastkillpcs.src` |
| M | `scripts/ai/gambler.src` |
| M | `scripts/ai/glutton.src` |
| M | `scripts/ai/highpriest.src` |
| M | `scripts/ai/instakillguard.src` |
| M | `scripts/ai/killpcs.src` |
| A | `scripts/ai/ladenanimal.src` |
| M | `scripts/ai/main/barracoon.inc` |
| M | `scripts/ai/main/chaoskillpcsloop.inc` |
| M | `scripts/ai/main/killpcsloop.inc` |
| M | `scripts/ai/main/vortexloopkill.inc` |
| M | `scripts/ai/merchant.src` |
| A | `scripts/ai/mimickillpcs.src` |
| M | `scripts/ai/newbiemultikillpcs.src` |
| M | `scripts/ai/noble.src` |
| M | `scripts/ai/performer.src` |
| M | `scripts/ai/person.src` |
| M | `scripts/ai/quagkillpcs.src` |
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/modsetup.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| M | `scripts/ai/soulwhisperer.src` |
| M | `scripts/ai/spiderlord.src` |
| M | `scripts/ai/sum.src` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/ai/titlemaster1.src` |
| M | `scripts/ai/townperson.src` |
| M | `scripts/ai/triwolf.src` |
| M | `scripts/ai/waterdragonking.src` |
| M | `scripts/control/can_remove_container.src` |
| M | `scripts/control/skilladvancerequip.src` |
| M | `scripts/ecompile.exe` |
| M | `scripts/include/anchors.inc` |
| M | `scripts/include/areas.inc` |
| M | `scripts/include/attributes.inc` |
| M | `scripts/include/canstack.inc` |
| M | `scripts/include/chaoseffects.inc` |
| M | `scripts/include/checkcity.inc` |
| M | `scripts/include/classes.inc` |
| M | `scripts/include/client.inc` |
| M | `scripts/include/constants/colors.inc` |
| M | `scripts/include/constants/propids.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dotempmods.inc` |
| A | `scripts/include/dragonbreath.inc` |
| M | `scripts/include/events.inc` |
| M | `scripts/include/findcity.inc` |
| M | `scripts/include/furnituredeed.inc` |
| A | `scripts/include/housecurve.inc` |
| M | `scripts/include/housesigngump.inc` |
| M | `scripts/include/housing.inc` |
| M | `scripts/include/ipban.inc` |
| M | `scripts/include/itemutil.inc` |
| A | `scripts/include/mapfacets.inc` |
| M | `scripts/include/NameChecker.inc` |
| M | `scripts/include/npccast.inc` |
| M | `scripts/include/npccastspells.inc` |
| M | `scripts/include/npcrollprops.inc` |
| M | `scripts/include/npcspellnames.inc` |
| A | `scripts/include/oneeye.inc` |
| M | `scripts/include/orcdamage.inc` |
| M | `scripts/include/orchurt.inc` |
| A | `scripts/include/racebody.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/randname_util.inc` |
| M | `scripts/include/random.inc` |
| M | `scripts/include/realmcolors.inc` |
| M | `scripts/include/resourcemanager.inc` |
| M | `scripts/include/skillpoints.inc` |
| M | `scripts/include/speech.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/include/teleporters.inc` |
| A | `scripts/include/townsfolkrace.inc` |
| M | `scripts/include/vetement.inc` |
| M | `scripts/items/dungtele.src` |
| M | `scripts/items/mboard.src` |
| M | `scripts/items/pvp.src` |
| M | `scripts/items/pvp2vs2.src` |
| M | `scripts/items/walkon_efield.src` |
| M | `scripts/items/walkon_firefield.src` |
| M | `scripts/items/walkon_parafield.src` |
| M | `scripts/items/walkon_pfield.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/customhousecommit.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/dressme.src` |
| M | `scripts/misc/logoff.src` |
| M | `scripts/misc/merchantidentify.src` |
| M | `scripts/misc/oncreate.src` |
| M | `scripts/playermanager.src` |
| M | `scripts/runecl.exe` |
| M | `scripts/start.src` |
| M | `scripts/textcmd/admin/changecolor.src` |
| M | `scripts/textcmd/admin/destroyomegacache.src` |
| M | `scripts/textcmd/admin/dress.src` |
| M | `scripts/textcmd/admin/equip.src` |
| M | `scripts/textcmd/admin/gcmds.src` |
| M | `scripts/textcmd/admin/globalnoloot.src` |
| M | `scripts/textcmd/admin/removerper.src` |
| M | `scripts/textcmd/admin/resetpw.src` |
| M | `scripts/textcmd/coun/go.src` |
| M | `scripts/textcmd/coun/notes.src` |
| M | `scripts/textcmd/coun/page.src` |
| M | `scripts/textcmd/coun/staff.src` |
| M | `scripts/textcmd/gm/changename.src` |
| M | `scripts/textcmd/gm/changesex.src` |
| M | `scripts/textcmd/gm/createtourneybag.src` |
| M | `scripts/textcmd/gm/iteminfo.src` |
| M | `scripts/textcmd/gm/silence.src` |
| M | `scripts/textcmd/player/cache.src` |
| M | `scripts/textcmd/player/chat.src` |
| M | `scripts/textcmd/player/hairshop.src` |
| M | `scripts/textcmd/player/move.src` |
| M | `scripts/textcmd/player/movebag.src` |
| M | `scripts/textcmd/player/movebankcoin.src` |
| M | `scripts/textcmd/player/showclasse.src` |
| M | `scripts/textcmd/seer/bow.src` |
| M | `scripts/textcmd/seer/info.src` |
| M | `scripts/textcmd/test/unloadcfg.src` |
| M | `scripts/util/repair.inc` |
| M | `uoconvert.cfg` |
| M | `uoconvert.exe` |
| M | `uotool.exe` |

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
- Elf, Dark Elf and Orc characters chosen from now on wear the elf body, die as elf ghosts and come back as elves; the hair shop sells every human and elf style and the Long and Short beards once it opens again (it is closed for now, section 57).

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

### 14. Monsters: Golems and Animations (type Animated)

Files involved:
- `config/npcdesc.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `config/equip.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg` (also in sections 15 to 20)
- `scripts/ai/mimickillpcs.src`, `pkg/opt/orcs/mimicchest.src`, `pkg/opt/orcs/mimicopen.src`, `pkg/opt/orcs/itemdesc.cfg` (Item 0x4000F8)

Notable functional changes:
- 54 templates in two clans, tiers 1 to 8. Golems (28): Keystone (lesser); Astelleron's Masterwork, the Patchwork Lord, the Brazen Warden (bosses); The Colossus Unbound (super). Animations (26): the Iron Juggernaut (lesser); the Devourer Engine, the Clockwork Champion (bosses); the Hoard Mimic, The Shade of Exodus (supers).
- `mimickillpcs`: the Mimic and the Hoard Mimic wait frozen and concealed with a chest item (never saved) on their tile. Opening or hitting the chest springs them; after 180 seconds with no player within 10 tiles they heal and close up again. An awake Mimic stays awake when its AI restarts, and follows the same rules as `main_AI_loop` (resurrection protection, feuds, safe areas).
- Weapons 0x38AAF-0x38AE4, loot groups 11000-11181, spawn groups 1100-1108 and 1110-1118.

Expected impact:
- Two complete families, available in the test bed.

---

### 15. Monsters: Treefolk and Fungi (type Plant)

Files involved:
- the shared config files of section 14
- `scripts/ai/combat/plantabilities.inc`, `pkg/opt/orcs/sporebloom.src`, `pkg/opt/orcs/itemdesc.cfg` (Items 0x4000F9 worldtree seed, 0x4000FA blight root)

Notable functional changes:
- 41 templates in two clans, ordinary monsters in tiers 1 to 6. Treefolk (23): the Forest Lord, the Blighted Oak (lesser); the Elder of Yew, the Hollow King (bosses); Sapling of the Worldtree, the Blightroot (supers). Fungi (18): the Sporelord, the Mire Mother (lesser); the Fungal King (boss); the Rot Mother, the Deep Mycelium (supers).
- New ability words for the supers: seedfall, heartrot, sporebloom. Fungi come in broods by colour: yellow (tiers 1-2), green (2-3), red (4-5), purple (5-6).
- The Ent is the Grove Warden now. The Evil Pumpkin is untouched.

Expected impact:
- Two complete families, available in the test bed.

---

### 16. Monsters: the undead, and an undead champion spawn

Files involved:
- the shared config files of section 14
- `scripts/ai/combat/undeadabilities.inc`, `pkg/opt/orcs/wellofsouls.src`, `pkg/opt/orcs/contagion.src`, `pkg/opt/orcs/bloodmist.src`
- `scripts/ai/setup/killpcssetup.inc`, `scripts/ai/setup/archersetup.inc`, `scripts/ai/setup/spellsetup.inc`
- `pkg/opt/champspawns/config/spawns.cfg`

Notable functional changes:
- 170 templates in eight clans, tiers 1 to 8 (lesser / boss / super):
  - Crypt (31): the Skeleton King / the Keeper of the Dark Tower / Horance the Liche
  - Rotting (20): the Gravedigger / the Butcher of the Fens / the Plague Father
  - Restless (21): the Termuligin / The Summoner / Nosfentor, Shadowlord of Cowardice
  - Tombs (19): the Embalmer / the Jackal Lord / the Tomb King
  - Blood (18): the Blood Countess / the Vampire Prince / the Eldest
  - Umbra (21): Morphius / Mardoth, Master of the Brotherhood / Lord Umbria of the Three
  - Drowned (19): the Quartermaster / Captain Hawkins / the Hook
  - Raised (21): the Dracoliche / the Pale Rider / the Great Bone Wyrm
- Champion spawn 5, "Undead": four levels, champion `blackharbinger` (the Black Harbinger).
- New CProp `WornNoLoot`: the AI setup marks every worn item `noloot`, so gear that is only there for looks isn't dropped.
- Weapons 0x38B0E-0x38BB8, loot groups 16000-16780, spawn groups 1600-1678. Group 213 is gone.

Expected impact:
- Eight complete families and a fifth champion spawn. An altar for it has to be placed by staff.

---

### 17. Monsters: wildlife

Files involved:
- the shared config files of section 14
- `scripts/ai/ladenanimal.src`, `config/ladenanimal.cfg`

Notable functional changes:
- 30 farm animals (tiers 1-4, peaceful), 49 wild animals (tiers 1-5, prey runs) and 13 sea and shore animals (tiers 2-3). Many are tameable for the first time; `tamableAt` is rolled per animal.
- `ladenanimal`: the Runaway Pack Horse and Runaway Pack Llama. At its first start one in two is laden with 100 of one ore, log or hide, weighted so better materials are rarer, and takes that material's colour. One laden runaway in 1,000 carries 100 rare gems. Not tameable. Odds and weights are in `config/ladenanimal.cfg`.
- Weapons 0x38BB9-0x38BFC, spawn groups 600-622.

Expected impact:
- The wild is worth hunting and taming in at low skill; the laden runaways are a new source of materials.

---

### 18. Monsters: predators

Files involved:
- the shared config files of section 14
- `scripts/ai/combat/predatorabilities.inc`, `pkg/opt/orcs/{lordweb,cocoon,hibernate,unseen,swallow}.src`

Notable functional changes:
- 217 templates in eight clans, tiers 1 to 8 (lesser / boss / super):
  - Bears (20): the Old Mauler / the Bear King / the Great Ursa
  - Cats (21): the Maneater / the Pride King / the Nightstalker
  - Wolves (23): the Pack Mother / the Black Shuck / the Storm Beast
  - Beasts (30): the Manticore Matriarch / the Blama / the Blue Slaad
  - Bugs (27): the Scorpion Queen / the Rhinoceros Beetle / the Remorhaz
  - Reptiles (34): the Swamp King / the Hydra / the Wizard Bullfrog
  - Spiders (39): the Tarantula, the Widowmaker, the Lurker Below, the Blade Matriarch / the Elder Dire Weaver, the Bone Weaver, the Frost Matron, the Phase Mother / the Spider Lord, the Brood Mother, the Weaver Queen, the Dread Matriarch
  - Sea (23, and the 13 of section 17): the Whale Shark / the Kraken / the Great White
- `swallow.src`: the engine ends paralysis and hiding on any damage, so the first acid tick let the Remorhaz's victim go after 1 second. Both are set again after every tick, and the player is always let go at the end, on death and on logout.
- Weapons 0x38BFD-0x38CD5, loot groups 8000-8783, spawn groups 800-878.

Expected impact:
- Eight complete families.

---

### 19. Mounts

Files involved:
- the shared config files of section 14
- `scripts/ai/tamed.src`, `pkg/opt/alryc/textcmd/test/mounttest.src`

Notable functional changes:
- 117 mounts sit on rungs, with stats, natural weapons, hides and theft packs that fit. Rungs 1 to 3 have one and a half times the usual health.
- Taming difficulty follows the rung, about 55, 80, 95, 110, 125 and 140. Each animal rolls 10 either way, never above 150. The mounts that heal (`kirin`, `unicorn`, `silversteed`, `lasher`, the heavenly, rainbow and infernal ostards) need a flat 150. Examples: Swamp Dragon 150 to 110, Palomino 120 to 55, Hiryu 125 to 95, Tiger 95 to 125, the elemental horses 45 to 140.
- Nightmare, Fire Steed, Poison Mare and Skeletal Horse are type Animal instead of Daemon.
- 34 ethereal mounts (`ethereal*`), tier 7, taming 150, no loot. Nothing spawns them; staff place them. `etherealhorse` is gone.
- Omega Mounts from a whistle: 150 health instead of 910, no armour, they don't fight, and a player's attack is refused with "You cannot fight an Omega Mount."
- Weapons 0x38CD6-0x38D6D, loot groups 6008-6125, spawn groups 630-635 and 640-645. The 34 ethereal mounts have group 650 (`Ethereal_Mounts`), so they are in the test bed too.

Expected impact:
- How hard a mount is to tame says how strong it is. Mounts already tamed keep their old stats.

---

### 20. Monsters: the daemons

Files involved:
- the shared config files of section 14
- `scripts/ai/combat/daemonabilities.inc`, `pkg/opt/orcs/{rifts,virtuebane,doomchain,veiltear,judgement,airbubble,brambles,daemonmark}.src`, `pkg/opt/orcs/itemdesc.cfg` (Item 0x4000FB)

Notable functional changes:
- 380 templates in ten clans of 38, ordinary monsters in tiers 1 to 8 (lesser / boss / super):
  - Abyss: the Balrog / the Balron / the Abyssal Infernal
  - Horde: the Imp Lord / the Horde Master / the Prismatic Horde Daemon
  - Chaos: the Court Butcher / the Arcane Daemon / Virtuebane
  - Gauntlet: the Flesh Renderer / the Shadow Knight / the Dark Father
  - Void: the Dementor / the Wanderer of the Void / the Slasher of Veils
  - Fallen: the Harpy Queen / Semidar / the Fallen Angel
  - Horned: the Oni / the Goat Necromancer / Krampus
  - Hellbred: the Chimera Matriarch / the Banehorn / Dread Horn
  - Deep: the Shark King / the Water Daemon Lord / Osiredon the Scalis Enforcer
  - Wilds: the Frost Yeti / the Great Wendigo / Lady Melisande
- `balrongeneral` is `abyssalinfernal`, also in the summoning pools and the treasure map guardians. The Peacock is an animal.
- Weapons 0x38D6E-0x38EF1, loot groups 18000-18980, spawn groups 1800-1898. Groups 100-105 are gone.

Expected impact:
- Ten complete families. 88 placeholder names ("Daemon7", "Tentacled Monster", names from other games) are gone.

---

### 21. Shared by all the new monsters

Files involved:
- the shared config files of section 14
- `scripts/ai/combat/orcabilities.inc`, `scripts/include/npcrollprops.inc`, `scripts/include/npcspellnames.inc`
- `pkg/std/snooping/snooping.src`, `pkg/std/snooping/stealing.src`, `pkg/std/snooping/stealme.cfg`
- `pkg/std/treasuremap/guardians.cfg`, `pkg/opt/testbed/include/testbedbuild.inc`, `pkg/opt/testbed/include/testbedmenu.inc`
- `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/broodabilities.inc`, `pkg/systems/combat/config/swingactions.cfg`
- `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/manadrainscript.src`, `pkg/systems/combat/lifedrainscript.src`, `pkg/systems/combat/voidscript.src`

Notable functional changes:
- `npcdesc.cfg` now holds 4,007 templates; `develop` had 1,907. 258 old names are gone, see "On a server" at the end.
- 2026-12-22: 54 animals picked for removal are deleted (duplicate horses, ostards, raptors, gryphons, kodos and others) and taken out of spawnpoint group 204 and area group 692. The `wyvern` (body 289, which the client cannot draw) is deleted with its spawns, carving, gear set, snoop pack and drake-summon entry; treasure map guardian group 4 now has 11 entries.
- 2026-12-22: 23 monsters that shared a body moved to client bodies no monster used. The template name, tier, stats, AI and loot stay the same; body, name, colour, sounds, carving and `swingactions.cfg` entries changed: `firecrow` 1287 "an Archaeosaurus"; `warelephant` 1285 "a Stonewing"; `specialfrog` 1294 "a Dragon Turtle Hatchling"; `stygianconstrictor` 1292 "an Anchisaur"; `fireserpent` 1291 "a Saurosaurus"; `silverserpent` 734 "a Slith"; `elderkomodo` 1290 "an Allosaurus"; `deepserpent` 1289 "an Elder Najasaurus"; `hornedtyrant` 1400 "a Tyrannosaurus"; `swampking` 1288 "the Swamp King"; `abyssalserpent` 265 "an Abyssal Hydra"; `seamonster` 729 "a Reef Crawler"; `nightwarg` 719 "a Dragon Wolf"; `umbranacolyte` 124 "an Umbran Acolyte"; `necromancerlord` 125 "a Necromancer Lord"; `corpsebinder` 987 "a Corpse Binder"; `frostlich` 1479 "a Khaldun Priest"; `jadegolem` 293 "a Jade Guardian"; `patchworklord` 1405 "the Patchwork Lord"; `blacksolenknight` 1402 "a Myrmidex Drone"; `blacksolendestroyer` 1403 "a Myrmidex Warrior"; `blacksolenhivemind` 1404 "the Myrmidex Queen"; `ettinshaman` 227 "an Ettin Bone Shaman".
- 2026-12-22: the Silver Steed, the Giant Gorilla and the tiger cub (bodies 117, 1308, 1309) only play attack action 5. Their art has no action 6, so half of their swings showed nothing.
- 2026-12-22: `umbranacolyte`, `necromancerlord` and `corpsebinder` are on bodies with their own robes, so their gear sets keep only the weapon and `WornNoLoot` is gone from them.
- 2026-12-22: the pull (`harpoon`) and the hold (`fearpotion`) say what the monster does instead of "throws a harpoon on a rope" and "throws a potion of fear". New CProps `SayHarpoon` (49 templates) and `SayFear` (24): with one set, nothing is thrown. `HarpoonArt` (item graphic, decimal) puts the flying hook or rope back. What the abilities do has not changed.
- 2026-12-22: nine more shared moves can carry a monster's own words: `SaySlam`, `SayGuard`, `SayAxe`, `SayBog`, `SayVolley`, `SaySnares`, `SayIce`, `SayNet`, `SayWhiteout` (191 templates, 204 lines). Orcs, trolls and giants keep the usual words, and so do the undead and daemons that hold a blade or an axe. What the moves do has not changed.
- 2026-12-22: weapon hit scripts stop when the attacker or the target died during the swing (`RecalcDmg`, `DealDamage`, and the life drain, mana drain and void scripts before they drain). It only printed console errors before. `manadrainscript.src` no longer reads `dmg_mod`: the number was never used.
- Snooping and stealing work on animated things, plants, undead, animals and daemons. Tame creatures can't be snooped.
- `RollTemplateCProps` also rolls provoke, peacemake, entice, snoopme and stealme.
- Treasure map guardians: the top two groups got the new bosses. No sea boss is a guardian any more, so the Kraken is out.
- The test bed lists every reworked slay type (`TBM_ReworkedTypes`), so Build all builds all 17: 3,507 pens in 30 of the 49 squares (section 48). Remove an older test bed first (`.testbed remove all`).

Expected impact:
- Spawn groups that named an old monster name its replacement now. The new family groups spawn nothing until staff set an area or spawnpoint to them.

---

### 22. Fixes from the reviews of the monster work

Files involved:
- `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/areaspawner/include/areaspawner.inc`, `config/npcdesc.cfg`
- `pkg/opt/orcs/{bloodmist,unseen,hibernate,wellofsouls,virtuebane,judgement}.src`, `scripts/ai/setup/modsetup.inc`, `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/fight.inc`, `scripts/ai/main/vortexloopkill.inc`
- `scripts/include/teleporters.inc`, `scripts/include/attributes.inc`
- `pkg/opt/necro/sorcerersbane.src`, `pkg/opt/necro/liche.src`, `pkg/opt/holybook/angelicaura.src`, `pkg/std/spells/mindblast.src`, `pkg/std/spells/teleport.src`, `pkg/opt/summoning/processtempmod.src`, `pkg/opt/summoning/processpoisonmod.src`

Notable functional changes:
- Spawn lines with a note behind the name never spawned, because the reader keeps the note in the value. Each note is on its own line now.
- Saved CProp `AbilityHeld`: a boss that was frozen or hidden by its own ability when the server stopped is let go when its AI starts again.
- `BroodStage` no longer spends a boss phase when no player is in reach (burning ground, spore bloom, cocoon).
- The Well of Souls opens 3 tiles from Horance, and only a player on it closes it. Virtuebane's Valor looks every half second. The Fallen Angel's word is `standstill`; it shared `judgement` with a Broodkin word.
- The Ter Mur teleporter at 1042,1047 leads straight to 1140,951, where the old chain of two ended.
- Undead Horse and Undead Llama roll 140-150 taming; they could roll 155, which nobody can tame.
- `GetEffectiveSkill` gives 0 for a mobile that is gone. The fight loop, curses, poison and the vortex loop stop when their target is gone.
- The area spawner's custom NPC editor shows rolled values instead of 1.

Expected impact:
- Nine renamed monsters and five older ones spawn again; no more console errors when a monster dies in the middle of a cast, curse or poison. Details: `ainotes/code-review-fixlog-20261221.md`.

---

### 23. Whole-repo review: housing

Files involved:
- `pkg/items/beds/bed/use.src`
- `pkg/items/beds/config/itemdesc.cfg`
- `pkg/items/containers/backPack/use.src`
- `pkg/items/containers/bookshelf/canInsert.src`
- `pkg/items/containers/bookshelf/canRemove.src`
- `pkg/items/deed/include/carpet.inc`
- `pkg/items/houseExtras/hteleporter/houseTeleporterKit.src`
- `pkg/items/houseExtras/hteleporter/teleporterFunctions.src`
- `pkg/items/keys/include/key.inc`
- `pkg/items/keys/keyRing/use.src`
- `pkg/multis/customhousing/include/house.inc`
- `pkg/multis/customhousing/sign.src`
- `pkg/multis/house/include/placement.inc`
- `pkg/multis/house/multiDeed/changeOwner.src`
- `pkg/multis/house/multiDeed/use.src`
- `pkg/multis/house/multiSign/control.src`
- `pkg/multis/house/multiSign/use.src`
- `pkg/multis/staticHousing/lockunlock.src`
- `pkg/multis/staticHousing/sign/control.src`
- `pkg/multis/staticHousing/sign/use.src`
- `pkg/systems/playervendor/vendordeed.src`
- `scripts/include/housesigngump.inc`
- `scripts/include/housing.inc`

Notable functional changes:
- House sign windows (classic, custom, static) check the reader's rights again after every reply; a transfer closes the sign windows of everybody else. Demolish and redeed ask for the owner again before they act.
- Player vendors in a house: owner, co-owner or staff only. A second player vendor on the same tile is refused.
- Carpets keep their own pieces; beds change look again (`bed/use.src` and the bed itemdesc); the teleporter kit makes one pair and checks the teleporter's own house.
- Static houses: containers can be secured, not locked down; a released chest opens again; addon deeds take their height from the target; upkeep runs every 2 minutes instead of on every spoken line.
- Offline players can be taken off house lists. Decay removes house teleporters and vendors.
- Speed: the placement search lists cities and blocking items once, locked doors no longer pause per item, and a bag looks for a house sign only when it is secured.

Expected impact:
- Old windows can't act on a house that changed hands, and placing a house no longer holds up the server.

---

### 24. Whole-repo review: crafting, traps, bulk orders and farming

Files involved:
- `pkg/items/containers/backPack/use.src`
- `pkg/items/containers/container/use.src`
- `pkg/opt/crafterboost/refiningitem.src`
- `pkg/opt/farming/clean.src`
- `pkg/opt/farming/gethoney.src`
- `pkg/opt/farming/seed.src`
- `pkg/std/blacksmithy/meltdown.src`
- `pkg/std/bowcraft/bowcraft.src`
- `pkg/std/bulkorders/bulkorder.inc`
- `pkg/std/bulkorders/bulkorder_generation.inc`
- `pkg/std/bulkorders/bulkorder_matching.inc`
- `pkg/std/bulkorders/bulkorder_templates.cfg`
- `pkg/std/bulkorders/bulkorderbook.src`
- `pkg/std/bulkorders/bulkorderdeed.src`
- `pkg/std/carpentry/carpentry.src`
- `pkg/std/cooking/cooking.src`
- `pkg/std/cooking/grinding.src`
- `pkg/std/runebook/runeconversion.src`
- `pkg/std/salvage/salvage.src`
- `pkg/std/spells/magiclock.src`
- `pkg/std/spells/magictrap.src`
- `pkg/std/tailoring/unstitch.src`
- `pkg/std/tinkering/tinkeringfunctions.inc`
- `pkg/std/traps/include/canSetTrap.inc`
- `pkg/std/traps/trapScripts/setTrap.src`
- `pkg/systems/crafting/include/craftmenu.inc`
- `scripts/include/itemutil.inc`
- `scripts/include/resourcemanager.inc`

Notable functional changes:
- Materials: what the craft windows count in an Omega Cache is what they take. The Fletching Machine adds up two slots of the same log. Part assembly takes one of each part.
- Salvage, bulk smelting, unstitching and coin melting check each item again when its turn comes: own backpack, not worn, not traded away.
- Refining keeps the hit point share and refuses GM items. In a batch every item has the same difficulty.
- Traps: the dart, gas and explosion branch (`RunTraps`) is switched on again in both container use scripts. Tinkering, the trap items and Magic Trap/Lock share one test for whose container it is (new `canSetTrap.inc`).
- Farming seeds and reagents read the right itemdesc. An occupied tile keeps the seed.
- Bulk orders: bows record their wood; items without a material are refused where one is needed; Large orders only ask for a material that all their recipes share; entries that no Small order gives are gone; the daily limit counts right away; debug printing is off.

Expected impact:
- Nothing is used up for nothing, and every order can be filled. Containers trapped before this patch go off once.

---

### 25. Whole-repo review: staff tools and accounts

Files involved:
- `pkg/items/containers/commands/test/wipestoragearea.src`
- `pkg/multis/boat/commands/gm/whereBoat.src`
- `pkg/opt/alryc/textcmd/test/editcharacter.src`
- `pkg/opt/areas/textcmd/admin/areas.src`
- `pkg/opt/ipban/textcmd/admin/ipban.src`
- `pkg/opt/loot/antiloot.inc`
- `pkg/opt/lootlottery/include/lootlottery.inc`
- `pkg/opt/roleplaying/textcmd/coun/macrotest.src`
- `pkg/opt/roleplaying/textcmd/player/rc.src`
- `pkg/opt/summoning/processpoisonmod.src`
- `pkg/opt/testbed/include/testbedmenu.inc`
- `pkg/packethooks/doubleclick/doubleclick.src`
- `pkg/systems/accounts/hook/onLogin.src`
- `pkg/systems/adminpanel/include/adminactions.inc`
- `pkg/systems/adminpanel/textcmd/coun/adminpanel.src`
- `pkg/systems/attributes/textcmd/admin/setglobalmultipliers.src`
- `pkg/systems/attributes/textcmd/admin/setplayermultipliers.src`
- `pkg/systems/npcpanel/textcmd/coun/npcpanel.src`
- `pkg/systems/onlineCount/commands/dev/restartCheatCount.src`
- `pkg/utils/security/include/report.inc`
- `scripts/control/can_remove_container.src`
- `scripts/include/NameChecker.inc`
- `scripts/include/canstack.inc`
- `scripts/include/dotempmods.inc`
- `scripts/include/ipban.inc`
- `scripts/start.src`
- `scripts/textcmd/admin/equip.src`
- `scripts/textcmd/admin/gcmds.src`
- `scripts/textcmd/admin/globalnoloot.src`
- `scripts/textcmd/admin/resetpw.src`
- `scripts/textcmd/coun/notes.src`
- `scripts/textcmd/coun/page.src`
- `scripts/textcmd/gm/changename.src`
- `scripts/textcmd/gm/changesex.src`
- `scripts/textcmd/gm/iteminfo.src`
- `scripts/textcmd/gm/silence.src`
- `scripts/textcmd/player/move.src`
- `scripts/textcmd/player/movebag.src`
- `scripts/textcmd/player/movebankcoin.src`
- `scripts/textcmd/seer/info.src`

Notable functional changes:
- One IP ban list (`:ipban:bannedips`) for `.ipban`, the admin panel and the login check. Entries in the old lists are carried over when it is opened.
- The login block is final, except for accounts with staff access. The staff rank test looks at the highest level on the whole account.
- `.move`, `.movebag` and `.movebankcoin` reserve both stacks and check the bags again after the Yes.
- `.wipestoragearea` really destroys the boxes of the chosen area with their contents. It refuses the World Bank, where every player's bank box is.
- `.info`: cancelling an edit no longer sets 0; freeze and move on players need level 4. `.iteminfo`: advanced page, counterparts and worn items fixed. `.page` deletes the right page. `.areas`, `.gcmds`, `.equip`, `.whereboat`, `.editcharacter` and `.globalnoloot` fixed.

Expected impact:
- Staff commands do what they say. Look through `.ipban` once: old bans count again.

---

### 26. Whole-repo review: vendors, Omega Cache, bankers, quests, hired warriors

Files involved:
- `pkg/opt/omegacache/omegacache.inc`
- `pkg/opt/quests/ai/broodkinenvoy.src`
- `pkg/opt/quests/giverwindow.src`
- `pkg/opt/quests/include/questdeath.inc`
- `pkg/opt/quests/include/questnpcgump.inc`
- `pkg/opt/quests/include/queststate.inc`
- `pkg/opt/rituals/altar/gump.inc`
- `pkg/opt/rituals/include/altarquest.inc`
- `pkg/opt/warriorforhire/include/wfhescrow.inc`
- `pkg/opt/warriorforhire/resetwfhdeaths.src`
- `pkg/opt/warriorforhire/warrior.src`
- `pkg/opt/warriorforhire/warriorforhire.src`
- `pkg/systems/playervendor/playermerchant.src`
- `scripts/ai/banker.src`
- `scripts/ai/bankerorder.src`
- `scripts/ai/highpriest.src`
- `scripts/ai/merchant.src`
- `scripts/textcmd/admin/destroyomegacache.src`
- `scripts/textcmd/player/cache.src`

Notable functional changes:
- Vendors: restocking a stack is one critical step; "wear" takes from the speaker's own backpack; a price change moves the stock so an old buy window can't use it; a following vendor handles sales; gold that doesn't fit the pack goes to the ground.
- Omega Cache: read, lease scan and write are one critical step. Every withdrawal checks access again. An item with properties of its own is moved in without merging.
- Bankers and quest givers open their windows in scripts of their own (new `bankerorder.src`, `giverwindow.src`), one per player, so a window no longer blocks the NPC.
- An altar boss belongs to the player who called it: credit and skull go there.
- Warriors for hire: the hiring question is checked again in one critical block, so a player has one living warrior. "Recover belongings" keeps what doesn't fit as paid.

Expected impact:
- Vendors, bankers and quest givers serve several players at once, and nothing is lost to a full backpack.

---

### 27. Whole-repo review: pets, boats and fishing

Files involved:
- `pkg/multis/boat/multi/listener.src`
- `pkg/multis/boat/plank/walkOn.src`
- `pkg/std/dundee/globeofsosaria.src`
- `pkg/std/fishing/crustaceantrap.inc`
- `pkg/std/fishing/crustaceantrap.src`
- `pkg/std/fishing/fishing.inc`
- `pkg/std/fishing/fishing.src`
- `pkg/std/fishing/taxidermy.src`
- `pkg/std/training/archery_butte.src`
- `pkg/std/treasuremap/decodemap.src`
- `pkg/std/veterinary/vet.src`
- `scripts/ai/animaltrainer.src`
- `scripts/ai/merchant.src`
- `scripts/ai/tamed.src`

Notable functional changes:
- `Follow()` tells "refused by the house" from other failures; after 5 refusals in a row the pet is moved to its master. "stop" ends `Fight()`.
- A loaded pet can't be stabled or sold; the pack of a pet that is mounted or released goes to the ground. The claim ticket is made before the pet goes.
- A resurrected pet goes to the owner named on its corpse, or as a claim ticket if the owner is offline.
- Trainer restock times are minutes again (10 minutes for stock, 2 hours for gold); they were read as seconds.
- Boats: an idle boat waits at most 2 minutes for its next event, so ghosts aboard are resurrected; dry dock makes the deed first; planks stop at walls and at houses the player may not enter.
- Fishing and crustacean traps work from boats, and the land check runs once per spot.

Expected impact:
- No pets, loads, deeds or catches lost. Vendor stock and gold last as long as intended.

---

### 28. Whole-repo review: monsters and spawners

Files involved:
- `config/npcdesc.cfg`
- `pkg/opt/areaspawner/include/areaspawner.inc`
- `pkg/opt/areaspawner/include/areaspawnergump.inc`
- `pkg/opt/champspawns/scripts/control.src`
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`
- `pkg/opt/orcs/bloodmist.src`
- `pkg/opt/orcs/swallow.src`
- `pkg/opt/orcs/thing.src`
- `pkg/opt/orcs/unseen.src`
- `pkg/opt/quests/ai/sutek.src`
- `pkg/opt/rituals/captor/control.src`
- `pkg/opt/spawnpoint/despawner.src`
- `pkg/opt/spawnpoint/destroypoint.src`
- `pkg/opt/spawnpoint/spawnpointmanager.src`
- `pkg/opt/versebook/ai_spirit_flock.src`
- `pkg/systems/combat/config/itemdesc.cfg`
- `pkg/systems/combat/herd.src`
- `scripts/ai/chaosmultikillpcs.src`
- `scripts/ai/chaosspellkillpcs.src`
- `scripts/ai/combat/broodabilities.inc`
- `scripts/ai/combat/chaosfight.inc`
- `scripts/ai/combat/fight.inc`
- `scripts/ai/combat/orcabilities.inc`
- `scripts/ai/combat/plantabilities.inc`
- `scripts/ai/combat/predatorabilities.inc`
- `scripts/ai/combat/trollabilities.inc`
- `scripts/ai/dragonking.src`
- `scripts/ai/fastkillpcs.src`
- `scripts/ai/glutton.src`
- `scripts/ai/instakillguard.src`
- `scripts/ai/main/barracoon.inc`
- `scripts/ai/main/chaoskillpcsloop.inc`
- `scripts/ai/main/killpcsloop.inc`
- `scripts/ai/mimickillpcs.src`
- `scripts/ai/newbiemultikillpcs.src`
- `scripts/ai/quagkillpcs.src`
- `scripts/ai/setup/modsetup.inc`
- `scripts/ai/soulwhisperer.src`
- `scripts/ai/spiderlord.src`
- `scripts/ai/sum.src`
- `scripts/ai/triwolf.src`
- `scripts/ai/waterdragonking.src`
- `scripts/include/npccast.inc`

Notable functional changes:
- The second fight loop runs the CProp abilities, so the wizard frog, vampire bat, Blama, grave spider, wight, spider lord and The Summoner use what their cards say. 15 more monsters got the hit hook their Tricks need: four throw mud, eleven have plates that fire strips.
- A monster gets its template gear once (saved CProp `TemplateEquip`).
- A champion spawn carries on after a restart. The Summoner calls each wave once. The ritual captor only looks at players.
- Item spawners let go of items a player picked up. Custom NPC and Item Group spawnpoints clean up. Spawnpoints in the south of Ter Mur are managed.
- Guards jump to anything further than 1 tile. The three enchanted crooks use `:herding:herd`.
- Speed: timed abilities look at their wait first; an AI that restarts within 2 seconds of a fight skips the setup (`#QuickStart`); the area spawner sweep only starts entries with work to do; corpse raisers can't hang the server.

Expected impact:
- These monsters are harder or, with fire against the plated ones, easier. Fewer duplicate weapons on corpses.

---

### 29. Whole-repo review: spells, songs and potions

Files involved:
- `pkg/opt/GMItems/grarkshep.src`
- `pkg/opt/GMItems/warfork_usescript.src`
- `pkg/opt/MagicWands/magicwands.src`
- `pkg/opt/alchemyplus/kegvat.inc`
- `pkg/opt/alchemyplus/newpotions.src`
- `pkg/opt/earth/earthportal.src`
- `pkg/opt/earth/summonmammals.src`
- `pkg/opt/necro/wraith_breath_delay.src`
- `pkg/opt/necro/wraithform.src`
- `pkg/opt/rituals/include/rituals.inc`
- `pkg/opt/versebook/Bardic_Boulders.src`
- `pkg/opt/versebook/Life_Balance.src`
- `pkg/opt/versebook/explode_corpse.src`
- `pkg/opt/versebook/include/versefunctions.inc`
- `pkg/opt/zuluitems/hairdye.src`
- `pkg/opt/zuluitems/infernotrap.src`
- `pkg/std/fishing/magicfish.src`
- `pkg/std/spells/SpellBook_Can_Insert.src`
- `pkg/std/spells/blade_spirit.src`
- `pkg/std/spells/start.src`
- `pkg/std/spells/vortex.src`
- `pkg/systems/combat/dualplanaronhit.src`
- `pkg/systems/combat/hooks/omegaattack.inc`
- `pkg/systems/combat/include/hitscriptinc.inc`
- `scripts/include/spelldata.inc`

Notable functional changes:
- Bardic Boulders goes through `SmartSongAoE` and physical protection. Wraith Breath always lets go. The Windsbreath cooldown is not saved.
- Wall of Stone: 0x0058 has `SaveOnExit 0`, and the new `pkg/std/spells/start.src` removes pieces left in the saved world.
- `#WandCast` holds the process id of the wand's spell. A refused fish teleport scroll keeps the scroll and gives no free cast.
- Life Balance shares the missing health evenly. Wraithform checks before it takes mana. Energy Vortex and Blade Spirits refuse a spot on a multi. Earth Portal checks the place again just before the gate opens.
- Kegs, bless, polymorph, invisibility and resurrection potions: nothing used up when it can't work.
- Speed: ammunition is looked up directly, average skill is only worked out where it is used, and area spells test safe areas last.

Expected impact:
- Fairer area effects and no wasted potions or scrolls.

---

### 30. Whole-repo review: guilds, town stones and the rest

Files involved:
- `pkg/items/donationbox/include/donationbox.inc`
- `pkg/items/doors/include/settings.inc`
- `pkg/items/evilHomeDecor/items/bedOfNails/walkOn.src`
- `pkg/items/houseExtras/include/settings.inc`
- `pkg/items/sysbook/bookShelfMonitor.src`
- `pkg/items/sysbook/commands/test/shelfstock.src`
- `pkg/multis/multiCommands/include/multicommands.inc`
- `pkg/multis/staticHousing/include/settings.inc`
- `pkg/opt/Donator/donatorrecall.src`
- `pkg/opt/alchemyplus/newpotions.src`
- `pkg/opt/arcomage/include/arcocards.inc`
- `pkg/opt/arcomage/pvpmatch.src`
- `pkg/opt/christmas/Christmasgifts.src`
- `pkg/opt/guilds/commands/player/guilds.src`
- `pkg/opt/guilds/guild_uniform.src`
- `pkg/opt/guilds/include/guildconstants.inc`
- `pkg/opt/guilds/include/guildlists.inc`
- `pkg/opt/guilds/include/guilds.inc`
- `pkg/opt/guilds/include/guildstonepicker.inc`
- `pkg/opt/guilds/include/guilduniform.inc`
- `pkg/opt/lootlottery/use_lootbag.src`
- `pkg/opt/roleplaying/rperstone.src`
- `pkg/opt/roleplaying/walk_on_rpergate.src`
- `pkg/opt/shrinelords/shrinewindow.src`
- `pkg/opt/townstones/textcmd/admin/fixstone.src`
- `pkg/opt/townstones/textcmd/admin/gettowngold.src`
- `pkg/opt/townstones/textcmd/admin/removetownmember.src`
- `pkg/opt/townstones/textcmd/player/playerruntowns.src`
- `pkg/opt/townstones/tstone.inc`
- `pkg/opt/townstones/tstone.src`
- `pkg/packethooks/packethook/packethook.src`
- `pkg/std/tailoring/scissors.src`
- `pkg/utils/mdgumps/include/gumps_ex.inc`
- `scripts/ai/gambler.src`
- `scripts/include/speech.inc`
- `scripts/items/mboard.src`
- `scripts/items/pvp.src`
- `scripts/items/pvp2vs2.src`

Notable functional changes:
- Guilds: page 2 of the applicants acts on the right name; a disbanded guild leaves no requests behind and frees its applicants; an old master menu stops working after a hand-over; a uniform that can't be made is refunded.
- Town stones: read again after every window, no longer reserved while one is open; votes stay with their candidate.
- Blackjack Double Down needs the gold. Scissors and dungeon drops only work on what the player really has. The message board checks who may edit or delete.
- Restarts: the PvP arena, the donation box list and bookshelf restocking come back right.
- Speed: the guild lists and colours are in `guildlists.inc`, included only by `guilds.src`; Arcomage reads one card instead of copying the deck; text windows keep their letter widths.

Expected impact:
- Guild and town votes and requests can't get stuck.

---

### 31. Whole-repo review: loot, shared includes and config

Files involved:
- `config/corpses.cfg`
- `config/equip.cfg`
- `config/itemdesc.cfg`
- `config/nlootgroup.cfg`
- `config/npcdesc.cfg`
- `pkg/items/tools/config/itemdesc.cfg`
- `pkg/opt/areas/include/areapolicy.inc`
- `pkg/opt/summoning/checkclasse.src`
- `pkg/std/snooping/stealme.cfg`
- `scripts/control/skilladvancerequip.src`
- `scripts/include/classes.inc`
- `scripts/include/random.inc`
- `scripts/include/spelldata.inc`
- `scripts/include/starteqp.inc`
- `scripts/textcmd/test/unloadcfg.src`

Notable functional changes:
- A monster gives as many different loot items as it rolled. 21 monsters pointed at loot groups that don't exist and have one now.
- New weapon drops take their effect chances from the config: Blinding 10 times as often as before, Fury 7 times, Poisoned about half as strong.
- Gear with a skill bonus keeps it after a restart.
- Shared includes do less work when a script starts and read each config once. The backpack walk per craft (E09) is only partly done: the shortcuts left weren't clearly safe.

Expected impact:
- More loot and stronger new effect weapons. The balance of both is to be looked at later. Every item of sections 23 to 31, with what it was and what it is: `ainotes/code-review-fixlog-20261221-full-review.md`.

---

### 32. Champion and ritual altars

Files involved:
- `pkg/opt/champspawns/scripts/oncreate.src`, `pkg/opt/rituals/altar/create.src`

Notable functional changes:
- With the current `pol.exe`, `item.realm` is an error while an item's CreateScript runs. New champion and ritual altars got only their first piece, and a champion altar never started. The building part now runs as a script of its own once the altar stands. A ritual altar removes itself if its second piece can't be made.

Expected impact:
- New altars are complete. An altar made while this was broken has to be removed and placed again.

---

### 33. Item colours, static house prices, custom house signs

Files involved:
- `config/servspecopt.cfg`, `pkg/mobiles/npcs/animaltrainer/config/itemdesc.cfg`, `pkg/opt/champspawns/config/itemdesc.cfg`
- `pkg/multis/staticHousing/config/settings.cfg`, `pkg/multis/staticHousing/documentation/How to use this staticHousing package.txt`
- `pkg/multis/customhousing/signcontrol.src`, `pkg/multis/customhousing/sign.src`, `pkg/multis/customhousing/include/house.inc`, `scripts/misc/customhousecommit.src`
- `pkg/systems/combat/herd.src` (deleted; the crooks use the herding package)

Notable functional changes:
- `ItemColorMask` is 0x7FFF instead of 0x4FFF, so item colours up to 16383 are kept instead of wrapping. Two item colours that relied on the wrap were set to the colour players already saw.
- The default price for a static house is 3,000 gold a tile instead of 1,000. Section 58 replaces it: it only counts when `PricePerSquareDeterminedBy` is set back to Default. The staff guide of the package is rewritten.
- A custom house sign waits up to 10 seconds for the link to its house, and a missing `homeinfo` is repaired. Demolishing such a house crashed the script.
- A house design refused for lack of gold while the design tool was closing left the house doors unlocked. They are locked and the teleporters linked again right away.

Expected impact:
- Only static houses set up from now on use a new price.

---

### 34. Crafting faults found by the Crafter tests

Files involved:
- `pkg/utils/itemUtils/include/itemUtil.inc`
- `pkg/std/tinkering/tinker.cfg`, `pkg/std/tinkering/itemdesc.cfg`, `pkg/std/tinkering/tinkeringfunctions.inc`
- `pkg/opt/omegacache/omegacache.inc`, `scripts/include/resourcemanager.inc`
- `pkg/opt/crafterboost/itemdesc.cfg`, `make_crafter_boosts.src`, `mendingoil.src`, `refiningitem.src`
- `pkg/std/bowcraft/bowcraft.src`, `pkg/std/salvage/salvage.src`

Notable functional changes:
- `useItem_check` with `ITEM_WILD` used `CheckLosAt` on the item's own tile, which the item itself blocks. It uses `CheckLineOfSight( mobile, item )` now, so the 203 items with the rotate script turn from any spot in reach.
- `tinker.cfg` has the entries 0xfffe (explosion potion, skill 71) and 0xffff (poison potion, skill 77) again. `SetTrap` reads them; without them it ended without a message since 2026-09-13. A missing entry gives a message now.
- Glass recipes with `Exceptional 0` (Empty Bottle, both Empty Flasks) are made without material colour, quality or properties, so they merge with bought ones. Empty Flask 0x183A is `Exceptional 0` too.
- The Omega Cache marks its open window with the script's pid (`#omegacache_pid`) besides the time. A mark whose script is gone no longer blocks.
- The four refining products have `StackLimit 1`. A new one used to merge into an old stack of the same colour and overwrite its name and quality. One use takes one from an old stack, and a partly used old stack of oil shares the loss over its charges.
- Names of parts that are plural already end in `%%` in `itemdesc.cfg` ("gears%%"), so the engine adds no second "s". `StripPluralMarks` (taken out of `GetItemDisplayName`) cleans a stored `BaseName` for the cache and material windows.
- Plain logs have no name in `carpentry.cfg`; bowcraft adds the wood's name only when there is one.
- Salvage ends with the last item instead of waiting for one more loop, and raw materials are no candidates.
- `tailoringfunctions.inc` and `craftingfunctions.inc` (`ApplyMaterialProperties`): cloth has no entry in tailoring.cfg, so every craft with it logged a GetConfigStringArray script error. The entry is checked first now. No direct gameplay change.

Expected impact:
- Empty Bottles crafted before this patch keep their colour and stay a separate pile.
- The config changes need a full restart.

---

### 35. Training dummies, archery buttes and Teleport (found by the Paladin tests)

Files involved:
- `pkg/std/training/dummy.src`, `pkg/std/training/archery_butte.src`
- `pkg/std/spells/teleport.src`

Notable functional changes:
- Both training scripts read `who.weapon.skillid`, which weapons don't have. The dummy fell back to Wrestling for every weapon, and the butte refused every bow. They use `GetSkillIdByAttributeId( who.weapon.attribute )` now.
- Teleport ended without a message when the caster or the target spot was on a multi (house or boat). Players get a message for each now. Where you can teleport hasn't changed.

Expected impact:
- Swords, maces and fencing weapons train their own skill on a dummy, and bows train Archery on a butte, both up to 25.

---

### 36. Refused Magery scrolls (found by the Paladin and Warrior tests)

Files involved:
- `scripts/include/spelldata.inc`

Notable functional changes:
- `TryToCast` refuses a Magery scroll above the class's circle limit before it takes the casting options, so `ScrollSpellReachedCast` reports a refusal and the scroll is kept. The spell's own check, which gives the same answer, only ran afterwards. All 64 Magery spells check the circle listed in `spells.cfg`, so nothing new is refused. Books, wands and the Necromancy, Earth and Holy scrolls are unchanged.
- `ScrollSpellReachedCast` keeps the pid of the spell script. It asked an ended script for it, which logged an error for every refused scroll.

Expected impact:
- A Warrior keeps a Bless scroll, and a Crafter an eighth-circle one. Teleport scrolls from fishing use the same check.

---

### 37. Monsters: the gargoyles

Files involved:
- the shared config files of section 14, `pkg/std/treasuremap/guardians.cfg`
- `scripts/ai/combat/gargoyleabilities.inc`, `pkg/opt/orcs/{gargchampion,heartfire,manacle,countdown,ordanord,stormeye,longwinter,holdgate,kindle}.src`, `pkg/opt/orcs/thing.src`, `pkg/opt/orcs/itemdesc.cfg` (Item 0x4000FC)
- `scripts/ai/combat/{orc,troll,giant,brood}abilities.inc`, `scripts/ai/combat/fight.inc`, `scripts/ai/setup/modsetup.inc`, `scripts/ai/setup/setup.inc`, `scripts/include/orcdamage.inc`, `scripts/include/spelldata.inc`, `pkg/std/snooping/snooping.src`

Notable functional changes:
- 455 templates in twelve clans, 35 ordinary monsters in tiers 1 to 8 and three bosses each (lesser / boss / super):
  - Usurpers: the Captain of the Guard / the Regent / the False King
  - Codex: the High Priest / the Book Burner / the Blind Seer
  - Passion: the Flamebearer / the Sword Saint / the Voice of Passion
  - Unchained: the Chainbreaker / the Liberator / the First Unchained
  - Exodus: the Controller / the Overseer / the Third Statue
  - Kings: Niporailem / the King's Champion / the Buried King
  - Stoneborn: the Quarrymaster / the Marble Queen / the Mountain's Heart
  - Furnace: the Forgemaster / the Slag King / Zhelkas, the Iron Helm
  - Exiles: the Glaive Master / the Exile Chief / the Dust Queen
  - Alucinor: the Rime Captain / the Clan Mother / the Long Winter
  - Wardens: the High Enforcer / the Destroyer / the Warden of the Gate
  - Court: the Fanged Baron / the Countess / the Vrykolakas, whose fight and loot are untouched
- `gargoyle`, `stonegargoyle`, `flamegargoyle`, `frostgargoyle` and `stoneharpy` keep their template names and have a place in a clan. Kalabar is untouched.
- 439 are on the player bodies 666 and 667 and wear gargish pieces from their gear set: 30 NPC-only items 0x39100-0x3911D (cloth, leather, plate, stone, robes, shields, apron, epaulets, sash, glasses). No `AR` key: the engine adds up what they wear. CProp `PhysicalProtection` makes up what plate lacks for its tier. `WornNoLoot` keeps the clothes out of the loot.
- 2026-12-22: the 51 robed casters, cursers and healers carry `PhysicalProtection s1d6+0`, rolled on each spawn by `npcrollprops.inc`. Their robe is worth 5 AR.
- CProp `EitherSex i1` (`modsetup.inc`): every second one is a woman, in the women's pieces (itemdesc key `WomanGraphic`, `GargoyleWomanWear()`). `setup.inc` leaves her body alone. Names that say which (Dust Witch, Slag Boy) are fixed.
- CProp `Flies i1` (`GargFlight()`, called by `fight.inc`): with the target more than 4 tiles away, or no closer after three steps, it flies there over gaps and low walls, 90 ms a tile, 8 seconds between two flights. Scripts cannot change `movemode`, so it is a short flight, shown with the flying flag of packet 0x77 and the take-off and landing moves of 0xE2.
- Eleven super boss words: `champion`, `foretell`, `heartfire`, `manacle`, `countdown`, `ordanord`, `breakapart`, `forgeheat`, `stormeye`, `longwinter`, `holdgate`. Seven for casters and healers: `silence` (`#Silenced`, `TryToCast()`), `kindle`, `shackle` (`#Shackle`), `leech`, `cleanse`, `litany`, `mendsdead`. The numbers are explained at the top of `gargoyleabilities.inc`.
- More shared moves can carry a monster's own words: `SayShout`, `SayRanks`, `SayHurl`, `SayForge`, `SayShock`, `SayHorn`, `SaySteam`, `SaySmash`, `SayMouth`, `SayGate`, `SayPlate`, `SayPlates`, `SayRetreat`, `SayOldMagic`, `SayRocks`, `SayWave`, `SayCrown`, `SayGaze`. `VolleyArt` and `VolleyHue` change what a volley drops.
- Weapons 0x38EF2-0x390B8, loot groups 24000-25170, spawn groups 2400-2518. The gear sets `scribe` and `miner` belong to merchants, so the gargoyles use `scribegargoyle` and `minergargoyle`.
- Treasure map guardians: twelve more in group 5, eleven in group 6. Gargoyles can be snooped and stolen from.
- `hitscriptinc.inc`: one more check for a fighter that dies during its own swing.
- `orcabilities.inc`: the word `plates` checks its 30 seconds without fire before the new hit counts, so the plates close again also when the next fight opens with fire.

Expected impact:
- Twelve complete families that look like people instead of recoloured monsters. The family groups spawn nothing until staff set an area or spawnpoint to them.

---

### 38. Orc, daemon, undead, giantkin, broodkin and elemental casters

Files involved:
- `config/npcdesc.cfg`
- `scripts/ai/combat/{orc,brood,undead,predator}abilities.inc`, `pkg/opt/broodkin/rift.src`

Notable functional changes:
- 45 orc, goblin, kobold and minotaur casters and healers and 42 daemon ones had only their spells. Each has one more move now (CProp `Tricks`; the Sphinx Seer `ReflectEvery`), and no two in a clan share one.
- They use words the shard already had, with lines of their own. New: `SayRift`, `SayGrave`, `SaySwap`, `SayDream`, `SaySpit`, `SayPot`.
- 16 undead and 13 giantkin casters and healers got one the same way (config only; the Ironheart Eye-Seer has `ReflectEvery`). Nobody else in their clan uses the same word. The six undead ritual bosses are untouched.
- 18 broodkin and 30 elemental casters and healers got one too (config only; the Red Solen Apprentice has `RangedSpit`, the Shimmering Effusion `ReflectEvery`). The Tainted Shrines and the creatures players summon are untouched; the elemental bosses are in section 40.
- 88 Broodkin templates carry CProp `Clan` now (`terathan`, `ophidian`, `redsolen`, `blacksolen`, `snakeman`), so the family heals, the cleanse and the war chant only help their own side.
- `rift` takes its damage from the word (`rift:lo:hi`); without numbers it is 110 to 150 as before.

Expected impact:
- Casters and healers of these families are told apart by what they do, not only by their spells.

---

### 39. Worn-out armor, .showclasse and the title master (found by the Warrior tests)

Files involved:
- `pkg/systems/combat/hooks/omegaattack.inc`
- `scripts/textcmd/player/showclasse.src`
- `scripts/ai/titlemaster1.src`

Notable functional changes:
- `GetHitArmor` passed over armor whose AR had rounded down to 0 (ordinary platemail at 2 durability), so it never took its last hits and never broke. It is returned now when nothing with AR covers the spot. Items without an AR in itemdesc are still passed over.
- `.showclasse` names the class from `GetPrimaryClasseId`, the higher level. It stopped at the first class in list order.
- The title window read one entry past the start of the skill list, which logged an error every time it opened. No direct gameplay change.
- The title master offers the title of the class with the highest level (`FillInArrays`, new `ClasseTitleIndex`). It took the first class in a fixed order.

Expected impact:
- Armor that was stuck at 1 or 2 durability breaks after some more hits. Repair it before then.

---

### 40. The elemental boss fights

Files involved:
- `scripts/ai/combat/elementalabilities.inc`, `pkg/opt/orcs/{elcharges,elcoal,elorbit,elpools,elshare,moltentrail}.src`
- `scripts/ai/combat/orcabilities.inc`, `pkg/opt/orcs/thing.src`, `pkg/opt/orcs/itemdesc.cfg` (Item 0x4000FD), `config/npcdesc.cfg`

Notable functional changes:
- The five elemental bosses and five super bosses had only spells or a weapon effect. Each has a move of its own now, set by CProp `Tricks`. The numbers are explained at the top of `elementalabilities.inc`:
  - `lee` (Warden of Old Skies): a gale from one side; only the 3 tiles behind him are safe.
  - `charges` (the First Breath): players are charged blue or yellow; two different ones cancel out, two of the same shock each other. The boss takes the odd one.
  - `molten` (the Magma Lord): molten ground under him, growing while he stands still.
  - `coal` (Cinderlord): a burning coal that passes to whoever is close; carried back to him it costs him 3% of his health and stops his casting.
  - `thirst` (the Unquenched): drinks mana and stamina within 6 tiles and heals by it.
  - `remembers` (Memory of the Deep): three pools to step into in the order they lit.
  - `orbit` (the Bedrock): three boulders circle it 3 tiles out.
  - `pillars` (World-Pillar): at 75, 50 and 25% health four pillars take three quarters of the damage off it; only its own stamp breaks them.
  - `openheart` (the Blightheart): double damage taken for 6 seconds, and poison for whoever hits it from within 2 tiles.
  - `sharerot` (the Mother of Rot): a burst that is split between those who stand together.
- Each super boss also has one shared move: `smokestep`, `burrow`, `dream`, `rockfall`, `withering`.

Expected impact:
- These ten fights ask for more than hitting back. All ten can be done alone.

### 41. Skill training, .ipban and hover texts (found by the Accounts tests)

Files involved:
- `scripts/ai/merchant.src`, `scripts/ai/animaltrainer.src`
- `pkg/opt/ipban/textcmd/admin/ipban.src`, `pkg/opt/omegamounts/textcmd/test/mountdyerarity.src`
- `pkg/packethooks/megacliloc/toolTips.src`, `pkg/packethooks/megacliloc/mobiledata.src`

Notable functional changes:
- Merchants and animal trainers teach skills again. The scripts read the window's answer with `data.keys()`; a window's answer only has `data.keys`, without brackets, so the loop never ran: no gold taken, nothing taught. The same fault is fixed in "Remove IP" of `.ipban` and in the mount dye rarity window. Dictionaries still need the brackets.
- The hover text of player vendor stock uses the singular ("arrow"), like the buy list. `toolTips.src` only knew the NPC merchants' storage bag (0x1966A); new `IsVendorStock` also knows a player vendor's own 0xE7C boxes by their name.
- Players see the "Owner:" line on pets and summons, as the 3.0.6 notes said. It was staff only. Creatures that serve a monster don't show it to players.

Expected impact:
- Players can buy skill from townspeople again, up to the trainer's limit.

---

### 42. Monsters: the humans

Files involved:
- the shared config files of section 14, `pkg/std/treasuremap/guardians.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `scripts/ai/combat/humanabilities.inc`, `pkg/opt/orcs/{barrels,barreltap,leaks,ninewords,latecut,lamps,quarantine,faeriefire,thedance,lightbeam,thinice,minecarts,wolfbite,heelshadow}.src`, `pkg/opt/orcs/thing.src`, `pkg/opt/orcs/itemdesc.cfg` (Items 0x4000FE-0x400101)
- `scripts/ai/combat/orcabilities.inc`, `scripts/ai/setup/modsetup.inc`, `scripts/ai/setup/setup.inc`, `scripts/include/orcdamage.inc`, `pkg/std/snooping/snooping.src`
- `pkg/systems/oldmobedit/textcmd/admin/newmobedit.src`, `scripts/ai/doppelganger.src` (deleted)

Notable functional changes:
- 646 templates in seventeen clans, 35 ordinary monsters in tiers 1 to 8 and three bosses each (lesser / boss / super):
  - Rogue Kingdom: the Toll Baron / the Highwaywoman / the Rogue King
  - Black Tide: the Bosun / the Quartermaster / the Dread Admiral
  - Iron Fist: the Iron Confessor / the Dark Lancer / Lord Cain
  - Sorcerers' Circle: the Master of Winds / the Dean of Ashes / the Archmage of Nine Words
  - Fellowship: the Recruiter / the Voice of Unity / the Hand of the Guardian
  - Black Order: the Sect Mother / the Masterless General / the Black Daimyo
  - Yomotsu: the Pit Elder / the Mine Lord / the Lady of Yomi
  - Shabooli: the Witch Doctor / the Amazon Queen / the Spirit King
  - Tainted: the Pale Physician / the Plague Bishop / the Plague Lord
  - Dark Elves: the Drider Huntress / the First Daughter / the Spider Matron
  - Fey Court: the Centaur Chieftain / the Siren Queen / the Queen of Thorns
  - Host: the Herald of the Nemesis / the High Archangel / the Archangel Lord
  - Blackthorn's Legion: the Inquisitor / Kabur the Warlord / Blackthorn
  - Frost Reavers: the Bear Jarl / the Shield Queen / the High King of the Ice
  - Rust Dwarves: the Gatewarden / the Runefather / the King Under Rust
  - Moonbound: the Hedge Witch / the Pack Father / the First Wolf
  - Dark Brotherhood: the Poison Master / the Speaker / the Listener in the Dark
- 98 of them are old templates that keep their names (`brigand1`, `evilmage`, `drow` and so on); 548 are new. 54 humans are untouched: quest givers, Arcomage players, race plaza guides, the Soul Whisperers, Sutek's and the Soul Whisperers' summons, Gin.
- Gone: `child`, `doppelganger` with its script, `nemesislord`, `scourgebattlemasterlord`, `scourgeinfiltratorlord`, `scourgeterminatorlord`.
- 568 wear real clothes and armour from their gear set: 100 NPC-only pieces 0x39120-0x39183. No `AR` key: the engine adds up what they wear, and CProp `PhysicalProtection` makes up what is missing for the tier. 59 robed casters, cursers and healers roll theirs (`s1d6+0`). `WornNoLoot` keeps the clothes out of the loot. 26 ride: horses, ostards, capybaras, swamp dragons, a storm wolf, a war boar, a ridgeback, a giant beetle, a Hai Riyo and a polar bear (npcdesc key `mount`).
- `uoconvert.cfg`: the light brown horse 0x3E9F added to `Mounts`. It was the only ordinary horse missing, so `config/tiles.cfg` had it on layer 17 and not equippable, and its rider showed no mount. Run `uoconvert tiles` and copy the new `tiles.cfg` to `config` on every server (both are outside git); nothing else in the file changes, and no client change is needed.
- `EitherSex i1` (`modsetup.inc`) also works for the human bodies 400/401 and the elven 605/606; 373 use it. Dark Elves have the elven body, dwarves the Dwarf skin colours.
- CProp `TwoShapes i1` (`setup.inc`) and the word `twoshapes`: the First Wolf changes between man and wolf, with his body, his gear set (`firstwolfman`, `firstwolf`) and CProp `Type`. Human slayers work on the man, Animal slayers on the wolf.
- The seven werewolves are Type Human now, not Animal.
- Seventeen super boss fights: `barrels`, `leaks`, `joust`, `ninewords`, `threerules`, `latecut`, `lamps`, `totems`, `quarantine`, `faeriefire`, `thedance`, `lightbeam`, `chessmove`, `thinice`, `minecarts`, `wolfbite`, `heelshadow`. The numbers are explained at the top of `humanabilities.inc`. Every caster and healer has a move of its own; those are words the shard already had.
- `orcdamage.inc`: while the faerie fire burns (`#FaerieLight`), only the player who carries it hurts the Spider Matron in full.
- Weapons 0x39200-0x39486, loot groups 26000-27680, spawn groups 2600-2768, area group 2770 for the bosses that stayed. The gear sets `taintedmage` and `farmer` belong to others, so the humans use `taintedmagehuman` and `farmerhuman`.
- Humanoid champion spawn, level 3: the Robber Baron in place of the Rogue King (`brigandking`), who is a super boss now.
- Treasure map guardians: 16 more in group 5, 17 more in group 6. Humans can be snooped and stolen from.
- Higher-tier humans and werewolves are out of the mixed spawnpoint groups; they come back with their families.

Expected impact:
- Seventeen complete families of people. The family groups spawn nothing until staff set an area or spawnpoint to them.

### 43. Staff tools

- Internal account and session logging updated. Details are kept in the private staff notes.

### 44. Day and night, and the Globe of Sosaria (found by the World tests)

Files involved:
- `regions/light.cfg`, `pkg/std/daynight/daynight.src`
- `pkg/std/dundee/globeofsosaria.src`, `pkg/items/shadowThemePack/config/itemdesc.cfg`

Technical changes:
- Light regions only existed on the old `britannia` map, so the played maps stayed at `DefaultLightLevel` (10). New regions `DaySosaria`, `DayIlshenar`, `DayMalas`, `DayTokuno` and `DayTerMur` cover them, and `Under...` regions after them keep the dungeon areas of `regions.cfg` at 10. A new dungeon outside those ranges needs a `Range` line there.
- `daynight.src` works the level out from the time every 5 seconds and sets it when it changed: night 20, day 0. It is right straight after a restart; before, it waited for the next dusk or dawn. The two opposite time zones of the old map now follow the same clock.
- Item 0x3660 has its script and its live name `globeofsosaria` back (`.create globeofsosaria`). The globe follows the live shard: 8 hours instead of 24, the player's own town stone first, never Randorin for players. It searches `britannia_alt`. The cooldown stays a saved property, and it still refuses to work where Recall does.
- The carpentry deed builds its globe from the same item. Those carry `DeedObjType` and stay furniture, because the town upgrade costs 1,000,000,000.

Expected impact:
- Outdoors is brighter by day and darker at night than the constant level it had.

### 45. New colour table: every colour number in the repo (Plan C)

Files involved:
- 158 config and script files; the largest are `config/npcdesc.cfg`, `config/equip.cfg`, `config/itemdesc.cfg` and `pkg/opt/decoratefacets/decorations/britannia_alt/doors.cfg`
- Rewritten by hand: `pkg/opt/guilds/include/guildlists.inc`, `pkg/opt/Events/include/bag.inc`, `scripts/include/events.inc`, `pkg/opt/shilitems/trashcanofwonders.src`, `pkg/opt/powerhour/textcmd/player/setph.src`
- Generated again: `pkg/opt/omegamounts/huenames.cfg`

Technical changes:
- The client gets a `hues.mul` with 5,997 hues instead of 3,000: the original colours at 1-3000, beta's own colours at 3001-3987 and the live shard's at 3988-5997. Numbers up to 1058 did not move.
- TazUO draws text in a hue's brightest shade (31) and the ZH2.5 client in a middle one (about 17), so 12 message colours had the live number but looked different: rare items on Item ID were white instead of cyan, and the champion spawn and "first to reach level" broadcasts were black. Those 12 (1176, 1584, 1585, 1949, 2555, 2567, 2569, 2573, 2578, 2580, 2589 and 2601 on ZH2.5) now use hues whose brightest shade looks like live's text, in 148 places in 27 files.
- Items, NPCs, gear sets, effects and gump pictures have the number that shows the colour they had on beta.
- Messages, speech, broadcasts, name colours, `.showcaps` and gump lines that are the same on the live shard have the number that shows the live shard's colour. House signs and redesigned gumps keep beta's.
- Random colour ranges whose colours moved are lists now (event chests, rare dyes). The guild colour picker reads a written-out list of 1,099 colours: the same palette in the same order, with 192 repeats taken out.
- The Witch Bat (`bat`) has the bat body 317 in near-black (hue 1109). It was body 6, a bird, which its old hue 5555, past the old table, drew solid black. The see-through listener and phase spider use 16385.
- Not changed: the default message colour, and the test commands that work a colour out. The mount dyes are in section 52.

Expected impact:
- Needs the client patch with the new `hues.mul`, the rewritten map statics and the TazUO fix for hues above 3000. With the old client files, many items and monsters show wrong colours.
- The beta save needs the same change once, on a copy, before it goes live: worn and carried items, hair, pets, guild colours and mounts.

---

### 46. Monsters: the dragons

Files involved:
- the shared config files of section 14, `pkg/std/treasuremap/guardians.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `scripts/ai/combat/dragonabilities.inc`, `scripts/ai/killpcs.src`, `scripts/ai/bossprop.src`, `scripts/include/dragonbreath.inc`, `pkg/opt/orcs/include/strikes.inc`, `pkg/opt/orcs/itemdesc.cfg` (Item 0x400102)
- `pkg/opt/orcs/{airbubble,baddreams,burnnests,clutch,countdown,crimsonmeteor,duststorm,echo,elwaves,frozensolid,headwind,holdgate,lamps,loosebones,mirrorhide,orbroll,ordanord,powderkegs,quarantine,rifts,samegrave,striketap,thegong,thehunt,thehush,thepull,threeanswers,tookind,tworifts,wellofsouls,whirlpool,wingbeats}.src`
- `scripts/ai/combat/orcabilities.inc`, `scripts/include/orcdamage.inc`, `scripts/include/spelldata.inc`, `scripts/ai/tamed.src`, `scripts/ai/combat/firecombatevent.inc`, `pkg/opt/zuluitems/dragoneggs.src`, `pkg/std/snooping/snooping.src`

Notable functional changes:
- 504 templates in twelve broods, 35 ordinary monsters in tiers 1 to 8 and seven bosses each (two lesser / three bosses / two super):
  - Brood of Destard: the Egg Keeper, the Wyrmguard Captain / the Great Wyrm, Dartane of the Wyrmguard, the High Priestess of Dawn / Talornia, Queen of Destard, the Sire of Thirty
  - Frostflight: the Hoard Guard, the Blood Hunter / the White Wyrm, Drogeni the Enchantress, the Glacier Wyrm / the First Cold, the Singing Widow
  - Shadow Brood: the Whisperer, the Dusk Drake / the Dragon Lord, the Blind Wyrm, the Shadow Regent / the Midnight Wyrm, the Nightmother
  - Bone Brood: the Rattling Drake, the Marrow Priest / the Grave Sire, the Rotting Queen, the Plague Wyrm / the Dracolich, Sepulchra
  - Stygian Brood: the Orb Bearer, the Cinder Drake / the Crimson Dragon, the Abyssal Wyrm, the Lava Tyrant / the Stygian Dragon, the Orb Tyrant
  - Umbrascale: the Nest Guardian, the Void Drake / the Brood Mother, the Umbrascale Champion, the Umbrascale Ascendant / the Umbrascale Matriarch, the Rift Sire
  - Storm Court: the Great Hiryu, the Shrine Keeper / the Yamandon, the Jade Dragon, the Storm of Mount Sho / Serado the Awakened, the Endless Coil
  - Swamp Brood: Longtooth, the Dragoon Captain / the Poison Dragon, the Moss Wyrm, the Beastmaster of Yew / Draxinar the Riddler, the Dragoon General
  - Deep Brood: the Reef Drake, the Tide Caller / the Water Dragon, the Elder Sea Serpent, the Pearl Wyrm / the Island That Swims, the Maelstrom Queen
  - Scaled Tribes: the Egg Thief, the War Drummer / the Lizardman King, the Swamp Oracle, the Shield of Cabirus / Iss'leek the Red, Ishtass, the Silent One
  - Bright Court: the Herald, the Temple Drake / the Celestial Dragon, the Golden Dragon, the Silver Dragon / the Platinum Emperor, the First Dawn
  - Stone Brood: the Tunneller, the Cave Mother / the Great Earth Wyrm, the Sand Wyrm, the Rust Dragon / the Mountain That Breathes, the Lodestone Wyrm
- 108 are old templates that keep their names; 396 are new. The twelve ritual, quest and summoned dragons are untouched. Gone: `dragonpinetail`, `drake`, `firedrake2`, `tinydragon`.
- Twenty-four super boss fights, words of CProp `Tricks`: `clutch`, `firerun`, `frozensolid`, `echo`, `wingbeats`, `baddreams`, `loosebones`, `samegrave`, `crimsonmeteor`, `orbroll`, `burnnests`, `tworifts`, `thegong`, `twoends`, `threeanswers`, `riderandmount`, `spinningshell`, `whirlpool`, `thehunt`, `thehush`, `mirrorhide`, `tookind`, `fiveholes`, `thepull`. The numbers are explained at the top of `dragonabilities.inc`. Only `killpcs.src` loads that file and hands its two functions to `orcabilities.inc` (`oa_dragon_always`, `oa_dragon_timed`): with it in every AI, eleven AIs went over the compiler's 64 KB of data. A super boss with one of these words needs `Script killpcs`.
- **Breath.** The element is the brood's (CProp `BreathElement`), for wild and tamed dragons; it was always fire. CProp `BreathShare` caps the share of the breather's health the breath does (30% without it). The Golden Dragon's keeps its breath at about 240 at full health, as today, although it has more health now.
- **Pets.** Lesser bosses take 2 pet slots, bosses 3 as before. Bosses need 150 Taming, lesser bosses roll 130 to 150, super bosses can't be tamed. A dragon egg that turns out to be a boss hatches wild below 150 Taming (`dragoneggs.src`).
- Things a boss puts down can be struck (Item 0x400102, `strikes.inc`): a swing, a shot or a double click from 2 tiles is one blow.
- No boss fight asks a player to go and stand on a spot any more. Thirteen older ones changed: `powderkegs` (was `leaks`), `lamps`, `quarantine`, `threerules`, `countdown`, `ordanord`, `duststorm` (was `stormeye`), `holdgate`, `headwind` (was `lee`), `remembers`, `rifts`, `airbubble`, `wellofsouls`. What sections 16, 20, 37, 40 and 42 say about them is the old fight. `leaks.src`, `stormeye.src` and `elpools.src` are gone, and Item 0x4000FE.
- Dragonkin champion spawn: its waves are sorted by the new tiers (3, 4, 5-6, 7-8), and the Celestial Dragon, a boss, is out of the last one.
- Weapons 0x39500-0x396FB, one worn piece 0x39700, loot groups 28000-29181, spawn groups 2800-2918, area group 2920 for the ones that stayed. Treasure map guardians: 31 more in group 5 (all 36 dragon bosses stand in it now), 24 more in group 6. Dragonkin can be snooped and stolen from.
- Spawnpoint groups 51, 56, 59, 60 and 106 (Fire Dragons, Undead Dragons, Dragons, Elder Dragons, Destard3) are empty: every dragon in them moved to its brood's groups.

Expected impact:
- Twelve complete broods. Their groups spawn nothing until staff set an area or spawnpoint to them; that includes the places that used the five empty groups.
- Tamed dragons do their brood's element instead of fire.

---

### 47. Every NPC has a spawn group

What changed
- `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`: every template in `npcdesc.cfg` is now in at least one group of both files. 531 were in neither, 26 only in the area groups and 18 only in the spawnpoint groups. The new groups have the same number in both files.
  - 3000-3075: the townsfolk, ten numbers a race (food and inns, crafters, builders, scholars, traders, townsfolk). 3080-3090: people of no race (commoners, guards, services, quest givers, Arcomage players, race plaza guides, Shrine Lords, player vendors).
  - 3100-3108: helpers of bosses (3108: the three wolves the Storm Beast splits into). 3110: second forms. 3120: what players summon. 3130: whistle mounts. 3140: staff tests.
  - 3200-3230: quest and ritual bosses by slay type. 3240: the Tainted Shrines. 3250: the Evil Pumpkin. 3260: the champions.
  - Seven old animals that were only in the spawnpoint groups (`daemon_lizard`, `goldensnake`, `seamonster3`, `seaserpent2`, `snake3`, `tiny_orc`, `wolf5`) are deleted. The spawnpoint groups also got the wildlife (600-622, 690-694), 2770 and 2920 from the area groups.
- `pkg/opt/testbed/include/testbedbuild.inc`: an area group with the line `testbed 0` gets no pens. The townsfolk, helpers, summons, whistle mounts, staff tests and champions (which have arenas of their own) carry it.

Expected impact
- Nothing spawns by itself: a group is only used where an area or a spawnpoint is set to it.
- Groups 3100-3140 are there to be complete. Most of their NPCs vanish or do nothing when they are spawned alone.
- The test bed gains 33 pens: the quest and ritual bosses, the Tainted Shrines and the Evil Pumpkin.

### 48. Test bed: fewer squares, and the group list in pages

What changed
- `pkg/opt/testbed/include/testbed.inc`, `testbedbuild.inc`, `testbedmenu.inc`, `pkg/opt/testbed/keeper.src`: layout 3. The slay types share the squares; each starts on a row of its own.
  - Ordinary monsters: pens of 10 x 10, 19 side by side in 9 rows (171 a square; it was 112 of 14 x 14). Lesser bosses, bosses and super bosses keep pens of 14 x 14 with an empty stall between them, in squares of their own. Champions keep their arenas.
  - The whole test bed is 3,507 pens in 30 squares; it was 46.
  - Remove and Rebuild take only the rows of that slay type. Free rows are used again by the next build. Go brings you to the first row of a slay type.
  - The property `TestBedSquares` keeps the owner of each row. The window counts what is built in one go instead of reading the whole list several times for every slay type.
  - Build all includes the animals, undead, daemons, gargoyles, humans and dragons.
- `pkg/opt/areaspawner/areaspawnergroupbrowser.src`: the group list comes in pages with back and next. A window holds about 32,000 characters and the list had grown to 90,000, so it did not open.

Expected impact
- A test bed built before this patch must be removed first (`.testbed remove all`), then built again. The build refuses until that is done.

### 49. Code review fixes: bankers, traps and bottle orders

What changed
- `scripts/ai/banker.src`: `IsNearestBanker()` compares the script instead of the template. Bankers of two races side by side both carried out a spoken command.
- `pkg/std/traps/include/traps.inc`: `RemoveTrap( object, "all" )` empties the list; it removed nothing. `RunTraps()` stores the traps that are left once, through the new `StoreTrapList()`; the second of two traps went off again.
- `pkg/items/containers/container/use.src`, `pkg/items/containers/backPack/use.src`: no `RemoveTrap()` after `RunTraps()`.
- `pkg/std/bulkorders/bulkorder_matching.inc`: glassware that can't be exceptional (empty bottles) counts as glass in `BOD_TryFill()`. Every bottle was refused.
- Log: `ainotes/code-review-fixlog-20261221.md`, section 16.

### 50. The Storm Beast's three wolves

What changed
- `config/npcdesc.cfg`, `config/equip.cfg`: `triwolfs`, the three wolves the Storm Beast splits into at half health, have its armour, resistances, weapon and loot group (8080). They had the old numbers, and because one of them carries the loot, the kill paid from the old group 105. Health stays at 3,000 each. The free spell on every hit is gone.
- `pkg/opt/spawnpoint/config/groups.cfg`: groups 9 and 67 spawn `triwolf`, not one of its halves.

### 51. Coins: 10 copper to a silver, 10 silver to a gold

What changed
- 10 copper = 1 silver and 10 silver = 1 gold; both were 100. Copper amounts are divided by 100 and silver amounts by 10, so a drop is worth the same gold. Gold amounts and drop chances did not change.
- `config/nlootgroup.cfg`: 565 copper and 699 silver stacks. A stone golem drops about 450 copper (it was 45,000).
- `pkg/std/snooping/stealme.cfg`: 564 copper and 699 silver entries.
- `scripts/ai/bankerorder.src`, `scripts/ai/banker.src`: "convert copper" and "convert silver" ask how many coins, from 1,000 to 1,000,000 (it was always 60,000). The fee of 10 coins stays.
- `pkg/std/blacksmithy/meltdown.src`: an ingot takes 100 silver coins (was 1,000) or 20 copper coins (was 2,000). Gold takes 100 (was 500, section 52).
- `pkg/std/begging/begging.src`: copper and silver handouts are smaller by the same factors, with 1 coin as the least.

Expected impact
- Coins saved before the patch keep their amount, so they are worth more. The beta save of 2026-12-18 holds 6,736 copper and 5,510 silver in all.

### 52. First round of the human test list

What changed
- `pkg/items/currency/config/itemdesc.cfg`, `pkg/std/blacksmithy/blacksmithy.src`: silver and copper coins have the double-click script gold already had; used on a forge they melt at the tongs' rate (100 silver or 20 copper an ingot). The melting code moved from `meltdown.src` to the new `pkg/std/blacksmithy/include/coinmelt.inc`, which both scripts use.
- Double-clicking gold uses the same code now: the forge sounds, 100 gold an ingot, no skill check and no coins lost. It used to give the ingots at once, and a failed check took up to 50 coins. With the tongs an ingot takes 100 gold too (was 500).
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`: 137 spawnpoints place the townsfolk of the city's own race: Nexus 33 (dark elf), Hathor and its garden 33 (orc), Khaz Darak and its mining area 31 (dwarf), Winterwyn 24 (barbarian), Sanctuary 11 (elf; moved to Faymoor in section 70), Mountain Town 5 (goblin). Shandalaar and the towns without a race stay human. Healers, high priests, nobles and town people have no copy per race and are unchanged.
- `config/npcdesc.cfg`: the six loot wyrms have their ZH2.5 colours: level 9 hue 3091 (was 1764), level 10 hue 3155 (was 3053), level 11 hue 3033 (was 3077, Bane of the Undead's colour on live).
- `config/npcdesc.cfg`: 20 more creatures had kept their ZH2.5 colour number, which is another colour in the beta table; they have the ZH2.5 look again: `balrog`, `stormdrake`, `vortexbeast`, `klock3`, `klock4`, `wizardfrog`, `soulwhisperwater`, the earth, fire and water spawn (`...elementalsummons`), the omega and infernal horse, llama, ostard and frenzied ostard, and the rainbow ostard and frenzied ostard.
- The same for 41 items: the 16 holy scrolls and their book, the Codex Caelestis (hue 3739, chosen by the user; the book was 0), the six `ebard` pieces (3379), the silver bow and arrows (3089), the enchant colours of `moonedge`, `solidchaos`, `nagashstaffofsorcery` and `grarkshep`, `championskull`, `champaltar`, `randoringate`, `rpergate`, `rperstone`, the Omega Crate of Holding and its deed, `omegadye`, `rebirthpotion`, `artifactbox`, `bagrenamer`, `fireworks` and `testbooststone`. `alchemyplus.cfg` (rebirth potion), `omegacache/placecache.src` (the placed crate) and the race plaza's roleplayer gate follow.
- `pkg/std/itemid/itemid.inc`, `scripts/misc/merchantidentify.src`: the "Woohoo!" line of a legendary item is bright orange (hue 2736, was 319).
- `config/npcdesc.cfg`: `balron` has hue 16385 (see-through), as on ZH2.5; it was 0.
- `scripts/ai/tamed.src`: the five elemental spirits' spawn have `tamed` as their own script, so one without a master went wild over and over and filled the journal with "can roam free again!". A summoned one now vanishes when its master is gone; one made by staff or a spawn group gets `spellkillpcs`.
- `scripts/ai/merchant.src`: waiters are always men and waitresses always women, in every race.
- `scripts/textcmd/coun/go.src`: `.go` opens with one window that lists every facet with its cities, places, dungeons and other spots and how many there are, plus the Jail and the Race Plaza. A pick opens a list of only those, by name, on white parchment, as wide as its longest name, with small dots for Go and Send in front of the name and a way back. Places that share a name show their coordinates.
- `pkg/multis/customhousing/scripts/customhousedeed.src`: the plot sizes and prices are white (they were nearly black). A plot placed by staff, who pay nothing, is recorded with a price of 0, so demolishing it pays nothing back. Plots staff placed before this keep their recorded price.
- `pkg/opt/omegamounts/mountdyes.cfg`: new Mount Dye tiers for the 5,997-hue table. Common: 2,438 OSI colours (1-3000). Legendary: 1,164, beta's own colours and the live ones in use (3001-4164). Rare: 1,833 live colours nobody uses (4165-5997). Hue 1 and 561 other black hues of 1-3000 are left out, so no drop or shop dye has them. The Random Mount Dye comes out 45% Common, 34% Rare and 21% Legendary.
- `pkg/opt/omegamounts/include/omegamounts.inc`, `pythonscripts/_export_mountdye_tiers.py`: the last hue is 5997 (was 3000). `.mountdyerarity` starts from the lists in `mountdyes.cfg` while nothing is saved, so an export after a small change keeps the tiers.
- `pkg/opt/omegamounts/include/omegagumps.inc`: Missing Dyes lists only colours a Mount Dye can have.

Expected impact
- Creatures and items already in the world keep the colour they were made with; the new colours show on new ones.
- A world that is already decorated keeps its human spawnpoints until the spawnpoints are taken out and placed again.

### 53. Safe, No-PK and city areas

What changed
- `scripts/include/damages.inc`: new `PvpBlockedByArea( attacker, defender )`, the one rule for whether an attack on a player counts: nothing happens when either side stands in a No-PK or safe area. A pet, summon or hireling counts as its owner. Monsters nobody owns and staff are not stopped.
- `pkg/systems/combat/include/hitscriptinc.inc`, `scripts/include/spelldata.inc`: blows, single spells and area spells use it. Before, a pet or an energy vortex kept hitting a player who had stepped into a No-PK area, and Magery cast from inside a safe area hurt people outside.
- `poisonhit`, `lifedrainscript`, `manadrainscript`, `staminadrainscript`, `voidscript`, `blackrockscript`, `critstaminahit`, `blindingscript` (`pkg/systems/combat`): the weapon's own effect follows the rule too, not only its damage.
- `scripts/items/walkon_*field.src`, `pkg/opt/versebook/include/versefunctions.inc`: fields and verses treat safe areas like No-PK areas.
- `pkg/packethooks/packethook/packethook.src`: a harmful target cursor on a player is refused when either stands in a safe area. Neutral cursors (party, trade, house) still work there.
- `scripts/ai/tamed.src`: a pet ends its fight with a player when the target or the owner is in such an area, and tells its owner.
- `scripts/include/areas.inc`: `IsInACity` asks regions.cfg for a region of type City, and `IsInAProtectedCity` for a city with the Guarded tick in `.areas`. Both were lists of old Britannia boxes tested on every map. `IsInArea` and the `AREAID_` constants had no users left and are gone.
- `pkg/opt/loot/antiloot.inc`: a refusal in a guarded city says why.

Expected impact
- Looting an innocent player's corpse in a guarded city makes the looter criminal and is refused, in every city with the Guarded tick. Beehives and ritual scrolls are refused in every city. The old map (the test bed) counts as no city.

### 54. Named lands on Sosaria, and the `.areas` window

What changed
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`: 109 new boxes in Sosaria, making up 54 named lands, with enter and leave texts. Sosaria has 358 areas now, 643 over all maps. They are of type POI and have no ticks, so they follow the rules of the wilderness. A land made of several boxes uses the same texts in each, so walking from one into the next prints nothing.
- The area `starfish` (6512 0 to 6591 79 in Sosaria) is named Starfish instead of Race Room.
- Ten older boxes moved to the 4x4 grid the engine paints regions in: Sosaria Dungeon Area, Ver Lor Reg, Virtues Room, Tokuno Dungeons (Malas), Umbra, Royal City, Holy City, Gargoyle Palace, Gargoyle Queen and Shrine Of Singularity. Before, a strip of up to 3 tiles at their edges belonged to the region without its rules.
- `config/golocs_by_id.cfg`: regenerated, with a spot in `.go` for every new box. One piece of The Mourning Peaks is solid rock and stays out of the list (`GoLoc DNP`).
- `pkg/opt/areas/textcmd/admin/areas.src`: a row "All on page" under the list. Each box ticks its column for every area on the page, or clears it when all are ticked; nothing is saved until OKAY.
- The same window shows an area in red when it has ticks of its own and misses some of the bigger area around it, and names what it misses. After OKAY the same lines go to the journal.
- The RP Area tick is gone: no script ever read it. `IsInRPArea`, `AREA_POLICY_RP_AREA` and `PROPID_GLOBAL_AREAS_RPAREA` went with it, and `GetPolicyMaskFromElement` drops the old bit from saved areas.

Expected impact
- Ticks on a city hold on every tile of it, except in an area inside it that has ticks of its own. In Sosaria that can only be Shandalaar Bank.
- A new land that gets a tick stops following the wilderness, like any other area.

### 55. Code review fixes: stunned bosses, charges and boss partners

What changed
- `scripts/ai/combat/orcabilities.inc`, `npcabilities.inc`, `predatorabilities.inc`: new `OrcDazed()`. While the CProp `#Dazed` runs, a monster has no opponent and uses no ability. Frozen alone doesn't stop its blows (`combat.cfg`, `AttackWhileFrozen 1`), so the Orb Tyrant, Draxinar and the Rogue King hit on through their stun and the Great Ursa through its sleep.
- `scripts/include/orchurt.inc`: new `OrcStunMark()` sets `#Dazed` and wakes the monster's script with an event, or it could land one more blow first. Used by `StrikeStun()` (`pkg/opt/orcs/include/strikes.inc`) and `pkg/opt/orcs/barrels.src`. `hibernate.src` erases the mark when the bear wakes.
- `scripts/ai/combat/fight.inc`, `chaosfight.inc`: a monster whose ability took its target gets it back right after. A charge or joust broken off by a paralyse or freeze left it standing without a target, often for 12 seconds and more.
- `scripts/ai/combat/dragonabilities.inc`: new `DragonPartner()` and `DragonNewMount()`. The Endless Coil and the Dragoon General remember their partner by serial and bring it back when it is more than 14 tiles away. They looked within 20 tiles only, and made a second one when the first was lured off.
- `scripts/ai/combat/broodabilities.inc`: new `BroodKept()` does the same for a group of helpers, and `BroodFetch()` brings one back. Used for Yarra's wolf, the Serpents of Order and Chaos, the Orc High King's clan champions, and the voice copies of the Kobold Underlord and the Prismatic Horde Daemon. Leading them away ended the boss's protection, and a voice copy more than 20 tiles away stayed in the world after its time.
- `scripts/include/orcdamage.inc`, `scripts/ai/combat/orcabilities.inc`: `OrcHpFloor()` also reads the new CProp `#HpFloorBy`, the serial of Yarra's wolf, and she can't die while that wolf lives. The timer alone (`#HpFloor`, 4 seconds) ran out when she chased somebody or when everybody left her for a while; the next blow killed her. `dragonabilities.inc` sets the same for the Dragoon General and his dragon.
- Log: `ainotes/code-review-fixlog-20261221.md`, sections 18 to 21.

Expected impact
- A new script that stuns a monster for a while should use `OrcStunMark()` and erase `#Dazed` at the end.
- A new boss whose fight hangs on living helpers should count them with `BroodKept()`; `BroodHelpers()` only sees 20 tiles.

### 56. Cities, guild house ranks, Sutek and chess (found by the World and Guilds tests)

What changed
- `scripts/include/checkcity.inc`: `CheckCity` returns `IsInACity` (section 53). It was a list of towns on the old `britannia` map. Used by `pkg/opt/botanik/maketree.src` and `pkg/std/alchemy/exploder.src`.
- `pkg/opt/quests/ai/sutek.src`: the two portal scripts are started as `::misc/...`. Without the colons the engine looked inside the quests package and started nothing.
- `scripts/include/housesigngump.inc`, `pkg/multis/house/multiSign/use.src`, `pkg/multis/customhousing/sign.src`: a guild rank with Manager or Lockdown ticked was shown the sign's buttons and then refused. Manager renames, manages friends, bans, ejects and opens House Management. Lockdown opens House Management only. Each line there asks for its own permission, so Manager alone locks nothing down. A rank can't make, change, ban or remove a co-owner.
- `pkg/opt/champspawns/include/titles.inc`, `spawning.inc`: the undead champion's skull is named "Skull of Death", hue 3015. The list had no fifth entry.
- `scripts/textcmd/player/move.src`: looks for an open stack for every item. It looked at the first stack only.
- `pkg/opt/zulugames/chessboard.src`: Quit works for both players, New Game sets up the board again, Offer Draw asks the other player, and both are told how a game ends. Clicking a piece's own square is a skipped turn; it used to take the piece off the board.
- `pkg/std/spells/recall.src`, `gate.src`: a blank rune (0x1F17) reaches the "blank rune" message.
- `redeed.src`, `serverTime.src`: `// Synopsis:` lines, so `.commands` lists both. `config/command_synopses.cfg` regenerated.
- Log: `ainotes/code-review-fixlog-20261221-full-review.md`, "Cities and seven faults".

Expected impact
- Fruit trees are refused and explosion potions are one step weaker in every region of type City. That includes farm areas such as Shandalaar Farmlands.

### 57. Leftovers of the old map

What changed
- `scripts/include/skillpoints.inc`: the box "Ocllo Extention" (3562-3793, 2410-2729 on every map) is gone. Combat skills gain there again. Areas with the Safe tick and the jail still stop gains, as before.
- `pkg/packethooks/packethook/packethook.src`: "You can't drop items inside of a dungeon" follows the region type Dungeon on every map, through the new `IsInDungeon()` in `scripts/include/areas.inc`. It was the box 5125-7167, 0-2303. It refuses blocking items only. The item is looked up in `tiles.cfg` by graphic now; by objtype no custom item was found, so house deeds, throwing weapons and the like were refused too.
- `scripts/include/areas.inc`, `pkg/std/runebook/customspells.inc`: `CheckPoz()` is gone. It refused Recall and Gate inside the old arena, Wind, jail, newbie dungeon and race gate boxes on every map. Only the area ticks count now. The box of the old 2v2 arena is out of `IsInAntiMagicArea()` and `pkg/opt/summoning/processpoisonmod.src` too.
- New `scripts/include/mapfacets.inc`: which land a map item shows, its size and its name. `pkg/std/cartography/cartography.src` never set the facet, so every drawn map showed old Britannia. Local, regional and world maps now show the land the mapmaker stands in, stay inside its edges and carry its name. The Ter Mur world map shows the part the mapmaker is in.
- `cartography.src`: maps carry what they show in the CProp `MapArea`, and only equal maps stack. A second local map joined the pile of the first and changed what it showed.
- `pkg/std/cartography/makemap.src`, `itemdesc.cfg`: the 27 ready-made maps (0x6302 to 0x631C) are today's towns. Unrolling takes one map from the pile, names it, and is refused with a full backpack. It used to take the whole pile, also when nothing could be made.
- `pkg/std/treasuremap/decodemap.src` takes the facet from `mapfacets.inc`. No change in behaviour.
- `scripts/include/findcity.inc`: `WhatCityAmIIn()` asks the engine for the region and looks at the map. `scripts/ai/banker.src`: a Banker's Order from any part of Shandalaar says Shandalaar.
- `scripts/textcmd/player/hairshop.src`: `HAIRSHOP_OPEN := 0`. `.hairshop` says it is disabled for now. Its spot was on the old map and it has no new one yet. `config/command_synopses.cfg` regenerated.
- `scripts/textcmd/seer/info.src`: Goto/Send opens the `.go` window. Its own list, `config/golocs.cfg`, only had places on the old map and is deleted.
- Log: `ainotes/code-review-fixlog-20261221-full-review.md`, "Leftovers of the old map".

Expected impact
- An area refuses Recall or Gate only when its ticks in `.areas` say so. Tick every place that should refuse them.
- To open the hair shop again: give it a place in `hairshop.src` and set `HAIRSHOP_OPEN` to 1.
- Maps drawn before this patch keep the old picture.

### 58. House prices and storage by size

Files involved:
- New `scripts/include/housecurve.inc`
- `pkg/multis/house/config/itemdesc.cfg`, `pkg/multis/house/multiSign/use.src`
- `pkg/multis/customhousing/include/house.inc`, `scripts/customhousedeed.src`, `signcontrol.src` and `config/itemdesc.cfg` in the same package
- `pkg/multis/staticHousing/config/settings.cfg`, `include/housepanel.inc`, `commands/gm/staticDeed.src`, `commands/gm/housefinder.src`, the staff guide
- `scripts/ai/merchant.src`

Notable functional changes:
- The rule, from the floor tiles of all floors together: lockdowns = tiles / 3.26 (25 to 1,000), secures = lockdowns / 40 (1 to 25), price = 200,000 x (lockdowns / 25) ^ 1.2131, rounded to 1,000 gold: 200,000 at 25 lockdowns, 17,560,000 at 1,000. `HouseCurve_Lockdowns()`, `HouseCurve_Secures()` and `HouseCurve_Price()` work it out.
- 124 deeds at the Architect and the Master Builder have the numbers of that rule written in `itemdesc.cfg`; change them too when the rule changes. `VendorBuysFor` is half of `VendorSellsFor`. Prices were 44,000 to 1,023,000 at the Architect and a flat 1,000 at the Master Builder, with 24 to 600 lockdowns. The two garden sheds stay unsold.
- Teleporter pairs (`numteleporters`) go by floors: 0 for the smallest one-floor houses, 1 for one floor, 2 for two, 3 for three or more, 4 from 1,000 floor tiles and 5 from 2,000. A limit of 0 on the sign means 0; it fell back to 2.
- Custom plots: `CustomHouseFloorTiles()` counts (width - 1) x (height - 1) tiles a floor, two floors up to 13x13 and three above. The plot price was 500 gold for every foundation tile (31x31: 510,000), the limits 1,500 lockdowns and 20 secures for any two-story plot and 2,250 and 30 for any three-story one. `GetHouseValueByDeed()` and `GetHouseValueOfSign()` are gone. The size window shows the lockdowns. Building parts stay 500 gold each, and demolishing still pays half of plot and parts. The two plot deeds sell back for 500 instead of 1,000.
- `SetCustomHouseLimit()` in `signcontrol.src` moves a standing custom house to the new limits and changes what is still free by as much, never below 0.
- Static houses: `PricePerSquareDeterminedBy` is Curve. `.staticdeed` and the house finder show price, lockdowns and secures by the rule, and staff type the whole price instead of a price per tile. `LockdownDivisor`, `MinLockdowns`, `SecureDivisor` and `MinSecures` are gone.
- `merchant.src`: `IsHouseDeed()` lets "sell all" buy a house deed, which is newbied and was refused. Not from "sell bag".
- Camelot is in the vanity shop for 100 tokens, like the Gothic Rose Castle, and both are at the Master Builder as well. That is for the beta only: pick one shop for each before going live.

Expected impact:
- Classic and static houses that stand, and deeds already made, keep the limits stored on them. Re-deeding gives a deed with the new ones.
- Any merchant pays half of the current price for a deed, whatever was paid for it.

---

### 59. Gold cheques for houses

Files involved:
- New `pkg/items/currency/include/cheque.inc`, `pkg/items/currency/chequepay.src`, `pkg/items/currency/uopacket.cfg`
- `scripts/ai/merchant.src`, `scripts/misc/customhousecommit.src`
- `pkg/multis/customhousing/scripts/customhousedeed.src`, `pkg/multis/customhousing/sign.src`, `pkg/multis/staticHousing/sign/use.src`
- `pkg/opt/townstones/tstone.src`, `pkg/opt/townstones/textcmd/admin/gettowngold.src`

Notable functional changes:
- `GoldCheque_Pay()` takes the place of `who.spendgold()` for a custom plot, a design tool commit and a static house: coins in the backpack first, then gold cheques. The cheques are reserved while it works. Used-up ones are destroyed, and the last one is rewritten to the amount left on it, so no new item is needed for the change. It returns 0 with nothing taken when coins and cheques don't cover the price. The static house sign still tries the coins in the bank after that.
- `HookBuyRequest()` in `chequepay.src` handles packet 0x3B (Accept in a shop window) for vendors with `MerchantType` Architect, MasterBuilder or GrandSurveyor. The core only counts coins, so `GoldCheque_ToCoins()` changes as much of the cheques into coins as the purchase is short, and the hook returns 0 so the core finishes the sale. If the core then refuses the sale, the player keeps the coins.
- Only cheques (0x14000) in the backpack and its bags count, with `Currency` gold or none. Silver and copper ones are skipped.
- `PaySeller()` in `merchant.src` and `CustomHousePayGold()` in `sign.src` pay anything over 60,000 gold with one cheque (`GoldCheque_Make()`), and fall back to stacks of coins when it can't be made.
- `DonateTownCheque()` in `tstone.src` never looked at the coin, so a copper cheque for 1,000,000 added 1,000,000 gold to the town. It takes gold cheques only.
- `.gettowngold` cheques had no `Currency` and no `PurchaserSerial`, so no banker took them. New ones have both.

Expected impact:
- Treasury cheques made before this patch are still refused by bankers. They do work for a house or a town donation.
- `uopacket.cfg` is new, so the server needs a full restart.

---

### 60. Master Builder and Grand Surveyor in the Tokuno decoration list

Files involved:
- `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg`

Notable functional changes:
- `Decor 46` (`humanmerchantmasterbuilder`, 692 1264 47) and `Decor 47` (`humanmerchantgrandsurveyor`, 692 1260 47) added, upstairs from the Zento Architect. No decoration list had either merchant; the ones on beta were placed by hand.

Expected impact:
- Decorating Tokuno places both. They are the only Master Builder and Grand Surveyor in the lists of any map.

---

### 61. Free house deed chest (beta)

Files involved:
- New `pkg/opt/alryc/textcmd/test/housedeeds.src`, `pkg/opt/alryc/deedchest/onRemove.src`, `pkg/opt/alryc/deedchest/canInsert.src`
- `pkg/opt/alryc/config/itemdesc.cfg`, `config/command_synopses.cfg`

Notable functional changes:
- `.housedeeds` (Test) makes a rainbow (3112) metal chest named "Free House Deeds" at the staff member's feet, with one of each house deed in five bags by `VendorSellsFor` and the two custom plots loose: 126 deeds. It reads `:house:itemdesc`, so new houses and prices show up by themselves. The two garden sheds are left out.
- New containers 0x39701 (chest) and 0x39702 (bag), not movable and without a lock or key.
- `onRemove.src` puts a deed of the same type back when one is taken out, unless one is still there, so a deed that bounces back can't pile up. No running script, so it works after a restart.
- `canInsert.src` lets only staff and scripts put things in.

Expected impact:
- One chest stands in the beta data for this patch, at 738 1249 30 on Tokuno (Zento plaza). That data can't be used without the new `itemdesc.cfg`.
- The deeds are ordinary deeds, and merchants buy them at half price, so a chest is endless gold. Destroy every 0x39701 before live.

---

### 62. The spawn of Sosaria, Malas and Tokuno, more named lands, and shopkeepers

Files involved:
- `pkg/opt/areaspawner/config/spawnplans.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`
- `pkg/opt/areaspawner/include/areaspawner.inc`, `pkg/opt/areaspawner/include/spawnplangump.inc`, `scripts/include/anchors.inc`, `pkg/opt/areas/start.src`, `pkg/opt/spawnpoint/spawnpointmanager.src`
- `regions/regions.cfg`, `pkg/opt/areas/areas.cfg`, `config/golocs_by_id.cfg`
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`, `tokuno/spawnpoints.cfg`, new `malas/spawnpoints.cfg`

Notable functional changes:
- `spawnplans.cfg` has eight plans now: `bonecrusher`, `sosaria_towns`, `sosaria_land`, `sosaria_forts`, `sosaria_dungeons`, `sosaria_endgame`, `malas` and `tokuno`. Together 427 areas and about 23,700 monsters. The Malas test plan is replaced.
- Timers: rung 1 and harder low 5 minutes, rung 2 and harder medium 15, rung 3 and harder high 30, lesser boss 60, boss 90, super boss 120. Lesser bosses, bosses and super bosses in the wild take twice that. How many come back at once is set so that every line is full again within two hours. No two areas next to each other have the same boss.
- Malas is beginners' land: tier 1 to 3 with lesser bosses up to tier 4. Its dungeons have no spawn yet.
- Bonecrusher's two moongates (Zento plaza and back) are gone: the stronghold can be reached on foot from the mainland through the Ogre Cave. The gate pair to the Isle of the Divide on Malas stays.
- 17 new groups: wildlife of the snow (660 to 663), woodland (664 to 666), jungle (670 to 673) and desert (680 to 683), `Town_Folk` (3087) and `Town_Strays` (3088). None has a test bed pen.
- Regions: 22 new boxes on Malas and 19 on Tokuno, named after the lands on OSI's map where it has a name. New names: Zento City, Winter Spur, Field of Echoes, Kitsune Woods, The Citadel and Thornroot Hollow (`needsaname42`). Ids of old areas did not change. All maps together have 687 areas.
- 89 shopkeepers for Sosaria, 46 for Malas and a banker for Zento City in the decoration lists. Every race's home town gets an Architect, a Master Builder and a Grand Surveyor. Nexus Outpost is all dark elves; Kromwell, Aelcoast, Hammercliff, Sunscar, Summermere, Janacres, Luna and Umbra are a mix of races (21 existing shopkeepers of Janacres and Summermere changed race).
- The spawner looks for room around a spot in its first 15 tries (`AreaSpawnerSpotHasRoom`), so monsters no longer land in sealed slits beside cave walls. A full fill of a line goes on after up to 9 monsters that found no room; it used to stop at the first.
- Peasants, nobles and other townsfolk jail themselves outside a region of type City. The spawner creates a monster at a holding place first, so townsfolk that needed a second try died there. They wait until they are placed now, and may live in small places that are no city.
- `pkg/opt/areas/start.src` builds the shared list of area boxes at startup. Every monster built its own before: with 23,000 of them nobody could log in for ten minutes after a restart. Now it takes about one minute.
- Hammercliff Citadel and Sunscar Caravanserai are regions of type City now (they were POI), so nobody can place a house in them.
- The spawn point manager holds 5,000 waiting events instead of 20 (`set_event_queue_size`). When a map was decorated, the points whose event didn't fit stayed empty until the next restart: about 28 of the 136 new shopkeepers.
- Two High Priests (Khaz Darak 5522 1167, Zento City 674 1295) and a noble in Dracham (608 1956) never appeared: their spots were 3 too high for the raised step they stand on, so the spawn point switched itself off. The heights are right now.
- The window of one plan in `.spawnplans` shows 25 areas at a time. With more than about 80 it was too big for the client and did not open.

Expected impact:
- Nothing changes until staff build the plans with `.spawnplans` and decorate the maps again.
- The server needs about 10 GB of memory with every plan built.

---

### 63. A new `.areaspawner` window

Files involved:
- New `pkg/opt/areaspawner/include/areaspawnerwindow.inc`; `pkg/opt/areaspawner/include/areaspawnergump.inc`, `pkg/opt/areaspawner/textcmd/admin/areaspawner.src`, `eventareaspawner.src`, `pkg/systems/npcpanel/openareaspawner.src`
- Deleted `areaspawnerchestbrowser.src` and `eventareaspawnerchestbrowser.src`; `config/command_synopses.cfg` regenerated

Notable functional changes:
- One list and one window replace the chain of menus. The list has a tab per map and kind, a name search, "Only problems", and shows how many monsters are up and how each spawner is doing.
- The window of a spawner has everything on one page: the box (typed, two clicks, or a named area), what it spawns with fewest, most, minutes and how many at once, and when it is full again. "Add monsters" picks groups by family or searches by monster name.
- Left empty, "At once" is worked out so that the line is full again within two hours.
- `.npcpanel` opens the same window for a spawned monster.

Expected impact:
- Every spawner made before opens in the new window as it is.

---

### 64. Two rare console errors

Files involved:
- `scripts/ai/combat/fight.inc`, `scripts/ai/combat/chaosfight.inc`, `pkg/opt/summoning/processpoisonmod.src`

Notable functional changes:
- `runrandom` in both fight files stops at once when the opponent has died or left. It read the position of an opponent that was gone.
- The poison script stops when its own tick has killed the monster. It asked for the hit points of a monster that was gone.

Expected impact:
- None in play, only fewer errors on the console.

### 65. Final review fixes

Files involved:
- `pkg/opt/orcs/barrels.src`, `elorbit.src`, `heelshadow.src`, `minecarts.src`, `scripts/include/orcdamage.inc`
- `pkg/std/mining/itemdesc.cfg`, `pkg/std/veterinary/vet.src`, `pkg/std/carpentry/carpentry.src`
- `scripts/ai/animaltrainer.src`, `scripts/ai/tamed.src`, `pkg/mobiles/npcs/include/NPCBackpacks.inc`
- `pkg/opt/townstones/tstone.src`, `pkg/opt/townstones/textcmd/admin/gettowngold.src`
- `pkg/multis/customhousing/signcontrol.src`
- `pkg/opt/areaspawner/include/areaspawnergump.inc`, `areaspawnerwindow.inc`

Notable functional changes:
- Boss props move: the Rogue King's barrels, Bedrock's boulders, the Listener in the Dark's shadows and the King Under Rust's mine carts. They are `Movable 0`, and `MoveObjectToLocation` refuses those without `MOVEITEM_IGNOREMOVABLE`, so they stayed where they were made.
- Spider Matron: while the violet light is out (serial 0 in `#FaerieLight`), everybody hurts her in full. A lone player did a quarter of the damage in that time.
- Gold, silver and copper ingots have no `VendorBuysFor` any more. They are only made from melted coins, and an ingot from 20 copper (0.2 gold) sold for 4 gold.
- Veterinary: `DropCorpseLoad()` puts what a dead pack animal carried on the ground, with a message, before the corpse is destroyed. Both ways a pet is raised use it, the claim ticket for an owner who is away included.
- Pack animals are not `noloot` any more: the animal trainer and Veterinary marked them, and `death.src` destroyed the load with everything else in the corpse. `tamed.src` takes the mark off the ones that have it. None of them has a loot group, so the corpse holds the load and nothing else.
- `MoveBackpackToCorpse()` has the right realm for a killed summon; it passed 0, so the move failed and the load was lost.
- Town treasury: buying an upgrade, donating a cheque and `.gettowngold` read and write the balance in one critical step, and check it again there. Two at the same moment lost one of them.
- Custom house limits: `SetCustomHouseLimit()` lets the free slots go below 0 when a house holds more than its new limit. What is released pays that off first. It was set to 0, so each release gave a slot above the limit.
- Area spawner: a line that is changed to another monster or group removes what the old one spawned. The old monsters counted against the new line.
- Area spawner window: a box or place with a number below 1 is not saved, with a message. A half-typed box was saved as one from 0,0.
- Fletching Machine: the same logs in both slots share one lease (`same_material`), also when it is renewed after each craft. The second slot found the first one's lease in its way and the craft was refused.

Expected impact:
- Four boss fights work as they were designed, and the Spider Matron can be fought alone.
- No money from melting coins and selling the ingots, and no lost pack loads or town gold.

### 66. House sign, ban list and demolishing (player reports)

Files involved:
- `pkg/multis/house/multiSign/use.src`, `control.src`, `method.src`
- `pkg/multis/customhousing/sign.src`, `pkg/multis/customhousing/include/house.inc`
- `pkg/multis/staticHousing/sign/use.src`
- `scripts/include/furnituredeed.inc`, `scripts/include/housesigngump.inc`

Notable functional changes:
- Classic house sign: Transfer, Demolish and Change the master key answer a co-owner with "Only the owner can do that." They did nothing. Another character on the owner's account hears that only the character that owns the house can do it. "Give up this house" on a static house answers too.
- `HouseSign_MayBeListed()`: somebody on the ban list can't be made a friend or co-owner ("That person is on the ban list."), and an NPC can't be either, on classic, custom and static houses. A static house used to offer to lift the ban for a co-owner.
- Only players can be banned. A player vendor could be, on classic and custom houses, and was thrown out of the house.
- `CleanBanList()` runs when a sign starts and after every ban: NPCs come off the ban list, and banned people come off the friend and co-owner lists.
- `FurnitureDemolish()`: demolishing a classic or custom house turns everything placed from a deed back into its deed, with colour, maker and name, in the owner's backpack, or at their feet when it is full. What was stored inside goes on the ground. When the house decays, the deed is left on the spot. The pieces used to come loose, so anybody could pick them up and redeed them in their own house.
- Custom house, Demolish: the sign was destroyed before its properties were read, so nothing was released, the house stayed registered to the account and the owner kept the house keys. The sign goes last now.

Expected impact:
- Co-owners know why a line on the sign does nothing, and the lists of old houses repair themselves at the next start.
- Decorations are not lost or left for others when a house goes.

---

### 67. The `.areas` window by category

Files involved:
- `pkg/opt/areas/textcmd/admin/areas.src`

Notable functional changes:
- Buttons next to OKAY show one type of area at a time, with the number of rows: City, Dungeon, POI, Shrine, Flight Tower, Jail, World and All, as far as the map has them. The window opens on the first. Every list runs from A to Z.
- Ticks stay when the category or page changes. Nothing is saved until OKAY.
- A row "All in <category>" under "All on page" ticks its column for the whole category, or clears it when all are ticked.
- A land made of several boxes is one row with the number of boxes behind its name, and a tick goes to all of them. When its boxes have different ticks the name is red. Places called Needs a Name or Unnamed Area stay apart and show their coordinates.
- In All, an entrance and its dungeon of the same name have their type behind it.
- The type is read by id from `config/golocs_by_id.cfg`, because 223 regions share their name with another. Run `pythonscripts/generate_golocs_by_id.py` after adding areas; until then a new one is under Other.
- The page number after `.areas <facet>` and the old unused debug functions are gone.

Expected impact:
- Saved ticks stay as they are. No restart is needed, only the compiled script.

---

### 68. Aelcoast's travel spot, and mines are cities

Files involved:
- `regions/regions.cfg`, `config/golocs_by_id.cfg` (regenerated)

Notable functional changes:
- `.go` to Aelcoast leads to the well in the middle of the town (1002 1149 2). It led to Wintercoast.
- Two Sosaria mines, Mine (5745 575) and Icewind Ridge Mine, are of type City instead of Dungeon, like the other mines there: people go there to mine, not to hunt.

Expected impact:
- `.go` and `.areas` list the two mines under the cities, so "All in Dungeon" leaves them alone. Their few weak monsters stay.

---

### 69. Closing the `.areaspawner` window

Files involved:
- `pkg/opt/areaspawner/include/areaspawnerwindow.inc`

Notable functional changes:
- A right-click closes the area spawner windows. The server answers button 1 instead of 0 when a window with typing fields is closed, so the window was drawn again every time. `ASW_Send` treats button 1 as closed; no button in these windows has that number.

Expected impact:
- Closing the list or a spawner ends the command. Closing a picker or a question goes back to the window behind it, like Back.

---

### 70. Elves live in Faymoor

Files involved:
- `pkg/opt/raceplaza/config/guides.cfg`
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`
- `pkg/opt/areaspawner/config/spawnplans.cfg` (comments only)

Notable functional changes:
- The elves' home city is Faymoor; Sanctuary was a mistake. Ilarion's gate leads to 3572 1556 0, and his lines and the wake-up text name Faymoor.
- 28 spawnpoints in Faymoor (18) and Faymoor: East (10) went from human to elf shopkeepers, and 11 in Sanctuary from elf to human. Nobles and healers are unchanged.
- The elf Master Builder, Grand Surveyor and Architect (entries 546 to 548) moved from Sanctuary to the carpenter's shop in Faymoor: 3582 1518 41, 3585 1518 41 and 3585 1523 41.

Expected impact:
- New elves arrive in an elven town. Characters made before this stay where they are.
- On a running server: `.undecoratefacets` for Sosaria before the new files go in, then a restart and `.decoratefacets`. Undecorating with the new files leaves the three builders standing in Sanctuary, because it looks for them at their new spots.

---

## Validation Notes

- Diff range: `git diff --name-status 7eda2bc` on Patch-3.2.2 plus `git ls-files --others --exclude-standard`; most of it was checked before it was committed, as noted per section. For sections 4 to 13, config files were compared block by block against `HEAD` (templates, loot groups, gear sets, spawn groups added, removed and changed), because `config/npcdesc.cfg` and others were reordered.
- Branch `Patch-3.2.2` was created from `origin/develop` at `7eda2bc` (PR #137 merged). Section 1 was written on Patch-3.2.1 first and moved here uncommitted.
- Section 1, 2026-12-18, on a copy of the server: the old destinations froze it twice (Stygian Dragon Lair). With the new destinations all 38 teleporters set the player down at the new spot and the player walked away; with the old destinations and the new `dungtele` script the player stayed on the partner teleporter, no bounce and no "stopped making progress". Ordinary teleporters still fire. `dungtele.src` compiled there with 0 errors and 0 warnings; not compiled in the repo.
- Section 2, 2026-12-18, same copy: all 24 Bonecrusher lines placed exactly as listed and walked onto; every one fired and every arrival was floor the player could walk away from. The plan was rebuilt from the new file (7 spawners, 2 gates, 0 problems) and the gates walked: Zento to the caves, the caves back to Zento (Yes/No window), and Zento to the caves again.
- Section 3, 2026-12-18, on a copy of the server, the way launch does it: every dungeon teleporter removed from the world (a test-only sweep), then `.createdungteles` once. It built 1,660 teleporters for the 1,660 active lines, each on its listed tile with its listed destination; none missing, none extra, none stacked, no errors. The 20 changed and added lines were walked onto with a character. `createdungteles`, `deletedungteles`, `goteles` and `start` compiled there with the new list (0 errors, 0 warnings).
- Sections 4 and 5, 2026-12-19, on a copy of the server like launch: every dungeon teleporter removed from the world (1,660), then `.createdungteles` once. It built 1,729 teleporters for the 1,729 active lines, each on its listed tile and height with its listed destination; none missing, none extra, none stacked. Then a character stepped onto each of the 72 new and changed teleporters: 70 fired, set the character down where listed, and it walked on from there. The two cave to Underdark teleporters at 6080-6081 2852 stand on wall, so nobody can step on them; they were taken out after the test, leaving 1,727 active lines. The whole script tree compiled there with the new list and regions: 1,496 scripts, 0 errors.
- Section 6, 2026-12-19, on a copy of the server: 1,500 scripts compiled with 0 errors, the shard started, and all 102 giants spawned with their weapons. Not fought in game.
- Section 7, 2026-12-19, on a copy of the server: compiled with 0 errors. Not tested in game; `.gargwardrobe` is there to check the gargish men's and women's pieces in the client.
- Section 8, 2026-12-19: tested on a copy of the server and in a copy of TazUO. Elves are drawn with clothes and elf paperdoll art; every human and elf hairstyle and beard draws on both bodies except 0x2FD2 on women; elf ghosts look like the human ghost and come back as elves; a polymorph ends on the elf body.
- Sections 9 to 13: not tested here; they compiled with the rest of the tree on 2026-12-21. Section 12 was checked by matching all 63 spots before and after: each was in each file once before, and none is after.
- Sections 14 to 20: the new monsters were spawned on a copy of the server. 135 bosses were fought there by scripted testers for 85 seconds each: 133 died and left loot, and none stayed frozen, hidden or held. Quagmire and Triwolf split into copies, as they always have. How hard they are for real players with real gear is not judged.
- Section 22: the spells, curses and poison were run on the same copy with the caster or target killed at different moments: no errors from them.
- Sections 23 to 33, 2026-12-21, in a copy of the repo: 1,512 scripts compiled, 0 errors, the same 4 old warnings as before. 41 scripted tests passed on a test shard (the Patch 3.2.2 sheet of the test book): traps, house transfer, vendors in houses, carpets, beds, teleporter kit, house decay, pets and trainer, boats, fishing, summoner waves, monster abilities, guards, skill gear and a champion spawn over a restart, crooks, effect weapons, farming, loot of the 21 monsters. What is not named here was compiled and read, not run; `.ipban` and `.wipestoragearea` are among it.
- Section 41, 2026-12-22, on the same test shard: 333 gold bought skill 0 to 33.3 from a blacksmith and from an animal trainer; an address taken off with "Remove IP" could log in again; the vendor and pet hover texts were read as owner, as another player and as staff. The mount dye window was only compiled.
- Sections 18 and 32, 2026-12-22, on the same test shard: a swallowed player was held 6 seconds, and was let go at the end, on death and on logout; `.createchampionspawn` built a complete altar that spawned; ritual altars in both directions were complete and could be removed.
- Section 34, 2026-12-22, on the same test shard, after a restart: 14 of the 203 turning items tried, all turned from two tiles away and none through a wall; crafted and bought bottles made one pile; all three kinds of trap were set and went off; the cache opened after a lost connection and still refused a second window; three new oils stayed apart, and old stacks lost one per use; part names, bow names and salvage read right. 0 errors when compiled there. The Crafter sheet of the test book was run before that: 122 of 129 tests passed, and what failed is this section.
- Section 36, 2026-12-22, on the same test shard: Bless and Cure scrolls kept by a level 1 and a level 6 Warrior, an eighth-circle scroll kept by a Crafter; first-circle scrolls, a Mage's Bless scroll and a wand still work; no new console errors.
- Section 37, 2026-12-22, on the same test shard: all 455 spawned with the right body, sex, clothes and weapon; the 420 ordinary ones and the 35 bosses fought, died and left loot; the eleven super boss fights were run with one player doing the right thing and one doing the wrong thing; silence, the chain peg and the plates were tested on their own; no script errors on the console.
- Section 38, 2026-12-22, on the same test shard: all 87 orc and daemon casters all 29 undead and giantkin ones and all 48 broodkin and elemental ones were put in the situation their move needs and used it, and all fought a normal fight, died and left loot; no script errors on the console.
- Section 39, 2026-12-22, on the same test shard: platemail at 2 durability broke with the message (wear chance raised for the test); .showclasse with Warrior 3 and Paladin 1 and the other way round, six single classes and no class; the title window opened without a console error. With Warrior 3 and Paladin 1 it offers Adept Warlord, the other way round Adept Crusader; eight single classes and no class checked too.
- Section 40, 2026-12-22, on the same test shard: the whole tree compiled with 0 errors and 0 warnings; each fight was run with three players, some doing the right thing and some the wrong thing, and then twice as an ordinary fight; all died and left loot, no script errors on the console. How hard they are for real players is not judged.
- Section 42, 2026-12-22, on the same test shard: all 646 spawned with the right body, sex, clothes, weapon, mount and armour, and nothing they wear can be looted; the 629 ordinary ones, lesser bosses and bosses and the 17 super bosses fought, died and left loot; the 17 super boss fights were run with three players, some doing the right thing and some the wrong thing; the First Wolf changed shape in the fight with his body, gear, weapon and Type, and left loot; 31 monsters whose moves need a hurt or dead friend or a hiding place were given one; no script errors on the console. The compiled tree was the test copy's, 0 errors. How hard they are for real players is not judged. After 14 riders got other mounts, all 26 were spawned again and the 14 fought again. With the new `tiles.cfg` a player stays on the light brown horse.
- Section 44, 2026-12-22, on the same test shard with the day shortened to 4 minutes: the light was read on every map through a whole day, and a player's client got the changes; the globe was used without a stone, with a random one, on cooldown, with an own town, and as a crafted one.
- Section 45, 2026-12-22: every changed number was compared colour by colour, old table against new, and none is wrong; nothing but colour numbers changed outside the five files rewritten by hand. The same edits compiled in a copy of the repo with the new POL nightly: 1,545 scripts, 0 errors.
- Section 46, 2026-12-22, on the same test shard: all 504 cards were spawned, fought, killed and looted, with the right names and bodies. All 24 super boss fights and the 13 changed older ones were played by three test players: every move answers the way it is described, whoever ignores it is hurt, and nothing stays behind. 90 monsters whose move needs a situation were tested again with one. Breath: a player proof against the brood's element takes nothing from it, one proof against fire takes all of it; the Golden Dragon breathes for 230 to 245 at full health. A lesser boss counts as two pets. The Golden Dragon hatched wild 12 times out of 12 at 100 and at 149 Taming and tame 10 times out of 12 at 150. Everything compiles without errors or warnings. Not tested: how hard the bosses are for real characters.
- Section 48, 2026-12-22, on the same test shard, before eight old animals left the groups: Build all made 3,515 pens in 30 squares in under two minutes and every pen got its monster; the orcs were removed and built again and every other pen stayed as it was. The group list and the test bed window opened for a fake client.
- Section 49, 2026-12-22, on the same test shard: bankers of three races moved the gold once, traps went off as often as they should, a disarmed bag was safe and an order took empty bottles.
- Section 50, 2026-12-22, on the same test shard: the Storm Beast split into three at half health and the wolf that carries the loot left a full corpse.
- Section 52, 2026-12-22: compiled in a copy of the repo, 1,569 scripts, 0 errors. On that test shard: an elf body set with `.editcharacter`, with `.setprop trueobjtype` and by the elf race gate stayed through armour, riding, death and two kinds of resurrection, man and woman (`.setprop graphic` alone lasts only seconds, as designed); staff-made and summoned elemental spawn; ten waiters or waitresses each of three races; all three coins on a forge; `.go` with six lists, the Jail and the Race Plaza. Colours are the user's to judge in the client.
- Section 53, 2026-12-22: compiled in a copy of the repo, every script of the shard with 0 errors. On that test shard: Fireball, Paralyze and Chain Lightning from a safe area did nothing to a player outside, a dire wolf and an energy vortex did nothing in a No-PK area, a wild monster still hurt there, and the flags went on and off with Stonemoor's ticks. Looting, beehives and rituals in a city were not played.
- Section 54, 2026-12-22: both files compared tile by tile on every map: on Sosaria, Ilshenar and Tokuno the region and the rules always belong to the same area, on Malas and Ter Mur everywhere but in the empty black edge of the map. On the test shard: five new lands named themselves on arrival, `.go` listed them, and `.areas` was opened, ticked by column, paged, closed, saved and warned about Shandalaar Bank as it should.
- Section 55, 2026-12-22: the whole tree compiled in a copy of the repo, 0 errors. On that test shard: three stuns each of the Orb Tyrant and Draxinar, the Great Ursa asleep and woken early, and the Rogue King's barrels, without one blow from them until it was over. A dire wolf paralysed in its charge and Lord Cain frozen in his joust had their target back within 1.5 seconds and hit again; with the old line out they stood without a target for 12 seconds and more. The Coil's tail and the General's dragon were lured 28 tiles away twice each and stayed the only one. The helpers of the five bosses with `BroodKept()` were lured the same way: they were back within a second and the protection held, it ended when they were killed, and no copy was left behind. With the old search all five lost it. No script errors on the console.
- Section 55, 2026-12-23, on another copy (whole tree compiled, 0 errors): Yarra took over 500 killing blows while her wolf lived, standing, chasing, and after the player had left for 20 seconds, and died within a second of the wolf. With the timer alone she died in every chase. The Dragoon General passed the same three cases in six fights, and his whole fight was played again: he falls, gets up, falls with his dragon and dies.
- Section 56, 2026-12-22: the whole tree compiled in a copy of the repo, 0 errors. On that test shard: a rank with no ticks, with Lockdown, with Manager and with both on a classic and a custom guild house, plus a banned member, a co-owner and the owner; Sutek at 49 and 24% health brought a boss through each portal; a chess game with every button from both sides; planting, a beehive and an explosion potion inside and outside Shandalaar; 12 undead champions gave 4 skulls with the right name.
- Section 57, 2026-12-23: the whole tree compiled in a copy of the repo, 0 errors. On that test shard: combat and other skills gained on all four other lands and in the old box; an anvil dropped in Nexus, Khaz Darak and Shandalaar and refused in five dungeons on four maps; Recall into the old boxes, and refused into an area ticked for the test; 21 drawn maps on five lands, stacking, all 28 ready-made maps, a pile and a full backpack; 14 treasure maps; a Banker's Order; `.hairshop`; and Goto/Send in `.info`. Gate uses the same check and was not cast. The lookup by graphic came after that run and was not compiled or tested.
- Sections 58 and 59, 2026-12-23: the 124 deeds match the rule, and all are sold for gold. The whole repo compiled on a copy of the server with 0 errors. On that test shard: about 25 purchases at the three vendors with every mix of coins and cheques, up to the 16,059,000 gold house, and with too little, silver, copper, banked and bagged cheques; three deeds sold back; four cheques cashed at a banker; a 7x7 plot, two walls, a refused wall and the demolish refund; a static house bought from backpack and from bank; copper, silver and gold donations and a `.gettowngold` cheque. No script errors. Teleporter limits and the move of a standing custom house to the new limits were not played.
- Section 61, 2026-12-23, compiled on a copy of the server with 0 errors and run there, the second time on a copy of the beta data with the chest in it: a player took deeds from the chest and from every bag, each came back at once, also after a save and a restart; putting things in and moving a bag or the chest were refused. No script errors.
- Section 62, 2026-12-23, on a copy of the server: the whole tree compiled with 0 errors. 44,035 spots on the three maps gave the right region and area. All eight plans were built without a problem, filled, and came back after a save and a restart. Of 23,500 monsters 50 stood where nobody can walk. A character walked from the mainland through both levels of the Ogre Cave to Bonecrusher's throne room and back, over the rope at Grimswind both ways, and took both gates of the isle on Malas. Maps undecorated and decorated: all 136 new shopkeepers stood once and the 106 that were asked opened their shop. How hard the areas are for real players is not judged.
- Section 62, later the same day, on the same copy: with the bigger queue all three maps were undecorated and decorated twice, and all 136 new shopkeepers stood there without a restart. After the three heights were fixed, all 704 people of the three lists were there. A house could not be placed inside Hammercliff Citadel or Sunscar Caravanserai, or across their edge, and could right outside.
- Section 63, 2026-12-23, on a copy of the server with a scripted client: making, editing, moving, filling and deleting spawners, search, problems, the panel; the list opens in 0.1 seconds with 325 spawners.
- Section 64, 2026-12-23: compiled in a copy of the repo with the rest of the tree, 1,571 scripts, 0 errors, the same 4 old warnings. Not run in game.
- Section 65, 2026-12-23: the whole tree compiled in a copy of the repo, 1,569 scripts, 0 errors, the same 4 old warnings. On a copy of the server: the props moved (with the old flag "That is immobile"), the Matron took 200 of 200 with the light out and from its carrier and 50 from anybody else, a raised pack horse left its load on the ground, the three ingots had no price at a merchant, and a changed spawner line swapped its monsters while a changed number kept them. Not run in game: the town treasury, the custom house limits, the half-typed box, the Fletching Machine, and the pack animals and summons, which were added last and only compiled (0 errors).
- Section 66, 2026-12-23: the whole tree compiled in a copy of the repo, 1,569 scripts, 0 errors, the same 4 old warnings. On a copy of the server, on a classic house: the co-owner messages, the refusals for a banned player and an NPC, the repair of an old list, and demolishing with room in the backpack, with a full one, and by decay. Every deed came back once with its colour and maker, no piece was left, and the contents lay on the ground. On a custom house: the ban refusals, the deeds and the keys when it is demolished. Not run in game: a custom house that decays, and the static house changes.
- Section 67, 2026-12-23, compiled and run on a copy of the server: every category of Sosaria lists exactly the areas of its type, from A to Z. A player marked runes in five dungeons, at a dungeon entrance and in a city, and Recall worked to all seven. With "All in Dungeon" ticked under Disabled Recall To the five dungeons refused and the other two still worked; cleared again, all seven worked. All nine columns were ticked and cleared by page and by category, and the window opened on all six maps.
- Section 68, 2026-12-23, on a copy of the server after a restart: `.go` to Aelcoast arrives in Aelcoast, on a spot a player can leave in all eight directions; the engine and `.areas` show both mines as City.
- Section 69, 2026-12-23, on a copy of the server, closing every window with its typing fields sent along as the client does: the list, a spawner, the area picker, Add monsters, the delete question and the spawn plans. The buttons still work.
- Not seen in the real client.
- On a server:
  - 258 template names are gone or changed (upper and lower case count). A saved NPC of one of them stops POL from starting: clean the beta save on patch day, and rename the saved merchants and spawnpoints to the `human...` templates. Saved animal trainers still on the old template log an error until renamed. The names: `actor`, `Airmag`, `albino_bat`, `alchemist`, `ancient_lich`, `ancient_treant`, `AnimalTrainer`, `arcanedaemon2`, `arcanedemon`, `architect`, `armorer`, `artist`, `babykodo`, `babykodo2`, `baker`, `balron1`, `balrongeneral`, `Banker`, `baragul`, `bard`, `barkeeper`, `beekeeper`, `bigtoedmonster`, `birdcreature`, `birdthing`, `blacksmith`, `boura2`, `bowyer`, `butcher`, `butcher2`, `butcher3`, `carpenter`, `child`, `chimera2`, `chimera3`, `chimera4`, `cobbler`, `cowdaemon1`, `cowdaemon2`, `cowdaemon3`, `crawlerdaemon`, `crawlingthingy`, `daemon1`, `daemon10`, `daemon11`, `daemon2`, `daemon3`, `daemon4`, `daemon5`, `daemon6`, `daemon7`, `daemon8`, `daemon9`, `daemon_lizard`, `daemondog`, `daemonfemale`, `daemonflyingtiny`, `daemonlarge`, `daemonlargewings`, `daemonlord2`, `daemonsmall`, `daemonsmith`, `daemontinywings`, `daemonzual`, `deamonblue`, `deamonhooks`, `deamonlesser`, `Deathmag`, `decorator`, `direbearblack`, `djinn2`, `djinn3`, `doppelganger`, `dragonpinetail`, `drake`, `etherealhorse`, `farmer`, `fat_giant_with_weapon`, `fire_giant`, `firedrake2`, `firesteed2`, `fisherman`, `flaminghorse`, `flatspikedmonster`, `floating_skeleton`, `Florist`, `flyingdeamon`, `Frankenstein`, `gambler`, `Gardener`, `gersangyongjo`, `giant_black_widow`, `giant_squid`, `giant_with_cauldron`, `goatmanmace2`, `gog`, `golden_snake`, `goldensnake`, `gorefiend2`, `grandsurveyor`, `greater_mummy`, `green_golem`, `gronn`, `grubmonster`, `gryphon`, `gryphon2`, `gryphon3`, `gryphon4`, `gryphon5`, `gryphon6`, `gryphon7`, `hairydaemon`, `harpy2`, `harpy_queen`, `hellhound2`, `hoovedtentaclehumanoid`, `hornedbear`, `horror`, `horrorblob`, `horse5`, `horse6`, `horse7`, `horse8`, `horse9`, `horseblonde`, `horsebrown`, `horselightbrown`, `horsesaddledblack`, `horsewhite`, `horsewhite2`, `horsewhitearmored`, `horsewithbarding`, `horsewithbarding2`, `hoveringtentaclebeast`, `hulk`, `humanoidcrustationmonster`, `hunchback`, `ice_giant`, `ice_golem`, `icedaemon2`, `Iceskeleton`, `imp2`, `imp3`, `impwarrior2`, `innkeeper`, `jeweler`, `kiljaeden`, `kodo`, `largesSpider`, `lionblack`, `lizard`, `lizardmount`, `llama2`, `loke`, `lurker`, `mage`, `magma_golem`, `mapmaker`, `masterbuilder`, `mermidon`, `mindflayer2`, `miner`, `mongbat2`, `monster`, `monster2`, `moundofmaggots2`, `mud_golem`, `mushroom_man_red`, `mutantwolfdaemon`, `mysteryvendor`, `nemesislord`, `ostard2`, `owlbear`, `packhorse2`, `performer`, `provisioner`, `Rabbit`, `ranger`, `raptor2`, `raptor3`, `raptor4`, `raptor5`, `ridableox`, `ridablewolf`, `ridgeback2`, `ridgeback3`, `rock_golem`, `sahugain`, `savageridgeback2`, `scarab_lord`, `scourgebattlemasterlord`, `scourgecommander`, `scourgegladiator`, `scourgeinfiltratorlord`, `scourgeterminatorlord`, `scribe`, `sea-serpent`, `seamonster3`, `seaserpent2`, `shipwright`, `skeletal_mage`, `skeletal_warrior2`, `slasherofveils`, `snake3`, `snakydaemon`, `snowgryphon`, `spellbooksalesman`, `sphinx3`, `sphinx4`, `spider2`, `spider5`, `spikeddaemon`, `spikedmonster`, `stone_giant`, `succubus3`, `succubus4`, `SwampBoar`, `tailor`, `tanner`, `thief`, `thor`, `tinker`, `tiny_orc`, `tinydragon`, `titan_lord`, `titanwarmaster`, `tree_monster`, `treedaemon2`, `umberhulk`, `undead_humanoid`, `undead_humanoid2`, `undead_humanoid3`, `undead_knight`, `unicorn2`, `valkerie`, `Vampire1`, `Vampire2`, `vampire_lord`, `vegseller`, `venus_fly_trap`, `waiter`, `waitress`, `warriorcowgoatee`, `weaponsalesman`, `wendigo2`, `wendigo3`, `WingedAvenger`, `wingeddaemon`, `wingeddaemon2`, `wingedscorpiondaemon`, `wolf3`, `wolf5`, `wraith_lord2`, `wyvern`, `xenomorph`, `yeti2`, `yeti3`, `zebra2`.
  - The family spawn groups (sections 14 to 20, 37, 42 and 46) spawn only where an area or spawnpoint is set to them. The undead champion altar has to be placed.
  - Look through `.ipban` once: bans from the old, separate lists count again.
  - Itemdesc and package config changed in many places, so the server needs a full restart, not a script unload.
  - Containers with a dart, gas or explosion trap set before this patch go off once.
  - The new giant spawn groups (1406-1498) spawn only where an area or spawnpoint is set to them; staff place the tribes, as for the trolls.
  - The compiled `dungtele` script makes every teleporter already standing safe; nothing needs to be recreated for that.
  - `.spawnplans`, Rebuild on Bonecrusher Stronghold and Build on the other seven plans (section 62): about three minutes for all. Rebuild on Bonecrusher also removes the eight gates of 3.2.1.
  - Section 62: undecorate and decorate Sosaria, Malas and Tokuno again for the new shopkeepers. No restart is needed after it. Delete the hand-placed Master Builder, Grand Surveyor and banker in Zento City first, or each stands there twice.
  - Teleporters: `.deletedungteles` only removes teleporters standing on tiles the list names, so it can't clear what the list no longer has. Before this goes to beta, the beta data is brought over and every old dungeon teleporter is taken out of a copy of it; then `.createdungteles` builds them all from the list, as at launch.
