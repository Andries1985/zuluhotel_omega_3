# House, boat and vendor test fixes, patch 3.2.3

Written 2026-12-24. Branch `Patch-3.2.3`. The faults from the Houses and building test round, and the changes the owner chose with them.

**Status: in the working tree, not committed.** All scripts compiled in a copy, 0 errors. Every row below was tried on a test shard with scripted players and passed, see the end. Not looked at in the real client. Backup from before: `D:\Claude Backups\2026-12-24 before housing test faults`. Exact lines: `house-test-fixlog-20261224.diff` (against that backup). `key.inc` and the containers also carry the cargo hold work of the same day, see the developer changelog, section 13.

| Test | File | Was | Now |
|---|---|---|---|
| HB003 | `customhousing/include/housedeed.inc` (new), `house.inc`, `sign.src`, `customhousedeed.src`, `multiDeed/changeOwner.src` | a custom house had no deed in the bank | it has one like a classic house; houses from before get it when the owner opens the sign. Using it makes you the owner, a transfer moves it, demolishing or decay destroys it |
| HB006 | `pkg/items/deed/deed/use.src` | placed furniture was called "... Deed" | the word is left off. The first version named furniture that had no crafted name after an error text; found in the test and fixed |
| HB007 | `playermerchant.src`, `askowner.src` (new) | a vendor heard nothing any more after its price or contact window was closed with a right-click, until the owner logged out | our own window, which answers when closed and closes itself after 60 seconds. "Stop" works with a capital, and a released vendor says where the goods went |
| HB015 | `multiSign/method.src`, `signcommon.inc`, `housing.inc`, containers, secures, `mark.src`, `help.src`, guild files | View, Add and Remove were one permission, so were Recall, Gate To and Gate From | six permissions of their own, for friends and guild ranks. Everybody keeps what they had |
| HB025 | `omegacache_utils.inc`, the three house signs | a second Omega Cache could not be removed while there was anything in the first | only the last one has to be empty |
| HB050 | `boat/boat/use.src` | the boat key had no name | "A boat key" |
| HB043 | `boat/multi/listener.src`, `key.inc` | dry dock left keys behind, and a box locked with the same key was destroyed with its contents | every key to the boat goes, also in secures in the owner's houses, and only keys |
| HB056 | `worldWrap.cfg`, `listener.src` | ships did not sail around the edge of britannia_alt | they do |
| HB059 | `whereboat.src`, `findboat.src` | read a property nothing writes, so "You have no boat" | read `HasBoat`, and name the land |
| HB061 | `curtains/use.src`, `method.src` | one piece at a time, some pieces not at all | a double-click opens or closes the whole curtain |
| HB062 | `pkg/std/tinkering/itemdesc.cfg` | two craftable sconces had no script | they light and go out |
| HB063 | `decoratorpanel.inc` | "Turn Item" was missing for deeded items of one piece | it is there; items of more than one piece still can't be turned |
| HB071 | `signcommon.inc`, the three house signs | no way to choose the picture of the sign | a page with all 64 hanging signs; the sign keeps facing the way it does |
| HB023 | `househeight.inc` (new), `decoratorpanel.inc`, `control.src`, `multiDeed/use.src` | items could be raised 20 at most, or stopped at the top of too low a house box | up to 20 above the floor under the item, never above or through a roof or into the storey above, with something under it. The storey limit came out of the test: an item could be lifted through the ceiling. Placed items stay where they are |
| HB058 | containers `canInsert.src`, `canRemove.src`, `key.inc` | a locked hold had to be unlocked first | whoever carries the boat key can add and take |

**View only.** Such a friend can't take, add, double-click or target anything in a secure container, so crafting from it and casting on its contents are refused too (`packethook.src`, `OnTarget`, added later that day on the owner's word). It needs Remove. Harmless targets such as Item Identification are refused as well. Backup: `D:\Claude Backups\2026-12-24 before secure target check`.

**Tests on the shard, 2026-12-24** (scripts in `_backups/shard-test-tools/test-323-housing`)

| What | Checks passed |
|---|---|
| Player vendors: orders, closed and timed-out windows, release | 31 of 31 |
| Friend permissions, classic house, old permission included | 12 of 12 |
| Friend permissions, sign picture and caches, custom house | 16 of 16 |
| The same in a static house, first picture back when given up | 16 of 16 |
| Guild rank permissions, through the guild window | 8 of 8 |
| Custom house deed: building, use, transfer, demolishing | 12 of 12 |
| Custom house deed: decay | 3 of 3 |
| Sign pictures, classic house | 5 of 5 |
| Two Omega Caches, classic house | 3 of 3 |
| Raising items: tower, workshop, small tower, villa | 15 of 15 |
| `.whereboat`, `.findboat`, four edges of the map, Lost Lands, dry dock keys | 19 of 19 |
| Target clicks into a secure (View only, Remove, owner; inscription, carpentry, Magic Lock), classic house | 29 of 29 |
| The same in a custom house | 16 of 16 |
| The same in a static house | 22 of 22 |
| The same for a guild rank, in a custom house | 16 of 16 |
| Curtains, sconces, Turn Item, placed names, eleven ship types | all passed |

The locked cargo hold (HB058) was tested in another session: 11 of 11.
