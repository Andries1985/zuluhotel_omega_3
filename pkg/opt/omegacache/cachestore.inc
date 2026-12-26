// cachestore.inc -- taking stored items back out of an Omega Cache's DataFile
//
// 2026-12-24: split off omegacache.inc, unchanged, so that a static house that is given up can pack its
// cache for escrow (:statichousing:housereset) without the window and access code.

use uo;
use os;
use datafile;

include "include/client";

const LEASE_PREFIX := "RL#";
const OMEGACACHE_DEBUG_HUE := 53;

// Module-level debug target. Set by calling scripts before operations
// so that helper functions can send debug messages to the player.
var _debug_who := 0;
function OmegaCacheDebug(msg)
	if(DEBUG_MODE and _debug_who)
		SendSysMessage(_debug_who, "[OmegaCache] " + msg, 3, OMEGACACHE_DEBUG_HUE);
	endif
endfunction

// WithdrawItem's debit, for a caller that is already critical and has counted the leases on this key.
function DebitCacheElement(df, key, amount, leased)
	var elem := df.FindElement(key);
	if(!elem)
		return 0;
	endif

	var raw_qty := CInt(elem.GetProp("qty"));
	var available := raw_qty - leased;
	if(available < 0)
		available := 0;
	endif

	var take := amount;
	if(take > available)
		take := available;
	endif

	if(take <= 0)
		return 0;
	endif

	var new_qty := raw_qty - take;
	if(new_qty <= 0)
		df.DeleteElement(key);
	else
		elem.SetProp("qty", new_qty);
	endif

	OmegaCacheDebug("WithdrawItem: key=" + key + " requested=" + amount + " withdrawn=" + take + " remaining=" + new_qty);
	return take;
endfunction

// 2026-09-22: the stored properties of a cache element as a dictionary, so a
// withdrawal can recreate the item -- and, when creation fails, the element
// itself -- after WithdrawItem has deleted an emptied element.
function SnapshotCacheElement(elem)
	var snapshot := dictionary;
	var propnames := elem.PropNames();
	foreach pname in propnames
		snapshot[pname] := elem.GetProp(pname);
	endforeach
	return snapshot;
endfunction

// Puts a debited amount back: onto the element if it still exists, else by
// recreating the element from the snapshot taken before the debit.
function RestoreCacheElement(df, key, snapshot, amount)
	var elem := df.FindElement(key);
	if(elem)
		var current := CInt(elem.GetProp("qty"));
		elem.SetProp("qty", current + amount);
		OmegaCacheDebug("RestoreCacheElement: key=" + key + " restored " + amount + " new_total=" + (current + amount));
		return current + amount;
	endif
	elem := df.CreateElement(key);
	if(!elem)
		OmegaCacheDebug("RestoreCacheElement: FAILED to recreate element " + key);
		return 0;
	endif
	var propnames := snapshot.keys();
	foreach pname in propnames
		if(pname != "qty")
			elem.SetProp(pname, snapshot[pname]);
		endif
	endforeach
	elem.SetProp("qty", amount);
	OmegaCacheDebug("RestoreCacheElement: key=" + key + " element recreated with " + amount);
	return amount;
endfunction

// Recreates an item in a container from a property snapshot (see
// SnapshotCacheElement). Only sets the non-default properties stored in it.
// Returns the created item, or error on failure.
// 2026-12-21 (review): an item with properties of its own is made outside the container and moved in
// finished. CreateItemInContainer adds to a plain stack that is already there and returns that stack, so
// one withdrawn special item turned the whole stack special. The move never merges.
function RecreateItemFromProps(container, props, amount)
	var objtype := CInt(props["objtype"]);
	var propnames := props.keys();
	var has_own_props := 0;
	foreach pname in propnames
		if(pname != "qty" and pname != "objtype" and pname != "weight")
			has_own_props := 1;
			break;
		endif
	endforeach

	var newitem;
	if(has_own_props)
		// DEFAULT_LOCATION_ITEM_CREATION from constants/locations.inc
		newitem := CreateItemAtLocation(6336, 1580, 0, objtype, amount, "britannia_alt");
	else
		newitem := CreateItemInContainer(container, objtype, amount);
	endif
	if(!newitem)
		OmegaCacheDebug("RecreateItem: FAILED to create " + Hex(objtype) + " x" + amount + " - returned 0");
		return newitem;
	endif
	if(newitem.errortext)
		OmegaCacheDebug("RecreateItem: FAILED to create " + Hex(objtype) + " x" + amount + " - " + newitem.errortext);
		return newitem;
	endif

	// Restore non-default properties from the snapshot
	foreach pname in propnames
		var val := props[pname];

		// Skip metadata properties
		if(pname == "qty" or pname == "objtype" or pname == "weight")
			continue;
		endif

		// Item properties compared against itemdesc
		if(pname == "color")
			newitem.color := CInt(val);
		elseif(pname == "graphic")
			newitem.graphic := CInt(val);
		elseif(pname == "quality")
			newitem.quality := CDbl(val);

		// Script overrides
		elseif(pname == "usescript")
			newitem.usescript := CStr(val);
		elseif(pname == "equipscript")
			newitem.equipscript := CStr(val);
		elseif(pname == "snoopscript")
			newitem.snoopscript := CStr(val);

		// Flags
		elseif(pname == "newbie")
			newitem.newbie := CInt(val);
		elseif(pname == "insured")
			newitem.insured := CInt(val);
		elseif(pname == "cursed")
			newitem.cursed := CInt(val);
		elseif(pname == "weight_multiplier_mod")
			newitem.weight_multiplier_mod := CDbl(val);

		// CProps — prefix "cprop_"
		elseif(pname[1,6] == "cprop_")
			var cprop_name := pname[7, len(pname)];
			SetObjProperty(newitem, cprop_name, val);
		endif
	endforeach

	// If BaseName CProp was restored, set the item's display name to match
	var base_name := GetObjProperty(newitem, "BaseName");
	if(base_name and base_name != "")
		SetName(newitem, CStr(base_name));
	endif

	if(has_own_props)
		// Only movable items can be stored, so it was movable when it went in.
		if(!newitem.movable)
			newitem.movable := 1;
		endif
		var moved_in := MoveItemToContainer(newitem, container);
		if(!moved_in)
			OmegaCacheDebug("RecreateItem: could not move " + Hex(objtype) + " x" + amount + " in - " + moved_in.errortext);
			DestroyItem(newitem);
			return moved_in;
		endif
	endif

	OmegaCacheDebug("RecreateItem: created " + Hex(objtype) + " x" + amount + " serial=" + newitem.serial);
	return newitem;
endfunction
