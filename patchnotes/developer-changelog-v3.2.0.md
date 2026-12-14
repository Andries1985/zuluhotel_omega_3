# Developer Changelog - v3.2.0

Range: `84ec44e`..the final 3.2.0 commit on Patch-3.2.0 (`84ec44e` = the v3.1.9 merge, PR #130). Covers `9f35a3f` (code, committed on Patch-3.1.9 and merged into develop as PR #131, `829fd77`), the patch-notes commit that starts Patch-3.2.0 (`655d6cd`, these four documents), and the interior decorator / RotateTo commit.
Branch: Patch-3.2.0
Date: 2026-12-12

---

## Scope Summary

- Total files changed: 16 (2 added, 14 modified, 0 deleted, 0 renamed), the four patch-note documents included.
  - Code commit `9f35a3f`: 1 file, +2 / -1 (`git show --shortstat 9f35a3f`).
  - Interior decorator / RotateTo commit: 11 code and config files, +432 / -1084 (`git diff --shortstat` before committing), plus the four notes documents.
- Largest shifts:
  - `pkg/items/containers/commands/player/flip.src` (+20 / -908) - the hardcoded graphic table is replaced by the itemdesc `RotateTo` lookup
  - `pkg/std/decorations/itemdesc.cfg` (+201 / -1) - `RotateTo` on 7 blocks, 26 new blocks for unlisted facings (the -1 is the old last line, which had no newline)
  - `pkg/items/interiordecoratortool/interiordecorator.src` (+143 / -175) - exploit fixes, first-use fix, flip by `RotateTo`
  - `pkg/items/decorativeShields/config/itemdesc.cfg` (+22 / -0), `pkg/std/tinkering/itemdesc.cfg` (+19 / -0), `pkg/items/decorativeWeapons/config/itemdesc.cfg` (+10 / -0) - `RotateTo` pairs and cycles
  - `pkg/multis/house/config/settings.cfg` (+2 / -1) - `MaxHousesPerAccount` 2 -> 50 for the beta
- Non-merge commits in range:
  - `9f35a3f` Beta: raise the per-account house limit from 2 to 50 for testing
  - `655d6cd` Patch 3.2.0: patch notes for the beta house limit
  - Interior decorator exploit fixes; .flip and the decorator turn items by RotateTo
- Merge commits: `829fd77` (PR #131, Patch-3.1.9 into develop) carries no changes of its own.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| M | `pkg/multis/house/config/settings.cfg` |
| M | `pkg/items/interiordecoratortool/interiordecorator.src` |
| M | `pkg/items/containers/commands/player/flip.src` |
| M | `config/command_synopses.cfg` |
| M | `config/itemdesc.cfg` |
| M | `pkg/items/decorativeShields/config/itemdesc.cfg` |
| M | `pkg/items/decorativeWeapons/config/itemdesc.cfg` |
| M | `pkg/opt/alchemyplus/itemdesc.cfg` |
| M | `pkg/std/decorations/itemdesc.cfg` |
| M | `pkg/std/fishing/itemdesc.cfg` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/training/itemdesc.cfg` |
| A | `patchnotes/patch-v3.2.0.md` |
| A | `patchnotes/developer-changelog-v3.2.0.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |

---

## Detailed Changes By Theme

### 1. Beta house limit

Files involved:
- `pkg/multis/house/config/settings.cfg`

Notable functional changes:
- `Elem Settings` `MaxHousesPerAccount` goes from 2 to 50, with a dated comment saying it returns to 2 before going live.
- The value is read by `get_max_houses_per_account()` (`pkg/multis/house/include/multihouse_settings.inc`), which still falls back to 2 when the setting is missing. One per-account count covers multi (deed) houses, static housing and custom housing, so the 50 applies to all three together.
- No code changed; the house sign's "You own X of Y houses" line shows the new cap.

Expected impact:
- An account can own up to 50 houses during the beta.
- End-of-beta flip: set `MaxHousesPerAccount` back to 2 before the shard goes live.

### 2. Interior decorator: exploit fixes and first use

Files involved:
- `pkg/items/interiordecoratortool/interiordecorator.src`

Notable functional changes:
- First use: a decorator with no `Manipulation` CProp used to default to "up" only in a local variable, and `DoManipulation` re-read the CProp and refused with "Must set decorator first." Now the program opens `ChangeManipulation` first when the CProp is unset. `ChangeManipulation` saves the choice and returns the mode (0 when cancelled), so the same use carries on to the target prompt. The prompt names the mode (`ManipulationName`) and says to target the decorator to change it. The 7-branch `case` that saved the mode is replaced by a `modes` array.
- Mobiles: `movable` is an Item-only member (engine `uoscrobj.cpp`, `Item::get_script_member_id` `MBR_MOVABLE`), so a mobile read an error, passed the old `theTarget.movable == 1` test, and was moved by `MoveObjectToLocation(..., MOVEOBJECT_FORCELOCATION)`. A co-owner could push players, pets and NPCs inside the house into walls or up to 20 z. The target must now be `IsA(POLCLASS_ITEM)` with no `.container` (which also refuses worn and contained items). This applies to staff too.
- Fixtures: any non-movable item inside the footage was accepted, including house doors (nudging one out of its doorway opened the house), the sign and single pieces of deed addons. New `IsHouseLockdown(item)` requires a `lockeddown`, `secure` or `secured` CProp, which every house system sets (classic `lockeddown` 1 / `secure` 1, custom housing the sign serial, deed addons `lockeddown` 1). Staff (cmdlevel 2+) still skip this and the house checks.
- Destination: only the item's starting spot was tested with `IsObjectInsideHouse`. An item at the edge could be pushed one tile past the walls, or one z step above the top of the footage box (`thing[6]`). After that the decorator refused it ("That isn't in something you own!") and so did the house sign's release (`multiSign/control.src`, "That is not in your house."), leaving a permanent unmovable item outside the house and a lockdown slot that never came back. `DoManipulation` now builds the new position for every part as a `struct{x, y, z, realm}` and refuses with "That would put the item outside your house." if any part fails `hsign.IsObjectInsideHouse`. The same pattern as static housing's `MoveItemInDirection` (`staticHousing/commands/player/decorate.src`).
- Multi-part addons: new `GetDecoratorParts(item)` returns the item plus every part in its `OtherItems` serial list. All parts are checked, then moved together inside `set_critical`. Flip refuses an item with `OtherItems`.
- House teleporters: refused when the target has an `Othertele` CProp. Each teleporter stores its partner's spot as fixed `DestX`/`DestY`/`DestZ` (`multiSign/use.src` `2097-2107`, `houseTeleporterKit.src` `120-130`), so moving one left its partner sending players to the old spot. Applies to staff too.
- Moves use `part.realm` instead of the user's realm.
- The "up" (player z +20) and "down" (player z -5) limits are unchanged.

Expected impact:
- A new decorator works on its first use.
- Co-owners can no longer move people, doors or other house fixtures, split deed addons, break teleporter pairs, or push lockdowns out of the house.
- Items already pushed out by the old script are not moved back. A GM can bring one back with the decorator (staff skip the house checks) or `.move`.

### 3. One RotateTo list for .flip, the decorator and double-click rotate

Files involved:
- `pkg/items/interiordecoratortool/interiordecorator.src`
- `pkg/items/containers/commands/player/flip.src`
- `config/command_synopses.cfg`
- `config/itemdesc.cfg`, `pkg/items/decorativeShields/config/itemdesc.cfg`, `pkg/items/decorativeWeapons/config/itemdesc.cfg`, `pkg/opt/alchemyplus/itemdesc.cfg`, `pkg/std/decorations/itemdesc.cfg`, `pkg/std/fishing/itemdesc.cfg`, `pkg/std/tinkering/itemdesc.cfg`, `pkg/std/training/itemdesc.cfg`

Notable functional changes:
- Decorator `DoFlip` and `.flip` both drop their hardcoded `case` tables and do what `:itemutils:rotate/rotate` does: `GetItemDescInfo(item.graphic).RotateTo` (`include ":itemutils:itemdesc"`), set the graphic, or "That item cannot be reoriented." when there is none.
- `.flip` keeps its "movable only" rule. It now refuses anything that is not an item (`IsA(POLCLASS_ITEM)`) and tells the player to use an interior decorator for locked-down items. It gained a `// Synopsis:` line, so `config/command_synopses.cfg` now lists `Command flip` (regenerated with `pythonscripts/_gen_command_synopses_cfg.py`).
- Audit of `.flip`'s 236 entries against `RotateTo`: 128 had none.
  - About 50 were wrong graphics for this client and are dropped: 0x278B/0x278C (Studded/Mail Haidate, listed as "stocking"), 0x2850/0x2854 and 0x2851/0x2855 (tokuno sword displays and miso, listed as "jack-o-lantern"; the sword displays already had correct `RotateTo`), 0x2866/0x2867 (wooden wall, "broom"), 0x2882/0x2883 (wooden floor, "ghost cutout"), 0x28A0-0x28A9 (cloth frame wall, poles, goza mats, "wine rack"), 0x2968-0x297B (wooden floors, "paintings").
  - Left out on purpose: 0x10FC/0x110F (stone face; these objtypes are the `flametrap2`/`flametrap3` traps), the curtains 0x12DB-0x12ED (`.flip`'s chain mixed open, closed and sash graphics with several one-way entries), and 0x0B3C (the small-table cycle 0xB34-0xB3A already closes without it).
  - `RotateTo` added to existing blocks: potion keg 0x1AD6/0x1AD7 (alchemyplus), bulletin board 0x1E5E/0x1E5F (config), silverware 0x09D4/0x09D5 and scales 0x1851 (tinkering), spiderweb 0x0EE3/0x0EE4, easels 0x0F66/0x0F68, stretched hides 0x1069/0x107C and scales 0x1852 (decorations), archery butte 0x100A/0x100B (training), decorative weapons 0x155C-0x1563 and 0x1569/0x156A, decorative shields 0x156C-0x1581 in pairs, fish trophy 0x1E62/0x1E69 and lobster cage 0x44CF/0x44D0 (fishing).
  - New blocks (no itemdesc entry before), each just `Name`, `Desc` and `RotateTo`. In `pkg/std/decorations/itemdesc.cfg`: easels 0x0F65/0x0F67/0x0F69/0x0F6A, stretched hides 0x106A/0x106B/0x107A/0x107B, beef carcass 0x1871/0x1872, sheep carcass 0x1873/0x1874, scarecrow 0x1E34/0x1E35, trophies 0x1E60-0x1E6D except 0x1E62/0x1E69. In `pkg/std/tinkering/itemdesc.cfg`: silverware 0x09BD/0x09BE. 0x0EC6 dress form gets `RotateTo 0x0EC7`, and a new 0x0EC7 block (the carpentry dress-form deed builds that graphic) points back.
  - Cycles: silverware 0x09BD -> 0x09D4 -> 0x09BE -> 0x09D5 (POLMD's order); easels 0x0F65 -> 0x0F67 -> 0x0F69 and 0x0F66 -> 0x0F68 -> 0x0F6A; decorative bows and halberds cycle through 4 facings; trophies pair 0x1E60+n with 0x1E67+n.
  - Checked before adding: no new objtype or `Name` already existed anywhere in an itemdesc. Christmas gifts, event bags and the fishing net create trophies by objtype; the new blocks have no `Desc` change from tiledata ("trophy"), so those items look the same.
- After the change: 455 `RotateTo` entries. Every chain closes into a cycle, none is one-way, and no custom objtype with its own `Graphic` relies on a graphic that has no entry.
- Cycle order changes compared with the old tables: four-facing chairs and thrones step in `RotateTo` order, and the bookcase pairs match differently. This has no effect beyond the order.

Expected impact:
- `.flip`, the decorator's Flip and double-click rotate turn the same set of items.
- `.flip` no longer turns items into unrelated graphics (haidate, floors, walls).
- The new decorations above can be turned.

---

## Validation Notes

- Diff range: `git diff --name-status 84ec44e 829fd77` for the house limit (1 file); the four notes documents added in `655d6cd`; `git diff --numstat` of the working tree for the interior decorator / RotateTo commit (11 files).
- Branch `Patch-3.2.0` was created from `origin/develop` at `829fd77` with a clean working tree.
- The house limit changed no scripts. For the decorator commit, `interiordecorator.src` and `flip.src` compiled with `scripts\ecompile.exe -b -r`: 0 errors, 0 warnings. The `RotateTo` audit was a script that read every `itemdesc.cfg` and followed each chain. The server reads the setting from the config file; restart it (or unload the cached config) before testing.
- Not tested in game. Checks owed:
  - House limit: place a third house on one account (allowed), and the sign's house count reads "of 50".
  - Decorator: a new decorator opens its menu on first use. Target a player, a door and a house teleporter (all refused). Nudge a lockdown to the wall and to the top floor (refused one step short of leaving). Move a bed (both halves move). Flip a chest and a chair.
  - `.flip`: turn a movable chest, a scarecrow and an animal trophy; a locked-down item is refused with the decorator hint.
