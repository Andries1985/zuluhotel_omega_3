use uo;

include ":house:utility";	// GetHouseSignFromObject

// 2026-12-21 (review): moved here from trapScripts/setTrap.src so tinkering's
// "Set a Trap" can use the same check.
//
// 2026-09-21: what the Magic Trap spell already refuses, mirrored here -- its
// four untrappable special containers, a PLAYER's corpse, and any container
// inside a house unless you are its owner, a co-owner or a friend. Sends its
// own message; returns 1 when the trap may be set.
function CanSetTrapHere(who, trap_cont)

	if(trap_cont.objtype == 0x7100 or trap_cont.objtype == 0xefa or trap_cont.objtype == 0x9c16 or trap_cont.objtype == 0x9c17)
		SendSysMessage(who, "That can't be trapped!", color := 33);
		return 0;
	endif

	if(trap_cont.isa(POLCLASS_CORPSE))
		if(!GetObjProperty(trap_cont, "npctemplate"))
			SendSysMessage(who, "That can't be trapped!", color := 33);
			return 0;
		endif
	endif

	var house := trap_cont.multi;
	if(!house)
		// 2026-12-21 (review): a container locked down in a static house has no
		// .multi, only the serial of the house sign on it.
		house := SystemFindObjectBySerial(CInt(GetObjProperty(trap_cont, "houseserial")));
		if(!house)
			return 1;
		endif
		if(!house.isa(POLCLASS_MULTI))
			if(house.IsAffiliated(who))
				return 1;
			endif
			SendSysMessage(who, "You can't trap something that isn't in your house!", color := 33);
			return 0;
		endif
	endif
	if(GetObjProperty(house, "ownerserial") == who.serial)
		return 1;
	endif
	// 2026-10-09: the owner (any character on its account), co-owners and friends
	// on the sign lists may trap (sign IsAffiliated); the legacy props below stay.
	// 2026-10-19: GetHouseSignFromObject also finds signs linked only by houseserial.
	var hsign := GetHouseSignFromObject(house);
	if(hsign)
		if(hsign.IsAffiliated(who))
			return 1;
		endif
	endif

	var i;
	for(i := 1; i <= 5; i := i + 1)
		if(GetObjProperty(house, "Co-owner" + i) == who.serial)
			return 1;
		endif
	endfor
	for(i := 1; i <= 20; i := i + 1)
		if(GetObjProperty(house, "friend" + i) == who.serial)
			return 1;
		endif
	endfor

	SendSysMessage(who, "You can't trap something that isn't in your house!", color := 33);
	return 0;

endfunction
