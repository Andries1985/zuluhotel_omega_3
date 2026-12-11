# Developer Changelog - v3.1.9

Range: `4fa48c5`..the final 3.1.9 commit on Patch-3.1.9 (`4fa48c5` = the v3.1.8 merge). Covers `b64f189` (code) and the patch-notes commit (these four documents).
Branch: Patch-3.1.9
Date: 2026-12-11

---

## Scope Summary

- Total files changed: 25 (8 added, 17 modified, 0 deleted, 0 renamed), the four patch-note documents included. Code commit alone: 21 files (6 added, 15 modified).
- Net textual delta of the code commit: +536 / -208 (`git diff --shortstat 4fa48c5 b64f189`). No binaries changed.
- Largest shifts:
  - `pkg/std/bulkorders/commands/gm/bodbatch.src` (+173, new) - `.bodbatch` GM command
  - `pkg/items/deed/config/itemdesc.cfg` (+78 / -1) - five Tinkering deeds 0xDEED1E4-0xDEED1E8
  - `pkg/systems/crafting/include/craftingfunctions.inc` (+60 / -27) - Movable 1, naming-material parameter, debug prints off
  - `pkg/std/bulkorders/bulkorder_generation.inc` (+46 / -30) - `BOD_CreateDeedFromOrder` split out
  - `pkg/items/origami/kit/use.src` (+24 / -75) - OSI random fold replaces the broken shape gump
- Non-merge commits in range:
  - `b64f189` Patch 3.1.9: movable crafted decor, Tinkering deeds, Carpentry colour rule, origami kit, BOD batch tools
  - the patch-notes commit: these four documents

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified, `D` deleted, `R` renamed (old -> new).

| Status | File |
|---|---|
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
| M | `pkg/opt/townstones/playertowns.cfg` |
| M | `pkg/opt/townstones/textcmd/admin/createtownstone.src` |
| M | `pkg/std/bulkorders/bulkorder.inc` |
| M | `pkg/std/bulkorders/bulkorder_generation.inc` |
| A | `pkg/std/bulkorders/commands/gm/bodbatch.src` |
| M | `pkg/std/bulkorders/commands/gm/forcegivebod.src` |
| M | `pkg/std/carpentry/carpentry.src` |
| M | `pkg/std/tinkering/tinker.cfg` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `regions/regions.cfg` |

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

---

## Validation Notes

- Range: `git diff --name-status -M 4fa48c5 b64f189`, `--shortstat` and `--numstat` on 2026-12-11; the four patch-note documents are added in the patch-notes commit.
- Full forced compile before the code commit (2026-12-11, `scripts\ecompile.exe -A -f -b`, 1,412 scripts): 0 errors, 4 warnings, all `townsfolk.inc:65` `HALT_THRESHOLD` (one per includer, left by choice in 3.1.8). Nothing to fix.
- Sections 5 and 6 come from parallel sessions (Bulk order book setup, NPC/slaytype work) and were committed together at the user's request.
- Line endings: every touched CRLF file stayed CRLF; `config/npcdesc.cfg` and `config/command_synopses.cfg` are LF in HEAD as well.
- Not tested in game. Checks owed: craft and move/rotate a sword display, futon and bonsai; craft and place all five deeds (telescope facing, orrery toggle, redeed); oven with Jade log + Icerock, plain log + Icerock, plain log + iron; futon with plain log + dyed cloth; fill a Display Set BOD with a gravestone deed; fold origami sober and tipsy; `.bodbatch` into a book.
- Open, not in this patch: containers open silently in TazUO with "Use large container gumps" on (client `containers.txt` gives the large gumps sound 0); kept as a reminder.
