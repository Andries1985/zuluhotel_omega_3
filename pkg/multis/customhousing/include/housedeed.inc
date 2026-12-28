// 2026-12-24: the house deed of a custom house, as deed houses have one: it lies in the owner's bank, and whoever uses it
// becomes the owner (:house:multiDeed/changeOwner). The sign knows it as "builtdeed".
use uo;
use os;

include ":containers:storageAreas";

const CUSTOMHOUSE_BUILT_DEED := 0x14EF;

function CustomHouse_FindDeed (sign)
	var deed_serial := CInt (GetObjProperty (sign, "builtdeed"));
	if (!deed_serial)
		return 0;
	endif
	var deed := SystemFindObjectBySerial (deed_serial);
	if (!deed)
		deed := SystemFindObjectBySerial (deed_serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
	endif
	return deed;
endfunction

// Puts a deed in the owner's bank unless there is one already. Also for houses from before there were deeds: their
// owner gets it with the next use of the sign. Returns the deed, or 0.
function CustomHouse_GiveDeed (sign, house, owner)
	var deed := CustomHouse_FindDeed (sign);
	if (deed)
		return deed;
	endif

	var bankbox := CP_GetStorageContainerForMobile (owner, CP_DEFAULT_AREA, CP_CREATE);
	deed := CreateItemInContainer (bankbox, CUSTOMHOUSE_BUILT_DEED);
	if (!deed)
		SendSysMessage (owner, "Your bank box is too full for the deed of this house. Make room and use the house sign again.", color := 33);
		return 0;
	endif
	SetName (deed, "Custom House at " + house.x + ", " + house.y + ", " + house.z + "(built)");
	SetObjProperty (deed, "builtserial", house.serial);
	SetObjProperty (deed, "signserial", sign.serial);
	SetObjProperty (sign, "builtdeed", deed.serial);
	SendSysMessage (owner, "The deed of this house is in your bank box. Whoever uses it becomes the owner.", color := 66);
	return deed;
endfunction

// The house got a new owner through its sign: the deed goes along. 0 when it can't.
function CustomHouse_MoveDeed (sign, house, new_owner)
	var deed := CustomHouse_FindDeed (sign);
	if (!deed)
		if (CustomHouse_GiveDeed (sign, house, new_owner))
			return 1;
		endif
		return 0;
	endif
	var bankbox := CP_GetStorageContainerForMobile (new_owner, CP_DEFAULT_AREA, CP_CREATE);
	if (!bankbox)
		return 0;
	endif
	if (!MoveItemToContainer (deed, bankbox))
		return 0;
	endif
	return 1;
endfunction

function CustomHouse_DestroyDeed (sign)
	var deed := CustomHouse_FindDeed (sign);
	if (deed)
		DestroyItem (deed);
	endif
	EraseObjProperty (sign, "builtdeed");
endfunction
