// 2026-12-14: the rules that keep the house design tool, the house sign and
// the decorating panel from being open at the same time, and the marker that
// says which house a player is customizing.
use uo;
use os;

// On the player while the design tool is open: the house serial. No "#", so a
// crash or a save in the middle of it survives and logon.src can clean up.
const HOUSEDESIGN_PROP := "CustomizingHouse";

// Returns 1 (with a message) when a house sign may not be used: the player has
// the design tool open, or somebody is customizing this house right now.
function HouseDesign_SignRefused(who, house := 0)
	if (who.house_editing)
		SendSysMessage(who, "Close the house design tool first.", color := 33);
		return 1;
	endif
	if (house.house_editing)
		SendSysMessage(who, "This house is being customized right now. Try again when that is finished.", color := 33);
		return 1;
	endif
	return 0;
endfunction

// The house the player is customizing, or 0.
function HouseDesign_EditedHouse(who)
	var hserial := GetObjProperty(who, HOUSEDESIGN_PROP);
	if (!hserial)
		return 0;
	endif
	var house := SystemFindObjectBySerial(CInt(hserial));
	if (!house)
		return 0;
	endif
	return house;
endfunction

// The decorating panel marks its own script, so the design tool can tell the
// panel (or its target cursor) is still open.
function HouseDesign_MarkDecorating(who)
	SetObjProperty(who, "#DecoratorPanel", array{GetPid(), GetProcess(GetPid()).name});
endfunction

function HouseDesign_IsDecorating(who)
	var mark := GetObjProperty(who, "#DecoratorPanel");
	if (!mark)
		return 0;
	endif
	var deco_proc := GetProcess(CInt(mark[1]));
	if (!deco_proc)
		return 0;
	endif
	// The name check guards against a reused process id.
	if (deco_proc.name != mark[2])
		return 0;
	endif
	return 1;
endfunction

// Closing the design tool always puts you outside. After a crash the save can
// still have you inside and hidden, so logon.src calls this first.
function HouseDesign_LogonCleanup(who)
	if (!GetObjProperty(who, HOUSEDESIGN_PROP))
		return 0;
	endif
	var house := HouseDesign_EditedHouse(who);
	EraseObjProperty(who, HOUSEDESIGN_PROP);
	if (who.concealed < 2)
		who.concealed := 0;
	endif
	if (!house)
		return 0;
	endif
	var dims := GetMultiDimensions(house.multiid);
	MoveObjectToLocation(who, house.x + dims.xmin, house.y + dims.ymax + 1, house.z, house.realm, MOVEOBJECT_FORCELOCATION);
	SendSysMessage(who, "The server stopped while you were customizing your house. If a door no longer opens, open and close the design tool once.", color := 45);
	return 1;
endfunction
