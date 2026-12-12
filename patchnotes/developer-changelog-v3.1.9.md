# Developer Changelog - v3.1.9

Range: `4fa48c5`..the final 3.1.9 commit on Patch-3.1.9 (`4fa48c5` = the v3.1.8 merge). Covers `b64f189`, `14e15c2`, `a386d97` and `0e6c926` (code), `ab2e020` and the later patch-notes commits (these four documents, plus the patch-date commit `d11c1f6`). `b64f189`/`ab2e020` were merged into develop as PR #127, `14e15c2` and the first notes update as PR #128; `a386d97`, `0e6c926` and their notes go in PR #129. Sections 13-33 (paragons, the Slimes rework, the Plague Beast Lord puzzle, Mount Dye tiers, Tinkering second materials, item names, boat commands, crafting fixes, guaranteed kills, the vitals sweep, the possession include, and the Holy, Earth, Magery and Necro book reviews) are commit `1a8c65c` on top of `b993d0c`, PR'd into develop with the fifth notes commit.
Branch: Patch-3.1.9
Date: 2026-12-12

---

## Scope Summary

- Total files changed: 255 (34 added, 220 modified, 1 deleted, 0 renamed), the four patch-note documents included (`git diff --name-status 4fa48c5 1a8c65c`); `d11c1f6` also fills the dates of `patch-v3.1.6.md`-`patch-v3.1.8.md` (outside the 3.1.9 inventory). Code commits: `b64f189` 21 files (6 added, 15 modified); `14e15c2` 5 files (all modified, 2 of them new to the range: `bulkorderbook.src`, `bulkorders.cfg`); `a386d97` 6 files (all modified, 5 new to the range; `craftmenu.inc` is a comment only); `0e6c926` 6 files (all modified, 4 new to the range).
- `1a8c65c` on top of `b993d0c` (sections 13-33): 229 files (26 added, 202 modified, 1 deleted), +11,271 / -2,798 (`git show --shortstat 1a8c65c`), the four patch-note documents included as they stood before this update.
- Net textual delta of the code commits: `b64f189` +536 / -208, `14e15c2` +50 / -5, `a386d97` +366,945 / -4,603, nearly all of it the regenerated `previewart.cfg`; `0e6c926` +511 / -72 (`git diff --shortstat`). No binaries changed.
- Largest shifts:
  - `pkg/systems/crafting/previewart.cfg` (+366,826 / -4,489) - regenerated for every item graphic (1,015 -> 46,307 entries)
  - `pkg/opt/vanityshop/customitemdye.src` (+91 / -8) - Omega Dye before/after confirm gump
  - `config/npcdesc.cfg` (+259) - seven Omega Mount templates
  - `pkg/opt/omegamounts/itemdesc.cfg` (+106) - seven mount certificates
  - `pkg/std/bulkorders/commands/gm/bodbatch.src` (+173, new) - `.bodbatch` GM command
  - `pkg/items/deed/config/itemdesc.cfg` (+78 / -1) - five Tinkering deeds 0xDEED1E4-0xDEED1E8
  - `pkg/systems/crafting/include/craftingfunctions.inc` (+60 / -27) - Movable 1, naming-material parameter, debug prints off
  - `pkg/std/bulkorders/bulkorder_generation.inc` (+46 / -30) - `BOD_CreateDeedFromOrder` split out
  - `pkg/items/origami/kit/use.src` (+24 / -75) - OSI random fold replaces the broken shape gump
  - `pkg/std/bulkorders/bulkorders.cfg` (+37) - Carpentry excludes 34 crafting stations/workbenches
  - Working-tree batch:
  - `config/npcdesc.cfg` (+1,735 / -881) - 25 slime templates, 107 templates to MagicItemChance 80
  - `pkg/opt/omegamounts/mountdyes.cfg` (+622 / -622) - the three tier lists rewritten by hue range
  - `pkg/opt/plaguebeast/include/plaguepuzzle.inc` (692, new) - puzzle state, rules and gump
  - `scripts/ai/combat/npcabilities.inc` (464, new) - CProp-driven NPC abilities
  - `pkg/systems/combat/config/itemdesc.cfg` (+453 / -9) - 21 slime weapons
  - `config/nlootgroup.cfg` (+360) - loot groups 320-341
  - `pkg/std/snooping/stealme.cfg` (+334 / -20) - slime snoop packs
  - `pkg/systems/paragon/include/paragondeath.inc` (321, new), `config/paragon.cfg` (308, new), `include/paragon.inc` (299, new)
  - `pkg/std/tinkering/tinker.cfg` (+207 / -183) - Material2 fields, Ingot: / Log: categories
  - `scripts/include/starteqp.inc` (+156 / -39) - paragon loot hooks, chest item rolls, Hunting hour removed
  - `scripts/include/dotempmods.inc` (+287 / -15) - form helpers, Incognito restore, shared poison level, elemental curse amount
  - `pkg/items/banners/config/itemdesc.cfg` (+120) - Desc for 118 banners
  - `scripts/include/magicbind.inc` (96, new) - magic bindings that survive a restart
  - `scripts/include/spelldata.inc` (+91 / -9) - `HolyBoltDamages`, `MagicResistRoll`, Earthquake movement cancel, `PolymorphMobile` kind
  - `pkg/opt/necro/wraithform.src` (+65 / -20) - body lasts as long as the drain
- Non-merge commits in range:
  - `b64f189` Patch 3.1.9: movable crafted decor, Tinkering deeds, Carpentry colour rule, origami kit, BOD batch tools
  - `ab2e020` Patch 3.1.9: patch notes, launcher notes and developer changelog
  - `14e15c2` Patch 3.1.9: BOD recipe/material split on Category, Spyglass recipe name
  - the second patch-notes commit: these four documents
  - `a386d97` Patch 3.1.9: Omega Dye before/after preview, preview art for every item graphic
  - the third patch-notes commit: these four documents
  - `d11c1f6` Patch notes: date 3.1.6-3.1.9 by the day each patch was PR'd into develop
  - `0e6c926` Patch 3.1.9: seven new Omega Mount kinds, deed Desc cleanup, BOD book MaxItems
  - the fourth patch-notes commit: these four documents
  - `1a8c65c` Patch 3.1.9: paragons, slimes, Plague Beast Lord, crafting fixes, spell book reviews
  - the fifth patch-notes commit: these four documents
- Merge commits: `bfac0a6` (PR #127 into develop) and the PR #128 merge, no unique changes.

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified, `D` deleted, `R` renamed (old -> new).

| Status | File |
|---|---|
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| M | `config/itemdesc.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| M | `config/stacking.cfg` |
| A | `patchnotes/developer-changelog-v3.1.9.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.9.md` |
| M | `pkg/items/banners/config/itemdesc.cfg` |
| M | `pkg/items/containers/config/itemdesc.cfg` |
| A | `pkg/items/deed/built/largeGravestone.cfg` |
| A | `pkg/items/deed/built/ornateBrazier.cfg` |
| A | `pkg/items/deed/built/orrery.cfg` |
| A | `pkg/items/deed/built/smallGravestone.cfg` |
| A | `pkg/items/deed/built/telescope.cfg` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| M | `pkg/items/gargishFurniture/config/itemdesc.cfg` |
| M | `pkg/items/origami/kit/use.src` |
| M | `pkg/multis/boat/config/commands.cfg` |
| M | `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src` |
| M | `pkg/multis/staticHousing/config/itemdesc.cfg` |
| M | `pkg/multis/staticHousing/sign/control.src` |
| M | `pkg/multis/staticHousing/sign/destroy.src` |
| M | `pkg/opt/alryc/textcmd/test/editcharacter.src` |
| M | `pkg/opt/alryc/textcmd/test/mounttest.src` |
| A | `pkg/opt/alryc/textcmd/test/testplaguepuzzle.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/astralfights/astralincapacity.src` |
| M | `pkg/opt/earth/antidote.src` |
| M | `pkg/opt/earth/earthportal.src` |
| M | `pkg/opt/earth/gustofair.src` |
| M | `pkg/opt/earth/icestrike.src` |
| M | `pkg/opt/earth/naturestouch.src` |
| M | `pkg/opt/earth/shapeshift.src` |
| M | `pkg/opt/earth/shiftingearth.src` |
| M | `pkg/opt/holybook/angelicaura.src` |
| M | `pkg/opt/holybook/apocalypse.src` |
| M | `pkg/opt/holybook/astralstorm.src` |
| M | `pkg/opt/holybook/divinefury.src` |
| M | `pkg/opt/holybook/holybolt.src` |
| M | `pkg/opt/holybook/removecurse.src` |
| M | `pkg/opt/holybook/revive.src` |
| M | `pkg/opt/holybook/summonguardian.src` |
| M | `pkg/opt/holybook/turnundead.src` |
| M | `pkg/opt/holybook/wrathofgod.src` |
| M | `pkg/opt/karmafame/karmafame.inc` |
| M | `pkg/opt/lootlottery/itemdesc.cfg` |
| M | `pkg/opt/MagicWands/magicwands.src` |
| M | `pkg/opt/necro/animatedead.src` |
| M | `pkg/opt/necro/controlundead.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/opt/necro/decayingray.src` |
| M | `pkg/opt/necro/kill.src` |
| M | `pkg/opt/necro/liche.src` |
| M | `pkg/opt/necro/plague.src` |
| M | `pkg/opt/necro/sacrifice.src` |
| M | `pkg/opt/necro/sorcerersbane.src` |
| M | `pkg/opt/necro/spellbind.src` |
| M | `pkg/opt/necro/summonspirit.src` |
| M | `pkg/opt/necro/wraithbreath.src` |
| M | `pkg/opt/necro/wraithform.src` |
| M | `pkg/opt/necro/wyvernstrike.src` |
| M | `pkg/opt/omegacache/omegacache.inc` |
| M | `pkg/opt/omegamounts/include/omegamounts.inc` |
| M | `pkg/opt/omegamounts/itemdesc.cfg` |
| M | `pkg/opt/omegamounts/mountdyes.cfg` |
| M | `pkg/opt/omegamounts/mounttypes.cfg` |
| A | `pkg/opt/plaguebeast/config/itemdesc.cfg` |
| A | `pkg/opt/plaguebeast/include/plaguelord.inc` |
| A | `pkg/opt/plaguebeast/include/plaguepuzzle.inc` |
| A | `pkg/opt/plaguebeast/pkg.cfg` |
| A | `pkg/opt/plaguebeast/puzzle.src` |
| M | `pkg/opt/powerhour/include/powerhour.inc` |
| M | `pkg/opt/powerhour/powerhour.src` |
| M | `pkg/opt/powerhour/textcmd/admin/phadmin.src` |
| M | `pkg/opt/powerhour/textcmd/player/setph.src` |
| M | `pkg/opt/powerscrolls/itemdesc.cfg` |
| M | `pkg/opt/rituals/config/itemdesc.cfg` |
| M | `pkg/opt/shilitems/itemdesc.cfg` |
| M | `pkg/opt/shilitems/wandofid.src` |
| A | `pkg/opt/slimes/acidpool.src` |
| A | `pkg/opt/slimes/itemdesc.cfg` |
| A | `pkg/opt/slimes/pkg.cfg` |
| A | `pkg/opt/slimes/shedlife.src` |
| M | `pkg/opt/spawnpoint/checkpoint.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/summoning/checkboost.src` |
| M | `pkg/opt/summoning/polymorphing.src` |
| M | `pkg/opt/summoning/processtempmod.src` |
| M | `pkg/opt/summoning/summoning.src` |
| M | `pkg/opt/townstones/playertowns.cfg` |
| M | `pkg/opt/townstones/textcmd/admin/createtownstone.src` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/vanityshop/customitemdye.src` |
| M | `pkg/opt/versebook/ai_beastal_bond.src` |
| M | `pkg/opt/versebook/Spirit_Flock.src` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/packethooks/megacliloc/toolTips.src` |
| M | `pkg/packethooks/packethook/packethook.src` |
| M | `pkg/packethooks/SingleClick/singleClick.src` |
| M | `pkg/std/alchemy/itemdesc.cfg` |
| M | `pkg/std/blacksmithy/blacksmithy.cfg` |
| M | `pkg/std/bowcraft/bowcraft.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorder_generation.inc` |
| M | `pkg/std/bulkorders/bulkorderbook.src` |
| M | `pkg/std/bulkorders/bulkorders.cfg` |
| A | `pkg/std/bulkorders/commands/gm/bodbatch.src` |
| M | `pkg/std/bulkorders/commands/gm/forcegivebod.src` |
| M | `pkg/std/bulkorders/itemdesc.cfg` |
| M | `pkg/std/carpentry/carpentry.cfg` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/carpentry/itemdesc.cfg` |
| M | `pkg/std/cooking/itemdesc.cfg` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/archcure.src` |
| M | `pkg/std/spells/blade_spirit.src` |
| M | `pkg/std/spells/clumsy.src` |
| M | `pkg/std/spells/curse.src` |
| M | `pkg/std/spells/dispel.src` |
| M | `pkg/std/spells/earthquake.src` |
| M | `pkg/std/spells/energy_field.src` |
| M | `pkg/std/spells/feeblemind.src` |
| M | `pkg/std/spells/gheal.src` |
| M | `pkg/std/spells/heal.src` |
| M | `pkg/std/spells/incognito.src` |
| M | `pkg/std/spells/magiclock.src` |
| M | `pkg/std/spells/masscurse.src` |
| M | `pkg/std/spells/massdispel.src` |
| M | `pkg/std/spells/poison.src` |
| M | `pkg/std/spells/polymorph.src` |
| M | `pkg/std/spells/resurrect.src` |
| M | `pkg/std/spells/scroll.src` |
| M | `pkg/std/spells/summon_air.src` |
| M | `pkg/std/spells/summon_creature.src` |
| M | `pkg/std/spells/summon_daemon.src` |
| M | `pkg/std/spells/summon_earth.src` |
| M | `pkg/std/spells/summon_fire.src` |
| M | `pkg/std/spells/summon_water.src` |
| M | `pkg/std/spells/telekinesis.src` |
| M | `pkg/std/spells/vortex.src` |
| M | `pkg/std/spells/weaken.src` |
| M | `pkg/std/tailoring/scissors.src` |
| M | `pkg/std/tailoring/tailoring.cfg` |
| M | `pkg/std/taming/taming.src` |
| M | `pkg/std/taunt/taunt.src` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/tinkering/tinker.cfg` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/training/itemdesc.cfg` |
| M | `pkg/std/veterinary/vet.src` |
| M | `pkg/systems/adminpanel/include/adminactions.inc` |
| A | `pkg/systems/combat/acidtouchhit.src` |
| M | `pkg/systems/combat/blindingonhit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| A | `pkg/systems/combat/engulfhit.src` |
| M | `pkg/systems/combat/guardhitscript.src` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/systems/crafting/materialfamilies.cfg` |
| M | `pkg/systems/crafting/previewart.cfg` |
| M | `pkg/systems/oldmobedit/textcmd/admin/mobedit.src` |
| A | `pkg/systems/paragon/config/itemdesc.cfg` |
| A | `pkg/systems/paragon/config/paragon.cfg` |
| A | `pkg/systems/paragon/include/paragon.inc` |
| A | `pkg/systems/paragon/include/paragoncfg.inc` |
| A | `pkg/systems/paragon/include/paragondeath.inc` |
| A | `pkg/systems/paragon/include/paragonspawn.inc` |
| A | `pkg/systems/paragon/makeparagon.src` |
| A | `pkg/systems/paragon/pkg.cfg` |
| A | `pkg/systems/paragon/textcmd/gm/paragon.src` |
| M | `pythonscripts/_gen_craft_preview_art_cfg.py` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/bardkillpcs.src` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/firecombatevent.inc` |
| A | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/ai/combat/poisoncombatevent.inc` |
| M | `scripts/ai/combat/slimecombatevent.inc` |
| M | `scripts/ai/combat/spidercombatevent.inc` |
| M | `scripts/ai/daves_healer.src` |
| M | `scripts/ai/formationkillpcs.src` |
| M | `scripts/ai/formationleader.src` |
| M | `scripts/ai/listener.src` |
| M | `scripts/ai/main/animalsetup.inc` |
| M | `scripts/ai/main/barracoon.inc` |
| M | `scripts/ai/main/chaoskillpcsloop.inc` |
| M | `scripts/ai/main/dumbkillpcsloop.inc` |
| M | `scripts/ai/main/killpcsloop.inc` |
| M | `scripts/ai/main/mainloop.inc` |
| M | `scripts/ai/main/mainloopimmobile.inc` |
| M | `scripts/ai/main/mainloopkillany.inc` |
| M | `scripts/ai/main/mainloopraider.inc` |
| M | `scripts/ai/main/mainloopslime.inc` |
| M | `scripts/ai/main/mainloopwolf.inc` |
| M | `scripts/ai/main/meanloop.inc` |
| M | `scripts/ai/main/setup.inc` |
| M | `scripts/ai/main/vortexloopkill.inc` |
| M | `scripts/ai/newbiemultikillpcs.src` |
| M | `scripts/ai/quagkillpcs.src` |
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/ai/titlemaster1.src` |
| M | `scripts/ai/triwolf.src` |
| M | `scripts/control/paracontrol.src` |
| M | `scripts/control/skilladvancerunequip.src` |
| A | `scripts/include/acidwear.inc` |
| A | `scripts/include/article.inc` |
| M | `scripts/include/chaoseffects.inc` |
| M | `scripts/include/combatlog.inc` |
| M | `scripts/include/constants/locations.inc` |
| M | `scripts/include/constants/npctemplates.inc` |
| M | `scripts/include/constants/propids.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dotempmods.inc` |
| A | `scripts/include/magicbind.inc` |
| M | `scripts/include/managers.inc` |
| M | `scripts/include/npccast.inc` |
| M | `scripts/include/npccastspells.inc` |
| M | `scripts/include/npcrollprops.inc` |
| A | `scripts/include/paragonread.inc` |
| D | `scripts/include/possess.inc` |
| M | `scripts/include/spawnpoint.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/include/traveldebug.inc` |
| M | `scripts/items/bladed.src` |
| M | `scripts/items/walkon_parafield.src` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/logoff.src` |
| M | `scripts/misc/logon.src` |
| M | `scripts/misc/rise.src` |
| M | `scripts/textcmd/admin/akill.src` |
| M | `scripts/textcmd/coun/createnpc.src` |
| M | `scripts/textcmd/seer/createnpc.src` |
| M | `scripts/textcmd/seer/info.src` |

---

## Detailed Changes By Theme

### 1. Crafted items are always movable

Files involved:
- `pkg/systems/crafting/include/craftingfunctions.inc`
- `pkg/items/gargishFurniture/config/itemdesc.cfg`

Notable functional changes:
- Root cause: 36 non-deed recipes (Tinkering, Carpentry, Blacksmithy) make graphics whose `config/tiles.cfg` entry has no `Movable 1` (impassable art), and none of their itemdesc entries set `Movable`. The engine's `ItemDesc::default_movable()` therefore made them unmovable. The create paths (`CreateItemInBackpack(character, product_desc)`) never overrode it; the only `movable := 1` lines were in old side paths (`carpentry.src` parts assembly, `TryToMakeComplex`).
- Knock-on: the 19 rotate-script pieces could not rotate either, because `useItem_check(ITEM_WILD)` refuses unmovable items ("That item is not movable.").
- `ApplyMaterialProperties` now sets `product_desc.Movable := 1`. The engine copies a descriptor's `Movable` into the item (`CreateItemDescriptor` -> `ItemDesc::create` reads `MOVABLE`), and because it differs from the itemdesc default it is saved. This covers every caller: Carpentry, Tinkering, Blacksmithy and Tailoring non-deed items. Deed items (`ApplyMaterialPropertiesDeed`) are unchanged.
- Existing copies are not touched (user's pick: no itemdesc `Movable 1`, no sweep), so house lockdowns stay locked.
- Ter-Mur floor mirror (`0x403A` / `0x4046`, rotate pair) gets `Weight 20`; it had no itemdesc weight and inherited tiledata 255.

Expected impact:
- Newly crafted sword displays, futons, lacquered screen, floor mirror, music stands, decorative armor, bonsai trees, Tokuno urns and tower lantern can be picked up, and the rotate pieces turn again.

### 2. Five Tinkering decorations become deeds

Files involved:
- `pkg/items/deed/config/itemdesc.cfg`
- `pkg/items/deed/built/smallGravestone.cfg`, `largeGravestone.cfg`, `ornateBrazier.cfg`, `orrery.cfg`, `telescope.cfg` (new)
- `pkg/std/tinkering/tinker.cfg`

Notable functional changes:
- New deeds under a "Tinkering decorations" heading: `0xDEED1E4` SmallGravestoneDeed, `0xDEED1E5` LargeGravestoneDeed, `0xDEED1E6` OrnateBrazierDeed, `0xDEED1E7` OrreryDeed, `0xDEED1E8` TelescopeDeed (all `:deed:deed/use`, `RetainColor 1`, VendorBuysFor taken from the original items). Header comment: next free ID is now `0xDEED1E9`.
- Build cfgs: single-piece `Build 1` for 0x0ED7, 0x0EDB, 0x0E31, 0xA17B; the telescope has `1075386` South (0xA12C) and `1075387` East (0xA12D).
- `tinker.cfg`: `MakeDeed` added to `Tinkeritem 0x0ED7`, `0x0EDB`, `0x0e31`, `0xA17B`, `0xA12C`; the brazier recipe `Name` is now `Ornate Brazier` (matches the item's desc).
- No rotate-script item was deeded (deed workflow rule 0). Orrery (graphic toggle) and telescope (gump) use scripts don't check movable, so they work when placed.

Expected impact:
- Players place these five pieces from deeds inside their house; the telescope gets a facing choice it never had.

### 3. Carpentry name/colour rule

Files involved:
- `pkg/std/carpentry/carpentry.src`
- `pkg/systems/crafting/include/craftingfunctions.inc`
- `pkg/systems/crafting/include/craftmenu.inc`

Notable functional changes:
- Bug: `ApplyMaterialProperties(Deed)` named the item after the log (primary resource), then `carpentry.src` repainted `theitem` with the second resource's colour (`result_color` block), so Jade log + Icerock ingot gave "Jade Oven" in icerock.
- New optional last parameter `name_material := 0` on `ApplyMaterialProperties` and `ApplyMaterialPropertiesDeed`. When set, the material name (`Desc`, `Material`, `deedname`) and the colour come from it (looked up in `blacksmithy.cfg` for ingots, `carpentry.cfg` for logs) via the new `GetNamingMaterialDesc()`; quality still comes from `material`. Other callers are unchanged.
- `TryToCreateItem` (carpentry.src) computes `name_res` once: the second resource only when it `IsIngot`, is not `UOBJ_IRON_INGOT`, and the log's carpentry.cfg `Name` is blank (the plain log 0x1BDD). All four Apply calls pass it, and the post-create `result_color` block is removed. Cloth, bone and log second materials never name or colour (user's pick: cloth recipes always take the log colour).
- `CraftMenu_PreviewMaterialHue` (Carpentry case) mirrors the rule, so the preview matches the result.
- Debug `Print()` calls in `ApplyMaterialProperties` (about 8 per non-deed craft) and the "Deed Name after exceptional" print in `ApplyMaterialPropertiesDeed` are commented out.

Expected impact:
- Log + ingot furniture is named and coloured by the same resource. Log + cloth furniture takes the log colour (plain logs: uncoloured). Deeds made before the patch keep their colour.

### 4. Origami kit: OSI random fold

Files involved:
- `pkg/items/origami/kit/use.src`

Notable functional changes:
- Bug from the 2026-08-29 POLMD port: `entry := "0x" + Hex(entry)` built `"0x0x2838"`. `GFAddButton` does `CInt()` on it (0), so it fell back to sequential `gump.data_id` values, `GFTilePic` drew tile 0, and the chosen button value was passed straight to `CreateItemInBackpack`. Players got raw tiles such as ankh pieces 0x2-0x5 and wooden wall 0xB. The script also trusted the client's button value as the objtype to create.
- Rewritten to ServUO `OrigamiPaper`: no gump; random of butterfly, swan, frog, shape, songbird, fish (0x2838-0x283D); dragon (0x4B1C/0x4B1D) and bunny (0x4B1E/0x4B1F) are added to the pool when `#proof` >= 5 ("tipsy", `pkg/std/cooking/drink.src`), standing in for OSI's BAC >= 7. Kit destroyed before the shape is created; `use os` added.
- `pkg/items/origami/config/origami.cfg` is now unused (left in place). Existing junk tiles are left (user's pick).

Expected impact:
- The kit always gives a real origami shape.

### 5. Bulk orders: deed recipes for every craft, shared deed builder, batch tool

Files involved:
- `pkg/std/bulkorders/bulkorder.inc`, `bulkorder_generation.inc`
- `pkg/std/bulkorders/commands/gm/forcegivebod.src`, `bodbatch.src` (new)
- `config/command_synopses.cfg`

Notable functional changes:
- `BOD_ExpectedFillObjtype` maps a recipe's `MakeDeed` for every craft, not only Carpentry, so Tinkering (22, the five new ones included) and Tailoring (9) deed recipes, such as the gravestone deeds in `Tinkering_DisplaySet`, can fill orders.
- `BOD_CreateDeedFromOrder(container, order)` split out of `BOD_IssueDeed`; NPC issuing, `.forcegivebod` and `.bodbatch` build deeds through it. `BOD_GenerateSmall(skillid, pool := 0)` takes a prebuilt pool.
- `.forcegivebod <craft> [large]` can give a Large deed and logs the size.
- New `.bodbatch <craft|all> <count 1-500> [small|large|mix]` (GM): fills a targeted bag, bulk order book or player backpack; mix uses `BOD_LARGE_SHARE_PCT`; a book's own 500-deed limit stops the batch early. Synopsis regenerated.

Expected impact:
- Players can fill Tinkering/Tailoring orders for deeded items; the staff tools have no gameplay effect.

### 6. Small items

Files involved:
- `config/npcdesc.cfg`, `regions/regions.cfg`, `pkg/opt/townstones/playertowns.cfg`, `pkg/opt/townstones/textcmd/admin/createtownstone.src`

Notable functional changes:
- Tainted shrine templates (`evilwatershrine`, `evilshadowshrine`, `evilfireshrine`, `evilairshrine`, `evilearthshrine`, `evilpoisonshrine`, `evilstygianshrine`, `evilholyshrine`): `Color`/`TrueColor` 2243 (were 2158; earth 1078).
- Region `Zento` renamed `Zento City` (Name, enter/leave text); `playertowns.cfg` town_001 `RegionName` follows. Townsfolk re-read `TownHomeRegion` in `InitTownBounds` on AI start, and `areas.cfg` keys on `id=zento`, so neither needs a change.
- `.createtownstone` empty-list message says "Type City" instead of the old `City=1` field.

Expected impact:
- New Tainted Shrine colour; the town shows as Zento City.

### 7. Bulk orders: recipe/material split on Category (Small pools were empty)

Files involved:
- `pkg/std/bulkorders/bulkorder_generation.inc`, `bulkorder.inc`, `bulkorderbook.src`, `bulkorders.cfg`

Notable functional changes:
- Root cause: the crafting-menu update `c3026a7` (2026-08-30) removed every `Type` field from `blacksmithy.cfg` (98), `tailoring.cfg` (234), `carpentry.cfg` (368) and `tinker.cfg` (251) and grouped recipes by `Category` instead. The BOD code still used `Type` to tell recipes from materials in 4 places, so:
  - `BOD_ItemPool` (Blacksmithy/Carpentry/Tailoring/Tinkering branch) returned an empty pool: `BOD_GenerateSmall` always failed, NPCs answered "I don't have any work for you right now" below 100 skill and only Large orders (the 30% `BOD_LARGE_SHARE_PCT` roll) came out at 100+. Found through `.bodbatch Blacksmithy 100 small` creating nothing.
  - `BOD_PickMaterial` (Large material roll), `BOD_MaterialChoices` (Small material picker) and the book's filter material list (`bulkorderbook.src`) counted every recipe as a material. With weight `BOD_MaterialWeight(0)` (the top weight), most Large Blacksmithy deeds rolled a recipe objtype as their material and cannot be filled.
- `BOD_ItemPool`: recipe = `GetConfigString(elem, "Category")` set and not `"Smelting"` (blacksmithy.cfg's 34 smelt entries are keyed by ore objtype).
- The three material lists: `!Category` and `Difficulty` set. In all four cfgs every recipe block has `Category` and every material block has `Difficulty`, with no overlap; requiring `Difficulty` also drops `carpentry.cfg` `0x0E77` (Barrel, recipe fields commented out), which the old `!Type` test counted as a material.
- Pool check against the last `Type` revision (`c3026a7^`): Tailoring and Tinkering identical; Blacksmithy +34 (the Smelting entries, filtered); Carpentry +34 crafting stations/workbenches from the 2026-09-12 rollout, -2 recipes since removed (0x0FAE, 0x154D). The 34 stations get `ExcludeItem` lines in the Carpentry block (none is in `bulkorder_templates.cfg`), matching the Forge Complex exclusion.
- Resulting pools: Blacksmithy 77 items / 34 materials, Carpentry 251, Tailoring 75, Tinkering 131.

Expected impact:
- Craft NPCs issue Small orders again for these four crafts; Large orders roll real materials. Large deeds issued before the fix may name a recipe as material and should be discarded (the 82 test deeds from `.bodbatch` included).

### 8. Tinkering: Glass "Telescope" recipe renamed Spyglass

Files involved:
- `pkg/std/tinkering/tinker.cfg`

Notable functional changes:
- `Tinkeritem 0x14F5` (Glass: Miscellaneous) makes the `pkg/opt/moons` Spyglass (`Item 0x14f5`, Script `spyglass`) but was named "Telescope", next to the real telescope recipe `0xA12C` (Metal: Miscellaneous, `MakeDeed 0xDEED1E8`). Its `Name` is now `Spyglass`. Both stay in the Tinkering `ExcludeItem` list.

Expected impact:
- The Tinkering menu shows one Telescope (the deed) and one Spyglass.

### 9. Omega Dye: before/after preview, charge count; preview art for every item graphic

Files involved:
- `pkg/opt/vanityshop/customitemdye.src`
- `pythonscripts/_gen_craft_preview_art_cfg.py`
- `pkg/systems/crafting/previewart.cfg` (regenerated)
- `pkg/systems/crafting/include/craftmenu.inc` (comment only)
- `.claude/skills/escript-gotchas/SKILL.md`, `.claude/subagent-briefing.md` (regen rule)

Notable functional changes:
- `customitemdye.src` no longer calls the shared `:mdgumps:yesNo` (about 247 users, untouched). New `DyeConfirmGump(who, item, old_color, new_color)` keeps the old look (mdgumps `Defaults` BackGround/ForeGround, 4005/4007 buttons, return values 0xA1/0xA2) at 400x300: prompt, `item.desc`, two 130x130 boxes (resize gump 9350) with arrow 5601 between, "Now: hue N" / "After: hue N" labels. Right-click close counts as No.
- `DyeDrawPreview` draws `item.graphic` with `GFTilePic` at each hue. Tile pictures take item hues as-is, so no gump-hue off-by-one shift. The art is centred on its visible pixels with `:crafting:previewart` bounds, the same maths as `CraftMenu_GetPreviewArt`; a graphic with no entry sits at box +15/+10. Art larger than the box is not clipped.
- The target item is now `ReserveItem`'d before the gump (the script already called `Releaseitem(item)` on every path but never reserved it), and on Yes it re-checks `item` and `item.container == who.backpack`; failing that it refuses without dyeing or charging.
- Charge handling: the old Yes branch quoted `charges` before decrementing ("still 1 charges left" on the last one) and left the dye at 0, so the next double-click destroyed it through the `charges < 1` guard. Its `else` (last charge) branch was unreachable. Now it decrements first, saves and reports the remaining count when > 0, and otherwise says "the last of the Omega Dye's power" and destroys it at once. Dyes per Omega Dye are unchanged (default `cprop charges i3` = 3). The effect hue is read into `dye_hue` before a possible `DestroyItem`; it used to read `omegadye.color` off the destroyed item.
- `_gen_craft_preview_art_cfg.py` drops the recipe scan (`RECIPE_CFGS`, `read_cfg_blocks`, `itemdesc_graphics`, `recipe_graphics`) and measures every item graphic 0x0000-0xFFFF present in the client's `artLegacyMUL.uop` (art currently ends at 0xD263). 46,307 entries written, 230 blank/unreadable art entries skipped. The cfg format is unchanged, so `CraftMenu_GetPreviewArt` needs no change. The old 1,015 entries are all present with identical bounds. A regen is now needed only when the client art changes, not per recipe; the skill and briefing docs say so.

Expected impact:
- Omega Dye users see the item in its current and new colour before confirming, the charge messages are right, and an item moved out of the backpack mid-confirm is not dyed. Every item, not only crafted ones, is centred in its preview box.
- `previewart.cfg` is now ~2.4 MB / 46k elements. The engine loads it once on the first `ReadConfigFile` (first crafting detail gump or Omega Dye use after boot) and caches it, so expect a one-off load there.

### 10. Omega Mounts: seven new kinds

Files involved:
- `pkg/opt/omegamounts/itemdesc.cfg`, `pkg/opt/omegamounts/mounttypes.cfg`
- `config/npcdesc.cfg`
- `scripts/ai/tamed.src` (comments only)

Notable functional changes:
- Certificates `0x4000C7`-`0x4000CD` (tiger, tarantula, windrunner, frostmite, serpentinedragon, saintbernard, clydesdale): `:omegamounts:certificate` / `certcreate`, `CProp MountKind`, `VanityCost 35`, `VanityCategory Mounts`.
- `MountType` entries (MountTile / Icon): tiger 0x3EC7 / 0x9844 (Tiger Statue), tarantula 0x3ECA / 0x25C6 (Giant Spider figure), windrunner 0x3ECC / 0x25D1 (Gray Wolf figure, stand-in), frostmite 0x3EDA / 0x276F (Rune Beetle, stand-in), serpentinedragon 0x3ECE / 0x2634 (Dragon), saintbernard 0x3ED7 / 0x2588 (Dog Hound), clydesdale 0x3EDE / 0x259A (dark brown horse).
- `NpcTemplate omegamount<kind>` on bodies 0x4E6, 0x579, 0x582, 0x590, 0x59A, 0x60D, 0x673, with the shared Omega Mount stat block (STR/HITS 910, INT/MANA 35, DEX/STAM 90, Karma/Fame 4250, `barker`, `CProp OmegaMount i1`); the fighting skill matches each body's natural weapon.
- `tamed.src`: the 0x0590 (Frost Mite) and 0x059A (Serpentine Dragon) rideable-mapping comments no longer say there is no npcdesc template; mappings unchanged.

Expected impact:
- Seven new vanity mounts at 35 Omega Tokens each, used through the Omega Mount Whistle.

### 11. Deed Desc values no longer contain "deed"

Files involved:
- `pkg/items/deed/config/itemdesc.cfg`

Notable functional changes:
- For a crafted deed (recipe `MakeDeed`) the itemdesc `Desc` is the placed piece's name: `ApplyMaterialPropertiesDeed` saves it as the `BaseName` CProp and `deed/use.src` names the placed parts from it. 70 entries (display cases, fireplaces, fountains, beds, tables, clocks, benches, thrones, shadow/obsidian decor, statues, bronze figures, training dummy and others) had "deed" in `Desc` ("fountain deed", "deed to a replica of Lord British's throne"); it is removed. The deed itself is named from the recipe `Name`.
- Header comment documents the rule.

Expected impact:
- Pieces placed from deeds crafted after the patch are named without "deed". Older deeds carry the old `BaseName` and still place a piece named "... deed".

### 12. Bulk order book holds 500 deeds

Files involved:
- `pkg/std/bulkorders/itemdesc.cfg`

Notable functional changes:
- `Container 0x2259` (bulk order book) had no `MaxItems`, so the engine applied `servspecopt.cfg` `DefaultContainerMaxItems=255`, below the book's own 500-deed limit. `MaxItems 500` added.

Expected impact:
- A bulk order book accepts deeds up to 500 instead of refusing at 255.

### 13. Paragon system: package, layers and the spawn roll

Files involved:
- `pkg/systems/paragon/pkg.cfg`, `config/paragon.cfg`, `config/itemdesc.cfg` (new)
- `pkg/systems/paragon/include/paragoncfg.inc`, `paragonspawn.inc`, `paragon.inc`, `paragondeath.inc` (new)
- `pkg/systems/paragon/makeparagon.src`, `pkg/systems/paragon/textcmd/gm/paragon.src` (new)
- `scripts/include/paragonread.inc` (new)
- `pkg/opt/spawnpoint/checkpoint.src`, `pkg/opt/areaspawner/include/areaspawner.inc`
- `scripts/textcmd/coun/createnpc.src`, `scripts/textcmd/seer/createnpc.src`, `scripts/misc/rise.src`
- `pkg/packethooks/megacliloc/mobiledata.src`, `scripts/include/combatlog.inc`, `config/command_synopses.cfg`

Notable functional changes:
- New package `pkg/systems/paragon`. Every number is in `config/paragon.cfg` (`Settings General`, `Settings Ranks`, `Layer 1`-`3`, `Rewards <layer>_<rank>`), read through `ReadConfigFile` on each use, so `.paragon reload` (`UnloadConfigFile`) applies an edit without a recompile. A live paragon keeps what it rolled.
- Roll: `ParagonSpawnRoll(critter)` (`paragonspawn.inc`) is called by `checkpoint.src` (NPC and Group spawns, not custom or quest points) and by `TryPlaceAreaSpawnerCritter`, once the NPC stands at its spot and just before `RestartScript`. Chance = `SpawnChance` 5.0% x the facet's `RealmRate` (all 1.0) x `PowerHourRate` 3.0 while gprop `PHP` is set; `ParagonPickLayer` picks by `Weight` 50 / 30 / 20 (2.5% / 1.5% / 1% of eligible spawns).
- `ParagonEligible`: never with CProp `Champion`, `iChampSpawn`, `NoParagon`, `summoned`, `master`, `customnpc`, `WarriorForHire`, `OmegaMountOwner`, `PeaceKeeper`, `QuestId` or `guardkill`, a `.master`, template `Privs invul`, `alignment good`, a `MagicItemLevel` below `MinLootLevel` (1), no `lootgroup`, an `ExcludeScript` (barker, clocks) or `ExcludeTemplate` match, or script `tamed`.
- `:paragon:makeparagon` { npc, layer, source }: waits `LookDelayMs` (1.5 s, then up to 10 s more until the NPC has a backpack and a real name), because the AI's first setup picks the random name, spawn colour and weapon and would overwrite the layer's hue and tag. It then re-checks that the NPC is alive and not owned, calls `MakeParagon`, restarts the AI (which reads flee point, cast cap, notice range and regeneration at start) and sends the Gold spawn hint within `HintRange` 24.
- `MakeParagon(npc, layer)` (`paragon.inc`): STR / DEX / INT and every skill raised as base values (temporary mods are not saved); max HP through `SetNpcVitalOverride` (`HpMult` 2 / 3 / 5, `BossHpMult` 1.2 / 1.4 / 1.6 for CProp `LesserBoss` / `Boss` / `SuperBoss`, capped at 100,000); `HITSREGEN` override x1.2 / x1.4 / x1.6; instance bard CProps `provoke` / `peacemake` / `entice` +5 / +10 / +15, capped at 150; `run_speed` x1.2; CProp `untamable`; hue and `truecolor`, plus CProp `color` when the template rolled a spawn colour (death.src paints the corpse from it); name suffix " (<Layer> Paragon)"; and the struct CProp `Paragon` (layer, tag, rank, dmg, spelldmg, dmgtotal, basehp, hpmult, kf, chance, bump, bumpmax, coins, chestx, casts, songs, aggro, poison, announce, hue, chesthue, npcname, ready), which is copied to the corpse.
- Damage trim: `DamageTotal` (1.15 / 1.3 / 1.5) is the total damage-a-second target. The skill and DEX boosts already raise hit chance and swing speed, so each paragon's own multiplier is target x (factor before / factor after), with factor = hit chance (skill / 214.29, clamped 0.1-1) x (DEX + 100) x the Tactics term x the StatDamage terms. Spells use 54 + Magery / 5 and the INT StatDamage term.
- `scripts/include/paragonread.inc`: the readers every script outside the package uses (`ParagonInfo`, `ParagonLayer`, `ParagonDamageMultiplier`, `ParagonKarmaFameMultiplier`, `ParagonFleePoint`, `ParagonCasts`, `ParagonSongs`, `ParagonAggroRange`, `ParagonPoisonBonus`, `ParagonBreathHp`, `ParagonDamageTotal`, `ParagonPoisonHp`).
- `rise.src`: the body a paragon's corpse rises into gets the same layer through `makeparagon` (source "rise"), unless `RiseLeavesLoot`.
- Staff: `.paragon copper|silver|gold` on a targeted NPC, `.paragon info`, `.paragon reload` (GM); `.createnpc <template> [copper|silver|gold]` in the coun and seer copies. Synopses regenerated.
- Tooltip (`mobiledata.src`): a layer line in the metal's colour; no taming line on an `untamable` NPC; provoke shows the NPC's own override; a rolled `tamableAt` is shown. `.combatlog`: `CLogParagon` on the NPC line and a `LOOT` line for the corpse and chest.

Expected impact:
- About 5% of eligible spawner-made NPCs come up as Copper, Silver or Gold paragons. Staff can make one by hand.

### 14. Paragon combat and AI hooks

Files involved:
- `scripts/include/damages.inc`, `pkg/systems/combat/include/hitscriptinc.inc`, `scripts/include/spelldata.inc`
- `pkg/opt/karmafame/karmafame.inc`
- `scripts/ai/setup/setup.inc`, `spellsetup.inc`, `killpcssetup.inc`, `archersetup.inc`, `scripts/ai/main/setup.inc`, `animalsetup.inc`, `scripts/ai/bardkillpcs.src`
- `scripts/ai/main/killpcsloop.inc`, `chaoskillpcsloop.inc`, `dumbkillpcsloop.inc`, `mainloop.inc`, `mainloopkillany.inc`, `meanloop.inc`, `mainloopslime.inc`, `vortexloopkill.inc`, `mainloopwolf.inc`, `mainloopimmobile.inc`, `mainloopraider.inc`
- `scripts/include/dotempmods.inc`, `scripts/ai/combat/poisoncombatevent.inc`, `spidercombatevent.inc`, `firecombatevent.inc`
- `pkg/std/taunt/taunt.src`

Notable functional changes:
- `ParagonDamageMultiplier` sits beside the NPC stat-damage multiplier: `damages.inc`, three sites in `hitscriptinc.inc`, and `CalcSpellDamage` in `spelldata.inc`.
- `karmafame.inc`: `ParagonKillKarmaFame` wraps both returns of `NpcKillKarmaFame` (x1.2 / x1.4 / x1.6).
- The six AI setup includes: `flee_point := ParagonFleePoint(me, flee_point)` (a paragon never flees) and `num_casts := ParagonCasts(me, num_casts)` (+2 / +4 / +6, only where the template has a cap); `bardkillpcs.src` uses `ParagonSongs` (+1 / +2 / +3).
- The eleven loop includes: `HALT_THRESHOLD` -> `ParagonAggroRange(me, HALT_THRESHOLD)` (+2 / +3 / +4 tiles).
- `SetPoison` (`dotempmods.inc`) adds `ParagonPoisonBonus` of the caster or credited NPC. `poisoncombatevent.inc` and `spidercombatevent.inc` size their poison from the pre-paragon HP plus the bonus, and `firecombatevent.inc` sizes breath from `ParagonBreathHp`, so breath does not scale with the paragon's multiplied HP.
- `taunt.src`: Entice reads an instance `entice` difficulty, as provoke and peacemake already did.

Expected impact:
- Paragons hit harder in total by exactly the layer's factor, notice players from further away, never flee, cast and sing more, and poison one level stronger. Normal NPCs are unchanged (one cached CProp read per call).

### 15. Paragon loot, chest and kill titles

Files involved:
- `scripts/include/starteqp.inc`, `scripts/misc/death.src`
- `pkg/systems/paragon/include/paragondeath.inc`, `paragoncfg.inc`, `pkg/systems/paragon/config/itemdesc.cfg`, `config/paragon.cfg`
- `scripts/ai/titlemaster1.src`

Notable functional changes:
- `starteqp.inc`: globals `paragon_bump`, `paragon_bumpmax`, `paragon_coins`. The corpse path of `MakeLoot` adds the layer's `ChanceBoost` (7 / 14 / 20) to the rolled `Magicitemchance`, capped at 100; `CreateFromItemString` bumps `LevelBump` % of items one tier (0 / 10 / 30, never from tier `BumpMaxLevel` 9 up); `CreateFromStackString` multiplies coin stacks (`CoinMult` 1.5 / 2 / 3).
- New `MakeParagonChestItems(chest, rolls, chance, level, bump, bumpmax)`: rolls = ceil(tier x `ChestRolls` 0.3333 / 0.5 / 1.0); each roll is the corpse's own roll with fall-through (+15 chance and -1 tier per miss); a roll that never lands makes nothing, so the chest holds no plain items. `ParagonChestBaseItem()` picks from NormalWeapons 30 / NormalArmor 30 / Jewelry 25 / Clothes 15 and only returns entries `MagicAllowedandType` accepts (12 of the 66 NormalWeapons are not enchantable).
- `death.src`: `ParagonCorpseDeath(corpse, paragon_chest_ok)` after the loot block. `paragon_chest_ok` is 0 for an NPC's own `noloot` (unless `RiseLootTransfer`) and in a safe zone. A Loot Lottery bag (`LottoLootBag`) is rolled without the paragon boosts; left as is by the user's pick.
- `paragondeath.inc`: `ParagonMakeChest` (Container `0x4000CE` paragonchest, graphic 0xE40, `MaxItems 125`, no use script so it opens inside a corpse; layer hue and name), `ParagonRewardLines` (`Rewards <layer>_all` plus `_low` / `_high` / `_lesser` / `_boss` / `_super`; `HighTier` 5 splits low from high), `ParagonKiller` (the killing blow; a pet's kill goes to its master; staff kills are not counted), `ParagonCountKill`, `ParagonGrantTitle` and the Gold world message.
- Reward lines (Copper / Silver / Gold): low = `mountdye` 100 + 5 / 10 / 15, `vanitytoken` 0.5 / 1 / 3; high = `mountdyerare` 100, `mountdye` 50, `TranscendScroll` 10, `vanitytoken` 1 / 3+1 / 10+2; lesser = `vanitytoken` 5 / 15 / 40, `mountdyerare` 10 / 20 / 40, `mountdyelegendary` 5 / 10 / 20, `TranscendScroll` 5 / 10 / 25, `PowerTome` 2.5 / 5 / 12.5; boss = `vanitytoken` 25 / 50 / 100, `mountdyelegendary` 15 / 30 / 60, `PowerTome` 10 / 25 / 50; super = `vanitytoken` x1 / x2 / x4, `mountdyerare`, `mountdyelegendary`, `TranscendScroll` 100 + 50, `PowerTome` 50 + 10; all = `gift1,gift2,gift3` 0.05 / 1 / 1.5.
- Kill titles: CProp `ParagonKills` { copper, silver, gold } on the character. Each layer has four `Slayer <kills> <title>` lines (1,000 / 3,000 / 6,000 / 10,000). `ParagonSlayerLadder(layer)` parses and sorts them; `ParagonEarnedTitles(who)` lists every rung the counts have reached. CProp `ParagonTitle` holds, per layer, how many rungs were announced. A new title is set in `title_suffix` only when that is empty or a lower rung of the same ladder.
- `titlemaster1.src`: the title gump appends `ParagonEarnedTitles(who)`, so an earned title can be worn, removed and worn again. Earned titles are derived from the counts, not stored.

Expected impact:
- Paragon corpses roll better loot and carry a chest; players collect twelve titles through the Skill Title Master.

### 16. Paragon Hour, MagicItemChance cap, Archon rename

Files involved:
- `pkg/opt/powerhour/include/powerhour.inc`, `powerhour.src`, `textcmd/admin/phadmin.src`, `textcmd/player/setph.src`, `scripts/misc/logon.src`
- `scripts/include/starteqp.inc`
- `config/npcdesc.cfg`
- `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`

Notable functional changes:
- Power Hour type 1 is the Paragon Hour: `PH_TYPE_PARAGON := 1`, `PH_GPROP_PARAGON` "PHP", `PH_GPROP_OLD_HUNT`, `PPH_PROP_OLD_HUNT`, `PPH_IsValidType`. `powerhour.src` clears a Hunting hour that was running when it was replaced. `.phadmin` offers "Paragon" (`RADIO_PARAGON`).
- `.setph`: the Hunting radio is removed; two options remain (`#PPHC` half resources, `#PPHS` double skill gain). `logon.src`: a saved personal Hunting hour is cleared and the week's use handed back with a message.
- `starteqp.inc`: the PHH / `#PPHH` chance doubling is removed at its 4 sites.
- `npcdesc.cfg`: 107 templates with `MagicItemChance` above 80 are set to 80, so a Gold paragon's +20 reaches 100 and no higher. The five staff loot wyrms (`wyrm9armor`, `wyrm10armor`, `wyrm11armor`, `wyrm10weapon`, `wyrm11weapon`) stay at 99.
- Area and spawn groups named `*_Paragons` are renamed `*_Archons` (32 in `areagroups.cfg`, 1 in `groups.cfg`), so "paragon" only means the new system.

Expected impact:
- The Hunting Power Hour no longer exists; a Paragon Hour triples paragon spawn chance. No monster rolls magic items above 80% unless it is a paragon.

### 17. Mount Dye tiers by hue range

Files involved:
- `pkg/opt/omegamounts/mountdyes.cfg`

Notable functional changes:
- Regenerated by `pythonscripts/_export_mountdye_tiers.py` from the label datafile `data/ds/omegamounts/dyerarity` (server data, not in the repo; backed up beside the original before the labels were rewritten).
- Tiers: Common 2-999 (998 hues), Rare 1000-2499 (1,500), Legendary 2500-3000 (501). Hues 0 and 1 are in no list, and a dye only takes its colour from these lists. Before: 1,718 Common, 0 Rare, 1,281 Legendary. All earlier per-hue labels are replaced.

Expected impact:
- Rare Mount Dyes work (they had no hues). The 1-token Random Mount Dye, which picks evenly from every listed hue, gives 33% Common, 50% Rare, 17% Legendary.

### 18. Slimes rework: templates, gear, loot and spawn groups

Files involved:
- `config/npcdesc.cfg`, `config/equip.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`
- `pkg/systems/combat/config/itemdesc.cfg`, `pkg/systems/combat/config/swingactions.cfg`, `config/animxlate.cfg`
- `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`
- `pkg/std/snooping/stealme.cfg`

Notable functional changes:
- The sSlime section of `npcdesc.cfg` is rebuilt in 8 categories with 25 templates (1,534 -> 1,546 in the file). New: `rotworm`, `lesserputrification`, `plaguebeast`, `frostooze`, `fleshslug`, `acidslug`, `corrosiveslime`, `acidslime`, `bulbousputrification`, `plaguebeastlord`, `putrefier`, `lesserparoxysmus`. Renamed: `blob_monster` -> `blobmonster`, `gelatinous_cube` -> `gelatinouscube`. Reworked: `slime`, `razz`, `greenslime`, `blackslime`, `darklingslime`, `glutton`, `gluttons`, `gluttons2`, `moundofmaggots`, `chiefparoxysmus`, `monstrousgrizzle` (moved here from Plant Boss's).
- Rungs: tier 1 (`razz`, `rotworm`, `slime`, `lesserputrification`, `greenslime`, HITS 40-105), tier 3 (`darklingslime`, `blackslime`, `blobmonster`, 150-330), tier 5 (`plaguebeast`, `frostooze`, `fleshslug`, 950-1,595), tier 7 (`acidslug`, `corrosiveslime`, `acidslime`, `bulbousputrification`, `gelatinouscube`, 1,350-2,970), lesser boss `plaguebeastlord` (2,700-3,300), bosses `moundofmaggots` (4,950-6,050) and `glutton` (7,500-8,999), super bosses `putrefier` (12,000-13,499), `monstrousgrizzle` (13,500-16,500) and `chiefparoxysmus` (18,000-22,000), summons `gluttons`, `gluttons2` ("a Lesser Glutton") and `lesserparoxysmus` (no loot).
- Every card follows the Ratkin / Elementals rules: rolled HITS, low STR / DEX / INT with `StatDamage i1`, six elemental protections, Karma and Fame by tier (500 / 1300 / 3000 / 6000 / 8000 / 11000) and bard difficulties 30 / 50 / 90 / 110 / 120 / 150. Every non-summon slime also has `PhysicalProtection` (1-2 at tier 1 up to 8 on bosses, 10 on the Acid Slug; each point is 5% less weapon damage).
- Weapons `0x3885D`-`0x38871` (21 new) plus the four existing slime weapons. Hit scripts: `staminadrainscript` (Rotworm, Lesser Putrification), `poisonhit` (Plague Beast level 3, Plague Beast Lord level 5, Lesser Glutton venom 6), `spellstrikescript` (Frost Ooze: Ice Strike, 20%), `lifedrainscript` (Flesh Slug, Grizzle, Chief Paroxysmus), `acidtouchhit` (Acid Slug), `engulfhit` (Gelatinous Cube, 20%), `blackrockscript` (Mound of Maggots).
- `equip.cfg` sets for every card; loot groups 320-341 in `nlootgroup.cfg`; spawn groups 300-303 and 306-308 (group 201 `Uncategorized_Slimes` is switched off); area groups 300-308 (307 is `Slime_Archons`; the Grizzle leaves 505); snoop packs in `stealme.cfg`; carving entries in `corpses.cfg`; bodies 270, 1641 and 1643 added to `animxlate.cfg` and `swingactions.cfg`.
- Taming: 14 templates carry `CProp tamableAt s1d11+N` (a 10-point band rolled per spawn): slime 15-25, rotworm 20-30, lesserputrification 25-35, razz 35-45, greenslime and blackslime 40-50, blobmonster 55-65, darklingslime 70-80, frostooze 105-115, fleshslug 115-125, acidslime 130-140, corrosiveslime and acidslug 135-145, bulbousputrification 140-150. `plaguebeast`, `gelatinouscube`, the bosses and the summons have none.
- `putrefier`, `monstrousgrizzle` and `chiefparoxysmus` are at `MagicItemChance 80` (the cap of section 16).

Expected impact:
- 22 slime monsters and 3 summons on the new numbers. No spawnpoint or area spawner in the repo data places them yet beyond the group definitions.

### 19. Slime abilities

Files involved:
- `scripts/ai/combat/npcabilities.inc`, `scripts/include/acidwear.inc` (new)
- `pkg/opt/slimes/pkg.cfg`, `itemdesc.cfg`, `acidpool.src`, `shedlife.src` (new)
- `pkg/systems/combat/engulfhit.src`, `acidtouchhit.src` (new)
- `scripts/ai/combat/fight.inc`, `scripts/ai/main/killpcsloop.inc`, `scripts/include/damages.inc`
- `scripts/ai/combat/slimecombatevent.inc`, `poisoncombatevent.inc`
- `scripts/include/npcrollprops.inc`, `scripts/ai/tamed.src`, `pkg/std/veterinary/vet.src`, `pkg/packethooks/megacliloc/mobiledata.src`, `pkg/std/taming/taming.src`

Notable functional changes:
- `npcabilities.inc`: abilities a template switches on with a CProp, read once per AI start (`NpcAbil()`, flags in `npcabil_flags`) and run from three hooks: `NpcAbilityCombatTick(opponent)` and `NpcAbilityDamaged(ev)` in `fight.inc` (41 AIs include it) and `NpcAbilityIdleTick()` in `killpcsloop.inc`. An NPC with none of the CProps costs one cached check per call. A tamed pet has them all off. Nothing fires while a spawner still holds the NPC hidden at its staging spot.
  - `AcidSpit i1`: 1 in 25 per turn and per hit taken, at a player within 2 tiles. A shield blocks it and takes the wear; otherwise one worn item loses 1 durability and the player takes `AcidBurn`.
  - `RangedSpit iN`: from 2 to 6 tiles, about every 8 seconds, poison level N (Acid Slime 4).
  - `FleesFire i1`: runs from its attacker for about 4 seconds when fire damage reached it (`damages.inc` stamps `#FireHit` on NPCs in `ApplyTheDamage`).
  - `SwallowsItems i1`: while idle, moves movable ground items within 3 tiles into its pack (not in houses, at most 25 in its life); they drop with the corpse.
  - `Devours i1`: absorbs a monster corpse within 2 tiles after its death script is done: +10% of original max HP per corpse up to +50% (`SetNpcVitalOverride`), heals 10%, the corpse's contents go to the ground. Never a player's corpse, a rising one, or one with `master`, `WarriorForHire` or `OmegaMountOwner`.
  - `AcidPools i1`: 1 in 6 per hit taken, an `acidpool` item on its tile (one per tile).
  - `ShedsSlimes i1`: at 75% two of darklingslime / blackslime / blobmonster, at 50% and 25% two of corrosiveslime / acidslime; `summoned`, `noloot`, `killme`, removed after 300 s by `:slimes:shedlife`. They can be dispelled (left that way by the user's pick).
  - `LesserCopies iN`: N `lesserparoxysmus` beside it once; each carries `LeaderSerial` and removes itself, with no corpse, when the leader is gone.
- `acidwear.inc`: `AcidWornItems`, `AcidWearItem`, `AcidWearRandom`, `AcidShield`, `AcidBurn` (`ACID_BURN_DICE` 6d6+39 as `DMGID_ACID`). Acid never takes an item below 2 durability and never touches the mount, newbie items or items with no durability. With no attacker (a pool whose creature died) the burn passes `pvp_cut` 0, so it is not cut to 60%.
- `pkg/opt/slimes`: `Item 0x4000CF acidpool` with control script `acidpool.src` (30 seconds; every 2 seconds each player on the tile takes `AcidBurn` and boot or legging wear; NPCs, pets and staff are not affected) and `shedlife.src`.
- `engulfhit.src`: `ChanceOfEffect` % of hits hold the target 2 seconds and burn it; Free Action or an existing hold blocks it. `acidtouchhit.src`: every hit poisons at the weapon's `Poisonlvl` and wears one worn armour piece by 1.
- `slimecombatevent.inc`: a split copy has half the parent's max HP, `noloot` and `killme`, and no split happens within 10 seconds of `#FireHit`. New `SlimeMerge()` every 4 seconds: two slimes of one template, both under half HP and adjacent, become one with the HP added. A slime without `noloot` always absorbs a `noloot` copy; between two of a kind the lower serial absorbs. Paragons and pets stay out.
- `poisoncombatevent.inc`: the cloud's poison level comes from CProp `PoisonCloud` when set.
- `npcrollprops.inc`: `tamableAt` joins the per-spawn rolled CProps; `tamed.src`, `vet.src` and `mobiledata.src` read the rolled value. `taming.src` repeats the `untamable` check after the tamer's speech, because a paragon gets the flag a moment after it spawns.

Expected impact:
- Slimes have distinct fights by card. Every AI on the shared fight and idle loops gains the hooks at the cost of one cached check.

### 20. Plague Beast Lord puzzle

Files involved:
- `pkg/opt/plaguebeast/pkg.cfg`, `config/itemdesc.cfg`, `include/plaguelord.inc`, `include/plaguepuzzle.inc`, `puzzle.src` (new)
- `pkg/opt/alryc/textcmd/test/testplaguepuzzle.src` (new)
- `scripts/ai/combat/npcabilities.inc`, `scripts/items/bladed.src`, `pkg/std/tailoring/scissors.src`
- `config/npcdesc.cfg`, `config/corpses.cfg`, `config/command_synopses.cfg`

Notable functional changes:
- `plaguebeastlord` carries `CProp PlaguePuzzle i1`; `npcabilities.inc` calls `PlagueLordTick()` from all three hooks, so the Lord's own AI is the puzzle's clock and carries out its death.
- `plaguelord.inc`: Free Action follows health (off under `PBL_FREE_PERCENT` 25, back on above it). Paralysed without it, `PlagueLordHarden` freezes the Lord, makes it invulnerable and pale (hue 0x480) for `PBL_HARDEN_SECONDS` 120 and the script stays in `PlagueLordHardenedLoop`. Nobody cuts it open: `PlagueLordRelease` and `RestartScript(me)`, so it looks around and attacks again. Cut open: the loop reads `#PuzzleEnd` / `#PuzzleBleed`, warns at 15 seconds and sets `PuzzleResult` "failed" when time or a wound runs out. `PlagueLordDissolve` credits the opener (`KilledBy`, `KilledBySerial`) and kills the Lord, so normal loot, karma and any paragon chest follow.
- `puzzle.src` + `plaguepuzzle.inc`: started by a blade on a mobile with CProp `Hardened` (`bladed.src`). Window art 0x2A63 with a small button per piece (OSI's organ positions; not drag and drop). State in CProp `PuzzleState` on the Lord, so closing the window keeps the puzzle. 90 seconds, opener only, within 2 tiles; scissors cut organs and veins (3 seconds each), a wound must be bandaged within 8 seconds (one bandage used), the wrong vein poisons at level 3 and costs 15 seconds, the backup organ needs a `plaguegland` whenever it holds a brain, four brains go into four receptacles and expose the core. Solved: `plaguemutationcore` to the opener and `PuzzleResult` "solved". The deadlines are saved before `#PuzzleOpener`, so the Lord's loop cannot read an end time of 0.
- Items: `0x4000D0` plaguegland ("healthy gland"; `plaguebeast` corpses carve one) and `0x4000D1` plaguemutationcore (no use yet). `scissors.src` refuses the hardened hide.
- `.testplaguepuzzle` (Developer, alryc test package): hardens a targeted Lord and opens the puzzle without the fight.

Expected impact:
- The Lord can be killed normally or solved for a core. The gump layout uses OSI container coordinates and has not been seen in the client; expect a layout pass.

### 21. Tinkering: second material from the crafting window, category names, doubled material names

Files involved:
- `pkg/std/tinkering/tinkeringfunctions.inc`, `pkg/std/tinkering/tinker.cfg`
- `pkg/systems/crafting/include/craftmenu.inc`, `craftingfunctions.inc`, `pkg/systems/crafting/materialfamilies.cfg`

Notable functional changes:
- `tinker.cfg`: `CoMaterial` becomes `Material2` with `Material2Type "Log or Ingot"` on the 12 statue recipes; the 6 jewelry recipes (`0x1085`-`0x108a`) get `Material2 1` and `Material2Type Gem`. Categories `Metal: ...` and `Wood: ...` are renamed `Ingot: ...` and `Log: ...` (Carpentry's naming). `0x09b3` is named `Goblet`.
- `craftmenu.inc`: new family `CRAFTMENU_FAMILY_LOG_OR_INGOT` ("Log or Ingot") in `CraftMenu_IsPickableFamily`, `CraftMenu_GetFamilyTotal` (Log + Ingot), `CraftMenu_EnumerateFamilyOptions`, `CraftMenu_FamilyOptionToRequest`, `CraftMenu_FamilyOptionDisplayName` and `CraftMenu_ResolveFamilyDefault` (defaults to wood when Carpentry is the higher skill, ore otherwise, the other family if the pack has none). `CraftMenu_PreviewMaterialHue` names and colours from slot 2 only for that family, not for the gem slot.
- `materialfamilies.cfg`: new `Family Gem` (objtypes 0xF0F-0xF30), replacing the range test of the old prompt.
- `tinkeringfunctions.inc`: `TryToMakeItem(character, resourceRequest, item, slot2Request := 0)`; `RunTinkeringGump` passes `detail.slot2`. Both `Target()` prompts are gone: the statues' wood-or-ore one and the gem one, which fired on every craft of a Make Max run. Only the "Log or Ingot" slot checks the second skill (Carpentry or Blacksmithy) and names the item; a gem is a plain ingredient. The Elven Anvil gate tests `Ingot: Crystal Items`.
- `craftingfunctions.inc`: new `Crafting_MaterialPrefixIsRedundant(product_name, naming_desc)`; `ApplyMaterialProperties` and `ApplyMaterialPropertiesDeed` skip the material prefix when a base material (Difficulty 0) would repeat the first word of the product name ("Leather Leather Gloves"). Special materials keep the prefix.

Expected impact:
- Statues and jewelry are crafted without target cursors; jewelry works with Make Max. Regular-hide leather goods are named once.

### 22. Item names: a/an and Desc cleanups

Files involved:
- `scripts/include/article.inc` (new), `pkg/packethooks/megacliloc/toolTips.src`, `pkg/packethooks/SingleClick/singleClick.src`
- `config/itemdesc.cfg`, `pkg/items/deed/config/itemdesc.cfg`, `pkg/multis/staticHousing/config/itemdesc.cfg`, `pkg/opt/lootlottery/itemdesc.cfg`, `pkg/opt/powerscrolls/itemdesc.cfg`, `pkg/opt/rituals/config/itemdesc.cfg`, `pkg/opt/shilitems/itemdesc.cfg`, `pkg/opt/townstones/upgrades.cfg`, `pkg/std/alchemy/itemdesc.cfg`, `pkg/std/carpentry/carpentry.cfg`, `pkg/std/carpentry/itemdesc.cfg`, `pkg/std/cooking/itemdesc.cfg`, `pkg/std/tinkering/itemdesc.cfg`, `pkg/std/training/itemdesc.cfg`

Notable functional changes:
- The engine picks "a" or "an" for a single item from the graphic's tiledata flag (`UseTileFlagPrefix`), not from the name, so a renamed item could read "an jar" or "a Elven Forge". `FixDescArticle(desc)` re-picks the article from the name's first word (vowel start, with lists for consonant-sound words such as "unicorn" or "one-handed" and silent-h words such as "hourglass"), drops the engine's article when the name carries its own ("a a Loot Bag"), skips leading symbols, and leaves names starting with a number and names without an article unchanged. Applied in the tooltip (`toolTips.src`) and single-click (`singleClick.src`) packet hooks.
- Desc values that carried their own article lose it: Ankh of Peace (0xccc2, 0xccc3), Smace, Loot Bag, Curious Concoction, mana crystal, Explosion Potion, the static house sign ("house").
- Renames: Set of Curtains, Set of Hanging Tools (deeds 0xDEED1C9 / 0xDEED1CA and item 0xA302), pickpocket's dip (deed, carpentry recipe and item, the two training dummies 0x1ec0 / 0x1ec3 and eight town upgrade entries), tray of sushi rolls, set of shackles, goblet, Bag of Normal Reagents, Bag of Pagan Reagents, Bag of Gems. `unbaked pizza crust%s%` fixes a broken plural format.

Expected impact:
- Item names read correctly in tooltips and on single click.

### 23. Boats: one-tile commands and the hold key

Files involved:
- `pkg/multis/boat/config/commands.cfg`
- `pkg/items/containers/config/itemdesc.cfg`

Notable functional changes:
- New `CmdElem` entries with `Move 1` + `Stop 1`, which `DoCommand` runs once and then clears: Forward One, Forward Right One, Right One, Backward Right One / Back Right One, Back One / Backward One, Backward Left One / Back Left One, Left One, Forward Left One. They are listed in the `heirarchy` element before the plain commands they contain. `Turn Around` and `Come About` are `Turn 2`.
- `Container 0x1F013` (ShipsHold) and `0x1F01A` (Storage) get `CProp NoKey i1`: `container/onCreate.src` skips `Create_ChestKey`, which made a stray key nothing used. The boat key opens the hold.

Expected impact:
- Boats can be nudged one tile at a time and turned about; new holds carry no stray key.

### 24. Travel debug prints off

Files involved:
- `scripts/include/traveldebug.inc`

Notable functional changes:
- `TRAVEL_DEBUG := 0` (was 1), at the user's request.

Expected impact:
- No player-visible effect; the console no longer prints travel traces.

### 25. Crafting fixes: banner names, decorative armor, wall drops, engraving, stacking, sub-bags, map-static stations

Files involved:
- `pkg/items/banners/config/itemdesc.cfg`, `pkg/std/tailoring/tailoring.cfg`, `pkg/std/blacksmithy/blacksmithy.cfg`
- `pkg/packethooks/packethook/packethook.src`, `pkg/packethooks/megacliloc/itemdata.src`, `pkg/packethooks/SingleClick/singleClick.src`
- `pkg/std/tinkering/tinkeringfunctions.inc`, `pkg/std/tinkering/tinker.cfg`, `config/stacking.cfg`, `pkg/opt/omegacache/omegacache.inc`, `pkg/std/bowcraft/bowcraft.src`
- `pkg/systems/crafting/include/craftmenu.inc`, `pkg/systems/crafting/include/craftingfunctions.inc`

Notable functional changes:
- Banners: 118 banner items had no `Desc`, so the crafted name was the material alone ("cloth"). Each gets a `Desc` from its tile name (116 "banner", 2 "banner hanger").
- `tailoring.cfg`: the two "Banner" recipes 0x3CB7 and 0x3CB8 are removed (no tiles.cfg entry; kept on the remind-me list). The two dolphin-rug pieces filed under Banners (0x3903 / 0x3904) are left as they are.
- `blacksmithy.cfg`: Decorative Armor South 1 (0x151C) and South 2 (0x1512) added to Decorations.
- `packethook.src`: `DropHint_WallDrop(char, packet)`, called from `CheckDrop6017` when a ground drop lands on a wall tile, tells the player to place wall decorations with the interior decorator (the engine refuses those drops as "too far away").
- `itemdata.src` / `singleClick.src`: an `EngravedText` CProp shows as an "Engraved: ..." tooltip line and a `[text]` line on single click, for all three engraving tools.
- `tinkeringfunctions.inc:469`: the exceptional roll is gated on the recipe's `Exceptional` value, as Carpentry already was (about 37 stackable recipes could roll exceptional). `tinker.cfg`: Dipping Stick 0x1428, Tarot Cards 0x12ac and the empty flask 0x182d get `Exceptional 0`.
- `stacking.cfg`: `CraftedWith` added to `IgnoreCprops`, so crafted bottles stack with vendor bottles. `omegacache.inc`: `CraftedWith` added to the protected list, so cached items keep their material.
- `bowcraft.src`: an `element.Bulk` craft made one at a time (shafts, kindling) is created from a descriptor carrying the colour, with no quality, name or exceptional roll, so it merges into the stack instead of renaming and recolouring it.
- `craftmenu.inc`: the 11 `ENUMERATE_ROOT_ONLY` flags are removed; the crafting window counts materials in sub-bags (locked containers are still skipped). The consume code already searched sub-bags.
- `craftingfunctions.inc`: new `Crafting_StationObjtypesNear(me)` lists nearby item and map-static objtypes (`ListStaticsNearLocation`); `NearForgeAndAnvil`, `NearASoulforge` and `NearAnElvenAnvilOrForge` use it.

Expected impact:
- Banners carry their names; the two Decorative Armor South pieces can be smithed; a wall drop explains the decorator; engravings are visible; bottles, lockpicks, gears, shafts and kindling stack; the crafting window sees sub-bags; Zento's map anvils work as crafting stations.

### 26. Guaranteed kills, chunked damage, staff kill credit, paragon level parse, Entice 0, provoke tooltip

Files involved:
- `pkg/systems/combat/guardhitscript.src`, `scripts/ai/chaosmultikillpcs.src`, `scripts/ai/newbiemultikillpcs.src`, `scripts/ai/quagkillpcs.src`, `scripts/ai/triwolf.src`, `scripts/ai/listener.src`, `scripts/ai/combat/npcabilities.inc`, `scripts/ai/combat/slimecombatevent.inc`, `pkg/opt/plaguebeast/include/plaguelord.inc`, `pkg/opt/slimes/shedlife.src`, `pkg/opt/versebook/ai_beastal_bond.src`, `pkg/opt/versebook/Spirit_Flock.src`, `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src`, `pkg/multis/staticHousing/sign/control.src`, `pkg/multis/staticHousing/sign/destroy.src`, `pkg/opt/alryc/textcmd/test/mounttest.src`, `scripts/include/chaoseffects.inc`, `scripts/include/spawnpoint.inc`
- `scripts/include/damages.inc`
- `pkg/systems/adminpanel/include/adminactions.inc`, `scripts/textcmd/admin/akill.src`, `scripts/textcmd/seer/info.src`
- `pkg/systems/paragon/include/paragonspawn.inc`, `pkg/std/taunt/taunt.src`, `pkg/packethooks/megacliloc/mobiledata.src`

Notable functional changes:
- 25 HP-based kill lines in 18 files (`ApplyRawDamage(x, GetHP(x)+3)`, `GetMAXHP` spellings, `GetVital("Life")+100` and similar) become `x.kill()`. The September sweep had matched only one spelling. `ApplyRawDamage` ignores a single call above 65,535, so these did nothing to large paragons and bosses. `deathvortex.src` (player-only trap damage) is left as kept in September.
- `damages.inc`: new `Damages_RawDamageChunked(who, dmg)` deals damage in 65,535-point pieces; the seven `return ApplyRawDamage(who, dmg)` exits of `ApplyTheDamage` call it, so every lethal hit, including Kill's and Sacrifice's "current HP + 3", works on 100k-HP targets with immunity, the PvP cut and `SlainOnlyBy` still applied.
- `slimecombatevent.inc`: a split copy gets half of `ParagonPoisonHp(me, GetMaxHP(me))`, the slime's HP before its paragon multiplier.
- Staff kills: `AP_DoKill` (NPCs only), `.akill` and the `.info` kill button set `KilledBy` / `KilledBySerial` to the staff member before `.kill()`, so the paragon code reports "Staff kill... not counted, not announced" and no player gets the kill. Champion credit is unchanged (`.akill credit` still credits the last player hitter).
- `paragonspawn.inc`: new `ParagonLootLevelMax()` reads `MagicItemLevel` in the four `RollLootNumber` formats (number, range, list, dice) and takes the highest tier the template can drop, so eligibility does not change from spawn to spawn ("1d2+7" = 9, "8-9" = 9, "0,1" = 1).
- `taunt.src`: Entice reads `GetNpcDifficultyOverride(subject, "entice")` and refuses 0 with "You cannot entice that!", like provoke and peacemake.
- `mobiledata.src`: the provoke tooltip line needs `own_provoke >= 0`, so an NPC with provoke 0 shows none.

Expected impact:
- Guards, instant-kill effects and staff tools kill monsters of any size. Staff kills give no paragon credit. Split slime copies are the size of a normal slime's half. An NPC that cannot be enticed says so.

### 27. Vitals: mobile member reads replaced

Files involved:
- `pkg/opt/MagicWands/magicwands.src`, `pkg/opt/astralfights/astralincapacity.src`, `scripts/control/skilladvancerunequip.src`, `pkg/opt/shilitems/wandofid.src`, `scripts/ai/newbiemultikillpcs.src`, `scripts/ai/formationkillpcs.src`, `scripts/ai/formationleader.src`, `scripts/ai/daves_healer.src`
- `pkg/systems/oldmobedit/textcmd/admin/mobedit.src`, `pkg/opt/alryc/textcmd/test/editcharacter.src`

Notable functional changes:
- A mobile has no `hp`, `mana`, `stamina` or `dexterity` member in this engine (reads are errors, writes do nothing). The reads become `GetHP` / `GetMana` / `GetStamina` / `GetDexterity` and the writes `SetHP` / `SetMana` / `SetStamina`: wand casts were never interrupted by damage; the Astral Incapacity freeze loop never ran; removing a Blackrock item never zeroed mana; the newbie mage AI never got its mana boosts or spotted mage opponents (5 lines, the chaos twin was fixed in September); formation AIs never refilled stamina or stored "oldhp"; the healer AI's move delay ignored DEX.
- `wandofid.src`: "That's not an item!" uses `IsA(POLCLASS_MOBILE)`.
- `mobedit.src`: HP / mana / stamina edits go through `SetNpcVitalOverride` plus `SetHp` / `SetStamina` / `SetMana`, as in newmobedit. `editcharacter.src` refills to the new maximum.
- Dead code with the same bad reads is left alone (no includers or callers): clonecombatevent, mainloopquestie, mainloopraider, animal.inc, both buddies.inc, creatureRoutines, creature_spellcast, snoop.inc's `isamark` / `snoopindifficulty`, racegate.src, questreg.src.

Expected impact:
- Damage can interrupt a wand cast; removing a Blackrock item drains mana; the affected monster AIs behave as written.

### 28. Possession include removed

Files involved:
- `scripts/include/possess.inc` (deleted), `scripts/misc/chrdeath.src`, `scripts/misc/logoff.src`, `scripts/include/constants/locations.inc`, `scripts/include/constants/propids.inc`

Notable functional changes:
- There was no `.possess` command in the repo, its history or ZH2.5; `possess.inc` was only included. It is deleted. `chrdeath.src` includes `include/constants/locations` and `include/attributes` directly; `logoff.src` includes `include/myutil` and `include/constants/locations`, and its possession cleanup block (behind a flag nothing set) is removed.
- Removed constants: `DEFAULT_LOCATION_POSSESSION_*` (4) in `locations.inc`, `PROPID_ITEM_REEQUIP_ON_UNPOSSESS` and `PROPID_MOBILE_POSSESSING` in `propids.inc`.

Expected impact:
- No player-visible effect.

### 29. Holy book

Files involved:
- `pkg/opt/holybook/holybolt.src`, `wrathofgod.src`, `divinefury.src`, `astralstorm.src`, `apocalypse.src`, `summonguardian.src`, `revive.src`, `turnundead.src`, `angelicaura.src`, `removecurse.src`
- `scripts/include/spelldata.inc`, `scripts/include/npccastspells.inc`, `pkg/std/spells/resurrect.src`

Notable functional changes:
- New `HolyBoltDamages(caster, cast_on)` (`spelldata.inc`), used by `holybolt.src` and `SpecialHolyBolt`: a player's bolt hurts evil and neutral NPCs and heals good NPCs and players; an NPC's bolt hurts players and NPCs of the other side (pets, summons, hirelings) and heals its own side. Holy Bolt used to hurt undead only and heal every other monster, and monster bolts healed the pets fighting them.
- `astralstorm.src` reads `HolyProtection`. `turnundead.src` skips Boss / SuperBoss and NPCs whose instance peacemake difficulty is 0, and drops its idle sleep. `angelicaura.src` heals a flat `6d4+15`, not reduced by magic efficiency. `removecurse.src`: a Paladin's chance is (Magery + Magic Resistance) / 4; everyone else keeps Item ID / 2.
- `wrathofgod.src`: an NPC caster always hits its target, scaled by the karma gap (evil casters at -11,000 karma used to reflect onto themselves); players keep the lower-karma rule; the cursed-item doubling is applied to the karma circle.
- `revive.src`: on undead it deals a normal holy spell roll at Revive's circle through `ApplyPlanarDamage(..., HOLY)` (the old branch took half current HP, since NPCs always pass skill checks, and its "kill" used hundredths of HP); bosses stay exempt; reflection only applies to undead targets; the casting flag is erased on that path.
- `resurrect.src`: Boss and SuperBoss undead are exempt; other undead still lose half their HP.
- Holy Bolt, Wrath of God, Divine Fury, Astral Storm, Apocalypse and Summon Guardian refuse in safe areas.

Expected impact:
- Five holy spells deal holy damage (Holy Bolt, Wrath of God, Divine Fury, Astral Storm, Apocalypse) and Revive now joins them against undead; Holy Bolt works against evil monsters; monster bolts stop healing pets.

### 30. Earth book

Files involved:
- `pkg/opt/earth/shiftingearth.src`, `icestrike.src`, `gustofair.src`, `earthportal.src`, `naturestouch.src`, `antidote.src`
- `scripts/include/dotempmods.inc`, `scripts/include/npccast.inc`, `scripts/include/npccastspells.inc`
- `pkg/systems/combat/blindingscript.src`, `pkg/systems/combat/blindingonhit.src`

Notable functional changes:
- New `ElementalCurseAmount(caster, cast_on, circle, element, cursed_item := 0)` (`dotempmods.inc`): the Dexterity curse that rides on Shifting Earth is scaled by the target's earth protection (none at 100% or more) and doubled by a cursed item. Used by the book spell, `SummonsShiftingEarth` and `SpecialShiftingEarth`; they computed a protection-reduced value and never used it.
- `icestrike.src`: safe-area refusal. `earthportal.src`: the console "Cannot cast spell!" print is removed. `gustofair.src`: the disabled knockback code is removed.
- `blindingscript.src` / `blindingonhit.src`: `#PermNightSight` also protects, so the night sight spells (Owl Sight) block blinding weapons.
- `naturestouch.src`, `antidote.src`: no `Reflected()` call.

Expected impact:
- Earth-protected targets shrug off Shifting Earth's curse; Owl Sight blocks blinding hits; Nature's Touch and Antidote no longer bounce off a friend's Magic Reflection.

### 31. Magery

Files involved:
- `scripts/include/spelldata.inc`, `pkg/std/spells/dispel.src`, `massdispel.src`, `scripts/control/paracontrol.src`, `scripts/items/walkon_parafield.src`
- The 17 Paladin-restricted spells: `blade_spirit.src`, `clumsy.src`, `curse.src`, `energy_field.src`, `feeblemind.src`, `masscurse.src`, `massdispel.src`, `poison.src`, `polymorph.src`, `summon_air.src`, `summon_creature.src`, `summon_daemon.src`, `summon_earth.src`, `summon_fire.src`, `summon_water.src`, `vortex.src`, `weaken.src`
- `pkg/std/spells/scroll.src`, `summon_creature.src`, `pkg/opt/spawnpoint/config/groups.cfg`, `scripts/include/constants/npctemplates.inc`, `pkg/opt/summoning/summoning.src`
- `pkg/std/spells/heal.src`, `gheal.src`, `resurrect.src`, `magiclock.src`, `telekinesis.src`, `archcure.src`, `earthquake.src`, `poison.src`

Notable functional changes:
- New `MagicResistRoll(who, difficulty, points := 0)` (`spelldata.inc`): players roll through `CheckSkill` as before; an NPC resists with (skill - difficulty + 20) x 2.5%, capped at 98%, and an NPC with no Magic Resistance never does. Used in `ResistedDefinedSkillGain`, both dispels (summons and animated creatures now roll against the dispeller), `paracontrol.src` and `walkon_parafield.src`. The NPC skill hook always returns success, so these rolls never failed for a monster.
- The 17 Paladin-restricted spells unpack a scroll's parameters before the `IsPaladin` check.
- `scroll.src`: `CASTINGOPT_PROP_NAME` is erased after the cast delay, so a refused scroll cast no longer leaves the next book cast reagent-free.
- `summon_creature.src`: `gheart` -> `wolf`, `polar` -> `polarbear`; `groups.cfg` two `spawn polar` -> `polarbear`; the npctemplates constant fixed. `summoning.src` answers "The summoning fails." when the creature cannot be made.
- `heal.src`, `gheal.src`, `resurrect.src`: reflection only when the target is undead.
- `magiclock.src` refuses containers with `houseserial`. `telekinesis.src` refuses items inside any house footprint (`FindHouseAtSpot`, `include/housetravel`). `archcure.src` prints `caster.name`.
- Earthquake: `TryToCast` cancels on movement for spells 32, 52 and 57 (Recall, Gate, Earthquake), checked every half second through the cast delay, before mana or reagents are taken; the dead concentration check in `earthquake.src` is removed.
- `poison.src`: level = 1 + (Magery + Eval Int) / 56, 6 at 140 and 140; an NPC counts its Magery for both; cursed item x2; cap 6; `Resisted()` may only lower it; minimum 1; no Mage bonus (the old cap line ran before the caster was known and was always 4).

Expected impact:
- Summons can be dispelled; Paralyze Field holds monsters; fields deal full damage to monsters without resistance; Paladins are refused from scrolls; Summon Creature always summons; heals stop bouncing off friends; Earthquake needs the caster to stand still; Poison scales with Magery and Eval Int.

### 32. Forms: Polymorph, Shapeshift, Liche, Wraithform, Incognito

Files involved:
- `scripts/include/dotempmods.inc`, `scripts/include/spelldata.inc`
- `pkg/opt/summoning/polymorphing.src`, `processtempmod.src`, `checkboost.src`
- `pkg/opt/necro/liche.src`, `wraithform.src`, `pkg/std/spells/polymorph.src`, `pkg/opt/earth/shapeshift.src`, `pkg/std/spells/incognito.src`, `scripts/ai/main/barracoon.inc`
- `scripts/misc/logoff.src`, `scripts/misc/logon.src`, `scripts/misc/chrdeath.src`
- `scripts/ai/tamed.src`, `pkg/opt/omegamounts/include/omegamounts.inc`

Notable functional changes:
- New in `dotempmods.inc`: `Form_IsActive`, `Form_BlockedByMount`, `Form_Start`, `Form_RestoreBody`, `Form_HasPolyMod`, `EndForm`, `Form_WatchdogCheck`, `Incognito_Restore`, `Incognito_WatchdogCheck`. A form saves the plain (durable) CProp `ActiveForm` { kind, start, ends, color }.
- `PolymorphMobile` gains `kind := "poly"` and always passes all seven parameters. `polymorphing.src` is the single entry: it checks `CanMod` / `CanModNoConflict` for every form, refuses a mounted player ("You cannot change your form while riding.") and the dead, saves `old_colah` and `ActiveForm`, sets `IsLiche` / `Type Undead` (players only) for Liche, changes body and colour, and always calls `DoTempMod("poly", ...)`, even at 0, so every form has a timer.
- `UndoTheMod` "poly": the Liche branch is taken on the `liche` parameter or `IsLiche`; `liche` may be { Int bonus, Dex penalty }; body, colour, the Liche flags and the marker are restored by `Form_RestoreBody` (colour from the marker, else `old_colah`, else `truecolor`; a ghost gets `trueobjtype + 2`; `Type` is only erased on a player).
- `processtempmod.src`: the Liche Dex penalty comes from the array; its own expiry passes `allmods[i][4]`, so the Liche Intelligence bonus is removed (it stayed until the watchdog reset all mods).
- `EndForm` undoes the "poly" entry or, with none left (a restart, a refused mod), restores the body. Called by: `logoff.src` (replaces the "liche Fix" that subtracted `lstrmod` / `ldexmod` / `lintmod`, which nothing set, and left the entry behind), `chrdeath.src`, `WipeMods` (login, dispel, help, Song of Dismissal, Blackrock), and `Form_WatchdogCheck` in `checkboost.src` (5 s grace, then ends a form with no stat entry or more than 10 s past its end; staff too; also an old `IsLiche` with no entry). `DoubleCheckMod` leaves a new form alone.
- Mounting while `ActiveForm` or `IsLiche` is set is refused ("You cannot ride while transformed.") in `tamed.src` `OpenMyPack` and `OM_Summon`. Polymorph, Shapeshift, Liche and Wraithform refuse a mounted caster before `TryToCast`.
- `liche.src`: passes { int_modulation, dex_modulation } (the Dex penalty was computed and never passed; Dex dropped by half Strength) and kind "liche"; no longer sets `origform`, `IsLiche` or `Type` itself.
- `wraithform.src`: body time = pulses x pulse delay (was Magery / 15 = 10 s against a drain of up to 50 s); colour passed as `WRAITHFORM_WRAITH_COLOR` (the graphic was passed in its place and `old_colah` caught the wraith colour); drains only after its form is confirmed and while `Wraithform_StillOn` (online, alive, same `ActiveForm` start); ends its own form when the drain ends; safe-area refusal.
- Incognito stays disabled. `incognito.src` saves `IncognitoUntil` and restores only its own disguise. `logon.src` restores `realname` before `CheckName` (a fake name after a restart could send the player to the rename prompt); logoff, death, `WipeMods` and the watchdog use `Incognito_Restore`.
- `barracoon.inc`: the body is set through `PolymorphMobile(..., "barracoon")`; with the always-on timer the rat form lasts its 60 seconds (it reverted within 5).

Expected impact:
- A form always ends: at logoff, death, login, a dispel or its time, staff included. No form while riding and no riding in a form. Wraithform's look lasts as long as its drain. Liche lowers Dexterity by half the caster's Dexterity.

### 33. Necro book

Files involved:
- `scripts/include/magicbind.inc` (new), `scripts/ai/tamed.src`, `scripts/include/managers.inc`
- `pkg/opt/necro/controlundead.src`, `spellbind.src`, `animatedead.src`, `decayingray.src`, `kill.src`, `sacrifice.src`, `wyvernstrike.src`, `plague.src`, `darkness.src`, `wraithbreath.src`, `summonspirit.src`, `sorcerersbane.src`
- `scripts/include/npccastspells.inc`, `scripts/include/dotempmods.inc`, `pkg/std/spells/poison.src`

Notable functional changes:
- `magicbind.inc`: `MagicBind_Start(npc, duration, prev_master)` saves `MagicBindUntil` (and `MagicBindPrevMaster`); `MagicBind_End(npc)` kills an animated creature (name from `AnimatedName`), returns a stolen pet to its previous owner (online or not), or restores the original script from `charmed` (template script as fallback), clears the master and sets `tametimer` +300. `tamed.src`: ends the binding at AI start when it is over or the caster is offline, in the main loop 10 s after its time (a restart killed the spell's sleeping script, and the creature stayed a pet while fed), and on release or hunger release.
- `managers.inc`: `LeaveSpawnersForGood(npc)` warns both spawners once and erases `SpawnPoint`, `AreaSpawner` and `Anchor`.
- Control Undead: refuses a creature that already has a master, a summon or a bound creature ("That creature already has a master."; it took other players' undead pets and left them masterless); stores the original script in `charmed`; `setmaster` on start; ends through `MagicBind_End`.
- Spellbind: refuses summons, animated, charmed, `EBSummons`, `OmegaMount` and bound creatures, and a mastered NPC without the pet AI (hirelings); the owner contest also finds offline owners; a stolen pet goes back to its owner; both spawners are told once (the area spawner was told twice); the debug "difficulty: N" message is removed; the two silent refusals answer and clear the casting flag; the retaliation roll only follows a release into the wild.
- Animate Dead: HITS / MANA / STAM halved through `AnimateDead_HalveVital` (`SetNpcVitalOverride`); a failed `CreateNPCfromTemplate` keeps the corpse; ends through the binding.
- Necro protection as a percent (it was multiplied like a level from 1 to 5): Decaying Ray and Animate Dead `modifier := 100 - protection`; Control Undead and Spellbind duration x (100 - protection) / 100, Spellbind refused at 100; Kill and `SpecialKill` instant-kill threshold x (100 - protection) / 100, minimum 0. Animate Dead's power is scaled from power (it was taken from the duration) and capped at 95.
- New `SpellPoisonLevel(caster, cursed_item)` and `SpellPoisonResisted(...)` in `dotempmods.inc` hold the Poison formula; `poison.src`, Wyvern Strike (book and `SpecialWyvernStrike`) and Plague use them, monsters on Magery alone (was Magery / 40 + 1 and Magery / 50 + 2, with the Mage bonus).
- Sacrifice: the pet's HP is split among the creatures actually hit (in sight, not the caster, not immune, after `SmartAoE`), each share capped at Magery x 4 before the Mage bonus; the cursed-item doubling is applied.
- Darkness, Wraith's Breath, Wraithform and Summon Spirit refuse in safe areas. Sorcerer's Bane's wave items get `saveonexit := 0`.

Expected impact:
- Controlled, spellbound and raised creatures always leave on time, also after a restart; stolen pets go home. Small amounts of necro protection no longer make targets immune. Wyvern Strike and Plague poison like Poison. Sacrifice tops out at 600 a target before the Mage bonus.

---

## Validation Notes

- Range: `git diff --name-status -M 4fa48c5 b64f189`, `--shortstat` and `--numstat` on 2026-12-11; `git show --shortstat 14e15c2`; the four patch-note documents are added/updated in the two patch-notes commits.
- `14e15c2` compile (2026-12-11, `scripts\ecompile.exe -b -f -r pkg\std\bulkorders` plus `scripts\ai\merchant.src`, `pkg\packethooks\megacliloc\itemdata.src`, `createtownstone.src`): 12 scripts, 0 errors, 0 warnings. Pool sizes in section 7 come from a Python replay of the cfg filters, not from the server.
- Full forced compile before the code commit (2026-12-11, `scripts\ecompile.exe -A -f -b`, 1,412 scripts): 0 errors, 4 warnings, all `townsfolk.inc:65` `HALT_THRESHOLD` (one per includer, left by choice in 3.1.8). Nothing to fix.
- Sections 5 and 6 come from parallel sessions (Bulk order book setup, NPC/slaytype work) and were committed together at the user's request.
- Line endings: every touched CRLF file stayed CRLF; `config/npcdesc.cfg` and `config/command_synopses.cfg` are LF in HEAD as well.
- `a386d97` compile (2026-12-11, `scripts\ecompile.exe -b -f -r pkg\opt\vanityshop` and `pkg\systems\crafting`): 0 errors, 0 warnings. Generator run once: 46,307 entries; a Python comparison against the HEAD cfg found all 1,015 old entries present and unchanged. `a386d97` was committed alone; unrelated working-tree edits (npcdesc, omegamounts, tamed.src, deed and bulkorders itemdesc) were left out.
- `0e6c926` is cfg data plus two comment lines in `tamed.src`; it was written in parallel sessions and committed together at the user's request. No compile needed for the cfgs.
- Not tested in game. Checks owed (`0e6c926`): buy and add each of the seven mounts to a whistle and ride it (icon, mount tile, colour change); craft and place a fountain or display case deed (placed name has no "deed"); put more than 255 deeds into a bulk order book.
- Not tested in game. Checks owed (`a386d97`): Omega Dye on clothing, a weapon and a large piece of furniture (preview centred, both hues right, hue numbers shown); a dark and a pale dye; No and right-click close spend nothing; Yes after moving the item out of the backpack (refused, no charge); the last charge message destroys the dye at once.
- Not tested in game. Checks owed: craft and move/rotate a sword display, futon and bonsai; craft and place all five deeds (telescope facing, orrery toggle, redeed); oven with Jade log + Icerock, plain log + Icerock, plain log + iron; futon with plain log + dyed cloth; fill a Display Set BOD with a gravestone deed; fold origami sober and tipsy; `.bodbatch` into a book; `.bodbatch Blacksmithy 100 small` and an NPC Small request at 50+ skill; a Large Blacksmithy deed names an ore; Tinkering menu shows Spyglass under Glass.
- Working-tree batch (sections 13-24): inventory from `git status --porcelain --untracked-files=all` and deltas from `git diff --shortstat HEAD` / `--numstat` on 2026-12-11, with the batch still uncommitted on top of `b993d0c`.
- Compile after the batch (2026-12-11, `scripts\ecompile.exe -A -u -b`): 1,420 scripts, 0 errors, 4 warnings, all `townsfolk.inc:65` `HALT_THRESHOLD`. Run twice: after the build, and again after the review fixes, the Skill Title Master change and the title ladder.
- A code review of the uncommitted tree returned 14 findings. Fixed: an owned mob never gets a layer and taming re-checks `untamable`; no ability fires at a spawner's staging spot; Devours skips owned corpses; a real slime absorbs a no-loot copy; a softened Lord restarts its AI; chest rolls only pick enchantable items; three slime super bosses at MagicItemChance 80; a pool with a dead owner burns in full; puzzle deadlines saved before the opener; the paragon chest's MaxItems; the corpse colour on colorlist / colorrange templates; kill titles through the Skill Title Master. Left by the user's pick: Loot Lottery bags get no paragon boosts; shed slimes stay dispellable.
- Sections 21-24 come from parallel sessions and are documented from their diffs. Sections 13-20 were built in one session; `implement_slimes.py` wrote the slime configs once, with backups under `D:/Zuluhotel2/_backups/*.pre-slimes-20261211-131512`, and `npcdesc.cfg.pre-paragon-cap80-20261211-130517` holds the file before the 80% cap.
- Line endings of the batch: the edit scripts kept each file's own endings and the 25 new files are LF. Seven modified working files are LF (`config/command_synopses.cfg`, `config/npcdesc.cfg`, `pkg/opt/omegamounts/mountdyes.cfg`, `pkg/packethooks/megacliloc/mobiledata.src`, `pkg/systems/crafting/materialfamilies.cfg`, `scripts/include/traveldebug.inc`, `scripts/misc/death.src`); git warns it will write them back as CRLF on its next checkout. The repository stores LF either way, so the committed content is not affected.
- Not in the repo: the Mount Dye label datafile `data/ds/omegamounts/dyerarity` on the local server was rewritten for the three ranges. Another server needs the same labels, or just the committed `mountdyes.cfg`.
- Not tested in game. Checks owed (paragons): `.createnpc ratman1 gold` and `.paragon info` (HP x5, hue, name tag); kill it with `.combatlog on` (chest in the corpse, LOOT line, kill count message); a Paragon Hour from `.phadmin` with natural spawns; `.setph` shows two options; a title through a Skill Title Master after raising `ParagonKills`; a Gold spawn hint and death message; taming refused on a paragon.
- Not tested in game. Checks owed (slimes): `.createnpc` of `corrosiveslime`, `acidslug`, `acidslime`, `gelatinouscube`, `plaguebeast`, `putrefier`, `chiefparoxysmus` (spit with and without a shield, flee from fire, ranged glob, engulf and swallowed items, corpse eating, pools and sheds, the three copies); a split and a merge; a rolled taming difficulty in the tooltip; `.action` swing test for bodies 270, 1641 and 1643.
- Not tested in game. Checks owed (puzzle): `.testplaguepuzzle` on a Lord (gump layout, every organ, a wrong vein, a wound left to bleed, the gland, the core); the real route (paralyse under 25% health, blade, 90 seconds); letting the 2 minutes run out (it attacks again); a gland carved from a `plaguebeast` corpse.
- Not tested in game. Checks owed (parallel sessions): craft a statue and a necklace through the crafting window, Make Max on jewelry; "Leather Gloves" from regular hides; tooltips of a jar, an empty flask and an Elven Forge; "forward one", "left one", "turn around" on a boat; a newly placed boat's hold has no key inside.
- Open, not in this patch: containers open silently in TazUO with "Use large container gumps" on (client `containers.txt` gives the large gumps sound 0); kept as a reminder.
- Sections 25-33 (2026-12-12): one session's work on top of the 13-24 batch, committed with it as `1a8c65c` (everything in the working tree except a 24 MB screen recording in `ainotes/`). Inventory rows added from `git diff --name-status b993d0c 1a8c65c`.
- Full compile after the last edit (2026-12-12, `scripts\ecompile.exe -A`): 1,420 scripts, 0 errors, 4 warnings, all `townsfolk.inc:65` `HALT_THRESHOLD`. Two variable/function name collisions (`magicbind_until`, `form_start`) were renamed before it.
- The Holy, Earth, Magery and Necro changes follow picks the user made on review pages; ZH2.5 shares the Revive stuck-casting flag, the Revive hundredths-of-HP damage, the monster Holy Bolt healing pets, the monster skill-check rule, both Magery scroll bugs and the Poison cap.
- Not tested in game. Checks owed (sections 25-27): a crafted banner's name; Decorative Armor South 1 / 2; a sconce dropped on a wall (hint); engrave a chest and read the tooltip; craft bottles and shafts into an existing stack; craft from materials in a sub-bag; smith at Zento's map anvil (the west smithy near x 638 has no anvil at all: world data, not code); a guard against a Gold paragon above 65k HP; `.kill` / `.akill` / `.info` kill on a paragon (no credit); split a paragon slime; entice an NPC with entice 0.
- Not tested in game. Checks owed (sections 29-31): Holy Bolt on an evil, a neutral and a good NPC; a monster's Holy Bolt on a pet; Revive and Resurrection on an undead boss; Wrath of God from an evil caster; Shifting Earth on an earth-immune target; Owl Sight against a blinding weapon; dispel a summon; walk a monster into Paralyze Field; a Paladin with a Curse scroll; Recall refused from a scroll, then a book cast (reagents taken); Earthquake while moving; Poison at different Magery / Eval Int.
- Not tested in game. Checks owed (sections 32-33): log out and in as a Liche; die in a form; cast a form while mounted and mount while in a form; Wraithform from start to end; restart with a Control Undead, Spellbind and Animate Dead creature active (released or dead within about 10 seconds of its time); Spellbind another player's pet and let it run out (goes home); Sacrifice a large summon beside one monster.
