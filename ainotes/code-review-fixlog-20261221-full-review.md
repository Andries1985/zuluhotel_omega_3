# Code review fix log, patch 3.2.2: the whole-repo review

Written 2026-12-21. Branch `Patch-3.2.2`. Fixes for the 234 items the owner approved from the full review of the repo (picker page: ids H, M, L, E and O). Left alone by choice: L46, L47, E01, E02, E23.

**Status: edited, compiled in a scratch copy of the repo (1,512 scripts, 0 errors, the same 4 old warnings as before the fixes; the 15 scripts in switched-off packages compile too), and the riskiest part tested with scripts on a separate test shard, 2026-12-21/22. Not tried by a person in the game client, not committed.** Every edit was read a second time by the main session, and a script checked blocks, names, argument counts and includes over the 1,013 programs that use a changed file: 0 new problems.

**Test shard results.** Passed: dart, gas and explosion traps (M53, H13), house transfer and late answers (H15), vendors in houses (H18), overlapping carpets (H02), teleporter kit, blocked building spot, house decay (L15), pets and houses (H43), "all stop" (M31), loaded pets and full backpacks at the trainer (H23, H24, H25), resurrecting another player's pet with the owner online and offline (M32), idle boats and ghosts aboard (M30), dry dock (H22), planks and houses (M29), crustacean traps (M54), fishing from a boat (M55), summoner waves (H36), monster abilities (M41, M42), one set of gear (M43), the Mimic (M44), guards (M45), skill gear after a restart (H40), loot on the 21 monsters (O03). Second round, 2026-12-22: Magic Trap and Magic Lock on another player's pack (H12), stepping ashore on an open beach (M29), a champion spawn over a restart, also with the champion out (H35), logging out while swallowed (L36), the enchanted crooks (M40), new effect weapons (O02), all 12 seeds and the four raw reagents (H28). Beds (M75) failed first, were fixed and then passed. No new script errors in the server console. **Everything not named here was only compiled and read.** The tests are on the Patch 3.2.2 sheet of the test book.

The exact line changes are in `code-review-fixlog-20261221-full-review.diff`, made against a copy of the working tree taken right before the fixes, so it leaves out the owner's own uncommitted 3.2.2 work. (`code-review-fixlog-20261221.md` is the earlier, separate review of the same day.)

**Found on the test shard and fixed 2026-12-22 (the owner said to fix both):**
- **Remorhaz swallow** (`pkg/opt/orcs/swallow.src`). Was: the first acid tick freed and revealed the player after 1 second, because the engine ends paralysis and hiding on any damage. Now: both are set again after each tick, so it holds for its full time. Tested: held 6 seconds, let go when it ends, when the player dies inside and when the player logs out. **Players:** being swallowed really holds you now, so the Remorhaz is harder.
- **New altars** (`champspawns/scripts/oncreate.src`, `rituals/altar/create.src`). Was: with the current pol.exe an item made on the ground has no `.realm` while its CreateScript runs, so a new champion or ritual altar got none of its other pieces, and a champion altar never ran. Now: the building part starts as its own script once the altar stands. Tested with `.createchampionspawn` and with a ritual altar in both directions, removing it too. **Staff:** an altar made while this was broken has to be removed and placed again.

**Not finished:** E09 is partly done, see its section. M49 needed no edit, the daemon build had already fixed it.

Three lines in the diff are not from this review: the `standstill` line in `orcabilities.inc` and two in `npcdesc.cfg`. They are another session's rename of the Fallen Angel's ability word (its other two files are left out).

The same session also added lines dated 2026-12-22 to `spelldata.inc`, `dotempmods.inc`, `processpoisonmod.src` and `fight.inc`. The diff shows those four files as they were tested here, without its lines, so line numbers there can be a few off.

The notes per area were written before the compile, so where one says nothing was compiled, the status above is the newer word.

Every edit in a script carries a comment dated 2026-12-21 and marked "(review)".

## Housing

Nothing was compiled or run in game; every check below is by reading. All edited files are still CRLF and their blocks and brackets balance.

Shared helper: `HouseSign_StillAllowed(sign, who, perm_key := "")` in `scripts/include/housesigngump.inc`. Without a key it asks IsFullHouseManager, with a key HasHousePermission; on 0 it says "You can no longer do that in this house."

### 1. H02 Overlapping carpets turn one carpet deed into many
- Files: `pkg/items/deed/include/carpet.inc` (CreateCarpet)
- Was: after placing, every carpet found on those tiles got the new carpet's piece list and owner.
- Now: only the pieces just made (`the_serials`) get them.
- **Players:** a carpet laid over another no longer turns the lower one into dozens of deeds.
- Check: only caller is carpetDeed/use.src. Carpets that were already retagged in the save still give a deed per piece; not repaired.

### 2. H15 Old house windows keep working after a transfer
- Files: `scripts/include/housesigngump.inc`; `pkg/multis/house/multiSign/use.src`; `pkg/multis/house/multiDeed/changeOwner.src`; `pkg/multis/customhousing/sign.src`, `include/house.inc`; `pkg/multis/staticHousing/sign/use.src`
- Was: rights were read once, before the window; a window, target cursor or question left open still worked for the old owner or a removed co-owner.
- Now: asked again after every reply that changes something. A transfer also closes the sign windows of everybody else (HouseSign_CloseOthers), including the deed transfer.
- **Players:** "You can no longer do that in this house." from an outdated window; open sign windows close when a house changes hands.
- Check: every GFSendGump/Target/YesNo/RequestInput that is followed by a change in the three sign scripts. Classic teleporter pairs are now made after BOTH targets, so a closed window leaves no single teleporter behind.

### 3. H16 Demolishing through an old question
- Files: `pkg/multis/house/multiSign/use.src` (demolish, ChangeHouseOwner, ChangeLocks)
- Was: the owner was not asked again after the "are you sure" and Omega Cache questions.
- Now: owner checked at the top of demolish and again after the cache question; a transfer is refused when the giver is no longer the owner; ChangeLocks got the sign as a third argument and checks after the target.
- Check: ChangeLocks has one caller, updated.

### 4. H17 Same re-check in the custom and static signs
- Files: `pkg/multis/customhousing/sign.src`, `include/house.inc` (ChangeOwner, LockdownItem, UnlockItem, SecureItem, UnsecureItem); `pkg/multis/staticHousing/sign/use.src`
- Was / Now: as H15. The custom house redeed asks for the owner before MakeADeed and again after the price question.
- Check: house.inc now includes housesigngump; its includers (sign.src, signcontrol.src, decaywatcher.src, customhousedeed.src) already use uo and os, and none of them has a clashing name.

### 5. H18 Vendor in someone else's house
- Files: `pkg/systems/playervendor/vendordeed.src`
- Was: no house check, and player vendors could stack on one tile.
- Now: inside a house only the owner, a co-owner or staff (level 3+) may place one. A second player vendor on the same tile is refused.
- **Players:** friends and guild members can no longer place a vendor in a house either. Outside houses, on boats and in static houses for sale nothing changes.
- Check: FindHouseAtSpot and IsCowner (include/housetravel) handle classic, custom and static signs. The vendor check is same tile only, because the existing 1-tile search would have forbidden vendors side by side. Vendors already standing in strangers' houses stay.

### 6. H20 Releasing a house teleporter gave a free secure
- Files: `pkg/multis/house/multiSign/use.src` (HandleLockdownRelease); `pkg/multis/staticHousing/lockunlock.src` (HouseSecureReleaseContainer, same fault)
- Was: "Set access" marks a teleporter "secure", so it could be released as a secure.
- Now: 0x15000 is refused in both places.
- Check: custom houses need their own marks ("secured"/"lockeddown"), which teleporters never carry. Teleporters already released and carried off are not found again.

### 7. H21 Released secure chest never opens again (static)
- Files: `pkg/multis/staticHousing/lockunlock.src` (HouseSecureReleaseContainer, both release branches)
- Was: `usescript` was only reset when "oldscript" had a value, and it never had one.
- Now: set to the kept script or "" on release; the branch for a secure of a vanished house does the same and clears oldscript/boxserial.
- **Players:** a chest released from now on opens normally.
- Check: owner's decision, no repair of old chests. Securing such a chest again and releasing it does cure it.

### 8. H42 House placement search holds up the server
- Files: `pkg/multis/house/include/placement.inc`; `pkg/multis/house/multiDeed/use.src`
- Was: up to 440 spots inside set_critical(1); for each, all regions read twice and everything in 51x51 listed.
- Now: cities/dungeons near the search area and the two blocking item types are listed once and passed in. The search is not critical; each try at a spot is, and it stays critical once the house stands until the deed is finished. Just before each try the house cap, the player and the deed in the backpack are checked again. Both keys and the built deed are reserved during the search.
- Check: same spots, same order, same rules. GetHousePlacementBlock has two calling scripts; the custom house deed uses the defaults and behaves the same. Removed IsHousePlacementBlockedByRegionType / ...NearbySpecialObjects (no other caller). Critical is off on every failed return. If both blocking items are near, the message is now always the Anti-House one. Within 25 tiles of the map's west or north edge the item check now works (the engine refused the box before).

### 9. M17 Co-owner who is also a friend
- Files: `pkg/multis/house/multiSign/use.src` (main sign gump)
- Was: a co-owner on the friend list got the friend's actions only.
- Now: IsFullHouseManager decides; the friend block is only for friends who don't manage.
- Check: the static sign already did this; custom uses IsFullHouseManager.

### 10. M18 Offline players can't be taken off lists
- Files: `pkg/multis/house/multiSign/use.src` (DeleteFriend, DeleteBan, DeleteCoowner)
- Now: looked up with SYSFIND_SEARCH_OFFLINE_MOBILES, which finds online players too (engine checked).

### 11. M19 Bank key after a deed transfer
- Files: `pkg/multis/house/multiDeed/changeOwner.src`
- Now: the bank key gets the new lock id (`bank_key.SetLockId(new_lock_id)`), and open sign windows are closed.

### 12. M20 Banned co-owner stays co-owner (static)
- Files: `pkg/multis/staticHousing/sign/use.src` (addenemy)
- Was: co-owners are also on the friend list, and only that half was removed.
- Now: both are removed; only the owner, a co-owner or staff can ban a co-owner. The removal comes before the "already banned" answer, so banning again repairs somebody left half banned.
- Check: the same slip in sign/control.src housebanning is dead code (speech command commented out), left alone.

### 13. M21 Locked-down containers stay usable (static)
- Files: `pkg/multis/staticHousing/lockunlock.src` (HouseLockUnlockItem)
- Was: tested whether the item lies IN a container, so the refusal never ran.
- Now: any container except a spellbook is refused with the existing "Wish to secure it instead". Items inside a bag: "Put it down in your house first."
- **Players:** in static houses a chest or bag, full or EMPTY, can no longer be locked down, only secured.
- Check: **differs from the old idea.** That code swapped an empty container for a lookalike and destroyed the original, losing maker, quality and properties, so I removed the swap instead of switching it on. Chests already locked down stay as they are and can be released. Classic and custom houses still allow containers as lockdowns (not part of this item).

### 14. M22 Addon deeds built at height 0 (static)
- Files: `scripts/include/housing.inc` (GetHouseZoneBaseZLevel)
- Was: `return` inside the loop, so only the first part of the house counted.
- Now: every part is looked at; the start value is the target's own height instead of 0.
- Check: one caller, deed/use.src.

### 15. M25 Secured bookshelf
- Files: `pkg/items/containers/bookshelf/canRemove.src`, `canInsert.src`
- Now: both have the house-secure check of the normal containers; script moves and staff pass as there.

### 16. M26 Neighbour's house teleporter
- Files: `pkg/items/houseExtras/hteleporter/teleporterFunctions.src`
- Was: owner test on the house you stand in.
- Now: on the teleporter's own sign ("signserial"), or the house at its spot when it names none; asked again after each window.
- Check: SetAccess now also writes that sign's serial.

### 17. M27 One kit, two pairs
- Files: `pkg/items/houseExtras/hteleporter/houseTeleporterKit.src`
- Now: the kit is reserved for the whole placement and looked for in the backpack again before the second teleporter; if it is gone the first one is removed.
- Check: the engine frees a reserved item when the script ends, and the reserving script may destroy it.

### 18. M28 Free courtyard carpets
- Files: `pkg/items/deed/include/carpet.inc`
- Now: a lockdown is always taken when there is a house.
- Check: carpets already placed for free still give one back when released (the count stops at the maximum).

### 19. M75 Every bed is broken
- Files: `pkg/items/beds/bed/use.src`, `pkg/items/beds/config/itemdesc.cfg` (12 new blocks, LargeBedPart9 to 20)
- Now: all six functions read "OtherItems". One comment at the first of them.
- Second part, found on the test shard 2026-12-21: double-clicking still did nothing, because the pieces that started the script were not the ones it knew. Now every piece of the three large beds and the small bed starts it and is known to it. Needs a server restart (itemdesc).
- **Players:** double-clicking a deed-placed bed, on any part of it, changes how it looks.
- Tested: small bed and all three large beds, both directions.

### 20. L15 Classic house decay leaves teleporters and vendors
- Files: `pkg/multis/house/multiSign/control.src` (demolish)
- Now: vendors are told to close and house teleporters are removed with their partner, as for a custom house.
- Check: new include `:houseExtras:settings`, no name clash. A partner destroyed earlier in the list is skipped.

### 21. L17 Keys on a key ring
- Files: `pkg/items/keys/keyRing/use.src`
- Now: a targeted key is handled before the "lockable" test, and only when it is in your own backpack.

### 22. L19 Offline ban removal (custom)
- Files: `pkg/multis/customhousing/sign.src` (DeleteBan)
- Now: finds offline players.

### 23. L20 Passer-by migrates the lock ids (custom)
- Files: `pkg/multis/customhousing/include/house.inc` (MigrateCustomHouseLockIds)
- Now: runs only when the owner (any character on the account) clicks.
- Check: the review said "house manager"; a co-owner or staff member clicking first would have stranded the owner's keys in the same way, so I made it the owner. "Change the locks" still works on a sign that has not been migrated.

### 24. E07 Locked doors pause per item
- Files: `pkg/items/keys/include/key.inc` (KP_HasKeyForLock)
- Now: the 5 ms sleep per item is gone.

### 25. E08 Opening a bag searches for a house sign
- Files: `pkg/items/containers/backPack/use.src` (ContainerIsSecured); `scripts/include/housing.inc` (GetHouseSign)
- Now: the sign is only looked for when the container is secured. GetHouseSign lists items only, same 65x65 tiles at every height, and builds its list of sign types once.
- Check: callers backPack, carpetDeed, deed/use, decoratorpanel, .house, staticHousing/logon, IsInHouse: all just use the returned sign. Engine: both lists walk the items in the same order. FindHouseForLocation in the same file still lists everything; not part of this item.

### 26. E19 Static house upkeep per spoken line
- Files: `pkg/multis/staticHousing/sign/control.src` (main loop)
- Now: upkeep only every 2 minutes; speech is handled as before and can't postpone it.
- Check: the queue is still emptied after each line, as before; the owner speaking still refreshes the house (handle_speech).

## Crafting, traps and bulk orders

All checks are by reading only. Nothing was compiled or run.

### 27. H05 Omega Cache materials never used up
- Files: `scripts/include/resourcemanager.inc` (ConsumeFromCache call in ConsumeResource), `pkg/std/cooking/cooking.src`
- Was: cooking and inscription counted cache stock, but the consume step used the handle on their request, which is 0, instead of the store the count had found. Nothing was taken, and cooking ignored the result.
- Now: the consume step takes from the store that was counted (`res.dataFileHandle`). Cooking stops at the first ingredient it could not take and makes no food. Inscription needed no edit: it already checks the result.
- **Players:** food and scrolls made from cache materials now use those materials up.
- Check: read both callers and the request structs they build. If a cooking recipe has several ingredients and a later one cannot be taken, the earlier ones are already spent (as before; there is no refund path).

### 28. M05 Fletching Machine takes logs and makes nothing
- Files: `scripts/include/resourcemanager.inc` (HasCraftingResources, new AddCraftNeed / CraftNeedIsMet), `pkg/systems/crafting/include/craftmenu.inc` (Make Max, new CraftMenu_AddUpSlot)
- Was: two slots of the same log were each checked alone.
- Now: amounts for the same material are added up before the check, and Make Max divides by the sum.
- **Players:** the machine is refused up front when there aren't enough logs for both lots.
- Check: 0x9C2E is the only recipe with two slots of one material. Edge without loss: when the two slots' stock is split over two cache variants of one log, the check can refuse although the total suffices.

### 29. M06 Open craft window keeps using a house cache
- Files: `pkg/systems/crafting/include/craftmenu.inc` (new CraftMenu_RefreshAccess), `scripts/include/resourcemanager.inc` (SelectMaterialFromList)
- Was: cache access was looked up once, when the window opened.
- Now: it is looked up again after each click.
- **Players:** walking away, or losing access, ends the use of that cache.
- Check: read the click paths of the menu and the material list. `multicraft.inc` and `craftingfunctions.inc` needed no change.

### 30. E09 PARTLY DONE Backpack walks per craft
- Files: `scripts/include/resourcemanager.inc` (HasCraftingResources, GetCacheStock split out)
- Was: one full backpack walk per material in the check.
- Now: one walk for all materials in the check, same answers.
- Left out on purpose:
  - Passing the counted stacks on to ConsumeResource: stacks are not reserved, so the count can be old by then.
  - Swapping in the engine's FindSubstance: it skips reserved items, so results would differ.
  - The autoloop condition and ExtendResourceLease walks: there are Sleeps in between, so they must count again.

### 31. E10 Blacksmith menu walks and lookups
- Files: `pkg/systems/crafting/include/craftmenu.inc`
- Now: the by-quality count runs only for logs and ingots (it always gave zero for the rest), and each recipe is looked up once into `element`.
- Check: every replaced `cfg[key].X` reads the same key, and the menu content is unchanged.

### 32. L10 Forged window button selects a hidden recipe
- Files: `pkg/systems/crafting/include/craftmenu.inc` (ShowCategoryGump)
- Now: it only returns buttons that were really shown.

### 33. H10 Salvage Station destroys traded items
- Files: `pkg/std/salvage/salvage.src` (DoSalvageOne, SalvageAll text), `scripts/include/itemutil.inc` (new IsInOwnPack, CreateInPackOrAtFeet)
- Was: the list was made before the "How many loops?" prompt and never checked again.
- Now: each item must be in your own backpack (nested bags count) and not owner-bound when its turn comes. It is reserved, checked again after the pause, destroyed first, and then the materials are made. With a full pack they fall at your feet.
- **Players:** traded, dropped or worn items are left alone and counted as "couldn't be salvaged".
- Check: a worn item's container is the wearer, so it never counts as "in the pack". The reservation ends with the script.

### 34. M08 Coin melting accepts other people's coins
- Files: `pkg/std/blacksmithy/meltdown.src` (program, MeltCoinsToIngot)
- Now: coins must be in your backpack at targeting and again after the pause, and there are no ingots unless the coins were taken.
- **Players:** "Those coins have to be in your backpack."

### 35. M09 Bulk smelt and unstitch destroy sold items
- Files: `pkg/std/blacksmithy/meltdown.src`, `pkg/std/tailoring/unstitch.src`
- Now: own-pack check at targeting, at each item's turn and after the pause. The item is destroyed first, then the material is made. Worn gear is refused, as decided.
- **Players:** worn or sold items are never smelted or unstitched. An item skipped this way still uses one of the chosen loops.
- Check: `unstitch.src` gets itemutil through classes.inc.

### 36. M77 Batch gets harder with every item
- Files: same two files
- Now: the difficulty starts from 60 for every item.
- **Players:** the tenth item is as easy as the first.

### 37. M10 GM items can be refined
- Files: `pkg/opt/crafterboost/refiningitem.src`
- Now: the check reads `IsGMItem`, the real spelling. Loot and artifacts stay refused, and no "crafted" test was added.
- **Players:** GM items can't be refined.

### 38. H27 Refining a damaged item sets it to 0 hit points
- Files: `pkg/opt/crafterboost/refiningitem.src`
- Now: `CDbl(item.hp)/item.maxhp`.
- **Players:** a damaged item keeps its share of hit points.

### 39. H26 Part assembly uses the whole stack
- Files: `pkg/std/tinkering/tinkeringfunctions.inc` (TryToMakeComplex), `pkg/std/carpentry/carpentry.src` (TryToCreateKeg, keg and barrel)
- Was: DestroyItem on whole stacks.
- Now: one of each part is taken, once, before the skill roll. Quality, colour and type are read before the take. The second tinkering part is reserved during the work.
- **Players:** 20 gears make 20 axles. A failed roll still costs one set, as before.
- Check: every exit after the take is a skill failure or a creation error, and nothing is charged twice.

### 40. H13 "Set a Trap" on other people's chests
- Files: new `pkg/std/traps/include/canSetTrap.inc` (CanSetTrapHere, moved out of setTrap.src), `pkg/std/traps/trapScripts/setTrap.src`, `pkg/std/tinkering/tinkeringfunctions.inc` (SetTrap)
- Now: tinkering uses the same house check as the trap items, plus a reach of 2 tiles, before the trap item is taken. The shared check also covers a chest locked down in a static house, which has only the sign's serial.
- **Players:** you can't trap or blow up a chest in someone else's house.
- Check: the new file is CRLF. The 1 in 5 failure that destroys your own chest is unchanged (design).

### 41. L25 "Set a Trap" uses two potions
- Files: `pkg/std/tinkering/tinkeringfunctions.inc`
- Now: the second take on success is gone.

### 42. M53 Dart, gas and explosion traps never go off
- Files: `pkg/items/containers/container/use.src`, `pkg/items/containers/backPack/use.src`, `pkg/std/traps/trapScripts/setTrap.src` (new OpensThroughTrapCheck)
- Now: the RunTraps branch in both use scripts is switched back on. The first double-click springs the trap, the next one opens the container. Containers whose own script never runs traps are refused, so the item isn't wasted.
- **Players:** the trap items work. Containers trapped earlier, when it did nothing, will now go off once.
- **Staff:** `.trap` works again.
- Check: for an untrapped container RunTraps returns 0. That relies on two errors comparing equal, confirmed in the engine's berror.cpp.

### 43. H12 Magic Trap and Magic Lock on another player's pack
- Files: `pkg/std/spells/magictrap.src`, `pkg/std/spells/magiclock.src`
- Now: the spell walks up to the outermost holder and refuses if that is another mobile: "That belongs to someone else!"
- **Players:** this also refuses your own pack animal's pack. Ground containers work as before.
- Not covered: Magic Trap can still be cast by a visitor on a chest locked down in a static house. Magic Lock refuses that. The item text only asks for worn or carried containers.

### 44. H28 Farming seeds and reagents eaten for nothing
- Files: `pkg/opt/farming/seed.src`, `pkg/opt/farming/clean.src`
- Was: both read `::itemdesc`, where the farming keys don't exist.
- Now: both read `:farming:itemdesc`. A seed is kept when it has no plant type or something already lies on the tile. A reagent is used only when the product was made.
- **Players:** seeds grow and reagents give their product. New messages: "Something is already there." and "Your backpack is full."
- Check: two seeds planted on one tile within the same second can still both grow.

### 45. L68 Beehive harvested by several at once
- Files: `pkg/opt/farming/gethoney.src`
- Now: wax and honey are read again on every pass, with no pause before they are written. It stops when the hive is gone or empty.

### 46. L27 Milling without taking the grain
- Files: `pkg/std/cooking/grinding.src`
- Now: it takes from a stack that holds the whole amount, and gives no flour if there is none.
- Check: the item text says SubtractAmount fails on a small stack. In the engine it uses the stack up and returns 1. The fault is real either way, and the fix covers both.

### 47. L26 Runebook rune list overwritten at server start
- Files: `pkg/std/runebook/runeconversion.src` (ProcessShilohenConversion)
- Now: a book that already has `RuneDefs` is skipped.

### 48. M11 Bows can't fill a bulk order that asks for a material
- Files: `pkg/std/bowcraft/bowcraft.src` (CraftLogRecipe), `pkg/std/salvage/salvage.src`
- Now: the bow records its wood in `CraftedWith`. Salvage looks the wood up in carpentry.cfg, otherwise bows would have salvaged into nameless wood at the wrong difficulty.
- **Players:** new bows fill material orders. Bows made before this carry no wood and can't (see H41).

### 49. H41 Last item sets the whole small order's reward
- Files: `pkg/std/bulkorders/bulkorder_matching.inc`, `pkg/std/bulkorders/bulkorderdeed.src`
- Now: items with no recorded material are refused for crafts that use materials (not Inscription). The first item sets the material and later ones must match. The material can't be changed once items are in.
- **Players:** loot or old items without a material can't be handed in. Orders already half filled with such items keep "none" and pay as the plainest.

### 50. M12 Large slots that can never be filled
- Files: `pkg/std/bulkorders/bulkorder_matching.inc`
- Now: the slot is compared recipe with recipe, so items made as deeds fit.

### 51. M13 Large orders ask for impossible materials
- Files: `pkg/std/bulkorders/bulkorder.inc` (BOD_OrderFamily, BOD_MaterialInFamily, BOD_MaterialChoices, BOD_PickMaterial), `bulkorder_generation.inc`, `bulkorder_matching.inc`, `bulkorderdeed.src`
- Now: the material comes only from the family all recipes in the order share. Mixed sets ask for none and accept any.
- **Players:** mixed sets (for example Tools A, Vessel Set A/B, Display Set, Arcane Sundries) ask for no material, and their fame and karma are the minimum. Gold still follows the small orders.

### 52. M14 Exceptional asked where it can't be
- Files: `pkg/std/bulkorders/bulkorder.inc` (BOD_CanBeExceptional), `bulkorder_generation.inc`
- Now: exceptional is only rolled for items that can be exceptional.

### 53. M15 Large orders with items no small order gives
- Files: `pkg/std/bulkorders/bulkorder_templates.cfg`
- Now: entries removed, no recipe invented: 0x0B35, 0x0B40, 0x0B70 (Table Set, 2 left), 0x0e77 (Small Tables and Barrels, 3 left), 0x154d (Futons and Vats, 2 left), 0x1820 (Symbol Set I, 5 left).
- Check: a read-only script confirmed every remaining template item is a recipe.

### 54. M16 Daily limit can be passed
- Files: `pkg/std/bulkorders/bulkorder_generation.inc` (BOD_RecordIssuance, BOD_CancelIssuance)
- Now: the order is counted right after the limit check, and taken off again on both failure paths.

### 55. E28 One pause per recipe
- Files: `pkg/std/bulkorders/bulkorder.inc`, `bulkorder_generation.inc`
- Now: the per-key pauses in the request loops are gone. The loops stay far below the runaway limit in pol.cfg (500000). The book's filter page still has its pause (not part of a request).

### 56. L24 Bulk order book stops after about 100 page turns
- Files: `pkg/std/bulkorders/bulkorderbook.src`
- Now: the window function returns the next page and the program loops, instead of calling itself.

### 57. L28 Bulk order debug printing left on
- Files: `pkg/std/bulkorders/bulkorder.inc`
- Now: `BOD_DEBUG_ENABLED` is 0.

#### For the owner to know
- Bulk orders already issued with an impossible material, an impossible exceptional demand or a removed template item stay impossible. Only new orders are right.

#### Seen, not fixed
- Salvaging tinkering items looks materials up in tinker.cfg, which has none: about 1 nameless raw material back. Same root as the bow case.
- `pkg/std/runebook/runicatlas.src:95,209`: same self-calling window as L24.
- `::itemdesc` is also read in `scripts/ai/merchant.src:655,745`, `scripts/control/applyhitscript.src:10` and `pkg/std/tasteid/tasteid.src:20`. Not checked whether it is wrong there.
- Tinkering part assembly: when the product joins an existing stack, that stack's quality, colour and name are rewritten.
- Bulk smelt and unstitch don't check `ownerserial` on other items with the same name (only on the one targeted), and they return without AutoLoop_finish at the end of the list.

## Staff tools and accounts

### 58. H01 Move commands no longer copy a stack that is in use
- Files: `scripts/include/canstack.inc` (new `MergeStackAmount`), `scripts/textcmd/player/move.src`, `movebag.src`, `movebankcoin.src` (`MoveConsolidated`)
- Was: `AddAmount` + `SubtractAmount` with neither result read. A reserved source gave a free copy; a busy or full target lost the stack.
- Now: `MergeStackAmount(item, carrier, amount)` reserves both stacks, re-reads the source amount, adds, then takes; if the take fails the add is taken back. Both are released again on every path. If a merge is refused the stack is moved as its own stack instead, and that is refused by the engine when the stack is in use, so it simply stays where it is.
- **Players:** .move, .movebag and .movebankcoin can't double a stack any more, and can't lose one when the target bag is too full.
- Check: engine `uomod.cpp` (AddAmount, SubtractAmount, ReserveItem, ReleaseItem, MoveItemToContainer) read. Whole merge, partial merge (top up, rest moved; rest stays in the old bag if the move fails), full bag, reserved source, reserved target, lifted source all walked. The release after each merge is needed: a stack that stays reserved could not take the next one if the shard engine has `.inuse` (CanStack tests it; upstream has no such member).

### 59. H14 Bags are checked again after the Yes
- Files: `move.src`, `movebag.src`, `movebankcoin.src` (program)
- Was: checked before the Yes/No window only.
- Now: both the source and the target are checked again after Yes (backpack, or the same bank box/vault), same messages as before. `.move` also re-reads which bag the picked item is in now.
- **Players:** pressing Yes after giving the bag away or storing it moves nothing.
- Check: a destroyed or traded bag fails InBackpack / InStorageBox. The checks return before `#FastLooting` is set.

### 60. H39 One IP ban list
- Files: `scripts/include/ipban.inc` (`IPBAN_DATAFILE`, new `IPBan_GetList`, `IPBan_TakeOver`, `IPBan_IsBanned`), `pkg/opt/ipban/textcmd/admin/ipban.src`, `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` (`PnlBanIP`)
- Was: "bannedips" without a package = three files (one per package, one for the login scripts).
- Now: all three open `:ipban:bannedips` (the file .ipban always wrote) through `IPBan_GetList()`. On each opening, bans still in `:adminpanel:bannedips` or `::bannedips` are moved over (erased from the old file, so a lifted ban can't come back). An existing entry is not overwritten.
- **Staff:** IP bans work at login. Every ban already on the list starts to count, also very old ones on one exact address, which never matched before October. Look through `.ipban` once after the update.
- Check: engine `datastore.cpp` read for the name rule; no other user of the file. If the list can't be opened, the login check lets everybody in, as before. Nothing under data/ touched. Staff on a banned address are refused too (as designed in October, not changed).

### 61. L13 Login block is final
- Files: `pkg/systems/accounts/hook/onLogin.src` (`LoginHook`), `scripts/start.src`
- Was: message sent, then `return 0`, so the core logged them in; start.src started a script that does not exist.
- Now: `return RefuseLogin(connection, 8)`, except for accounts with staff access (otherwise nobody could switch it off). start.src clears the flag instead of starting the missing script.
- **Staff:** the global property `blockLogin`, set by hand, now really keeps players out until it is removed or the server restarts.
- Check: `ACCT_AccountHasStaffAccess` takes an account name and returns 0 for an unknown one. The flag is saved with the world; the clear at start is what stops a forgotten one from locking the shard. The game-login packet (0x91) does not look at the flag; not changed.

### 62. M68 Macro check
- Files: `pkg/opt/roleplaying/textcmd/coun/macrotest.src`
- Was: any end of the window, a dropped connection included, counted as an answer.
- Now: only the OKAY button. Otherwise staff are told the player dropped the connection without answering, and `starttime` stays for macrotimer.
- **Staff:** a player who closes the client during a check is reported, not cleared.
- Check: button returns 1. Logging back in still clears `starttime` (reconnect.src:55, playermanager.src:125), so the timer then stays silent; that is why the message is sent at once.

### 63. M72 .globalnoloot ends on time
- Files: `pkg/opt/loot/antiloot.inc`, `scripts/control/can_remove_container.src`, `pkg/packethooks/doubleclick/doubleclick.src`, `pkg/systems/npcpanel/textcmd/coun/npcpanel.src` (2 places), `scripts/textcmd/admin/globalnoloot.src`
- Was: the property only had to exist.
- Now: every reader compares the stored end time with `ReadGameClock()`; an old leftover counts as off, also for the command's on/off switch.
- **Players:** looting opens again when the period is over, also after a restart. After a restart there is no "removed" broadcast.
- Check: all users of GlobalNoLoot changed.

### 64. L66 .rc and chat bans
- Files: `pkg/opt/roleplaying/textcmd/player/rc.src`
- Now: the same two bans as .chat (`SilenceOpts` entry 2, `chatbanned`) plus a squelched character.
- **Players:** a chat-banned or silenced RPer can't use .rc.

### 65. M73 Cancelling a skill edit in .info
- Files: `scripts/textcmd/seer/info.src` (`EditSkill`)
- Now: the typed answer is tested before `CInt`; ESC or an empty answer stops. A typed 0 still sets 0.
- **Staff:** ESC really cancels.
- Check: engine returns 0 on cancel and a string otherwise; the string "0" is true.

### 66. L85 Freeze and move in .info need level 4 for players
- Files: `scripts/textcmd/seer/info.src` (new `InfoMayMove`; buttons 17 Freeze, 23 Summon, 35 Summon in a cage, Send in the go menu)
- Was: any seer could do these to a player.
- Now: below level 4 only on NPCs, with a message and a log line. Same levels as .freeze, .teleto, .summon and the panel's Freeze/Summon/Cage.
- **Staff:** seers AND GMs (level 3) can no longer freeze, summon, cage or send players through .info.
- Check: Unfreeze stays open to all (the panel has it at level 1). The x/y/z boxes (EditStat, level 3 and up) can still move a player; not changed.

### 67. L87 Guild button in .info
- Files: `scripts/textcmd/seer/info.src`
- Now: blanks layout 12 and 13 (guild button and text) instead of 13 and 14; the rename-prefix button stays.

### 68. L88 12th line of account notes
- Files: `scripts/textcmd/coun/notes.src`, `scripts/textcmd/seer/info.src`
- Now: both loops read entries 2 to 13.
- Check: text beyond 12 lines is still cut to "..." when the window is saved; that needs a bigger window, not done.

### 69. M76 Name check reads all 7 slots
- Files: `scripts/include/NameChecker.inc`
- Now: `until(i > 7)`.
- **Players:** a name used in slot 6 or 7 counts as taken. If two characters already share a name that way, the first of them to log in gets the rename prompt.

### 70. L81 Rank rule in .changename, .changesex, .silence
- Files: `scripts/textcmd/gm/changename.src`, `changesex.src`, `silence.src`
- Now: `AP_RankAllows` as in the panel. .changename and .changesex on yourself still work.
- **Staff:** no effect on staff of your own level or higher (level 5 excepted).

### 71. L04 Staff rank over the whole account
- Files: `pkg/systems/adminpanel/include/adminactions.inc` (new `AP_AccountLevel`), `pkg/systems/adminpanel/textcmd/coun/adminpanel.src` (`PnlActBlocked`), `scripts/textcmd/admin/resetpw.src`
- Now: reset password, ban, IP ban and Discord ID look at the highest level on the account (default level and all 7 characters). The typed .resetpw has the same rule; your own account stays allowed.
- **Staff:** level 4 can't take over a level 4 or 5 account through one of its player characters.
- Check: `PnlActBlocked` runs when drawing and again on the click. The typed .setdiscord has no rank check either; not in this item, not changed.

### 72. L01 Multiplier windows
- Files: `pkg/systems/attributes/textcmd/admin/setglobalmultipliers.src`, `setplayermultipliers.src`
- Now: `if( !keyret ) return;` before anything is saved.
- Check: engine returns 0 for a dropped client and an error for a window that can't open; both are false. A normal close still brings the text back and saves as before.

### 73. L03 Poison history
- Files: `scripts/include/dotempmods.inc` (`SetPoison`), `pkg/opt/summoning/processpoisonmod.src`
- Now: written where the poisoning lands (fresh, or stronger than the one running), next to the kill credit.
- **Staff:** the panel no longer lists blocked poisonings, nor repeats that changed nothing. The level shown is the one that was applied.
- Check: processpoisonmod gets `RecordCharacterPoisoning` through dotempmods.inc.

### 74. L06 "Remove all" in the test bed window
- Files: `pkg/opt/testbed/include/testbedmenu.inc` (`TC_Remove`, `TBM_RemoveAll`)
- Now: TC_Remove returns -1 when another build or remove is running; the window then says so.
- Check: only other caller is `.testbed remove`, which passes the number on as the program result and nobody reads it.

### 75. L08 .areas last area of a full page
- Files: `pkg/opt/areas/textcmd/admin/areas.src` (4 places: the list, SetPageValues, ApplyPageCheckboxesToArrays, the debug print)
- Now: a page starts at `(page-1)*perpage+1`, so every page has 11 rows and saving a page touches exactly the rows it shows.
- **Staff:** the Ter Mur area (row 55) can be edited.

### 76. L14 restartCheatCount
- Files: `pkg/systems/onlineCount/commands/dev/restartCheatCount.src`
- Now: kills only when the process exists, then always starts.

### 77. L16 .whereboat
- Files: `pkg/multis/boat/commands/gm/whereBoat.src`
- Now: reads (and, for a boat that is gone, clears) the target's `HasBoat`, and stops after "has no boat".
- Check: engine finds boats by serial without a flag, so the clear can't hit a boat that exists.

### 78. L18 .wipestoragearea — PLEASE LOOK AT THIS ONE
- Files: `pkg/items/containers/commands/test/wipestoragearea.src`
- Was: walked the letters of the name; destroyed nothing, told everybody the area was wiped.
- Now: it really destroys every box of the chosen area with its contents, tells the user how many, and logs and broadcasts only when something was destroyed. The confirm window has "Yes, wipe it" / "No" (the Yes button was labelled "30").
- **Staff:** THE COMMAND IS LIVE NOW. "World Bank" in its list means every player's bank box. Level 5 folder (test). If that is not wanted, delete the command instead (the reviewer's other option).
- Check: same collect-then-destroy pattern as storageSweep.inc; engine `storage.cpp` read.

### 79. L64 .editcharacter keeps the tenths
- Files: `pkg/opt/alryc/textcmd/test/editcharacter.src`
- Now: a skill is written only when its box differs from what the window showed.

### 80. L70 Loot lottery settings on spawned creatures
- Files: `pkg/opt/lootlottery/include/lootlottery.inc` (`CopyLottery`)
- Now: LottoSingle and LottoLootBag are copied when set.
- **Players:** creatures from a spawnpoint with "Single Winner" or "Loot in a Bag" ticked now follow it (with the bag, the corpse has no loot of its own: death.src).

### 81. L84 .gcmds
- Files: `scripts/textcmd/admin/gcmds.src`
- Now: `.mazegate` can be granted; the failure line goes to the person granting and has no phone number.

### 82. L89 ReportText flags
- Files: `pkg/utils/security/include/report.inc`
- Now: each flag has its own `if`. The only combined use is the automatic account creation line, which now also reaches log/accounts.log.

### 83. L90 .equip with a creature
- Files: `scripts/textcmd/admin/equip.src` (`MountNPC`)
- Now: the rider must be a mobile, not the creature itself and not mounted already. The mount piece is put on first; if that fails it is removed and the creature stays alive.

### 84. M69 .iteminfo GM Counterpart
- Files: `scripts/textcmd/gm/iteminfo.src` (`ChangeToGMCounterpart`, main loop)
- Now: the new item is made first; if that fails the original is kept and staff are told. If the original can't be destroyed (in use), the new one is removed again. A worn item: new one in the backpack, old one destroyed (its unequip script runs), new one equipped; if it can't be equipped it stays in the backpack and staff are told. The window closes when the item no longer exists.
- **Staff:** a full container must have one free place first.
- Check: worn / container / ground paths walked; engine DestroyItem, EquipItem read.

### 85. M70 .iteminfo on a worn item
- Files: `scripts/textcmd/gm/iteminfo.src` (`WornEditRefused`, called in the main loop; Create Stack and Dupe)
- Now: buttons 8-30, 35, 45, 78, 85 (skill, stats, regen, protections, Ar bonus, FreeAction, DefaultDex) are refused while the item is worn. Copies lose `EquippedAlready`.
- **Staff:** take the item off first.
- Check: list compared with skilladvancerunequip.src. HP/Ar/damage modifier, colour, name, curse stay editable. Button 35 is also Normal Range on a bow, so that is refused while worn too.

### 86. L76 Armour OnHitscript lists
- Files: `scripts/textcmd/gm/iteminfo.src` (`GetSlayerRowCount`, 4 uses)
- Now: Protected shows rows 19-35, Effect 36-42, Greater 43-47.
- Check: rows counted in onhitscriptdesc.cfg. Its `NbGreater 5` is lower than its 11 Greater rows (43-53); cfg not touched.

### 87. L77 Old rows and buttons
- Files: `scripts/textcmd/gm/iteminfo.src` (`layout_clean`, `data_clean`, `FillInArrays`)
- Now: every redraw starts from untouched copies.
- Check: button 38 reads `data[57]` before the next redraw, so it still names the shown property.

### 88. L78 Advanced page
- Files: `scripts/textcmd/gm/iteminfo.src`
- Now: values at 135, 138, 140, 142, 144, 147. Tile Info (150-166) was right.

### 89. L79 Bow Normal Range
- Files: `scripts/textcmd/gm/iteminfo.src` (2 places)
- Now: compares with `ATTRIBUTEID_ARCHERY`.
- **Staff:** bows show and edit Normal Range.

### 90. L80 GM counterpart names
- Files: `scripts/textcmd/gm/iteminfo.src`
- Now: type letter dropped (all 113 IsGMItem lines start with "s"); searches every package's itemdesc. Largest list is 7 names, so the window still fits.

### 91. L82 X/Y/Z of an item that is not on the ground
- Files: `scripts/textcmd/gm/iteminfo.src` (`EditItemInt`)
- Now: refused with a message when the item is in a container or worn.

### 92. L86 .page
- Files: `scripts/textcmd/coun/page.src`
- Now: Delete reads the queue again, finds the page by player and text, and erases only that one (inside set_critical). If it is gone, staff are told.
- Check: "Delete all pages" still wipes everything, new pages included.

#### L18 addition (main session)
- `.wipestoragearea` refuses "World Bank": the wipe really works now, and that area holds every player bank box.

## Vendors, Omega Cache, bankers, quests, hired warriors

### 93. H07 Restocking a vendor stack
- Files: `pkg/systems/playervendor/playermerchant.src` (StockItem, stack part)
- Was: old + new amount added up, 100 ms sleep, then both stacks destroyed (results of the second unread) and the sum created.
- Now: the find, the count, both destroys and the rebuild sit in one set_critical(1)/(0) block without the sleep. The old stack is destroyed first; if that fails nothing has changed. If the handed stack can't be destroyed its amount is taken off the rebuild.
- Check: every return inside the block releases the critical flag. No Sleep, gump or Target inside. The old stack is looked up again inside the block, because a buyer who takes the WHOLE stack moves that very item into their pack.
- Seen, not changed: "inventory too full" and the over-60,000 remainder go to the owner's pack without a check; with a full pack they stay at 5427,1082 on the unused old map (no realm given). Colour and custom properties of a rebuilt stack are lost (as before).

### 94. H08 Vendor "wear"
- Files: same file (ProcessSpeech "wear", new OwnerCarries())
- Was: any item in sight was accepted, worn or not, whoever owned it.
- Now: the item must be in the speaker's own backpack, bags in the pack count.
- **Players:** "wear" only takes things from your own backpack.
- Check: only the owner reaches this branch. A locked bag's contents are not listed, so not accepted.

### 95. M02 Following vendor
- Files: same file (Follow, new HandleForceFire/HandleSale/HandleGivenItem, main loop calls them)
- Was: Follow() answered "I am following you!" to a sale, a gift and the closing order, and dropped them.
- Now: the three handlers were cut out of the main loop unchanged and Follow() calls them. After a closing order Follow() ends the script, as the main loop does.
- **Players:** sales and gifts made while the vendor follows its owner count.
- Check: senders of pm_force_fire: housevendors.inc, akill, kill, pmfireme. Wages are still only charged once Follow ends (not part of this item).

### 96. M03 Price change under an open buy window
- Files: same file (priced_stock, RenewStockBox(), StockItem, start of the program)
- Was: the core charges item.sellprice at the moment of the click, and a buy window finds items by serial in the stock chest it was opened on.
- Now: the vendor remembers the price of each item it sold or sells. When one comes back at ANOTHER price, all stock is moved to a new chest under the same storage name and the old chest is destroyed. The engine drops a purchase from a destroyed chest (uomod2.cpp oldBuyHandler: orphan -> return), nothing bought or charged. The items keep their serials.
- **Players:** after a price change an already open buy window does nothing; say "buy" again.
- Check: covers "strip" and also the owner buying the item out for free and handing it back. If one item can't be moved, the stock goes back, and the vendor refuses the new price and returns the item. Runs in one critical block.

### 97. M04 "wear" after a partial "strip"
- Files: same file (StripItems, WearItem)
- Was: strip moved everything through a hidden chest (inv_pb) and left there what didn't fit; "wear" then tried to put all of that on and dropped the rest at the vendor's feet.
- Now: strip moves straight into the owner's pack, so what doesn't fit stays where it was (stock stays for sale) and the vendor says how many it still has. "wear" puts back on only what it took off itself; a displaced piece goes to the owner's pack, the ground is the last resort.
- **Players:** as above.
- Check: MoveItemToContainer refuses before it touches the item (engine), so nothing gets lost halfway. Things left in the hidden chest by an earlier strip still come out with the next strip or at closing.

### 98. L11 Gold for goods the vendor buys
- Files: same file (BuyItem, new HandOverGold() cut out of RefundOwnerPurchase)
- Now: 60,000 a pile into the pack, otherwise on the ground at the seller's feet, logged if both fail.
- **Players:** a full backpack no longer costs you the gold.

### 99. L12 Vendor message log
- Files: same file (NotifyMaster): keeps entries len-18 to len, was len-19 (index 0 at 19 entries).

#### Omega Cache (H04 H06 H19 M64 E25 as one design)
DoWithdraw now takes the ACCESS struct instead of the datafile. It sets critical, looks the access up again (RecheckCacheAccess: same house, still allowed, still near a cache), does the whole withdrawal in WithdrawFromStore and drops the critical flag on its single way out. All three callers (two in the window, one in `.cache`) go through it.

### 100. H04 Withdraw converted a whole stack
- Files: `pkg/opt/omegacache/omegacache.inc` (RecreateItemFromProps)
- Now: an item with any property of its own is made at the off-map item spot, finished, then moved in WITHOUT merging. Plain items are still created in the container and stack. If the move fails the item is destroyed and the error goes back to the caller, which puts the amount back in the cache.
- **Players:** a withdrawn special item is always its own pile; drag it onto an equal pile to stack it.
- Check: MoveItemToContainer needs movable: only movable items can be stored, so the flag is set if the item type's default is off.

### 101. H06 Two withdrawals at once
- Files: same (WithdrawItem, new DebitCacheElement, DepositItemData)
- Now: read, lease scan and write are one critical step, for crafting (WithdrawItem) and for the window. A caller's own critical state is kept.
- Check: WithdrawFromStore contains no Sleep, gump or Target, and its early returns only return to DoWithdraw. RestoreCacheElement is only called from there.

### 102. H19 Open window after losing access
- Files: same (RunOmegaCacheGump, DoWithdraw, ValidateDepositTarget, DoDepositAll)
- Now: every withdrawal compares the house with the one the window was opened for, also after the target cursor. Deposits check the permission again, and "Deposit All" checks again after its question.
- **Players:** the window stops working for someone who was removed or walked off to another house.

### 103. M64 .cache withdraw after leaving
- Files: `scripts/textcmd/player/cache.src`: passes the access struct, so DoWithdraw checks after the target.

### 104. E25 House sign and key scans
- Files: `pkg/opt/omegacache/omegacache.inc` (FindOmegaCacheHouseSign, WithdrawFromStore)
- Now: the house's own "signserial" is tried first, and used only if that sign's "houseserial" points back (the first test of the old search). Static houses have no such link and still search 50 tiles. A withdrawal scans the keys once instead of once plus once per stack.

### 105. M71 .destroyomegacache
- Files: `scripts/textcmd/admin/destroyomegacache.src`. The Synopsis line is left as it was (it still says the contents are wiped), so command_synopses.cfg needs no regeneration.
- Now: wipes the store only when no other cache is among the house's items.
- **Staff:** the message says when stored items were kept.

#### Warrior for Hire and High Priest

### 106. H38 Two living warriors
- Files: `scripts/ai/highpriest.src` ("resurrect warrior", heart given)
- Now: after the Yes the priest reads "henchman" and "WFHBackup" again, takes the gold, creates the warrior and makes it the player's henchman in one critical block (no Say or sleep in it). Refused without charge when a living one exists or the memory is spent. The henchman mark used to come after a 2 second sleep; it is now set before it, for a heart as well.
- **Players:** no more second warrior through a deed, a heart or a second priest during the question.
- Seen, not changed: "give up warrior" also doesn't look again after its question.

### 107. M51 Old price
- Files: same (protection, bless, boost): "PriestPrice" is erased when one of these is asked for.
- **Players:** a small gift for these is no longer refused because of an earlier heal or purify price.

### 108. L39 Remark after a gold donation
- Files: same (item given): one if/elseif/else. (There was a stray `;` after the first if, harmless.)

### 109. L62 "recover belongings"
- Files: `pkg/opt/warriorforhire/include/wfhescrow.inc` (WFH_ClaimEscrowEntry marks "wfhfeepaid" on the package, new WFH_EscrowFeePaid), `scripts/ai/highpriest.src` (new HandOverBelongings)
- Now: what doesn't fit stays in escrow marked as paid; the priest says so and hands it over free next time. The gold only goes back when the package itself is gone.
- **Players:** you pay 20,000 once per package. With a full pack you used to get a refund and an error; now it stays paid.
- Check: only highpriest.src claims. The 90 day limit still runs.

### 110. M66 Deed and Second Wind from someone else's container
- Files: `pkg/opt/warriorforhire/warriorforhire.src`, `resetwfhdeaths.src`: must be in your own backpack, bags in it count.

### 111. M67 Kill order on another player's warrior
- Files: `pkg/opt/warriorforhire/warrior.src` (kill/attack command, EVID_ALL_ATTACK_CMD, new IsPeacefulWarrior)
- Now: refused for any Warrior for Hire unless it is fighting this warrior or its master at that moment.
- Check: the "all kill" of a player's pets reaches the warrior as an event and is refused there too. The pets themselves (tamed.src) can still be sent at a warrior: not part of this item. Fighting back when attacked is unchanged.

### 112. L63 "stop"
- Files: same (main loop): after "stop", and while not following, the master is only healed from here when within 2 tiles, which is where ApplyHealing starts to walk.

#### Merchants, bankers, quest givers

### 113. M52 "buy all" above 30,000
- Files: `scripts/ai/merchant.src` (BuyAll)
- Was: above 30,000 no checks at all, and a whole stack went for the price of one. Below it, anything in reach could be sold.
- Now: the item must be in the seller's own backpack (bags in it count) in both cases, and IsBuyableItem is asked in both. One is taken from an expensive stack and the rest is released.
- **Players:** marked, newbied, quest and container items are refused, whatever the price. Nothing off the floor or out of an open chest.
- Seen, not changed: the gold isn't checked for fitting into the backpack in either case.

### 114. L40 Negative Banker's Order
- Files: `scripts/ai/bankerorder.src` (BuyBankersNote): `amt <= 0` is refused.

### 115. L41 One open window blocks the banker
- Files: NEW `scripts/ai/bankerorder.src`; `scripts/ai/banker.src` (new StartBankerOrder; BuyBankersNote, CashBankersOrder, ConvertCopper and ConvertSilver moved out)
- Now: buying an order, cashing one and converting coins run in their own script. One such window per player, over all bankers ("#bankerorder" = process id, checked with GetProcess, so a dead one never blocks).
- An order handed over for cashing goes back into the player's backpack first and stays there during the question. After the Yes: found in the backpack, reserved, coins made, note destroyed, all in one critical block. A disconnect leaves the note with the player.
- **Players:** the banker keeps answering others. Texts, fee and limits are the same.
- Check: the two conversions share one function now. "convert" still pays with a note, as before.

### 116. M50 Quest givers, and altar bosses belong to their summoner
- Files, window: NEW `pkg/opt/quests/giverwindow.src`; `pkg/opt/quests/include/questnpcgump.inc` (new OpenQuestGiverWindow), `pkg/opt/quests/ai/broodkinenvoy.src`. The other ten givers go through HandleQuestGiverSpeech and need no edit.
- One window per player and giver ("#QuestWindow<serial>" on the player = process id). Accepting and turning in run in a critical block, and a turn-in looks again whether the quest is still ready: with windows of two givers open, a repeatable quest could otherwise be finished twice.
- Files, owner: `pkg/opt/rituals/altar/gump.inc` (boss gets CProp "QuestOwner"), `pkg/opt/quests/include/questdeath.inc` (credit), `pkg/opt/rituals/include/altarquest.inc` (skull), `pkg/opt/quests/include/queststate.inc` (QP_FindTurnInItem)
- **Players:** the summoner gets the credit whoever or whatever kills the boss, also while offline. The skull goes into their backpack (on the corpse if it doesn't fit) and only they can turn it in. Skulls and bosses without an owner work as before.
- Check: the engine copies all CProps from the NPC to its corpse (charactr.cpp, copyprops). "QuestOwner" has no "#", so it survives a restart. Only the altar and the GM command .questtag tag NPCs; .questtag sets no owner, so the killer gets those. The offline search returns a reference that counts as true when offline (uoscrobj.cpp). An altar boss killed by guards still gives nothing: death.src ends earlier there.
- No in-game test.

### 117. E22 Quest records
- Files: `pkg/opt/quests/include/queststate.inc`, `questnpcgump.inc`
- Now: NPCs are skipped at the top of QP_GiverHasUndoneQuest (the givers' own test for it never skipped the call, no short-circuit). The record is loaded once per look, once per drawn quest list and once after the click. The quest file is no longer unloaded.
- Check: in the engine source, unloading only drops the file after the next world save, so it was reopened once per save and not on every look as the review says; the gain there is small. Every world save writes a changed file whether or not it is marked for unloading.

## Pets, boats and fishing

### 118. H43 Pet that may not follow
- Files: `scripts/ai/tamed.src` (Follow, new FollowRefused, main loop; new include housetravel)
- Was: every house-rule refusal in Follow() was a bare return, and the main loop called it again at once.
- Now: Follow() returns 0 only for those refusals, 1 otherwise. On 0 the pet waits 1 second. After 5 refusals in a row it moves straight to the one it follows, unless that spot is in a house where its owner is neither co-owner nor friend: then it keeps waiting where it is (and is checked again every 5 tries).
- **Players:** a pet stuck behind a house wall or door catches up after about 5 seconds; it is never moved into a stranger's house.
- Check: every early return has a pause: refusals 1 s, the "dead / staff / bmPlayer" return got a sleep(1) (it also span: the owner was followed again at once), frozen sleeps 10 s, the walk calls sleep in the engine. House test is FindHouseAtSpot (footprint, so courtyards and static houses count). A boat is not a house: the pet does snap onto the deck.
- Uncertain: "its owner" is the one the pet FOLLOWS (normally the owner). If told to follow somebody else it snaps to that player; the house right is still checked for the owner.

### 119. M31 "stop" during a fight
- Files: same file (ProcessSpeech "stop", Fight, main loop)
- Was: "stop" cleared the orders, but Fight() went on until the opponent was dead.
- Now: "stop" sets stopfight; Fight() leaves war mode and returns; the main loop clears the flag at its next event.
- **Players:** "stop" / "all stop" ends the fight at once.
- Check: the flag stays set while nested Fight() calls unwind. After "stop" the pet still defends itself when hit again (existing design).
- Seen, not changed: "stay" said during a fight has no effect.

### 120. H25 Pack of a pet that is released or mounted
- Files: same file (new DropPackContents; called in ConfiscatePet, Release totem / summoned / animated, the three MagicBind_End places for an animated body, the mount branch of OpenMyPack, GoWild)
- Was: the pet was moved to the holding spot and killed there with everything it carried.
- Now: everything goes on the ground at the pet's feet first, and the owner is told. Covers the storage box and, for pack horse/llama, their own backpack.
- **Players:** mounting, releasing, confiscating or losing a pet drops its load on the spot.
- Check: called before every move away; no sleep in it, so the critical sections stay safe; works when the script has no master yet (GoWild at the top of the file). Other creatures' backpacks hold their own things and are left alone.
- A Spellbound pet going back to its earlier owner keeps its load on purpose (it is that owner's).
- Seen, not changed: animatedead.src:207 (spell ends on time) kills the body from outside, its load still goes; the Omega Mount whistle and guard kills lose fetched items too; NPCBackpacks.inc MoveBackpackToCorpse passes 0 as realm for a dead summon's items.

### 121. H23 Stabling or selling a loaded pet
- Files: `scripts/ai/animaltrainer.src` (new PetCarriesItems, stable, sellanimal)
- Now: refused with a message while the pet's storage box (or a pack animal's backpack) holds anything, before gold or pet is touched.
- **Players:** empty the pet's pack before stabling or selling it.
- Check: same storage name as NPCBackpacks.inc ("Bankbox  " with two spaces + Hex serial).

### 122. H24 Stabling or selling with a full backpack
- Files: same file (stable, sellanimal)
- Now: the ticket is made first, then the gold is taken, then the pet; without room nothing happens, without gold the ticket is destroyed again. Selling: the gold is handed over first; if that fails the pet and the trainer's gold stay.
- **Players:** a message instead of a lost pet; "You do not have enough gold." is new too (it said nothing).
- Check: no sleep between the steps.

### 123. L44 Confiscation fine
- Files: same file (Load_Ticket_Data)
- Now: when the pet can't be created the fine goes back with the ticket (at the player's feet when the pack is full).

### 124. L43 Trainer restock times
- Files: same file (four places)
- Now: minutes * 60: stock every 10 minutes, gold every 2 hours.
- **Players:** the trainer's stock and buying gold no longer refill every few seconds.

### 125. L42 "vendor train <skill>"
- Files: `scripts/ai/animaltrainer.src`, `scripts/ai/merchant.src` (MerchantTrain)
- Was: a price was quoted, and the gold handed over was refused.
- Now: the price is still said, then the normal training window opens with just that skill. An equal skill gets "I cannot teach you anymore."
- Check: TrainGump(who, list of skill ids) is what "vendor train" alone uses. TrainMaxCost / TrainSkillID had no reader left (only commented-out code), no longer written.

### 126. L31 Bandages during cure and heal
- Files: `pkg/std/veterinary/vet.src` (TryToCure, TryToHeal)
- Now: the bandages are checked again after the delay, before the roll, as the resurrection already did.

### 127. M32 Resurrected pet goes to its owner
- Files: same file (ResAnimal, new FindPetOwner and SendClaimTicket; new include :containers:storageAreas)
- Now: the corpse's "master" gets the pet. Owner online: the pet is theirs and its AI goes to them, any distance; both are told. Owner offline: a pet would starve and go wild (about 2.3 hours), so the owner gets a normal pet claim ticket in the backpack, or in the bank box when full, to hand to any animal trainer, free. No owner, deleted owner or NPC owner: the vet's, as before.
- **Players:** as above.
- Check: no ticket possible = the corpse stays and can be tried again (the 5 bandages are spent). Spellbound pets go to the player they were taken from; Control Undead / Animate Dead creatures count as unowned.
- Uncertain: an owner already at the pet limit gets the pet on top, so the usual limit rule may release it when they speak.
- Seen, not changed: the corpse, with anything still in it, is destroyed on resurrection (as before), so loot the load first. Tickets and resurrection don't keep a given name or a rolled tame skill (as before).

### 128. H22 Dry-docking a boat
- Files: `pkg/multis/boat/multi/listener.src` (DryDock)
- Was: the boat deed was made after the boat was destroyed; with a full backpack both were gone.
- Now: the deed is made first (backpack, else at the owner's feet with a message) and reserved until the old boat is destroyed. If it can't be made nothing is touched. If the boat can't be destroyed the deed is destroyed again.
- **Players:** dry-docking with a full backpack puts the boat deed at your feet.
- Check: both error returns after the deed exists are covered; the reservation ends with the script at the latest.
- Seen, not changed: when the boat can't be destroyed its keys are already gone and the hold is already emptied onto the ground.

### 129. M30 Idle boats
- Files: same file (ShouldSleep, main loop)
- Was: the test was the wrong way round and an empty boat never slept, so every boat looped all the time.
- Now: an idle or empty boat waits for its next event (at most 2 minutes at a time).
- **Players:** sleep mode also runs the code that was written for it and hardly ever ran before: every 2 minutes a sound (0x14) and a resurrection of any GHOST aboard. The random sea monsters stay switched off. Owner should know: a ghost on an idle boat now comes back to life within about 2 minutes.
- Check: speech and navigator orders are events and wake it at once; a boat under way has cur_cmd or cur_map and never sleeps.

### 130. M29 Stepping onto a plank
- Files: `pkg/multis/boat/plank/walkOn.src` (new PlankWayBlocked; include housetravel, use polsys)
- Now: the search for a landing spot ends at a map wall, window or door, or at a house the character may not travel into.
- Not literally "the first blocked tile": water and the hull between plank and shore are blocked tiles too, so that would stop everybody from getting ashore.
- Check: owner, co-owner and people with the house's teleporter right still step off into the house's ground.
- Uncertain: a quay with a low wall right at the water now has to be left from another side.

### 131. M54 Crustacean trap with a full backpack
- Files: `pkg/std/fishing/crustaceantrap.inc` (CollectTrap)
- Now: catches are handed over one by one and taken off the buoy only when they are in the backpack; what doesn't fit stays in the trap, and the trap itself is only removed when it is handed back.
- **Players:** make room and haul in again. The trap's 15 minutes and the other ways to lose it still count.
- Check: the only caller is crustaceantrapbuoy.src. The buoy is updated after each catch, so nothing can be collected twice.

### 132. M55 Fishing from a boat
- Files: `pkg/std/fishing/fishing.src`, `pkg/std/fishing/crustaceantrap.src`
- Now: only a house is refused, a boat is fine.
- **Players:** fishing pole and traps work on boats.
- Seen, not changed: a boat's own planks may count as "near a dock" in IsDeepWater, so fishing from a boat may be rated as shore, not deep water.

### 133. L30 Trophy with a full backpack
- Files: `pkg/std/fishing/fishing.inc` (CreateFishTrophy), `pkg/std/fishing/taxidermy.src`
- Now: no trophy made = fish and kit stay, with a message. The only caller is taxidermy.src.

### 134. E21 Fishing speed
- Files: `fishing.inc` (IsFishingInDungeon, PickFishFromTier, PickTrophyGraphic, IsDeepWater, new IsOpenWater), `crustaceantrap.inc` (PickCrustaceanFromTier)
- Now: four UnloadConfigFile lines gone; the 1,089-tile land check is done once per spot and script. The water test on the spot itself and the dock plank search (boats move) are still done every cast. Same answers, same catches.
- **Staff:** after editing catchtable, crustaceantable, trophyart or regions/regions on a running shard, unload the config or restart.
- Check: the memory is emptied above 200 spots, because the trap sweeper never ends.

### 135. L29 Decoding a treasure map with a full backpack
- Files: `pkg/std/treasuremap/decodemap.src` (CreateTreasureMap)
- Now: the new map is made first, at the player's feet when the backpack is full; the old one is taken after that. Refusing instead would have left the skill gain free and repeatable.

### 136. L32 Globe of Sosaria
- Files: `pkg/std/dundee/globeofsosaria.src`
- Now: refused where Recall may not leave from; the day's use is kept. No staff exception, as in Recall.
- Seen, not changed: it looks for town stones on "britannia", the old unused map only.

### 137. L33 Archery butte
- Files: `pkg/std/training/archery_butte.src` (theshot)
- Now: nothing to learn from 25 Archery on, same limit and test as the dummies; no ammunition is used.
- **Players:** as above.
- Uncertain: the file's header says "up to 30". 25 follows the approved wording (same as the dummies).

#### Also seen
- `scripts/ai/humuc.src` Release() kills the Humuc at the holding spot with its pack still full, the same fault as H25. Not changed (not listed).

## Monsters and spawners

### 138. H31 Tamed phoenixes no longer burn their own master
- Files: `scripts/include/npccast.inc` (Masseld)
- Was: the fire-field spell took every player within 20 tiles; the only mass spell without the area rules.
- Now: the target list goes through `NpcSmartAoE`, as in the other mass spells of the same file.
- **Players:** a tamed Phoenix or Lava Elemental no longer sets its own master, party or people in safe areas on fire with its fire-field spell. Wild ones work as before.
- Check: `NpcSmartAoE( caster, victims )` is in spelldata.inc, which npccast.inc includes. Still so: the fields carry no owner, so a master who walks into a field lit under somebody else does burn.

### 139. H35 A restart no longer resets a running champion spawn
- Files: `pkg/opt/champspawns/scripts/control.src` (program start)
- Was: every running altar was deactivated and started again when the server came up: kill tally gone, a living champion let go.
- Now: the reset is skipped for an altar that is already `active`; it carries on with its red skulls, tally and champion.
- **Players:** a restart in the middle of a champion spawn no longer costs you your kills or leaves a champion without its altar.
- Check: `active`, `players`, `champ`, `wave`, skull lists are saved props; living wave monsters are picked up by fixSpawning; a champion that died in between ends the spawn as usual. Two small leftovers, both as before: the kill count of the current wave (not the reward tally) starts at 0 again, and a restart in the ~5 seconds between the last red skull and the champion appearing starts the skulls over (`#completed` is not saved).

### 140. H37 The ritual captor leaves monsters alone
- Files: `pkg/opt/rituals/captor/control.src`
- Was: the captor killed every monster and boss within 6 tiles, free and repeatable with the Demonstration scroll.
- Now: it only looks at players. A monster in the circle is neither killed nor does it collapse the ritual (beta and live rules alike). Bystanding players still die as before.
- **Players:** a ritual circle no longer kills monsters, bosses or pets near it.
- Check: caster check comes first and is unchanged.

### 141. M40 The three enchanted crooks use the current herding script
- Files: `pkg/systems/combat/config/itemdesc.cfg` (SShepherdsCrook, MShepherdsCrook, StygianShepherdsCrook), `pkg/systems/combat/herd.src` (deleted, as the item asks)
- Was: they ran an old copy of herd.src that herded through walls, herded untamable creatures and read only the old npcdesc.
- Now: `:herding:herd`, the same script as the plain crook.
- **Players:** Swift, Mystical and Stygian Shepherd's Crooks herd by the same rules as the normal one.
- Check: package name is `herding`, enabled; the script takes only the user; no other reference to the old copy. The old herd.ecl is build output and can be deleted by hand.

### 142. M45 Instakill guards catch a target two tiles away
- Files: `scripts/ai/instakillguard.src` (Closedistance)
- Was: at distance 2 the guard walked instead of jumping, so a running player stayed out of reach.
- Now: anything further than 1 tile is a jump.
- **Players:** guards can no longer be outrun by staying two tiles ahead.
- Check: the return value is unchanged (0 = look again at once).

### 143. M48 Spawn points in southern Ter Mur are managed
- Files: `pkg/opt/spawnpoint/spawnpointmanager.src` (RegisterSpawnPoints)
- Was: the Ter Mur scan used Ilshenar's box (2304 x 1600).
- Now: 1280 x 4096.
- **Staff:** spawn points south of y 1600 in Ter Mur are found, refilled and listed by the spawn point commands.
- Check: the engine's list-in-box call cuts the box to the realm; Malas already passes its full size.

### 144. L05 Custom NPC and Item Group spawn points clean up after themselves
- Files: `pkg/opt/spawnpoint/despawner.src`, `pkg/opt/spawnpoint/destroypoint.src`
- Was: both types were missing from the clean-up lists, so despawning or deleting such a point left its monsters and items.
- Now: Custom NPC is handled like NPC, Item Group like Item (an item a player already took is left alone).
- **Staff:** despawn and delete work on those two types.
- Check: type names compared with checkpoint.src and spawnpoint.src.

### 145. L07 Five spawn points without a monster removed
- Files: `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg` (Decor 85, 86, 281, 360, 503)
- Was: they spawned "Itemator", which exists nowhere.
- Now: the five blocks are gone.
- **Staff:** nothing visible; .decorate no longer places them. Points already standing in a world save stay until removed there (britannia_alt 1905 529 7, 1904 530 31, 1404 1888 32, 2080 1988 5, 3889 3345 5).
- Check: decorate.inc reads the block numbers from the file, gaps are fine.

### 146. L48 Spirit Flock goats no longer run themselves into an error
- Files: `pkg/opt/versebook/ai_spirit_flock.src` (Fight, RunCircle)
- Was: with the bard's opponent out of range each step started a new circle inside the old one until the script died.
- Now: Fight returns to the circle that called it; that circle moves its points along with the bard, which the nested one did.
- **Players:** the goats keep working when your target is far away.
- Check: both other callers of Fight (start and hostile list) go on to RunCircle or return.

### 147. H36 The summoner boss calls each wave once
- Files: `scripts/ai/sum.src` (CloseDistance)
- Was: the two waves (at 80% and 40% health) were remembered in script variables, and this AI restarts itself in the fight, so the waves came again and again.
- Now: saved marks on the boss (`SumWave80`, `SumWave40`), set before the minions are made.
- **Players:** each wave comes once per boss, also after a server restart.
- Check: the old variables have no other use. A boss that heals above the line does not get its wave back.

### 148. M41 CProp abilities work on the second fight loop
- Files: `scripts/ai/combat/chaosfight.inc` (Fight), `scripts/ai/main/chaoskillpcsloop.inc` (main_AI_loop)
- Was: monsters on this loop never called npcabilities.inc, so the abilities on their templates did nothing.
- Now: the same calls as in fight.inc and killpcsloop.inc.
- **Players:** wizardfrog, vampirebat, blama, gravespider, wight, spiderlord and summonboss now use the abilities on their cards.
- Check: names of all 16 scripts that include this loop checked for clashes, none. `scripts/ai/formationkillpcs.src` has no CloseDistance (it had none before either) and seems never to have been compiled.

### 149. M42 Mud and plates work on every monster that has them
- Files: `config/npcdesc.cfg` (one HitHook line in 15 templates)
- Was: smallgreenfungalgiant, deepmycelium, specialfrog, rockscorpion, ironbeetle, bonescorpion, rhinocerosbeetle, shaleback, giantcoconutcrab, rockspider, frostmatron, mudgolem, skeletonarmored, hordecrusher and crustaceanguard had `mud` or `plates` in Tricks but no HitHook, so nothing happened.
- Now: `HitHook i1` right before Tricks, note on its own line above. hordecrusher and crustaceanguard were not in the item, same fault.
- **Players:** smallgreenfungalgiant, deepmycelium, specialfrog and mudgolem now throw mud when hit. The other 11 have plates: each fire hit takes 25 armour off, six times at most, and it comes back after 30 seconds without fire. So those 11 get weaker against fire, not harder. (This note first said that plates hurt attackers; that was wrong.)
- Seen, not changed: the text is "loses a plate of ice" and "freezes over again" on every one of them, also on beetles and scorpions.
- Check: whole file read by script: 23 templates have such a word, all have exactly one HitHook now. No loot line touched.

### 150. M43 A monster keeps one set of template gear
- Files: `scripts/ai/setup/modsetup.inc`
- Was: every AI start equipped the template again, so a monster that had put its bow away or lost its weapon got a new one each time, all of it loot.
- Now: once per NPC, saved mark `TemplateEquip` holding its own serial. The Warrior for Hire test is kept.
- **Players:** no more piles of the same weapon on a corpse. A monster whose weapon is broken or taken stays without it.
- Check: worn gear is saved with the NPC; no equip.cfg item has SaveOnExit 0. Monsters already in the world get one last equip at their first start, only into free layers. AbilityHeld, AiSerial and Anchor still run on every start.
- Seen, not changed: `scripts/ai/setup/spellsetup.inc` makes ammunition on every AI start, so arrows pile up the same way.

### 151. M44 A Mimic that is awake stays awake
- Files: `scripts/ai/mimickillpcs.src`
- Was: running away restarts the script, which closed the Mimic again and healed it in the middle of the fight.
- Now: `#MimicAwake` is set when it springs; a restart goes on awake. It is erased when it closes again, and a server restart forgets it.
- **Players:** no more healed-up Mimic in mid-fight.
- Check: the other uncommitted changes in this file are kept.

### 152. M46 Corpse raisers no longer hang the server
- Files: `scripts/ai/chaosmultikillpcs.src` (raising the dead; splitting a merged lord)
- Was: two loops without a pause or an end: walking to a corpse it could not reach, and running from an opponent when cornered.
- Now: 30 steps with a 50 ms pause; then it leaves the corpse alone, or splits where it stands. Both stop when the corpse or the opponent is gone.
- **Players:** these monsters no longer freeze (and slow the shard) at a wall.
- Check: `scripts/ai/newbiemultikillpcs.src` has the same two loops, but no template uses it; left.

### 153. M47 Items from an item spawner belong to whoever picks them up
- Files: `pkg/opt/areaspawner/include/areaspawner.inc` (AreaSpawnerItemTaken new; DespawnAreaSpawnerSerials, LiveAreaSpawnerSerials)
- Was: a picked-up item stayed on the spawner's list. The spawner counted as full, and a respawn or delete destroyed the item in the player's pack.
- Now: an item seen in a container or worn loses its mark, is not counted and is never destroyed.
- **Players:** no more items vanishing from the pack; item spawners fill up again.
- Check: chests stand on the ground, so they are not touched; creatures are left out. Limits: a plain item is refilled at the next kick or 4-hour sweep, not at once, because nothing reports the pickup; an item picked up and dropped again before any check saw it in a pack still counts as the spawner's.

### 154. L34 An ambusher is not left hidden by a server restart
- Files: `scripts/ai/combat/orcabilities.inc` (OrcAmbush)
- Now: sets AbilityHeld before it hides and erases it after, so modsetup.inc lets it go when its AI starts.
- Check: no early return between the two.

### 155. L35 Nobody is put inside a wall
- Files: `pkg/opt/orcs/swallow.src`, `unseen.src`, `bloodmist.src`, `scripts/ai/combat/predatorabilities.inc` (PredBloodInWater)
- Was: a forced move to the tile east of the target, wall or not.
- Now: that tile only when one can stand there, else the target's own tile.
- **Players:** swallowed players and vanishing bosses always come out where they can walk.
- Check: a non-forced move onto a blocked tile returns an error; the own tile is always one somebody stands on.

### 156. L36 Logging out while swallowed
- Files: `pkg/opt/orcs/swallow.src`
- Was: the script ended at logout and left the player hidden and paralysed.
- Now: it leaves the loop and always lets go; the move is skipped for a logged-out player.
- **Players:** you no longer come back hidden and stuck.
- Check: hidden and paralyzed can be written on a logged-out character while it is still in the world, which it is at that moment.

### 157. L37 Egg sacs and seeds have a limit
- Files: `scripts/ai/combat/plantabilities.inc` (PlantSeedfall), `scripts/ai/combat/predatorabilities.inc` (PredEggSacs)
- Now: no new drop while six or more helpers live, so about eight at most.
- **Players:** long fights with these bosses no longer fill the room without end.

### 158. L38 The Brood Mother's egg sacs speak of eggs
- Files: `pkg/opt/orcs/thing.src` (ThingBreaks, ThingGrows)
- Was: seed and young treant texts for egg sacs too.
- Now: own words for egg sacs; the treant texts only for `treant1`.
- **Players:** the right message.

### 159. L45 Just resurrected players are left alone
- Files: `scripts/ai/main/killpcsloop.inc`, `scripts/ai/main/chaoskillpcsloop.inc` (look_around, hidden players)
- Was: the 5 seconds of protection counted only when a player walked into range, not when a monster looked around.
- Now: all three places look at ResProtection.
- **Players:** monsters give you the 5 seconds after a resurrection.
- Check: the same gap is in dumbkillpcsloop, mainloop, mainloopimmobile, mainloopkillany, mainloopslime, meanloop and vortexloopkill; not part of the item, left.

### 160. E06 Timed abilities look at the wait first
- Files: `scripts/ai/combat/broodabilities.inc` (BroodWaits new), `orcabilities.inc` (OrcTimed, OrcAsterion), `trollabilities.inc` (TrollTwoAtOnce)
- Was: a search for players every turn, only to find the ability still waiting.
- Now: BroodWaits asks first and starts nothing. The first wait still starts when a target is found, as before.
- Check: the timed words in the daemon, undead, predator, plant and giant files already ask BroodReady first, so there was nothing to change.

### 161. E15 A restart in the middle of a fight is a short one
- Files: `scripts/ai/setup/modsetup.inc`; the line that stamps `#QuickStart` in `scripts/ai/combat/fight.inc`, `combat/chaosfight.inc`, `main/barracoon.inc`, `fastkillpcs.src`, `quagkillpcs.src`, `triwolf.src`, `chaosspellkillpcs.src`, `sum.src`, `soulwhisperer.src`, `dragonking.src`, `waterdragonking.src`, `spiderlord.src`, `glutton.src`, `chaosmultikillpcs.src`, `newbiemultikillpcs.src`, `pkg/opt/quests/ai/sutek.src`
- Was: name, dice rolls, regen, gear, armour, karma and fame were worked out again at every flee or change of target.
- Now: skipped when the monster stamped itself at most 2 seconds before. Every other start does everything: spawn, server restart, staff tools.
- Check: regen and armour mods are not saved, and neither is the stamp, so a server restart sets them again. AbilityHeld, AiSerial and Anchor are outside the test. humuc, tamed, plaguelord and enticeai keep full starts on purpose.

### 162. E18 The Broodkin hooks skip monsters without Broodkin words
- Files: `scripts/ai/combat/broodabilities.inc` (BroodLoad, BroodIdleTick, BroodCombatTick)
- Now: `brood_own` is worked out from the monster's own Tricks at every AI start, together with the word list itself; without one of the 32 words both hooks return at once.
- Check: the mark is made from the same read as the word list, so paragons, custom NPCs and champion spawns are right whenever their words are. A new word in the two hooks must be added to the list there (noted in the code).
- Not the same pattern, left: burningground, cocoon and sporebloom look for players every turn once their stage is due.

### 163. E20 The area spawner sweep only starts what has work
- Files: `pkg/opt/areaspawner/include/areaspawner.inc` (AreaSpawnerEntryIsFine new; AreaSpawnerKickAllEntries, AreaSpawnerReleaseStuckEntries, AreaSpawnerKickAllEnabled), `include/areaspawnergump.inc` (list toggle, save button)
- Was: at boot and every 4 hours one script and one save of the whole record for every entry, full or not.
- Now: only entries that are short, or carry an old error or pause. When nothing is kicked, the callers save cleared flags and timers themselves.
- Check: all three callers changed; a kick saves the whole record, so one save covers the rest.

#### Found on the way, not changed
- The Fallen Angel (`fallenangel`) shared the word `judgement` with the Broodkin (`ophidianjusticar`), so its own version never fired. Another session renamed it to `standstill` the same day; seen working on the test shard.

## Spells, songs, potions

### 164. H29 Emptying a keg with Max destroys potions and bottles
- Files: `pkg/opt/alchemyplus/kegvat.inc` (KegVat_DoEmpty)
- Was: bottles and doses were used up first, the potions made in one create whose result was ignored; the engine refuses an amount above 1 for a graphic that doesn't stack, and any create into a full pack.
- Now: one create for the pile; if refused, one at a time until the amount is reached or the pack is full. Only the number really made is taken from the bottles and the keg. Nothing made = "Your backpack is full." and nothing taken.
- **Players:** Max/number on invisibility, Megidos, Homo, Taint... gives the potions (as many as the pack holds), never eats them.
- Check: no pause between create and subtract; the bottle stack is reserved and re-counted just before. Sibling (not changed): KegVat_DoFill ignores the result of handing back the empty bottles, so a full pack loses the bottles.

### 165. H30 Corpse Explosion can destroy loot
- Files: `pkg/opt/versebook/explode_corpse.src` (FlingItems, end of the program)
- Was: a tile with no standing height made the move fail, the item stayed in the corpse and was destroyed with it.
- Now: a failed move, or a landing out of sight, forces the item onto the corpse's own spot. If a movable item is still in the corpse after that (reserved by another script), the corpse is not destroyed and decays normally.
- **Players:** no loot is lost to Corpse Distention.
- Check: engine internal_MoveItem read (forced location ignores the height test). Immovable leftovers (the hair copies the engine puts on corpses, and any gear flagged immovable) still go with the corpse; nobody could take them.

### 166. H32 Bardic Boulders ignores party, No-PK and safe areas
- Files: `pkg/opt/versebook/Bardic_Boulders.src` (HitWithBoulder)
- Was: only distance, dead/hidden and sight were tested.
- Now: SmartSongAoE decides first, before every boulder; a refused target is dropped with "You can't hit that target." and the bard keeps playing with the next cursor already up.
- **Players:** boulders no longer hurt party members, own pets, people in safe or No-PK areas, or the other role-play setting.
- Check: versefunctions.inc was already included; same helper as Sonic Disturbance.

### 167. M39 Bardic Boulders ignores physical protection
- Files: `pkg/opt/versebook/include/versefunctions.inc` (ApplyBardicDamage)
- Was: the element text "0x0100" was compared with a number (never equal), so the physical half was looked up as an element.
- Now: CInt first, and the half share goes through AdjustForPhysicalDamage and is added.
- **Players:** physical protection, Dragon Skin and the warrior reduction now count against boulders; mages take a bit more of that half.
- Check: only verse 8 has element 0x0100; CInt reads 0x text (engine strtoul base 0).

### 168. H33 Wraith Breath can leave a victim frozen for good
- Files: `pkg/opt/necro/wraith_breath_delay.src`
- Was: released victims were erased from a copy by number, again every second, which threw out others who were still frozen.
- Now: the numbers of the released victims are kept in a list; when the time is up everyone not in it is unfrozen.
- **Players:** nobody stays frozen after Wraith Breath.
- Check: read only.

### 169. H34 Teleport scroll from a fish leaves a free cast behind
- Files: `pkg/std/fishing/magicfish.src` (case 22)
- Was: the scroll was used up first; a Teleport that refused at once left CastingOpts on the player, so the next spell was free.
- Now: same steps as spells:scroll.src (ScrollSpellReachedCast). Cast began = scroll used up. Refused = options erased, scroll kept, no cooldown.
- **Players:** a refused teleport no longer costs the scroll and no longer gives a free spell.
- Check: teleport.src not changed, because scroll.src and magicwands.src read the leftover options to detect a refusal. It now gets 1 instead of the item.

### 170. M33 Wall of Stone pieces stay for good after a restart
- Files: `config/itemdesc.cfg` (new Item 0x0058), `pkg/std/spells/start.src` (NEW)
- Was: the north/south piece 0x0058 had no itemdesc entry, so it was saved and nothing removed it later.
- Now: 0x0058 has SaveOnExit 0 like 0x0057. At start the script removes saved 0x0058 pieces on all six realms, only those with the spell's own marks ("Creator" set and "f" = 1).
- **Players:** old stuck wall pieces disappear at the next start; new ones never survive a restart.
- Check: only scripts/include/fields.inc and wallofstone.src make 0x58. None in the local data/items.txt, so the cleanup had nothing to find here. A 0x58 piece placed by hand by staff would no longer be saved (0x57 already behaves that way).

### 171. M34 A wand opens every circle for 30 seconds
- Files: `pkg/opt/MagicWands/magicwands.src`, `scripts/include/spelldata.inc` (can_cast)
- Was: #WandCast was a 30 second pass for any spell.
- Now: #WandCast holds the process id of the wand's spell script and can_cast passes only that script.
- **Players:** a wand no longer unlocks high-circle book spells.
- Check: #WandCast is used in these two files only. Set_Critical closes before anything can return. Rare: a second wand used while the first is still casting takes over the pass.

### 172. M35 Life Balance creates or loses health
- Files: `pkg/opt/versebook/Life_Balance.src`
- Was: the missing health was split into equal points, which took healthy players to 1 health when a big pet was hurt.
- Now: everyone gets the same share missing (missing / total max), as a decimal number.
- **Players:** the group ends at the same percentage; total health is unchanged apart from rounding.
- Check: read only.

### 173. M36 Wraithform costs mana when an armor buff blocks it
- Files: `pkg/opt/necro/wraithform.src`
- Was: the conflict was found after the cast was paid.
- Now: CanModNoConflict( caster, "poly" ) before TryToCast, same message as Liche, #Casting cleared. Player branch only.
- **Players:** told at once, no mana or reagents lost.
- Check: read only.

### 174. M37 Summon Mammals: Mystic Archer test
- Files: `pkg/opt/earth/summonmammals.src`
- Was: parms[2] was tested; for a player parms is the caster itself, so it was 0 for everyone.
- Now: IsMysticArcher(parms).
- **Players:** Mystic Archers now call "a Spawn of the Dead" (mammalelementalsummons), as the code already meant.
- Check: read only.

### 175. M38 Earth Portal opens from a forbidden place
- Files: `pkg/opt/earth/earthportal.src`
- Was: the place of departure was tested only before the cast; the caster could walk during it.
- Now: the same three tests (forbidden area, 0xa3c9 item near, house) again just before the gate is made; each clears #Casting.
- **Players:** the portal can't be carried into a no-gate place.
- Check: gate.src not changed, moving already cancels it. The file had LF line endings before the edit and still has.

### 176. M65 Used ritual crystals look unused
- Files: `pkg/opt/rituals/include/rituals.inc`
- Was: a spent crystal kept its "Charges: N" label, so it could be sold as a full one.
- Now: a used crystal gets the name part "Uncharged".
- **Players:** used crystals can be told apart.
- Check: crystals already used before today keep their old name.

### 177. L02 Windsbreath cooldown
- Files: `pkg/systems/combat/dualplanaronhit.src`
- Was: a saved mark of 1 that stayed for good when the victim logged off during the hold.
- Now: "#Windsbreath" holds the time it ends (10 s, not saved); an old saved "Windsbreath" is erased at the next proc.
- **Players:** the effect can't stay blocked for good.
- Check: the name is used in this file only.

### 178. L21 Spell damage of masterless NPCs
- Files: `scripts/include/spelldata.inc` (CalcSpellDamage)
- Was: monster spells did nothing to a player in a No-PK area; ApplyElementalDamage lets monsters through, this function didn't.
- Now: same expression as in ApplyElementalDamage.
- **Players:** spells cast by monsters now hurt in No-PK areas. Players and their pets are still stopped there.
- Check: no `use` line or file-scope variable added.

### 179. L22 Spellbook takes scrolls when the pack is full
- Files: `pkg/std/spells/SpellBook_Can_Insert.src`
- Was: the result of handing back the extra scrolls was ignored.
- Now: if that create fails, a message and return 0; nothing is taken.
- **Players:** no scrolls lost with a full pack.
- Check: read only.

### 180. L23 Energy Vortex and Blade Spirits inside houses
- Files: `pkg/std/spells/vortex.src`, `pkg/std/spells/blade_spirit.src`
- Was: no house test, unlike the other summons.
- Now: player branch refuses a spot on a multi, message as summoning.src.
- **Players:** can't be cast into houses or onto boats.
- Check: static houses and open courtyards are not multis and are not covered; NPC casts unchanged.

### 181. L54 Warfork of Astral Storms
- Files: `pkg/opt/GMItems/warfork_usescript.src`
- Was: neutral cursor, no distance limit.
- Now: hostile cursor with line of sight, and 12 tiles at most ("That is too far away.").
- **Players:** using it on someone counts as an attack.
- Check: 12 tiles is my number, `USE_RANGE` at the top.

### 182. L55 Invisibility potion reveals too early
- Files: `pkg/opt/alchemyplus/newpotions.src` (DoInvisEffect)
- Was: the first dose's timer revealed a drinker who had hidden again since.
- Now: #InvisPid stamp and a one second loop, as in invisibility.src.
- **Players:** a second potion, the spell or Hiding is not cut short by the first dose.
- Check: read only.

### 183. L56 Bless and polymorph potions wasted
- Files: `pkg/opt/alchemyplus/newpotions.src`
- Was: used up although the effect was refused.
- Now: refused first with "Already under the influence!", potion kept.
- **Players:** no wasted potions. The polymorph potion is now also refused under an armor buff.
- Check: the cunning potion still wastes itself when refused; not in the item, not changed.

### 184. L57 Resurrection potion after the wait
- Files: `pkg/opt/alchemyplus/newpotions.src`
- Was: nothing was tested again after the 10 seconds.
- Now: the patient must still be dead and within 2 tiles; otherwise a message, #Ressing cleared, potion kept.
- **Players:** no wasted potion, no resurrection from afar.
- Check: the pet corpse branch still uses the potion if the corpse decays during the wait; not changed.

### 185. L58 Inferno trap refills itself
- Files: `pkg/opt/zuluitems/infernotrap.src`
- Was: 0 charges counted as "never set" and became 10 again.
- Now: 10 only when the value was never set.
- **Players:** a used-up trap stays used up.
- **Staff:** set CProp charges to refill one.
- Check: read only.

### 186. L59 Hair dye accepts any colour number
- Files: `pkg/opt/zuluitems/hairdye.src`
- Was: any number above 1 sent by the client was used.
- Now: only a number that has a button in the window (new function HairdyeOffersHue).
- **Players:** no change with a normal client.
- Check: the ranges in the review were not the window's real ones, so the test reads the window's own list.

### 187. L60 Grark's sheep crook ignores a creature's own provoke value
- Files: `pkg/opt/GMItems/grarkshep.src`
- Was: GetNpcDifficultyOverride was not read.
- Now: a value of 0 or more replaces the difficulty; 0 = can't be provoked.
- **Players:** the crook follows the same per-creature setting as Provocation.
- Check: the difficulty is not capped at 150 as Provocation does; left.

### 188. E12 Average skill worked out on every hit
- Files: `pkg/systems/combat/include/hitscriptinc.inc` (CalcPhysicalDamage)
- Was: computed for every hit, used only for archery Bards.
- Now: computed only in that branch.
- **Players:** no change.
- Check: no other use of the value in the function.

### 189. E13 Whole backpack listed for every arrow
- Files: `pkg/systems/combat/hooks/omegaattack.inc` (checkForAndDecrementAmmunition)
- Was: every shot listed all items in the pack.
- Now: FindObjtypeInContainer for normal ammo. ProjectileType 1 (potion shooter), or a pile that is in use, still goes through the old loop.
- **Players:** same shots and same amounts. One difference: with arrows both loose and in a bag, the loose pile is now used first; before it was list order.
- Check: engine find_objtype and SubtractAmount read. The mount block in this file's diff is the owner's.

### 190. E17 Area spell target tests
- Files: `scripts/include/spelldata.inc` (SmartAoE, NpcSmartAoE)
- Was: the whole rule set was worked through even with no targets (field tiles call it all the time), and the safe-area lookup ran for targets already refused.
- Now: SmartAoE returns at once with an empty list; NpcSmartAoE tests IsInSafeArea last, only for targets that passed the rest.
- **Players:** no change.
- Check: no `use` line or file-scope variable added.

## Guilds, town stones and the rest

Nothing here was compiled or run in the game. Every check below was done by reading (grep, `git diff`, engine source).

### 191. H03 Blackjack Double Down is free when you can't pay
- Files: `scripts/ai/gambler.src` (case 104)
- Was: Double Down doubled the bet whatever GetPayment returned, and also worked after a finished hand.
- Now: only with a hand in play (`gameOver` is 1 while one is) and two cards, and the bet doubles only when GetPayment took the extra gold.
- **Players:** Double Down without the gold says so and the hand goes on at the old bet.
- Check: every GetPayment and GivePayment call and every place `gameOver` is set was read. Left alone and worth a look: a player whose last gold is the bet loses the hand because the game closes at 0 gold; a dealer 21 always charges the bet a second time; winnings into a full pack are lost; a win is paid with new gold when the gambler is short.

### 192. H09 Scissors cut up other people's items
- Files: `pkg/std/tailoring/scissors.src` (after the "canceled" test, new `ScissorsItemInOwnPack`)
- Was: any cloth, hide or robe in reach could be cut.
- Now: the item must be in the cutter's own backpack, bags included. Sheep are not affected.
- **Players:** cloth on the ground or in a chest must be picked up first.
- Check: a worn item's container is its wearer, so other people's clothes never match.

### 193. H11 Dungeon drop code can pull any item into your backpack
- Files: `pkg/packethooks/packethook/packethook.src` (CheckDrop6017)
- Was: the dungeon branch looked up whatever serial the packet named.
- Now: the held item is read first. The dungeon branch runs only when the packet names that item, and works on the held item. Any other serial goes to the bad-packet counter that was already there.
- Check: return 0 lets the core handle the drop, 1 swallows it (engine packethooks). No return value changed for a normal drop.

### 194. H44 "Change Guild Master" never ends in a one-person guild
- Files: `pkg/opt/guilds/include/guilds.inc` (ChangeGuildMaster)
- Was: random draw until the result was not the master.
- Now: a message when nobody else is in the guild; the random choice is drawn from the others only.
- **Players:** a lone master is told there is nobody to hand the guild to.
- Check: it is also called from ondelete.src and the admin panel; their paths through the function are unchanged.

### 195. M56 A replaced guild master can still use an open master menu
- Files: `guilds.inc` (new `IsMasterOfGuild`), `commands/player/guilds.src`, `include/guildstonepicker.inc`
- Was: the master was checked when the menu was built, not when the click was carried out. The one-window lock was dropped by every yes/no question.
- Now: checked again after the gump in PlaceGuildstone, RemoveGuildstone, ShowMembershipGump, ShowGuildHouseManagementGump, the GuildMasterGump buttons, ManageGuildMembers, ChangeGuildName, BuyGuildColour, ManageGuildRelations, RemoveGuild, ChangeGuildHouse, ManageGuildRecruits, ChangeGuildMaster and both guildstone picker windows. YesNoguild no longer drops the lock; ChangeGuildName sets it again after CheckGuildName.
- Check: logoff.src erases the lock, so it can't stay past a logout.

### 196. M57 Page 2 of guild applicants acts on the wrong person
- Files: `guilds.src` (ManageGuildRecruits)
- Now: startat 1 and z -1, the same numbers as ManageGuildMembers.
- **Players:** page 1 shows seven applicants (was six) and the buttons act on the name next to them.

### 197. M58 A disbanded guild leaves its war and ally requests behind
- Files: `guilds.inc` (DisbandGuild)
- Was: `ClearAllRequests(guild, other)`, which expects a player and cleared nothing.
- Now: CancelRequest for war, ally, peace and breakup in every other guild.
- Check: a rename still leaves the old name in other guilds' lists. The item was approved for disband only.

### 198. M59 Applicants of a disbanded guild can never apply anywhere again
- Files: `guilds.inc` (ClearJoinGuildRequest, DisbandGuild)
- Now: ClearJoinGuildRequest takes the player out of every guild's list and always erases the player's own note. Disbanding erases the note of every applicant, offline ones too.
- **Players:** anyone stuck today is freed the next time they answer Yes to "Remove your previous request?".

### 199. M60 A guild uniform with a full pack costs 150,000 and gives nothing
- Files: `guilds.src` (ConfirmUniformPurchase)
- Now: when the uniform can't be created the 150,000 comes back in piles of at most 60,000, in the pack or at the feet.

### 200. M61 Removing a candidate moves votes to someone else
- Files: `pkg/opt/townstones/tstone.inc` (new `WithdrawCandidate`), `tstone.src` (CanselCityzenship), `textcmd/admin/removetownmember.src` (CleanupElectionMembership)
- Was: a vote stores a place in the candidate list, and the list was closed up without touching the votes.
- Now: when a candidate leaves, their votes are destroyed (those players can vote again) and votes for everyone after them move up one place. Votes already in the world keep working. A candidate is found by serial only; the old code also matched names, which could remove half a row.
- **Players:** votes stay with the person they were cast for.
- Check: the vote count drops by the destroyed votes, never below 0. The leaver's own vote is not counted twice if they voted for themselves. Votes shifted before this fix can't be put right.

### 201. M62 An old town stone window can change a finished election
- Files: `tstone.src` (program, new `LoadStoneState` and `CastVote`, OpenVoteSelectionGump), `tstone.inc` (candidato, ConvocarPleibicito)
- Was: the click worked on what the window had read when it opened.
- Now: the stone is read again after the window is answered. CastVote finds the candidate the player saw in the list as it is now, and refuses when that vote is over. Declaring candidacy needs a running election. A new poll is refused if a vote started while the mayor was typing the options.
- **Players:** an old window says "That vote is over or has changed. Please use the town stone again."
- Check: LoadStoneState replaces two written-out copies of the same block in the program. The parts that ask nothing more run inside set_critical; those that open another window let go first.

### 202. M63 Guild uniform moved into a stranger's pack
- Files: `include/guilduniform.inc` (UnEntwine, new third parameter `clicked := 0`), `guild_uniform.src` (passes 1)
- Now, as the owner decided: a click by anyone but the uniform's holder destroys the uniform and only the clicker is told. The holder's own click gives it back as before.
- Death and leaving the guild pass 0: the uniform is made visible again; it is moved only if it is in the owner's own pack, otherwise it stays where it is.
- The Broadcast to the whole shard is now a message to the clicker.
- Check: callers are guild_uniform.src, UnEquipGuildUniform and RemoveMember. "Holder" means the player whose backpack holds the hidden uniform. Anyone who can double-click another player's entwined item, for example one locked down in a house, destroys the uniform; that follows from the rule.

### 203. M74 Message board: anyone could delete or edit
- Files: `scripts/items/mboard.src`
- Now: the two boxes are checked with the same rules as their labels (own message, staff, or older than two days for delete). The boxes are still drawn for everybody; ticking one without the right gives a message.

### 204. L09 Shrine prize lost on logout during the show
- Files: `pkg/opt/shrinelords/shrinewindow.src` (SWMakePrize, SWGiveList)
- Now: every prize item is made first, then the casting show plays with the same sounds and pauses.
- **Players:** the items appear at the start of the show instead of during it.

### 205. L49 Arcomage challenge window stays open
- Files: `pkg/opt/arcomage/pvpmatch.src` (ArcoPvpInvite)
- Now: when the challenger logs out, the other player's invitation closes and they are told.

### 206. L50 Changing only the guild name or only the abbreviation is refused
- Files: `guilds.src` (CheckGuildName, ChangeGuildName), `guilds.inc` (MoveGuildRegistryEntry)
- Now: the guild's own name and abbreviation are no longer a clash. Changing nothing is cancelled and doesn't start the one-week wait.
- Check: this made capitals-only renames possible. The registry ignores case, so the old-entry cleanup would have deleted the ranks and house permissions; MoveGuildRegistryEntry now compares without case.

### 207. L51 One player can lock a town stone for everyone
- Files: `tstone.src` (program)
- Now: the stone is no longer reserved while the window is open; its state is read again after the reply (see M62).

### 208. L52 Four smaller guild faults
- 1. FormGuild refuses a player who was taken into a guild while the create window was open, before any gold is taken.
- 2. RemoveMember erases the member's rank from the registry, so a kicked Officer who comes back is not an Officer again.
- 3. ManageGuildMembers (kick, title) and ManageGuildRelations work on the list as shown, and check that the player is still a member (again after the title gump) or that the guild still exists.
- 4. ChangeGuildMaster checks that the chosen member is still in the guild. The guildstone picker checks that the clicker is still master. Ranks are not written back for someone who left while the rank window was open.
- Files: `guilds.src`, `guilds.inc` (RemoveMember, ChangeGuildMaster), `guildstonepicker.inc`
- Check: GuildListGump and DisplayGuildInfo still index a fresh ListGuilds() after the gump, so a join request can reach the neighbouring guild. Accepting an applicant does not check that the request is still open. Neither is in the finding; both left.

### 209. L53 Four smaller town stone and Donator faults
- 1. `gettowngold.src`: the treasury is read again after the amount prompt, so donations and purchases made meanwhile are kept.
- 2. `fixstone.src`: the population is counted from the citizen list instead of erased. A stone already at 0 is put right by running the command again; that also clears its mayor, election and poll, as it always has.
- 3. `playerruntowns.src`: the gold column is headed "Treasury" instead of "Donations".
- 4. `pkg/opt/Donator/donatorrecall.src`: cancelling "Set Destination" no longer stores an empty destination. Players can't use the stone in jail or where the recall spell is refused. Staff can.
- Check for 4: the new includes (`include/jailcheck`, `include/areas`) clash with nothing: `include/attributes` already brought in `include/areas`, and a script found no duplicate const or function against jailcheck. The destination itself is not checked, because staff set it.

### 210. L61 RPer stone gives the starting gear twice
- Files: `pkg/opt/roleplaying/rperstone.src`
- Now: RPerStartClass and IsRPer are read again after each window.

### 211. L65 RPer gate leaves a flag that disables the next gate
- Files: `pkg/opt/roleplaying/walk_on_rpergate.src`
- Now: the line that sets `#justgated` is commented out together with the move it belongs to.

### 212. L67 Christmas present lost to a full backpack
- Files: `pkg/opt/christmas/Christmasgifts.src`
- Now: when the coal or the present can't be created the cooldown is erased and the player is told to make room.

### 213. L69 Lootbag dump destroys whatever failed to move
- Files: `pkg/opt/lootlottery/use_lootbag.src`
- Now: the bag is destroyed only when it is empty. Otherwise it stays with what didn't fit and the player is told.

### 214. L71 Donation box list forgotten at restart
- Files: `pkg/items/donationbox/include/donationbox.inc`
- Now: the list is a saved property ("DonationBoxes", without the #).
- **Staff:** an existing box is listed again at the next item put into it (onInsert registers it).
- Check: the sweep is still paused by DONATION_SWEEP_BETA_PAUSE.

### 215. L72 Bed of nails debug message
- Files: `pkg/items/evilHomeDecor/items/bedOfNails/walkOn.src`
- Now: "I am also getting here." is gone.

### 216. L73 "Unknown Drop Location!" staff log on every pickup
- Files: `packethook.src` (CheckDrop6017, with H11)
- Now: `#PickUpItem` is erased when staff drop the held item.
- Check: staff who equip a held item instead of dropping it still get one false line at the next pickup.

### 217. L74 One missing bookshelf stops all restocking
- Files: `pkg/items/sysbook/bookShelfMonitor.src`, `commands/test/shelfstock.src`
- Now: a missing or wrong entry is deleted by its key and the loop goes on. `.shelfstock` reads the list; it was always empty before.

### 218. L83 PvP arena in use for good after a restart
- Files: `scripts/items/pvp.src`, `scripts/items/pvp2vs2.src`
- Now: the property is "#ArenaInUse", which is not saved. All ten uses are renamed; a repo-wide grep before the change found it only in these two files (plus a comment in logoff.src).
- Check: after a crash a fighter keeps `pvping` until their next logout (logoff.src erases it). Not changed.

### 219. L91 Townsfolk greeting a good friend
- Files: `scripts/include/speech.inc` (GreetFriend)
- Now: the title goes into its own variable, so the greeting still reaches the player and uses their name.
- **Players:** from loyalty 3 on, townsfolk greet with "My Friend, <name>".

### 220. E24 Guild lists loaded by scripts that don't need them
- Files: `include/guildconstants.inc`, new `include/guildlists.inc`, `guilds.src`
- Now: the arrays and the colour table are in guildlists.inc, included only by guilds.src. guildconstants.inc keeps constants and three plain variables. The new file has literals only; the colour table is still built on first use.
- Check: a script compared the old file with the two new ones: no entry lost. A grep found no other user of the moved names.

### 221. E26 Arcomage copies the whole deck to read one card
- Files: `pkg/opt/arcomage/include/arcocards.inc` (ArcoGetCard)
- Now: returns the one card from the kept deck. Every caller assigns the result to a variable, which copies it, so the deck can't be changed by accident.

### 222. E27 Text windows rebuild the letter-width table for every word
- Files: `pkg/utils/mdgumps/include/gumps_ex.inc` (GFTextWidth, new GFBuildTextWidths, GFWordWrap)
- Now: the table is built by the first GFTextWidth call of a script and kept. The 2 ms pause per word is gone. Same characters and widths.
- Check: the file-scope variable is a plain 0. The name `gft_length` is used nowhere else in live code.

### 223. E29 Smaller includes re-read config from disk
- Files: `pkg/items/doors/include/settings.inc`, `pkg/items/houseExtras/include/settings.inc`, `pkg/multis/staticHousing/include/settings.inc`, `pkg/multis/multiCommands/include/multicommands.inc`, `pkg/opt/townstones/tstone.inc`, `pkg/opt/alchemyplus/newpotions.src`
- Now: the UnloadConfigFile lines are gone.
- **Staff:** after editing one of these cfg files use `.unloadcfg` or restart.
- Check: traps (`pkg/std/fishing/crustaceantrap.inc`) already had its line removed by someone else when I got there. Still unloading, not in the item: fishing.inc, sosbottle.src, anchors.inc, findcity.inc, housing.inc, createtownstone.src, townbankstatus.src. starteqp.inc and multihouse_settings.inc were not touched.

## Loot, shared includes, config leftovers

### 224. H40 Skill bonuses from worn gear were gone after a restart
- Files: `scripts/control/skilladvancerequip.src` (DoSkillAdvance)
- Was: the skill part stopped at once when the item carried the saved mark EquippedAlready. The engine runs the equip script again for every worn item at a restart but does not save skill bonuses, so they stayed gone.
- Now: the check is gone from this one function. The total is worked out fresh from everything worn, so running it again cannot add the bonus twice.
- **Players:** +skill gear keeps working after a server restart without taking it off and on.

### 225. M49 New undead and predator steal lists could not be reached
- Already fixed by the daemon build (Undead, Animal and Daemon are in SNOOPABLE_MONSTER_TYPES in `pkg/std/snooping/snooping.src`). Nothing changed here.

### 226. O01 Random loot gave fewer items than it rolled
- Files: `scripts/include/starteqp.inc` (random loot group, Item branch)
- Was: a repeat pick was re-rolled until (n != 0), which is always true, so the second pick of the same item gave nothing.
- Now: it re-rolls until it hits an item that was not picked yet. The number of picks never exceeds the number of items, so it always ends.
- **Players:** a little more loot overall: a monster gives as many different items as it rolled.

### 227. O02 Found weapons ignored the effect chance multiplier
- Files: `scripts/include/starteqp.inc` (SetHitscript)
- Was: the multiplier was read from the armour list (onhitscriptdesc.cfg).
- Now: from the weapon list (hitscriptdesc.cfg). No number in the cfg was changed (user, 2026-12-21: "fix them as my config says.. and we will balance that later").
- **Players:** newly dropped Blinding weapons trigger 10 times as often, the Fury weapons 7 times; new Poisoned weapons carry about half the poison level (x0.5 in the cfg). Weapons already found keep what they have.

### 228. O03 21 monsters pointed at loot groups that don't exist
- Files: `config/npcdesc.cfg` (21 `lootgroup` lines; magic item chance and level unchanged)
- Was: groups 28, 30, 32, 45, 55, 58, 85, 88, 90, 92, 94, 95 and 100, none of which exist, so the group gave nothing. It was 35 monsters; the daemon build solved 14 of them.
- Now, groups approved by the owner 2026-12-21: 13 = birdcreature, babykodo, spider2. 36 = tinydragon, dragonwhelp. 37 = bluedragon, spinydragon, asiandragon, dinodragon, blackdragon, purpledragon, skeletaldragon2, giantdragon, ancientdragon. 132 = barbarianarcher. 8010 = llama2. 8023 = lizardmount, ridgeback2, flaminghorse. 8030 = savageridgeback2, boura2.
- **Players:** these monsters now drop gold and normal loot when killed.

### 229. O04 Four loot groups skipped drops because of a typo
- Files: `config/nlootgroup.cfg` (groups 75, 77, 78, 79, 1534, 1538: 8 lines)
- Was: NormalWeapon and Items. Now: NormalWeapons and Item.
- **Players:** lich lords, corrupt councillors and the shadows drop their normal weapons and dark rubies.

### 230. L92 Config leftovers
- Files: `config/equip.cfg`, `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/items/tools/config/itemdesc.cfg`
- The second `guard` outfit is gone (the engine keeps the first block of a name, so it was never worn). Eleven corpse entries for monsters that no longer exist are gone. Eight steal lines for an item called bows3 are gone (bows3 is a steal group, and its own `random` line stays). The shears named two equip scripts that don't exist and now use the normal ones. The sea serpent's scales were spelled `serpentsscale`.
- **Players:** a sea serpent gives its 5 serpent scales when carved. Shears get normal weapon bonuses when worn.

### 231. E04 Every area list was worked out again by every new script
- Files: `pkg/opt/areas/include/areapolicy.inc` (SelectParsedRealmAreas), `scripts/textcmd/test/unloadcfg.src`
- Now: the first script that needs a realm's list stores it in memory (#AreaParsed_<realm>, never saved) and all others read it there. A realm with a bad line is not shared, so its error still shows.
- **Staff:** after editing areas.cfg run .unloadcfg as before; it clears the stored lists too.

### 232. E05 The mage gear list was built again for every worn item
- Files: `scripts/include/spelldata.inc` (GetMagicEfficiencyPenalty), `scripts/include/classes.inc` (ByPassForMages)
- Now: built once per script, and only for mages. Same result.

### 233. E11 Every dice roll made four engine calls per die
- Files: `scripts/include/random.inc` (Random, RandomDiceStr)
- Now: the engine's RandomInt. Same odds. Fractions, zero and negative numbers give what they gave before.

### 234. E14 Class checks rebuilt their lists
- Files: `scripts/include/classes.inc`, `pkg/opt/summoning/checkclasse.src`
- Now: the forbidden item list is built once per script and class, and the class check reads the skills once instead of once per class. Same result.

## Crafter test faults, fixed 2026-12-22

Found by running the Crafter sheet of the test book on the test shard; the user said "fix them all". Compiled and retested in the copy, not in the repo.

- **Turning decorations** (`pkg/utils/itemUtils/include/itemUtil.inc`): CheckLosAt on the item's own tile is blocked by the item. Now CheckLineOfSight. 203 items use it.
- **Set a Trap with potions** (`pkg/std/tinkering/tinker.cfg`, `tinkeringfunctions.inc`): entries 0xfffe and 0xffff restored with their old skills (71, 77); a missing entry gives a message.
- **Bottles and flasks** (`tinkeringfunctions.inc`, `tinker.cfg`): plain glass recipes keep default colour and quality; 0x183a is Exceptional 0.
- **Omega Cache stuck after a lost connection** (`omegacache.inc`): the open mark counts only while its script runs.
- **Refining products** (`crafterboost/itemdesc.cfg`, `make_crafter_boosts.src`, `refiningitem.src`, `mendingoil.src`): StackLimit 1; one use takes one from an old stack (it used up the whole stack).
- **Names** (`tinkering/itemdesc.cfg`, `bowcraft.src`, `omegacache.inc`, `resourcemanager.inc`): plural parts use %%, plain bows have no leading space.
- **Salvage** (`salvage.src`): ends with the last item; raw materials are no candidates. The first version logged an error for items outside the three cfgs; corrected the same day.
- **Single-click text (test C111), not changed:** the SingleClick package stays off. TazUO sends no single-click for ordinary items while tooltips are on (DelayedObjectClickManager.cs), so switching it on would show nothing.
- **Tailoring console error, fixed later the same day** (`tailoringfunctions.inc:321`, `pkg/systems/crafting/include/craftingfunctions.inc:144`): cloth and other materials without a tailoring.cfg entry logged "GetConfigStringArray: Expected ApplicObj" at both places. Both now check the entry first. Retested in the copy with cloth (10 categories) and leather (5): no new errors.

## Paladin test faults, fixed 2026-12-22

Found by running the Paladin sheet of the test book; the user said "fix everything else". Compiled and retested in the copy, not in the repo.

- **Training dummies and archery butte** (`pkg/std/training/dummy.src:17`, `archery_butte.src:66`): `who.weapon.skillid` doesn't exist, so every weapon trained Wrestling and every bow was refused. Now `GetSkillIdByAttributeId( who.weapon.attribute )`. Sword, mace, fencing, bare hands and bow retested; both stop at 25.
- **Teleport** (`pkg/std/spells/teleport.src:90, 116`): the two multi checks ended without a word. Messages for players added.
- **Mage staff damage (test P56), not changed:** the user wants it left alone. The Mage problem is the Staff of Nagash, not staff hits.

## Scroll faults and Warrior tests, 2026-12-22

The user said "fix the open scroll things". Compiled and retested in the copy, not in the repo.

- **Console error for refused scrolls** (`scripts/include/spelldata.inc`, `ScrollSpellReachedCast`): it read the pid of a script that had already ended. The pid is read once, first.
- **Scroll used up on a circle refusal** (`spelldata.inc`, `TryToCast`): a Warrior lost a Bless or Cure scroll to "This spell is above your magical abilities.", though 3.2.0 promised to keep it. Magery scrolls are checked before the casting options are taken. The early check in the delay loop never refuses a Magery spell, because `UseCircle` is empty for circles 1 to 20.
- **Found by the Warrior sheet, fixed the same day on the user's word** (compiled and retested in the copy, not in the repo):
  - Worn-out armor (`pkg/systems/combat/hooks/omegaattack.inc`, `GetHitArmor`, test W31): armor whose AR rounds down to 0 was skipped, so it never broke. It is the fallback now when nothing with AR covers the spot. A robe over it takes the hits first.
  - `.showclasse` (`scripts/textcmd/player/showclasse.src`, test W72, now W84): names the higher class.
  - `scripts/ai/titlemaster1.src:190`: no more console error each time the title window opens.
  - `scripts/ai/titlemaster1.src`, `FillInArrays`: the class title offered is the one of the higher class (it was the first in a fixed order). Asked for by the user, retested in the copy: two classes both ways, eight single classes, no class, picking a title.
- **Not a fault: curses take more from Warriors** (test W36, now W83). The user: Warriors take increased magic damage. Level 6 against no class: 55 and 32, Mass Curse 72 and 48. The code is right and unchanged; the old test text was wrong.
- **Staff of Nagash:** no change now, a balance decision for later (user).

## Accounts tests, 2026-12-22

All 99 tests of the Accounts sheet run by script on the test copy: 95 pass, 3 broken, 1 waited for a decision. Fixed in the working tree the same day, except the login wait (engine), and retested on the shard: AL075, AL078, AL094 and both trainers pass.

**Faults**
- **Window answers read with `data.keys()`:** a window's answer lists its buttons only through `data.keys`, without brackets; with brackets the loop runs zero times. Broken by the late September review (commits cdd3ef2, 9164261).
  - `pkg/opt/ipban/textcmd/admin/ipban.src` 147: "Remove IP" does nothing (AL094).
  - `scripts/ai/merchant.src` 1145 and `scripts/ai/animaltrainer.src` 774: skill training takes no gold and teaches nothing.
  - `pkg/opt/omegamounts/textcmd/test/mountdyerarity.src` 227: same fault, seen in the code only.
  - Taking the brackets out was tested in the copy for the first three: the ban goes, and 333 gold buys skill 0 to 33.3. All four compile.
  - `.claude/skills/escript-gotchas` rule 22 gives the advice that caused it and needs this exception.
- **Player vendor hover text (AL078):** it says "50 arrows" where the buy list says "arrow". `toolTips.src` looked only for the NPC merchants' storage bag 0x1966A, but player vendors keep their stock in 0xE7C boxes (`playermerchant.src`). New `IsVendorStock` knows both.
- **Pet owner line (AL075):** `mobiledata.src` adds it for staff only; the 3.0.6 changelog says the owner sees it. Now every player sees it, unless the master is a monster.
- **Login wait:** with `UseSingleThreadLogin=1`, a character refused while entering the world holds up every other login for about 2.5 minutes (measured 152 s). Players already in the world are not affected. The cause is in the engine: the logout delay is slept on the login thread. Proven on the engine's own test shard with the 2026-12-18 nightly: a 20 s delay blocks logins 20 s, 45 s blocks 46 s, no delay or `UseSingleThreadLogin=0` does not block. Not worked around in the scripts; reported as polserver issue #1027.

**Decided: stays as it is**
- **AL031:** a player who reconnects at once stays paralysed until the spell runs out. `logon.src` clears it, `reconnect.src` does not. Clearing it would let players escape Paralyze by relogging.

## World, travel and death tests, 2026-12-22

Sheet brought up to 3.2.2 (15 new tests, SW195-SW209) and run on a copy of the shard. 81 pass, 11 out of date, 6 broken, 1 skipped, 3 for the real client. Nothing was changed in the repo.

Faults, all open:
- **Undead champion's skull has no name** ("Skull of <uninitialized object>", colour 1945): `pkg/opt/champspawns/include/titles.inc` GetSkullTypes has four entries, the undead spawn is the fifth (SW198).
- **Towns on the played map aren't known.** `CheckCity()` (`scripts/include/checkcity.inc`) only knows the old britannia map; `IsInACity()` and `IsInAProtectedCity()` (`scripts/include/areas.inc`) use the old coordinates. Fruit seeds and beehives can be placed in the middle of Shandalaar (SW183, SW184), and the looting report and jail in towns can't start.
- **The Globe of Sosaria does nothing**: no item runs `globeofsosaria.src`, and FindRandomTownStone only searches "britannia" (SW194).
- **Blank rune message**: `recall.src` line 52 tests UOBJ_RUNE (0x1F14), blank runes are 0x1F17 (SW131).
- **No day or night on the played maps**: `daynight.src` only changes the old map's light regions (SW188).
- Small: "You cannot recall while hidden" can never show; no item uses `shrinewalkon.src` or `dundee:resfield`; the life crystal's "freedeath" is read by nothing; `.suicide` and the first campfire write a harmless console error; Heal's message shows more than was missing; an axe on bare ground gives no reason.

**Fixed 2026-12-22, on the user's word** (both tested on the copy):
- **Day and night** on all five played maps: `regions/light.cfg` (Day... and Under... regions) and `pkg/std/daynight/daynight.src` (level taken from the time, one clock for every map). Dungeons keep level 10.
- **Globe of Sosaria** as on the live shard: script and name back on item 0x3660, 8 hours, own town stone first, never Randorin, on `britannia_alt`. Globes built from the carpentry deed stay decoration.

## Guilds, quests and chat tests, 2026-12-22

Sheet brought up to 3.2.2 (11 new tests, SW210-SW220) and run on a copy of the shard. Of 115 tests, 104 pass, 5 are out of date and 6 are broken. The power hour and the 15 minute macro check were shortened in the copy. Nothing was changed in the repo.

Faults, all open:
- **Sutek's portals bring no boss and never go away** (SW057). `pkg/opt/quests/ai/sutek.src` lines 170 and 172 start "misc/deleter" and "misc/soulwhispererportal". Inside a package that means `pkg/opt/quests/misc/...`, which doesn't exist. Broken since 2026-09-28. "::misc/..." worked in the test copy: three bosses, no portals left. No other package has the same mistake (all start_script and run_script calls checked).
- **A guild rank's Manager and Lockdown permissions do nothing** (SW041). `pkg/multis/house/multiSign/use.src` line 356 shows the buttons for "house_manager", but the buttons then ask for IsFullHouseManager.
- **Hair, beard and backpack colours can't be bought** (SW103): `.hairshop` needs a colour pedestal (0x1223) between 5129,1161 and 5210,1215. No saved world has one there, the beta saves included. The map itself has 330 of these pedestals, but none in that box, each group in one colour: decoration.
- **Chess** (SW086): in the chess board script black's answer isn't kept, so black's Quit does nothing. New Game and Offer Draw only end the game.
- **`.move` doesn't fill a half-full stack** (SW096): `move.src` looks at `stackables[0]`. `.movebag` does it right.
- **`.commands` misses `.redeed` and `.servertime`** (SW088): `redeed.src` and `serverTime.src` have no `// Synopsis:` line.
- Small: an empty guild abbreviation is refused as "illegal characters"; someone recruited by an ordinary member gets a second window; the uniform window writes "150000k".

## Cities and seven faults, fixed 2026-12-22

On the user's word: `CheckCity` and seven of the eight faults the World and Guilds tests had left open. Compiled (0 errors) and played on a separate copy of the shard.

- **Cities** (SW183, SW184): `CheckCity` (`scripts/include/checkcity.inc`) is `IsInACity` now, any region of type City. Fruit seeds and beehives are refused in Shandalaar and allowed outside. An explosion potion of strength 3 reaches 3 tiles outside and 2 inside.
- **Sutek** (SW057): `::misc/deleter` and `::misc/soulwhispererportal`. A boss came through each portal.
- **Guild house ranks** (SW041): `HouseSign_CanUseTools` and `HouseSign_RankMayPick` in `housesigngump.inc`, used by the classic and the custom sign. The custom sign had the same fault. Tried on both: no ticks, Lockdown, Manager, both, banned, co-owner, owner.
- **Undead champion's skull** (SW198): "Skull of Death", hue 3015.
- **`.move`** (SW096): an open stack is looked up for every item. One and two colours tried.
- **Chess** (SW086): Quit, New Game and Offer Draw from both sides, walking away, and a click on the piece's own square.
- **Blank rune** (SW131): Recall, and Gate, which had the same fault.
- **`.commands`** (SW088): `.redeed` and `.servertime` are listed.
- Not changed: the hair shop's dye pedestal (SW103) waits for a place on the map.

**Other code that still uses the old map, found by a search (fixed 2026-12-23, next section):**
- `scripts/include/skillpoints.inc`, "Ocllo Extention": no combat skill gain in 3562-3793, 2410-2729 on every map. In Sosaria that is part of The Veyn Wilds, Bog of Desolation, The Veynmire and The Mourning Peaks.
- `pkg/packethooks/packethook/packethook.src`: "You can't drop items inside of a dungeon" tests the old dungeon area 5125-7167, 0-2303. It takes in towns and mines and misses the dungeons south of it and on the other maps.
- `scripts/include/areas.inc` `CheckPoz()`: the old arena, Wind, jail, newbie dungeon and race gate boxes refuse Recall and Gate on every map.
- `pkg/std/cartography/cartography.src` never sets the map's facet, and the ready-made maps in `makemap.src` are the old towns.
- `scripts/textcmd/player/hairshop.src`: the shop box is an old spot, today inside the Lair of Golaroth.
- `scripts/include/findcity.inc` `WhatCityAmIIn` ignores the map; only the bank name on notes comes from it.
- The box 5508-5527, 1655-1674 (old 2v2 arena) in `areas.inc` IsInAntiMagicArea and `pkg/opt/summoning/processpoisonmod.src`.
- Staff only: `config/golocs.cfg` and `.home`.

## Leftovers of the old map, fixed 2026-12-23

The list at the end of the section above, on the user's word. Compiled (0 errors) and played on a separate copy of the shard; 12 scripted checks, all passed.

- **No skill gain box** (`skillpoints.inc`): out. No-gain areas may come back later as an area tick. The Safe tick and the jail still stop gains.
- **Dungeon drop rule** (`packethook.src`): `IsInDungeon()`, any region of type Dungeon. Refuses blocking items only. Later the same day: the lookup in `tiles.cfg` goes by graphic, not objtype, so custom items that block nothing (house deeds, throwing weapons) can be dropped; not compiled or tested. Anvil and sewing kit tried in 10 places on five maps.
- **`CheckPoz()`** (`areas.inc`, `customspells.inc`): out. In the beta data of 2026-12-18 only five places, all in Tokuno, have "No Recall To" ticked, and the jail has no ticks at all.
- **Maps** (`cartography.src`, `makemap.src`, new `mapfacets.inc`): facet, edges, names, today's towns. Two faults found on the way: a second local map joined the first one's pile and changed it, and unrolling destroyed the whole pile, even with a full backpack.
- **Hair shop** (SW103): disabled with a message until it has a place. `HAIRSHOP_OPEN` in `hairshop.src`.
- **`WhatCityAmIIn`** (`findcity.inc`): the region the engine gives, so the map counts. The note from a Shandalaar banker says "Shandalaar".
- **2v2 arena box** (`areas.inc`, `processpoisonmod.src`): out.
- **`.info` Goto/Send**: opens `.go`; `config/golocs.cfg` deleted.
- Decided, no change: `.home` is the staff meeting place on the old map. Fruit trees and beehives stay refused in farm areas such as Shandalaar Farmlands.

## Edit sites

Line numbers as of this log, one per changed block.

- `config/corpses.cfg`: 12, 30, 48, 536, 567, 740, 1174
- `config/equip.cfg`: 2140
- `config/itemdesc.cfg`: 463
- `config/nlootgroup.cfg`: 655, 675, 683, 691, 714, 4773, 4789
- `config/npcdesc.cfg`: 25149, 26109, 36039, 38172, 38848, 39213, 39350, 40474, 41780, 43278, 44912, 81157, 103603, 114153, 118025, 129194, 135565, 148246, 148367, 148448, 148637, 148714, 148755, 148836, 148957, 148998, 151886, 151927, 151968, 152009, 152050, 152091, 152132, 152173, 152214, 152255, 152296, 154040
- `pkg/items/beds/bed/use.src`: 12, 51, 74, 169, 261, 280, 317, 379, 398, 424
- `pkg/items/beds/config/itemdesc.cfg`: 49
- `pkg/items/containers/backPack/use.src`: 9, 23, 59
- `pkg/items/containers/bookshelf/canInsert.src`: 1
- `pkg/items/containers/bookshelf/canRemove.src`: 4, 28
- `pkg/items/containers/commands/test/wipestoragearea.src`: 48, 68
- `pkg/items/containers/container/use.src`: 9, 36
- `pkg/items/deed/include/carpet.inc`: 9, 286
- `pkg/items/donationbox/include/donationbox.inc`: 9
- `pkg/items/doors/include/settings.inc`: 27
- `pkg/items/evilHomeDecor/items/bedOfNails/walkOn.src`: 36
- `pkg/items/houseExtras/hteleporter/houseTeleporterKit.src`: 52, 111
- `pkg/items/houseExtras/hteleporter/teleporterFunctions.src`: 14, 46, 66, 100, 116
- `pkg/items/houseExtras/include/settings.inc`: 27
- `pkg/items/keys/include/key.inc`: 58
- `pkg/items/keys/keyRing/use.src`: 20
- `pkg/items/sysbook/bookShelfMonitor.src`: 47
- `pkg/items/sysbook/commands/test/shelfstock.src`: 27, 41
- `pkg/items/tools/config/itemdesc.cfg`: 17
- `pkg/multis/boat/commands/gm/whereBoat.src`: 13, 22
- `pkg/multis/boat/multi/listener.src`: 54, 113, 337, 401
- `pkg/multis/boat/plank/walkOn.src`: 1, 19, 41
- `pkg/multis/customhousing/include/house.inc`: 11, 376, 729, 800, 905, 974, 1023, 1081
- `pkg/multis/customhousing/sign.src`: 111, 209, 445, 495, 550, 622, 1009, 1041, 1095, 1140, 1326, 1424
- `pkg/multis/house/include/placement.inc`: 12, 42, 99, 119, 140
- `pkg/multis/house/multiDeed/changeOwner.src`: 5, 49, 72
- `pkg/multis/house/multiDeed/use.src`: 179, 243, 277, 315
- `pkg/multis/house/multiSign/control.src`: 16, 453
- `pkg/multis/house/multiSign/use.src`: 358, 381, 414, 448, 498, 548, 612, 658, 712, 753, 827, 899, 951, 971, 1308, 1498, 1560, 1659, 1746, 1968, 2072, 2088, 2168, 2226, 2251, 2288, 2311
- `pkg/multis/multiCommands/include/multicommands.inc`: 62
- `pkg/multis/staticHousing/include/settings.inc`: 29
- `pkg/multis/staticHousing/lockunlock.src`: 151, 236, 295, 362, 385
- `pkg/multis/staticHousing/sign/control.src`: 70, 87
- `pkg/multis/staticHousing/sign/use.src`: 481, 535, 598, 664, 771, 820, 1046, 1185, 1279, 1364, 1401, 1475, 1486
- `pkg/opt/Donator/donatorrecall.src`: 12, 77, 105
- `pkg/opt/GMItems/grarkshep.src`: 9, 74
- `pkg/opt/GMItems/warfork_usescript.src`: 6, 25, 41
- `pkg/opt/MagicWands/magicwands.src`: 63
- `pkg/opt/alchemyplus/kegvat.inc`: 200
- `pkg/opt/alchemyplus/newpotions.src`: 58, 135, 267, 348, 602
- `pkg/opt/alryc/textcmd/test/editcharacter.src`: 106
- `pkg/opt/arcomage/include/arcocards.inc`: 216
- `pkg/opt/arcomage/pvpmatch.src`: 112
- `pkg/opt/areas/include/areapolicy.inc`: 27, 364
- `pkg/opt/areas/textcmd/admin/areas.src`: 157, 242, 323, 553
- `pkg/opt/areaspawner/include/areaspawner.inc`: 459, 1430, 1620, 1685
- `pkg/opt/areaspawner/include/areaspawnergump.inc`: 449, 777
- `pkg/opt/champspawns/scripts/control.src`: 14
- `pkg/opt/champspawns/scripts/oncreate.src`: 1
- `pkg/opt/christmas/Christmasgifts.src`: 43, 61
- `pkg/opt/crafterboost/refiningitem.src`: 40, 102
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`: 907, 3020, 3878, 5429
- `pkg/opt/earth/earthportal.src`: 122
- `pkg/opt/earth/summonmammals.src`: 11
- `pkg/opt/farming/clean.src`: 6
- `pkg/opt/farming/gethoney.src`: 60
- `pkg/opt/farming/seed.src`: 27, 49
- `pkg/opt/guilds/commands/player/guilds.src`: 12, 174, 223, 375, 398, 452, 521, 1096, 1224, 1264, 1332, 1360, 1381, 1439, 1455, 1512, 1568, 1849, 2341, 2407, 2527, 2600, 2675, 2695, 2824, 2852, 2873, 2927, 2939, 2965, 3178, 3307, 3376, 3440
- `pkg/opt/guilds/guild_uniform.src`: 10
- `pkg/opt/guilds/include/guildconstants.inc`: 74, 89
- `pkg/opt/guilds/include/guildlists.inc`: new file
- `pkg/opt/guilds/include/guilds.inc`: 39, 96, 534, 579, 642, 670, 692, 903
- `pkg/opt/guilds/include/guildstonepicker.inc`: 36, 216, 273
- `pkg/opt/guilds/include/guilduniform.inc`: 71, 96
- `pkg/opt/ipban/textcmd/admin/ipban.src`: 18, 139, 153, 231
- `pkg/opt/loot/antiloot.inc`: 106
- `pkg/opt/lootlottery/include/lootlottery.inc`: 150
- `pkg/opt/lootlottery/use_lootbag.src`: 15
- `pkg/opt/necro/wraith_breath_delay.src`: 9, 33
- `pkg/opt/necro/wraithform.src`: 43
- `pkg/opt/omegacache/omegacache.inc`: 478, 504, 521, 872, 903, 950, 1116, 1261, 1507, 1567, 1663, 1698, 1766, 2295, 2313, 2329, 2355
- `pkg/opt/orcs/bloodmist.src`: 28
- `pkg/opt/orcs/swallow.src`: 22, 38
- `pkg/opt/orcs/thing.src`: 94, 116
- `pkg/opt/orcs/unseen.src`: 35
- `pkg/opt/quests/ai/broodkinenvoy.src`: 60
- `pkg/opt/quests/ai/sutek.src`: 500
- `pkg/opt/quests/giverwindow.src`: new file
- `pkg/opt/quests/include/questdeath.inc`: 34
- `pkg/opt/quests/include/questnpcgump.inc`: 20, 65, 75, 123, 157, 190
- `pkg/opt/quests/include/queststate.inc`: 59, 78, 150, 220, 233, 455, 471, 482, 622, 634, 642
- `pkg/opt/rituals/altar/create.src`: 6, 15, 38
- `pkg/opt/rituals/altar/gump.inc`: 140
- `pkg/opt/rituals/captor/control.src`: 35
- `pkg/opt/rituals/include/altarquest.inc`: 4, 38
- `pkg/opt/rituals/include/rituals.inc`: 940
- `pkg/opt/roleplaying/rperstone.src`: 82, 245
- `pkg/opt/roleplaying/textcmd/coun/macrotest.src`: 51
- `pkg/opt/roleplaying/textcmd/player/rc.src`: 11
- `pkg/opt/roleplaying/walk_on_rpergate.src`: 23
- `pkg/opt/shrinelords/shrinewindow.src`: 318, 330
- `pkg/opt/spawnpoint/despawner.src`: 43
- `pkg/opt/spawnpoint/destroypoint.src`: 48, 57
- `pkg/opt/spawnpoint/spawnpointmanager.src`: 208
- `pkg/opt/summoning/checkclasse.src`: 9
- `pkg/opt/summoning/processpoisonmod.src`: 132
- `pkg/opt/testbed/include/testbedmenu.inc`: 701, 1006
- `pkg/opt/townstones/textcmd/admin/fixstone.src`: 28
- `pkg/opt/townstones/textcmd/admin/gettowngold.src`: 54
- `pkg/opt/townstones/textcmd/admin/removetownmember.src`: 143
- `pkg/opt/townstones/textcmd/player/playerruntowns.src`: 60
- `pkg/opt/townstones/tstone.inc`: 169, 208, 231, 455, 926
- `pkg/opt/townstones/tstone.src`: 651, 665, 880, 889, 904, 913, 1082, 1119
- `pkg/opt/versebook/Bardic_Boulders.src`: 113
- `pkg/opt/versebook/Life_Balance.src`: 111, 123, 133
- `pkg/opt/versebook/ai_spirit_flock.src`: 122, 172
- `pkg/opt/versebook/explode_corpse.src`: 43, 86
- `pkg/opt/versebook/include/versefunctions.inc`: 588
- `pkg/opt/warriorforhire/include/wfhescrow.inc`: 313
- `pkg/opt/warriorforhire/resetwfhdeaths.src`: 3
- `pkg/opt/warriorforhire/warrior.src`: 99, 639, 793, 976
- `pkg/opt/warriorforhire/warriorforhire.src`: 1
- `pkg/opt/zuluitems/hairdye.src`: 589, 613
- `pkg/opt/zuluitems/infernotrap.src`: 13
- `pkg/packethooks/doubleclick/doubleclick.src`: 47
- `pkg/packethooks/packethook/packethook.src`: 87, 112
- `pkg/std/blacksmithy/meltdown.src`: 51, 80, 151, 184, 224, 241
- `pkg/std/bowcraft/bowcraft.src`: 315
- `pkg/std/bulkorders/bulkorder.inc`: 16, 286, 371, 445, 461, 509
- `pkg/std/bulkorders/bulkorder_generation.inc`: 67, 77, 85, 96, 105, 173, 197, 218, 288, 384, 403
- `pkg/std/bulkorders/bulkorder_matching.inc`: 55, 99, 162, 177
- `pkg/std/bulkorders/bulkorder_templates.cfg`: 652, 754, 1135, 1435
- `pkg/std/bulkorders/bulkorderbook.src`: 62, 175, 286, 304
- `pkg/std/bulkorders/bulkorderdeed.src`: 161, 205
- `pkg/std/carpentry/carpentry.src`: 214
- `pkg/std/cooking/cooking.src`: 84, 101, 251
- `pkg/std/cooking/grinding.src`: 105, 282
- `pkg/std/dundee/globeofsosaria.src`: 2, 28
- `pkg/std/fishing/crustaceantrap.inc`: 104, 183, 227
- `pkg/std/fishing/crustaceantrap.src`: 32
- `pkg/std/fishing/fishing.inc`: 12, 80, 146, 320, 335, 354, 452, 461
- `pkg/std/fishing/fishing.src`: 57
- `pkg/std/fishing/magicfish.src`: 218
- `pkg/std/fishing/taxidermy.src`: 32
- `pkg/std/runebook/runeconversion.src`: 83
- `pkg/std/salvage/salvage.src`: 167, 241, 260, 279, 295
- `pkg/std/snooping/stealme.cfg`: 4201, 4217, 4233, 4249, 4265, 4281, 4297, 4313
- `pkg/std/spells/SpellBook_Can_Insert.src`: 40
- `pkg/std/spells/blade_spirit.src`: 53
- `pkg/std/spells/magiclock.src`: 62
- `pkg/std/spells/magictrap.src`: 71
- `pkg/std/spells/start.src`: new file
- `pkg/std/spells/vortex.src`: 51
- `pkg/std/tailoring/scissors.src`: 73, 263
- `pkg/std/tailoring/unstitch.src`: 43, 78, 118, 136
- `pkg/std/tinkering/tinkeringfunctions.inc`: 32, 146, 168, 198, 252, 266, 634, 705
- `pkg/std/training/archery_butte.src`: 32, 112
- `pkg/std/traps/include/canSetTrap.inc`: new file
- `pkg/std/traps/trapScripts/setTrap.src`: 4, 39, 66
- `pkg/std/treasuremap/decodemap.src`: 89
- `pkg/std/veterinary/vet.src`: 22, 120, 210, 283, 454, 483
- `pkg/systems/accounts/hook/onLogin.src`: 67
- `pkg/systems/adminpanel/include/adminactions.inc`: 50
- `pkg/systems/adminpanel/textcmd/coun/adminpanel.src`: 1122, 1810
- `pkg/systems/attributes/textcmd/admin/setglobalmultipliers.src`: 395
- `pkg/systems/attributes/textcmd/admin/setplayermultipliers.src`: 407
- `pkg/systems/combat/config/itemdesc.cfg`: 2400, 2514, 2627
- `pkg/systems/combat/dualplanaronhit.src`: 33, 50, 113
- `pkg/systems/combat/herd.src`: deleted
- `pkg/systems/combat/hooks/omegaattack.inc`: 330
- `pkg/systems/combat/include/hitscriptinc.inc`: 383, 425
- `pkg/systems/crafting/include/craftmenu.inc`: 412, 1177, 1299, 1325, 1342, 1505, 1756, 2075, 2167, 2206, 2225
- `pkg/systems/npcpanel/textcmd/coun/npcpanel.src`: 1901, 1969
- `pkg/systems/onlineCount/commands/dev/restartCheatCount.src`: 15
- `pkg/systems/playervendor/playermerchant.src`: 28, 79, 114, 133, 461, 476, 561, 578, 632, 682, 696, 708, 734, 761, 1258, 1283, 1304, 1485, 1531, 1547, 1657
- `pkg/systems/playervendor/vendordeed.src`: 7, 40, 86
- `pkg/utils/mdgumps/include/gumps_ex.inc`: 227, 275, 328
- `pkg/utils/security/include/report.inc`: 26
- `scripts/ai/animaltrainer.src`: 108, 225, 295, 433, 482, 495, 546, 650
- `scripts/ai/banker.src`: 90, 125, 562, 608
- `scripts/ai/bankerorder.src`: new file
- `scripts/ai/chaosmultikillpcs.src`: 105, 159, 268
- `scripts/ai/chaosspellkillpcs.src`: 138
- `scripts/ai/combat/broodabilities.inc`: 69, 97, 130, 274, 295
- `scripts/ai/combat/chaosfight.inc`: 5, 59, 167, 196, 289
- `scripts/ai/combat/fight.inc`: 296
- `scripts/ai/combat/orcabilities.inc`: 435, 447, 456, 508, 563, 572, 615, 715, 764, 1027, 1043, 2464
- `scripts/ai/combat/plantabilities.inc`: 15
- `scripts/ai/combat/predatorabilities.inc`: 31, 143
- `scripts/ai/combat/trollabilities.inc`: 444
- `scripts/ai/dragonking.src`: 53, 61
- `scripts/ai/fastkillpcs.src`: 45
- `scripts/ai/gambler.src`: 280
- `scripts/ai/glutton.src`: 69
- `scripts/ai/highpriest.src`: 232, 265, 370, 382, 422, 460, 511
- `scripts/ai/instakillguard.src`: 108
- `scripts/ai/main/barracoon.inc`: 45
- `scripts/ai/main/chaoskillpcsloop.inc`: 4, 33, 61, 121, 132
- `scripts/ai/main/killpcsloop.inc`: 31, 119, 132
- `scripts/ai/merchant.src`: 1045, 1395, 1420, 1434
- `scripts/ai/mimickillpcs.src`: 48, 76, 111
- `scripts/ai/newbiemultikillpcs.src`: 255
- `scripts/ai/quagkillpcs.src`: 51
- `scripts/ai/setup/modsetup.inc`: 16, 54, 74, 91, 101
- `scripts/ai/soulwhisperer.src`: 497
- `scripts/ai/spiderlord.src`: 47
- `scripts/ai/sum.src`: 36, 141, 162, 178, 196
- `scripts/ai/tamed.src`: 17, 53, 97, 251, 473, 482, 522, 548, 559, 909, 1048, 1134, 1181, 1255, 1369, 1400, 1446, 1769
- `scripts/ai/triwolf.src`: 51
- `scripts/ai/waterdragonking.src`: 54, 62
- `scripts/control/can_remove_container.src`: 54
- `scripts/control/skilladvancerequip.src`: 213
- `scripts/include/NameChecker.inc`: 80
- `scripts/include/canstack.inc`: 127
- `scripts/include/classes.inc`: 86, 116, 124, 194, 732, 752, 919
- `scripts/include/dotempmods.inc`: 476
- `scripts/include/housesigngump.inc`: 23
- `scripts/include/housing.inc`: 48, 286
- `scripts/include/ipban.inc`: 14, 98
- `scripts/include/itemutil.inc`: 600
- `scripts/include/npccast.inc`: 251
- `scripts/include/random.inc`: 28, 90
- `scripts/include/resourcemanager.inc`: 37, 48, 81, 119, 166, 261, 822
- `scripts/include/speech.inc`: 231, 245
- `scripts/include/spelldata.inc`: 271, 338, 624, 1518, 1799
- `scripts/include/starteqp.inc`: 1510, 6582
- `scripts/items/mboard.src`: 183
- `scripts/items/pvp.src`: 17, 49, 302
- `scripts/items/pvp2vs2.src`: 19, 29, 222, 300, 804, 1036
- `scripts/start.src`: 20
- `scripts/textcmd/admin/destroyomegacache.src`: 28, 59
- `scripts/textcmd/admin/equip.src`: 138, 160
- `scripts/textcmd/admin/gcmds.src`: 181, 192
- `scripts/textcmd/admin/globalnoloot.src`: 8
- `scripts/textcmd/admin/resetpw.src`: 3, 14
- `scripts/textcmd/coun/notes.src`: 71
- `scripts/textcmd/coun/page.src`: 159
- `scripts/textcmd/gm/changename.src`: 15
- `scripts/textcmd/gm/changesex.src`: 12
- `scripts/textcmd/gm/iteminfo.src`: 660, 698, 767, 779, 1137, 1152, 1605, 1744, 1763, 2097, 2119, 2165, 2186, 2198, 2293, 2723, 3217, 3248, 3333, 3433, 3538
- `scripts/textcmd/gm/silence.src`: 30
- `scripts/textcmd/player/cache.src`: 80
- `scripts/textcmd/player/move.src`: 34, 107
- `scripts/textcmd/player/movebag.src`: 36, 129
- `scripts/textcmd/player/movebankcoin.src`: 55, 115
- `scripts/textcmd/seer/info.src`: 593, 641, 779, 936, 966, 1133, 1293, 1370
- `scripts/textcmd/test/unloadcfg.src`: 5
