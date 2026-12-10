# Developer Changelog - v3.1.8

Range: `73c83d9`..the final 3.1.8 commit on Patch-3.1.8 (`73c83d9` = the v3.1.7 merge). Covers all of 3.1.8: `ecaa05b`, `64da6df`, `284c714`, `9f8bc36`, `3dbc515` and the final commit (sections 17-25).
Branch: Patch-3.1.8
Date: 2026-12-10

---

## Scope Summary

- Total files changed: 361 (42 added, 305 modified, 9 deleted, 5 renamed), the four patch-note documents included (`git diff --name-status -M 73c83d9` with the final commit).
- Net textual delta: +69,232 / -32,897 (`git diff --shortstat 73c83d9`). The final commit alone (sections 17-25): 280 files, +11,011 / -4,316. No binaries changed.
- Largest shifts:
  - `config/npcdesc.cfg` (+36,937 / -27,168) - karma/fame fields on every template, the Ratkin and Elementals sections rebuilt, 28 retyped templates moved, 15 elemental templates and ratman4-11 deleted
  - `pkg/systems/crafting/previewart.cfg` (+8,124, new) - generated crafting preview art bounds
  - `pkg/systems/combat/config/itemdesc.cfg` (+2,322 / -11) - Ratkin (0x38800-0x38827) and Elemental (0x38828-0x3885C) NPC weapons
  - `pkg/systems/npcpanel/textcmd/coun/npcpanel.src` (+2,240, new), `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` (+2,007, new) and `pkg/systems/npceditor/textcmd/admin/npcedit.src` (+1,549, new) - the new staff panels and NPC editor
  - `config/nlootgroup.cfg` (+1,962 / -25) - Ratkin loot groups 400-447 + pools, Elemental groups 1500-1574
  - `pkg/std/snooping/stealme.cfg` (+1,490 / -420) - Ratkin and Elemental snoop packs
  - `pkg/systems/combat/config/swingactions.cfg` (+931, new) and `config/animxlate.cfg` (+686, new) - per-body swing actions
- Non-merge commits in range:
  - `ecaa05b` Patch 3.1.8: NPC combat rework, bard NPCs, karma/fame port, ratkin support
  - `64da6df` Preview in crafting menu
  - `284c714` Patch 3.1.8: Ratkin and Elementals reworks, NPC stat damage, combat test log, swing actions, karma/fame curve
  - `9f8bc36` Patch 3.1.8: patch notes, launcher notes and developer changelog
  - `3dbc515` Patch 3.1.8: first Phoenix not carvable; MANA on Ancient Earth Lord and World Pillar (section 22)
  - the final commit: shrine lords, donation pause, debug and unused-parameter cleanup, sweep fixes, admin panel, NPC panel and editor, these notes (sections 17-25)

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified, `D` deleted, `R` renamed (old -> new).

| Status | File |
|---|---|
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `.gitignore` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| A | `patchnotes/developer-changelog-v3.1.8.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.8.md` |
| M | `pkg/items/donationbox/include/donationbox.inc` |
| M | `pkg/items/donationbox/scripts/onCreate.src` |
| M | `pkg/items/donationbox/scripts/onInsert.src` |
| M | `pkg/items/donationbox/scripts/onRemove.src` |
| M | `pkg/items/donationbox/scripts/sweeper.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| D | `pkg/opt/admin/pkg.cfg` |
| M | `pkg/opt/alchemyplus/alchemyplus.inc` |
| M | `pkg/opt/alchemyplus/potionbook.src` |
| A | `pkg/opt/alryc/textcmd/test/bodycolors.src` |
| M | `pkg/opt/alryc/textcmd/test/classbonusinfo.src` |
| M | `pkg/opt/alryc/textcmd/test/clearmount.src` |
| A | `pkg/opt/alryc/textcmd/test/combatlog.src` |
| M | `pkg/opt/alryc/textcmd/test/combattest.src` |
| A | `pkg/opt/alryc/textcmd/test/createnpcf.src` |
| M | `pkg/opt/alryc/textcmd/test/editcharacter.src` |
| M | `pkg/opt/alryc/textcmd/test/regeninfo.src` |
| A | `pkg/opt/alryc/textcmd/test/spawnshrines.src` |
| A | `pkg/opt/alryc/textcmd/test/testarena.src` |
| A | `pkg/opt/alryc/textcmd/test/testprotroll.src` |
| M | `pkg/opt/arcomage/include/arcoai.inc` |
| M | `pkg/opt/arcomage/include/arcocards.inc` |
| M | `pkg/opt/arcomage/match.src` |
| M | `pkg/opt/areaspawner/areaspawnerentrytick.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| M | `pkg/opt/champspawns/config/spawns.cfg` |
| M | `pkg/opt/Donator/pkg.cfg` |
| M | `pkg/opt/Events/textcmd/seer/createEventBag.src` |
| M | `pkg/opt/holybook/summonguardian.src` |
| M | `pkg/opt/karmafame/karmafame.inc` |
| M | `pkg/opt/karmafame/textcmd/admin/setkf.src` |
| M | `pkg/opt/karmafame/textcmd/test/resetkf.src` |
| M | `pkg/opt/loot/antiloot.inc` |
| M | `pkg/opt/lootlottery/commands/GM/cfglotto.src` |
| M | `pkg/opt/lootlottery/include/lootlottery.inc` |
| M | `pkg/opt/msg/commands/player/msg.src` |
| M | `pkg/opt/necro/raisedead.src` |
| M | `pkg/opt/necro/release.src` |
| M | `pkg/opt/omegacache/cacheinsert.src` |
| M | `pkg/opt/omegacache/omegacache.src` |
| M | `pkg/opt/omegamounts/textcmd/admin/omegamountadmin.src` |
| M | `pkg/opt/powerhour/textcmd/test/resetph.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/lowercaps.src` |
| M | `pkg/opt/powerscrolls/textcmd/test/raisecaps.src` |
| M | `pkg/opt/quests/ai/sutek.src` |
| M | `pkg/opt/quests/include/questdeath.inc` |
| M | `pkg/opt/quests/include/questdebuggump.inc` |
| M | `pkg/opt/quests/include/questfishing.inc` |
| M | `pkg/opt/quests/include/questjournal.inc` |
| M | `pkg/opt/quests/include/questnpcgump.inc` |
| M | `pkg/opt/quests/include/queststate.inc` |
| M | `pkg/opt/quests/textcmd/gm/questmap.src` |
| M | `pkg/opt/quests/textcmd/test/queststate.src` |
| M | `pkg/opt/randomero/textcmd/test/testnormal.src` |
| M | `pkg/opt/rituals/textcmd/test/chantbookcalib.src` |
| M | `pkg/opt/rituals/textcmd/test/ritualbooks.src` |
| M | `pkg/opt/roleplaying/rperstone.src` |
| M | `pkg/opt/roleplaying/textcmd/admin/fixstartgear.src` |
| M | `pkg/opt/roleplaying/textcmd/coun/macrotest.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/rperoff.src` |
| M | `pkg/opt/roleplaying/textcmd/seer/rperon.src` |
| M | `pkg/opt/shilitems/trashcanofwonders.src` |
| A | `pkg/opt/shrinelords/ai/shrinelord.src` |
| A | `pkg/opt/shrinelords/include/shrinepieces.inc` |
| A | `pkg/opt/shrinelords/pkg.cfg` |
| A | `pkg/opt/shrinelords/shrinewindow.src` |
| A | `pkg/opt/shrinelords/textcmd/test/shrinetest.src` |
| M | `pkg/opt/shrink/textcmd/test/shrink.src` |
| A | `pkg/opt/songbook/config/npcsongs.cfg` |
| M | `pkg/opt/songbook/frightai.src` |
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
| M | `pkg/opt/spawnpoint/include/customnpc.inc` |
| M | `pkg/opt/spawnpoint/noRemove.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/despawn.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/forcespawn.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/forcespawnarea.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/gotomobtype.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/gotonearestspawnpoint.src` |
| M | `pkg/opt/spawnpoint/textcmd/admin/primespawn.src` |
| M | `pkg/opt/Staff/include/staff.inc` |
| M | `pkg/opt/townstones/textcmd/admin/removetownmember.src` |
| M | `pkg/opt/versebook/Beastal_Bond.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/Life_Balance.src` |
| M | `pkg/opt/warriorforhire/textcmd/test/maxwfh.src` |
| M | `pkg/opt/warriorforhire/warrior.src` |
| M | `pkg/packethooks/chathook/ChatHook.src` |
| M | `pkg/packethooks/combatBook/booki.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/std/blacksmithy/blacksmithgump.inc` |
| M | `pkg/std/bulkorders/bulkorderbook.src` |
| M | `pkg/std/bulkorders/commands/gm/forcegivebod.src` |
| M | `pkg/std/bulkorders/commands/gm/givebulkorderbook.src` |
| M | `pkg/std/bulkorders/commands/gm/resetbodcooldown.src` |
| M | `pkg/std/camping/bedroll.src` |
| M | `pkg/std/cartography/cartography.src` |
| M | `pkg/std/cooking/cookbook.src` |
| M | `pkg/std/cooking/cooking.src` |
| M | `pkg/std/cooking/fillpitcher.src` |
| M | `pkg/std/fishing/fishing.inc` |
| M | `pkg/std/fishing/fishing.src` |
| M | `pkg/std/fishing/fishingnet.src` |
| M | `pkg/std/forensicevaluation/forensic_can_insert.src` |
| M | `pkg/std/healing/cleanbandages.src` |
| M | `pkg/std/healing/healing.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/mining/mining.src` |
| M | `pkg/std/runebook/runecaninsert.src` |
| M | `pkg/std/runebook/runeoninsert.src` |
| M | `pkg/std/snooping/stealitems.cfg` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/energy_field.src` |
| M | `pkg/std/spells/firefield.src` |
| M | `pkg/std/spells/parafield.src` |
| M | `pkg/std/spells/paralyze.src` |
| M | `pkg/std/spells/poisonfield.src` |
| M | `pkg/std/spells/SpellBook_Can_Insert.src` |
| M | `pkg/std/spells/SpellBook_Can_Remove.src` |
| M | `pkg/std/spells/wallofstone.src` |
| M | `pkg/std/tinkering/candlemaking.src` |
| M | `pkg/std/tinkering/tarot.src` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| A | `pkg/systems/adminpanel/include/adminactions.inc` |
| R | `pkg/opt/admin/include/adminpanel.inc` -> `pkg/systems/adminpanel/include/adminpanel.inc` |
| A | `pkg/systems/adminpanel/include/panelgump.inc` |
| A | `pkg/systems/adminpanel/include/panelpick.inc` |
| A | `pkg/systems/adminpanel/pkg.cfg` |
| A | `pkg/systems/adminpanel/removefromguild.src` |
| A | `pkg/systems/adminpanel/textcmd/admin/uncage.src` |
| A | `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` |
| A | `pkg/systems/adminpanel/textcmd/test/adminpanelas.src` |
| M | `pkg/systems/attributes/textcmd/admin/setplayermultipliers.src` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/settings.cfg` |
| A | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/hooks/shilcombat.src` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/combat/paralyzehit.src` |
| M | `pkg/systems/combat/paralyzeonhit.src` |
| M | `pkg/systems/combat/spellonhit.src` |
| M | `pkg/systems/combat/spellstrikescript.src` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| A | `pkg/systems/crafting/previewart.cfg` |
| A | `pkg/systems/npceditor/pkg.cfg` |
| A | `pkg/systems/npceditor/textcmd/admin/npcedit.src` |
| A | `pkg/systems/npcpanel/include/npcinfo.inc` |
| A | `pkg/systems/npcpanel/include/npcowner.inc` |
| A | `pkg/systems/npcpanel/openareaspawner.src` |
| A | `pkg/systems/npcpanel/pkg.cfg` |
| A | `pkg/systems/npcpanel/textcmd/coun/npcpanel.src` |
| A | `pkg/systems/npcpanel/textcmd/test/npcpanelas.src` |
| A | `pkg/systems/oldadminpanel/pkg.cfg` |
| R | `scripts/textcmd/admin/admin.src` -> `pkg/systems/oldadminpanel/textcmd/admin/admin.src` |
| R | `pkg/opt/alryc/textcmd/test/testadminpanel.src` -> `pkg/systems/oldadminpanel/textcmd/test/testadminpanel.src` |
| A | `pkg/systems/oldmobedit/pkg.cfg` |
| R | `pkg/commands/commands/gm/mobedit.src` -> `pkg/systems/oldmobedit/textcmd/admin/mobedit.src` |
| R | `pkg/opt/spawnpoint/textcmd/admin/newmobedit.src` -> `pkg/systems/oldmobedit/textcmd/admin/newmobedit.src` |
| M | `pkg/systems/playervendor/commands/admin/playermerchantstatus.src` |
| M | `pkg/systems/playervendor/commands/player/escrow.src` |
| M | `pkg/utils/mdgumps/include/gumpPrompt.inc` |
| M | `pythonscripts/_gen_command_synopses_cfg.py` |
| A | `pythonscripts/_gen_craft_preview_art_cfg.py` |
| A | `pythonscripts/_remove_old_admin_datafiles.py` |
| D | `scripts/ai/air.src` |
| A | `scripts/ai/alchemistkillpcs.src` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/archerkillpcs.src` |
| M | `scripts/ai/bardkillpcs.src` |
| M | `scripts/ai/bardok.src` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/chaosspellkillpcs.src` |
| M | `scripts/ai/combat/animalcombatevent.inc` |
| A | `scripts/ai/combat/bardcombatevent.inc` |
| M | `scripts/ai/combat/chaosfight.inc` |
| M | `scripts/ai/combat/defaultcombatevent.inc` |
| M | `scripts/ai/combat/dgangercombatevent.inc` |
| M | `scripts/ai/combat/doppelcombatevent.inc` |
| M | `scripts/ai/combat/explosioncombatevent.inc` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/firecombatevent.inc` |
| M | `scripts/ai/combat/healercombatevent.inc` |
| M | `scripts/ai/combat/poisoncombatevent.inc` |
| M | `scripts/ai/combat/slimecombatevent.inc` |
| M | `scripts/ai/combat/spellcombatevent.inc` |
| M | `scripts/ai/combat/spidercombatevent.inc` |
| M | `scripts/ai/combat/vortexcombatevent.inc` |
| M | `scripts/ai/combat/warriorcombatevent.inc` |
| D | `scripts/ai/earth.src` |
| D | `scripts/ai/fire.src` |
| M | `scripts/ai/formationleader.src` |
| M | `scripts/ai/gambler.src` |
| M | `scripts/ai/goodcaster.src` |
| D | `scripts/ai/holyshrine.src` |
| M | `scripts/ai/immobile.src` |
| M | `scripts/ai/main/barracoon.inc` |
| M | `scripts/ai/main/npcinfo.inc` |
| M | `scripts/ai/main/setup.inc` |
| M | `scripts/ai/newbiemultikillpcs.src` |
| D | `scripts/ai/poison.src` |
| M | `scripts/ai/rikktor.src` |
| M | `scripts/ai/setup/animalsetup.inc` |
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/modsetup.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| D | `scripts/ai/shadow.src` |
| M | `scripts/ai/soulwhisperer.src` |
| M | `scripts/ai/spellkillpcs.src` |
| D | `scripts/ai/stygianshrine.src` |
| M | `scripts/ai/sum.src` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/ai/titlemaster1.src` |
| M | `scripts/ai/vanityvendor.src` |
| D | `scripts/ai/water.src` |
| M | `scripts/console/about.src` |
| M | `scripts/console/itemcount.src` |
| M | `scripts/console/npccount.src` |
| M | `scripts/console/removechars.src` |
| M | `scripts/console/time.src` |
| M | `scripts/control/bookinsert.src` |
| M | `scripts/control/bookremove.src` |
| M | `scripts/control/can_insert_container.src` |
| M | `scripts/control/lockchests.src` |
| M | `scripts/control/noinsert.src` |
| M | `scripts/control/packinsert.src` |
| M | `scripts/control/packremove.src` |
| M | `scripts/control/skilladvancerequip.src` |
| M | `scripts/control/trashInsert.src` |
| M | `scripts/control/trashRemove.src` |
| M | `scripts/include/bard.inc` |
| M | `scripts/include/classes.inc` |
| A | `scripts/include/combatlog.inc` |
| M | `scripts/include/constants/locations.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dismount.inc` |
| M | `scripts/include/dotempmods.inc` |
| M | `scripts/include/fields.inc` |
| M | `scripts/include/npccast.inc` |
| A | `scripts/include/npceditar.inc` |
| A | `scripts/include/npcrollprops.inc` |
| A | `scripts/include/npcspawncolor.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/resourcemanager.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/items/burin.src` |
| M | `scripts/items/coords.src` |
| M | `scripts/items/racegate.src` |
| M | `scripts/items/timedmoongate.src` |
| M | `scripts/items/torch.src` |
| M | `scripts/items/walkonspiderweb.src` |
| M | `scripts/items/walkonweb.src` |
| M | `scripts/items/warning.src` |
| M | `scripts/items/zapper.src` |
| M | `scripts/misc/charprofile.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/namechanger.src` |
| M | `scripts/misc/rise.src` |
| M | `scripts/playermanager.src` |
| M | `scripts/textcmd/admin/akill.src` |
| M | `scripts/textcmd/admin/buzz.src` |
| M | `scripts/textcmd/admin/changecolor.src` |
| M | `scripts/textcmd/admin/changegraphic.src` |
| M | `scripts/textcmd/admin/checkspeed.src` |
| M | `scripts/textcmd/admin/concealmobs.src` |
| M | `scripts/textcmd/admin/createspawnpoint.src` |
| M | `scripts/textcmd/admin/deathgate.src` |
| M | `scripts/textcmd/admin/dress.src` |
| M | `scripts/textcmd/admin/dyebeard.src` |
| M | `scripts/textcmd/admin/dyehair.src` |
| M | `scripts/textcmd/admin/equip.src` |
| M | `scripts/textcmd/admin/gbs.src` |
| M | `scripts/textcmd/admin/globalnoloot.src` |
| M | `scripts/textcmd/admin/hidemobs.src` |
| M | `scripts/textcmd/admin/maxcaps.src` |
| M | `scripts/textcmd/admin/restart.src` |
| M | `scripts/textcmd/admin/setallskills.src` |
| M | `scripts/textcmd/admin/setclass.src` |
| M | `scripts/textcmd/admin/setname.src` |
| M | `scripts/textcmd/admin/zulushutdown.src` |
| M | `scripts/textcmd/coun/chattimeout.src` |
| M | `scripts/textcmd/coun/createnpc.src` |
| M | `scripts/textcmd/coun/findtotem.src` |
| M | `scripts/textcmd/coun/jail.src` |
| M | `scripts/textcmd/coun/notes.src` |
| M | `scripts/textcmd/coun/openpack.src` |
| M | `scripts/textcmd/coun/privs.src` |
| M | `scripts/textcmd/coun/release.src` |
| M | `scripts/textcmd/coun/releaseinfo.src` |
| M | `scripts/textcmd/coun/res.src` |
| M | `scripts/textcmd/coun/sayabove.src` |
| M | `scripts/textcmd/coun/thaw.src` |
| M | `scripts/textcmd/coun/unparalyze.src` |
| M | `scripts/textcmd/coun/warning.src` |
| M | `scripts/textcmd/gm/changename.src` |
| M | `scripts/textcmd/gm/changesex.src` |
| M | `scripts/textcmd/gm/iteminfo.src` |
| M | `scripts/textcmd/gm/kick.src` |
| M | `scripts/textcmd/gm/openpack.src` |
| M | `scripts/textcmd/gm/props.src` |
| M | `scripts/textcmd/gm/setprop.src` |
| M | `scripts/textcmd/gm/shave.src` |
| M | `scripts/textcmd/gm/silence.src` |
| M | `scripts/textcmd/player/pagans.src` |
| M | `scripts/textcmd/player/reags.src` |
| M | `scripts/textcmd/seer/action.src` |
| M | `scripts/textcmd/seer/chatban.src` |
| M | `scripts/textcmd/seer/createnpc.src` |
| M | `scripts/textcmd/seer/freeze.src` |
| M | `scripts/textcmd/seer/info.src` |
| M | `scripts/textcmd/seer/kill.src` |
| M | `scripts/textcmd/seer/refresh.src` |
| M | `scripts/textcmd/seer/sayabove.src` |
| M | `scripts/textcmd/seer/tame.src` |
| M | `scripts/textcmd/seer/turn.src` |
| M | `scripts/textcmd/seer/untamable.src` |
| M | `scripts/textcmd/test/accountpolicyinfo.src` |
| M | `scripts/textcmd/test/bodpoints.src` |
| M | `scripts/textcmd/test/donationboxesweep.src` |
| M | `scripts/textcmd/test/householdmanager.src` |
| M | `scripts/textcmd/test/killpid.src` |
| M | `scripts/textcmd/test/listcontents.src` |
| M | `scripts/textcmd/test/makestaff.src` |
| M | `scripts/textcmd/test/resetgiftcooldown.src` |
| M | `scripts/textcmd/test/restartall.src` |
| M | `scripts/textcmd/test/startscript.src` |
| M | `scripts/textcmd/test/test.src` |
| M | `scripts/textcmd/test/unload.src` |

---

## Detailed Changes By Theme

### 1. Crafting detail gump: item preview panel

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`

Notable functional changes:
- `CraftMenu_ShowDetailGump`: gump widened 530 -> 670. Title bar and bottom button panel widened to 650; the text panel (10..520) is unchanged; new panel at 525,37 (135x280) with a centred "PREVIEW" header. Alpha region and centred title follow the new width. No button or text moved.
- New `CraftMenu_GetPreviewArt( element, objtype )`, called once per gump session: the crafted objtype is `ResultObjtype` when set, else the recipe key. Graphic = `GetItemDescriptor( made ).Graphic`, else `made` itself when <= 0xFFFF; returns 0 (no picture) when neither resolves. Base hue = the recipe's `Color` if set, else the itemdesc `Color`. Returns `{ graphic, made, hue, x, y }`.
- Placement: looks the graphic up in `:crafting:previewart` and centres the visible pixels on 592,186 (`CRAFTMENU_PREVIEW_CX/CY`): `x = CX - X - W/2`, `y = CY - Y - H/2`. A graphic with no entry is drawn at 540,70 (`CRAFTMENU_PREVIEW_DEFAULT_X/Y`).
- Drawn with `GFTilePic` (TilePicHue). Item hues need no -1 shift there, unlike GumpPicHued.
- Recipe schema comment gains an optional `Color` field (preview hue override). No recipe sets it today.

Expected impact:
- Every craft on the shared menu (carpentry, blacksmithy, bowcraft, tailoring, tinkering, alchemy, Alchemy Plus, crafterboost refinement) shows the crafted item on its recipe page. Tile art can't be scaled, so it draws at its normal size; the largest crafted art (85 px wide, 188 px tall) fits the panel.

### 2. Preview hue follows the picked material

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`

Notable functional changes:
- New `CraftMenu_PreviewMaterialHue( skill_id, element, made, slot1Request, slot2Request )`, evaluated on every redraw so a Pick changes the picture immediately. A return of 0 keeps the base hue from `CraftMenu_GetPreviewArt`. It mirrors each craft's make code:
  - Carpentry (`carpentry.src` `result_color`): slot 2 gold ingot -> `CRAFTMENU_GOLD_HUE` (0x0033, = `GOLD_COLOR`); slot 2 coloured -> its colour; else slot 1's colour.
  - Tinkering (`ApplyMaterialProperties` on `namingResource`): slot 2 when the recipe has `Material2Type`, else slot 1; gold ingot in either -> gold.
  - Bowcraft (`CraftLogRecipe` `logs_color`): `MaterialType` Log only. An uncoloured log on a recipe with a second slot uses the reagent fallback (0x6050 -> 2733, 0xb201 -> 1152, 0x1403 -> 1078). Ammo returns 0.
  - Blacksmithy (`ApplyMaterialProperties`): `Category` Smelting returns 0 (the ingot keeps its own hue); gold ingot -> gold; else slot 1's colour. Crafterboost refinement passes `SKILLID_BLACKSMITHY` and lands here too.
  - Tailoring: slot 1's colour.
  - Alchemy and anything else: 0.

Expected impact:
- The picture's colour matches the item the chosen materials make.
- Known and left: crafterboost refinement does not tint for gold ingots (`refinement_gump.src` uses the ingot's own colour, 0), but the Blacksmithy rule previews gold.

### 3. Generated art-bounds table and its generator

Files involved:
- `pythonscripts/_gen_craft_preview_art_cfg.py` (new)
- `pkg/systems/crafting/previewart.cfg` (new, generated)
- `.claude/skills/escript-gotchas/SKILL.md`, `.claude/subagent-briefing.md`

Notable functional changes:
- A TilePic draws the whole art bitmap from its top-left corner, and crafted art has empty padding (mostly at the bottom), so centring needs each graphic's visible-pixel box. The server can't read art, so the generator builds `PreviewArt 0x<graphic> { X Y W H }` blocks.
- Reads the client's `artLegacyMUL.uop` (default `D:\Zuluhotel2\Zuluhotel Omega\`, overridable as the first argument), not the server's `mul/` copy, which is older. UOP index parsed directly; entries found by the lookup3 `hashlittle2` of `build/artlegacymul/%08d.tga` (0x4000 + graphic); zlib entries handled. Bounds come from the RLE row runs.
- Graphics come from the recipe blocks (blocks with a `Category`) of the 8 cfgs in `RECIPE_CFGS`, resolved the same way as `CraftMenu_GetPreviewArt` (ResultObjtype, then the itemdesc `Graphic` from every `itemdesc.cfg`, then the objtype itself).
- Run once on 2026-12-09: 1,015 entries, no graphic without art. Output is CRLF.
- Gotchas skill (new craftable checklist) and subagent briefing: re-run the generator after adding a recipe; never hand-edit `previewart.cfg`.

Expected impact:
- No player-visible effect on its own; it centres the preview. A recipe added without a re-run still shows its picture, at the fixed top-left spot.

### 4. NPC combat core (ecaa05b)

Files involved:
- `pkg/systems/combat/hooks/omegaattack.inc`, `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/config/settings.cfg`
- `scripts/include/damages.inc`, `scripts/include/npccast.inc`, `scripts/include/starteqp.inc`, `scripts/include/spelldata.inc`
- `scripts/ai/combat/spellcombatevent.inc`, `scripts/ai/combat/healercombatevent.inc`, `scripts/ai/combat/fight.inc`, `scripts/ai/combat/chaosfight.inc`, `scripts/ai/main/setup.inc`, `scripts/ai/setup/setup.inc`, `scripts/ai/setup/spellsetup.inc` and the caster AIs (`spellkillpcs`, `chaosspellkillpcs`, `goodcaster`, `bardok`, `chaosmultikillpcs`, `newbiemultikillpcs`, `rikktor`, `formationleader`, `sum`)
- `pkg/systems/combat/spellonhit.src`, `pkg/systems/combat/spellstrikescript.src`, `pkg/std/blacksmithy/blacksmithgump.inc`
- `pkg/opt/lootlottery/include/lootlottery.inc`, `pkg/opt/spawnpoint/include/customnpc.inc`, `pkg/opt/spawnpoint/textcmd/admin/newmobedit.src`, `pkg/packethooks/megacliloc/mobiledata.src`

Notable functional changes:
- Hit chance (omegaattack.inc): the Mage/Bard class-skill rule now applies to players only; NPCs with `CProp IsMage` / `IsBard` use their weapon skill (IsMage bosses were stuck at the 10% floor; ZH2.5 373d236).
- New opt-in `CProp StatDamage i1`: `NpcStatDamageMultiplier(who, "melee"|"ranged"|"spell")` in damages.inc; melee x(1+STR x StrMelee)(1+DEX x DexMelee), archery x(1+DEX x DexRanged), spells x(1+INT x IntSpell). Constants in combat `settings.cfg` Elem `NpcStatDamage` (0.0005 / 0.0002 / 0.0005 / 0.0005). Called from the hitscriptinc.inc NPC branches and CalcSpellDamage.
- `cast_pct` / `num_casts` wired in npccast.inc + spellcombatevent.inc: one check every 2 s, `#CastsThisFight` counted per fight and cleared in `post_combat()`; `spell reflect` only casts when listed; `CasterKeepsDistance()` keeps a caster back while it has casts left.
- Bone armour: blacksmithgump.inc set `OnHitScript "Undead"` and `ProtectedType ":combat:raceresistonhit"` swapped; fixed.
- Thief gate in spellonhit.src / spellstrikescript.src matches the hit pipeline (Mage/Bard players only, NPCs never gated).
- `MagicItemLevel` / `MagicItemChance` accept ranges (`50-60`), lists and dice, rolled per kill (starteqp.inc, lootlottery.inc, spawnpoint editors, megacliloc mobile data).

Expected impact:
- Casters cast at a steady rate; NPC stat damage is available per template; fixed bone armour zone hits.

### 5. Bard NPCs (ecaa05b)

Files involved:
- `scripts/ai/bardkillpcs.src` (rewritten), `scripts/ai/combat/bardcombatevent.inc` (new), `scripts/include/bard.inc`, `pkg/opt/songbook/config/npcsongs.cfg` (new), 15 song scripts in `pkg/opt/songbook/`, `pkg/opt/songbook/frightai.src`

Notable functional changes:
- Song timer with `song_pct` / `song_delay` / `num_songs`; priority picks via NpcSmartBoost / NpcSmartAoE; stamina costs 10/15/20 by song tier with a 10-point reserve; hover 2-3 tiles; rally (Provocation) and dazzle (Peacemaking drops the target's war mode).
- NPC song power from Musicianship on a steep curve (`npcsongs.cfg` Elem NpcSongs: Exponent 2.5, Max values, MusicianshipPerLevel 30, BuffDuration 300); `GetNpcBardLevel` has no floor; NPC buffs last 5 minutes.
- Sirens duration and the fright AI loop fixed; a bard with nothing worth singing fights instead of hovering.

Expected impact:
- NPC bards buff, heal and rally their allies and can calm players.

### 6. AI: archers, alchemist, anger sounds (ecaa05b)

Files involved:
- `scripts/ai/archerkillpcs.src`, `scripts/ai/alchemistkillpcs.src` (new), `scripts/ai/main/npcinfo.inc`, `scripts/ai/tamed.src`, `scripts/ai/animaltrainer.src`

Notable functional changes:
- `HasBow()` accepts any equipped Archery weapon; ammo = the bow's itemdesc `ProjectileType`; `NonConsumingProjectile` needs none; stowed weapons recorded in `#StowedWeapons` / `#StowedAt` and `RedrawBow()` re-equips the bow 2 s after the target leaves melee range.
- New `alchemistkillpcs`: throws explosion potions while kiting, then fights with its own weapon.
- `PlayAngerSound` (npcinfo.inc) from `Fight()` with the template `AngerSound`; flee counter reset.

Expected impact:
- Kiting archers, a potion-throwing NPC type, anger cries.

### 7. Karma and fame (ecaa05b + 284c714)

Files involved:
- `pkg/opt/karmafame/karmafame.inc`, `scripts/ai/setup/modsetup.inc`, `config/npcdesc.cfg` (every template), `pkg/opt/areaspawner/include/areaspawner.inc`

Notable functional changes:
- ZH2.5 template karma/fame port: `NpcTemplateKarmaFame(tmpl)` reads `alignment` / `Karma` / `Fame` / `KarmaLoss` / `FameLoss` (a `:pkg:name` template is looked up as `name`); modsetup.inc copies them to the Karma/Fame CProps on every AI start.
- 284c714: every template's Karma/Fame from its MagicItemLevel by the curve 500/900/1300/2000/3000/4250/6000/8000/11000/15000; slow zone `KF_SLOW_ZONE := 8000`: an NPC kill that would raise karma (or fame) at 8000+ pays 1 point (delta 50, AwardKarma divides by 50). Positive karma only, on purpose; losses are never slowed (comment added after review).

Expected impact:
- Kill rewards follow monster strength; the top of the karma/fame range is a long climb.

### 8. Omega Mounts and loot cleanup (ecaa05b)

Files involved:
- `scripts/ai/tamed.src`, `scripts/include/dismount.inc`, `config/npcdesc.cfg`, `config/nlootgroup.cfg`

Notable functional changes:
- `DonatorMount` CProp renamed `OmegaMount` (tamed.src moves an old flag over once); Omega Mounts refuse the stable; donatorhorse / donatorostard templates removed.
- Junk pool: 16 dead item names fixed, 30 everyday items added.

Expected impact:
- Renamed mounts, no stabling; junk loot always creates an item.

### 9. Ratkin rework (284c714; randname and LootOnRisen in ecaa05b)

Files involved:
- `config/npcdesc.cfg` (Slayer Type sRatkin, 9 categories), `config/equip.cfg` (Ratkin section), `pkg/systems/combat/config/itemdesc.cfg` (RATKIN NPC WEAPONS 0x38800-0x38826 + RatKingShroud 0x38827), `config/nlootgroup.cfg` (groups 400-447, Circle1-4Scrolls, Instruments, Circle25-27Songs, RatkinJunk/RatkinJunk2), `pkg/opt/spawnpoint/config/groups.cfg` (400-408), `pkg/opt/areaspawner/config/areagroups.cfg` (400-408), `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/std/snooping/stealitems.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `scripts/include/randname.inc`, `scripts/misc/death.src`, `scripts/misc/rise.src`

Notable functional changes:
- Ratkin designer output: regular rungs 1-3 (fighters, archers, mage, bards), elder rungs (stats/armour/karma doubled, silver), lesser bosses, bosses (hornedrat, kappa -> kapparat), super boss theratking rising into hornedratascended; ratman4-11 deleted, ratman_lord -> ratmanlord everywhere; `CProp StatDamage i1` on the designed rats.
- `CProp LootOnRisen`: death.src gives the first corpse noloot and destroys its gear; rise.src leaves the risen NPC lootable so it rolls its own group.
- randname.inc: bodies 274/275/288/1282/1310/1827 take `<random>`; `PreservePrefix` keeps text before `<random>`.
- Snooping: elder snoop/steal/provoke/peacemake/entice 40/60/80, lesser bosses 90; 49 ratkin packs; 7 alias pools in stealitems.cfg (gems, reagents, platemailarmor, clothes, weapon, ores1, tools) so no pack line points at a missing pool.

Expected impact:
- A full rat ladder; the Rat King and Kappa pay out only from their risen form.

### 10. Combat test log (.combatlog)

Files involved:
- `scripts/include/combatlog.inc` (new), `pkg/opt/alryc/textcmd/test/combatlog.src` (new)
- Hooks: `pkg/systems/combat/include/hitscriptinc.inc`, `scripts/include/damages.inc`, `scripts/include/npccast.inc`, `scripts/ai/combat/bardcombatevent.inc`, `pkg/std/healing/healing.src`, `pkg/opt/songbook/songoflife.src`, `pkg/std/spells/paralyze.src`, `pkg/systems/combat/paralyzehit.src`, `pkg/systems/combat/paralyzeonhit.src`, `scripts/misc/death.src`, `scripts/misc/chrdeath.src`
- `pkg/opt/areaspawner/include/areaspawnergump.inc` (local `realms` -> `realm_list`, it clashed with polsys.em `Realms()` once damages.inc pulled polsys in)

Notable functional changes:
- `CLogOn()` gates CLOG lines (console + log/pol.log) for fights with a player: SWING, MELEE (base, shield, AR absorb, raw), DMG, CAST, HEAL, EFFECT (paralyze, with "already paralyzed" notes using `CanMod(x, "p")`), DEATH, PC snapshot.
- healing.src: `CheckSkill` result held in `heal_ok` so the heal can be logged once.
- Review fix: the switch is the non-saved global `#CombatLog`, so a restart turns it off.

Expected impact:
- Staff test tool; no direct gameplay change.

### 11. Swing animations per body, hunger and cast rate

Files involved:
- `pkg/systems/combat/config/swingactions.cfg` (new), `pkg/systems/combat/hooks/omegaattack.inc`, `config/animxlate.cfg`, `scripts/ai/main/setup.inc`, `scripts/ai/setup/setup.inc`, `scripts/ai/setup/spellsetup.inc`

Notable functional changes:
- `OmegaSwingAction(attacker, anim)`: a random attack per swing from actions 4-6 (Monster) or 5-6 (Animal/Sea) per animxlate.cfg; a body listed in swingactions.cfg (`SwingBody <graphic>` with `Action` lines, built from the client anim files) only picks those; table cached in `g_swing_body_actions`. animxlate.cfg Monster/Animal/Sea lists extended (+686 lines), 284c714 adds 0x2c1, 0x2d0, 0x33d, 0x340, 0x599 and SwingBody 705/720/829/832/1433.
- Hunger hit chance: no penalty at hunger 0-5, 5% per level above (famished 15 = -50%).
- Default `cast_pct` 50 (the old fixed rate) for templates without one.

Expected impact:
- No more empty swing animations; mild hunger is free.

### 12. Spawn hues (colorlist) and rise handling

Files involved:
- `scripts/include/npcspawncolor.inc` (new), `scripts/ai/setup/setup.inc`, `spellsetup.inc`, `killpcssetup.inc`, `archersetup.inc`, `animalsetup.inc`, `config/npcdesc.cfg` (header), `scripts/misc/rise.src`, `scripts/include/damages.inc`

Notable functional changes:
- `ApplySpawnHue(mob, npcelem)`: new template key `colorlist` (one hue from the list) beats `colorrange`; colorrange can now roll its top value; truecolor is set with the colour.
- `CProp RiseLeavesLoot` (Tainted shrines): rise.src leaves the corpse and its loot in place instead of moving them into the risen Lord.
- `CProp SlainOnlyBy <DMGID mask>`: in `ApplyTheDamage` a lethal blow whose `attack_type` has none of the mask's bits leaves the NPC at 1 HP; `SlainOnlyByHint()` prints "*It clings on... only X can end it*" at most every 10 s (`#SlainHint`), with a generic text for masks outside the six elements (review fix). `.kill` (mobile.kill()) is unaffected. Header doc line in npcdesc.cfg.

Expected impact:
- Bosses spawn in varied hues; Tainted shrines need their opposing element and keep their loot.

### 13. Elementals rework (Elementals designer)

Files involved:
- `config/npcdesc.cfg`, `config/equip.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `config/animxlate.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/systems/combat/config/swingactions.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/std/treasuremap/guardians.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `pkg/opt/holybook/summonguardian.src`, `scripts/ai/sum.src`, `pkg/opt/quests/ai/sutek.src`, `scripts/ai/soulwhisperer.src`

Notable functional changes:
- npcdesc Slayer Type sElemental rebuilt in 14 categories (rungs 1-3, Ancient Lords, harder low/medium/high, tier 8 lesser bosses, bosses, super bosses, Lights, Shades, Shadows, summon-only); the Uncategorized "Elementals" sub-section removed. 15 templates deleted: bloodelemental, shadowelemental, shadowelemental2, hyperion, buran, stomp, stamp, behemoth, terramental, fireelemental2, waterelemental2, airelemental2, acid_elemental, blood_elemental2, agapite_elemental. crystal_elemental2 renamed crystalelemental2. 28 retyped templates moved: 19 golems + bladespirit, twistedanimation, magusbane, magehunter into Animated (new "Golems" category), darkrider + vortexsorcerer into Human, babyblue into Giantkin, quagmire + quagmires into Plant Boss's. Shrines rewritten in place; new evilstygianshrine, evilholyshrine. New split templates holywispsummon, infernalwispsummon, umbralflickerminion, phoenixreborn, emberphoenixreborn.
- Stats: STR/DEX/INT ladders (+-10%, wisps +-20%) with `CProp StatDamage i1` on 68 cards; DEX set per card for a swing time per rung (2.4 s rung 1 -> 1.3 s supers, casters x1.2, fast cards x0.8); weapon dice re-tuned to a melee damage curve 5/12/22/26/34/44/55/70/90/115 a second (casters 60%). Protections as dice strings rolled per spawn (section 14). HP, mana, stamina as designed; bosses/supers HP ordered (bedrock and worldpillar highest).
- 53 new NPC weapons 0x38828-0x3885C (ELEMENTAL NPC WEAPONS section after RatKingShroud): element hit sounds, `<element>FuryScript` with `ChanceOfEffect` 35/45 on bosses/supers, `spellstrikescript` procs (`HitWithSpell` 57 Earthquake on AncientEarthMace 15%, 83 Shifting Earth on Bedrock/World-Pillar 35/45%), `poisonhit` with `Poisonlvl` on the poison ladder; evil shrines get their own weapons 0x38855-0x3885C (their old sets balron1/behemoth/poisonelemental are shared by 20+ NPCs). Radiantwispweapon 0x77dc Damage edited in place.
- Gear: Elemental section in equip.cfg (casters Armor5/7/10/15, melee Armor20/30/40/50 on the harder rungs); the orphaned bloodelemental set removed.
- Loot: own loot group per card in 1500-1574 (section at the end of nlootgroup.cfg); phoenix/emberphoenix use LootOnRisen (loot on the reborn); shadow groups' `NormalWeapon` typo fixed to `NormalWeapons`; deleted names stripped from loot-group comments.
- Spawns: spawnpoint groups 34/35/36/77 switched off, 1500-1512 added after group 36; area groups 1500-1512 replace the old Elemental block; deleted templates purged from every spawnpoint group (also the non-elemental ones), retyped cards added to their new area groups (1100/1101/1102, 202, 1400, 504; bladespirit and vortexsorcerer none).
- Snoop packs (Elementals section at the end of stealme.cfg) from the card notes; old elemental and deleted packs removed. Carving (section at the end of corpses.cfg): earth ore ladders, boss/super element reagents, super rare gems + New Zulu ore; vortex1, efreet, snowelemental, iceelemental, shimmeringeffusion and snowelementallord stay `nocorpse` with no carving; emberphoenix keeps its corpse (rise needs it) but is not carvable.
- Treasure-map guardians: stamp -> wardenofoldskies, stomp -> bedrock, behemoth -> unquenched, terramental -> magmalord, hyperion/buran -> worldpillar (Group 6 duplicate dropped, renumbered to num 25), bloodelemental -> primordialpoisonelemental. Champion spawn 3: bloodelemental removed (the golems stay in level 2 for now: removing them empties the level).
- Scripts: summonguardian.src summons holywispsummon (players and NPCs whose template alignment is good, `:pkg:` prefix stripped by `IsGoodNpcTemplate`) or infernalwispsummon; sum.src calls umbralflickerminion; sutek.src / soulwhisperer.src titan pools replace hyperion + buran with worldpillar.

Expected impact:
- See the patch notes: a five-element ladder from rung 1 to super boss with its own loot, sounds, snoop packs and carving.

### 14. Setup roll for dice-string protections

Files involved:
- `scripts/include/npcrollprops.inc` (new), `scripts/ai/setup/modsetup.inc`, `pkg/opt/alryc/textcmd/test/testprotroll.src` (new), `config/command_synopses.cfg`

Notable functional changes:
- `RollTemplateCProps(mob)` on every AI start: each of Fire/Water/Air/Earth/Necro/Holy/PhysicalProtection, PermPoisonImmunity and Permmr that still holds a string (template `s1d21+99`) becomes `RandomDiceStr` of it; an integer is never rolled again, so it rolls once per NPC.
- `.testprotroll`: spawns a frozen NPC of every template with a dice-string protection, waits 5 s, checks every value is an integer inside its dice range, removes them; `keep` / `check` / `clear` for a restart test (GProp `ProtRollTestNPCs`, CProp `ProtRollTest`).

Expected impact:
- Elemental resistances vary per spawn.

### 15. Caster self-heal by max HP

Files involved:
- `scripts/ai/combat/spellcombatevent.inc`, `healercombatevent.inc`, `dgangercombatevent.inc`, `doppelcombatevent.inc`

Notable functional changes:
- Greater Heal on itself at `GetHP(me) < GetMaxHP(me)/2` instead of `GetStrength(me)/2` (6 sites); doppelganger shape change at `GetMaxHP(me)/5` and refill to `GetMaxHP(me)`.

Expected impact:
- Same as before for templates whose STR equals their HP; NPCs with STR below their HP heal at half health instead of near death.

### 16. Staff test commands

Files involved:
- `pkg/opt/alryc/textcmd/test/createnpcf.src`, `testarena.src`, `bodycolors.src` (new), `config/command_synopses.cfg`

Notable functional changes:
- `.createnpcf <template>` spawns a frozen NPC; `.testarena` builds a fenced test pen with its own area spawner (`.testarena remove`); `.bodycolors` previews a hue range on a body.

Expected impact:
- Staff tools only.

---

### 17. Shrine lords: claim window and account-wide pieces (pkg/opt/shrinelords)

Files involved:
- `pkg/opt/shrinelords/pkg.cfg`, `include/shrinepieces.inc`, `ai/shrinelord.src`, `shrinewindow.src`, `textcmd/test/shrinetest.src` (new), `config/command_synopses.cfg` (regenerated)
- `config/npcdesc.cfg` (Script lines of the eight shrine lord templates)
- `scripts/ai/water.src`, `earth.src`, `air.src`, `fire.src`, `shadow.src`, `poison.src`, `holyshrine.src`, `stygianshrine.src` (deleted)

Notable functional changes:
- One AI, `:shrinelords:ai/shrinelord`, for `waterlordshrine`, `earthshrine`, `airshrine`, `fireshrine`, `shadowshrine`, `poisonshrine`, `holyshrine` and `stygianshrine`; the eight npcdesc `Script` lines point to it. The lord's sets come from `ShrineLordSets(template)` (Water: `water` + `shell`; each other lord its own pentagram).
- Saying "claim" starts `:shrinelords:shrinewindow` with `{ who, lord }` via `Start_Script`, so the NPC no longer blocks in `SendDialogGump`. One window per player: the window keeps its pid in `#ShrineWindowPid` and closes an older one with `CloseGump(who, oldpid)`. "hello"/"help" now speaks the instructions instead of opening the old help gump.
- `SYSEVENT_ITEM_GIVEN` hands the item back (backpack, else the player's feet) with "Say claim and I will take your pieces." The old `ProcessItem`/`TakeShell` drag-and-drop hand-in is gone.
- Storage moved from per-character CProps (`pent1-9`, `epent`, `apent`, `fpent`, `spent`, `ppent`, `hpent`, `stygianpent`, `shell1-9`) to one account prop, `ShrinePieces`: a dictionary of set key to a 0-511 mask (bit n-1 = piece n). No migration (beta); the old CProps are no longer read.
- `ShrineHandIn()` searches the whole backpack (`EnumerateItemsInContainer`, sub-bags included, locked ones skipped), takes one of each piece the mask lacks (one off a stack via `SubtractAmount`, else `DestroyItem`) and sets each bit only after its piece is used, inside `Set_Critical`. Spares stay in the pack.
- Claim: the old prize window (same text, tiles and buttons 2/3/4, rebuilt with mdgumps) is shown first; after a pick the range is rechecked and `ShrineTakeFullSet()` clears the mask under `Set_Critical` before `SWMakePrize()` creates anything. The old scripts made the prize first and cleared afterwards. Full backpack: the prize drops at the player's feet. Prizes and the Stygian reward bag (3 x `MakeLoot(bag, 200, ...)`) are unchanged. The shell prizes are no longer hued 1174 (the old water.src hue painted the new pre-coloured 0xB923-0xB94D art solid gold); they now look the same as the Water pentagram prizes.
- Window art: each pentagram is drawn from tiles 0xFE6-0xFEE (piece n = 0xFE6+n-1) at the cell offsets of multi 0x1F52 (`SWPentTiles()`), hued with the piece item's colour when held, 946 when in the backpack, 1109 when missing. The Water row adds the nine shell graphics 0xFC4-0xFCC with their item hues. Buttons act only within 4 tiles of the lord (`SHRINE_RANGE`).
- `ShrineSetCompleted(who, setkey)` is an empty hook called once per prize, after the set is cleared (for the parked Osiredon shell-boss roll).
- Staff test `.shrinetest <water|earth|air|fire|shadow|poison|holy|stygian> [full|clear|random|pieces]` opens the window without the NPC: the caller stands in for the lord (`shrinewindow` takes optional `params[3]` set keys and `params[4]` heading). The options set the caller's account masks or create one of each piece in the backpack; Hand in and Claim are real.

Expected impact:
- Players say claim, see their progress as the pentagram itself, and hand in every needed piece in one click; progress is shared by every character on the account. Pieces handed in before this patch no longer count.

---

### 18. Donation boxes: sweep paused for the beta

Files involved:
- `pkg/items/donationbox/include/donationbox.inc`, `scripts/textcmd/test/donationboxesweep.src`

Notable functional changes:
- New `const DONATION_SWEEP_BETA_PAUSE := 1`. `DonationSweepEnabled()` returns 0 while it is set, so the hourly sweeper skips every tick. The `.donationboxesweep` toggle could not do this: it stores `#DonationSweepDisabled`, a `#` global property that resets on every restart.
- `.donationboxesweep on`/`toggle` now report the real state through `TellState()`, and `status` says when the beta pause is what keeps the sweep off.
- Items are still stamped with `donatedat` on insert.

Expected impact:
- Donations stay in the boxes until launch. **Release checklist:** set `DONATION_SWEEP_BETA_PAUSE` to 0 at launch; the first sweep after that destroys every item donated more than `DONATION_TTL_SECONDS` (14 days) earlier, so effectively all beta donations.

---

### 19. Debug helpers commented out

Files involved:
- `pkg/items/donationbox/include/donationbox.inc`, `scripts/onCreate.src`, `scripts/onInsert.src`, `scripts/onRemove.src`, `scripts/sweeper.src`
- `pkg/opt/arcomage/include/arcocards.inc`, `include/arcoai.inc`, `match.src`
- `pkg/opt/areaspawner/include/areaspawner.inc`, `include/areaspawnergump.inc`, `areaspawnerentrytick.src`
- `pkg/opt/quests/include/queststate.inc`, `questdeath.inc`, `questfishing.inc`, `questjournal.inc`, `questnpcgump.inc`, `scripts/misc/death.src`
- `pkg/systems/crafting/include/craftmenu.inc`, `pkg/systems/playervendor/commands/player/escrow.src`, `scripts/textcmd/gm/iteminfo.src`

Notable functional changes:
- `DonationDebug`, `ArcoDebug`, `AreaSpawnerDebug`, `QP_Debug`, `CraftMenu_Debug`, `EscrowDebugMsg` and iteminfo's `Dbg` commented out together with their switch constants (`DONATION_DEBUG`, `ARCO_DEBUG`, `AREASPAWNER_DEBUG`, `QUESTPKG_DEBUG`, `CRAFTMENU_DEBUG_ON`, escrow's `DEBUG_MODE`, `DBG_ON`) and all 187 calls (271 lines in 20 files). Every switch was already 0, so nothing printed before either. `Dbg` is renamed `ItemIdDebug` inside the commented text.
- Lines that existed only for those messages went with them: the locals `age` (sweeper), `build_start` (craftmenu) and `before`/`oldgraphic`/`oldhp` (iteminfo), and 14 `if`/`else` shells whose only statement was a debug call (none had side effects; no `case` branch was left empty). `onRemove.src` now declares `unused mobile, unused container`. sweeper.src `SweepBox(box, cutoff, unused now)`: `now` only fed the commented-out `age` line (caught by the full compile below).
- To trace again: uncomment the constant, the function and its calls; a dated note sits at each function.

Expected impact:
- No player-visible effect. The calls no longer build their message strings at run time.

---

### 20. Compile-warning cleanup: unused parameters

Files involved:
- 109 script files (see the inventory). Call-site edits: `pkg/opt/alchemyplus/alchemyplus.inc`, `pkg/opt/areaspawner/areaspawnerentrytick.src`, `pkg/opt/areaspawner/include/areaspawner.inc`, `pkg/opt/versebook/Beastal_Bond.src`, `Life_Balance.src`, `pkg/opt/warriorforhire/warrior.src`, `pkg/std/bulkorders/bulkorderbook.src`, `pkg/std/cartography/cartography.src`, `pkg/std/cooking/cooking.src`, `fillpitcher.src`, `pkg/std/healing/cleanbandages.src`, `pkg/std/fishing/fishing.inc`, `fishing.src`, `fishingnet.src`, `pkg/std/inscription/inscription.src`, `pkg/std/tinkering/candlemaking.src`, `pkg/std/spells/energy_field.src`, `firefield.src`, `parafield.src`, `poisonfield.src`, `wallofstone.src`, `scripts/ai/gambler.src`, `titlemaster1.src`, `vanityvendor.src`, `scripts/control/skilladvancerequip.src`, `scripts/include/fields.inc`, `resourcemanager.inc`, `scripts/textcmd/player/reags.src`, `pagans.src`

Notable functional changes:
- A full forced build (`ecompile -A -b -f`, 2026-12-10) gave 0 errors and 274 warnings: 158 unique "local variable 'X' was not used" sites in 108 files, every one a `program`/`function` parameter.
- 121 parameters now carry the `unused` keyword (declaration lines only, bytecode unchanged): 51 middle-position program parameters, exported-function parameters and shared AI-hook parameters (`prepare_for_fight` x14, `in_combat_event_loop` x3, `spellattack`, `CloseDistance`), which cannot be removed; 60 trailing parameters of engine-called scripts (use, walk-on, textcmd `text`, console `cmd`, insert/remove hooks); and `ShowHouseSignGump` declare_text, `EraseCustomPropsandItems` who, `CustomNPCGump` vits/cprops, `ApplyBardicHeal` who (read only inside `if(DEBUG_MODE)`), `MineForOre` info, `CombatAdvancement` defender, `CraftMenu_Text` width, `HaveRestrictedModEnchantmentForClasse` item and `DressMage` gender.
- Parameters removed from the declaration and every call: `APlus_Brew` key, `ResolveAreaSpawnerBox` realm, `BondToAnimal` range, `BalanceHealth` who, `BOD_ActiveFilter`/`BOD_ActiveFilterLabel` who, `ConsumeMap` and `makemap` blank (makemap only forwarded it), `makeNewmap` blank, `near_a_fire`/`near_an_oven` character, fillpitcher `check_for_cows`/`check_for_water` character, cleanbandages `check_for_water` character, `ResolveFishCatch` deep_water (the location already encodes it; the net passed a literal 1), `CreateBulkOrderBook` blankscroll, `MakeSkullOutOfHead` kettle, `cardValue` value, both `tellinfo` who, `FixWeapon` who, `get_direction` z, `SelectMaterialCategory` df, and `store_reags`/`count_reags` who in reags.src and pagans.src.
- warrior.src: the wander counters were reset in `ProcessMasterEvents` but never read. Removed `var next_wander`/`var wanders`, both byref parameters of `WarriorMovement` and `ProcessMasterEvents`, the call arguments, and the 8 reset lines.
- Left as is on purpose: `RunFromOpponent(opponent, HALT_THRESHOLD)` in `scripts/include/townsfolk.inc`. Every includer defines `const HALT_THRESHOLD`, which shadows the parameter, so the parameter is never read; it stays as the one known warning.
- Necro `raisedead.src`/`release.src` are kept although no spells.cfg entry or spell-ID constant reaches them (bodies fully commented out); their program parameters are `unused`.

Expected impact:
- No player-visible effect. A full compile should show 0 errors and 1 warning.

---

### 21. Small fixes found by the sweep

Files involved:
- `pkg/packethooks/chathook/ChatHook.src`, `pkg/packethooks/combatBook/booki.src`, `pkg/std/cooking/fillpitcher.src`, `pkg/utils/mdgumps/include/gumpPrompt.inc`

Notable functional changes:
- `HandleChatPacket` (0xB5, the client's Chat button) now runs `Start_Script(":msg:commands/player/msg", character)`, the same call `msgalert.src` uses, and still returns 1. Before, it swallowed the packet and did nothing.
- `bookiPacket` (0xD7 sub 0x19, combat-book special-move toggle) unchanged; a comment now says it swallows the packet on purpose (no special moves on the shard).
- fillpitcher `check_for_water` falls back to `IsWater(theobj)` (`include/itemutil`, newly included; no function or constant clashes) before refusing, matching cleanbandages. Natural water land tiles now count.
- `GumpPrompt(mobile, text, movable, hue)` honours `hue` again: a non-default hue draws `GFWordWrap` + `GFTextLine` lines as `GumpPromptEx` does, the default 1153 keeps the HTML area. No current caller passes a hue.

Expected impact:
- Pressing Chat opens the private message log. Pitchers fill from lakes, rivers and the sea. Prompts look the same.

---

### 22. First Phoenix not carvable; MANA on two earth bosses (3dbc515)

Files involved:
- `config/corpses.cfg`, `config/npcdesc.cfg`

Notable functional changes:
- `corpses.cfg`: the `Corpse phoenix` entry removed. The first body keeps its corpse so it can rise, but only the Phoenix Reborn is carved, as with the Ember Phoenix.
- `npcdesc.cfg`: `ancientearthlord` gets `MANA 1d41+179`, `worldpillar` gets `MANA 1d73+323`. Both had no MANA line, so vitalInit fell back to INT x100 and logged a warning at every spawn.

Expected impact:
- The first Phoenix can no longer be carved for a second set of parts. The two bosses spawn with their designed mana and no console warning.

---

### 23. Admin panel: one .adminpanel replaces .admin and .testadminpanel

Files involved:
- New package `pkg/systems/adminpanel` (Name `adminpanel`): `pkg.cfg`, `include/adminpanel.inc` (moved from `pkg/opt/admin/include/`), `include/adminactions.inc`, `include/panelpick.inc`, `include/panelgump.inc`, `removefromguild.src`, `textcmd/coun/adminpanel.src`, `textcmd/admin/uncage.src`, `textcmd/test/adminpanelas.src`
- Retired: `pkg/opt/admin/pkg.cfg` (deleted); `pkg/systems/oldadminpanel` (Enabled 0) now holds `textcmd/admin/admin.src` (was `scripts/textcmd/admin/admin.src`) and `textcmd/test/testadminpanel.src` (was `pkg/opt/alryc/textcmd/test/`); `pkg/opt/Donator/pkg.cfg` set to Enabled 0
- Recording-layer includers switched to `:adminpanel:include/adminpanel` (19 files), e.g. `scripts/include/dotempmods.inc`, `scripts/playermanager.src`, `scripts/misc/chrdeath.src`, `scripts/misc/namechanger.src`, `scripts/items/racegate.src`, `pkg/opt/loot/antiloot.inc`, `pkg/opt/roleplaying/rperstone.src`, `pkg/opt/alryc/textcmd/test/editcharacter.src`
- `pkg/opt/Staff/include/staff.inc`, `scripts/include/constants/locations.inc`, `scripts/playermanager.src`
- Commands now sharing the panel's actions, its preselect or its logging (see the inventory): `scripts/textcmd/coun/` chattimeout, createnpc, findtotem, jail, notes, privs, release, releaseinfo, res, sayabove, thaw, unparalyze, warning; `scripts/textcmd/seer/` action, chatban, createnpc, freeze, info, kill, refresh, sayabove, tame, turn, untamable; `scripts/textcmd/gm/` changename, changesex, kick, props, setprop, shave, silence; `scripts/textcmd/admin/` akill, buzz, changecolor, changegraphic, checkspeed, concealmobs, createspawnpoint, deathgate, dyebeard, dyehair, equip, gbs, globalnoloot, hidemobs, maxcaps, restart, setallskills, setclass, setname; `scripts/textcmd/test/` accountpolicyinfo, bodpoints, householdmanager, makestaff, resetgiftcooldown, restartall; and package commands in alryc, Events, karmafame, lootlottery, omegamounts, powerhour, powerscrolls, quests, roleplaying, shrink, spawnpoint, townstones, warriorforhire, bulkorders, attributes and playervendor
- `pythonscripts/_remove_old_admin_datafiles.py` (new), `pythonscripts/_gen_command_synopses_cfg.py`, `config/command_synopses.cfg` (regenerated, 367 commands)

Notable functional changes:
- `.adminpanel` (level 1, per-button level gating): main screen = online players + Find (character name, account, Discord ID or IP; offline characters too), 20 rows a page with server-side paging. Screens: online, results, account, character, notes, history, ip, household, discord, stafflog, stafflogday, with a back stack (`nav`; screens take `byref cur` and the loop writes it back, since EScript copies structs). Character header: name, online state, account, IP, location, class, status. Tabs Moderation / Travel / Fix / Look / Account / Edit / Houses & history; buttons above the viewer's level and tabs with nothing usable are hidden, greyed only for offline/staff/grant reasons.
- Levels: account/IP columns and screens, Find by account/Discord/IP and the Houses & history tab need level 4 (`PNL_LVL_ACCOUNT`); household/Discord screens and the Staff Log need level 5 (`PNL_LVL_HOUSEHOLD`). The character screen's Notes button is open from level 1 (the title hides the account below 4). All checks go through `PnlLevel(who)`.
- Shared actions in `adminactions.inc`, used by the panel AND the old dot-commands: `AP_DoWarn`, `AP_DoMessage`, `AP_DoJail`, `AP_DoRelease`, `AP_DoFreeze`, `AP_DoUnfreeze`, `AP_DoUnparalyze`, `AP_DoCage`, `AP_DoUncage`, `AP_DoChatMute`, `AP_DoChatBan`, `AP_DoChatUnban`, `AP_DoKick`, `AP_DoKill`, `AP_DoBan`, `AP_DoUnban`, `AP_DoGoto`, `AP_DoSummon`, `AP_DoResurrect`, `AP_DoRefresh`, `AP_DoClearMods`, `AP_DoRemoveRace`, `AP_DoRPer`, `AP_DoResetPassword`, `AP_DoRename`, `AP_DoChangeSex`, `AP_DoSkinColour`, `AP_DoBodyGraphic`. Every action goes through `AP_Record` = `LogCommand` + an automatic account note (`AP_Record(..., log_only)` for private ones). Yes/No on ban, IP ban, kill, kick, jail, remove guild/race, make staff and reset password; a typed reason on ban, IP ban, jail, kick, warn, silence and chat ban. `AP_RankAllows` protects equal or higher staff from jail, freeze, cage, silence, chat mute/ban, macrotest, kick, kill, ban, IP ban, summon, mounts, remove race/guild/town, bank/vault/backpack, reset password, Discord/household edits, RPer, privs, make staff, multipliers, rename, edit character, sex, hair, class, skills, caps, karma/fame, skin and body. Staff concealed above the viewer stay hidden everywhere. Freeze/kill/summon on players still need level 4. Offline targets allowed for goto (logout spot), summon, jail, release, ban, unban, notes, reset password, rename and resurrect.
- `panelpick.inc`: the panel launches 41 existing tools with the player preselected. It stores `#AdminPanelPick` {serial, script, text, reason, expires 15 s} on the staff member; `AP_TargetOrPick` / `AP_TargetCoordsOrPick` / `AP_PanelText` / `AP_PanelReason` / `AP_FromPanel` in the launched command take it (matched to the running script's base name), and return 0 rather than a target cursor when the picked mobile is gone. Panel `Start_Script` paths into `scripts/textcmd` use `::textcmd/...`.
- History (`adminpanel.inc`): notes cap `ADMINPANEL_MAX_NOTES` 200 (other histories 100); an IP seen again moves to the end. Datafiles now live under the `adminpanel` package. Old history is not kept.
- Cage: the engine never decays immovable items, so the bars carry `AdminPanelCageOf` = player serial and the player carries `#AdminPanelCage` = bar serials. Removal via the panel's cage toggle (works offline), Unparalyze, or the new `.uncage` (level 4: target the player or a bar). Bars keep `saveonexit 0`.
- `staff.inc` `StaffLogFreeKey()` appends ` #2..` when a `[time - x,y,z]` staff-log key is already taken in the same second (it used to overwrite). Logging added to 21 tools that had none; the panel logs each screen view once and every Find query.
- Preview: `.adminpanelas [1-5]` (test level) opens the panel as that staff level sees it; `PnlPreviewStop` refuses every action, note, unban and teleport while previewing.
- Jail box: `DEFAULT_JAIL_AREA_X1/Y1/X2/Y2` (6320,1560 - 6367,1599, regions.cfg Region Jail) in `locations.inc`, used by `AP_InJailBox` and the `playermanager.src` login check. That check used the old-map box 5270-5312/1158-1192 and never matched, so a player logging in inside the jail got neither the time-left message nor the release when the sentence had run out.
- Fixes in the old dot-commands: `.chattimeout` multiplied by 60 twice (minutes became hours); `.tame`, `.untamable` and `.restart` refuse players; `.openpack` on a player opens the backpack directly instead of creating a storage box; `.sayabove` through the panel needs the staff's own `.sayabove` grant at level 1. `AP_DoChatMute` / `AP_DoChatBan` refuse staff targets.
- `.makedonator` retired with the Donator package (Enabled 0); its "Donator" prop was read by nothing. The synopsis generator now skips commands inside `Enabled 0` packages (`in_disabled_package()`).

Expected impact:
- Staff get one panel for every player action, with confirmations, reasons, rank protection and a log line plus account note for each. A jailed player who logs in is told the time left, or released if the sentence ran out while offline. Chat timeouts last the minutes given.
- **Deployment (beta):** with the server STOPPED, run `python pythonscripts/_remove_old_admin_datafiles.py` once, or POL refuses to start (datastore.txt still lists `:admin:` datafiles). Before deploying, check the beta world for Donator objtypes 0x186C (Donator Recall Stone) and 0x9910 (Donator Robe): with the Donator package disabled any such item is a fatal "Objtype not defined" at load.

---

### 24. NPC panel, NPC editor and .kill/.akill

Files involved:
- New package `pkg/systems/npcpanel`: `pkg.cfg`, `textcmd/coun/npcpanel.src`, `textcmd/test/npcpanelas.src`, `openareaspawner.src`, `include/npcinfo.inc`, `include/npcowner.inc`
- New package `pkg/systems/npceditor`: `pkg.cfg`, `textcmd/admin/npcedit.src`; `scripts/include/npceditar.inc` (new)
- Retired: `pkg/systems/oldmobedit` (Enabled 0) now holds `textcmd/admin/mobedit.src` (was `pkg/commands/commands/gm/mobedit.src`) and `textcmd/admin/newmobedit.src` (was `pkg/opt/spawnpoint/textcmd/admin/newmobedit.src`)
- `scripts/textcmd/seer/kill.src`, `scripts/textcmd/admin/akill.src`, `scripts/misc/death.src`, `pkg/opt/karmafame/karmafame.inc`, `scripts/ai/setup/modsetup.inc`, `scripts/textcmd/admin/equip.src`, `scripts/textcmd/admin/globalnoloot.src`, `pkg/opt/spawnpoint/textcmd/admin/gotomobtype.src`, `gotonearestspawnpoint.src` and the other commands hooked to the panel preselect (inventory)

Notable functional changes:
- `.npcpanel` (level 1, per-button gating, linked both ways with `.adminpanel` through "Their NPCs" / "NPC panel"): opens on a category menu: Near me (every NPC within 30 tiles), Pick an NPC, Templates (by slayer type, or search), Spawners, Find live NPCs anywhere (level 4; absorbs `.gotomobtype`'s live list), Area tools, Server-wide, Test bench. Template card: spawn groups, live count, `KilledNPCS` kill tally, loot groups, weapon, swing time, hit chance, melee line. Player-owned NPCs (pets, Omega Mounts, hirelings, summons, player vendors) need level 4 + Yes/No + a reason, and the owner's account gets a note (`NP_Record`). Confirms on Kill, Remove, Area tools, Restart all AI and Global no-loot; every action and view logged. `.npcpanelas [1-5]` previews it.
- `npcinfo.inc`: `NP_*` helpers shared with the editor; `NP_Field` / `NP_FieldInt` are the safe template reads (`CStr(GetConfigString(missing))` is the text "error{...}", never blank).
- `.npcedit` (level 4, NPCs only): two tabs (Stats etc. / Skills), staged edits applied together, the template value in grey beside every box and changed fields coloured, Reset tab and Reset whole NPC (re-rolls as if just spawned, same serial, keeps a pet's name), "Set every skill to N", Save as template (dice ranges for unchanged fields, edited values for changed ones, to `pkg/opt/spawnpoint/newnpcs.cfg`), one log line per Apply listing old -> new. Template-only fields (alignment, intrinsic weapon, cast chance, speech) shown read-only. AR edits live in CProp `EditedAR`; `npceditar.inc` `NpcApplyEditedAR` re-applies the delta to `ar_mod` at every AI start (`modsetup.inc`), tracking its share in `#EditedARApplied`.
- Kill/karma: `.kill [corpse]` and `.akill <range> [corpse] [owned] [credit]`: no corpse unless "corpse"; `.akill` skips player-owned NPCs unless "owned"; `AP_DoKill(staff, mob, leave_corpse)`. `death.src` counts `StaffChampCredit` before the guardkill early return (champion credit from `.akill credit` never worked) and re-opens `KilledNPCS` after creating it. `karmafame.inc` `NpcKillKarmaFame(npc_or_corpse, tmpl)` reads an optional CProp `KillKarmaFame` {karma, fame} (per-NPC override from the editor); `modsetup.inc` uses it.
- `.gotomobtype <template> [realm]` rewritten (realm optional = every realm); `.gotonearestspawnpoint` takes an optional template. `.globalnoloot` stores its end time and only the run that set it clears it. `.equip` refuses player-owned creatures and non-mount bodies before killing anything.

Expected impact:
- Staff tools only; no direct gameplay change. Champion credit from `.akill credit` now counts.

---

### 25. Small items

Files involved:
- `.gitignore`, `pkg/opt/alryc/textcmd/test/spawnshrines.src` (new)

Notable functional changes:
- `.gitignore`: `backups/` ignored.
- `.spawnshrines [good|tainted] [east|south] [spacing]` (test level): spawns the 8 Shrine Lords or the 8 Tainted shrines in a row from a targeted spot, for the Elementals rework.

Expected impact:
- No player-visible effect.

---

## Validation Notes

- Range: `git diff --name-status 73c83d9 284c714`, `git diff --shortstat` and `--numstat` on 2026-12-09, plus `git show --stat` per commit; the four patch-note documents are added in the patch-notes commit.
- Compiled on 2026-12-09 at the user's request: full `scripts\ecompile.exe -b`: 0 errors, 26 warnings (all older unused-variable warnings in versebook, bulkorders and similar). The changed scripts force-compiled one by one: 0 errors; their only warnings come from older include code (unused `opponent` / `msg` parameters).
- Elemental configs written by a run-once generator from the Elementals designer state (saved design v9 + page migrations); every template, gear set, loot group, spawn member, snoop pack and corpse entry cross-checked to resolve. Remaining dangling references (polar, efreeti, sphoenix and a few others) predate this patch.
- Shrine lords (section 17): not compiled or tested in game yet; the window's tile offsets and hues come from the client's art.mul/hues.mul and need an in-game look.
- Not tested in game. Open: the champion spawn level 2 golems, the titan bodies 1427/1431/1432 swing actions (await an in-game `.action` test), the missing `taintedanimation` / `golem` equip sets (older).
- Sections 18-21 (2026-12-10): one full forced compile was run at the user's request to catalogue the warnings (0 errors, 274 warnings = 158 unique unused-parameter sites); the edits were made afterwards and are not compiled or tested in game yet. Every edit asserted its match count, and no touched file has mixed line endings. Expected on the next compile: 0 errors, 1 warning (section 20). In-game checks owed: Chat button, pitcher at a river, Lesser Healing / Beastal Bond / Life Balance, cartography, an idle warrior-for-hire, `.reags`/`.pagans`, a field spell.
- Final full forced compile before the commit (2026-12-10, `scripts\ecompile.exe -A -b -f`, 1,411 scripts): 0 errors, 5 warnings. Fixed: `sweeper.src` `now` (section 19). Left by choice: `townsfolk.inc` `HALT_THRESHOLD` (4 includers, section 20). Sections 23-24: compiled and code-reviewed, not tested in game.
- Beta deployment steps (section 23): stop the server and run `pythonscripts/_remove_old_admin_datafiles.py`; check the world for objtypes 0x186C / 0x9910 first.
