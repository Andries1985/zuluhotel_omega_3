// 2026-12-13: the decorating panel, shared by the .decorate command and the
// interior decorator tool. Pick one locked-down item, then move it with the
// arrows, raise, lower or turn it, or pick another item. Works in deed, custom
// and static houses. Rules (same as the old decorator fix):
//  - items on the ground only, and only the house's own lockdowns/secures;
//  - never moved out of the house (past the walls or above the top floor);
//  - 2026-12-24: at most 20 above the floor under it, below the roof where there is one, and never over open air.
//    Every piece of an addon is checked. Lowering is always possible, whatever the item's height is now;
//  - deed addons ("OtherItems") move as one piece; one of more than one piece can't be turned;
//  - house teleporters are refused (their partner keeps a fixed destination).
// Staff (cmdlevel 2+) skip the house checks. The callers run it detached, so
// the player can keep using items while the panel is open.
use uo;
use os;

include ":mdgumps:gumps";
include "include/housing";
include ":itemutils:itemdesc";
include ":house:househeight";
include "include/housedesign";

const DECO_STAFF_LEVEL := 2;
const DECO_FLOOR_Z     := 7;  // a custom house's ground floor above its foundation

const DECO_BTN_NORTH      := 1;
const DECO_BTN_NORTH_EAST := 2;
const DECO_BTN_EAST       := 3;
const DECO_BTN_SOUTH_EAST := 4;
const DECO_BTN_SOUTH      := 5;
const DECO_BTN_SOUTH_WEST := 6;
const DECO_BTN_WEST       := 7;
const DECO_BTN_NORTH_WEST := 8;
const DECO_BTN_RAISE      := 9;
const DECO_BTN_LOWER      := 10;
const DECO_BTN_TURN       := 11;
const DECO_BTN_PICK       := 12;

function DecoratorPanel(who)
	// 2026-12-14: the design tool uses the same target cursor; one at a time.
	if (who.house_editing)
		SendSysMessage(who, "Close the house design tool first.", color := 33);
		return 0;
	endif
	HouseDesign_MarkDecorating(who);

	var is_staff := (who.cmdlevel >= DECO_STAFF_LEVEL);
	var hsign := DecoFindHouse(who, is_staff);
	if (!hsign && !is_staff)
		return 0;
	endif

	var item := DecoPickItem(who, hsign, is_staff);
	if (!item)
		return 0;
	endif

	while (who && item)
		var choice := DecoSendPanel(who, item);
		if (!choice)
			return 1;
		endif

		// The panel can stay open while the player walks about, so check the
		// house and the item again on every press.
		hsign := DecoFindHouse(who, is_staff);
		if (!hsign && !is_staff)
			return 0;
		endif
		if (!DecoItemAllowed(who, hsign, item, is_staff))
			return 0;
		endif

		var check_sign := hsign;
		if (is_staff)
			check_sign := 0;
		endif

		case (choice)
			DECO_BTN_NORTH:      DecoMove(who, check_sign, item, 0, -1, 0);
			DECO_BTN_NORTH_EAST: DecoMove(who, check_sign, item, 1, -1, 0);
			DECO_BTN_EAST:       DecoMove(who, check_sign, item, 1, 0, 0);
			DECO_BTN_SOUTH_EAST: DecoMove(who, check_sign, item, 1, 1, 0);
			DECO_BTN_SOUTH:      DecoMove(who, check_sign, item, 0, 1, 0);
			DECO_BTN_SOUTH_WEST: DecoMove(who, check_sign, item, -1, 1, 0);
			DECO_BTN_WEST:       DecoMove(who, check_sign, item, -1, 0, 0);
			DECO_BTN_NORTH_WEST: DecoMove(who, check_sign, item, -1, -1, 0);
			DECO_BTN_RAISE:      DecoMove(who, check_sign, item, 0, 0, 1);
			DECO_BTN_LOWER:      DecoMove(who, check_sign, item, 0, 0, -1);
			DECO_BTN_TURN:       DecoTurn(who, item);
			DECO_BTN_PICK:
				var picked := DecoPickItem(who, hsign, is_staff);
				if (picked)
					if (picked.serial != item.serial)
						ReleaseItem(item);
					endif
					item := picked;
				endif
			default:
				return 1;
		endcase
	endwhile
	return 1;
endfunction

// The house the player stands in, if they may decorate it (owner, co-owner,
// or a friend/guild rank with lockdown permission). Staff get whatever house
// they stand in, or 0.
function DecoFindHouse(who, is_staff)
	var hsign := GetHouseSign(who);
	if (is_staff)
		return hsign;
	endif
	if (!hsign)
		SendSysMessage(who, "You must be inside your house to decorate.", color := 33);
		return 0;
	endif
	if (!hsign.HasHousePermission(who, "lockdown"))
		SendSysMessage(who, "You don't have permission to decorate this house.", color := 33);
		return 0;
	endif
	return hsign;
endfunction

function DecoPickItem(who, hsign, is_staff)
	SendSysMessage(who, "Target the locked-down item you want to decorate.", color := 88);
	var targetted := Target(who, TGTOPT_NOCHECK_LOS);
	if (!targetted)
		SendSysMessage(who, "Cancelled.", color := 33);
		return 0;
	endif
	if (!DecoItemAllowed(who, hsign, targetted, is_staff))
		return 0;
	endif
	if (!ReserveItem(targetted))
		SendSysMessage(who, "Someone else is adjusting that item right now.", color := 33);
		return 0;
	endif
	return targetted;
endfunction

function DecoItemAllowed(who, hsign, item, is_staff)
	if (!item)
		return 0;
	endif
	if (!item.IsA(POLCLASS_ITEM) || item.container)
		SendSysMessage(who, "You can only decorate items placed in the house.", color := 33);
		return 0;
	endif
	if (item.movable)
		SendSysMessage(who, "Lock that item down first, then decorate it.", color := 33);
		return 0;
	endif
	if (GetObjProperty(item, "Othertele"))
		SendSysMessage(who, "House teleporters can't be moved.", color := 33);
		return 0;
	endif
	if (is_staff)
		return 1;
	endif
	if (!hsign.IsObjectInsideHouse(item))
		SendSysMessage(who, "That isn't in your house.", color := 33);
		return 0;
	endif
	if (!DecoIsHouseLockdown(item))
		SendSysMessage(who, "You can only decorate items locked down or secured in this house.", color := 33);
		return 0;
	endif
	return 1;
endfunction

// Every house system marks its lockdowns/secures with one of these
// ("lockeddown" 1 or the sign serial, "secure" 1, "secured" = sign serial).
// Doors and other house fixtures carry none of them.
function DecoIsHouseLockdown(item)
	if (GetObjProperty(item, "lockeddown"))
		return 1;
	elseif (GetObjProperty(item, "secure"))
		return 1;
	elseif (GetObjProperty(item, "secured"))
		return 1;
	endif
	return 0;
endfunction

// The item plus, for a deed addon, every other piece listed in "OtherItems".
function DecoGetParts(item)
	var parts := array{item};
	var other_serials := GetObjProperty(item, "OtherItems");
	if (other_serials)
		foreach part_serial in other_serials
			if (CInt(part_serial) != item.serial)
				var part := SystemFindObjectBySerial(CInt(part_serial));
				if (part)
					parts.append(part);
				endif
			endif
		endforeach
	endif
	return parts;
endfunction

// check_sign is 0 for staff, who skip the destination check.
function DecoMove(who, check_sign, item, dx, dy, dz)
	// 2026-12-14: not below the floor you stand on (was 5 lower), and in a custom
	// house never below its ground floor, also when you stand on the front steps.
	if (dz < 0)
		var lowest := who.z;
		var house := SystemFindObjectBySerial(CInt(GetObjProperty(check_sign, "houseserial")));
		if (house.custom)
			if (lowest < house.z + DECO_FLOOR_Z)
				lowest := house.z + DECO_FLOOR_Z;
			endif
		endif
		if ((item.z + dz) < lowest)
			SendSysMessage(who, "You can't lower that any further.", color := 33);
			return 0;
		endif
	endif

	var parts := DecoGetParts(item);
	if (check_sign)
		foreach part in parts
			var dest := struct{"x" := part.x + dx, "y" := part.y + dy, "z" := part.z + dz, "realm" := part.realm};
			if (!check_sign.IsObjectInsideHouse(dest))
				SendSysMessage(who, "That would put the item outside your house.", color := 33);
				return 0;
			endif
			// 2026-12-24: was 20 above the player's feet, whatever was over or under the item.
			if (dz >= 0)
				var why_not := HouseHeight_WhyNot(dest.x, dest.y, dest.z, CInt(part.height), dest.realm);
				// Not through the ceiling into the storey above.
				if (dz > 0 && !why_not)
					if (dest.z >= HouseHeight_NextStorey(part.x, part.y, part.z, part.realm))
						why_not := "ceiling";
					endif
				endif
				if (why_not)
					if (dz > 0)
						why_not := "You can't raise that any higher.";
					endif
					SendSysMessage(who, why_not, color := 33);
					return 0;
				endif
			endif
		endforeach
	endif

	set_critical(1);
	foreach part in parts
		part.movable := 1;
		MoveObjectToLocation(part, part.x + dx, part.y + dy, part.z + dz, part.realm, MOVEOBJECT_FORCELOCATION);
		part.movable := 0;
	endforeach
	set_critical(0);
	return 1;
endfunction

// Turns by the itemdesc RotateTo chain, the same one .flip and double-click
// rotate use.
function DecoRotateTo(item)
	// 2026-12-24: only a set of several pieces can't be turned. Every deeded item has this list, single ones too.
	var pieces := DecoGetParts(item);
	if (pieces.size() > 1)
		return 0;
	endif
	var desc_info := GetItemDescInfo(item.graphic);
	return CInt(desc_info.RotateTo);
endfunction

function DecoTurn(who, item)
	var rotate_to := DecoRotateTo(item);
	if (!rotate_to)
		SendSysMessage(who, "That item can't be turned.", color := 33);
		return 0;
	endif
	item.graphic := rotate_to;
	return 1;
endfunction

function DecoSendPanel(who, item)
	var gump := GFCreateGump(50, 50);
	GFPage(gump, 0);
	GFResizePic(gump, 0, 0, 5054, 220, 410);
	GFPicTiled(gump, 10, 10, 200, 20, 2624);
	GFAddAlphaRegion(gump, 10, 10, 200, 20);
	GFPicTiled(gump, 10, 40, 200, 190, 2624);
	GFAddAlphaRegion(gump, 10, 40, 200, 190);
	GFPicTiled(gump, 10, 240, 200, 160, 2624);
	GFAddAlphaRegion(gump, 10, 240, 200, 160);

	GFHTMLArea(gump, 10, 13, 200, 20, "<basefont color=#FFFFFF><CENTER>DECORATOR</CENTER>");
	GFAddButton(gump, 130, 60, 4501, 4501, GF_CLOSE_BTN, DECO_BTN_NORTH);
	GFAddButton(gump, 85, 40, 4500, 4500, GF_CLOSE_BTN, DECO_BTN_NORTH_WEST);
	GFAddButton(gump, 40, 60, 4507, 4507, GF_CLOSE_BTN, DECO_BTN_WEST);
	GFAddButton(gump, 130, 160, 4503, 4503, GF_CLOSE_BTN, DECO_BTN_EAST);
	GFAddButton(gump, 40, 160, 4505, 4505, GF_CLOSE_BTN, DECO_BTN_SOUTH);
	GFAddButton(gump, 85, 180, 4504, 4504, GF_CLOSE_BTN, DECO_BTN_SOUTH_EAST);
	GFAddButton(gump, 20, 110, 4506, 4506, GF_CLOSE_BTN, DECO_BTN_SOUTH_WEST);
	GFAddButton(gump, 150, 110, 4502, 4502, GF_CLOSE_BTN, DECO_BTN_NORTH_EAST);

	GFAddButton(gump, 25, 250, 5600, 5604, GF_CLOSE_BTN, DECO_BTN_RAISE);
	GFHTMLArea(gump, 50, 248, 150, 20, "<basefont color=#FFFFFF><CENTER>RAISE ITEM</CENTER>");
	GFAddButton(gump, 25, 280, 5602, 5606, GF_CLOSE_BTN, DECO_BTN_LOWER);
	GFHTMLArea(gump, 50, 278, 150, 20, "<basefont color=#FFFFFF><CENTER>LOWER ITEM</CENTER>");
	if (DecoRotateTo(item))
		GFAddButton(gump, 20, 310, 4005, 4007, GF_CLOSE_BTN, DECO_BTN_TURN);
		GFHTMLArea(gump, 50, 313, 150, 20, "<basefont color=#FFFFFF><CENTER>TURN ITEM</CENTER>");
	endif
	GFAddButton(gump, 20, 340, 4005, 4007, GF_CLOSE_BTN, DECO_BTN_PICK);
	GFHTMLArea(gump, 50, 343, 150, 20, "<basefont color=#FFFFFF><CENTER>PICK ANOTHER ITEM</CENTER>");

	// Item names can be player-set, so plain text, not HTML.
	var label := item.desc;
	if (len(label) > 28)
		label := label[1, 26] + "..";
	endif
	GFTextLine(gump, 20, 372, 1152, label + " (z " + CStr(item.z) + ")");

	var gump_return := GFSendGump(who, gump);
	return CInt(gump_return[0]);
endfunction
