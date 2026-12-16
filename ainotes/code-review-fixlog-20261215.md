# Code review fix log, patch 3.2.0

Written 2026-12-15. Branch `Patch-3.2.0`, base `829fd77`. Every bug fixed while reviewing the whole patch, including work from the other sessions. The exact line changes are in `code-review-fixlog-20261215.diff`.

**Status: edited and compiled (1,442 scripts, 0 errors, the 4 known `HALT_THRESHOLD` warnings). Not committed. Nothing has been tested in game.** Findings come from reading the code and, where it says "engine", the source in `_reference-repos/engine`. The shard runs its own engine build, which is not on this machine.

Every edit in a script carries a dated comment, most of them `// 2026-12-15 (review)`. "Old" means the bug was there before this patch.

## 1. Houses: goods and money

### 1.1 Releasing furniture from a deed destroyed what was inside (old, and new on custom houses)
- Files: `scripts/include/furnituredeed.inc` (new), `pkg/multis/customhousing/include/house.inc` UnlockItem, `pkg/multis/house/multiSign/use.src` and `control.src`, `pkg/multis/staticHousing/lockunlock.src` and `sign/control.src`, `pkg/items/deed/commands/player/redeed.src`
- Was: six copies. Release deleted the chest with its contents and forgot the maker, quality, name and picture. `.redeed` destroyed the furniture before it made the deed, so a full backpack lost both. It skipped anything in the chest with another lock id (a locked box, another chest's key) and then destroyed it.
- Now: one function, `FurnitureToDeed`. It reserves the parts, refuses while something is inside (release) or moves the contents to the backpack (`.redeed`), makes the deed, then removes the furniture. If any step fails, nothing is lost.
- **Players:** "There is something inside. Empty it first." A dyed carpet keeps its colour.

### 1.2 A deed was used up for furniture with a missing piece (old)
- File: `pkg/items/deed/deed/use.src`
- Was: the clean-up stood in an `elseif` that could never run.
- Now: the pieces are removed and the deed stays. Also: a co-owner using the last lockdown during "Is this placed to your liking?" no longer leaves a loose piece, and a restart during that question no longer leaves both the furniture and the deed.

### 1.3 Custom houses: wrong bill for the first design (new)
- Files: `pkg/multis/customhousing/include/housefixtures.inc`, `scripts/customhousedeed.src`, `scripts/misc/customhousecommit.src`
- Was: the number of tiles that come with a foundation was a formula that is right for 14 of the 104 sizes. An 11x7 plot was billed 2,000 gold for an unchanged house.
- Now: counted from the house itself. Tiles that staff commit no longer raise the demolition refund.

### 1.4 A sold guild house stayed open to the seller (old)
- Files: `pkg/multis/house/include/multihouse_settings.inc` IsActiveGuildHouseMulti, `multiSign/use.src` ChangeHouseOwner, `multiDeed/changeOwner.src`, `pkg/multis/customhousing/include/house.inc` ChangeOwner
- Was: the guild master keeps full rights in the guild house, so after a sale the seller could open the buyer's secure chests. The classic sign also changed the owner on the sign only, not on the house.
- Now: a guild house can't be transferred until the guild picks another one, and both get the new owner. A custom house transferred by staff stops counting for its old owner.
- **Players:** "This is a guild house. The guild has to choose another house first."

### 1.5 House limit could be passed (old)
- Files: `pkg/multis/house/multiDeed/use.src`, `pkg/multis/customhousing/scripts/customhousedeed.src`, `pkg/multis/staticHousing/sign/use.src`
- Now: the limit is checked again after the target cursor or the question. A static house counts from the moment it is paid, not after a 3 second pause.

### 1.6 The new owner has to accept a house (your decision)
- Files: `pkg/multis/house/include/transferconsent.inc` (new), `multiSign/use.src` ChangeHouseOwner, `pkg/multis/customhousing/include/house.inc` ChangeOwner
- Was: a transfer from the sign went through at once, so anybody could fill another player's house limit.
- Now: the new owner is asked and has 60 seconds. Owner, limit and guild house are checked again after the answer. A house deed in a trade needs no question.

## 2. Static houses

### 2.1 Lock down, release, secure and unsecure on the sign never worked (old)
- File: `pkg/multis/staticHousing/sign/use.src` HandleLockUnlockOption
- Was: the script ran "to completion", and the engine refuses a target cursor there. Every button answered "Canceled.". The spoken commands are switched off, so nothing in a static house could be locked down or secured.
- Now: the sign asks for the target and starts the script normally.

### 2.2 Giving up a house (new)
- Files: `include/housereset.inc`, `sign/use.src`, `sign/control.src`, `sign/destroy.src`, `commands/gm/removeStaticDeed.src`
- Opening another house sign stopped the packing halfway and the house stayed "being emptied" until a restart. Fixed.
- If something was in use, the house went on sale with the doors open and those things loose. Now it stays closed, and packing is tried again every two minutes for up to half an hour.
- Two scripts could pack the same house. Now one at a time.
- Goods that had once stood in another house were left behind, because release kept the old house mark. They are packed, and release clears the mark.
- An unsecured chest could get error text as its script name. Fixed.
- Furniture in use could end up both in the house and as a deed. Fixed.
- `nodecay` is cleared when a house goes back on sale.

### 2.3 An old sign window could run a house after it was sold (old)
- Files: `sign/use.src`, `scripts/include/housesigngump.inc`
- Was: a former co-owner with the window still open could change the locks or add a co-owner in the next owner's house.
- Now: all its sign windows close when a house is emptied, and rights are checked again after every click.

### 2.4 House finder (staff)
- Files: `commands/gm/staticDeed.src`, `include/housepanel.inc`
- A sign more than 32 tiles from a corner is refused: nothing that far away finds its house. Changing maps before pressing Done starts again.

## 3. Broodkin, combat and quests (new unless marked)

- **Black hive quest 205 could not be finished** (`quests.cfg`): it asked for the picture number of iron ore, not the item.
- **An element egg could give every unarmed player on the server elemental damage** (`egg.src`): `.weapon` of somebody unarmed is one shared "fists" object (engine). Blood Dance and Zeal had the same risk (`broodabilities.inc`). Bare hands now also count as bare hands on eggs and webs.
- **Eggs never burst when struck with the opposite element** (`eggsmash.src`): `text["WATER"]` gives only "W".
- **After a restart:** the black Matriarch took her changed protections for her own, the Naga Queen and the Zealot got their speed bonus again, and a burrowed monster stayed hidden for ever. Fixed in `broodabilities.inc`.
- The hive bonus no longer overwrites the Insect Lord's strength (`brooddamage.inc`, `brooddeath.src`).
- Zeal and cold blood also stop self-healing (`spellcombatevent.inc`). Withering starts afresh when she was healed above half.
- Striking an immune boss now angers its side. Rocks and rifts spare friends. Digging never follows you into a safe area.
- Monsters removed by a spawner no longer feed a queen or rise as Anlorzen (`death.src`).
- `guardians.cfg`: level 5 treasure maps could call a super boss (Solen hivemind, Naga Queen) after the rework. Those two moved to level 6.
- `equip.cfg`: the guard's gloves had a typing error (old).
- `nameoption.inc`: pets keep their names.
- `warfork_usescript.src`: the Warfork struck players in safe and no-PK areas, the dead and staff (old).

## 4. Spells

- **Several scrolls at once** (`pkg/std/spells/scroll.src`, new): this patch had dropped the wait, so scrolls could be started together and land together. The wait is back.
- **Free spell after a refused wand or song scroll** (`magicwands.src`, `songscroll.src`, old): the "no reagents, no mana" mark stayed for the next spell. It is removed, the wand keeps its charge, and a refused song scroll is not used up.
- The Holy, Earth, Song and Necro books clear the same mark (only reachable with a staff-made book).

## 5. Other

- `spawnpointmanager.src` (new use, old bug): deleting a spawnpoint left its creatures in the world, so the retired barbers would have stayed for good.
- `escrow.inc` (new): a second click on a collected package could open the next package of the same vendor.
- `banwatch.src` (new): a ban added in the same moment could be forgotten.
- `flip.src` (old): `.flip` turned things in other people's packs. Now only what you carry or what lies within 3 tiles.

## 6. Left as it is

- A crash while somebody has the design tool open leaves doors that don't open until the owner opens and closes the tool once. The owner gets a message. The engine offers no way to rebuild them.
- The server checks floor tiles only in the design tool. Walls, doors and roofs from a modified client are not checked.
- Doors and teleporter tiles made in the design tool are free and have no limit.
- A quest kill counts only for whoever lands the last blow, also for the Broodkin bosses (your decision).

## 7. What was read

- All changed scripts and includes, by eight readers, every line of the changed code. Not read line by line, because only the changed parts matter there: the rest of `starteqp.inc`, `itemdata.src` and `areaspawner.inc`, the middle of `footagearrays.inc` (compared by script: same boxes, same results) and the paging-free parts of `craftmenu.inc` (skimmed).
- All changed config files: every block checked by script for structure, double entries, misspelled keys, and whether each monster, item, script, gear set, loot group and spawn name exists. The small ones were also read. The large ones (`npcdesc.cfg`, combat `itemdesc.cfg`, `stealme.cfg`, `nlootgroup.cfg`, `housetiles.cfg`) were not read by eye.
- The fixes themselves were read again by a separate reader.

## 8. Edit sites

| File | Lines |
|---|---|
| `pkg/items/containers/commands/player/flip.src` | 23 |
| `pkg/items/deed/commands/player/redeed.src` | 51, 85, 143 |
| `pkg/items/deed/deed/use.src` | 150, 238, 253, 273 |
| `pkg/items/deed/include/carpet.inc` | 7 |
| `pkg/multis/customhousing/include/house.inc` | 727, 732, 954 |
| `pkg/multis/customhousing/include/housefixtures.inc` | 96 |
| `pkg/multis/customhousing/scripts/customhousedeed.src` | 103, 134 |
| `pkg/multis/house/banwatch.src` | 55 |
| `pkg/multis/house/include/multihouse_settings.inc` | 147 |
| `pkg/multis/house/multiDeed/changeOwner.src` | 33 |
| `pkg/multis/house/multiDeed/use.src` | 72 |
| `pkg/multis/house/multiSign/control.src` | 251 |
| `pkg/multis/house/multiSign/use.src` | 728, 1928 |
| `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src` | 53 |
| `pkg/multis/staticHousing/commands/gm/staticDeed.src` | 80 |
| `pkg/multis/staticHousing/include/housepanel.inc` | 76 |
| `pkg/multis/staticHousing/include/housereset.inc` | 131, 294, 322, 360, 391, 611 |
| `pkg/multis/staticHousing/lockunlock.src` | 80, 270, 386, 637 |
| `pkg/multis/staticHousing/sign/control.src` | 89, 324 |
| `pkg/multis/staticHousing/sign/use.src` | 345, 449, 927, 1131 |
| `pkg/opt/GMItems/warfork_usescript.src` | 37 |
| `pkg/opt/MagicWands/magicwands.src` | 70 |
| `pkg/opt/earth/bookofearth.src` | 114 |
| `pkg/opt/holybook/holybook.src` | 119 |
| `pkg/opt/necro/codexdamnorum.src` | 174 |
| `pkg/opt/songbook/songbook.src` | 111 |
| `pkg/opt/songbook/songscroll.src` | 33 |
| `pkg/opt/spawnpoint/spawnpointmanager.src` | 144 |
| `pkg/std/spells/scroll.src` | 80 |
| `pkg/std/treasuremap/guardians.cfg` | 63 |
| `pkg/systems/playervendor/include/escrow.inc` | 265 |
| `scripts/include/housesigngump.inc` | 27 |
| `scripts/include/housing.inc` | 131 |
| `scripts/misc/customhousecommit.src` | 47 |

## Added after the live run (2026-12-15)

Not in the `.diff` next to this file; see the commit.

- `pkg/multis/customhousing/designhooks.src`: the whole-staircase command (0x0D) of the design tool was not checked. A changed client could have put in any multi with it.
- `pkg/systems/combat/mainhit.src`: returns when the attacker or the target is gone. It printed "Operator * not supported" before; the hit did nothing then either.
- `scripts/include/spelldata.inc` `Resisted`: returns 0 when the caster or the target is gone. Measured against the old version: 0 damage in both, without the error now.
- `scripts/ai/combat/broodabilities.inc`: the Solen egg gets its name set, the picture put "an" in front of it.
- `pkg/opt/quests/config/itemdesc.cfg`: "pair of Terathan Avenger arms" (read "a arms of ...").
