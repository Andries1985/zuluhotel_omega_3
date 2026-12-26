use uo;
use os;
use storage;
use datafile;
use basicio;

include ":containers:storageAreas";
include ":playervendor:include/escrow";
include "include/objtype";
include "include/random";

// 2026-10-10: WFH_ESCROW_VENDOR_NAME now lives in :playervendor:include/escrow (included above).
const WFH_ESCROW_STORAGE_NAME := "Merchant Escrow";
const WFH_ESCROW_REGISTRY_DATAFILE := "wfhescrowregistry";
const WFH_ESCROW_EXPIRE_SECONDS := 7776000; //90 days

// ReadGameClock() is uptime-since-boot and resets to 0 on every restart --
// fine for the short in-session cooldowns elsewhere in this package, but
// useless for a 90-day expiry that will outlive many restarts. POLCORE().systime
// is real wall-clock (same source pkg/opt/powerhour/powerhour.src uses for its
// own weekly schedule), so that's what the registry's "created" is stamped with.

function WFH_SaveToEscrow(payout_pack, ownerserial, sourceserial, feepaid := 0)

	var area := FindStorageArea(WFH_ESCROW_STORAGE_NAME);
	if (!area)
		area := CreateStorageArea(WFH_ESCROW_STORAGE_NAME);
	endif
	if (!area)
		return 0;
	endif

	var escrow_name := "WFHEscrow " + CStr(ownerserial) + " " + CStr(ReadGameClock()) + " " + CStr(Random(99999));
	var escrow_root := CreateRootItemInStorageArea(area, escrow_name, UOBJ_BACKPACK);
	if (!escrow_root)
		return 0;
	endif

	var created := POLCORE().systime;

	// 2026-12-15: never rename this container. The server finds it by its name after a
	// restart, and every package used to be called "Warrior for Hire Escrow".
	SetObjProperty(escrow_root, "ownerserial", ownerserial);
	SetObjProperty(escrow_root, "vendorserial", sourceserial);
	SetObjProperty(escrow_root, "vendorname", WFH_ESCROW_VENDOR_NAME);
	SetObjProperty(escrow_root, "created", created);
	if (feepaid)
		SetObjProperty(escrow_root, "wfhfeepaid", 1);	// 2026-12-24: an extra pack of the same warrior
	endif

	if (!MoveItemToContainer(payout_pack, escrow_root))
		DestroyRootItemInStorageArea(area, escrow_name);
		return 0;
	endif

	// Registered here, before the owner-resolution branch below, and
	// unconditionally regardless of how the rest of this function goes --
	// this is the only record WFH_SweepExpiredEscrow can find "every entry
	// across every owner" through (the datafile below is per-owner only), so
	// if this is skipped whenever the owner can't be resolved, exactly the
	// entries the 90-day expiry exists to eventually clean up would never be
	// swept at all.
	var entry_id := CStr(ownerserial) + "-" + CStr(ReadGameClock()) + "-" + CStr(Random(100000));
	WFH_RegisterEscrowEntry(entry_id, ownerserial, escrow_name, created);

	var owner_obj := SystemFindObjectBySerial(CInt(ownerserial), SYSFIND_SEARCH_OFFLINE_MOBILES);
	if (!owner_obj)
		return 1; //items are safely in escrow, and swept in 90 days regardless, even without a per-owner index entry below
	endif

	var owner_name := "Unknown Owner";
	if (owner_obj.name)
		owner_name := owner_obj.name;
	endif

	var df_name := BuildEscrowDatafileName(owner_obj);
	if (!df_name)
		return 1;
	endif

	var df := OpenDataFile(df_name);
	if (!df)
		CreateDataFile(df_name);
		df := OpenDataFile(df_name);
		if (!df)
			return 1;
		endif
	endif

	var vendor_key := CStr(sourceserial);
	var vendor_elem := df.FindElement(vendor_key);
	if (!vendor_elem)
		vendor_elem := df.CreateElement(vendor_key);
	endif
	if (!vendor_elem)
		UnloadDataFile(df_name);
		return 1;
	endif

	var entry := entry_id+"|"+CStr(ownerserial)+"|"+escrow_name+"|"+WFH_ESCROW_VENDOR_NAME+"|"+CStr(sourceserial)+"|"+CStr(created)+"|"+owner_name;

	var entries_str := vendor_elem.GetProp("entries");
	if (entries_str)
		entries_str := entries_str + "^" + entry;
	else
		entries_str := entry;
	endif
	vendor_elem.SetProp("entries", entries_str);

	UnloadDataFile(df_name);

	return 1;

endfunction

// The name a package is filed under, or "" when it is gone. One stored before
// 2026-12-15 was renamed and is recognised by what is written on it instead.
function WFH_FindRootKey(area, escrow_name, ownerserial, created)

	if (FindRootItemInStorageArea(area, escrow_name))
		return escrow_name;
	endif

	foreach escrow_root in area
		if (GetObjProperty(escrow_root, "vendorname") == WFH_ESCROW_VENDOR_NAME)
			if (CInt(GetObjProperty(escrow_root, "ownerserial")) == CInt(ownerserial) and CInt(GetObjProperty(escrow_root, "created")) == CInt(created))
				return _escrow_root_iter;
			endif
		endif
	endforeach

	return "";

endfunction

// Global index of every live WFH escrow entry (entry_id -> ownerserial,
// created), separate from the per-owner datafiles above. Those are keyed by
// owner, so there's no way to sweep "every WFH escrow entry across every
// owner" without one of these -- this is the only thing WFH_SweepExpiredEscrow
// reads from directly; the actual claim/destroy/index-removal logic below is
// all reused as-is from the functions that already existed.
function WFH_RegisterEscrowEntry(entry_id, ownerserial, escrow_name, created)

	var df := OpenDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
	if (!df)
		CreateDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
		df := OpenDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
		if (!df)
			return 0;
		endif
	endif

	var elem := df.FindElement(entry_id);
	if (!elem)
		elem := df.CreateElement(entry_id);
	endif
	if (!elem)
		UnloadDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
		return 0;
	endif

	elem.SetProp("ownerserial", ownerserial);
	elem.SetProp("escrow_name", escrow_name);
	elem.SetProp("created", created);

	UnloadDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
	return 1;

endfunction

function WFH_UnregisterEscrowEntry(entry_id)

	var df := OpenDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
	if (!df)
		return;
	endif

	df.DeleteElement(entry_id);
	UnloadDataFile(WFH_ESCROW_REGISTRY_DATAFILE);

endfunction

// Called on a slow, indefinite loop by escrowsweep.src (started once at boot
// via start.src). Finds every registry entry older than 90 real days and
// destroys it. Destruction works straight off the registry's own
// escrow_name -- it does NOT depend on a matching per-owner index entry
// existing (WFH_SaveToEscrow registers here unconditionally, even when the
// owner couldn't be resolved and no per-owner index entry was ever written,
// so this has to be able to clean those up too). When the owner *can* be
// resolved, this reuses the existing WFH_DestroyEscrowEntry (same path the
// High Priest's "no, dispose of them" branch already uses) so the per-owner
// index also gets pruned as a bonus; otherwise it destroys the storage-area
// item directly.
function WFH_SweepExpiredEscrow()

	var df := OpenDataFile(WFH_ESCROW_REGISTRY_DATAFILE);
	if (!df)
		return;
	endif

	var now := POLCORE().systime;
	var expired_names := dictionary;
	var expired_owners := dictionary;
	var expired_created := dictionary;

	foreach entry_id in (df.Keys())
		var elem := df.FindElement(entry_id);
		if (!elem) continue; endif
		var created := CInt(elem.GetProp("created"));
		if (!created) continue; endif
		if ((now - created) >= WFH_ESCROW_EXPIRE_SECONDS)
			expired_names.insert(entry_id, elem.GetProp("escrow_name"));
			expired_owners.insert(entry_id, CInt(elem.GetProp("ownerserial")));
			expired_created.insert(entry_id, created);
		endif
	endforeach

	// One open/delete-many/close pass for the registry itself, instead of a
	// separate open+close per expired entry.
	foreach entry_id in (expired_names.keys())
		df.DeleteElement(entry_id);
	endforeach

	UnloadDataFile(WFH_ESCROW_REGISTRY_DATAFILE);

	var area := FindStorageArea(WFH_ESCROW_STORAGE_NAME);

	foreach entry_id in (expired_names.keys())
		var escrow_name := expired_names[entry_id];
		var ownerserial := expired_owners[entry_id];
		var owner_obj := SystemFindObjectBySerial(ownerserial, SYSFIND_SEARCH_OFFLINE_MOBILES);

		if (owner_obj and escrow_name)
			// WFH_DestroyEscrowContents only (not the full WFH_DestroyEscrowEntry) --
			// the registry side is already handled by the batched delete pass above,
			// so calling the full version here would reopen/close the registry
			// datafile once per entry, right back into the same I/O pattern this
			// rewrite exists to avoid.
			WFH_DestroyEscrowContents(owner_obj, {entry_id, CStr(ownerserial), escrow_name, WFH_ESCROW_VENDOR_NAME, "0", expired_created[entry_id]});
		elseif (area and escrow_name)
			var root_key := WFH_FindRootKey(area, escrow_name, ownerserial, expired_created[entry_id]);
			if (root_key)
				DestroyRootItemInStorageArea(area, root_key);
			endif
		endif
	endforeach

endfunction

function WFH_LoadEscrowEntriesForOwner(ownerobj)

	var entries := {};
	var df_name := BuildEscrowDatafileName(ownerobj);
	if (!df_name)
		return entries;
	endif

	var df := OpenDataFile(df_name);
	if (!df)
		return entries;
	endif

	foreach vendor_key in (df.Keys())
		var vendor_elem := df.FindElement(vendor_key);
		if (!vendor_elem) continue; endif
		var entries_str := vendor_elem.GetProp("entries");
		if (!entries_str) continue; endif

		var parts := SplitWords(entries_str, "^");
		foreach part in parts
			if (part)
				var fields := SplitWords(part, "|");
				if (len(fields) >= 7 and fields[4] == WFH_ESCROW_VENDOR_NAME)
					entries.append({fields[1], fields[2], fields[3], fields[4], fields[5], fields[6], fields[7]});
				endif
			endif
		endforeach
	endforeach

	UnloadDataFile(df_name);
	return entries;

endfunction

function WFH_ClaimEscrowEntry(who, entry)

	var area := FindStorageArea(WFH_ESCROW_STORAGE_NAME);
	if (!area)
		return 0;
	endif

	var root_key := WFH_FindRootKey(area, entry[3], entry[2], entry[6]);
	if (!root_key)
		WFH_RemoveEscrowEntryById(who, entry[1]);
		return 0;
	endif
	var escrowroot := FindRootItemInStorageArea(area, root_key);

	var moved := 0;
	foreach item in EnumerateItemsInContainer(escrowroot)
		if (item.container == escrowroot)
			if (MoveItemToContainer(item, who.backpack))
				moved := moved + 1;
			endif
		endif
	endforeach

	var remaining := 0;
	foreach rem in EnumerateItemsInContainer(escrowroot)
		if (rem.container == escrowroot)
			remaining := remaining + 1;
		endif
	endforeach

	if (!remaining)
		DestroyRootItemInStorageArea(area, root_key);
		WFH_RemoveEscrowEntryById(who, entry[1]);
		WFH_UnregisterEscrowEntry(entry[1]);
	else
		// 2026-12-21 (review): the fee covers the whole package; see WFH_EscrowFeePaid.
		SetObjProperty(escrowroot, "wfhfeepaid", 1);
	endif

	return moved;

endfunction

// 2026-12-21 (review): 1 when this package is still there and its fee was paid, because an earlier claim
// could not hand over everything.
function WFH_EscrowFeePaid(entry)

	var area := FindStorageArea(WFH_ESCROW_STORAGE_NAME);
	if (!area)
		return 0;
	endif
	var root_key := WFH_FindRootKey(area, entry[3], entry[2], entry[6]);
	if (!root_key)
		return 0;
	endif
	return CInt(GetObjProperty(FindRootItemInStorageArea(area, root_key), "wfhfeepaid"));

endfunction

// Destroys the escrow item + per-owner index entry only -- does NOT touch
// the global registry. Split out from WFH_DestroyEscrowEntry so
// WFH_SweepExpiredEscrow (which already removed the registry row itself, in
// a single batched pass across every expired entry) can reuse this without
// each call reopening/closing the registry datafile a second time.
function WFH_DestroyEscrowContents(who, entry)

	var area := FindStorageArea(WFH_ESCROW_STORAGE_NAME);
	if (area)
		var root_key := WFH_FindRootKey(area, entry[3], entry[2], entry[6]);
		if (root_key)
			DestroyRootItemInStorageArea(area, root_key);
		endif
	endif

	WFH_RemoveEscrowEntryById(who, entry[1]);

endfunction

function WFH_DestroyEscrowEntry(who, entry)

	WFH_DestroyEscrowContents(who, entry);
	WFH_UnregisterEscrowEntry(entry[1]);

endfunction

function WFH_RemoveEscrowEntryById(who, entry_id)

	var df_name := BuildEscrowDatafileName(who);
	if (!df_name) return; endif

	var df := OpenDataFile(df_name);
	if (!df) return; endif

	foreach vendor_key in (df.Keys())
		var vendor_elem := df.FindElement(vendor_key);
		if (!vendor_elem) continue; endif
		var entries_str := vendor_elem.GetProp("entries");
		if (!entries_str) continue; endif

		var parts := SplitWords(entries_str, "^");
		var new_parts := {};
		var found := 0;
		foreach part in parts
			if (part)
				var fields := SplitWords(part, "|");
				if (len(fields) >= 1 and fields[1] == entry_id)
					found := 1;
				else
					new_parts.append(part);
				endif
			endif
		endforeach

		if (found)
			if (len(new_parts) > 0)
				var encoded := "";
				foreach p in new_parts
					if (encoded)
						encoded := encoded + "^";
					endif
					encoded := encoded + p;
				endforeach
				vendor_elem.SetProp("entries", encoded);
			else
				df.DeleteElement(vendor_key);
			endif
		endif
	endforeach

	UnloadDataFile(df_name);

endfunction


// 2026-10-10: what WFH_EscrowCorpseGear did with a warrior's gear.
const WFH_GEAR_NONE := 0;	// nothing to save (no owner, or the corpse held nothing)
const WFH_GEAR_ESCROWED := 1;	// in the High Priest's escrow
const WFH_GEAR_BANKED := 2;	// escrow failed; moved to the owner's bank box
const WFH_GEAR_GROUND := 3;	// both failed; left on the ground

// 2026-10-10: moves every root item of a Warrior for Hire corpse (worn gear and pack contents) into
// the owner's escrow, falling back to the owner's bank box if the escrow cannot be written, and
// only then to the ground. Shared by corpsedecay.src (a dead warrior's corpse decaying) and
// death.src (a warrior its owner gave up, which has no corpse to wait for). Tells the owner where
// the gear went if he is online. Returns one of the WFH_GEAR_ codes.
function WFH_EscrowCorpseGear(corpse, ownerserial)

	var rootitems := EnumerateItemsInContainer(corpse, ENUMERATE_ROOT_ONLY);
	if (!ownerserial or !len(rootitems))
		return WFH_GEAR_NONE;
	endif

	var warriorname := GetObjProperty(corpse, "Name");
	if (!warriorname)
		warriorname := "Your warrior";
	endif

	var payout := CreateItemAtLocation(corpse.x, corpse.y, corpse.z, UOBJ_BACKPACK, 1, corpse.realm);
	if (!payout)
		// Cannot build the carrying pack: drop the gear where the warrior fell rather than lose it with the corpse.
		foreach item in rootitems
			MoveObjectToLocation(item, corpse.x, corpse.y, corpse.z, corpse.realm, MOVEOBJECT_FORCELOCATION);
		endforeach
		Print("WFH gear: could not create a carrying pack for " + warriorname + " (owner " + CStr(ownerserial) + "); gear left on the ground at " + corpse.x + "," + corpse.y + "," + corpse.z);
		return WFH_GEAR_GROUND;
	endif

	// 2026-12-24: another pack is opened when one can't take more; what no pack takes stays where the warrior fell
	var payouts := {payout};
	foreach item in rootitems
		if (!MoveItemToContainer(item, payout))
			var stored := 0;
			var extra := CreateItemAtLocation(corpse.x, corpse.y, corpse.z, UOBJ_BACKPACK, 1, corpse.realm);
			if (extra)
				if (MoveItemToContainer(item, extra))
					payout := extra;
					payouts.append(extra);
					stored := 1;
				else
					DestroyItem(extra);
				endif
			endif
			if (!stored)
				MoveObjectToLocation(item, corpse.x, corpse.y, corpse.z, corpse.realm, MOVEOBJECT_FORCELOCATION);
			endif
		endif
	endforeach

	// the worst of what happened to any pack is the answer
	var worst := WFH_GEAR_ESCROWED;
	var feepaid := 0;
	foreach gear_pack in payouts
		var code := WFH_StoreGearPack(gear_pack, corpse, ownerserial, warriorname, feepaid);
		if (code > worst)
			worst := code;
		endif
		feepaid := 1;	// one fee covers the warrior's whole gear
	endforeach

	return worst;

endfunction

// Escrow, else the owner's bank box, else left where it lies.
function WFH_StoreGearPack(payout, corpse, ownerserial, warriorname, feepaid)

	var owner := SystemFindObjectBySerial(CInt(ownerserial));	// online only: nobody to message otherwise

	if (WFH_SaveToEscrow(payout, ownerserial, corpse.serial, feepaid))
		if (owner and !feepaid)
			SendSysMessage(owner, warriorname + "'s belongings were left with the High Priest. Ask him to 'recover belongings' for 20,000 gold within 90 days.");
		endif
		return WFH_GEAR_ESCROWED;
	endif

	// Escrow failed: do not destroy the gear. Try the owner's bank box.
	var ownerobj := owner;
	if (!ownerobj)
		ownerobj := SystemFindObjectBySerial(CInt(ownerserial), SYSFIND_SEARCH_OFFLINE_MOBILES);
	endif
	if (ownerobj)
		var bankbox := CP_GetStorageContainerForMobile(ownerobj, CP_DEFAULT_AREA, CP_CREATE);
		if (bankbox)
			if (MoveItemToContainer(payout, bankbox))
				Print("WFH gear: escrow failed for " + warriorname + " (owner " + CStr(ownerserial) + "); gear moved to the owner's bank box.");
				if (owner)
					SendSysMessage(owner, warriorname + "'s belongings could not be escrowed and were placed in your bank box.");
				endif
				return WFH_GEAR_BANKED;
			endif
		endif
	endif

	Print("WFH gear: escrow AND bank box failed for " + warriorname + " (owner " + CStr(ownerserial) + "); gear left on the ground at " + corpse.x + "," + corpse.y + "," + corpse.z);
	return WFH_GEAR_GROUND;

endfunction
