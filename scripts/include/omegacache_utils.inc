// omegacache_utils.inc — Shared Omega Cache utilities
//
// Lightweight include for DataFile name convention, open/create/close,
// and empty-check. Used by: omegacache.inc, sign.src, resourcemanager.inc,
// loadout scripts. No heavy dependencies.

use uo;
use os;
use cfgfile;
use datafile;

const OMEGACACHE_OBJTYPE := 0xDF0A;
const OMEGACACHE_DEED_OBJTYPE := 0xDF0B;

// Returns the maximum number of Omega Cache Containers allowed for a house type.
// Centralised lookup — used by both AssignDefaultContainers and GetMaxProps.
function GetMaxOmegaCacheForHouse(house_objtype)
	case(house_objtype)
		// ZH3 house objtypes (0x160xx)
		// Small houses and compact variants
		0x16060: return 1;
		0x16061: return 1;
		0x16062: return 1;
		0x16063: return 1;
		0x16064: return 1;
		0x16073: return 1;
		0x16074: return 1;
		0x16075: return 1;
		0x16076: return 1;
		0x16077: return 1;
		0x16078: return 1;
		0x16079: return 1;
		0x1607A: return 1;
		0x1607B: return 1;
		0x1607C: return 1;
		// Medium / large houses
		0x16065: return 1;
		0x16066: return 2;
		0x16068: return 2;
		0x16069: return 2;
		0x16072: return 1;
		// Keep / Castle
		0x16070: return 3;
		0x16071: return 3;

		// Small houses (1 secure) — 1 cache
		0x6064: return 1;
		0x6066: return 1;
		0x6068: return 1;
		0x606A: return 1;
		0x606C: return 1;
		0x606E: return 1;
		0x6070: return 1;
		0x6072: return 1;
		// Medium houses (3-4 secures) — 1 cache
		0x6074: return 1;
		0x608D: return 1;
		0x60A0: return 1;
		0x60A2: return 1;
		// Large houses (5-8 secures) — 2 caches
		0x6076: return 2;
		0x6078: return 2;
		0x608C: return 2;
		0x6098: return 2;
		0x609C: return 2;
		0x609A: return 2;
		0x609E: return 2;
		0x6096: return 2;
		// Mansion (15 secures) — 3 caches
		0x607A: return 3;
		// Castle (20 secures) — 3 caches
		0x607C: return 3;
		// Fortress (25 secures) — 3 caches
		0x607E: return 3;
		// Keep — 3 caches
		0x6BB8: return 3;
		// Custom multi-houses — scale with secures
		0xA3E0: return 1;   // 3 secures
		0xA3E1: return 2;   // 6 secures
		0xA3E2: return 2;   // 12 secures
		0xA3E3: return 2;   // 11 secures
		0xA3E4: return 2;   // 14 secures
		0xA3E5: return 2;   // 6 secures
		0xA3E6: return 2;   // 7 secures
		0xA3E7: return 3;   // 22 secures
		0xA3E8: return 2;   // 6 secures
		0xA3E9: return 2;   // 10 secures
		0xA3EA: return 2;   // 8 secures
		0xA3EB: return 2;   // 11 secures
		0xA3EC: return 3;   // 20 secures
		0xA3ED: return 2;   // 15 secures
		0xA3EE: return 2;   // 12 secures
		0xA3EF: return 2;   // 8 secures
		0xA3F0: return 2;   // 13 secures
		default: return 1;  // unknown house type — safe default
	endcase
endfunction

// 2026-11-29: slot bookkeeping helpers, shared by the staff slot gump
// (:omegacache:slotgump) and the deed transfer (multiDeed/changeOwner.src).
// The house multi's "numomegacache" (slots LEFT) and "maxnumomegacache" (cap)
// are what placecache/destroycache read; the sign copies are display only.

// 2026-12-24: caches work in static houses too. Those have no multi, so their sign stands in for the house:
// "houseserial" on the cache, the slot counts and the DataFile name all use the sign's serial.
function IsStaticOmegaCacheHouse(house)
	if(!house)
		return 0;
	endif
	return (!house.IsA(POLCLASS_MULTI));
endfunction

// How many caches this house may have. A static house goes by its secure containers.
function GetMaxOmegaCacheSlots(house)
	if(IsStaticOmegaCacheHouse(house))
		var secures := CInt(GetObjProperty(house, "MaxSecures"));
		if(secures >= 20)
			return 3;
		elseif(secures >= 5)
			return 2;
		endif
		return 1;
	endif
	return GetMaxOmegaCacheForHouse(CInt(house.objtype));
endfunction

// The Omega Cache containers placed for this house, each one once (the boxes of a static house may overlap).
function ListPlacedOmegaCaches(house)
	var placed := array{};
	if(!house)
		return placed;
	endif
	var house_items;
	if(IsStaticOmegaCacheHouse(house))
		house_items := house.GetItemsInHouse();
	else
		house_items := house.items;
	endif
	var seen := dictionary;
	foreach thing in house_items
		if(thing.objtype == OMEGACACHE_OBJTYPE)
			if(CInt(GetObjProperty(thing, "houseserial")) == CInt(house.serial) and !seen.Exists(thing.serial))
				seen[thing.serial] := 1;
				placed.append(thing);
			endif
		endif
	endforeach
	return placed;
endfunction

// Counts the Omega Cache containers placed for this house.
function CountPlacedOmegaCaches(house)
	var placed := ListPlacedOmegaCaches(house);
	return placed.size();
endfunction

// 2026-12-24: 1 when this cache may not be removed: the store still holds something and no other cache stands in the
// house to reach it from. The signs refused every cache as long as anything was stored.
function IsLastFilledOmegaCache(cache)
	var house_serial := CInt(GetObjProperty(cache, "houseserial"));
	if(!house_serial)
		return 0;
	endif
	if(IsOmegaCacheEmpty(house_serial))
		return 0;
	endif
	var house := SystemFindObjectBySerial(house_serial);
	if(!house)
		return 1;
	endif
	return (CountPlacedOmegaCaches(house) <= 1);
endfunction

// Returns {remaining, max} for a house, filling in the per-type default for
// a house that has never had its slots set up.
function GetOmegaCacheSlotState(house)
	var max_slots := GetObjProperty(house, "maxnumomegacache");
	if(max_slots == error)
		max_slots := GetMaxOmegaCacheSlots(house);
	endif
	max_slots := CInt(max_slots);
	var remaining := GetObjProperty(house, "numomegacache");
	if(remaining == error)
		remaining := max_slots - CountPlacedOmegaCaches(house);
	endif
	remaining := CInt(remaining);
	if(remaining < 0)
		remaining := 0;
	endif
	return array{remaining, max_slots};
endfunction

// Writes both counts to the house and (when given) its sign.
function StoreOmegaCacheSlots(house, sign, remaining, max_slots)
	SetObjProperty(house, "numomegacache", CInt(remaining));
	SetObjProperty(house, "maxnumomegacache", CInt(max_slots));
	if(sign)
		SetObjProperty(sign, "numomegacache", CInt(remaining));
		SetObjProperty(sign, "maxnumomegacache", CInt(max_slots));
	endif
endfunction

// Staff grant/removal. delta > 0 adds slots; delta < 0 only removes UNUSED
// slots, so a placed cache never ends up over the cap. Returns the change made.
function AdjustOmegaCacheSlots(house, sign, delta)
	// Critical so a cache placed mid-update (placecache.src) can't have its
	// decrement overwritten; keeps a caller's own critical state intact.
	var was_critical := Is_Critical();
	Set_Critical(1);
	var state := GetOmegaCacheSlotState(house);
	var remaining := state[1];
	var max_slots := state[2];
	delta := CInt(delta);
	if(delta < 0 && (0 - delta) > remaining)
		delta := 0 - remaining;
	endif
	StoreOmegaCacheSlots(house, sign, remaining + delta, max_slots + delta);
	if(!was_critical)
		Set_Critical(0);
	endif
	return delta;
endfunction

// Opens (or creates) the Omega Cache DataFile for a house.
// Returns the DataFile handle, or 0 on failure.
function OpenOmegaCacheStore(house_serial)
	if(!house_serial)
		return 0;
	endif

	var dfname := ":omegacache:house_" + house_serial;
	var df := OpenDataFile(dfname);
	if(!df)
		df := CreateDataFile(dfname, DF_KEYTYPE_STRING);
	endif
	return df;
endfunction

// Unloads the Omega Cache DataFile for a house from memory.
function CloseOmegaCacheStore(house_serial)
	UnloadDataFile(":omegacache:house_" + house_serial);
endfunction

// 2026-08-13: was going to also DeleteDataFile() here so a torn-down house's
// cache file didn't sit around forever -- turns out DeleteDataFile isn't
// actually available in this engine build (commented out in datafile.em,
// unlike CreateDataFile/OpenDataFile/UnloadDataFile which are real). There's
// no file-deletion call exposed to EScript at all, so the file itself can't
// be removed from here; this just unloads it, same as CloseOmegaCacheStore.
// Kept as its own name (rather than reverting every caller back to
// CloseOmegaCacheStore) so the teardown call sites still read as "this
// house is gone for good" rather than "just closing for now", and so a
// real delete can be dropped in here later if the engine ever adds one.
function DeleteOmegaCacheStore(house_serial)
	if(!house_serial)
		return;
	endif
	UnloadDataFile(":omegacache:house_" + house_serial);
endfunction

// Returns 1 if the house's Omega Cache has no stored items, 0 otherwise.
// Returns 1 if the DataFile doesn't exist (no items = empty).
function IsOmegaCacheEmpty(house_serial)
	var df := OpenOmegaCacheStore(house_serial);
	if(!df)
		return 1;
	endif
	var keys := df.Keys();
	return (keys.size() == 0);
endfunction

// Wipes every stored entry (items and resource leases alike) from a house's
// Omega Cache DataFile without going through the normal deposit/withdraw
// accounting. For explicit "forfeit the contents" flows only -- an owner
// choosing to demolish/redeed/relinquish anyway despite a non-empty cache,
// or a staff member force-destroying an Omega Cache container -- never as a
// silent side effect. After this call IsOmegaCacheEmpty() reports empty, so
// the normal destroy-time safety check (destroycache.src) no longer blocks.
function ForceEmptyOmegaCache(house_serial)
	var df := OpenOmegaCacheStore(house_serial);
	if(!df)
		return;
	endif
	foreach key in (df.Keys())
		df.DeleteElement(key);
	endforeach
endfunction
