# Developer Changelog - v3.2.0

Range: `84ec44e`..the final 3.2.0 commit on Patch-3.2.0 (`84ec44e` = the v3.1.9 merge, PR #130). Covers `9f35a3f` (code, committed on Patch-3.1.9 and merged into develop as PR #131, `829fd77`), the patch-notes commit that starts Patch-3.2.0 (`655d6cd`, these four documents), the interior decorator / RotateTo commit (`988d1b8`), the house sign / decorating panel commit (`211391f`), and the last commit: the spell and skill fixes found while updating the class test sheets, the gazers rework, and the fixes from its code review.
Branch: Patch-3.2.0
Date: 2026-12-12

---

## Scope Summary

- Total files changed: 80 (8 added, 72 modified, 0 deleted, 0 renamed), the four patch-note documents included.
  - Code commit `9f35a3f`: 1 file, +2 / -1 (`git show --shortstat 9f35a3f`).
  - Interior decorator / RotateTo commit `988d1b8`: 11 code and config files, +432 / -1084, plus the four notes documents.
  - House sign / decorating panel commit `211391f`: 9 code and config files (3 added), +359 / -682, plus the four notes documents.
  - Spell and skill fixes, gazers rework and review fixes: 57 script and config files (3 added), +2499 / -621, plus the four notes documents.
- Largest shifts:
  - `config/npcdesc.cfg` (+883 / -384) - the `sBeholder` section rebuilt: 14 gazer templates
  - `pkg/systems/combat/config/itemdesc.cfg` (+271 / -2) - 13 gazer weapons, `GazerWeapon` rebalanced
  - `config/nlootgroup.cfg` (+189 / -0) and `pkg/std/snooping/stealme.cfg` (+169 / -57) - own loot and snoop pack per gazer
  - `scripts/include/gazereyes.inc` (+105, new), `scripts/include/gazergaze.inc` (+97, new), `scripts/ai/combat/npcabilities.inc` (+96) - the gazer abilities
  - `pkg/items/containers/commands/player/flip.src` (+20 / -908) - the hardcoded graphic table is replaced by the itemdesc `RotateTo` lookup
  - `pkg/std/decorations/itemdesc.cfg` (+201 / -1) - `RotateTo` on 7 blocks, 26 new blocks for unlisted facings (the -1 is the old last line, which had no newline)
  - `pkg/multis/staticHousing/commands/player/decorate.src` (+8 / -445) - the static-only panel is replaced by the shared decorating panel
  - `pkg/items/interiordecoratortool/decoratorpanel.inc` (+285, new) - the shared decorating panel with all the decorator safety rules
  - `pkg/items/interiordecoratortool/interiordecorator.src` (+143 / -175 in `988d1b8`, then +8 / -235) - exploit fixes and flip by `RotateTo`, then reduced to opening the panel
  - `pkg/items/decorativeShields/config/itemdesc.cfg` (+22 / -0), `pkg/std/tinkering/itemdesc.cfg` (+19 / -0), `pkg/items/decorativeWeapons/config/itemdesc.cfg` (+10 / -0) - `RotateTo` pairs and cycles
  - `pkg/multis/house/config/settings.cfg` (+2 / -1) - `MaxHousesPerAccount` 2 -> 50 for the beta
- Non-merge commits in range:
  - `9f35a3f` Beta: raise the per-account house limit from 2 to 50 for testing
  - `655d6cd` Patch 3.2.0: patch notes for the beta house limit
  - `988d1b8` Interior decorator exploit fixes; .flip and the decorator turn items by RotateTo
  - `211391f` .house command, sign gumps no longer block item use, one decorating panel for every house type
  - Spell and skill fixes (scrolls, Dragon Skin, Inscription power hour, Telekinesis, night-sight guard, wands, Throwing, raising special monsters, snooping), gazers rework with defence profile, code-review fixes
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
| A | `pkg/items/interiordecoratortool/decoratorpanel.inc` |
| A | `pkg/multis/house/commands/player/house.src` |
| A | `scripts/include/housesigngump.inc` |
| M | `pkg/multis/staticHousing/commands/player/decorate.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/staticHousing/sign/use.src` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/spells/scroll.src` |
| M | `pkg/opt/holybook/holyscroll.src` |
| M | `pkg/opt/earth/druidscroll.src` |
| M | `pkg/opt/necro/necroscroll.src` |
| M | `scripts/include/spelldata.inc` |
| A | `scripts/include/corpseraise.inc` |
| M | `pkg/std/veterinary/vet.src` |
| M | `pkg/opt/necro/animatedead.src` |
| M | `pkg/opt/alchemyplus/newpotions.src` |
| M | `pkg/opt/necro/controlundead.src` |
| M | `pkg/opt/necro/spellbind.src` |
| M | `pkg/opt/MagicWands/magicwands.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/Dragon_Skin.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/spells/telekinesis.src` |
| M | `pkg/opt/earth/owlsight.src` |
| M | `pkg/opt/holybook/lightofday.src` |
| M | `pkg/opt/songbook/songoflight.src` |
| M | `scripts/include/skillpoints.inc` |
| M | `scripts/include/classes.inc` |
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
| M | `pkg/opt/songbook/songofremedy.src` |
| M | `pkg/opt/songbook/songofsalvation.src` |
| M | `pkg/opt/songbook/songofsirens.src` |
| M | `pkg/opt/songbook/songofwater.src` |
| M | `pkg/opt/necro/darkcloak.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/systems/combat/blindingonhit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `config/npcdesc.cfg` |
| M | `config/equip.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/corpses.cfg` |
| M | `config/animxlate.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/std/snooping/stealme.cfg` |
| A | `scripts/include/gazergaze.inc` |
| A | `scripts/include/gazereyes.inc` |
| M | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/include/npccast.inc` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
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

### 2. One decorating panel: exploit fixes, every house type

Files involved:
- `pkg/items/interiordecoratortool/decoratorpanel.inc` (new)
- `pkg/items/interiordecoratortool/interiordecorator.src`
- `pkg/multis/staticHousing/commands/player/decorate.src`
- `config/command_synopses.cfg`

Notable functional changes:
- The exploit fixes went into `interiordecorator.src` first (`988d1b8`). The second commit moved them into the shared panel, `DecoratorPanel(who)` in `decoratorpanel.inc`. The interior decorator now `Detach()`es and opens that panel, and `.decorate` opens the same panel. The old mode menu, the `Manipulation` CProp and the static-only `.decorate` code are gone. Its first-use bug (a new decorator always said "Must set decorator first." because the default mode lived only in a local variable) went with the mode menu.
- The panel: target one item (`DecoPickItem`, which reserves it with `ReserveItem`), then a gump with 8 arrows, Raise, Lower, Turn (only when `DecoRotateTo` finds a `RotateTo`) and "Pick another item", plus the item's description (plain `GFTextLine`, since item names can be player-set) and its z. Each press re-runs `DecoFindHouse` and `DecoItemAllowed`, so the panel stops if the player leaves the house or loses permission, or the item is released or destroyed.
- Who: `DecoFindHouse` takes the house the player stands in (`GetHouseSign`, deed, custom and static houses) and requires `hsign.HasHousePermission(who, "lockdown")`: owners, co-owners, and friends or guild ranks with lockdown permission. This is the rule `.decorate` used in static houses; the old tool allowed owners and co-owners only (`IsCoOwnerOrOwner`). Staff (cmdlevel 2+) skip the house checks.
- Mobiles: `movable` is an Item-only member (engine `uoscrobj.cpp`, `Item::get_script_member_id` `MBR_MOVABLE`), so a mobile read an error, passed the old tool's `theTarget.movable == 1` test, and was moved by `MoveObjectToLocation(..., MOVEOBJECT_FORCELOCATION)`. A co-owner could push players, pets and NPCs into walls or up to 20 z. `DecoItemAllowed` requires `IsA(POLCLASS_ITEM)` with no `.container`, for staff too.
- Fixtures: the old tool accepted any non-movable item inside the footage, including house doors (nudging one out of its doorway opened the house), the sign and single pieces of deed addons. `DecoIsHouseLockdown` requires a `lockeddown`, `secure` or `secured` CProp, which every house system sets. A movable item is refused with "Lock that item down first, then decorate it."
- Destination: only the item's starting spot was tested with `IsObjectInsideHouse`. An item at the edge could be pushed one tile past the walls, or one z step above the top of the footage box (`thing[6]`). After that the decorator refused it ("That isn't in something you own!") and so did the sign's release (`multiSign/control.src`, "That is not in your house."), leaving a permanent unmovable item outside the house and a lockdown slot that never came back. `DecoMove` builds the new position of every part as a `struct{x, y, z, realm}` and refuses with "That would put the item outside your house." if any part fails `hsign.IsObjectInsideHouse`.
- Multi-part addons: `DecoGetParts` returns the item plus every part in its `OtherItems` list; all parts are checked, then moved together inside `set_critical`. Such items can't be turned.
- House teleporters: refused when the target has an `Othertele` CProp. Each teleporter stores its partner's spot as fixed `DestX`/`DestY`/`DestZ` (`multiSign/use.src` `2097-2107`, `houseTeleporterKit.src` `120-130`), so moving one left its partner sending players to the old spot. Staff too.
- Heights: Raise up to the player's z +20, Lower down to z -5 (the decorator's limits; static `.decorate` used +15 and 0). Moves use the item's own realm.
- Dropped from static `.decorate`: lock / release / secure buttons (the static sign has all four, `sign/use.src` `HandleLockUnlockOption`), moving items that aren't locked down, putting an item from the backpack on the floor, the destination LOS check, and the hardcoded bed/loom objtype list (`IsLockedDownMovableItem`; deed addons are covered by `OtherItems`). Its Rotate button read a `:furniture:rotate` config that doesn't exist, so it never showed; Turn uses `RotateTo` now.
- `.decorate`'s `// Synopsis:` is updated; `config/command_synopses.cfg` regenerated.

Expected impact:
- One panel for decorating in deed, custom and static houses; the item is picked once and stays selected.
- Co-owners can no longer move people, doors or other house fixtures, split deed addons, break teleporter pairs, or push lockdowns out of the house.
- Items already pushed out by the old tool are not moved back. A GM can bring one back with the panel (staff skip the house checks) or `.move`.

### 3. One RotateTo list for .flip, the decorator and double-click rotate

Files involved:
- `pkg/items/interiordecoratortool/interiordecorator.src` (now `decoratorpanel.inc`)
- `pkg/items/containers/commands/player/flip.src`
- `config/command_synopses.cfg`
- `config/itemdesc.cfg`, `pkg/items/decorativeShields/config/itemdesc.cfg`, `pkg/items/decorativeWeapons/config/itemdesc.cfg`, `pkg/opt/alchemyplus/itemdesc.cfg`, `pkg/std/decorations/itemdesc.cfg`, `pkg/std/fishing/itemdesc.cfg`, `pkg/std/tinkering/itemdesc.cfg`, `pkg/std/training/itemdesc.cfg`

Notable functional changes:
- The decorator's Flip (now the panel's `DecoTurn`) and `.flip` both drop their hardcoded `case` tables and do what `:itemutils:rotate/rotate` does: `GetItemDescInfo(item.graphic).RotateTo` (`include ":itemutils:itemdesc"`), set the graphic, or "That item cannot be reoriented." when there is none.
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
- `.flip`, the panel's Turn and double-click rotate turn the same set of items.
- `.flip` no longer turns items into unrelated graphics (haidate, floors, walls).
- The new decorations above can be turned.

### 4. .house command, and sign gumps no longer block item use

Files involved:
- `pkg/multis/house/commands/player/house.src` (new)
- `scripts/include/housesigngump.inc` (new)
- `pkg/multis/house/multiSign/use.src`, `pkg/multis/customhousing/sign.src`, `pkg/multis/staticHousing/sign/use.src`
- `config/command_synopses.cfg`

Notable functional changes:
- `.house` (player): `GetHouseSign(who)` finds the house the player stands in, and `UseItem(hsign, who)` runs the sign's use script as a double-click would. `UseItem` has no range or LOS check (engine `uomod.cpp` `mf_UseItem`), and text commands run unattached (`textcmd.cpp`), so the usual "already doing something else" check doesn't stop it. All permission checks stay inside the sign scripts. Outside a house: "You must be inside a house to use this."
- Sign scripts used to stay attached to the player (itemdesc `RequiresAttention` defaults to 1), and while a script is attached the engine refuses every other `RequiresAttention` double-click with "I am already doing something else." So with the sign or the looping House Management gump open, the player could not use the decorator or other tools. New `HouseSign_TakeOverGump(who)` `Detach()`es, then closes a sign gump the player already has open (from any house) and stops its script: the previous script's pid and name are kept in the `#HouseSignGump` CProp on the player; if that process still exists under the same name, `CloseGump(who, pid)` then `proc.kill()`. So two copies of the sign or House Management loop never run at once.
- Called first thing in the deed sign (`Mulit_House_sign`) and custom sign (`use_house_sign`) programs. The static sign already had a bare `Detach()` after its purchase handling; that call is replaced by `HouseSign_TakeOverGump(who)` (after `who`/`sign` are unpacked from the array form).
- No House Management "Decorate" button (not wanted); the panel is opened with `.decorate` or the interior decorator.

Expected impact:
- Players can open their house sign from any room with `.house`.
- With the sign or House Management gump open, players can still use items, such as the decorator or chests.
- Opening a second sign gump closes the first.

---

### 5. Spell and skill fixes from the class test sheet review

Found on 2026-12-14 while bringing the ten class test sheets up to 3.2.0; each was an open question on the Staff Test Master and was decided by the owner.

Files involved:
- Scrolls: `pkg/std/spells/scroll.src`, `pkg/opt/holybook/holyscroll.src`, `pkg/opt/earth/druidscroll.src`, `pkg/opt/necro/necroscroll.src`, `scripts/include/spelldata.inc` (`ScrollSpellReachedCast`)
- Raising and binding: `scripts/include/corpseraise.inc` (new, `CannotBeRaisedOrBound`), `pkg/std/veterinary/vet.src`, `pkg/opt/necro/animatedead.src`, `pkg/opt/alchemyplus/newpotions.src`, `pkg/opt/necro/controlundead.src`, `pkg/opt/necro/spellbind.src`
- Wands: `pkg/opt/MagicWands/magicwands.src`
- Dragon Skin: `pkg/opt/versebook/include/versefunctions.inc` (`SmartSongBoost`), `pkg/opt/versebook/Dragon_Skin.src`
- Inscription: `pkg/std/inscription/inscription.src` (`InscriptionPowerHourCost`)
- Telekinesis: `pkg/std/spells/telekinesis.src`
- Night-sight guard: `scripts/include/spelldata.inc` (`NightSightGuardSeconds`, `NightSightGuarded`, `NightSightGuardEnd`), `pkg/opt/earth/owlsight.src`, `pkg/opt/holybook/lightofday.src`, `pkg/opt/songbook/songoflight.src`, `pkg/systems/combat/blindingonhit.src`, `pkg/systems/combat/blindingscript.src`, `pkg/opt/necro/darkcloak.src`, `pkg/opt/necro/darkness.src`
- Throwing: `scripts/include/skillpoints.inc`
- Snooping: `pkg/std/snooping/snooping.src`
- Two classes: `scripts/include/classes.inc` (`GetMaxCircle`), the 16 `pkg/opt/songbook/songof*.src` scripts
- Song of Fright: `pkg/opt/songbook/songoffright.src`

Notable functional changes:
- Scrolls: `TryToCast` erases the `CastingOpts` CProp the moment it reads it (spelldata.inc about line 1290), so a spell script that ends with the CProp still set refused before casting. `ScrollSpellReachedCast(who, spell_process)` waits until the CProp is gone (returns 1) or the spell process has ended (`GetProcess(pid)` fails, returns 0). The four scroll scripts now call `SubtractAmount` only on 1; on 0 the scroll is kept and `#Casting` / `CastingOpts` are cleared. Before, `scroll.src` always subtracted after `Start_Script`, and the holy, druid and necro scripts subtracted before starting the spell. The 3.1.9 Paladin forbidden-spell refusals (`blade_spirit.src:36` and 16 others) run before `TryToCast`, so the Paladin keeps the scroll. Song scrolls do not use `TryToCast` and are unchanged.
- Raising: `CannotBeRaisedOrBound(thing)` is 1 for a paragon (`ParagonInfo`) or any of the CProps `untamable`, `Boss`, `SuperBoss`, `LesserBoss`, `Champion`, `QuestGiverTag`, `summoned`, `rise`, `LootOnRisen`, `FinalDeath`, `SlainOnlyBy`. A corpse carries its NPC's CProps, so the same test works on the corpse. Veterinary `ResAnimal` ("This creature can not be resurrected."), Animate Dead (was Boss/SuperBoss only) and the Alchemy Plus revive potion refuse such corpses; Control Undead and Spellbind (both were Boss/SuperBoss plus `untamable`) refuse such creatures. Before, `vet.src` had no paragon or untamable check, so a paragon animal corpse could be resurrected as the vet's pet.
- Wands: the interrupt in `magicwands.src` needed `smana > 70` (the mana at the start of the cast); any HP loss now interrupts. Message typo "Your were" fixed.
- Dragon Skin: `SmartSongBoost(who, person, include_guild := 0)`; with 1, a player in the bard's guild (`guildid`, truthiness checked first) is accepted like a party member, faction and war-colour checks included. Only Dragon Skin passes 1; Lesser Healing, Life Balance and Shadows are unchanged.
- Inscription: `InscriptionPowerHourCost` halves (rounded up) during PHC or `#PPHC`: the runebook's blank scrolls and the Bulk Order Book's blank scrolls, logs and cloth, after the Mage discount. Mana and the single blank scroll of a spell scroll are not changed.
- Telekinesis: the house refusal (3.1.9) applied even to a caster standing in the same house. Now `FindHouseAtSpot` (or `.multi`) is compared for the item and the caster; the same house is allowed, as the `pickupitem` hook allows picking up loose items there, unless the item is unmovable or carries `lockeddown`, `secure` or `secured` ("That is fixed in place."). Other houses: "You cannot use that on items inside a house you are not standing in."
- Night-sight guard: the blinding guard `#PermNightSight` was erased after `Sleep(skill)` seconds while night sight lasts skill x 70 (spells) or x 100 (song) seconds. `NightSightGuardSeconds(skill, bonus, duration)` = 3600 x skill/150 x bonus/2.5, capped at 3600 and at the night-sight duration, never below the old skill seconds. Bonus: `ClasseBonus` for Mystic Archer (Owl Sight) and Paladin (Light of Day), `ClasseBonusByLevel(spec)` for Bard/Bladesinger (Song of Light). The CProp now holds the guard's end time; a recast only raises it, and the cleanup erases only its own value. Owl Sight and Light of Day now `Detach()` before the long sleep.
- Night-sight guard end (code review): the blinding scripts only tested whether `#PermNightSight` was set, so a guard whose spell script died (script reload) stayed on. `NightSightGuarded(who)` compares the stored end time with `ReadGameClock()` and erases a guard that has run out; both blinding scripts use it. `NightSightGuardEnd(who)` erases the guard; the Cloak of Darkness and Darkness call it where they take night sight away.
- Scrolls (code review): the unused `spelldelay` local in `scroll.src` is removed.
- Throwing: `ATTRIBUTEID_THROWING` added to the safe-area and Ocllo no-gain lists in `AwardPoints`.
- Snooping: `SNOOPABLE_MONSTER_TYPES` (`Ratkin`, `Elemental`, `Slime`, `Beholder`); an NPC whose script is not a merchant kind is let through when its CProp `Type` is in the list. The leading `s` in npcdesc `sRatkin` is the packed-string marker, so `GetObjProperty` returns the bare word (the first version compared against `sRatkin` and never matched; found in code review). The rest get "You can't snoop this creature." `isaplayer()` already refused `summoned`; it now also refuses `LeaderSerial`, the mark on creatures a monster ability calls up (Lesser Paroxysmus, Seeker Thralls).
- Two classes: `GetMaxCircle` returned the limit of the first held class in `GetClasseIds()` order (Bard, Bladesinger, Crafter, Mage, Mystic Archer, Paladin...). It now uses `GetPrimaryClasseId` (highest level, ties in list order), like gear and stat growth since 3.1.4. Each song script took `IsBard` whenever it was set, else `IsBladesinger`; `spec` is now the higher of the two. Peacemaking range and Enticement range/duration still scale with the Bard level only (kept by decision, 2026-10-03).
- Song of Fright: read only the template `peacemake`; now an instance `peacemake` (`GetNpcDifficultyOverride`, as in `peacemaking.src`) wins and 0 means immune, and `LesserBoss` and paragons (`ParagonInfo`) are skipped like `Boss`/`SuperBoss`. The paragon `peacemake` bump from `MakeParagon` no longer matters for Fright, since paragons are skipped.
- Champfire (no code change): `ApplyElementalDamageNoResist` (spelldata.inc about line 205) damages below 100% protection and heals `dmg x (prot/100 - 1)` at 100% or more, so exactly 100% blocks and heals 0. The 3.1.5 notes said "100% or more heals you"; the 3.2.0 player notes carry the correction.

Expected impact:
- Players keep a scroll when its spell refuses before casting.
- Paragons and bosses can no longer be turned into pets or undead minions through a corpse.
- Bards' Dragon Skin reaches guild mates; Inscription crafters get the Power Hour discount; night-sight casters get a useful blinding guard.

---

### 6. Gazers rework

The Beholders designer (14 cards) and its defence profile, put into the repo on 2026-12-14.

Files involved:
- Templates and gear: `config/npcdesc.cfg`, `config/equip.cfg`, `pkg/systems/combat/config/itemdesc.cfg`
- Loot, carving, snooping: `config/nlootgroup.cfg`, `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`
- Spawns: `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`
- Animation: `config/animxlate.cfg`, `pkg/systems/combat/config/swingactions.cfg`
- Abilities: `scripts/include/gazergaze.inc` (new), `scripts/include/gazereyes.inc` (new), `scripts/ai/combat/npcabilities.inc`, `scripts/include/npccast.inc`
- Combat: `pkg/systems/combat/hooks/omegaattack.inc`, `pkg/systems/combat/include/hitscriptinc.inc`

Notable functional changes:
- Templates: `corruptedgazer` -> `gazerlarva`, `gazer2` -> `wanderingeye`, `beholder` -> `eldergazer`, `beholder2` -> `eyetyrant` (gear sets renamed with them). New: `gazerprince` (lesser boss), `eyetyrantmatriarch` (boss), `keeperofhiddenlore` (super boss), `seekerthrall`. `gazerlarge` moves here from Animals and `seeker` from Daemon. The old template names no longer exist for `.createnpc`.
- Defence profile: each card has an `AR` key, a `MagicResistance` and six `*Protection` CProps, most of them dice rolled per spawn. `PhysicalProtection` and the armour items in the gear sets are gone.
- Weapons: objtypes 0x38872-0x3887E are new; `GazerWeapon` (0x7710) is edited in place. The Keeper's weapon uses `:combat:manadrainscript`.
- Groups: loot 700-712; spawnpoint 700-703 and 706-708 (205 commented out); areaspawner 700-708. `eldergazer` (tier 5) takes the place of `beholder` (tier 2) in shared dungeon spawn groups, and `gazerlarge` leaves animal group 204.
- AI: the stock `killpcs` / `spellkillpcs`. The abilities are CProps read by `npcabilities.inc`: `GazeEvery` / `GazeMin` / `GazeMax`, `Thralls`, `ReflectEvery` and `Eyes`.
- Gaze (`gazergaze.inc`): a player within 8 tiles in line of sight is paralysed for 1 to 4 seconds, every 120 s (beginner) down to 30 s (bosses). Free Action does not block it. `#GazedUntil` on the player stops every gazer from gazing at them until 20 s after the paralysis. Staff, hidden and dead players and safe areas are skipped.
- Matriarch (`gazereyes.inc`): `cast_offensive_spell` hands over to `GazerEyeCast` when the caster has the `Eyes` CProp, which opens one of seven eyes per cast. Never the same eye twice in a row (`#LastEye`); the two mass eyes share a 10 s cooldown (`#NextMassEye`).
- Prince: calls two `seekerthrall` the first time it fights (`ThrallsCalled`); they carry `LeaderSerial`.
- Keeper: gets spell reflection (`mr` 99) again 30 s after the last one was used.
- Weapon wear: `GazerMissWear` in the melee miss branch. A player who misses a `Beholder` has a 1 in 10 chance to lose 1 durability on the weapon, never below 2. Intrinsic and newbie weapons are skipped.
- Temporary AR on NPCs: the engine's `NPC::ar()` returns the template `AR` and ignores `ar_mod`, so Protection, Song of Defense or Decaying Ray did nothing on such an NPC. `RecalcPhysicalDmg` now adds `NpcTemplateArMod(defender)`, floored so the AR never goes below 0. This also reaches the 12 elementals and the darklancer, which already had an `AR` key.

Expected impact:
- A full gazer ladder from beginner to super boss, with casters weak to weapons and melee gazers weak to spells.
- Dungeons that held Beholders are harder.
- Still placeholders: the names and colours of the Gazer Prince and the Matriarch.

---

## Validation Notes

- Diff range: `git diff --name-status 84ec44e 829fd77` for the house limit (1 file); the four notes documents added in `655d6cd`; `git diff --numstat` of the working tree before each of the two later commits (11 files, then 9).
- Branch `Patch-3.2.0` was created from `origin/develop` at `829fd77` with a clean working tree.
- The house limit changed no scripts. For `988d1b8`, `interiordecorator.src` and `flip.src` compiled with `scripts\ecompile.exe -b -r`: 0 errors, 0 warnings. For the panel commit, a forced full compile (`scripts\ecompile.exe -b -r -f`, 1436 scripts) gave 0 errors and 4 warnings, all the known `townsfolk.inc` `HALT_THRESHOLD` warning, reported once for each of the 4 scripts that include it. The `RotateTo` audit was a script that read every `itemdesc.cfg` and followed each chain. The server reads the setting from the config file; restart it (or unload the cached config) before testing.
- Spell and skill fixes: `scripts\ecompile.exe -b -r` compiled 418 scripts, then 468 after the two-class and Fright changes, each time with 0 errors and 0 warnings.
- Gazers and review fixes: a forced full compile (`scripts\ecompile.exe -A -b -f -w`) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings.
- Not tested in game. Checks owed:
  - House limit: place a third house on one account (allowed), and the sign's house count reads "of 50".
  - Panel (`.decorate` and the interior decorator) in a deed, a custom and a static house: target a player, a door, a movable item and a house teleporter (all refused). Walk a lockdown to the wall and raise it to the top floor (refused one step short of leaving). Move a bed (both halves move). Turn a chest and a chair. Pick another item. Walk out of the house and press an arrow (panel stops). A friend with lockdown permission can decorate; one without cannot.
  - `.flip`: turn a movable chest, a scarecrow and an animal trophy; a locked-down item is refused with the decorator hint.
  - `.house`: opens the sign from a back room in each house type; outside a house it refuses.
  - Sign gumps: with the sign open, and with House Management open, double-click the interior decorator (it opens). Open the sign a second time (the first gump closes). Lock down an item from House Management while the panel is open.
  - Scrolls: as a Paladin, use a Blade Spirit scroll (refused, scroll kept); use a Recall scroll in a no-recall area (kept); a normal scroll cast is used up once.
  - Raising: try Veterinary, Animate Dead and the revive potion on a paragon corpse and a boss corpse (all refused); Spellbind and Control Undead on a paragon (refused).
  - Wands: take damage while using a wand with low mana (interrupted, "You were interrupted while casting!").
  - Dragon Skin: a guild mate outside the party is protected.
  - Inscription: with `.setph` half resources, a runebook and a Bulk Order Book cost half the scrolls, logs and cloth.
  - Telekinesis: inside your house a loose item comes to you, a locked-down one is refused; from outside the house it is refused.
  - Night sight: cast Owl Sight at Magery 150 as a level 6 Mystic Archer; get hit by a blinding weapon after 30 minutes (still protected). Have a necromancer cast Darkness on you, then get hit again (can be blinded).
  - Throwing: throw at a monster in a safe area (no Throwing gain).
  - Snooping: snoop a ratman, an elemental, a slime and a gazer (packs open); an orc, a split-off slime and a Seeker Thrall are refused.
  - Two classes: a Crafter 5 who is also a Bladesinger 1 can cast circle 7; a Bladesinger 4 / Bard 1 gets a level 4 Haste.
  - Fright: a paragon and a lesser boss never flee; an ordinary monster still can.
  - Gazers: spawn each of the 14 (stats, gear and loot). The gaze holds a player wearing Free Action, and a second gazer can't gaze again for 20 s. Body 1642 (the Keeper) plays a swing; check with `.action`.
  - Gazer bosses: the Prince calls two thralls once; the Matriarch changes eyes; the Keeper reflects a spell, then again 30 s later.
  - Weapon wear: miss a gazer in melee until the weapon loses durability.
  - Temporary AR: Decaying Ray on an earth elemental raises weapon damage against it.
