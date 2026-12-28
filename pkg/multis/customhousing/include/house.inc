//include "include/wodinc";
//include ":customhousing:housefriends";
use uo;
use os;
use guilds;

include "include/objtype";
include ":house:multihouse_settings";
include ":house:transferconsent";
include ":house:signtooltip";	// 2026-12-27
include "include/omegacache_utils";
include "include/housevendors";
include "include/furnituredeed";
include "include/housesigngump";
include "include/housecurve";
include ":guilds:include/guildconstants";
include ":guilds:items/guildstone/companions";
include ":houseExtras:settings";
include ":statichousing:include/staticHousing";
// 2026-09-22: the key package (AllocateLockID, "LockID") and the bank box
// lookup, for MigrateCustomHouseLockIds/ReKeyCustomHouseDoors below.
include ":keys:key";
include ":containers:storageAreas";
include ":customhousing:housedeed";

Const HOUSE_LOCKDOWN_ITEM	:= 1;
Const HOUSE_RELEASE_ITEM		:= 2;
Const HOUSE_SECURE_CONTAINER	:= 3;
Const HOUSE_RELEASE_CONTAINER	:= 4;
Const HOUSE_RAISE_ITEM		:= 5;
Const HOUSE_LOWER_ITEM		:= 6;
Const HOUSE_DISPLAY_ITEM		:= 7;

// 2026-08-10: the old per-house-value account cap (HOUSE_VALUE_LIMIT=6,
// GetAccountHouseValue/HouseValueUnderLimit) was replaced by the unified,
// plain house-count cap shared across house/staticHousing/customhousing
// (:house:multihouse_settings -- GetAccountHouseCount/IsAccountUnderHouseCap/
// RegisterAccountHouseSign/UnregisterAccountHouseSign, MaxHousesPerAccount
// setting). It reuses the exact same "#housing_of_<acctname>" tracking
// property this package already wrote, just counting entries instead of
// summing per-house "housevalue" scores, so existing registrations carried
// over without a data migration.
//
// RecordHouseSignOwner (formerly here) is superseded by
// RegisterAccountHouseSign(); customeHouseDeed.src registers new houses
// synchronously at purchase time (no race with the sign's ControlScript),
// and signcontrol.src's SignListener registers pre-existing signs the first
// time they load under the new system.

// Returns the house serial linked to a custom house sign. Reads "houseserial"
// -- the same property name :house: housing uses for its own signs, and the
// one FindOmegaCacheHouseSign() (omegacache.inc) and :house:utility's
// GetHouseSignFromObject() already check -- falling back to the legacy
// "house_serial" property (customhousing's original, differently-named
// convention) for signs placed before this package started writing
// "houseserial" too. The fallback self-heals: the first time it's hit for a
// given sign, it backfills "houseserial" so every later read goes through
// the fast path and legacy "house_serial" reads/writes can eventually be
// dropped entirely once no un-migrated signs remain.
function ResolveCustomHouseSerial (sign)
	if (!sign)
		return 0;
	endif

	var hserial := GetObjProperty (sign, "houseserial");
	if (hserial)
		return CInt (hserial);
	endif

	var legacy := GetObjProperty (sign, "house_serial");
	if (legacy)
		SetObjProperty (sign, "houseserial", CInt (legacy));
		return CInt (legacy);
	endif

	return 0;
endfunction

///////////////////
//  2026-08-10: flat registry of every custom house sign, independent of the
//  per-account cap registry above (#housing_of_<acct>). Enumerating "every
//  account" to sweep for decayed houses isn't cheap/reliable, so this keeps
//  one simple global list instead. Used by decaywatcher.src.
///////////////////

function RegisterCustomHouseSign (sign)
	if (!sign)
		return;
	endif
	var existing := GetGlobalProperty ("#customhouse_all_signs");
	if (!existing)
		existing := array {};
	endif
	if (! (sign.serial in existing))
		existing.append (sign.serial);
		SetGlobalProperty ("#customhouse_all_signs", existing);
	endif
endfunction

function UnregisterCustomHouseSign (sign)
	if (!sign)
		return;
	endif
	var existing := GetGlobalProperty ("#customhouse_all_signs");
	if (!existing)
		return;
	endif
	var idx := sign.serial in existing;
	if (idx)
		existing.erase (idx);
		SetGlobalProperty ("#customhouse_all_signs", existing);
	endif
endfunction




///////////////////
//  2026-12-14: the sign's name is the house name plus its state, in the same
//  words as the classic signs ("My House, [this house is like new]"). Called at
//  load, on a rename and by decaywatcher.src.
///////////////////

function UpdateCustomHouseSignName (sign)
	var newname := GetObjProperty (sign, "signname");
	if (!newname)
		newname := GetObjProperty (sign, "housename");
	endif
	if (!newname)
		newname := "a house";
	endif

	var left := CInt (GetObjProperty (sign, "decay")) - ReadGameClock();
	var house_state := "in danger of collapsing";
	if (left > 861000)
		house_state := "like new";
	elseif (left > 604800)
		house_state := "slightly worn";
	elseif (left > 259200)
		house_state := "fairly worn";
	elseif (left > 86400)
		house_state := "greatly worn";
	endif

	var fullname := newname + ", [this house is " + house_state + "]";
	if (sign.name != fullname)
		sign.name := fullname;
	endif
endfunction




///////////////////
//  2026-08-10: decay-timeout teardown for an abandoned custom house, called
//  by decaywatcher.src. Modeled directly on house's own timeout-demolish
//  (pkg/multis/house/multiSign/control.src, function demolish) -- terminal/
//  abandoned, so no deed refund, and Omega Cache containers are force-
//  cleared regardless of contents (unlike the player-triggered manual
//  redeed in sign.src, which blocks on non-empty cache instead).
///////////////////

function DemolishAbandonedCustomHouse (sign)
	if (!sign)
		return;
	endif
	var house := SystemFindObjectBySerial (ResolveCustomHouseSerial (sign));
	if (!house)
		UnregisterCustomHouseSign (sign);
		DestroyItem (sign);
		return;
	endif

	// 2026-12-14: the engine refuses to remove a house while it is being
	// customized; wait for the next sweep instead of losing only the sign.
	if (house.house_editing)
		return;
	endif

	// 2026-12-14: vendors close properly and pay the owner out; they used to be
	// left standing where the house was.
	CloseVendorList (house.mobiles);

	// Looked up here (rather than where it used to be read, further below)
	// so DemolishTeleporter() below has a "who" to message -- it's fine if
	// this comes back 0 for an abandoned house with no owner online/found.
	var owner := SystemFindObjectBySerial (CInt (GetObjProperty (sign, "ownerserial")), SYSFIND_SEARCH_OFFLINE_MOBILES);

	var homeinfo := CustomHouse_HomeInfo (sign);	// 2026-12-21: rebuilt when missing, so its caches are swept too
	if (homeinfo)
		foreach thing in ListObjectsInBox (homeinfo[2], homeinfo[3], -128, homeinfo[4], homeinfo[5], 127, sign.realm)
			if (thing.objtype == OMEGACACHE_OBJTYPE)
				EraseObjProperty (thing, "houseserial");
				DestroyItem (thing);
			elseif (thing.objtype == GUILDSTONE_OBJTYPE)
				// The guildstone (and any statue-set companion pieces) can
				// only ever sit inside the guild's own house, so it can't
				// survive the house decaying away -- this path previously
				// didn't sweep for one at all, leaving it orphaned in place
				// once DestroyMulti ran below.
				DestroyGuildstoneCompanions (thing);
				foreach guild in ListGuilds ()
					if (guild.getprop (GUILD_STONE) == thing.serial)
						guild.eraseprop (GUILD_STONE);
						break;
					endif
				endforeach
				DestroyItem (thing);
			elseif (thing.objtype == 0x15000)
				// House teleporter -- mirrors :house:'s manual redeed sweep
				// (multiSign/use.src). Previously left standing (and its
				// paired partner elsewhere left dangling with a stale
				// signserial/numhteles count) once DestroyMulti ran below.
				DemolishTeleporter (thing, owner);
			endif
		endforeach
	endif

	var demolished_acct := GetObjProperty (sign, "owneracct");
	if (!demolished_acct)
		demolished_acct := GetObjProperty (sign, "account");
	endif
	if (demolished_acct)
		UnregisterAccountHouseSign (sign, demolished_acct);
	endif
	UnregisterCustomHouseSign (sign);
	CustomHouse_DestroyDeed (sign); // 2026-12-24
	var sign_serial := sign.serial; // 2026-12-17: for the log line; the sign is one of the parts removed below

	if (owner)
		ReleaseAll (owner, sign, 0);
	endif

	var addons := GetObjProperty (house, "components");
	if (addons.size())
		foreach item in addons
			DestroyItem (SystemFindObjectBySerial (item));
		endforeach
	endif

	// 2026-08-21: a bare DestroyMulti(house) here could silently leave the
	// house base standing (structure not removed, or removed server-side but
	// not refreshed client-side) even though the sign and every component
	// above were already destroyed -- same bug reported and fixed for the
	// player-triggered redeed path (sign.src), and originally fixed in
	// :house:'s own redeed (multiSign/use.src). Capture coords/serial first
	// (house may become invalid after), verify the destroy actually took,
	// retry once, and force a client revision refresh so no stale multi
	// shell lingers for anyone still standing nearby when decay hits.
	var house_objtype := house.objtype;
	var house_serial := house.serial;
	var hx := house.x;
	var hy := house.y;
	var hz := house.z;
	var hrealm := house.realm;
	var destroy_result := DestroyMulti (house);
	var destroy_failed := 0;
	var destroy_err := "";
	if (!destroy_result)
		destroy_failed := 1;
		destroy_err := "DestroyMulti returned false";
	elseif (destroy_result.errortext)
		destroy_failed := 1;
		destroy_err := destroy_result.errortext;
	endif

	var still_exists := SystemFindObjectBySerial (CInt (house_serial));
	if (still_exists)
		var destroy_retry := DestroyMulti (still_exists);
		if ((!destroy_retry) or destroy_retry.errortext or SystemFindObjectBySerial (CInt (house_serial)))
			destroy_failed := 1;
			if (destroy_retry and destroy_retry.errortext)
				destroy_err := destroy_retry.errortext;
			elseif (destroy_err == "")
				destroy_err := "multi serial still exists after retry";
			endif
		endif
	endif

	if (destroy_failed)
		Print ("Custom house decay-demolish failed to remove multi for serial " + CStr (house_serial) + " (objtype " + Hex (house_objtype) + "): " + destroy_err);
	endif

	foreach viewer in ListMobilesNearLocation (hx, hy, hz, 24, hrealm)
		if (viewer and viewer.connected)
			IncRevision (viewer);
			MoveObjectToLocation (viewer, viewer.x, viewer.y, viewer.z, viewer.realm, MOVEOBJECT_FORCELOCATION);
		endif
	endforeach

	// Cache containers above were force-cleared regardless of contents, so
	// nothing further can be recovered from this DataFile either way --
	// drop it instead of leaving an orphaned entry for a house that no
	// longer exists.
	DeleteOmegaCacheStore (house_serial);

	Print ("Custom house demolished due to decay: sign=" + sign_serial + " house=" + house_serial);
endfunction




///////////////////
//  2026-08-10: customhousing originally tracked ownership only as an
//  account-name string ("account"), with its own dictionary-based friend
//  system (housefriends). The shared :house: sign core (co-owners, bans,
//  per-friend permissions, IsOwner/IsFullHouseManager, the account house
//  cap's self-healing count) is serial-based ("ownerserial"/"owneracct"),
//  matching house/staticHousing.
//
//  Existing custom houses only have "account" set, with no character serial
//  recorded anywhere to promote from -- an account can have multiple
//  characters, so there's no safe way to guess which one is "the owner" from
//  data alone. Instead, this runs on every sign interaction: once the
//  character whose account matches the legacy "account" property actually
//  opens their house sign, THEY are recorded as the serial-based owner from
//  then on. Houses whose owner never logs back in stay on the legacy
//  "account" check (still honored everywhere below) until they do.
///////////////////

function MigrateCustomHouseSignOwnership (sign, character)
	if (GetObjProperty (sign, "ownerserial"))
		return;
	endif

	var legacy_account := Lower (GetObjProperty (sign, "account"));
	if (!legacy_account or Lower (character.acctname) != legacy_account)
		return;
	endif

	SetObjProperty (sign, "ownerserial", character.serial);
	SetObjProperty (sign, "owneracct", character.acctname);
	RegisterAccountHouseSign (sign, character.acctname);
endfunction




///////////////////
//  2026-09-22: every door the multi knows about gets the house's current
//  LockID (the key package's property). Used by "Change the locks", the
//  CloseCustomHouse hook (which has its own copy of the loop, it includes
//  nothing) and the one-time migration below.
///////////////////

function ReKeyCustomHouseDoors (sign, lockid)
	var house := SystemFindObjectBySerial (ResolveCustomHouseSerial (sign));
	if (!house)
		return 0;
	endif
	var count := 0;
	foreach item in (house.components)
		if (item.isa (POLCLASS_DOOR))
			item.locked := 1;
			SetObjProperty (item, "LockID", lockid);
			EraseObjProperty (item, "lockid");
			count := count + 1;
		endif
	endforeach
	return count;
endfunction




///////////////////
//  2026-09-22: custom housing used to tag its keys, sign and doors with a
//  private lowercase "lockid". The key package (pkg/items/keys) reads and
//  writes "LockID", and property names are case-sensitive, so
//  KeyMatchesLock() never saw a lock id on a custom house key: nobody but
//  staff could open a custom house door. On top of that the CloseCustomHouse
//  hook re-locked every door with the lock id of a 0x0BD0/0x0BD2 sign that a
//  custom house never has (0). Runs on every sign interaction, does nothing
//  once a sign carries "LockID": copies the old value over, re-keys the doors
//  to it, and converts the keys this character has in backpack and bank.
///////////////////

function MigrateCustomHouseLockIds (sign, character)
	if (GetObjProperty (sign, "LockID"))
		return;
	endif
	// 2026-12-21 (review): only when the owner clicks. Anyone else clicking first (a co-owner or staff too)
	// re-keyed the doors and left the owner's own keys on the old lock number for good.
	if (!sign.IsOwner (character))
		return;
	endif

	var oldlock := GetObjProperty (sign, "lockid");
	if (!oldlock)
		// Pre-LockID sign with no old value either: give it a real one.
		oldlock := AllocateLockID ();
	endif

	SetObjProperty (sign, "LockID", oldlock);
	EraseObjProperty (sign, "lockid");
	ReKeyCustomHouseDoors (sign, oldlock);

	var bankbox := CP_GetStorageContainerForMobile (character, CP_DEFAULT_AREA);
	foreach thing in EnumerateItemsInContainer (character.backpack)
		if (GetObjProperty (thing, "lockid") == oldlock)
			SetObjProperty (thing, "LockID", oldlock);
			EraseObjProperty (thing, "lockid");
		endif
	endforeach
	if (bankbox)
		foreach thing in EnumerateItemsInContainer (bankbox)
			if (GetObjProperty (thing, "lockid") == oldlock)
				SetObjProperty (thing, "LockID", oldlock);
				EraseObjProperty (thing, "lockid");
			endif
		endforeach
	endif
endfunction




///////////////////
//  gets a default house price, based on its size
///////////////////

function GetDefaultHousePrice (housevalue)
	case (housevalue)
		2:
			return 90000;
		3:
			return 150000;
		4:
			return 400000;
		5:
			return 800000;
		default:
			return 40000;
	endcase
endfunction




///////////////////
//  determines the deed objtype that corresponds to a given house type
///////////////////

function GetDeedType (house)
	var deed := 0;
	case (house.objtype)
		69732:	deed := 0x16019;
		69734:	deed := 0x1601A;
		69738:	deed := 0x1601B;
		69740:	deed := 0x1601C;
		69742:	deed := 0x1601D;
		69748:	deed := 0x16020;
		69750:	deed := 0x16021;
		69752:	deed := 0x16022;
		69754:	deed := 0x16023;
		69756:	deed := 0x16024;
		69758:	deed := 0x16025;
		69772:	deed := 0x16026;
		69792:	deed := 0x16227;
		69794:	deed := 0x16228;
		69784:	deed := 0x16229;
		69788:	deed := 0x1622A;
		69786:	deed := 0x1622B;
		69790:	deed := 0x1622C;
		69782:	deed := 0x1622D;
		69773:	deed := 0x1622E;
		69736:	deed := 0x1622F;
	endcase
	if (house.objtype >= 0x113ec and house.objtype <= 0x1140a)
		deed := 0x16231;
	elseif (house.objtype >= 0x11410 and house.objtype <= 0x11416)
		deed := 0x16231;
	elseif (house.objtype >= 0x1141c and house.objtype <= 0x11422)
		deed := 0x16231;
	elseif (house.objtype >= 0x11428 and house.objtype <= 0x1142e)
		deed := 0x16231;
	elseif (house.objtype >= 0x11435 and house.objtype <= 0x1143a)
		deed := 0x16231;
	elseif (house.objtype >= 0x1140b and house.objtype <= 0x1147d)
		deed := 0x16230;
	endif
	return deed;

endfunction




///////////////////
//  Determines the maximum number of lockdowns permitted in a house
///////////////////

function GetMaxLockdowns (sign)
	return HouseCurve_Lockdowns (GetCustomHouseTiles (sign));
endfunction

// 2026-12-22: limits and price follow the plot, with every floor counted full, like the classic and static houses
// (scripts/include/housecurve.inc). It was 1,500 lockdowns and 20 secures for any two-story plot, 2,250 and 30 for
// any three-story one. The north and west edges hold walls only, so one floor is a tile less each way.
function CustomHouseFloorTiles (width, height)
	var floors := 2;
	if (width > 13 or height > 13)
		floors := 3;
	endif
	return (width - 1) * (height - 1) * floors;
endfunction

function GetCustomHouseTiles (sign)
	var house := SystemFindObjectBySerial (ResolveCustomHouseSerial (sign));
	if (!house)
		return 0;
	endif
	var dims := GetMultiDimensions (house.multiid);
	return CustomHouseFloorTiles (1+dims.xmax-dims.xmin, 1+dims.ymax-dims.ymin);
endfunction




///////////////////
//  returns the number of items locked down in the house
///////////////////

function GetLockdowns (sign)
	var itemlist := dictionary;
	foreach item in ListObjectsInBox (sign.x-32, sign.y-32, -128, sign.x+32, sign.y+32, +127, sign.realm)
		if (!item.movable)
			if ( GetObjProperty( item, "lockeddown" ) == sign.serial )
				if (!itemlist.exists(item) )
					itemlist[item] := item;
				endif
			endif
			if ( GetObjProperty( item, "gmlockeddown" ) == sign.serial )
				if (!itemlist.exists(item) )
					itemlist[item] := item;
				endif
			endif
		endif
	endforeach

	Setobjproperty (sign, "lockdowns", itemlist.size() );
	return itemlist.size();
endfunction




///////////////////
//  determines the maximum allowed number of secures for the house
///////////////////

function GetMaxSecures( sign )
	return HouseCurve_Secures (GetCustomHouseTiles (sign));
endfunction
  

///////////////////
//  counts the number of secured items in the house
///////////////////

function GetSecures (sign)
	var itemlist := dictionary;
	foreach item in ListObjectsInBox (sign.x-32, sign.y-32, -128, sign.x+32, sign.y+32, +127, sign.realm)
		if (!item.movable)
			if ( GetObjProperty (item, "secured") == sign.serial )
				if (!itemlist.exists(item) )
					itemlist[item] := item;
				endif
			endif
		endif
	endforeach

	Setobjproperty (sign, "secures", itemlist.size() );
	return itemlist.size();
endfunction




// 2026-08-10: the old "lastvisit"-based RefreshHouse(sign)/LongTermRefresh()
// here tracked decay separately from the actual "decay" cprop the sign's
// ControlScript checks (signcontrol.src) -- customhousing's decay/abandon
// system was fully disabled at the time (its check loop was commented out),
// so this mismatch didn't matter. Decay is real again now, wired through
// the shared :house: sign core (sign.RefreshHouse(), used above and by
// handle_speech()), so both call sites were repointed there instead of this
// now-dead pair.

///////////////////
//  refreshes the house for a longer period of time
///////////////////

function LongTermRefresh (sign, owner)
	sign.RefreshHouse();
	SendSysMessage (owner, "Your house has been refreshed.");
endfunction




///////////////////
//  releases all locked down and secured items in the house.  Used when the house is destroyed
///////////////////

// 2026-08-13: was routing each item through run_script_to_completion(
// ":housing:lockunlock", parms) -- there is no ":housing:" package anywhere
// in this repo (only house/customhousing/statichousing), so that call
// always failed to resolve and no item was ever actually released before
// the caller destroys the house/multi right after this returns. Rewritten
// to release items inline instead, mirroring how :house:'s own demolish()
// (multiSign/use.src) does it: just clear the marking CProp and restore
// movable/usescript directly, no external script involved.
// deeds_to: who gets the deeds of what was placed from one; 0 = they stay on the spot (the house decayed)
function ReleaseAll (owner, sign, deeds_to)
	var homeinfo := CustomHouse_HomeInfo (sign);	// 2026-12-21: rebuilt when missing; crashed the demolish halfway before
	if (!homeinfo)
		return;
	endif
	var deeds_back := 0;
	// One tile wider on each side: the house area used to be that wide, so items
	// locked down just outside the walls before 2026-12-14 are released too.
	foreach item in ListObjectsInBox (homeinfo[2]-1, homeinfo[3]-1, -128, homeinfo[4]+1, homeinfo[5]+1, +127, sign.realm)
		// 2026-12-23: what was placed from a deed becomes that deed again. It used to come loose, for anybody to take and redeed.
		if (item and FurnitureIsDeeded (item, sign))
			if (FurnitureDemolish (item, deeds_to))
				deeds_back := deeds_back + 1;
				continue;
			endif
		endif
		if (!item.movable and item.isa (POLCLASS_ITEM))
			if (!IsGMLockedDownItem (owner, item))
				if (GetObjProperty (item, "displaycontainer") == sign.serial)
					item.movable := 1;
					item.decayat := ReadGameClock() + 1;
					EraseObjProperty (item, "displaycontainer");
					EraseObjProperty (item, "lockeddown");
				elseif (GetObjProperty (item, "secured") == sign.serial)
					item.movable := 1;
					item.decayat := ReadGameClock() + 1;
					var oldscript := GetObjProperty (item, "oldscript");
					if (oldscript == error)
						oldscript := "";
					endif
					item.usescript := oldscript;
					EraseObjProperty (item, "secured");
					EraseObjProperty (item, "oldscript");
					EraseObjProperty (item, "houseserial");
				elseif (IsLockedToCustomSign (sign, item))
					item.movable := 1;
					item.decayat := ReadGameClock() + 1;
					EraseObjProperty (item, "lockeddown");
				endif
			endif
		endif
	endforeach

	if (deeds_to and deeds_back)
		SendSysMessage (deeds_to, "Your deeded decorations are deeds again, in your backpack or at your feet.", color := 66);
	endif

	EraseObjProperty (sign, "lockdowns");
	EraseObjProperty (sign, "secures" );
endfunction




///////////////////
//  releases a locked down or secured item
///////////////////

function ReleaseLockedDownItem (owner, item)
	if (GetObjProperty (item, "olditem"))
		if (!ReserveItem (item))
			return;
		endif
		var oldtype := GetObjProperty (item, "olditem");
		var olditem := CreateItemAtLocation (item.x, item.y, item.z, oldtype, 1, item.realm);
		olditem.name := item.name;
		olditem.color := item.color;
		olditem.graphic := item.graphic;
		olditem.movable := 1;
		// 2026-09-22: "LockID" (the key package's property); the old lowercase copy
		// is carried over too in case an old container still has it.
		if (GetObjProperty (item, "LockID"))
			SetObjProperty (olditem, "LockID", GetObjProperty (item, "LockID"));
		elseif (getobjproperty (item, "lockid"))
			SetObjProperty (olditem, "LockID", getobjproperty (item, "lockid"));
		endif
		PrinttextAbovePrivate (olditem, "Released!", owner);
		DestroyItem (item);
	else
		item.movable := 1;
		PrinttextAbovePrivate (item, "Released!", owner );
		ReleaseItem (item);
		if (item.decayat)
			item.decayat := ReadGameClock() + 600;
		endif
	endif
endfunction




///////////////////
//  allows the owner to pick a new owner for the house
///////////////////

function ChangeOwner (who, sign)
	SendSysMessage (who, "Transfer ownership to whom?");
	var newowner := Target (who);
	if (!newowner or !newowner.acctname)
		SendSysMessage (who, "Canceled.");
		return;
	endif

	// 2026-12-21 (review): asked again, the house may have changed hands while the target cursor was open.
	if (!sign.IsOwner (who) and who.cmdlevel < 3)
		SendSysMessage (who, "This is not your house any more.", color := 33);
		return;
	endif

	// 2026-10-09: the cap is skipped when the house already belongs to this account (a transfer to an alt leaves the count unchanged).
	if ((newowner.cmdlevel == 0) and !sign.IsOwner (newowner) and !IsAccountUnderHouseCap (newowner.acctname))
		SendSysMessage (who, "That person already owns the maximum number of houses allowed on their account!");
		return;
	endif

	if (IsActiveGuildHouseMulti (SystemFindObjectBySerial (ResolveCustomHouseSerial (sign))))	// 2026-12-15 (review)
		SendSysMessage (who, "This is a guild house. The guild has to choose another house first.", color := 33);
		return;
	endif

	// 2026-12-15: the new owner has to agree. Limit and guild house are asked again: a minute may have passed.
	if (!NewOwnerAccepts (who, newowner, sign))
		return;
	endif
	if (IsActiveGuildHouseMulti (SystemFindObjectBySerial (ResolveCustomHouseSerial (sign))))
		return;
	endif
	if ((newowner.cmdlevel == 0) and !sign.IsOwner (newowner) and !IsAccountUnderHouseCap (newowner.acctname))
		SendSysMessage (who, "That person already owns the maximum number of houses allowed on their account!");
		return;
	endif

	// 2026-12-24: the deed goes to the new owner's bank first; without it the old owner could take the house back.
	if (!CustomHouse_MoveDeed (sign, SystemFindObjectBySerial (ResolveCustomHouseSerial (sign)), newowner))
		SendSysMessage (who, "The house can't be transferred: its deed doesn't fit in the bank box of the new owner.", color := 33);
		SendSysMessage (newowner, "Make room in your bank box for the deed of the house first.", color := 33);
		return;
	endif

	// 2026-12-15 (review): the account on the sign; it was the one of whoever used the sign, so a transfer by
	// staff left the house counting for its old owner.
	var former_acct := GetObjProperty (sign, "owneracct");
	if (!former_acct)
		former_acct := who.acctname;
	endif
	if (former_acct)
		UnregisterAccountHouseSign (sign, former_acct);
	endif
	EraseObjProperty (sign, "housefriends");
	// 2026-09-22: the shared-core lists survived a transfer, so the old owner's
	// co-owners, friends and bans (and their permissions) carried over to the
	// new owner's house. Cleared like the classic sign does.
	sign.WipeCoOwnerList ();
	sign.WipeFriendList ();
	sign.ClearBanList ();
	SetObjProperty (sign, "account", newowner.acctname);
	SetObjProperty (sign, "owneracct", newowner.acctname);
	SetObjProperty (sign, "ownerserial", newowner.serial);
	RegisterAccountHouseSign (sign, newowner.acctname);

	var homeinfo := GetObjProperty (sign, "homeinfo");
	if (homeinfo)
		homeinfo[1] := newowner.serial;
		SetObjProperty (sign, "homeinfo", homeinfo);
	endif

	// 2026-08-13: previously only set on the multi when homeinfo was absent
	// (the else-branch above) -- when homeinfo was present (the normal
	// case), the house multi's own ownerserial/owneracct were left pointing
	// at the old owner. guilds.inc's IsGuildHouseOwner()/
	// GetOwnedGuildCandidateHouses() read those properties directly off the
	// multi (not resolved via the sign), so a house transferred through
	// here couldn't be selected as a guild house by its new owner. Always
	// mirror both onto the multi now, regardless of homeinfo.
	var house := SystemFindObjectBySerial (ResolveCustomHouseSerial (sign));
	if (house)
		SetObjProperty (house, "ownerserial", newowner.serial);
		SetObjProperty (house, "owneracct", newowner.acctname);
	endif

	SetObjProperty (sign, "lastownername", newowner.name);
	HouseTip_Refresh (sign);	// 2026-12-27
	HouseSign_CloseOthers (sign, who, "This house has a new owner, so its sign was closed.");	// 2026-12-21 (review)

	SendSysMessage (who, "You are no longer the owner of this house!");
	SendSysMessage (newowner, "You are now the owner of this house!");
	SendSysMessage (newowner, "You should change the locks soon.");
endfunction




///////////////////
//  Finds any GM lockeddown items in the house and refunds 1/2 the purchase price to the houseowner
///////////////////

function IsGMLockedDownItem (owner, item)
	if (!GetObjProperty (item, "gmlockeddown"))
		return 0;
	endif
	
	var price := GetObjProperty (item, "price");
	if (!price)
		DestroyItem (item);
		return 1;
	endif
	
	price := CINT (price/2);

	CreateItemInContainer (owner.backpack, UOBJ_GOLD_COIN, price);
	SendSysMessage (owner, "You recieve " + price + " gold back for " + item.desc);
	DestroyItem (item);
	return 1;
endfunction




///////////////////
//  handles speech events that the sign hears
///////////////////

function handle_speech (event, sign)
	sign.RefreshHouse();

	var text := lower( event.text );
	if (text["i wish to lock this down"] or text["i wish to release this"])
		set_critical (1);
		LockdownItem (sign, event.source);
		set_critical (0);
	elseif (text["i wish to secure this"] or text["i wish to unsecure this"])
		set_critical (1);
		SecureItem (sign, event.source);
		set_critical (0);
	elseif (text["i wish to display this"] or text["i wish to remove this from display"])
		set_critical (1);
		DisplayContainer (sign, event.source);
		set_critical (0);
	elseif (text["i wish to raise this"])
		set_critical (1);
		RaiseItem (sign, event.source);
		set_critical (0);
	elseif (text["i wish to lower this"])
		set_critical (1);
		LowerItem (sign, event.source);
		set_critical (0);
	elseif (text["i wish to refresh this house"])
		LongTermRefresh (sign, event.source);
	endif

endfunction




///////////////////
//  allows the character to lock down items
//
//  2026-09-01: previously routed through start_script(":housing:lockunlock",
//  parms) -- same dead-package bug as ReleaseAll had (see its comment above):
//  there is no ":housing:" package anywhere in this repo, so this always
//  failed silently and lockdown/secure/unlock/unsecure never actually worked
//  through the customhousing sign at all. Per direction: this should have
//  been tied into the same House Management flow :house: (pkg/multis/house)
//  already uses, not a standalone speech script. Rewritten inline using the
//  IsInside()/GetLockdowns()/GetMaxLockdowns()/ReleaseLockedDownItem() helpers
//  that already existed in this file but were never wired to anything, plus
//  the shared sign.HasHousePermission() method-script call every :house:-
//  family sign (including this package's, via the shared
//  :house:multiSign/method MethodScript on objtype 0xFFF4) already supports.
//  Raise/Lower/Display were part of the original (and never-working) design
//  but aren't present in :house:'s own current House Management either, so
//  they're left unwired below rather than guessed at.
///////////////////

function LockdownItem (sign, owner)
	if (!sign.HasHousePermission (owner, "lockdown"))
		SendSysMessage (owner, "You do not have lockdown permission.", color := 33);
		return;
	endif

	SendSysMessage (owner, "Target the item you wish to lock down.", color := 88);
	var item := Target (owner, TGTOPT_NOCHECK_LOS);
	if (!item)
		SendSysMessage (owner, "Never mind.", color := 33);
		return;
	endif
	if (!HouseSign_StillAllowed (sign, owner, "lockdown"))	// 2026-12-21 (review)
		return;
	endif

	if (!IsInside (owner, sign, item))
		return;
	endif

	if (!item.movable)
		if (GetObjProperty (item, "lockeddown") == sign.serial)
			SendSysMessage (owner, "That is already locked down.", color := 33);
		elseif (GetObjProperty (item, "secured") == sign.serial)
			SendSysMessage (owner, "That is already secured.", color := 33);
		else
			SendSysMessage (owner, "You cannot lock that down.", color := 33);
		endif
		return;
	endif

	if (GetObjProperty (sign, "RemainingLockdowns") <= 0)
		SendSysMessage (owner, "This house has no more locked down items allowed.", color := 33);
		return;
	endif

	item.movable := 0;
	SetObjProperty (item, "lockeddown", sign.serial);
	SetObjProperty (sign, "RemainingLockdowns", GetObjProperty (sign, "RemainingLockdowns") - 1);
	SendSysMessage (owner, "This item is now locked down.", color := 66);
endfunction




///////////////////
//  2026-12-14: is this item locked down to this sign? The sign's own lockdown
//  writes the sign serial; the furniture deeds write 1 on every piece except the
//  one that uses up the lockdown, plus the sign as "signserial".
///////////////////

function IsLockedToCustomSign (sign, item)
	var lock_mark := GetObjProperty (item, "lockeddown");
	if (!lock_mark or item.movable)
		return 0;
	endif
	if (lock_mark == sign.serial)
		return 1;
	endif
	if (CInt (GetObjProperty (item, "signserial")) == sign.serial)
		return 1;
	endif
	return 0;
endfunction

///////////////////
//  allows the character to release a previously locked-down item
///////////////////

function UnlockItem (sign, owner)
	if (!sign.HasHousePermission (owner, "lockdown"))
		SendSysMessage (owner, "You do not have lockdown permission.", color := 33);
		return;
	endif

	SendSysMessage (owner, "Target the item you wish to release.", color := 88);
	var item := Target (owner, TGTOPT_NOCHECK_LOS);
	if (!item)
		SendSysMessage (owner, "Never mind.", color := 33);
		return;
	endif
	if (!HouseSign_StillAllowed (sign, owner, "lockdown"))	// 2026-12-21 (review)
		return;
	endif

	if (!IsLockedToCustomSign (sign, item))
		SendSysMessage (owner, "That is not locked down to this house.", color := 33);
		return;
	endif

	// 2026-12-14: furniture placed from a deed goes back into its deed, every
	// piece of it, like on the classic and static signs.
	var deed_objtype := CInt (GetObjProperty (item, "DeedObjType"));
	if (deed_objtype)
		// 2026-12-15 (review): one shared function; this copy destroyed what was stored inside and
		// forgot the maker, quality, name and picture.
		if (!FurnitureToDeed (owner, item, 0))
			return;
		endif
		SendSysMessage (owner, "The deed has been placed in your backpack.", color := 66);
	else
		EraseObjProperty (item, "lockeddown");
		ReleaseLockedDownItem (owner, item);
	endif
	var remaining := GetObjProperty (sign, "RemainingLockdowns") + 1;
	if (remaining > GetMaxLockdowns (sign))
		remaining := GetMaxLockdowns (sign);
	endif
	SetObjProperty (sign, "RemainingLockdowns", remaining);
endfunction




///////////////////
// allows the player to secure containers
///////////////////

function SecureItem (sign, owner)
	if (!sign.HasHousePermission (owner, "secure"))
		SendSysMessage (owner, "You do not have secure permission.", color := 33);
		return;
	endif

	SendSysMessage (owner, "Target the container you wish to secure.", color := 88);
	var item := Target (owner, TGTOPT_NOCHECK_LOS);
	if (!item)
		SendSysMessage (owner, "Never mind.", color := 33);
		return;
	endif
	if (!HouseSign_StillAllowed (sign, owner, "secure"))	// 2026-12-21 (review)
		return;
	endif

	if (!IsInside (owner, sign, item))
		return;
	endif

	if (!item.isA (POLCLASS_CONTAINER))
		SendSysMessage (owner, "You can only secure a container.", color := 33);
		return;
	endif

	if (!item.movable)
		if (GetObjProperty (item, "secured") == sign.serial)
			SendSysMessage (owner, "That is already secured.", color := 33);
		elseif (GetObjProperty (item, "lockeddown") == sign.serial)
			SendSysMessage (owner, "That is already locked down.", color := 33);
		else
			SendSysMessage (owner, "You cannot secure that.", color := 33);
		endif
		return;
	endif

	if (GetObjProperty (sign, "RemainingSecures") <= 0)
		SendSysMessage (owner, "This house has no more secure containers allowed.", color := 33);
		return;
	endif

	var house_serial := ResolveCustomHouseSerial (sign);
	SetObjProperty (item, "oldscript", item.script);
	item.usescript := ":house:secureCont";
	SetObjProperty (item, "houseserial", house_serial);
	SetObjProperty (item, "secured", sign.serial);
	item.movable := 0;
	SetObjProperty (sign, "RemainingSecures", GetObjProperty (sign, "RemainingSecures") - 1);
	SendSysMessage (owner, "This container is now secure.", color := 66);
endfunction




///////////////////
//  allows the player to release a previously secured container
///////////////////

function UnsecureItem (sign, owner)
	if (!sign.HasHousePermission (owner, "secure"))
		SendSysMessage (owner, "You do not have secure permission.", color := 33);
		return;
	endif

	SendSysMessage (owner, "Target the secure container you wish to release.", color := 88);
	var item := Target (owner, TGTOPT_NOCHECK_LOS);
	if (!item)
		SendSysMessage (owner, "Never mind.", color := 33);
		return;
	endif
	if (!HouseSign_StillAllowed (sign, owner, "secure"))	// 2026-12-21 (review)
		return;
	endif

	if (GetObjProperty (item, "secured") != sign.serial)
		SendSysMessage (owner, "That is not secured to this house.", color := 33);
		return;
	endif

	var oldscript := GetObjProperty (item, "oldscript");
	if (oldscript == error)
		oldscript := "";
	endif
	item.usescript := oldscript;
	item.movable := 1;
	item.decayat := ReadGameClock() + 600;
	EraseObjProperty (item, "secured");
	EraseObjProperty (item, "oldscript");
	EraseObjProperty (item, "houseserial");
	var remaining := GetObjProperty (sign, "RemainingSecures") + 1;
	if (remaining > GetMaxSecures (sign))
		remaining := GetMaxSecures (sign);
	endif
	SetObjProperty (sign, "RemainingSecures", remaining);
	SendSysMessage (owner, "Released!", color := 66);
endfunction




///////////////////
//  allows the house owner to raise the z position of items in the house
//  -- not currently offered from any UI, matching :house:'s own current
//  House Management scope (see comment above LockdownItem).
///////////////////

function RaiseItem (sign, owner)
	SendSysMessage (owner, "That feature is not currently available.", color := 33);
endfunction




///////////////////
//  allows the house owner to lower the z position of items in the house
//  -- not currently offered from any UI, matching :house:'s own current
//  House Management scope (see comment above LockdownItem).
///////////////////

function LowerItem (sign, owner)
	SendSysMessage (owner, "That feature is not currently available.", color := 33);
endfunction




///////////////////
//  Puts a container on display
//  -- not currently offered from any UI, matching :house:'s own current
//  House Management scope (see comment above LockdownItem).
///////////////////

function DisplayContainer (sign, owner)
	SendSysMessage (owner, "That feature is not currently available.", color := 33);
endfunction



function IsInside (owner, sign, item)
	var homeinfo := CustomHouse_HomeInfo (sign);	// 2026-12-21: rebuilt when missing; compared against an error before
	if (!homeinfo)
		SendSysmessage (owner, "That is not inside your house." );
		return 0;
	endif
	if ( (item.realm == sign.realm) and
	     (item.x >= homeinfo[2] and item.x <= homeinfo[4]) and
	     (item.y >= homeinfo[3] and item.y <= homeinfo[5]) )
		return 1;
	else
		SendSysmessage (owner, "That is not inside your house." );
		return 0;
	endif
endfunction




///////////////////
//  tries to find a house sign near the character that belongs to that character
///////////////////

function FindHouseSign (character)
	// Recognizes both this package's own sign (0xFFF4, bounded via the
	// "homeinfo" cprop below) and real static-housing signs, delegated to
	// :statichousing:'s own FindStaticHouseForLocation/IsLocationWithinStaticHouseSign
	// -- the live implementation for that package's actual sign objtypes and its
	// "footage" cprop. Previously this case-matched a nonexistent 0x17060 "static"
	// sign objtype plus only two of static housing's real sign graphics, checked
	// against this package's "homeinfo" property, which static housing signs never
	// have -- so it could never actually match a static house.
	var staticsign := FindStaticHouseForLocation(character.x, character.y, character.z, character.realm);
	if (staticsign)
		if (staticsign.IsAFriend (character) or character.cmdlevel)
			return staticsign;
		endif
	endif

	foreach item in ListObjectsInBox (character.x-32, character.y-32, -128, character.x+32, character.y+32, +127, character.realm)
		if (item.objtype == 0xFFF4)
			if (item.IsAFriend (character) or character.cmdlevel)
				if (IsInsideTheHouse (character, item) )
					return item;
				endif
			endif
		endif
	endforeach
	return 0;
endfunction




///////////////////
//  determines if the character is within the area the house covers
///////////////////

function IsInsideTheHouse (character, sign)
	var homeinfo := GetObjProperty (sign, "homeinfo");
	if (!homeinfo)
		return;
	endif

	if ( (character.realm == sign.realm) and
		 (character.x >= homeinfo[2] and character.x <= homeinfo[4]) and
	     (character.y >= homeinfo[3] and character.y <= homeinfo[5]) )
		return 1;
	else
		return 0;
	endif
endfunction




///////////////////
//  tries to find a house sign that covers the given location
///////////////////

// Signature gained a `z` param (previously (x, y, realm)) since static-housing
// detection needs it; had zero callers repo-wide as of 2026-09-03 so this was safe.
function FindHouseSignAtLocation (x, y, z, realm)
	var staticsign := FindStaticHouseForLocation(x, y, z, realm);
	if (staticsign)
		return staticsign;
	endif

	foreach item in ListObjectsInBox (x-32, y-32, -128, x+32, y+32, +127, realm)
		if (item.objtype == 0xFFF4)
			if (IsLocationWithinHouseSign (item, x, y, realm))
				return item;
			endif
		endif
	endforeach
	return 0;
endfunction




///////////////////
//  determines if the given sign covers the given X-Y location
///////////////////

function IsLocationWithinHouseSign (sign, x, y, rlm)
	var homeinfo := GetObjProperty (sign, "homeinfo");
	if (!homeinfo)
		return 0;
	endif

	if ( (x >= homeinfo[2] and x <= homeinfo[4]) and
	     (y >= homeinfo[3] and y <= homeinfo[5]) and
	     sign.realm == rlm )
		return 1;
	else
		return 0;
	endif
endfunction



// 2026-12-21: BuildHouseLockdownArea and SyncFootageFromHomeinfo moved here from signcontrol.src, so the sign
// script can rebuild "homeinfo" too (CustomHouse_HomeInfo below).



///////////////////
//  used when the sign is first created to set up the area around the house where items can be locked down
///////////////////

function BuildHouseLockdownArea (sign, house)
	var housetype := house.objtype;
	var homeinfo := array {};
	homeinfo[1] := CInt (GetObjProperty (sign, "ownerserial"));
	case (housetype)
		69732:	//
		69734:	//
		69736:  //
		69738:	//The small houses
		69740:	//
		69742:	//
			homeinfo[2] := sign.x - 6;
			homeinfo[3] := sign.y - 8;
			homeinfo[4] := sign.x + 2;
			homeinfo[5] := sign.y + 1;
		69748:	//large brick house
			homeinfo[2] := sign.x - 11;
			homeinfo[3] := sign.y - 15;
			homeinfo[4] := sign.x + 4;
			homeinfo[5] := sign.y + 1;
		69750:	//Two story houses
		69752:
			homeinfo[2] := sign.x - 9;
			homeinfo[3] := sign.y - 15;
			homeinfo[4] := sign.x + 6;
			homeinfo[5] := sign.y + 1;
		69754:	//tower
			homeinfo[2] := sign.x - 14;
			homeinfo[3] := sign.y - 15;
			homeinfo[4] := sign.x + 9;
			homeinfo[5] := sign.y + 1;
		69756:	//keep
			homeinfo[2] := sign.x - 16;
			homeinfo[3] := sign.y - 23;
			homeinfo[4] := sign.x + 9;
			homeinfo[5] := sign.y + 2;
		69758:	//castle
			homeinfo[2] := sign.x - 20;
			homeinfo[3] := sign.y - 32;
			homeinfo[4] := sign.x + 12;
			homeinfo[5] := sign.y + 1;
		69772:	//large patio house
		69773:	//ranch house
			homeinfo[2] := sign.x - 8;
			homeinfo[3] := sign.y - 15;
			homeinfo[4] := sign.x + 8;
			homeinfo[5] := sign.y + 1;
		69792:	//small stone shop
		69794:	//small marble shop
			homeinfo[2] := sign.x - 7;
			homeinfo[3] := sign.y - 8;
			homeinfo[4] := sign.x + 1;
			homeinfo[5] := sign.y + 1;
		69784:	//small tower
			homeinfo[2] := sign.x - 5;
			homeinfo[3] := sign.y - 8;
			homeinfo[4] := sign.x + 4;
			homeinfo[5] := sign.y + 1;
		69788:	//sandstone patio house
			homeinfo[2] := sign.x - 9;
			homeinfo[3] := sign.y - 10;
			homeinfo[4] := sign.x + 4;
			homeinfo[5] := sign.y + 1;
		69786:	//2 story log cabin
			homeinfo[2] := sign.x - 8;
			homeinfo[3] := sign.y - 14;
			homeinfo[4] := sign.x + 1;
			homeinfo[5] := sign.y + 1;
		69790:	//2 story villa
			homeinfo[2] := sign.x - 7;
			homeinfo[3] := sign.y - 12;
			homeinfo[4] := sign.x + 5;
			homeinfo[5] := sign.y + 1;
		69782:	//marble patio house
			homeinfo[2] := sign.x - 8;
			homeinfo[3] := sign.y - 15;
			homeinfo[4] := sign.x + 8;
			homeinfo[5] := sign.y + 1;
//		0x113ec:	//foundation 7x7
//			homeinfo[2] := sign.x - 1;
//			homeinfo[3] := sign.y - 8;
//			homeinfo[4] := sign.x + 7;
//			homeinfo[5] := sign.y;
//		0x1147b:	//foundation 18x18
//			homeinfo[2] := sign.x - 1;
//			homeinfo[3] := sign.y - 19;
//			homeinfo[4] := sign.x + 18;
//			homeinfo[5] := sign.y;
		default:
			if (housetype >= 0x113ec and housetype <= 0x1147d)
				var multiid := housetype - 0x10000;
				var dims := GetMultiDimensions (multiid);
				// The south side includes the front-steps row (ymax + 1).
				homeinfo[2] := house.x + dims.xmin;
				homeinfo[3] := house.y + dims.ymin;
				homeinfo[4] := house.x + dims.xmax;
				homeinfo[5] := house.y + dims.ymax + 1;
			endif

//			//
//			homeinfo[2] := sign.x - ;
//			homeinfo[3] := sign.y - ;
//			homeinfo[4] := sign.x + ;
//			homeinfo[5] := sign.y + ;

	endcase
	homeinfo[6] := sign.realm;
	SetObjProperty (sign, "homeinfo", homeinfo);
endfunction




///////////////////
//  derives the shared-core "footage" box array (used by the :house:
//  method-script API) from customhousing's own "homeinfo" single box.
///////////////////

function SyncFootageFromHomeinfo (sign)
	var homeinfo := GetObjProperty (sign, "homeinfo");
	if (!homeinfo)
		return;
	endif
	var box := array {homeinfo[2], homeinfo[3], sign.z - 8, homeinfo[4], homeinfo[5], sign.z + 80};
	SetObjProperty (sign, "footage", array {box});
endfunction




///////////////////
//  2026-12-21: a sign's "homeinfo", built from its house when it is missing (a sign whose control script
//  switched itself off before it was linked to its house never had one). Also rebuilds the footage box.
//  Returns 0 when the house can't be found or its area can't be worked out.
///////////////////

function CustomHouse_HomeInfo (sign)
	var homeinfo := GetObjProperty (sign, "homeinfo");
	if (!homeinfo)
		var house := SystemFindObjectBySerial (ResolveCustomHouseSerial (sign));
		if (!house)
			return 0;
		endif
		BuildHouseLockdownArea (sign, house);
		SyncFootageFromHomeinfo (sign);
		homeinfo := GetObjProperty (sign, "homeinfo");
	endif
	if (!homeinfo)
		return 0;
	endif
	if (TypeOf (homeinfo[2]) != "Integer")	// a house type BuildHouseLockdownArea does not know
		return 0;
	endif
	return homeinfo;
endfunction
