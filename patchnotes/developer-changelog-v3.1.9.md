# Developer Changelog - v3.1.9

Range: `4fa48c5`..the final 3.1.9 commit on Patch-3.1.9 (`4fa48c5` = the v3.1.8 merge). Covers `b64f189`, `14e15c2`, `a386d97` and `0e6c926` (code), `ab2e020` and the later patch-notes commits (these four documents, plus the patch-date commit `d11c1f6`). `b64f189`/`ab2e020` were merged into develop as PR #127, `14e15c2` and the first notes update as PR #128; `a386d97`, `0e6c926` and their notes go in PR #129. Sections 13-24 (paragons, the Slimes rework, the Plague Beast Lord puzzle, Mount Dye tiers, Tinkering second materials, item names, boat commands) describe the working tree on top of `b993d0c`; that batch was not yet committed when this was written.
Branch: Patch-3.1.9
Date: 2026-12-11

---

## Scope Summary

- Total files changed: 140 (33 added, 107 modified, 0 deleted, 0 renamed), the four patch-note documents included; `d11c1f6` also fills the dates of `patch-v3.1.6.md`-`patch-v3.1.8.md` (outside the 3.1.9 inventory). Code commits: `b64f189` 21 files (6 added, 15 modified); `14e15c2` 5 files (all modified, 2 of them new to the range: `bulkorderbook.src`, `bulkorders.cfg`); `a386d97` 6 files (all modified, 5 new to the range; `craftmenu.inc` is a comment only); `0e6c926` 6 files (all modified, 4 new to the range).
- Working-tree batch on top of `b993d0c` (sections 13-24): 111 files (25 added, 86 modified), 104 of them new to the range. Tracked files +4,982 / -1,995 (`git diff --shortstat HEAD`); the 25 new files add 3,601 lines.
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
  - the working-tree batch, to be committed: paragons, Slimes rework, Plague Beast Lord puzzle, Mount Dye tiers, Tinkering second materials, item names, boat commands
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
| A | `patchnotes/developer-changelog-v3.1.9.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.9.md` |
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
| M | `pkg/multis/staticHousing/config/itemdesc.cfg` |
| A | `pkg/opt/alryc/textcmd/test/testplaguepuzzle.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/karmafame/karmafame.inc` |
| M | `pkg/opt/lootlottery/itemdesc.cfg` |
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
| A | `pkg/opt/slimes/acidpool.src` |
| A | `pkg/opt/slimes/itemdesc.cfg` |
| A | `pkg/opt/slimes/pkg.cfg` |
| A | `pkg/opt/slimes/shedlife.src` |
| M | `pkg/opt/spawnpoint/checkpoint.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/townstones/playertowns.cfg` |
| M | `pkg/opt/townstones/textcmd/admin/createtownstone.src` |
| M | `pkg/opt/townstones/upgrades.cfg` |
| M | `pkg/opt/vanityshop/customitemdye.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/packethooks/megacliloc/toolTips.src` |
| M | `pkg/packethooks/SingleClick/singleClick.src` |
| M | `pkg/std/alchemy/itemdesc.cfg` |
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
| M | `pkg/std/tailoring/scissors.src` |
| M | `pkg/std/taming/taming.src` |
| M | `pkg/std/taunt/taunt.src` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/tinkering/tinker.cfg` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/std/training/itemdesc.cfg` |
| M | `pkg/std/veterinary/vet.src` |
| A | `pkg/systems/combat/acidtouchhit.src` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| A | `pkg/systems/combat/engulfhit.src` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/systems/crafting/materialfamilies.cfg` |
| M | `pkg/systems/crafting/previewart.cfg` |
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
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/firecombatevent.inc` |
| A | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/ai/combat/poisoncombatevent.inc` |
| M | `scripts/ai/combat/slimecombatevent.inc` |
| M | `scripts/ai/combat/spidercombatevent.inc` |
| M | `scripts/ai/main/animalsetup.inc` |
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
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/ai/titlemaster1.src` |
| A | `scripts/include/acidwear.inc` |
| A | `scripts/include/article.inc` |
| M | `scripts/include/combatlog.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dotempmods.inc` |
| M | `scripts/include/npcrollprops.inc` |
| A | `scripts/include/paragonread.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/include/traveldebug.inc` |
| M | `scripts/items/bladed.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/logon.src` |
| M | `scripts/misc/rise.src` |
| M | `scripts/textcmd/coun/createnpc.src` |
| M | `scripts/textcmd/seer/createnpc.src` |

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
