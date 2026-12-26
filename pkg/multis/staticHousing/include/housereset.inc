// housereset.inc -- giving a static house back to the market (2026-12-15).
//
// Static houses can't be transferred. An owner gives one up, or it decays; both
// end here:
//   STH_EmptyHouse     everything inside goes to the owner's escrow (.escrow)
//   STH_ResetForSale   new lock, doors open, lists cleared, "For Sale" on the sign
// STH_ReturnToMarket does both. The sign carries "Emptying" while it runs, so a
// restart halfway through is picked up again by sign/control.src.
//
// The including script needs include/housing (CloseVendorsInHouse).
use uo;
use os;
use guilds;
use polsys;

include "include/objtype";
include "include/omegacache_utils";
include ":omegacache:cachestore";
include ":containers:storageAreas";
include ":keys:key";
include ":house:multihouse_settings";
include ":houseExtras:settings";
include ":playervendor:include/escrow";
include "include/housesigngump";
include ":guilds:include/guildconstants";
include ":guilds:items/guildstone/companions";
// 2026-12-24: STH_ListContents, STH_BelongsElsewhere and STH_RecountLimits, shared with deed houses
include ":house:recount";

const STH_PACK_MAX_ITEMS	:= 100;
const STH_PACK_MAX_WEIGHT	:= 40000;
const STH_EMPTY_PASSES		:= 3;
const STH_EMPTY_SECONDS		:= 1800;	// how long it keeps trying while something can't be packed

const STH_HOUSE_TELEPORTER	:= 0x15000;
const STH_TELEPORTER_KIT	:= 0x11EB7;
const STH_TRASH_BARREL		:= 0x27007;
const STH_TRANSFER_DEED		:= 0x28888;
const STH_CORPSE		:= 0x2006;

///////////////////
// The sign
///////////////////

function STH_DecayText(sign)
	if (GetObjProperty(sign, "nodecay"))
		return "[this house is like new]";
	endif
	var left := CInt(GetObjProperty(sign, "decay")) - ReadGameClock();
	if (left > 861000)
		return "[this house is like new]";
	elseif (left > 604800)
		return "[this house is slightly worn]";
	elseif (left > 259200)
		return "[this house is fairly worn]";
	elseif (left > 86400)
		return "[this house is greatly worn]";
	endif
	return "[this house is in danger of collapsing]";
endfunction

// "My House, [this house is like new]", as on the other houses. A house that is for
// sale keeps its "For Sale" text.
function STH_UpdateSignName(sign)
	var label := "";
	if (GetObjProperty(sign, "NewHouse"))
		label := "For Sale " + CStr(CInt(GetObjProperty(sign, "Price"))) + " Gold. Lockdowns: " + CStr(CInt(GetObjProperty(sign, "MaxLockdowns"))) + " Secures: " + CStr(CInt(GetObjProperty(sign, "MaxSecures")));
	else
		label := GetObjProperty(sign, "signname");
		if (!label)
			label := "A house";
		endif
		label := CStr(label) + ", " + STH_DecayText(sign);
	endif
	if (sign.name != label)
		sign.name := label;
	endif
endfunction

///////////////////
// Who gets the goods
///////////////////

// The owning character, also when offline. If that one was deleted, any other
// character on the owning account. 0 when nobody is left.
function STH_FindOwner(sign)
	var owner := SystemFindObjectBySerial(CInt(GetObjProperty(sign, "ownerserial")), SYSFIND_SEARCH_OFFLINE_MOBILES);
	if (owner)
		return owner;
	endif
	var acct := STH_FindOwnerAccount(sign);
	if (acct)
		var slot;
		for (slot := 1; slot <= 7; slot := slot + 1)
			var character := acct.GetCharacter(slot);
			if (character)
				return character;
			endif
		endfor
	endif
	return 0;
endfunction

function STH_FindOwnerAccount(sign)
	var acctname := GetObjProperty(sign, "owneracct");
	if (!acctname)
		return 0;
	endif
	var acct := FindAccount(CStr(acctname));
	if (!acct)
		return 0;
	endif
	return acct;
endfunction

///////////////////
// What is in the house
///////////////////

// True when a player fixed it in place here, so not scenery that was there before.
function STH_IsHeldByHouse(sign, thing)
	var marks := array{"lockeddown", "secure", "secured", "displaycontainer", "olditem"};
	foreach mark_name in marks
		if (GetObjProperty(thing, mark_name))
			return 1;
		endif
	endforeach
	return (CInt(GetObjProperty(thing, "signserial")) == sign.serial || CInt(GetObjProperty(thing, "houseserial")) == sign.serial);
endfunction

// Refused while it is a guild's house: the guild would keep pointing at it.
function STH_IsActiveGuildHouse(sign)
	var guild_list := ListGuilds();
	foreach guild in guild_list
		if (CInt(guild.getprop("GuildHouse")) == sign.serial)
			return 1;
		endif
	endforeach
	return 0;
endfunction

function STH_HasGuildstone(sign)
	var contents := sign.GetItemsInHouse();
	foreach thing in contents
		if (thing.objtype == GUILDSTONE_OBJTYPE)
			return 1;
		endif
	endforeach
	return 0;
endfunction

///////////////////
// Packing
///////////////////

// Sends everything in the house to the owner's escrow. Returns
// struct{ packages, items, failed }.
function STH_EmptyHouse(sign)
	var owner := STH_FindOwner(sign);
	var house_name := GetObjProperty(sign, "signname");
	if (!house_name)
		house_name := "A house";
	endif
	var job := struct{
		"sign" := sign,
		"owner" := owner,
		"ownerserial" := CInt(GetObjProperty(sign, "ownerserial")),
		"label" := CStr(house_name) + " at " + sign.x + ", " + sign.y,
		"bag" := 0,
		"packages" := 0,
		"items" := 0,
		"failed" := 0
	};

	var pass;
	for (pass := 1; pass <= STH_EMPTY_PASSES; pass := pass + 1)
		job.failed := 0;
		var contents := STH_ListContents(sign);
		foreach thing in contents
			// Gone already when it was part of something handled before it.
			if (thing)
				STH_PackThing(job, thing);
			endif
			SleepMS(2);
		endforeach
		if (!job.failed)
			break;
		endif
		// Somebody is holding or using it. Try again in a moment.
		Sleep(5);
	endfor

	if (job.failed)
		SysLog("Static house sign " + CStr(sign.serial) + ": " + job.failed + " item(s) could not be moved to escrow and were left in the house.");
	endif
	return struct{"packages" := job.packages, "items" := job.items, "failed" := job.failed};
endfunction

function STH_PackThing(byref job, thing)
	var sign := job.sign;
	if (thing.serial == sign.serial || thing.IsA(POLCLASS_MOBILE) || thing.IsA(POLCLASS_MULTI))
		return;
	endif
	if (thing.objtype == STH_CORPSE)
		return; // somebody's body, and theirs to loot
	endif
	if (STH_BelongsElsewhere(sign, thing))
		return;
	endif

	case (thing.objtype)
		STH_HOUSE_TELEPORTER:
			DemolishTeleporter(thing, 0);
			STH_PackNew(job, STH_TELEPORTER_KIT);
			return;
		STH_TRASH_BARREL:
			DestroyItem(thing);
			return;
		GUILDSTONE_OBJTYPE:
			// Can't survive without its house, as with the other house types.
			DestroyGuildstoneCompanions(thing);
			var all_guilds := ListGuilds();
			foreach guild in all_guilds
				if (guild.getprop(GUILD_STONE) == thing.serial)
					guild.eraseprop(GUILD_STONE);
					break;
				endif
			endforeach
			DestroyItem(thing);
			return;
		OMEGACACHE_OBJTYPE:
			STH_PackCache(job, thing);
			return;
	endcase

	if (thing.IsDoor() || thing.IsHouseSign())
		return;
	endif
	if (!thing.movable && !STH_IsHeldByHouse(sign, thing))
		return; // was here before the owner was
	endif

	if (GetObjProperty(thing, "DeedObjType"))
		STH_PackDeeded(job, thing);
		return;
	endif

	// A locked down container was swapped for a lookalike that can't be opened.
	var old_objtype := CInt(GetObjProperty(thing, "olditem"));
	if (old_objtype)
		// 2026-12-15 (review): reserved first. One that is in use could not be destroyed afterwards, and
		// the new one was a second copy.
		if (!ReserveItem(thing))
			job.failed := job.failed + 1;
			return;
		endif
		var original := STH_PackNew(job, old_objtype);
		if (original)
			original.name := thing.name;
			original.color := thing.color;
			original.graphic := thing.graphic;
			if (GetObjProperty(thing, "LockID"))
				SetObjProperty(original, "LockID", GetObjProperty(thing, "LockID"));
			endif
			DestroyItem(thing);
		else
			ReleaseItem(thing);
		endif
		return;
	endif

	STH_Unfix(thing);
	STH_PackItem(job, thing);
endfunction

// 2026-12-24: what is stored in the house's Omega Cache goes to escrow like everything else, and the cache
// becomes its deed again. If anything can't be packed the cache stays for the next try.
function STH_PackCache(byref job, cache)
	var sign := job.sign;
	var house_serial := CInt(GetObjProperty(cache, "houseserial"));
	STH_PackCacheStore(job, house_serial);

	// Unlinked in the same breath as the check, so nobody can put anything in afterwards.
	set_critical(1);
	var is_empty := IsOmegaCacheEmpty(house_serial);
	if (is_empty)
		EraseObjProperty(cache, "houseserial");
	endif
	set_critical(0);
	if (!is_empty)
		SysLog("Static house sign " + CStr(sign.serial) + ": Omega Cache " + CStr(cache.serial) + " still holds items.");
		job.failed := job.failed + 1;
		return;
	endif

	if (STH_PackNew(job, OMEGACACHE_DEED_OBJTYPE))
		DestroyItem(cache);
	else
		SetObjProperty(cache, "houseserial", house_serial);
	endif
endfunction

function STH_PackCacheStore(byref job, house_serial)
	var df := OpenOmegaCacheStore(house_serial);
	if (!df)
		return;
	endif
	var store_keys := df.Keys();
	foreach store_key in store_keys
		if (store_key[1, 3] != LEASE_PREFIX)
			while (STH_PackCacheStack(job, df, store_key))
				SleepMS(2);
			endwhile
		endif
	endforeach
	// What is left are the reservations of a craft that was running.
	store_keys := df.Keys();
	foreach store_key in store_keys
		if (store_key[1, 3] == LEASE_PREFIX)
			df.DeleteElement(store_key);
		endif
	endforeach
endfunction

// One stack from the store into escrow. Returns 1 when it worked, 0 when nothing is left or it failed.
function STH_PackCacheStack(byref job, df, store_key)
	var elem := df.FindElement(store_key);
	if (!elem)
		return 0;
	endif
	var objtype := CInt(elem.GetProp("objtype"));
	var amount := CInt(elem.GetProp("qty"));
	var desc_info := GetItemDescriptor(objtype);
	if (!desc_info || amount < 1)
		SysLog("Static house sign " + CStr(job.sign.serial) + ": " + amount + " of " + Hex(objtype) + " in its Omega Cache no longer exist as an item and were dropped.");
		df.DeleteElement(store_key);
		return 0;
	endif

	var stack_limit := CInt(desc_info.StackLimit);
	if (stack_limit < 1 || stack_limit > 60000)
		stack_limit := 60000;
	endif
	if (amount > stack_limit)
		amount := stack_limit;
	endif
	var unit_weight := CDbl(elem.GetProp("weight"));
	if (unit_weight > 0.0)
		// Only divided when it is too heavy: for coins, that weigh next to nothing, the result is too big for a whole number.
		if (amount * unit_weight > STH_PACK_MAX_WEIGHT - 1000)
			amount := CInt((STH_PACK_MAX_WEIGHT - 1000) / unit_weight);
			if (amount < 1)
				amount := 1;
			endif
		endif
	else
		unit_weight := 0.0;
	endif

	var bag := STH_PackWithRoom(job, 1, CInt(amount * unit_weight) + 1);
	if (!bag)
		return 0;
	endif

	// Taken out and made in one step, as in the cache's own withdrawal.
	var packed := 0;
	set_critical(1);
	elem := df.FindElement(store_key);
	if (elem)
		var snapshot := SnapshotCacheElement(elem);
		var taken := DebitCacheElement(df, store_key, amount, 0);
		if (taken > 0)
			var newitem := RecreateItemFromProps(bag, snapshot, taken);
			if (newitem)
				packed := 1;
			else
				RestoreCacheElement(df, store_key, snapshot, taken);
			endif
		endif
	endif
	set_critical(0);
	if (packed)
		job.items := job.items + 1;
	endif
	return packed;
endfunction

// Takes every house mark off an item, so it is an ordinary one again.
function STH_Unfix(thing)
	if (GetObjProperty(thing, "secure") || GetObjProperty(thing, "secured"))
		// 2026-12-15 (review): CStr() of a missing one gave the error's text as the script name.
		var old_script := GetObjProperty(thing, "oldscript");
		if (!old_script)
			old_script := "";
		endif
		thing.usescript := CStr(old_script);
	endif
	if (GetObjProperty(thing, "displaycontainer"))
		var shown := EnumerateItemsInContainer(thing);
		foreach item in shown
			item.movable := 1;
		endforeach
	endif
	var marks := array{"secure", "secured", "SecuredLevel", "lockeddown", "displaycontainer", "houseserial", "signserial", "oldscript", "boxserial"};
	foreach mark_name in marks
		EraseObjProperty(thing, mark_name);
	endforeach
	thing.movable := 1;
endfunction

// Furniture placed from a deed becomes that deed again, with what the deed knew
// about it (the same list as .redeed). Things stored in it are packed first.
function STH_PackDeeded(byref job, thing)
	var deed_objtype := CInt(GetObjProperty(thing, "DeedObjType"));
	var parts := {};
	var part_serials := GetObjProperty(thing, "OtherItems");
	if (part_serials)
		foreach part_serial in part_serials
			var part := SystemFindObjectBySerial(CInt(part_serial));
			if (part)
				parts.append(part);
			endif
		endforeach
	endif
	if (!(thing.serial in part_serials))
		parts.append(thing);
	endif

	// 2026-12-15 (review): the same here, or the deed was a second copy of furniture somebody was using.
	var held := {};
	foreach part in parts
		if (!ReserveItem(part))
			job.failed := job.failed + 1;
			STH_LetGo(held);
			return;
		endif
		held.append(part);
	endforeach

	var left_inside := 0;
	foreach part in parts
		if (part.IsA(POLCLASS_CONTAINER))
			left_inside := left_inside + STH_PackContents(job, part);
		endif
	endforeach
	if (left_inside)
		STH_LetGo(held);
		return; // never destroy a chest that still holds something
	endif

	var deed := STH_PackNew(job, deed_objtype);
	if (!deed)
		STH_LetGo(held);
		return;
	endif
	var deed_color := GetObjProperty(thing, "DeedColor");
	if (deed_color != error)
		deed.color := CInt(deed_color);
	elseif (thing.IsCarpet())
		deed.color := thing.color; // 2026-12-15 (review): a dyed carpet lost its colour
	endif
	var kept_props := array{"BaseName", "DeedName", "CraftedBy", "CraftedWith", "IsExceptional", "IDed"};
	foreach prop_name in kept_props
		var prop_value := GetObjProperty(thing, prop_name);
		if (prop_value)
			SetObjProperty(deed, prop_name, prop_value);
		endif
	endforeach
	if (GetObjProperty(deed, "DeedName"))
		deed.name := CStr(GetObjProperty(deed, "DeedName"));
	endif
	// An Anniversary Painting remembers its picture (the south graphic).
	if (thing.objtype == 0xAED9)
		SetObjProperty(deed, "PaintingPicture", thing.graphic);
	elseif (thing.objtype == 0xAEDA)
		SetObjProperty(deed, "PaintingPicture", thing.graphic - 1);
	endif

	foreach part in parts
		part.movable := 1;
		DestroyItem(part);
	endforeach
endfunction

function STH_LetGo(held)
	foreach part in held
		ReleaseItem(part);
	endforeach
endfunction

// Packs what is directly inside a container. Returns how many things stayed behind.
function STH_PackContents(byref job, box)
	var contents := EnumerateItemsInContainer(box, ENUMERATE_ROOT_ONLY + ENUMERATE_IGNORE_LOCKED);
	var failed_before := job.failed;
	foreach item in contents
		item.movable := 1;
		STH_PackItem(job, item);
	endforeach
	return job.failed - failed_before;
endfunction

function STH_PackItem(byref job, item)
	// Too much for one package: what's inside first, then the container itself.
	if (item.IsA(POLCLASS_CONTAINER))
		if (CInt(item.item_count) > STH_PACK_MAX_ITEMS || CInt(item.weight) > STH_PACK_MAX_WEIGHT)
			if (STH_PackContents(job, item))
				job.failed := job.failed + 1;
				return;
			endif
		endif
	elseif (item.amount > 1)
		// A stack too heavy for one package is split over several.
		while (CInt(item.weight) > STH_PACK_MAX_WEIGHT)
			var share := CInt(item.amount * (STH_PACK_MAX_WEIGHT - 1000) / CInt(item.weight));
			if (share < 1 || share >= item.amount)
				break;
			endif
			var split_bag := STH_PackWithRoom(job, 1, STH_PACK_MAX_WEIGHT - 1000);
			if (!split_bag)
				break;
			endif
			if (!item.SplitStackInto(split_bag, share))
				break;
			endif
		endwhile
	endif

	// item_count counts the item itself too.
	var bag := STH_PackWithRoom(job, CInt(item.item_count), CInt(item.weight));
	if (bag)
		if (MoveItemToContainer(item, bag))
			job.items := job.items + 1;
			return;
		endif
	endif
	job.failed := job.failed + 1;
endfunction

function STH_PackNew(byref job, objtype)
	var bag := STH_PackWithRoom(job, 1, 100);
	if (bag)
		var item := CreateItemInContainer(bag, objtype, 1);
		if (item)
			job.items := job.items + 1;
			return item;
		endif
	endif
	job.failed := job.failed + 1;
	return 0;
endfunction

// The bag being filled, or a new package when this wouldn't fit any more.
function STH_PackWithRoom(byref job, more_items, more_weight)
	var bag := job.bag;
	if (bag)
		var held := CInt(bag.item_count) - 1;
		if (held + more_items <= STH_PACK_MAX_ITEMS && CInt(bag.weight) + more_weight <= STH_PACK_MAX_WEIGHT)
			return bag;
		endif
		if (held == 0)
			return bag; // a single thing over the limit still goes somewhere
		endif
	endif

	var sign := job.sign;
	var escrow_root := Escrow_CreatePackage(job.owner, job.ownerserial, job.label, sign.serial, ESCROW_KIND_HOUSE);
	if (!escrow_root)
		return 0;
	endif
	bag := CreateItemInContainer(escrow_root, UOBJ_BACKPACK, 1);
	if (!bag)
		Escrow_DropPackage(escrow_root, job.owner);
		return 0;
	endif
	bag.name := "House goods from " + job.label;
	job.bag := bag;
	job.packages := job.packages + 1;
	return bag;
endfunction

///////////////////
// Back on the market
///////////////////

// New lock, every door open, no owner, the size and price it was set up with.
function STH_ResetForSale(sign)
	// The old keys first, while the sign still knows which lock they fit.
	var owner := STH_FindOwner(sign);
	var lock_ids := {};
	var old_lock := GetObjProperty(sign, "LockID");
	if (old_lock)
		lock_ids.append(old_lock);
	endif
	var new_lock := AllocateLockId();
	var door_lists := array{"exteriordoors", "components"};
	foreach list_name in door_lists
		var door_serials := GetObjProperty(sign, list_name);
		if (door_serials)
			foreach door_serial in door_serials
				var door := SystemFindObjectBySerial(CInt(door_serial));
				if (door)
					var door_lock := GetObjProperty(door, "LockID");
					if (door_lock && door_lock != new_lock && !(door_lock in lock_ids))
						lock_ids.append(door_lock);
					endif
					SetObjProperty(door, "LockID", new_lock);
					door.locked := 0; // buyers may look inside
				endif
			endforeach
		endif
	endforeach
	SetObjProperty(sign, "LockID", new_lock);
	if (owner)
		KP_DestroyOwnedKeysForLockIDs(owner, CP_BANK_AREA, lock_ids);
	endif

	STH_RemoveTransferDeed(sign);

	var former_acct := GetObjProperty(sign, "owneracct");
	if (former_acct)
		UnregisterAccountHouseSign(sign, former_acct);
	endif
	SetObjProperty(sign, "lastownername", GetObjProperty(sign, "ownername"));
	SetObjProperty(sign, "lastownerserial", GetObjProperty(sign, "ownerserial"));

	// 2026-12-24: the picture an owner chose goes with the owner
	var first_picture := CInt(GetObjProperty(sign, "FirstPicture"));
	if (first_picture)
		sign.graphic := first_picture;
		EraseObjProperty(sign, "FirstPicture");
	endif

	SetObjProperty(sign, "NewHouse", 1);
	var gone := array{
		"owneracct", "ownerserial", "ownername", "signname", "friendlist", "coowners", "banlist",
		"perm_lockdown", "perm_secure", "perm_eject", "perm_ban", "perm_teleporter",
		"perm_secview", "perm_secadd", "perm_secremove", "perm_recall", "perm_gateto", "perm_gatefrom",
		"numhteles", "numomegacache", "maxnumomegacache", "barrelserial", "Vendors", "Emptying",
		"EmptyingSince", "EmptyPackages", "#EmptyingBy", "nodecay"
	};
	foreach prop_name in gone
		EraseObjProperty(sign, prop_name);
	endforeach

	if (GetObjProperty(sign, "BaseFootage"))
		SetObjProperty(sign, "footage", GetObjProperty(sign, "BaseFootage"));
		SetObjProperty(sign, "MaxLockdowns", CInt(GetObjProperty(sign, "BaseMaxLockdowns")));
		SetObjProperty(sign, "MaxSecures", CInt(GetObjProperty(sign, "BaseMaxSecures")));
		SetObjProperty(sign, "Price", CInt(GetObjProperty(sign, "BasePrice")));
	endif
	SetObjProperty(sign, "RemainingLockdowns", CInt(GetObjProperty(sign, "MaxLockdowns")));
	SetObjProperty(sign, "RemainingSecures", CInt(GetObjProperty(sign, "MaxSecures")));
	sign.RefreshHouse();
	STH_UpdateSignName(sign);
endfunction

// For a house that stops being one: its doors become ordinary open doors again.
function STH_FreeDoors(sign)
	var door_lists := array{"exteriordoors", "components"};
	foreach list_name in door_lists
		var door_serials := GetObjProperty(sign, list_name);
		if (door_serials)
			foreach door_serial in door_serials
				var door := SystemFindObjectBySerial(CInt(door_serial));
				if (door)
					EraseObjProperty(door, "LockID");
					EraseObjProperty(door, "signserial");
					door.locked := 0;
				endif
			endforeach
		endif
	endforeach
endfunction

// Static houses used to come with a transfer deed in the bank. It is worthless now.
function STH_RemoveTransferDeed(sign)
	var deed := SystemFindObjectBySerial(CInt(GetObjProperty(sign, "builtdeed")));
	if (deed)
		if (deed.objtype == STH_TRANSFER_DEED)
			DestroyItem(deed);
		endif
	endif
	EraseObjProperty(sign, "builtdeed");
endfunction

// Empties the house, puts it up for sale and lets the owner know. "why" starts the
// message, e.g. "You gave up your house". Returns what STH_EmptyHouse does.
// 2026-12-15 (review): one script at a time, and the house stays closed ("Emptying") while something in it can't be
// packed: the doors used to open with those things lying loose. sign/control.src tries again every two minutes, for
// half an hour at most. last_try 1: the sign is being destroyed, so there is no later.
function STH_ReturnToMarket(sign, why, last_try := 0)
	var my_pid := GetPid();
	set_critical(1);
	var worker := GetObjProperty(sign, "#EmptyingBy");
	if (worker)
		if (CInt(worker[1]) && CInt(worker[1]) != my_pid)
			var worker_proc := GetProcess(CInt(worker[1]));
			if (worker_proc)
				if (worker_proc.name == worker[2])
					set_critical(0);
					return struct{"packages" := 0, "items" := 0, "failed" := 0, "busy" := 1};
				endif
			endif
		endif
	endif
	SetObjProperty(sign, "#EmptyingBy", array{my_pid, GetProcess(my_pid).name});
	SetObjProperty(sign, "Emptying", why);
	if (!GetObjProperty(sign, "EmptyingSince"))
		SetObjProperty(sign, "EmptyingSince", ReadGameClock());
	endif
	set_critical(0);

	HouseSign_CloseOthers(sign, 0, "This house is being emptied, so its sign was closed.");

	// Vendors pay out by themselves; give them a moment to leave.
	if (CloseVendorsInHouse(sign))
		Sleep(5);
	endif

	var result := STH_EmptyHouse(sign);
	result.+busy := 0;
	var package_count := CInt(GetObjProperty(sign, "EmptyPackages")) + result.packages;
	if (result.failed && !last_try)
		if (ReadGameClock() - CInt(GetObjProperty(sign, "EmptyingSince")) < STH_EMPTY_SECONDS)
			SetObjProperty(sign, "EmptyPackages", package_count);
			EraseObjProperty(sign, "#EmptyingBy");
			return result;
		endif
	endif

	var where := GetObjProperty(sign, "signname");
	if (!where)
		where := "A house";
	endif
	var notice := CStr(why) + " (" + CStr(where) + " at " + sign.x + ", " + sign.y + ").";
	if (package_count)
		notice := notice + " Everything inside is in escrow, in " + package_count + " package(s). Use .escrow to collect it within one year.";
	endif
	STH_NotifyOwner(sign, notice);
	STH_ResetForSale(sign);
	return result;
endfunction

// Told now when the owner is online, otherwise at the next login of any character on
// the account (logon.src).
function STH_NotifyOwner(sign, notice)
	var owner := SystemFindObjectBySerial(CInt(GetObjProperty(sign, "ownerserial")));
	if (owner)
		SendSysMessage(owner, notice, color := 66);
		return;
	endif
	var acct := STH_FindOwnerAccount(sign);
	if (acct)
		var waiting := acct.GetProp("StaticHouseNotices");
		if (!waiting)
			waiting := {};
		endif
		waiting.append(notice);
		acct.SetProp("StaticHouseNotices", waiting);
	endif
endfunction
