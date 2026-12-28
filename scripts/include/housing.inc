use uo;
use os;
use cfgfile;

include "include/findcity";
include ":multicommands:multicommands";
include ":house:multihouse_settings";
include "include/housevendors";

//var settings := SH_GetSettingsCfgElem("settings");
var footage, sign;

Const HOUSE_LOCKDOWN_ITEM		:= 1;
Const HOUSE_RELEASE_ITEM		:= 2;
Const HOUSE_SECURE_CONTAINER	:= 3;
Const HOUSE_RELEASE_CONTAINER	:= 4;
Const HOUSE_RAISE_ITEM			:= 5;
Const HOUSE_LOWER_ITEM			:= 6;
Const HOUSE_DISPLAY_ITEM		:= 7;

function GetHouseSign( who )

	// 2026-09-16: some system-initiated container moves call the canInsert/
	// canRemove hooks with `who` as a bare 0 rather than a real character --
	// confirmed via the engine source (bobjectimp.cpp's default get_member
	// falls back to BError("Object does not support members") for a type
	// with no member-access override, which Integer is one of). Comparisons
	// like `who.cmdlevel >= 2` tolerate that silently, but 09-05-2026's core
	// update made arithmetic on an Error operand (who.x - 32 below) a hard
	// crash instead of the old silent no-op. The 2026-09-13 fix in
	// canInsert.src/canRemove.src (SCRIPTOPT_CAN_ACCESS_OFFLINE_MOBILES)
	// doesn't touch this at all -- that flag only affects module functions
	// that convert a character parameter, not raw member access -- so guard
	// here directly instead.
	if( !who )
		return 0;
	endif

	// Fast path: resolve the sign directly from the multi the player is standing on.
	// This works for any custom house multi (small tower, etc.) regardless of sign objtype.
	if ( who.multi )
		var sserial := GetObjProperty( who.multi, "signserial" );
		if ( sserial )
			var msign := SystemFindObjectBySerial( sserial );
			if ( msign )
				return msign;
			endif
		endif
	endif

	// 2026-12-21 (review): items only, the same 65 x 65 tiles at every height. It listed every player and monster there
	// too and built the list of sign types again for each of them.
	var sign_types := {0xFFF4, 0xBCF, 0xBD1, 0xBD2, 0xBD0, 0x20BD1, 0x20BD2, 0x20BCF, 0x20BD0, 0x260FA};
	foreach sign in ListItemsNearLocation (who.x, who.y, LIST_IGNORE_Z, 32, who.realm)
		if(sign.objtype in sign_types)
			if(GetObjProperty(sign, "footage"))
				if(sign.IsObjectInsideHouse(who))
					return sign;
				endif
			endif
		endif
	endforeach
	return 0;
endfunction

///////////////////
// Tries to find a house sign that covers the given location
// Note: Makes NO check to determine ownership, co-ownership or fiend status
// of the house in question.
// Returns objref to the sign.
///////////////////
function FindHouseForLocation (x, y, z, map)
	foreach item in ListObjectsInBox (x-32, y-32, -128, x+32, y+32, +127, map)
		case (item.objtype)
			0xBD0:
			0xBD2:
			0x20BD1:
			0x20BD2:
			0x20BCF:
			0x20BD0:
			0x260FA:
			0xFFF4: // 2026-12-14: custom houses, so house teleporter kits work there
				if (item.IsObjectInsideHouse(struct{"x" := x, "y" := y, "z" := z, "realm" := item.realm}))
					return item;
				endif
		endcase
	endforeach
	return 0;
endfunction

/////////////////////////////////////////////////////////////////////////////////////////
// checks whether or not the supplied "who" is on any of the house lists as specified.  //
// usage: statuscheck(who, 1) <- will tell you if "who" is a co-owner.                 //
/////////////////////////////////////////////////////////////////////////////////////////
function StatusCheck(byref who, type)

	var nfo := {};
	case(type)
		1: nfo := GetObjProperty(sign, "coowners");
		2: nfo := sign.GetFriendList();
		3: nfo := GetObjProperty(sign, "banlist");
	endcase
	if(who.serial in nfo)
		return 1;
	else
		return 0;
	endif
endfunction

///////////////////
//  releases a locked down or secured item
//  Required for the decorator command.
///////////////////
function ReleaseLockedDownItem(owner, item)
	var oldtype := GetObjProperty (item, "olditem");
	if (oldtype)
		if (!ReserveItem (item))
			return;
		endif
		var olditem := CreateItemAtLocation (item.x, item.y, item.z, oldtype, 1, item.realm);
		olditem.name := item.name;
		olditem.color := item.color;
		olditem.graphic := item.graphic;
		olditem.movable := 1;

		if (GetObjProperty(item, "LockID"))
			SetObjProperty(olditem, "LockID", GetObjProperty (item, "LockID") );
		endif

		PrinttextAbovePrivate (olditem, "(no longer locked down)", owner, 0x3, 0x21);
		DestroyItem (item);
	else
		item.movable := 1;
		EraseObjProperty (item, "houseserial");	// 2026-12-15 (review): it is in nobody's house any more
		PrinttextAbovePrivate (item, "(no longer locked down)", owner, 0x3, 0x21);
		ReleaseItem (item);

		if (item.decayat)
			item.decayat := ReadGameClock() + 600;
		endif
	endif
endfunction

///////////////////////////////////////////////////////
//
// Determines house value based on settings.cfg
//
///////////////////////////////////////////////////////
function DetermineHouseValue(price)

	var settings := SH_GetSettingsCfgElem("settings");

	var divisor := 1;
	var housevalue := 1;                                      // Defaults to 1. Makes it easy if HouseValuesDeterminedBy == "HousesOwned"
	price := CInt(price);
	if(settings.HouseValuesDeterminedBy == "HousesOwned")
		return housevalue;
	elseif(settings.HouseValuesDeterminedBy == "Price")
		divisor := Cint(settings.HouseValueDivisor);
		housevalue := CInt(price / divisor);
		if(housevalue < 1)
			housevalue := 1;
		endif
		return CInt(housevalue);
	endif
endfunction

// This will eventually return the HousePricePerSquare value in regions.cfg but for now it returns settings.DefaultPricePerSquare.
function GetCityPrice(house)

	var settings := SH_GetSettingsCfgElem("settings");

	var town := WhatCityAmIIn(house);
	var squareprice := CInt(GetHousePricePerSquare(town));
	if(!squareprice)
		squareprice := CInt(settings.DefaultPricePerSquare);
	endif
	return 50;

endfunction

function GetHousePricePerSquare(town)
	UnloadConfigFile("regions");
	var  reg_cfg := ReadConfigFile("::regions/regions");               // Reads regions.cfg

	var regions := {};                                    // Array of city names
	//var boundary := "";                                   // String containing the 4 coords defining a resgion.
	//var boundaries := {};                                 // Array with the boundary coords as each element.
	//var yes := 0;
	//var city := "";
	//var isCity := "";
	var region;
	var hpricepersq := 0;

	regions := GetConfigStringKeys( reg_cfg );          // Creates an array of city names
	var settings := SH_GetSettingsCfgElem("settings");

		foreach place in regions
			region := FindConfigElem( reg_cfg, place );
			if(Lower(place) == Lower(town))
				hpricepersq := region[place]."HousePricePerSquare";

				if(!hpricepersq)
					hpricepersq := CInt(settings.DefaultPricePerSquare);
				endif
				break;
			endif
		endforeach
		return CInt(hpricepersq);
endfunction

function GetMarketPrice()

	var settings := SH_GetSettingsCfgElem("settings");

// This will eventually return the current market value of a house based on availability but for now it returns CInt(settings.DefaultPricePerSquare).
//var town := WhatCityAmIIn(home);

	var sqprice := CInt(settings.DefaultPricePerSquare);
return sqprice;

endfunction

// 2026-08-10: GetHouseItems(footage, map) removed -- was an exact duplicate
// of house's shared GetItemsInHouse(sign) (:house:multiSign/method.src).
// The only 3 callers (staticHousing/sign/control.src) now call
// sign.GetItemsInHouse() instead.

function GetHouseComponents()
	var components := GetObjProperty(sign, "components");
	if(components)
		return components;
	else
		return 0;
	endif
endfunction

function IsInHouse(trg)
	var hsign := GetHouseSign(trg);
	if(trg in GetHouseMobiles(hsign))
		return 1;
	else
		return 0;
	endif
endfunction

function GetHouseMobiles(hsign)
	var itemlist := {};
	// var hsign := GetHouseSign(mobile);
	// if(!hsign)
		// return itemlist;
	// endif
	footage := GetObjProperty(hsign, "footage");
	// 2026-12-15: a static house's floors can be a little uneven; the same tolerance as
	// IsObjectInsideHouse (:house:multiSign/method.src).
	var slack := 0;
	if(hsign.IsStaticHouseSign())
		slack := 5;
	endif
	foreach thing in footage
		var holder := ListObjectsInBox(thing[1], thing[2], thing[3] - slack, thing[4], thing[5],thing[6], hsign.realm); // 2026-12-14: realm added (searched the old map, found nobody)
		foreach obj in holder
			if(obj.isa(POLCLASS_MOBILE))
				itemlist.append(obj);
			endif
		endforeach
	endforeach
	return itemlist;
endfunction

// 2026-12-14: closes every player vendor in a house that is being demolished
// (CloseVendorList in housevendors.inc: the owner gets stock and gold).
// Returns how many were told to close.
function CloseVendorsInHouse(hsign)
	return CloseVendorList(GetHouseMobiles(hsign));
endfunction

///////////////////
//  Determines the base (lowest) Z level of the house zone the player is currently in.
//  Mainly useful for deed items but who knows, might be useful in other areas.
///////////////////
function GetHouseZoneBaseZLevel(targ, sign)
	// var homeinfo := GetObjProperty (sign, "homeinfo");
	var fotage := GetObjProperty (sign, "footage");
	if (!fotage)
		return;
	endif

	var zlevel := targ.z;
  	foreach thing in fotage
		if ( (targ.realm == sign.realm) && (targ.x >= thing[1] && targ.x <= thing[4]) && (targ.y >= thing[2] && targ.y <= thing[5]) &&
			(targ.z >= thing[3] && targ.z <= thing[6]) )
			//zlevel := CInt(thing[3]);/
			zlevel := GetStandingHeight( targ.x, targ.y, targ.z, targ.realm ).z;
			break;
		endif
	endforeach
	// 2026-12-21 (review): stood inside the loop, so only the first part of a house was looked at and furniture
	// anywhere else was built at height 0, out of sight.
	return zlevel;

endfunction

// 2026-09-22: house secure containers, for the container insert/remove/use
// hooks (pkg/items/containers/container/*.src). Those hooks used to look for
// a "secured" struct with a ".level" that no housing package writes any more
// (classic and static mark a secure with "secure 1", custom housing with
// "secured" = the sign's serial), so they never refused anything: a secure was
// guarded only at the moment it was opened, and an item could be dragged out
// by anyone in reach who knew its serial, or by a friend whose access was
// removed while the chest was still open.
//
// FindHouseSecureContainer walks up from the container (a bag inside a secure
// chest counts) and returns the secure container, or 0.
function FindHouseSecureContainer( container )
	var cont := container;
	var depth := 0;
	while( cont and depth < 16 )
		if( GetObjProperty( cont, "secure" ) or GetObjProperty( cont, "secured" ) )
			return cont;
		endif
		cont := cont.container;
		depth := depth + 1;
	endwhile
	return 0;
endfunction

// The same rule each package's own secure-open script applies: staff always;
// a static house (per-container "SecuredLevel" letter) by its owner/co-owner/
// friend ladder; a classic or custom house by the sign's secure permissions.
// 2026-12-24: perm_key is "secure_view", "secure_add" or "secure_remove".
// A ban refuses everything. A secure whose house cannot be found refuses
// everyone but staff, as the open scripts do.
function HouseSecureAccessAllowed( mobile, secure_cont, perm_key )
	if( mobile.cmdlevel >= 3 )
		return 1;
	endif

	var hsign := 0;
	var secured_to := GetObjProperty( secure_cont, "secured" );
	if( secured_to )
		hsign := SystemFindObjectBySerial( CInt( secured_to ) );
	endif
	if( !hsign )
		var holder := SystemFindObjectBySerial( CInt( GetObjProperty( secure_cont, "houseserial" ) ) );
		if( holder )
			if( holder.IsA( POLCLASS_MULTI ) )
				hsign := SystemFindObjectBySerial( CInt( GetObjProperty( holder, "signserial" ) ) );
			else
				hsign := holder; // static housing stores the sign's own serial
			endif
		endif
	endif
	if( !hsign )
		return 0;
	endif
	if( !hsign.IsHouseSign() )
		return 0;
	endif
	if( hsign.IsBanned( mobile ) )
		return 0;
	endif

	var level := GetObjProperty( secure_cont, "SecuredLevel" );
	if( level )
		var needed := 4; // "A": every affiliate
		case( level )
			"O": needed := 1;
			"C": needed := 2;
			"F": needed := 3;
			"A": needed := 4;
		endcase
		var mine := 0;
		if( hsign.IsOwner( mobile ) or ( GetObjProperty( hsign, "owneracct" ) == mobile.acctname ) )
			mine := 1;
		elseif( hsign.IsACoOwner( mobile ) )
			mine := 2;
		elseif( hsign.IsAFriend( mobile ) )
			// 2026-12-15: needs the secure permission too, as in the other houses.
			if( hsign.HasHousePermission( mobile, perm_key ) )
				mine := 3;
			endif
		endif
		if( !mine )
			return 0;
		endif
		return ( mine <= needed );
	endif

	return hsign.HasHousePermission( mobile, perm_key );
endfunction

// 2026-12-14: the object that counts a house's lockdowns. Classic and static signs
// point at it with "signserial"; a custom sign has no such property and is the
// counter itself, which is why deeds never locked anything down there.
function GetLockdownCounter( sign )
	var counter := SystemFindObjectBySerial(CInt(GetObjProperty(sign, "signserial")));
	if(!counter)
		return sign;
	endif
	return counter;
endfunction

function GetLockdownsLeft( sign )
	return CInt(GetObjProperty(GetLockdownCounter(sign), "RemainingLockdowns"));
endfunction

// Fixed for multis.
function SetLockdownInfo( sign, mobile, item, type := "lockeddown" )
	type := type;
	var home := GetLockdownCounter(sign);
	// 2026-12-14: a custom sign knows its lockdowns by its own serial.
	var lock_mark := 1;
	if(sign.objtype == 0xFFF4)
		lock_mark := sign.serial;
	endif
    if(GetObjProperty(home, "RemainingLockdowns") > 0)
      if (item.movable == 1)
        item.movable := 0;
        SetObjProperty(item, "lockeddown", lock_mark);
        SetObjProperty(home, "RemainingLockdowns", GetObjProperty(home, "RemainingLockdowns") - 1);
        PrintTextAbove(item, "Locked Down.");
      else
        SendSysMessage(mobile, "That is not yours to lock down!", 2, 33);
      endif
    else
      SendSysMessage(mobile, "The house has no more lockdowns remaining.", 2, 33);
    endif
endfunction

