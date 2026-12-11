# Developer Changelog - v3.1.9

Range: `4fa48c5`..the final 3.1.9 commit on Patch-3.1.9 (`4fa48c5` = the v3.1.8 merge). Covers `b64f189`, `14e15c2`, `a386d97` and `0e6c926` (code), `ab2e020` and the later patch-notes commits (these four documents, plus the patch-date commit `d11c1f6`). `b64f189`/`ab2e020` were merged into develop as PR #127, `14e15c2` and the first notes update as PR #128; `a386d97`, `0e6c926` and their notes go in PR #129.
Branch: Patch-3.1.9
Date: 2026-12-11

---

## Scope Summary

- Total files changed: 36 (8 added, 28 modified, 0 deleted, 0 renamed), the four patch-note documents included; `d11c1f6` also fills the dates of `patch-v3.1.6.md`-`patch-v3.1.8.md` (outside the 3.1.9 inventory). Code commits: `b64f189` 21 files (6 added, 15 modified); `14e15c2` 5 files (all modified, 2 of them new to the range: `bulkorderbook.src`, `bulkorders.cfg`); `a386d97` 6 files (all modified, 5 new to the range; `craftmenu.inc` is a comment only); `0e6c926` 6 files (all modified, 4 new to the range).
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
- Merge commits: `bfac0a6` (PR #127 into develop) and the PR #128 merge, no unique changes.

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified, `D` deleted, `R` renamed (old -> new).

| Status | File |
|---|---|
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/command_synopses.cfg` |
| M | `config/npcdesc.cfg` |
| A | `patchnotes/developer-changelog-v3.1.9.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.9.md` |
| A | `pkg/items/deed/built/largeGravestone.cfg` |
| A | `pkg/items/deed/built/ornateBrazier.cfg` |
| A | `pkg/items/deed/built/orrery.cfg` |
| A | `pkg/items/deed/built/smallGravestone.cfg` |
| A | `pkg/items/deed/built/telescope.cfg` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| M | `pkg/items/gargishFurniture/config/itemdesc.cfg` |
| M | `pkg/items/origami/kit/use.src` |
| M | `pkg/opt/omegamounts/itemdesc.cfg` |
| M | `pkg/opt/omegamounts/mounttypes.cfg` |
| M | `pkg/opt/townstones/playertowns.cfg` |
| M | `pkg/opt/townstones/textcmd/admin/createtownstone.src` |
| M | `pkg/opt/vanityshop/customitemdye.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorder_generation.inc` |
| M | `pkg/std/bulkorders/bulkorderbook.src` |
| M | `pkg/std/bulkorders/bulkorders.cfg` |
| A | `pkg/std/bulkorders/commands/gm/bodbatch.src` |
| M | `pkg/std/bulkorders/commands/gm/forcegivebod.src` |
| M | `pkg/std/bulkorders/itemdesc.cfg` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/tinkering/tinker.cfg` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/systems/crafting/previewart.cfg` |
| M | `pythonscripts/_gen_craft_preview_art_cfg.py` |
| M | `regions/regions.cfg` |
| M | `scripts/ai/tamed.src` |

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
- Open, not in this patch: containers open silently in TazUO with "Use large container gumps" on (client `containers.txt` gives the large gumps sound 0); kept as a reminder.
