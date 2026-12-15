// housepanel.inc -- the menu around the house finder (2026-12-15).
//
// .staticdeed   one house. Every click adds to it: the house next door, a box.
// .housefinder  only looks. Every click is a new house in its own colour, to compare.
//
// The floors light up in the house's colour, doorways in yellow.
use uo;
use os;

include ":statichousing:housefinder";
include ":statichousing:include/settings";
include ":mdgumps:gumps";

const HP_BTN_FIND	:= 1;
const HP_BTN_ADD	:= 2;
const HP_BTN_REMOVE	:= 3;
const HP_BTN_BOX	:= 4;
const HP_BTN_RESTART	:= 5;
const HP_BTN_DONE	:= 6;
const HP_BTN_ALL	:= 100;	// + level number

var hp_settings_elem := 0;

function HP_Settings()
	if (!hp_settings_elem)
		hp_settings_elem := STH_GetSettingsCfgElem("Settings");
	endif
	return hp_settings_elem;
endfunction

// The limits of a house of this many tiles, all levels together.
function HP_Lockdowns(tile_count)
	var elem := HP_Settings();
	var amount := CInt(tile_count / CInt(elem.LockdownDivisor));
	if (amount < CInt(elem.MinLockdowns))
		amount := CInt(elem.MinLockdowns);
	endif
	return amount;
endfunction

function HP_Secures(tile_count)
	var elem := HP_Settings();
	var amount := CInt(tile_count / CInt(elem.SecureDivisor));
	if (amount < CInt(elem.MinSecures))
		amount := CInt(elem.MinSecures);
	endif
	return amount;
endfunction

// Runs the menu until staff are done. look_only: 1 for .housefinder. Returns the
// levels of the (last) house, or 0 when the menu was closed or nothing was chosen.
function HP_Run(who, look_only, price_per_tile)
	SendSysMessage(who, "Loading the tile list...", color := 88);
	if (!HF_LoadTileKinds())
		SendSysMessage(who, "pkg/multis/staticHousing/config/housetiles.cfg is missing.", color := 33);
		return 0;
	endif

	var houses := {};	// one array of levels each
	var view := 1;		// the level that is lit up, 0 for all
	var note := "Click the floor of a room inside the house.";
	var realm := who.realm;
	if (HP_FindInto(who, houses, realm, note, 0))
		view := 1;
	endif

	var chosen := 0;
	while (who)
		HP_Light(houses, view, realm);
		var pressed := HP_Show(who, houses, view, look_only, price_per_tile, note);
		if (!who || !pressed)
			break;
		endif
		note := "";
		if (who.realm != realm)
			// A house is on one map. 2026-12-15 (review): also on Done, or the sign and the limits were worked
			// out on the new map with the old map's floor.
			houses := {};
			realm := who.realm;
			note := "You changed maps, so this starts again.";
			continue;
		endif

		if (pressed >= HP_BTN_ALL)
			view := pressed - HP_BTN_ALL;
			continue;
		endif
		case (pressed)
			HP_BTN_FIND:
				HP_FindInto(who, houses, realm, note, 0);
			HP_BTN_ADD:
				HP_FindInto(who, houses, realm, note, 1);
			HP_BTN_REMOVE:
				HP_RemoveRoom(who, houses, note);
			HP_BTN_BOX:
				HP_DrawBox(who, houses, realm, note);
			HP_BTN_RESTART:
				houses := {};
				view := 1;
				note := "Start again: find a house or draw a box.";
			HP_BTN_DONE:
				if (houses.size())
					chosen := houses[houses.size()];
				endif
		endcase
		if (pressed == HP_BTN_DONE)
			break;
		endif
	endwhile
	HF_ClearMarks();
	return chosen;
endfunction

// Asks for a spot and finds the house there. "join" adds it to the last house
// instead of keeping it apart. Returns 1 when something was found.
function HP_FindInto(who, byref houses, realm, byref note, join)
	if (join)
		SendSysMessage(who, "Click the floor of a room in the house next door.", color := 88);
	else
		SendSysMessage(who, "Click the floor of a room inside the house.", color := 88);
	endif
	var spot := TargetCoordinates(who);
	if (!spot)
		note := "Cancelled.";
		return 0;
	endif
	if (spot.realm != realm)
		note := "That is on another map.";
		return 0;
	endif

	var found := HF_FindHouse(spot.x, spot.y, spot.z, realm);
	if (!found.levels)
		note := found.why;
		return 0;
	endif
	var levels := found.levels;
	note := levels.size() + " level(s) found.";
	if (found.cut)
		note := note + " " + found.cut + " tile(s) upstairs lie over the house next door and were left out.";
	endif
	var taken := HF_RemoveOverlap(levels, realm);
	if (taken)
		note := note + " " + taken + " tile(s) belong to another static house and were left out.";
	endif
	if (!levels.size())
		note := "This is already a static house.";
		return 0;
	endif
	HP_Keep(houses, levels, join);
	return 1;
endfunction

function HP_Keep(byref houses, levels, join)
	if (join && houses.size())
		var current := houses[houses.size()];
		HF_Merge(current, levels);
		houses[houses.size()] := current;
	else
		houses.append(levels);
	endif
endfunction

function HP_RemoveRoom(who, byref houses, byref note)
	if (!houses.size())
		note := "There is nothing to remove yet.";
		return;
	endif
	SendSysMessage(who, "Click a lit tile. That room, up to its walls and doorways, is taken out.", color := 88);
	var spot := TargetCoordinates(who);
	if (!spot)
		note := "Cancelled.";
		return;
	endif
	var current := houses[houses.size()];
	var removed := HF_RemoveRoom(current, spot.x, spot.y, spot.z);
	if (!removed)
		note := "That tile isn't part of the house.";
		return;
	endif
	note := removed + " tile(s) taken out.";
	if (current.size())
		houses[houses.size()] := current;
	else
		houses.erase(houses.size());
	endif
endfunction

function HP_DrawBox(who, byref houses, realm, byref note)
	SendSysMessage(who, "Click one corner of the box.", color := 88);
	var corner_a := TargetCoordinates(who);
	if (!corner_a)
		note := "Cancelled.";
		return;
	endif
	SendSysMessage(who, "Click the opposite corner.", color := 88);
	var corner_b := TargetCoordinates(who);
	if (!corner_b)
		note := "Cancelled.";
		return;
	endif
	if (corner_a.realm != realm || corner_b.realm != realm)
		note := "That is on another map.";
		return;
	endif
	if (Abs(corner_a.x - corner_b.x) > 60 || Abs(corner_a.y - corner_b.y) > 60)
		note := "That box is too big: 60 tiles each way at most.";
		return;
	endif
	var stories := HP_AskStories(who);
	if (!stories)
		note := "Cancelled.";
		return;
	endif
	var levels := HF_BoxLevels(corner_a, corner_b, stories);
	var taken := HF_RemoveOverlap(levels, realm);
	note := "Box added.";
	if (taken)
		note := note + " " + taken + " tile(s) belong to another static house and were left out.";
	endif
	if (!levels.size())
		note := "That whole box already belongs to another static house.";
		return;
	endif
	HP_Keep(houses, levels, 1);
endfunction

function HP_AskStories(who)
	var gump := GFCreateGump(80, 80);
	GFPage(gump, 0);
	GFResizePic(gump, 0, 0, 9200, 260, 170);
	GFTextLine(gump, 20, 15, 1152, "How many stories is this box?");
	var storey;
	for (storey := 1; storey <= 4; storey := storey + 1)
		GFAddButton(gump, 30, 20 + storey * 28, 4005, 4007, GF_CLOSE_BTN, storey);
		GFTextLine(gump, 66, 20 + storey * 28, 1152, CStr(storey));
	endfor
	var answer := GFSendGump(who, gump);
	if (!answer)
		return 0;
	endif
	return CInt(answer[0]);
endfunction

function HP_HouseHue(index)
	var hues := array{88, 68, 33, 15, 43, 23, 78, 3};
	return hues[((index - 1) % hues.size()) + 1];
endfunction

// Lights up one level of every house, or all levels when view is 0.
function HP_Light(houses, view, realm)
	HF_ClearMarks();
	foreach levels in houses
		var hue := HP_HouseHue(_levels_iter);
		foreach level in levels
			if (!view || view == _level_iter)
				if (!HF_ShowLevel(level, hue, realm))
					return; // too many tiles to light up at once
				endif
			endif
		endforeach
	endforeach
endfunction

function HP_Show(who, houses, view, look_only, price_per_tile, note)
	var gump := GFCreateGump(40, 40);
	GFPage(gump, 0);
	GFResizePic(gump, 0, 0, 9200, 400, 520);
	if (look_only)
		GFTextLine(gump, 20, 15, 1152, "House finder (nothing is saved)");
	else
		GFTextLine(gump, 20, 15, 1152, "New static house");
	endif

	var top_level := 1;
	var row_y := 45;
	if (!houses.size())
		GFTextLine(gump, 20, row_y, 1152, "No house yet.");
	endif
	// The last few houses; the newest is the one the buttons work on.
	var first := houses.size() - 5;
	if (first < 1)
		first := 1;
	endif
	var idx;
	for (idx := first; idx <= houses.size(); idx := idx + 1)
		var levels := houses[idx];
		if (levels.size() > top_level)
			top_level := levels.size();
		endif
		var tile_count := HF_CountTiles(levels);
		GFTextLine(gump, 20, row_y, HP_HouseHue(idx), "House " + idx + ": " + levels.size() + " level(s), " + tile_count + " tiles");
		GFTextLine(gump, 40, row_y + 18, 1152, (tile_count * price_per_tile) + " gold, " + HP_Lockdowns(tile_count) + " lockdowns, " + HP_Secures(tile_count) + " secures");
		row_y := row_y + 40;
	endfor

	GFTextLine(gump, 20, 290, 1152, "Light up:");
	HP_LevelButton(gump, 90, 290, 0, view, "All");
	var level_number;
	for (level_number := 1; level_number <= top_level; level_number := level_number + 1)
		HP_LevelButton(gump, 90 + (level_number % 5) * 60, 290 + CInt(level_number / 5) * 24, level_number, view, CStr(level_number));
	endfor

	HP_Button(gump, 20, 345, HP_BTN_ADD, "Add the house next door");
	HP_Button(gump, 20, 371, HP_BTN_REMOVE, "Take a room out");
	HP_Button(gump, 20, 397, HP_BTN_BOX, "Draw a box");
	if (look_only)
		HP_Button(gump, 210, 345, HP_BTN_FIND, "Find another house");
	elseif (!houses.size())
		HP_Button(gump, 210, 345, HP_BTN_FIND, "Find a house");
	endif
	HP_Button(gump, 210, 371, HP_BTN_RESTART, "Start over");
	if (look_only)
		HP_Button(gump, 210, 397, HP_BTN_DONE, "Done");
	elseif (houses.size())
		HP_Button(gump, 210, 397, HP_BTN_DONE, "Use this house");
	endif

	GFHTMLArea(gump, 20, 430, 360, 75, "<basefont color=#FFFFFF>" + note + "</basefont>", 0, 0);

	var answer := GFSendGump(who, gump);
	if (!answer)
		return 0;
	endif
	return CInt(answer[0]);
endfunction

function HP_Button(byref gump, x, y, value, label)
	GFAddButton(gump, x, y, 4005, 4007, GF_CLOSE_BTN, value);
	GFTextLine(gump, x + 36, y, 1152, label);
endfunction

function HP_LevelButton(byref gump, x, y, level_number, view, label)
	GFAddButton(gump, x, y + 3, 2117, 2118, GF_CLOSE_BTN, HP_BTN_ALL + level_number);
	var hue := 1152;
	if (level_number == view)
		hue := 53;
	endif
	GFTextLine(gump, x + 20, y, hue, label);
endfunction
