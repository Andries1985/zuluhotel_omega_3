// Shared player-vendor escrow helpers

use os;
use uo;
use util;
use datafile;
use storage;

const PLAYERVENDOR_ESCROW_DF_PREFIX := "merchantescrow_";
// 2026-10-10: the one copy of the Warrior for Hire escrow vendor name. wfhescrow.inc files gear
// under it and .escrow (escrow.src) hides those entries; each used to define its own copy.
const WFH_ESCROW_VENDOR_NAME := "Warrior for Hire";

// 2026-12-15: storing, finding and removing a package is shared by player vendors
// (playermerchant.src), static houses (:statichousing:housereset) and .escrow.
const ESCROW_STORAGE_NAME := "Merchant Escrow";
// Goods from a house that was given up or decayed. Only these expire.
const ESCROW_KIND_HOUSE := "house";
const ESCROW_HOUSE_SECONDS := 31536000;	// one year of real time

// The fields of one entry in an owner's list. ENTRY_KIND is missing on vendor packages.
const ENTRY_ID_IDX := 1;
const ENTRY_OWNERSERIAL_IDX := 2;
const ENTRY_ESCROWNAME_IDX := 3;
const ENTRY_VENDORNAME_IDX := 4;
const ENTRY_VENDORSERIAL_IDX := 5;
const ENTRY_CREATED_IDX := 6;
const ENTRY_OWNERNAME_IDX := 7;
const ENTRY_KIND_IDX := 8;

function BuildEscrowLegacyDatafileName(player_obj)
	if(!player_obj)
		return "";
	endif

	var name := player_obj.name;
	var sanitized := StrReplace(name, " ", "_");
	return PLAYERVENDOR_ESCROW_DF_PREFIX + sanitized + "_" + player_obj.serial;
endfunction

// Where the .escrow lists live. 2026-12-17: without a package in the name, a datafile opens in the folder of the script
// that runs, so a static house wrote its list where .escrow never looked and the goods could not be collected.
const ESCROW_LIST_PACKAGE := ":playervendor:";

// file_package is empty for Warrior for Hire, which keeps its own lists in its own folder.
function BuildEscrowDatafileName(player_obj, file_package := "")
	if(!player_obj)
		return "";
	endif

	var serial_name := file_package + PLAYERVENDOR_ESCROW_DF_PREFIX + CStr(player_obj.serial);
	var serial_df := OpenDataFile(serial_name);
	if(serial_df)
		UnloadDataFile(serial_name);
		return serial_name;
	endif

	var legacy_name := file_package + BuildEscrowLegacyDatafileName(player_obj);
	var legacy_df := OpenDataFile(legacy_name);
	if(legacy_df)
		UnloadDataFile(legacy_name);
		return legacy_name;
	endif

	return serial_name;
endfunction

function Escrow_OpenStorage()
	var area := FindStorageArea(ESCROW_STORAGE_NAME);
	if(!area)
		area := CreateStorageArea(ESCROW_STORAGE_NAME);
	endif
	return area;
endfunction

// The list is one text with "^" between entries and "|" between fields, so neither
// may be part of a name.
function Escrow_CleanName(raw_name)
	var cleaned := StrReplace(CStr(raw_name), "|", " ");
	return StrReplace(cleaned, "^", " ");
endfunction

// Makes an empty package and lists it for its owner. Returns the container to fill, or 0.
// owner_obj is the character it is listed under (0 when nobody can be found: the
// package is still kept, and written to the log so staff can hand it over).
//
// The container's name is how the server finds it again after a restart, so it must
// never be renamed. It used to be, which lost packages: the display name lives in
// "vendorname" and in the owner's list instead.
function Escrow_CreatePackage(owner_obj, ownerserial, source_name, source_serial, kind := "")
	var area := Escrow_OpenStorage();
	if(!area)
		return 0;
	endif

	var stamp := ReadGameClock();
	var created := stamp;
	if(kind == ESCROW_KIND_HOUSE)
		created := POLCORE().systime;
	endif
	var unique := CStr(CInt(ownerserial)) + " " + CStr(stamp) + " " + CStr(RandomInt(1000000));
	var escrow_name := "PMEscrow " + unique;
	var escrow_root := CreateRootItemInStorageArea(area, escrow_name, 0xE75);
	if(!escrow_root)
		return 0;
	endif

	source_name := Escrow_CleanName(source_name);
	SetObjProperty(escrow_root, "ownerserial", CInt(ownerserial));
	SetObjProperty(escrow_root, "vendorserial", CInt(source_serial));
	SetObjProperty(escrow_root, "vendorname", source_name);
	SetObjProperty(escrow_root, "created", created);
	if(kind)
		SetObjProperty(escrow_root, "kind", kind);
	endif

	var owner_name := "Unknown Owner";
	if(owner_obj)
		owner_name := Escrow_CleanName(owner_obj.name);
	endif
	var entry := Escrow_EntryIdFor(escrow_name) + "|" + CStr(CInt(ownerserial)) + "|" + escrow_name + "|" + source_name + "|" + CStr(CInt(source_serial)) + "|" + CStr(created) + "|" + owner_name;
	if(kind)
		entry := entry + "|" + kind;
	endif

	var listed := 0;
	if(owner_obj)
		listed := Escrow_AddEntry(owner_obj, source_serial, entry);
	endif
	if(listed)
		SetObjProperty(escrow_root, "listed_under", owner_obj.serial);
	else
		SysLog("Escrow package [" + escrow_name + "] from [" + source_name + "] is stored but not listed: no owner found for serial " + CStr(CInt(ownerserial)));
	endif
	return escrow_root;
endfunction

function Escrow_AddEntry(owner_obj, source_serial, entry)
	var df_name := BuildEscrowDatafileName(owner_obj, ESCROW_LIST_PACKAGE);
	if(!df_name)
		return 0;
	endif
	var df := OpenDataFile(df_name);
	if(!df)
		CreateDataFile(df_name);
		df := OpenDataFile(df_name);
		if(!df)
			return 0;
		endif
	endif

	var source_key := CStr(CInt(source_serial));
	var source_elem := df.FindElement(source_key);
	if(!source_elem)
		source_elem := df.CreateElement(source_key);
	endif
	var added := 0;
	if(source_elem)
		var entries_str := source_elem.GetProp("entries");
		if(entries_str)
			entry := entries_str + "^" + entry;
		endif
		source_elem.SetProp("entries", entry);
		added := 1;
	endif
	UnloadDataFile(df_name);
	return added;
endfunction

// Takes back a package that was just made and couldn't be used. Its id in the list is
// its name after "PMEscrow ", with dashes.
function Escrow_DropPackage(escrow_root, owner_obj)
	var escrow_name := escrow_root.name;
	if(owner_obj)
		Escrow_RemoveEntry(owner_obj, Escrow_EntryIdFor(escrow_name));
	endif
	DestroyRootItemInStorageArea(Escrow_OpenStorage(), escrow_name);
endfunction

function Escrow_EntryIdFor(escrow_name)
	return StrReplace(SubStr(escrow_name, 10, len(escrow_name) - 9), " ", "-");
endfunction

// Every package listed for this character, except Warrior for Hire ones, which are
// recovered through the High Priest. Use the ENTRY_ constants on each.
function Escrow_ListEntries(owner_obj)
	var entries := {};
	var df_name := BuildEscrowDatafileName(owner_obj, ESCROW_LIST_PACKAGE);
	if(!df_name)
		return entries;
	endif
	var df := OpenDataFile(df_name);
	if(!df)
		return entries;
	endif
	var source_keys := df.Keys();
	foreach source_key in source_keys
		var source_elem := df.FindElement(source_key);
		if(source_elem)
			var entries_str := source_elem.GetProp("entries");
			if(entries_str)
				var parts := SplitWords(entries_str, "^");
				foreach part in parts
					var fields := SplitWords(part, "|");
					if(len(fields) >= ENTRY_OWNERNAME_IDX)
						if(fields[ENTRY_VENDORNAME_IDX] != WFH_ESCROW_VENDOR_NAME)
							entries.append(fields);
						endif
					endif
				endforeach
			endif
		endif
	endforeach
	UnloadDataFile(df_name);
	return entries;
endfunction

function Escrow_RemoveEntry(owner_obj, entry_id)
	var df_name := BuildEscrowDatafileName(owner_obj, ESCROW_LIST_PACKAGE);
	if(!df_name)
		return 0;
	endif
	var df := OpenDataFile(df_name);
	if(!df)
		return 0;
	endif
	var removed := 0;
	var source_keys := df.Keys();
	foreach source_key in source_keys
		var source_elem := df.FindElement(source_key);
		if(source_elem)
			var entries_str := source_elem.GetProp("entries");
			if(entries_str)
				var parts := SplitWords(entries_str, "^");
				var kept := "";
				var found := 0;
				foreach part in parts
					var fields := SplitWords(part, "|");
					if(fields[ENTRY_ID_IDX] == entry_id)
						found := 1;
					elseif(kept)
						kept := kept + "^" + part;
					else
						kept := part;
					endif
				endforeach
				if(found)
					removed := 1;
					if(kept)
						source_elem.SetProp("entries", kept);
					else
						df.DeleteElement(source_key);
					endif
				endif
			endif
		endif
	endforeach
	UnloadDataFile(df_name);
	return removed;
endfunction

// The name a package is filed under, or "" when it is gone. Packages stored before
// 2026-12-15 had their container renamed and are filed under that name after a
// restart, so those are recognised by what is written on them.
function Escrow_FindRootKey(area, entry)
	if(FindRootItemInStorageArea(area, entry[ENTRY_ESCROWNAME_IDX]))
		return entry[ENTRY_ESCROWNAME_IDX];
	endif
	foreach escrow_root in area
		// 2026-12-15 (review): not the newer ones ("listed_under"). They are always found by name, and a second click
		// on a collected package matched the next package of the same vendor.
		if(GetObjProperty(escrow_root, "listed_under"))
			continue;
		endif
		if(CInt(GetObjProperty(escrow_root, "ownerserial")) == CInt(entry[ENTRY_OWNERSERIAL_IDX]))
			if(CInt(GetObjProperty(escrow_root, "vendorserial")) == CInt(entry[ENTRY_VENDORSERIAL_IDX]))
				var apart := CInt(GetObjProperty(escrow_root, "created")) - CInt(entry[ENTRY_CREATED_IDX]);
				if(apart >= -5 && apart <= 5)
					return _escrow_root_iter;
				endif
			endif
		endif
	endforeach
	return "";
endfunction

// Seconds left before a package is cleared away, or -1 when it is kept forever.
function Escrow_SecondsLeft(entry)
	if(len(entry) < ENTRY_KIND_IDX)
		return -1;
	endif
	if(entry[ENTRY_KIND_IDX] != ESCROW_KIND_HOUSE)
		return -1;
	endif
	var left := CInt(entry[ENTRY_CREATED_IDX]) + ESCROW_HOUSE_SECONDS - POLCORE().systime;
	if(left < 0)
		return 0;
	endif
	return left;
endfunction

// 2026-12-17: puts house packages back on their owner's list when they are missing there. Until this date they were
// listed in the static house folder, where .escrow never looked. Run once a day by escrowsweep.src.
function Escrow_RelistHousePackages()
	var area := FindStorageArea(ESCROW_STORAGE_NAME);
	if(!area)
		return 0;
	endif
	var relisted := 0;
	foreach escrow_root in area
		if(GetObjProperty(escrow_root, "kind") == ESCROW_KIND_HOUSE)
			var owner_obj := SystemFindObjectBySerial(CInt(GetObjProperty(escrow_root, "listed_under")), SYSFIND_SEARCH_OFFLINE_MOBILES);
			if(owner_obj)
				var entry_id := Escrow_EntryIdFor(_escrow_root_iter);
				var listed := 0;
				var entries := Escrow_ListEntries(owner_obj);
				foreach listed_entry in entries
					if(listed_entry[ENTRY_ID_IDX] == entry_id)
						listed := 1;
						break;
					endif
				endforeach
				if(!listed)
					var source_serial := CStr(CInt(GetObjProperty(escrow_root, "vendorserial")));
					var entry := entry_id + "|" + CStr(CInt(GetObjProperty(escrow_root, "ownerserial"))) + "|" + _escrow_root_iter + "|" + GetObjProperty(escrow_root, "vendorname") + "|" + source_serial + "|" + CStr(CInt(GetObjProperty(escrow_root, "created"))) + "|" + Escrow_CleanName(owner_obj.name) + "|" + ESCROW_KIND_HOUSE;
					if(Escrow_AddEntry(owner_obj, source_serial, entry))
						relisted := relisted + 1;
						SysLog("Escrow: house package [" + _escrow_root_iter + "] is listed for its owner again.");
					endif
				endif
			endif
		endif
	endforeach
	return relisted;
endfunction

// Clears away house packages older than a year. Run once a day by escrowsweep.src.
function Escrow_SweepHousePackages()
	var area := FindStorageArea(ESCROW_STORAGE_NAME);
	if(!area)
		return 0;
	endif
	var expired := {};
	var now := POLCORE().systime;
	foreach escrow_root in area
		if(GetObjProperty(escrow_root, "kind") == ESCROW_KIND_HOUSE)
			if(CInt(GetObjProperty(escrow_root, "created")) + ESCROW_HOUSE_SECONDS <= now)
				expired.append(struct{"key" := _escrow_root_iter, "listed_under" := CInt(GetObjProperty(escrow_root, "listed_under"))});
			endif
		endif
	endforeach
	foreach package in expired
		var owner_obj := SystemFindObjectBySerial(package.listed_under, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(owner_obj)
			Escrow_RemoveEntry(owner_obj, Escrow_EntryIdFor(package.key));
		endif
		DestroyRootItemInStorageArea(area, package.key);
		SysLog("Escrow: house package [" + package.key + "] expired after a year and was removed.");
		SleepMS(5);
	endforeach
	return len(expired);
endfunction
