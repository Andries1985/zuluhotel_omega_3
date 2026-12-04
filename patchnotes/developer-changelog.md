# Developer Changelog - v3.1.6

Range: `4b33e90` (develop merge of Patch-3.1.5, PR #120)..Patch-3.1.6 (commit `5bf8969` of 2026-12-04, plus the beta-log fixes in section 21)
Branch: Patch-3.1.6 (created 2026-11-26 from `origin/develop` at `8ecb76a`)
Date: 2026-11-26 to 2026-12-04

---

## Scope Summary

- Total files changed: 129 (43 added, 76 modified, 10 deleted, 0 renamed).
- Net textual delta: about +13,300 / -2,900 (`git diff --cached --shortstat 4b33e90`), of which about 5,400 lines are generated data or documents: `pkg/opt/omegamounts/mountdyes.cfg` +2,938 (one `Hue` line per droppable hue, a test labelling for now), `pkg/opt/omegamounts/huenames.cfg` +1,078 (generated from hues.mul) and the three patch-note documents. Earlier estimate for the code alone: about +4,700 / -2,280 (Omega Mounts alone +2,312 / -1,336, most of the deletions being the 10 removed mount-stone scripts; the 2026-12-03 bug-fix round about +1,780 / -830, most of the deletions being the old Alchemy Plus target flow in `alchemyplus.src`; the Arcomage art board +456 / -42). No binaries changed. The Arcomage artwork itself is client-side (`gumpartLegacyMUL.uop`, gump ids 13000-13115) and not in this repo.
- Two sources:
  - `34342c3` (Sylvash, 2026-11-08), merged to develop by PR #121 (`8ecb76a`) after Patch-3.1.5 merged. It is in none of the 3.1.5 docs, so it is recorded here as the first 3.1.6 change.
  - Working tree: `pol.cfg` `WatchRPM` turned off; staff Omega Cache slot gump; house deed transfer no longer refills lockdown/secure/cache counts; new `.cachecount` player command; pet/mount food and mount hunger rework; Christmas gift cooldown from ZH2.5; Omega Mounts (whistle, mount certificates, Mount Dyes, Mount Dye Station) replacing the vanity and donator mount stones; a 2026-12-03 round of bug fixes (sections 8-16): container loot throttle vs script moves, Runic Atlas newbie, Orichalcum ingot name, bag balls movable, player auto-eat, Alchemy and Alchemy Plus on the shared crafting menu with an Alchemy Machine deed, Ornate/Skull Axe magic loot, batch item ID on corpses and throwing-weapon names; the Arcomage illustrated board (section 17); vanity shop categories (section 18); Elven Alchemist's Table skill and a craftable Glassblowing Table (section 19); Christmas decorations per town and realm with `.capturechristmas` (section 20).
- Largest shifts:
  - `pkg/opt/omegamounts/mountdyes.cfg` (+2,938, new) and `huenames.cfg` (+1,078, new) - generated: the Mount Dye tier lists (`_export_mountdye_tiers.py`, a test labelling until the shard owner's list arrives) and hue names from the client's hues.mul
  - `scripts/textcmd/gm/capturechristmas.src` (+156, new), `pkg/opt/christmas/christmasdeco.inc` (+151, new) - Christmas decorations recorded per town and realm
  - `pkg/opt/alchemyplus/alchemyplus.src` (+24 / -739) - old target-an-ingredient flow replaced by a thin wrapper; brewing moved to `alchemyplus.inc` (+459, new)
  - `pkg/opt/alchemyplus/alchemyplusmenu.cfg` (+331, new) and `pkg/std/alchemy/alchemymenu.cfg` (+302, new) - the two alchemy recipe menus
  - `pkg/systems/crafting/include/craftmenu.inc` (+231 / -18) - 4th material slot, `RequiresCProp`, data-driven material families, cost divider
  - `pkg/std/alchemy/alchemyfunctions.inc` (+138 / -43) - Alchemy menu and brewing loop
  - `pkg/opt/arcomage/include/arcogump.inc` (+316 / -34) - Arcomage art board beside the classic board; `pkg/opt/arcomage/config/cards.cfg` (+103) - a `Gump` line per card
  - `pkg/opt/omegamounts/` (+2,250 code plus the generated 1,078-line `huenames.cfg`, new package, 18 files) - Omega Mounts; biggest pieces `include/omegamounts.inc` (+630), `textcmd/admin/omegamountadmin.src` (+336), `include/omegagumps.inc` (+334), `itemdesc.cfg` (+299)
  - `pkg/opt/Donator/` (-669 in 4 deleted stone scripts, -116 in 4 deleted test commands, -35 deleted `include/playertown.inc`, `itemdesc.cfg` +2 / -44) - donator mount stones removed
  - `pkg/opt/vanityshop/itemdesc.cfg` (+2 / -224) and `mountstone.src` (-173, deleted) - mount stones moved out
  - `pkg/opt/omegacache/textcmd/player/cachecount.src` (+92, new) - `.cachecount` journal query for client scripts
  - `scripts/include/omegacache_utils.inc` (+73 / -0) - shared Omega Cache slot helpers
  - `pkg/opt/omegacache/slotgump.inc` (+64, new) - staff slot gump
  - `pkg/systems/combat/config/itemdesc.cfg` (+46 / -46) - elemental armour and two weapons moved to new graphics
  - `pkg/multis/house/multiDeed/changeOwner.src` (+15 / -15) - transfer keeps remaining counts, aborts on a missing multi
  - `pkg/multis/house/multiSign/use.src` (+14 / -3), `pkg/multis/customhousing/sign.src` (+14 / -3) - staff row in House Management
  - `pkg/opt/zuluitems/itemdesc.cfg` (+9 / -9) - Water Pentagram piece hue
  - `config/command_synopses.cfg` - regenerated: `cachecount` entry and the new `.arcomage` synopsis among the other new commands
  - `pol.cfg` (+1 / -1) - `WatchRPM=0`
- Non-merge commits in range: `34342c3` Adjusted water, fire, air and earth pent armors to use the new version instead.
- Merge commits: `8ecb76a` (PR #121, misc-fixes-nagash), carrying only `34342c3`.

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified, `D` deleted.

| Status | File |
|---|---|
| A | `ainotes/throwing-ornate-skull-axe-locations-2026-12-03.md` |
| M | `config/command_synopses.cfg` |
| M | `config/mrcspawn.cfg` |
| M | `config/npcdesc.cfg` |
| A | `patchnotes/developer-changelog-v3.1.6.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.6.md` |
| M | `pkg/items/containers/bookshelf/canRemove.src` |
| M | `pkg/items/containers/config/itemdesc.cfg` |
| M | `pkg/items/containers/container/canRemove.src` |
| A | `pkg/items/deed/built/alchemyMachine.cfg` |
| A | `pkg/items/deed/built/glassblowingTable.cfg` |
| A | `pkg/items/deed/built/mountDyeStation.cfg` |
| M | `pkg/items/deed/commands/player/redeed.src` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/house/config/itemdesc.cfg` |
| M | `pkg/multis/house/multiDeed/changeOwner.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/staticHousing/logoff.src` |
| A | `pkg/opt/alchemyplus/alchemymachine.src` |
| A | `pkg/opt/alchemyplus/alchemyplus.inc` |
| M | `pkg/opt/alchemyplus/alchemyplus.src` |
| A | `pkg/opt/alchemyplus/alchemyplusmenu.cfg` |
| M | `pkg/opt/alchemyplus/heatingstand.src` |
| M | `pkg/opt/alchemyplus/newpotions.src` |
| M | `pkg/opt/alryc/textcmd/test/clearmount.src` |
| M | `pkg/opt/alryc/textcmd/test/materialbag.src` |
| M | `pkg/opt/alryc/textcmd/test/mounttest.src` |
| M | `pkg/opt/arcomage/config/cards.cfg` |
| M | `pkg/opt/arcomage/include/arcocards.inc` |
| M | `pkg/opt/arcomage/include/arcogump.inc` |
| M | `pkg/opt/arcomage/include/arcopvp.inc` |
| M | `pkg/opt/arcomage/itemdesc.cfg` |
| M | `pkg/opt/arcomage/match.src` |
| M | `pkg/opt/arcomage/pvpmatch.src` |
| M | `pkg/opt/arcomage/pvpseat.src` |
| M | `pkg/opt/arcomage/textcmd/player/arcomage.src` |
| M | `pkg/opt/christmas/autodeco.cfg` |
| M | `pkg/opt/christmas/autosanta.cfg` |
| A | `pkg/opt/christmas/christmasdeco.inc` |
| M | `pkg/opt/christmas/Christmasgifts.src` |
| M | `pkg/opt/crafterboost/itemdesc.cfg` |
| D | `pkg/opt/Donator/donatorbearstone.src` |
| D | `pkg/opt/Donator/donatorhorsestone.src` |
| D | `pkg/opt/Donator/donatorllamastone.src` |
| D | `pkg/opt/Donator/donatorostardstone.src` |
| D | `pkg/opt/Donator/include/playertown.inc` |
| M | `pkg/opt/Donator/itemdesc.cfg` |
| D | `pkg/opt/Donator/textcmd/test/createdonatorbear.src` |
| D | `pkg/opt/Donator/textcmd/test/createdonatorhorse.src` |
| D | `pkg/opt/Donator/textcmd/test/createdonatorllama.src` |
| D | `pkg/opt/Donator/textcmd/test/createdonatorostard.src` |
| M | `pkg/opt/omegacache/itemdesc.cfg` |
| M | `pkg/opt/omegacache/omegacache.inc` |
| A | `pkg/opt/omegacache/slotgump.inc` |
| A | `pkg/opt/omegacache/textcmd/player/cachecount.src` |
| A | `pkg/opt/omegamounts/addcharge.src` |
| A | `pkg/opt/omegamounts/certcreate.src` |
| A | `pkg/opt/omegamounts/certificate.src` |
| A | `pkg/opt/omegamounts/dyecreate.src` |
| A | `pkg/opt/omegamounts/huenames.cfg` |
| A | `pkg/opt/omegamounts/include/omegagumps.inc` |
| A | `pkg/opt/omegamounts/include/omegamounts.inc` |
| A | `pkg/opt/omegamounts/itemdesc.cfg` |
| A | `pkg/opt/omegamounts/mountdye.src` |
| A | `pkg/opt/omegamounts/mountdyes.cfg` |
| A | `pkg/opt/omegamounts/mountevent.src` |
| A | `pkg/opt/omegamounts/mounttypes.cfg` |
| A | `pkg/opt/omegamounts/pkg.cfg` |
| A | `pkg/opt/omegamounts/randomdye.src` |
| A | `pkg/opt/omegamounts/randomdyeuse.src` |
| A | `pkg/opt/omegamounts/station.src` |
| A | `pkg/opt/omegamounts/textcmd/admin/omegamountadmin.src` |
| A | `pkg/opt/omegamounts/textcmd/player/omegamount.src` |
| A | `pkg/opt/omegamounts/textcmd/test/createmountdye.src` |
| A | `pkg/opt/omegamounts/textcmd/test/mountdyelist.src` |
| A | `pkg/opt/omegamounts/textcmd/test/mountdyerarity.src` |
| A | `pkg/opt/omegamounts/tooltip.src` |
| A | `pkg/opt/omegamounts/whistle.src` |
| M | `pkg/opt/powerscrolls/itemdesc.cfg` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/summoning/summoning.src` |
| A | `pkg/opt/vanityshop/categories.cfg` |
| M | `pkg/opt/vanityshop/itemdesc.cfg` |
| D | `pkg/opt/vanityshop/mountstone.src` |
| M | `pkg/opt/vanityshop/vanityshop.src` |
| M | `pkg/opt/warriorforhire/itemdesc.cfg` |
| M | `pkg/opt/zuluitems/itemdesc.cfg` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/packethooks/speech/receivespeechhook.src` |
| M | `pkg/std/alchemy/alchemy_station_use.src` |
| M | `pkg/std/alchemy/alchemyfunctions.inc` |
| A | `pkg/std/alchemy/alchemymenu.cfg` |
| M | `pkg/std/alchemy/itemdesc.cfg` |
| M | `pkg/std/blacksmithy/blacksmithy.cfg` |
| M | `pkg/std/bulkorders/rewards.cfg` |
| M | `pkg/std/carpentry/carpentry.cfg` |
| M | `pkg/std/cooking/hunger.src` |
| M | `pkg/std/itemid/itemid.inc` |
| M | `pkg/std/runebook/itemdesc.cfg` |
| M | `pkg/std/tinkering/tinkeringfunctions.inc` |
| M | `pkg/systems/combat/config/enchantableitems.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/modenchantdesc.cfg` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| A | `pkg/systems/crafting/materialfamilies.cfg` |
| M | `pol.cfg` |
| A | `pythonscripts/_export_mountdye_tiers.py` |
| A | `pythonscripts/_gen_omegamount_huenames_cfg.py` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/humuc.src` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/include/dismount.inc` |
| M | `scripts/include/namingbyenchant.inc` |
| M | `scripts/include/omegacache_utils.inc` |
| M | `scripts/include/resourcemanager.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/playermanager.src` |
| M | `scripts/textcmd/admin/removechristmas.src` |
| M | `scripts/textcmd/admin/setupchristmas.src` |
| M | `scripts/textcmd/admin/setupsanta.src` |
| A | `scripts/textcmd/gm/capturechristmas.src` |
| A | `scripts/textcmd/test/giftcooldown.src` |
| A | `scripts/textcmd/test/resetgiftcooldown.src` |

---

## Detailed Changes By Theme

### 1. Elemental armour new graphics (`34342c3`)

Files involved:
- `pkg/systems/combat/config/itemdesc.cfg`
- `pkg/opt/zuluitems/itemdesc.cfg`

Notable functional changes:
- `Graphic` moved from the stock platemail tiles (`0x1410`-`0x1415`) and stock weapon tiles to new art in `0xB923`-`0xB949`:

| Set | Objtypes | Pieces | New graphics | `Color` before -> after |
|---|---|---|---|---|
| Water | `0x759c`, `0x7591`-`0x7594`, `0x759a`, `0x759b` | waterfork, breast, legs, helm, gorget, arms, gloves | `0xB941`, `0xB93A`, `0xB93E`, `0xB93D`, `0xB93C`, `0xB939`, `0xB93B` | 1555 -> 0 |
| Earth | `0xf055`, `0xf042`-`0xf047` | WarHammerofearth, breast, legs, helm, gorget, arms, gloves | `0xB935`, `0xB92F`, `0xB933`, `0xB932`, `0xB931`, `0xB92E`, `0xB930` | 1134 -> 0 |
| Air | `0xf075`-`0xf080` | breast, legs, helm, gorget, arms, gloves | `0xB924`, `0xB928`, `0xB927`, `0xB926`, `0xB923`, `0xB925` | 1655 kept |
| Fire | `0xf097`-`0xf102` | breast, legs, helm, gorget, arms, gloves | `0xB945`, `0xB949`, `0xB948`, `0xB947`, `0xB944`, `0xB946` | 2750 -> 0 |

- The Air (`0xf074`) and Fire (`0xf096`) weapons are untouched.
- Water Pentagram Piece 1-9 (`0x7587`-`0x758f`): `Color` 1167 -> 1555.
- No stat field (`AR`, `Coverage`, `Speed`, `Damage`, vendor prices) changed.

Expected impact:
- Newly created pieces use the new art. Existing pieces do not change: the engine writes `Graphic` (always) and `Color` (when non-zero) into each item's save record (`UObject::printProperties`, `uobject.cpp:295-298`), and a loaded item keeps the saved values over its itemdesc defaults.
- The new graphics sit above the 0xB4E3 ceiling recorded on 2026-09-12. The client's `tiledata.mul` (2026-11-03) names them ("air plate arms", "earth breastplate", "fire plate legs"...) with wearable flags `0x400002` and layers matching the platemail pieces. This repo's `mul/tiledata.mul` (2026-10-06) is blank at those IDs, and `config/tiles.cfg` has no entries for them. Both are untracked, so the live server may differ. A server without the tiles reads layer 0 for these graphics (`Plib::tilelayer`), and the pieces will not equip there until `mul/` gets the new client files and uoconvert regenerates `tiles.cfg`.

### 2. RPM console statistics off

Files involved:
- `pol.cfg`

Notable functional changes:
- `WatchRPM=1` -> `WatchRPM=0`. With it on, the engine printed the `script_passes` / `scriptcount_runlist` / `script_passes duration` block to the console every minute (`pol/tasks.cpp`, gated on `config.watch_rpm`). `WatchSysLoad=1` is unchanged.

Expected impact:
- No player-visible effect. Quieter console. Read at server start.

### 3. Staff Omega Cache slot grants from House Management

Files involved:
- `scripts/include/omegacache_utils.inc`
- `pkg/opt/omegacache/slotgump.inc` (new)
- `pkg/multis/house/multiSign/use.src`
- `pkg/multis/customhousing/sign.src`

Notable functional changes:
- Before: a house's cache cap came only from its deed or `GetMaxOmegaCacheForHouse()`. There was no way to raise it. Hand-setting the sign's props did nothing, because `placecache.src` checks the multi's `numomegacache` (slots left), and `destroycache.src` clamps refunds to the multi's `maxnumomegacache`.
- New helpers in `omegacache_utils.inc` (now `use os;`):
  - `CountPlacedOmegaCaches(house)`: counts `OMEGACACHE_OBJTYPE` items in `house.items` whose `houseserial` is this house.
  - `GetOmegaCacheSlotState(house)` returns `{remaining, max}`. An unset max falls back to the per-type default. An unset remaining is computed as max minus placed caches, floored at 0.
  - `StoreOmegaCacheSlots(house, sign, remaining, max)`: writes both props to the multi and, when given, the sign.
  - `AdjustOmegaCacheSlots(house, sign, delta)`: adds `delta` to both remaining and max. A negative delta is clamped to the free slots, so the cap never falls below the caches in use. Runs under `Set_Critical(1)` so a concurrent `placecache.src` decrement can't be overwritten. A caller's own critical state is restored via `Is_Critical()`. Returns the change applied.
- `slotgump.inc`: `OpenOmegaCacheSlotGump(who, house, sign)`, gated on `cmdlevel >= 3` (`OMEGACACHE_SLOT_STAFF_LEVEL`). It shows caches placed, used/max and free slots, with "Grant one cache slot" (+1) and "Remove one free slot" (-1) buttons. It loops until closed.
- `multiSign/use.src` `HouseManagement()`: for GM+, the gump grows 22px and gains button 11, "Omega Cache Slots" (hue 53), under Manage Teleporters.
- `customhousing/sign.src` `HouseManagementGump()`: same row as button 5. The multi is resolved with `ResolveCustomHouseSerial(sign)`. GMs reach the gump through `IsFullHouseManager` (cmdlevel >= 3, shared `:house:multiSign/method`).
- staticHousing is left out on purpose. Caches are placed via `who.multi`, and static houses have no multi.

Expected impact:
- GMs can give a placed house extra Omega Cache slots, or take back unused ones, from the sign. Players see no new option.
- A grant belongs to the placed house only: redeeding or demolishing returns a fresh deed with the standard count. This is intended.

### 4. House deed transfer keeps remaining counts

Files involved:
- `pkg/multis/house/multiDeed/changeOwner.src`
- `scripts/include/omegacache_utils.inc` (helpers above)

Notable functional changes:
- Before: using a house deed to take ownership set the sign's `RemainingLockdowns`/`RemainingSecures` to `MaxLockdowns`/`MaxSecures`, and `numomegacache` to `maxnumomegacache`, on the sign and the multi. Nothing was released, so every locked-down item, secure and placed cache stayed put while the house reported its full allowance free again. The new owner could place a second full set.
- After: lockdown and secure counts are left as they are, and the stale multi copies are no longer written. The cache counts go through `GetOmegaCacheSlotState()`/`StoreOmegaCacheSlots()`, which keep the multi's values and sync the sign.
- The multi is now looked up before anything changes. If the sign or the multi can't be found, the script tells the player "Could not find the house for this deed. Page a GM." and stops. Before, the sign moved to the new owner while the `owneracct`/`ownerserial` writes to the missing multi failed silently.
- The in-gump transfer (`ChangeHouseOwner` in `multiSign/use.src`) and customhousing's `ChangeOwner` never touched the counts, so they are unchanged.

Expected impact:
- A transferred house keeps its real free lockdown, secure and cache counts, so its caps hold.
- Counts already inflated by earlier transfers stay inflated. Not corrected here, since the beta world will be wiped before public launch.

### 5. `.cachecount` player command for client scripts

Files involved:
- `pkg/opt/omegacache/textcmd/player/cachecount.src` (new; the package's first `textcmd/` folder)
- `config/command_synopses.cfg` (regenerated by `pythonscripts/_gen_command_synopses_cfg.py`)

Notable functional changes:
- Before: cache stock was only readable through the gump or `.cache list <category>`, which prints display names with comma-formatted raw `qty` per category. TazUO Legion scripts can't see cache contents (DataFile records, not items) and had no reliable way to check stock before crafting.
- `.cachecount <objtype> [objtype ...]`, 1-5 tokens (`CACHECOUNT_MAX`). Over 5 prints the single line `[OCCOUNT] error max 5`; no arguments prints a usage line.
- `ParseCacheCountObjtype()` is a strict parser: `0x` plus 1-8 hex digits (then `CInt`), otherwise `ParseDecimal()` (all digits, leading zeros stripped). The engine's `CInt` (`strtoul` base 0) alone would read `12abc` as 12 and `010` as octal 8. A token that parses to 0 or has no `GetItemDescriptor()` entry prints `[OCCOUNT] <token as typed> bad`.
- Access is `FindAccessibleContainer(who, array{VIEW_SECURE})`, the same rule as `.cache list`: inside the house, within 8 tiles of a cache, owner/co-owner or friend with view privilege.
- In reach: `[OCCOUNT] <Hex(objtype)> <amount> <GetItemDisplayName()>`, where amount is `GetStoredAmountByObjtype(df, objtype)`. That is lease-aware and sums every key variant of the objtype, the same figure `GetAvailableResource()` uses for crafting's cache share. Backpack and the `.cache autodraw` toggle are ignored by design.
- Not in reach: `[OCCOUNT] <Hex(objtype)> none <name>`.
- `Hex()` prints uppercase with no padding (`0x6011`, `0xEED`; `mf_Hex` uses `"0x%X"`), so scripts sending Python's lowercase `hex()` should match case-insensitively.

Expected impact:
- Players can query cache stock from the journal, one line per objtype, in a fixed format with no comma separators. No change to `.cache` or crafting.

### 6. Omega Mounts: whistle, certificates, Mount Dyes and the Mount Dye Station

Files involved:
- `pkg/opt/omegamounts/` (new package): `pkg.cfg`, `itemdesc.cfg`, `mounttypes.cfg`, `mountdyes.cfg`, `include/omegamounts.inc`, `include/omegagumps.inc`, `whistle.src`, `certificate.src`, `certcreate.src`, `mountdye.src`, `dyecreate.src`, `station.src`, `mountevent.src`, `addcharge.src`, `textcmd/player/omegamount.src`, `textcmd/admin/omegamountadmin.src`, `textcmd/test/createmountdye.src`
- `pkg/opt/vanityshop/itemdesc.cfg`, `pkg/opt/vanityshop/vanityshop.src`, `pkg/opt/vanityshop/mountstone.src` (deleted)
- `pkg/opt/Donator/itemdesc.cfg`, `pkg/opt/Donator/donator{bear,horse,llama,ostard}stone.src` (deleted), `pkg/opt/Donator/textcmd/test/createdonator{bear,horse,llama,ostard}.src` (deleted), `pkg/opt/Donator/include/playertown.inc` (deleted)
- `scripts/include/dismount.inc`, `scripts/ai/tamed.src`, `scripts/misc/death.src`, `scripts/misc/chrdeath.src`, `scripts/ai/animaltrainer.src`
- `pkg/opt/alchemyplus/newpotions.src`
- `config/npcdesc.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`
- `pkg/items/deed/config/itemdesc.cfg`, `pkg/items/deed/built/mountDyeStation.cfg` (new), `pkg/std/bulkorders/rewards.cfg`
- `pkg/opt/alryc/textcmd/test/mounttest.src`, `pkg/opt/alryc/textcmd/test/clearmount.src`
- `config/command_synopses.cfg` (regenerated)

Notable functional changes:
- Bug fixed by the redesign: the old stones tracked the live mount with one character prop (`DMountSerial`) and a flag (`DonatorMounted`), while each stone kept its own `MountStored`. `chrdeath.src` erased `DonatorMounted` right after `Dismount()` had left the mount standing as a pet, so the next stone summoned a second mount. Every stone then stored whichever mount `DMountSerial` pointed at, and the first stone, unable to find its own mount, treated it as dead and refused to dismiss it without a rebirth charge. The mount stayed in the world.
- Data: datafile `:omegamounts:records`, one element per account name. The `Hues` prop holds the account's unlocked hues. `c<serial>` holds each character's record `{Whistle, NextId, DefMount, Charges, Mounts}` (`DefMount`, because `default` is a reserved word), and each mount entry is `{Id, Kind, Hue, Name, HP, Mana, Stam, Dead}`. `Id` is permanent (from `NextId`), so duplicates and removals never shift the default or the live mount. `Kind` keys `mounttypes.cfg` (`Name`, `Template`, `MountTile`, `Icon`). Every datafile helper opens, works and calls `UnloadDataFile` (the engine defers the drop until after the next save, `datastore.cpp commit_datastore`).
- Live mount: tracked on the character as `OmegaMountSerial`/`OmegaMountId`, not in the datafile. The mount item and the walking NPC both carry `OmegaMountOwner`/`OmegaMountId`. `OM_GetLiveMount()` checks the mount layer first, then the pointer, and clears a stale pointer. `OM_Dismiss()` saves vitals and name into the entry and removes the item (`DestroyItem`) or NPC (`OmegaMountQuiet` + relocate + `kill()`). It never costs a charge. `OM_Summon()` builds the `0x1F021` mount item from the entry (graphic `MountTile`, colour = stored `Hue`, never the whistle's colour) and equips it. A `Dead` entry needs a charge, which is spent only after a successful equip. `OM_ToggleMount()` (whistle double-click, `.omegamount N`, menu Ride button) re-reads the record under `set_critical`, dismisses if anything is out, otherwise summons. One mount can be out at a time.
- Whistle `0x4000C0` (graphic `0xD24C`, Newbie, `CProp Undyeable`, vanity shop 1 token). First use binds it (`OmegaWhistleOwner`) unless the character's recorded whistle still exists. Binding asks first (`YesNo`, "Bind it to me" / "Not now"), re-checks the whistle afterwards, and runs before the critical sections in `certificate.src`/`addcharge.src` so the prompt never waits inside one. A whistle whose serial is not on the owner's record crumbles. Double-click and `.omegamount` need it at the backpack root (`FindObjtypeInContainer(..., FINDOBJTYPE_ROOT_ONLY)`). A new record starts with 3 charges (max 10). Certificates add none.
- Certificates: `0x4000AE`-`0x4000BB` moved from `vanityshop/itemdesc.cfg`, same objtypes and prices, now `Script :omegamounts:certificate`, `CreateScript :omegamounts:certcreate` (random graphic from `0xD208`, `0xD209`, `0xD20E`-`0xD211`; returns 1, since the engine destroys the item when a create script returns false, `uomod.cpp:419`), `CProp MountKind`, no Newbie, so they're tradable until used. Renamed "<mount> Omega Mount" with the whistle-menu names ("Storm Wolf Omega Mount", "Mondain's Horse Omega Mount", ...), and the shop shows a certificate letter (each entry's `Graphic`, spread over the three letter looks) instead of the old stone icons. `ShopGraphic` (`AddVanityItem` in `vanityshop.src` prefers it over `Graphic`) stays as a general shop feature; the Refinement Generator (`pkg/opt/crafterboost/itemdesc.cfg`, `0xAC74`, which draws as "UNUSED" in a gump) now uses it to show the Refining Alloy bottle `0xD23E`. The vanity shop list is 112 px wider (two more frame pieces; name column 190 -> 300 px, costs and page arrows moved right) and the purchase confirmation 80 px wider, so the longest name, "Armored Swamp Dragon Omega Mount", fits. The whistle (`0x4000C0`) is now "Omega Mount Whistle" in its `Desc` and every message. Use: target a whistle; the entry is added (cap 50) and the certificate destroyed. The first mount becomes the default.
- `.omegamount` (player): no argument opens the whistle menu; `<n>` toggles mount n (if a different mount is out it is only dismissed, and a hint says to run the command again); `transfer` makes a new bound whistle via `OM_ReissueWhistle()`, destroys the old one, then takes 1 Omega Token. It refuses when the current whistle is already in the backpack.
- Whistle menu (`OM_WhistleMenu`, 10 rows a page), styled like the house sign's House Management gump (background 40288, title hue 20, 2714/2715 buttons, text hue 2302, OK 243/241). The hue gallery and the `.omegamountadmin` gumps use the same style. A status line names the mount that is out (its Ride button puts it away). Rows: label, default/out/dead state (no pictures: the figures run from 40x40 to 88x75 px and overlapped, so the list was made text-only after the first in-game look), and Ride, Default, Hue and Retire buttons. Retire (`OM_RetireMount`) asks through `YesNo`, then under `set_critical` re-reads the record by entry Id, puts the mount away first if it is out, and removes the entry with `OM_RemoveEntry` (the default moves to the first remaining mount). The mount is gone for good; no certificate comes back. Hue shows only when a Mount Dye Station (`0x4000C4`/`0x4000C5`) is within 3 tiles. The hue gallery (`OM_HueGallery`) is a swatch grid, 10 x 10 = 100 a page (57x42 swatches 3 px apart; `OM_DrawSwatchGrid`, `OM_DrawPageBar`, `OM_DrawHuePreview` shared with Missing Dyes; gump 860x570), built one page at a time (the page arrows are reply buttons `OM_BTN_PREV`/`OM_BTN_NEXT`; the server rebuilds only the page asked for, opening on the page that holds the mount's current hue; sending every page at once would be about 2,000 gump elements for an account with ~1,000 hues): "None" (natural colour) then the account's unlocked hues sorted by number. Each swatch is gump `9394` (a 57x42 near-solid light grey square) drawn with `GumpPicHued`, so it shows the hue as a solid block. The client reads a gump-picture hue one off from an item hue (gump hue N draws item hue N+1; seen in game: the 2199 swatch showed 2200's colour), so `OM_GumpHueFor()` sends H-1. Gump hues 0 and 1 both draw unhued in every form (`GumpPicHued`, `hue=`, `GumpPicPHued`; checked in game with the temporary `.omhueprobe`), so item hues 1 and 2 are drawn with the hue whose hues.mul ramp gives the identical colour at the swatch art's grey level: 1279 for hue 1 (near-black) and 2582 for hue 2 (deep blue). The tile-picture preview (`TilePicHue`) needs no shift; the first version used the dye-bottle tile `0x0FA9`, which is `PartialHue` in tiledata and never changed colour. A 14x14 gem button (`1209`/`1210`) in each swatch's corner picks it; the picked one gets a yellow frame (four hue-53 copies offset 3 px behind it). The side panel shows the mount's label, "Hue <n>" and its colour name, the current hue, with a preview of the mount's icon in the selected hue, centred with `IconSize` from `mounttypes.cfg` (`OM_KindIconSize`, `OM_DrawIcon`). Icons: Raptalon `0x2D95` (tiledata "Chimera", body `0x114`/276), Hai Riyo `0x276A` ("Hiryu"), Polar Bear `0x20E1` (confirmed in game), Mondain's Horse the nightmare `0x259C` (no Mondain's Steed figure exists; user's pick for now) with `IconHue 0` (`OM_KindIconHue`: the preview tint for an undyed mount, separate from `Hue`, which still colours the summoned bear 33784); the earlier swamp dragon, horse and tinted black bear stand-ins were wrong. Apply re-checks the station and the whistle, then `OM_ApplyHue()` verifies the hue is unlocked, takes 5,000 gold with `spendgold` (backpack), stores the hue and recolours a mount that is out. The client hue picker (`SelectColor`) is not used: it always shows the full palette.
- Mount Dyes `0x4000C1` `mountdye` (Common), `0x4000C2` `mountdyerare` (Rare), `0x4000C3` `mountdyelegendary` (Legendary), `CProp DyeTier` 1-3. Bottle art `0x42B4` Common, `0xD033` Rare, `0xD034` Legendary. Dyes never stack: `0xD033`/`0xD034` are `Stackable` in tiledata, so all three carry `StackLimit 1` (the engine caps every merge at it, `Item::can_add_to_self`); no client change needed. `dyecreate.src` gives an uncoloured dye a random hue from its tier (`OM_TierHues`), then `OM_NameDye` names it "Mount Dye - Hue <n>". The tier lists are PLACEHOLDERS. A `mountdyes.cfg` line is `Hue <n>` or `Hue <n> <colour name>`. Colour names (`OM_HueName`): the name on a tier line wins, then `huenames.cfg` (generated by `pythonscripts/_gen_omegamount_huenames_cfg.py` from the client's `hues.mul`: 1,069 of 3,000 hues named, with "#ZHO: x#" prefixes stripped and blank or "Reserved" names left out), else none. The mouseover (`tooltip.src`, hook range widened to `0x4000C0`-`0x4000C3`) shows "Colour: <name>", "Rarity: <tier>" and "Use at a Mount Dye Station". The hue gallery shows the selected hue's name. Use: target a station within 3 tiles; the hue is appended to the account's `Hues` and one dye is used (`SubtractAmount`, safe even on a pile made before `StackLimit 1`). A hue already there is refused and the dye kept. No loot table drops them yet.
- Mount Dye Station `0x4000C4` (south, `0xB128`) / `0x4000C5` (east, `0xB129`), no hue, `Movable 0`, with both `CProp Undyeable` and `CProp Undyable` so dye tubs, the dye cabinet and Omega Dye all refuse it (hue 1917 until the first in-game test). Double-click opens the whistle menu. Placed from deed `0xDEED1E1` (`built/mountDyeStation.cfg`, south/east, no `RetainColor`), sold in the bulk order rewards shop for 1,800 points (`rewards.cfg` `MountDyeStation`).
- Whistle mouseover: `pkg/packethooks/megacliloc/itemdata.src` (now `use os;`) runs `:omegamounts:tooltip` for `0x4000C0`. It adds raw-text lines (cliloc 1070722): "Unbound - double-click to bind it to you", or "Bound to", "Default mount", "Mounts n / 50" and "Rebirth charges n / 10". `OM_SaveRecordFor` calls `IncRevision` on the record's whistle after every save, so the client refetches the tooltip.
- `.omegamountadmin [serial]` (admin): target or character serial (offline via `SYSFIND_SEARCH_OFFLINE_MOBILES`). Shows the record, whistle status (exists/MISSING) and live pointer. Actions: reissue whistle, add/remove mount, set charges, add/remove account hue, force-dismiss. Each is logged with `LogCommand` (`:staff:include/staff`). No cross-character or cross-account copying.
- Missing Dyes (`OM_MissingDyes`, a button in the hue gallery): every hue 1-`OM_MAX_HUE` (3000) the account hasn't unlocked, same grid and server-side paging, previewed on the mount the gallery was opened for, with the hue's number, colour name and Mount Dye rarity (`OM_HueRarity`: which DyeTier lists it, else "No Mount Dye has this colour"). Browse only, no Apply.
- `.mountdyerarity` (test level, `textcmd/test/mountdyerarity.src`): labels all 3,000 hues, 100 a page (10 x 10, gump 1080x735). Each 80x60 swatch is four overlapping copies of gump `9394` in the hue (no new client art), with dark label bands (gump `30550` tiled), a radio group per hue (11 px dots `2362`/`2361`): C / R / L on top, ND (doesn't drop) bottom left, the hue number, and a preview gem. Common is the default. Every reply (page arrows, preview gem, mount name, Go to hue, Save, Set whole page to C/R/L/ND, right-click close) saves the page's radio choices first. Labels: datafile `:omegamounts:dyerarity`, element `Labels`, prop `Pairs` (flat int array hue, code, ... for non-Common hues only: 0 no drop, 2 Rare, 3 Legendary). Each save and page-set goes to the staff command log. The preview panel can show the hue on any of the 14 Omega Mounts.
- `pythonscripts/_export_mountdye_tiers.py [--dry-run]`: reads the current `dyerarity` datafile version from `data/datastore.txt` and rewrites only the `DyeTier` blocks of `mountdyes.cfg` (Common = every unlabelled hue 1-3000, Rare, Legendary; no-drop hues left out), keeping the header and the `HueNames Custom` block. Tested on a copy, including repeat runs. `OM_TierHues` now returns plain ints (`GetConfigIntArray`, read natively, cheap with ~3,000 lines); custom colour names moved from `Hue <n> <name>` lines to a `HueNames Custom` block (`H<hue> <name>`), looked up directly by `OM_HueName`.
- `.mountdyelist` (test level, `textcmd/test/mountdyelist.src`): read-only. Shows the hues the shard drops (the DyeTier lists in `mountdyes.cfg` as loaded, `OM_ConfiguredTiers`) as 80x60 swatches with their rarity, 100 a page, with filters All / Common / Rare / Legendary / Doesn't drop / Differs from labels and their counts. A header line says whether `mountdyes.cfg` matches the `.mountdyerarity` labels (`OM_LoadRarityLabels`); a swatch that differs shows "<drops as> / file <label>" in red. Preview on any Omega Mount. The label load/save helpers moved from `mountdyerarity.src` into `omegamounts.inc` (`OM_OpenRarityElem`, `OM_LoadRarityLabels`, `OM_SaveRarityLabels`, `OM_RarityLabelOf`) for both commands. First export run 2026-12-03 from `dyerarity.1.txt`: 2,800 Common, 0 Rare, 100 Legendary (2601-2700), 100 left out (1-100); checked offline, 0 hues differ.
- `.createmountdye <hue> [tier 1-3] [amount 1-20]` (test/Developer level): creates Mount Dyes of the given tier in the caller's backpack, one at a time; the hue goes on the item descriptor so the CreateScript keeps it, and each is named "Mount Dye - Hue <n>". Accepts decimal or `0x` hex (`CInt`), and any hue, not only those in `mountdyes.cfg`. Logged with `LogCommand`.
- Hooks (loosely coupled: core scripts call `:omegamounts:mountevent` with `Start_Script` and `:omegamounts:addcharge` with `Run_Script`, and include nothing from the package):
  - `dismount.inc`: when the mount item has `OmegaMountOwner`, the spawned NPC gets owner/id and `DonatorMount`, and the owner's `OmegaMountSerial` moves to the NPC. Replaces the `DonatorMounted`/`DMountSerial`/`DMountStoneSerial` lines.
  - `tamed.src` remount: copies owner/id (and `petstamina`) to the new mount item, sets `OmegaMountQuiet` on the NPC before `kill()`, and points the owner's `OmegaMountSerial` at the item. `GoWild()`: an Omega Mount sends `"stored"` (vitals and name) and dies quietly. The old stone write-back is gone.
  - `death.src`: a corpse with `OmegaMountOwner` sends `"died"` unless `OmegaMountQuiet`, then the corpse is destroyed and the script returns. `mountevent` marks the entry `Dead` (idempotent) and clears the owner's pointer if it named that entry. The old `donatorllama`/`donatorbear` template check was dropped (renamed and handled above).
  - `chrdeath.src`: the `DonatorMounted` erase is removed. Death behaviour is otherwise unchanged: the rider's mount is left standing and can be killed.
  - `newpotions.src`: a Rebirth Potion on `0x4000C0` runs `addcharge` (validates the whistle, +1 up to 10) and the potion is used only on success. The mount-stone `charges` branch is gone; the target prompt says "Omega Mount Whistle".
  - `animaltrainer.src`: stable refusal names `omegamountllama`/`omegamountbear`. The `DonatorMount` check above it still covers every Omega Mount.
- Templates renamed in `npcdesc.cfg` (prefix swapped to `omegamount`, all lowercase): `donatorbear`, `mountbeetle`, `mountraptalon`, `mountkirin`, `mountwolf`, `mounthairiyo`, `donatorllama`, `mountskeletalhorse`, `mountmondainshorse`, `mountunicorn`, `mountridgeback`, `mountsavageridgeback`, `mountswampdragon`, `mountarmoredswampdragon`. The llama's `Name` changed from "a Donator Llama" to "a Llama". Seven staff spawn-group lines in `groups.cfg` and four `mounttest.src` entries follow. `donatorhorse`/`donatorostard` are unchanged and now unused outside staff spawn lists.
- Removed: `mountstone.src`, the four donator mount stones (`0x1868`-`0x186B`, items and scripts), their `.createdonator*` test commands and the stones-only `playertown.inc`. The Donator recall stone, robe and `.makedonator` stay.
- `mounttest.src`/`clearmount.src` (staff tools): read and clear `OmegaMountSerial`/`OmegaMountId` instead of the old props.

Expected impact:
- Players buy a whistle (1 token) and certificates (35/70 tokens), keep every mount on one whistle, and can only ever have one mount out. A mount can no longer get stuck in the world.
- Player notes say only that drop locations "will be announced", until the loot tables are wired.
- Mount colours come from the stored hue. Changing one needs an unlocked Mount Dye hue, a Mount Dye Station and 5,000 gold. Mount Dyes can't drop until loot tables reference `0x4000C1`-`0x4000C3`, and the tiers are placeholders.
- Old mount stones and donator stones stop working (beta shard, nothing migrated). Walking NPCs from the old templates won't load after the rename (none in the local save).

### 7. Review fixes: pet food, mount hunger, Christmas gifts, Omega Mounts

Files involved:
- `scripts/ai/tamed.src`, `pkg/std/cooking/hunger.src`, `scripts/include/dismount.inc`
- `pkg/opt/christmas/Christmasgifts.src`, `scripts/textcmd/test/giftcooldown.src` (new), `scripts/textcmd/test/resetgiftcooldown.src` (new)
- `pkg/opt/omegamounts/include/omegamounts.inc`, `include/omegagumps.inc`, `mountevent.src`, `mounttypes.cfg`, `scripts/misc/death.src`
- `config/command_synopses.cfg` (regenerated)

Notable functional changes:
- Pet food (`tamed.src` `TakeItem`): `food.cfg` is now read with `GetConfigIntArray`, so pets match food for the first time. A pet eats ONE piece, and the rest of a stack goes back to the giver (`SubtractAmount` + `ReturnItemToSourcePackOrGround`; it used to `DestroyItem` the whole stack). Pack horses/llamas (graphic `0x123`/`0x124`) eat only while `#pethungry` is set (by the "*Looks Hungry*" warning). Otherwise food dropped on them goes into their pack. Eating clears `#pethungry` and the carried mount `hunger`.
- Mount hunger (`hunger.src` `CheckMount`): the mount item now has a `hunger` CProp on the rider's scale, +1 per hourly tick (0-15), with warnings at 5/10/12. At 14+ it tries `CanFeed` (eats a veggie or meat from the pack and resets to 0). If there is no food, it always throws the rider, and `Random(20) == 1` it also goes wild (barker script, master cleared). Before: a 4-hour `freetime` with a 1-in-3 roll and then a 1-in-10 dismount, and the "goes wild" branch acted on `dismount()`'s 1/0 result. The first tick on a mount without the prop starts at 10 if its pet `freetime` has run out. `hunger` is carried mount item -> NPC (`dismount.inc`) and NPC -> item (`tamed.src` remount), so dismounting and remounting doesn't reset it.
- `dismount()` now returns the new NPC instead of 1 (checked: no caller compares it to 1).
- Omega Mounts never get hungry: `CheckMount` skips items with `OmegaMountOwner`, and the `tamed.src` pet loop just pushes `freetime` for an NPC with `OmegaMountOwner` (no "*Looks Hungry*", no release).
- Christmas gifts (ported from ZH2.5 `b674d56`): cooldown from the global prop `ChristmasGiftCooldownSeconds` (default one day), set with `.giftcooldown` (presets or seconds) and cleared per player with `.resetgiftcooldown`. The refusal shows the time left. Characters must be at least 2 days old (`GIFT_MIN_AGE_DAYS`): game clock minus the `CreatedAt` prop from `oncreate.src`, falling back to the engine's `createdat` member (ZH2.5 used 10 days of `onlinetimer`; removed for the beta). The key stays the durable `GiftedAlready`, still per character; the reset command erases that key.
- Omega whistle safety: `OM_ValidateWhistle` no longer destroys a bound whistle when the record can't be read. It refuses with a staff message. A record with no whistle adopts this one, and only a record that names a different whistle crumbles it.
- Omega mount death race: each summon numbers the entry (`Life`, carried as `OmegaMountLife` on item/NPC through `dismount.inc` and `tamed.src`). `OM_GetLiveMount` flags a pointer to a vanished mount as `OmegaMountLost`, and `OM_ToggleMount`/the menu mark that entry dead (`OM_ApplyLost`) before any summon, so a kill can't be outrun by the async `death.src` event. `mountevent` ignores events whose life number isn't the entry's current one, and clears the owner's pointer only when it names something that no longer exists. `GoWild` clears the owner's pointer synchronously so a wild-gone mount isn't read as a death. The `"stored"` event now carries the life number too.
- Omega names: `OM_CleanName` stores "" when the pet name equals the template's `Name` (`::npcdesc`), so menus show "Polar Bear", not "a Polar Bear (Polar Bear)" (dismiss and "stored").
- Omega natural hue: `mounttypes.cfg` gains an optional `Hue` (Polar Bear 33784). `OM_EffectiveHue` uses it when the entry has no dyed hue, for the summoned mount, the menu icon and the gallery's "None" preview.

Expected impact:
- Feeding pets works and costs one piece. Pack animals carry food unless they're hungry.
- Ridden mounts need feeding about as often as their rider (famished after 14 online hours). An unfed famished mount throws you every hour until fed, and sometimes (1 in 20) runs off. Omega Mounts are exempt.
- Christmas: one present per character per day by default, from characters at least 2 days old. Staff can change the cooldown in game.
- Omega Mounts: whistles survive datafile hiccups, a killed mount always costs a charge to bring back, names and the Polar Bear's white colour show correctly.

Second `/code-review` round (2026-12-03, late), fixed:
- Whistle and Mount Dye mouseover lines never showed: `pkg/packethooks/megacliloc/itemdata.src` is itself run to completion (from `toolTips.src`), where `Run_Script` cannot wait and returns its argument, so `om_lines` was the item and nothing was added (and a detached `tooltip.src` ran for nothing). Now `Run_Script_To_Completion( ":omegamounts:tooltip", xObject )`.
- Alchemy Machine: the brew loop (`APlus_Brew`, `alchemyplus.inc`) now stops when the brewer is more than 2 tiles from the machine ("You moved too far from the Alchemy Machine."); before, a Make Max batch kept running after walking away, and the machine also stood in for the mortar. `alchemymachine.src` no longer does `ReserveItem(machine)`, which locked the machine for everyone while one player's menu was open.
- Level 1-5 Tamlas in the menu: group families in `pkg/systems/crafting/materialfamilies.cfg` take optional `Worth <objtype> <n>` lines (the Tamla family: 0xff87-0xff8b worth 2). `CraftMenu_GroupWorths`/`CraftMenu_WorthCost` (craftmenu.inc) weight the family total (recipe list) and divide a picked slot's cost, rounded up, before Make Max; `APlus_SlotCost` now calls the same `CraftMenu_WorthCost` instead of its own hard-coded range, so the menu and the brew agree. One Level 3 Tamla now shows the 2-Tamla Rebirth Potion.
- `OM_FindWhistle` prefers the whistle bound to the player among the backpack's top-level whistles (it took the first, so an unbound gift whistle could be picked by `.omegamount` and the station).
- Bookshelf `canRemove.src`: the lock check runs before the script-move exemption, so a locked bookshelf refuses script moves as it always did; script moves still skip the loot throttle. (`container/canRemove.src` already exempted script moves from the lock before this patch; unchanged.)
- Removed a stray untracked backup, `pkg/systems/combat/config/itemdesc.cfg.bak-20261203-152436-638033`.
Not changed, by decision: Omega Mounts can be summoned anywhere, as the wolf diamond (the vanity mount stones) allowed; the old town/house restriction belonged to the unused donator stones. Kept separate for a deeper look: Power Hour cost halving in the menu's Make Max vs the alchemy brew loops (finding 4).
Whole tree compiled after: 1,405 scripts, 0 errors, 291 warnings (unchanged).

Power Hour half resources, one rule (2026-12-04, follow-up to review finding 4):
- `craftmenu.inc`: `CraftMenu_PowerHourHalves( character, category )` (global `PHC` or the character's `#PPHC`; Smelting exempt) and `CraftMenu_PowerHourCost( character, amount, category )` (halved, rounded up, so 1 stays 1). The recipe list (`CraftMenu_CanMakeElement`, need1-4), the recipe page amounts (show1-4) and Make Max all use it, in the order costDivider -> Power Hour -> Tamla `Worth`. The recipe page adds a note "Power Hour: half materials (the amounts above are halved)". Make Max no longer halves on its own (it used to, for every skill, whatever that skill charged).
- Before: during the Half-Resources Power Hour the recipe list hid recipes affordable only at half cost and the recipe page showed full amounts, for every menu skill; and Make Max offered non-mage alchemists, and every Alchemy Plus brewer, twice what the brew loop could make (e.g. Greater Heal, 9 Ginseng: 45 Ginseng offered 9, made 5).
- `Alchemy_Brew` (`pkg/std/alchemy/alchemyfunctions.inc`) halves the reagent for everyone (was mages only, since the old target flow); `APlus_SlotCost` (`alchemyplus.inc`, now also given the character and category) halves too (Alchemy Plus never did). The old target-flow `TryToMakePotion`/`CanMake` reagent branch still has the mages-only check but is unreachable (the mortar only calls `TryToMakePotion` to pour a stored mixture).
- Blacksmithy, Bowcraft, Carpentry, Tailoring, Tinkering and the Refinement Generator already halve exactly the slots their recipes use (checked against their cfgs: Blacksmithy bone Material2, Bowcraft reagent Material2 and arrow Material3, Carpentry secondary Material2, Refinement Material2); their own code is unchanged and now matches what the menu shows.
Whole tree compiled after: 1,405 scripts, 0 errors, 291 warnings (unchanged).

In-game round 2026-12-04 and follow-ups:
- Confirmed in game: rebirth charges count right, Retire, the 100-a-page gallery, `.mountdyerarity`, hue 1/2 swatches. The temporary `[OMDBG]` console tracing (8 lines in `omegamounts.inc`, `mountevent.src`, `addcharge.src`) and the temporary `.omhueprobe` command are removed.
- Vanity shop: the Gothic Rose Castle deed failed with "You need more room in your backpack". The shop created items from their itemdesc key as a string; the engine reads a numeric objtype string with `strtol` (`UOExecutor::getObjtypeParam`, `uoexec.cpp`), which caps at 0x7FFFFFFF on Windows, so "0xd33d0999" asked for an undefined objtype and the shop shows every failed create as no room. `AddVanityItem` now records the itemdesc `Name` (all 28 shop names checked unique) and `ConfirmItemPurchase` creates by it.
- Vanity shop: optional itemdesc `VanityCreateScript <script>`; the shop runs it with `Run_Script_To_Completion( script, buyer )` instead of creating the item, takes the tokens only when it returns an item, and shows the script's error text when it fails.
- Random Mount Dye (`0x4000C6` `randommountdye`, bottle `0x42B4`, 1 token, Mounts page): `VanityCreateScript :omegamounts:randomdye` -> `OM_CreateRandomDye( who )` gives a Mount Dye in a random droppable hue (any hue on the three DyeTier lists, each equally likely, so a tier's odds follow its list size), made as that tier's dye and named "Mount Dye - Hue <n>". The item itself is only made by staff; double-clicking one (`randomdyeuse.src`) does the same. Mount Dyes still have no loot drop; that comes later. `mountdyes.cfg` holds a test labelling until the shard owner's colour list arrives.

### 8. Container loot throttle no longer blocks script moves (vanity shop bundles)

Files involved:
- `pkg/items/containers/container/canRemove.src`
- `pkg/items/containers/bookshelf/canRemove.src`

Notable functional changes:
- Before: both can-remove hooks called `Anti_Fast_Loot(mobile)` (`:containers:canRemove`, one removal per second per mobile through the `#Looting` cprop) before checking `move_type`. A scripted `MoveItemToContainer` passes `chr_owner` (the container's character owner, else the script controller) to the hook with `MT_CORE_MOVED`, so every scripted move after the first within a second was refused. `vanityshop.src` `ConfirmItemPurchase` builds a bundle in a temp bag and moves each item into the backpack one by one, so a 5x/10x bundle delivered one item and rolled back the rest.
- After: `move_type == MOVETYPE_COREMOVE` returns 1 before the throttle in both hooks. The bookshelf hook's `unused` marker on `movetype` is gone since it is now read. Player drags are unchanged.

Expected impact:
- Vanity shop 5x/10x bundles deliver every item. Any other script that moves several items out of a container in a row (looting helpers, cache withdrawals into bags) is no longer throttled.

### 9. Runic Atlas is newbied

Files involved:
- `pkg/std/runebook/itemdesc.cfg`

Notable functional changes:
- `Container 0x9C16` (RunicAtlasEW) and `0x9C17` (RunicAtlasNS): `Newbie 1`, matching the runebook (`0x7100`).
- The engine writes `Newbie` to an item's save record only when it differs from the itemdesc default (`item.cpp`), so atlases already in the world pick up the new default on the next load.

Expected impact:
- Runic Atlases stay with their owner on death, existing ones included, after a restart.

### 10. Orichalcum ingots named correctly in crafted items

Files involved:
- `pkg/std/blacksmithy/blacksmithy.cfg`

Notable functional changes:
- `Blacksmithy 0x6014` `Name` "Copper" -> "Orichalcum". It was missed by the 2026-08-21 Orichalcum rename. Every reader of this field looks it up by objtype (`blacksmithgump.inc` ore name, meltdown, salvage, `tinkeringfunctions`, `repair.inc`, bulk order material choices). The real Copper Ingot (`0x1be3`, coin-melted) keeps `Name Copper`.

Expected impact:
- Items crafted from Orichalcum ingots are named "Orichalcum ..." instead of "Copper ...". Items already crafted keep their names.

### 11. Bag balls can be moved

Files involved:
- `pkg/items/containers/config/itemdesc.cfg`

Notable functional changes:
- `Container 0x2256` (SmallBagBall) and `0x2257` (LargeBagBall): `Movable 1`. Their tiledata entries (`UoFlags 0x00200040`) lack the movable flag that the neighbouring `0x2255` has, and the itemdesc did not override it, so a crafted bag ball (Tailoring creates it in the backpack) could not be moved. Overridden in itemdesc because uoconvert rewrites `tiles.cfg`.
- Not changed: both blocks still list `VendorBuysFor`/`VendorSellsFor` twice (23/200 and 9/14).

Expected impact:
- Small and large bag balls can be moved, existing ones included after a restart.

### 12. Hunger auto-eat works for players

Files involved:
- `pkg/std/cooking/hunger.src`

Notable functional changes:
- `CanEat` and `CanFeed` read `food.cfg` with `GetConfigStringArray` and compared `CStr(item.objtype)` against it. `food.cfg` lists hex (`0x0c82`) and `CStr` of an objtype is decimal (`3202`), so nothing ever matched. Both now use `GetConfigIntArray` (which parses `0x`) and compare `item.objtype` as a number. (Pet feeding in `tamed.src` had the same bug; see section 7.)
- The hourly loop called `CanEat` only in `case 14`, on the tick where hunger went 13 -> 14. Hunger is capped at 14 and then incremented, so it sits at 15 from the next tick on, and a missed meal (or logging in at 15) was never retried. It is now tried on every tick at 14 or more.
- Staff (`cmdlevel > 0`) still skip the hunger script entirely.

Expected impact:
- A famished character eats cooked food from the backpack as the 3.1.2 notes described, and keeps trying every hour until it does. Mounts eat from the pack again (section 7 covers the mount rules).

### 13. Alchemy and Alchemy Plus on the shared crafting menu; Alchemy Machine deed

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`, `pkg/systems/crafting/materialfamilies.cfg` (new), `scripts/include/resourcemanager.inc`
- `pkg/std/alchemy/alchemymenu.cfg` (new), `pkg/std/alchemy/alchemyfunctions.inc`, `pkg/std/alchemy/alchemy_station_use.src`, `pkg/std/alchemy/itemdesc.cfg`
- `pkg/opt/alchemyplus/alchemyplusmenu.cfg` (new), `pkg/opt/alchemyplus/alchemyplus.inc` (new), `pkg/opt/alchemyplus/alchemymachine.src` (new), `pkg/opt/alchemyplus/alchemyplus.src`, `pkg/opt/alchemyplus/heatingstand.src`
- `pkg/std/carpentry/carpentry.cfg`, `pkg/items/deed/config/itemdesc.cfg`, `pkg/items/deed/built/alchemyMachine.cfg` (new)

Notable functional changes:
- Layout: two menus on `craftmenu.inc` (category sidebar, detail page, material picker, Make Now / Number / Max with autoloop), no ingredient targeting.
  - Alchemy (22 recipes, `:alchemy:alchemymenu`): Mortar and Pestle and the Elven Alchemist's Table (`0x2DD3`/`0x2DD4`). Categories Healing, Cures, Refresh, Strength & Agility, Poison, Explosion, Nightsight. Slot 1 the reagent (amounts from `alchemy.cfg`), slot 2 an Empty Bottle.
  - Alchemy Plus (17 recipes, itemtypes 23-39, `:alchemyplus:alchemyplusmenu`): the Alchemy Machine (`0x9D83`/`0x9D84`) and a heating stand's "Brew a Potion". Categories Intellect & Might, Protection, Healing & Refresh, Utility, Mage Specialist, Rebirth. Extra fields `Itemtype` (strength and sounds still come from `alchemyplus.cfg`) and `NeedMortar`; the empty bottle is the last slot for recipes that use one.
  - `alchemy.cfg` and `alchemyplus.cfg` are unchanged; drinking still reads them.
- `craftmenu.inc` (all additive; Blacksmithy, Tinkering, Carpentry, Tailoring, Bowcraft and the Refinement Generator pass none of the new arguments):
  - `Material4`/`Material4Type`/`Material4Objtype` slot (`CRAFTMENU_BTN_PICK_MATERIAL4 := 900013`), in `CraftMenu_CanMakeElement`, the detail gump, Make Max and the returned struct (`slot4`). Tamla and Rebirth need four ingredients.
  - `RequiresCProp`: a recipe is hidden unless the character has that cprop (Totem/Elixir: `IsMage`).
  - Group families: a `MaterialType` naming an element of `:crafting:materialfamilies` is a pickable family of the listed `Objtype`s (backpack root + Omega Cache, default = first listed objtype in stock). Used for Greater Heal Potion (`0xdc03`, `0xff1c`-`0xff20`), Greater Strength Potion (`0xdc12`, `0xff42`-`0xff44`) and Tamla Heal Potion (`0xff86`-`0xff8b`), since a mage only ever has the Level 1-5 versions.
  - Optional `costDivider`/`costRoundUp` on `CraftMenu_ShowCategoryGump`, `CraftMenu_CanMakeElement` and `CraftMenu_ShowDetailGump`, applied through `CraftMenu_ScaleCost` (min 1). Alchemy passes the mage class bonus (rounded up, the old `CanMake` rule), Alchemy Plus the same (rounded down, the old `CanMakePotion` rule), so mages see and are checked against their reduced amounts.
- `HasCraftingResources` takes an optional fourth request/amount pair.
- Alchemy (`alchemyfunctions.inc`): `DoAlchemy` keeps the stored-mixture pour (`contents` cprop) and otherwise calls `RunAlchemyGump`. The target-a-reagent flow is removed. `Alchemy_Brew` keeps the old rules: reagent spent before the roll and lost on a failure, bottle only on a success, points = difficulty x 15, mage amount `Ceil(amount / ClasseBonus)` then halved in a Crafting Power Hour (mages only, as before), Level 1-5 potion via `ReturnTruePotion` with the strength read from `:alchemy:itemdesc` (was a bare `"itemdesc"`, which resolves against the running script's package). A success with no bottle left still stores the mixture in a carried mortar.
- `alchemy_station_use.src`: Thieves no longer go to `BrewPoison`; everyone gets the Alchemy menu. Poisons stay on the Toxin Flask. Only the Elven Alchemist's Table uses this script now.
- Alchemy Plus (`alchemyplus.inc`): `RunAlchemyPlusGump(character, station, at_machine)` and `APlus_Brew`. Ingredients spent before the roll, bottle on success, points = skill x 15, mage amount `CInt(amount / ClasseBonus)` min 1, Level 1-5 potion from the recipe's `strength` (`APlus_ReturnTruePotion`, moved from `alchemyplus.src` and renamed so it can't clash with the Alchemy one). A Level 1-5 Tamla (`0xff87`-`0xff8b`) still counts as two plain ones when spent (`APlus_SlotCost`); the menu's totals count every Tamla as one. A recipe with `NeedMortar` needs a Mortar and Pestle in the pack unless brewed at the machine, and the heating stand must stay in the backpack.
- `alchemyplus.src` is now a thin wrapper around `RunAlchemyPlusGump`. It also unpacks a `{character, stand}` array.
- Heating stand (`heatingstand.src`): the Brew / Toggle Light menu used art ids 1 and 2 (a blank "NO DRAW" tile and a hook); now `0x0F0C` (potion) and `0x184A` (lit stand). TazUO shows each option's text as a tooltip. "Brew a Potion" used `start_script(":alchemyplus:alchemyplus", {character, item})`, which hands a two-parameter program the whole array as `character`, so it quit silently (broken since the menu was added on 2026-08-29). It now checks the stand is in the backpack and calls `RunAlchemyPlusGump` directly.
- The 3.1.2 "Level 1-5 Tamla can go straight into a Rebirth Potion" change only worked when the brewer clicked the Elixir, bones or blood first: the old flow listed only recipes using the exact item clicked, and a Level 1-5 Tamla is not `0xff86`. The menu removes that step.
- Alchemy Machine (`0x9D83` south / `0x9D84` east): `Script :alchemyplus:alchemymachine` (was `:alchemy:alchemy_station_use`). Reserves the machine, requires distance 2 or less, counts as the mortar. New deed `0xDEED1E2` (`AlchemyMachineDeed`, `built/alchemyMachine.cfg`, south/east, `RetainColor 1`). Carpentry recipe `Carpentry 0x9D83` "Alchemy Machine", Ingot: Mage Furniture, Carpentry 115 + `CoSkillid 25` / `CoSkill 100` (Magery), 40 logs + 200 ingots, the same shape as the Blacksmith Machine. Magery rather than Alchemy because Magery is a free Crafter co-skill and Alchemy is not; the menu hides the recipe below Magery 100 and the detail page shows "Magery skill also needed: 100".

Expected impact:
- Brewing works like Blacksmithy: pick a category and a potion, see the ingredients and what you have, Make Now / Number / Max.
- The heating stand's Brew a Potion works again.
- Ingredients are read from the backpack's top level and the Omega Cache only. The old flows also found reagents and bottles inside bags.
- Thieves can brew potions at the Elven Alchemist's Table.
- A non-mage holding only one Level 1-5 Tamla won't see Rebirth in the menu even though brewing would accept it. During a Crafting Power Hour, Make Max for a non-mage assumes the halved cost, so the loop can stop early with "You no longer have the materials for that".
- Players can craft an Alchemy Machine (Carpentry 115, Magery 100).

### 14. Ornate Axe and Skull Axe can roll magic

Files involved:
- `pkg/systems/combat/config/enchantableitems.cfg`

Notable functional changes:
- Group 1 (weapons) gains `OrnateAxe`, `MOrnateAxe`, `SOrnateAxe`, `StygianOrnateAxe`, `SkullAxe`, `MSkullAxe`, `SSkullAxe`, `StygianSkullAxe` (the Sept 2026 melee axes, Swords). `MagicAllowedandType()` (`starteqp.inc`) only rolls loot magic for names in this file, so the plain ones never became magic and the pre-built Mystical/Swift/Stygian ones dropped with only their `Enchanted` cprop: no rolled mod, no "magic" name, no `UnIDedMagicalItem`. Every older weapon family is listed in all four forms. The second facings (`OrnateAxe2`, `SkullAxe2`) are not in any loot group and were left out. Not added to the `Junk`/`StygianShrine` loot groups.
- Both axes are one-handed (tiledata `Layer 1`, no `TwoHanded`): Ornate 4d7+5 speed 40, Skull 5d6 speed 35.

Expected impact:
- New Ornate and Skull Axe drops can be magic with rolled bonuses ("Swift Ornate Axe of Power") and are marked unidentified like other weapons. Axes already dropped are unchanged.

### 15. Batch item ID on corpses; throwing weapon names

Files involved:
- `pkg/std/itemid/itemid.inc`
- `pkg/systems/combat/config/itemdesc.cfg`
- `ainotes/throwing-ornate-skull-axe-locations-2026-12-03.md` (new; where every throwing weapon and Ornate/Skull Axe version is defined and used)

Notable functional changes:
- `SelectItemToID` batch mode (container target, 100 ID-class skill and 100 Int): the item filter was `GetObjProperty(thing, "UnIDedMagicalItem")`. It is now `!CanBeIDed(thing)`, the rule the megacliloc "Unidentified" tooltip uses (`itemdata.src`): not `IDed` and carrying any of `UnIDedMagicalItem`, `Enchanted`, `IsGMItem`, `EnchantColor`, `StaticName`. This picks up pre-built Mystical/Swift/Stygian weapons that loot never marked (the throwing weapons, which are deliberately kept off the magic list, and any pre-built weapon that missed its magic roll) and unmarked GM items.
- The 36 enchanted throwing variants (`0x36000`-`0x36023`) had no `Desc`. `SetNameByEnchant` (`namingbyenchant.inc`) sets the name from `conf[objtype].Desc` and then prefixes `Enchanted`, so identifying one produced a broken name, and before that the item showed its tile name ("dagger"). Each now has its base weapon's `Desc` (Throwing Dagger, Skull Glaive for both facings, Throwing Cleaver, Throwing Short Spear, Throwing Battle Axe, Throwing Axe, Throwing Hatchet, Throwing Executioner's Axe, Throwing Large Battle Axe, Throwing Sai, Throwing Ornate Axe). Inserted by a one-off script; the file stays CRLF, +36 lines only.
- Throwing weapons stay off `enchantableitems.cfg` on purpose: a Thief's Throwing damage is multiplied by (1 + the target's poison level) vs a poisoned target (`hitscriptinc.inc`, x7 at the level 6 cap), which would also multiply any rolled damage mod.

Expected impact:
- Batch ID on a body identifies pre-built Mystical/Swift/Stygian weapons, throwing weapons included, and they get proper names ("Swift Throwing Sai"). Covers items already on corpses and in packs.

### 16. Staff test tool: `.materialbag` no longer hands out blank potions

Files involved:
- `pkg/opt/alryc/textcmd/test/materialbag.src`

Notable functional changes:
- `0x7059` (Alchemy Plus base potion, "mysterious potion") removed from the Alchemy bag list. Created bare it has no `itemtype` cprop, so drinking it printed "Nothing happens" and used nothing (`newpotions.src` `FindItemType`). Nothing else creates a bare `0x7059`; crafted ones always get an `itemtype` and a name.

Expected impact:
- No player-visible effect; testers stop getting a stack of potions that do nothing.

### 17. Arcomage illustrated board

Files involved:
- `pkg/opt/arcomage/config/cards.cfg`
- `pkg/opt/arcomage/include/arcocards.inc`
- `pkg/opt/arcomage/include/arcogump.inc`
- `pkg/opt/arcomage/include/arcopvp.inc`
- `pkg/opt/arcomage/match.src`
- `pkg/opt/arcomage/pvpmatch.src`
- `pkg/opt/arcomage/pvpseat.src`
- `pkg/opt/arcomage/textcmd/player/arcomage.src`
- `config/command_synopses.cfg` (regenerated)

Notable functional changes:
- New client art in `gumpartLegacyMUL.uop` (decimal gump ids): 13000-13101 the 102 cards (208x337, name and effect text drawn on, no cost), 13102 PLAY button (41x14), 13103 DISCARD button (44x16), 13104/13105 left/right stat panels (334x402 / 306x402, mirrored), 13106 background (1672x941), 13107-13109 tower cap/middle/foot (170 wide; 13110-13112 are trimmed copies, unused), 13113-13115 wall top/middle/foot.
- `cards.cfg`: a `Gump` field after `Name` on all 102 cards. The art is not in `cards.cfg` order (Card 1 Ore Shortage is 13002, Card 2 Lucky Strike is 13000); the mapping was made by reading each card's name off its art, and all 102 names matched. Inserted by a one-off script; the file stays CRLF. `ArcoGetCards()` reads it into `card.gump` (0 = no art).
- `arcogump.inc`:
  - `ArcoBoardGump(view, left, right, classic := 0)` now dispatches: `ArcoClassicBoardGump` (the phase 1 text board, unchanged in look) or the new `ArcoArtBoardGump`. Shared helpers pulled out of the old board: `ArcoBoardLines(view, max_lines)` (log lines plus the highlighted prompt) and `ArcoCardActions(view, side, card)` (affordable / can_play / can_discard).
  - `ArcoNewView` gains `last_card`, `last_note`, `last_discarded`.
  - `ArcoWantsClassic(who)`: the plain (durable) CProp `ArcomageBoard` == "classic".
  - `ArcoArtBoardGump`: a 1672x941 gump at 0,0. Background, title and goal lines, Resign button, the two panels with player names above and the eight numbers placed per `ArcoArtPanelSpots(mirrored)` (positions measured off the panel art), the last card in the middle (`ArcoArtCard`, hue 946 when discarded) with its note above, the log as a wrapping HTML area on a `CheckerTrans` strip between the walls, and the hand at y 600.
  - Hand cards (`ArcoArtCard`): the card's `Gump` (a plain `ResizePic` box with name and text when there is none), cost in the bottom-right square, PLAY/DISCARD as image buttons in the card's two slots, using the same button ids as the classic board. Unaffordable cards are drawn with hue 946 (`ARCO_ART_HUE_GREY`), cost in red, no PLAY. Undiscardable cards get no DISCARD.
  - Keeps (`ArcoArtKeepStep`, `ArcoArtKeepPiece`): stacked from whole `GumpPic` pieces on a ground line at y 596. The goal (`rules.wintower`, used for walls too) splits into N+2 even steps: below step 1 the foot alone, then foot + top, then one more middle piece per step. Tower N=3: top at 20%, middles at 40/60/80%, full height 211 + 3x75 + 140 = 576 (rows 20-596). Wall N=5: steps of 1/7, full height 92 + 5x68 + 86 = 518. Numbers are on the panels only.
  - `GumpPicTiled` is not used: in game (TazUO 5.31) a tiled picture repeated at the art's trimmed width, so padded pieces shifted left and the start of a second copy showed as a sliver beside them. Found on the first in-game test of a height-scaled version and replaced.
- `arcocards.inc`: `ArcoNoteCard(match, card, note, discarded := 0)` sets the three `last_*` fields.
- `match.src`: notes each play and discard, the player's and the NPC's; the board is sent with `ArcoWantsClassic(who)`.
- PvP: the controller's state struct gains `last_card`/`last_note`/`last_discarded`, set on plays, discards and timeout discards (`pvpmatch.src`); `ArcoPvpBoardFor(st, seat, classic := 0)` copies them to the view (`arcopvp.inc`); each seat passes its own player's choice (`pvpseat.src`), so two players and watchers can each use a different board.
- `.arcomage classic` sets `ArcomageBoard` and `.arcomage art` erases it (`textcmd/player/arcomage.src`, synopsis updated and `command_synopses.cfg` regenerated).

Expected impact:
- Arcomage against NPCs, against players and when watching shows the illustrated board by default; `.arcomage classic` gives the old board, per character.
- Needs the client's `gumpartLegacyMUL.uop` with ids 13000-13115. On an older client the art board shows blank pieces.
- Pure black (0,0,0) pixels in the art are transparent in the client, so the world behind the gump shows through dark areas. Accepted as is.
- The panel art labels say Keep / Gems / Herbs while the game and the cards say Tower / Ore / Reagents; the panel art is to be redrawn. If its boxes move, `ArcoArtPanelSpots` needs new positions.

### 18. Vanity shop categories; Gothic Rose Castle deed for sale

Files involved:
- `pkg/opt/vanityshop/vanityshop.src`
- `pkg/opt/vanityshop/categories.cfg` (new)
- `VanityCategory` lines in `pkg/opt/omegamounts/itemdesc.cfg`, `pkg/opt/crafterboost/itemdesc.cfg`, `pkg/opt/omegacache/itemdesc.cfg`, `pkg/opt/powerscrolls/itemdesc.cfg`, `pkg/opt/vanityshop/itemdesc.cfg`, `pkg/opt/warriorforhire/itemdesc.cfg`, `pkg/opt/arcomage/itemdesc.cfg`
- `pkg/multis/house/config/itemdesc.cfg`

Notable functional changes:
- The shop opens on a category list instead of one list sorted by price. `categories.cfg` holds the order and titles as `Category <key> <title>` lines in one `Categories All` block: Mounts, Houses, Crafting, Scrolls (shown as "Scrolls & Books"), Misc. `LoadCategories()` reads them (tabs turned to spaces before `SplitWords`); a missing file gives one catch-all page.
- Each item names its page with `VanityCategory <key>` in its itemdesc entry, read in `AddVanityItem`. `CategoryIndex()` matches it case-insensitively; a missing or unknown key goes to the last category (Misc), so an untagged item never disappears. Tags: Mounts = the 14 certificates and the whistle; Crafting = Omega Crate of Holding Deed, Refinement Generator; Scrolls = Transcendence Scroll, PowerTome (not listed, as before), Random Ancient Tome, both Transcription Scrolls; Misc = Runic Dye Tub, Omega Dye, Soul Pen, Companion's Second Wind, Arcomage Deck.
- Category list (`CreateCategoryGump`): one row per category with something for sale, showing its cheapest item's picture and the item count; empty categories are hidden. A category page (`CreateGump(cat_idx)`) lists its items 8 to a page, cheapest first, with a Categories button (4014/4016, id 2) back to the list. Reply ids: 100 + category, 1000 + item index. The frame drawing moved into `DrawShopFrame()`. The program loops between the two until a purchase choice or a close; the browsing flag is now checked before the item list is built. The purchase confirmation is unchanged.
- Gothic Rose Castle deed (`0xd33d0999`, `pkg/multis/house/config/itemdesc.cfg`) gets `VanityCost 100` and `VanityCategory Houses`, which starts the Houses page. The deed keeps `newbie 1` and its vendor prices. `:*:itemdesc` reaches it because the engine looks in each package's `config/` folder first (`GetPackageCfgPath`, `plib/pkg.cpp`).
- `OM_TierHues` (Mount Dyes) also turns tabs into spaces before splitting a `Hue` line.
- Companion's Second Wind (`0x4000BC`, `pkg/opt/warriorforhire/itemdesc.cfg`): graphic `0x2256` (tiledata "small bagball", it showed as a ball bag in the shop and the pack) changed to the scroll `0x0EF3`, still hue 1153. Items already in the world take the new graphic unless they had their own saved.

Expected impact:
- Players pick a category, then an item. A new category needs a line in `categories.cfg` and the tag on its items.

### 19. Crafting stations: Elven Alchemist's Table skill, craftable Glassblowing Table

Files involved:
- `pkg/std/carpentry/carpentry.cfg`
- `pkg/items/deed/config/itemdesc.cfg`, `pkg/items/deed/built/glassblowingTable.cfg` (new)

Notable functional changes:
- Elven Alchemist's Table deed (`Carpentry 0x2DD3`, Log: Elven Items): Carpentry 125 -> 100. It is the regular Alchemy station; the Alchemy Plus machine is 115 (section 13).
- Glassblowing Table: the placed pieces (`0xA530` south / `0xA534` east, lit `0xA531`/`0xA535`, `pkg/items/lighting/config/itemdesc.cfg`) already opened the Tinkering menu (`glassblowing/use`) but had no deed or recipe, so players could not get one. New deed `0xDEED1E3` (`GlassblowingTableDeed`, `built/glassblowingTable.cfg`, east/south, unlit pieces, `RetainColor 1`, `VendorBuysFor 127`). Recipe `Carpentry 0xA530` "Glassblowing Table" in Log: Tinker Furniture next to the Masonry Bench: Carpentry 73 + Tinkering 62 (`CoSkillid 37`), 50 logs + 40 ingots, exceptional allowed. The numbers are set near the other Tinkering stations (Masonry Bench 70/65, Tinker Tables 65/60).
- The deed file's header now records `0xDEED1DE`-`0xDEED1E3` as used; next free `0xDEED1E4`.
- Carpentry categories are unchanged by decision; moving every station into one category is left for later.

Expected impact:
- Carpenters can make the Elven Alchemist's Table at 100 and a Glassblowing Table at 73 (with Tinkering 62).

---

### 20. Christmas decorations: per-town blocks on the right map, no doubling, `.capturechristmas`

Files involved:
- `pkg/opt/christmas/christmasdeco.inc` (new)
- `pkg/opt/christmas/autodeco.cfg`
- `pkg/opt/christmas/autosanta.cfg`
- `scripts/textcmd/admin/setupchristmas.src`
- `scripts/textcmd/admin/setupsanta.src`
- `scripts/textcmd/admin/removechristmas.src`
- `scripts/textcmd/gm/capturechristmas.src` (new)
- `config/command_synopses.cfg` (regenerated)

Notable functional changes:
- Before: `.setupchristmas` / `.setupsanta` placed every `autodeco.cfg` / `autosanta.cfg` element on the hard-coded realm "britannia" (the unused old map), created every piece again on each run (doubling the decorations), and `.removechristmas` cleared a fixed Ocllo box.
- `christmasdeco.inc` (shared by all four commands): each cfg block names its own `Realm`, may set `Disabled 1`, and lists pieces as `<Type> x y z objtype [color]`. `PlaceChristmasConfig(cfgname)` places every enabled block, skipping a piece when a tagged piece of the same objtype already stands on that spot (`FindPlacedChristmasPiece`), and returns placed / skipped / failed / block counts. `RemoveChristmasConfig(cfgname)` destroys the tagged pieces every block lists, disabled blocks included. Placed pieces carry the `ChristmasDeco` tag. `ChristmasConfigHasBlock()` guards against overwriting a block.
- `autodeco.cfg` / `autosanta.cfg`: the old single `Deco` element became `OclloLegacy` / `OclloLegacySanta` with `Realm britannia` and `Disabled 1`: setup skips them (Ocllo isn't on the live map) but `.removechristmas` still cleans them off the old map.
- `.setupchristmas` / `.setupsanta` (admin) report how many pieces were placed, already up and failed; with no enabled blocks they point to `.capturechristmas`. `.removechristmas` removes through the cfg instead of the Ocllo box.
- `.capturechristmas` (GM, new): `tag` targets pieces one after another to tag or untag them (tagging also makes them immovable; Esc stops); `deco <name>` / `santa <name>` take two corners and append every tagged piece in the box as a new block `<name>` (with the caller's realm) to `autodeco.cfg` / `autosanta.cfg`. Block names are one word of letters and digits and must not already exist.

Expected impact:
- Staff decorate a town by hand once, record it, and `.setupchristmas` puts the same layout back each year on the right map without doubling pieces. Players see decorations in live towns; no other gameplay change.
- No layouts are recorded yet; until one is, `.setupchristmas` places nothing.

---

### 21. Fixes from the beta logs (31 Oct - 4 Dec 2026)

Files involved:
- `pkg/packethooks/speech/receivespeechhook.src`
- `pkg/multis/staticHousing/logoff.src`
- `scripts/include/starteqp.inc`, `pkg/systems/combat/config/modenchantdesc.cfg`
- `config/mrcspawn.cfg`
- `pkg/opt/omegacache/omegacache.inc`
- `scripts/playermanager.src`
- `scripts/ai/humuc.src`, `scripts/include/namingbyenchant.inc`, `pkg/opt/summoning/summoning.src`, `pkg/std/tinkering/tinkeringfunctions.inc`, `pkg/items/deed/commands/player/redeed.src`
- `pkg/systems/crafting/include/craftmenu.inc`
- `pkg/multis/house/multiDeed/use.src`

Notable functional changes (each from a recurring entry in the beta's `debug.log`, `script.log` or console logs; counts are over the whole log set):
- Speech log (210 errors + 210 "setprop w/ an error" lines): `ReceiveSpeechPacket` called `CChrZ()` on `packet.GetUnicodeString()`, which this engine returns as a string, so ordinary (unicode) speech errored and was never logged. It now takes the string as is (and still converts an array with `CChrZ`); `use basic;` added for `TypeOf`.
- staticHousing logoff (434 errors): `RemoveMods` called `GetProcess(GetObjProperty(item, "Pid"))` for every equipped item; it now skips items with no `Pid`.
- Loot skill bonuses (453 errors from naming): clothing and jewelry without `AvailSkills` rolled `Random(SKILLID__HIGHEST + 1)`, i.e. 0-57, and 49-56 are unimplemented placeholder skills (useless bonus). Now `Random(SKILLID_REMOVETRAP + 2)` with 49 mapped to `SKILLID_THROWING`: skills 0-48 plus Throwing. `modenchantdesc.cfg` gets `SkillEn 57` (Throwing) names, which throwing weapons with a skill bonus also lacked. The 38 items already on the beta with skills 49-56 are left as they are.
- Merchants (117 errors): restored from ZH2.5 - `ProductGroup powertomes` for the Shady merchant (Random Ancient Tome `0x4001AC` stock 2, Transcendence Scroll `0x4001AB` stock 50; ZH2.5 `0x9B00`/`0x9A90`) and `ProductGroup Misc` (Fireworks `0x35005`, stock 10; ZH2.5 `0x9A8b`) now sold by the Provisioner; the Provisioner's undefined `Buys Miscellaneous` line removed; the Scribe's `Sells RitualItems` (undefined) corrected to the existing `RitualScrolls` group (Demonstration Ritual scroll, added 2026-08-26 but never on sale because of the name).
- Omega Cache (14 errors): `GetCacheIgnoreCProps` read `ReadConfigFile("stacking")`, which from a package script means `pkg/opt/omegacache/stacking.cfg`; now `"::stacking"` (`config/stacking.cfg`), so the server's `IgnoreCprops` (BackPackXYZ, IDed, #SecureRemove, BaseName, foodvalue) apply to cache keys. `OmegaCacheAudit` is switched off by a new `OMEGACACHE_AUDIT_TO_LOG := 0` (about 1,600 console lines on the beta).
- `playermanager.src` (62 errors): the henchman check was `wfhhenchman and !SystemFindObjectBySerial(wfhhenchman)`; both sides always run, so it is nested now.
- Smaller guards: `humuc.src` looks up `CInt(masterserial)` (12); `SetNameByEnchant` keeps the name when the itemdesc entry has no `Desc` (11); the summon script re-finds its creature after the duration and stops if it was killed (9); tinkering reads `CProp` lines only when `tinker.cfg` has an entry for that ingot type (5); `redeed` names the deed only when it has a stored `DeedName` (1).
- Crafting menu (1,580 runaway-script warnings, all 29 Nov): `CraftMenu_ShowCategoryGump`'s counting pass looped every recipe once per category with `if( cfg[key].Category == cat and CraftMenu_CanMakeElement(...) )`; without short-circuit evaluation the full materials check ran recipes x categories times. Now one pass: each recipe is checked once and filed under its category (same order). Same menu, a fraction of the work.
- House deed auto-placement (510 "Refusing to place house ... too far afield" lines and 14 runaway warnings from one placement): each nearby spot it tries now takes the ground height there (`GetStandingHeight`) instead of the first spot's z.

Expected impact:
- Players: the Shady merchant sells Random Ancient Tomes and Transcendence Scrolls for gold, the Provisioner sells Fireworks, the Scribe sells the Demonstration Ritual scroll; new clothing and jewelry skill bonuses are always for skills you can use; crafting menus open with less lag; a house deed on uneven ground finds a nearby spot more often. Staff: speech is logged again, and the console and error logs lose those recurring entries.
- Not changed: `scripts/include/chaoseffects.inc` also rolls `Random(SKILLID__HIGHEST) + 1`, but nothing includes it and it does not compile with the current compiler (old syntax at lines 90, 118, 123, 141, 159), so it never runs; left alone.
- Left as found (harmless or outside scripts): internet scanners hitting the game port, client drag-and-drop hiccups, world-save and load-stat lines, the boot-time "no townstone data" line, and 2 errors from the removed mount stone script.
Whole tree compiled after: 1,405 scripts, 0 errors, 291 warnings (unchanged). Not tested in game.

---

## Validation Notes

- Range read with `git log --oneline 4b33e90..origin/develop` and `git show 34342c3`. Working tree changes from `git diff` / `git diff --numstat` on the files listed above, plus `slotgump.inc` (untracked, 64 lines).
- Existing-item behaviour taken from upstream engine source (`pol-core/pol/uobject.cpp`), not from the shard's fork; `core-changes.txt` has no entry that changes item graphic loading.
- Tile data compared by reading the item entries at `0x1415`, `0xB923`, `0xB92F`, `0xB93A`, `0xB945`, `0xB949` from both `tiledata.mul` files.
- Sections 3-4 went through `/code-review`. Fixed from it: the missing-multi abort and the critical section in `AdjustOmegaCacheSlots`. Left by decision: inflated counts on existing houses (beta wipe), grants lost on redeed (intended), no static-housing row.
- Section 5: `cachecount.src` is untracked (92 lines); `config/command_synopses.cfg` delta from `git diff --numstat`. `CInt`, `Hex` and `GetItemDescriptor` behaviour checked in upstream engine source (`basicmod.cpp`, `polsystemmod.cpp`). Not reviewed with `/code-review`.
- Section 6: written against upstream engine source for `UnloadDataFile` (`datastore.cpp`), item `CreateScript` return semantics (`uomod.cpp`) and `Hex()`. File list from `git status`; line counts from `git diff --numstat HEAD` and `wc -l` on the new files. Not reviewed with `/code-review`.
- Section 7: Christmas behaviour read from the ZH2.5 clone (`git show b674d56:pkg/opt/christmas/Christmasgifts.src` and the two test commands). `dismount()` callers checked with grep. Not reviewed again after the fixes.
- Sections 8-16 (2026-12-03 bug-fix round): line counts from `git diff --numstat` and `wc -l` on the new files. `start_script` argument passing checked in upstream engine source (`scrsched.cpp start_script`, `executor.cpp getArg`): one argument is pushed, nothing unpacks an array. Loot magic eligibility read from `starteqp.inc` (`MagicAllowedandType`, `ApplyWeaponModNew`); the Thief Throwing poison multiplier from `hitscriptinc.inc`; TazUO menu tooltips from `PlayTazUO/TazUO` `MenuGump.cs` (`view.SetTooltip(name)`). Section 13 touches shared crafting code and was not reviewed with `/code-review`. `pkg/systems/combat/config/itemdesc.cfg.bak-20261203-152436-638033` (untracked backup from section 15) is not part of the patch.
- Section 17: line counts from `git diff --numstat`. Art sizes and the card-to-gump mapping read straight from the client's `gumpartLegacyMUL.uop` with a one-off reader (lookup3 `hashlittle2` of `build/gumpartlegacymul/%08d.tga`, entries rendered to PNG and checked by eye). Board tested in game by the user after the third pass (keep pieces); not reviewed with `/code-review`. The compile line below predates section 17; the user compiled it since.
- Section 20 (Christmas decorations, from another session): written up 2026-12-04 from `git diff --cached` of the seven files and the new files' own headers; not reviewed with `/code-review`, not tested by me in game.
- Commit of 2026-12-04: the file inventory and totals were checked against `git diff --cached --name-status 4b33e90` (116 files: 43 added, 63 modified, 10 deleted). Last whole-tree compile (`scripts/ecompile.exe -A -b`, 2026-12-04): 1,405 scripts, 0 errors, 291 warnings (unchanged).
- Full forced compile (`scripts/ecompile.exe -A -b -f`, 2026-12-03): 1,401 scripts, 0 errors, 291 warnings. None of the warnings are in files this patch touched; `misc/death.src` reports 1, from `pkg/opt/quests/include/queststate.inc:22` (unused local). The first compile failed in the 9 Omega Mounts scripts on the record field `Default` (reserved word), renamed to `DefMount`.
- Omega Mounts first in-game run (2026-12-03, Omega-only test page): 29 pass, 1 fail, 1 skip, 2 not marked. The fail was rebirth-charge counting ("killed 3 times, summoned 4"; "0 charges but could summon"). The code path reads correct (a new whistle has 3 charges; the first summon of a living mount is free), so temporary `[OMDBG]` console tracing was added to `OM_Summon`, `OM_ApplyLost`, `OM_Dismiss`, `mountevent.src` and `addcharge.src` for a retest. Remove it once the counts are confirmed. The same round added a menu Dismiss row (replaced the same day by a per-mount Retire button that removes a mount for good), the house-sign styling, the whistle mouseover and the uncoloured, undyeable station. Recompiled after: 1,402 scripts, 0 errors, 291 warnings.
- Omega Mounts retest pending.
