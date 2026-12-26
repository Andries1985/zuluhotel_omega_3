// 2026-12-24: the fire and oven search, moved out of cooking.src so eat.src can use it too.

use uo;

///////////////////
//  Scans the area around the character ONCE for every nearby item and static objtype, so
//  near_a_fire/near_an_oven (and the cooking_method==3 fire-or-oven case, which checks both) don't
//  each re-run their own ListItemsNearLocation + 3x3 ListStaticsAtLocation sweep per objtype range --
//  up to 10 separate location scans per cooking attempt before this. Result is checked in memory
//  against each range instead.
///////////////////

function GetNearbyCookObjtypes(character)
	var found := {};

	foreach item in ListItemsNearLocation(character.x, character.y, character.z, 1, character.realm)
		found.append(item.objtype);
	endforeach

	var sx, sy;
	for (sx := character.x - 1; sx <= character.x + 1; sx := sx + 1)
		for (sy := character.y - 1; sy <= character.y + 1; sy := sy + 1)
			foreach item in ListStaticsAtLocation(sx, sy, LIST_IGNORE_Z, 0, character.realm)
				found.append(item.objtype);
			endforeach
		endfor
	endfor

	return found;
endfunction


///////////////////
//  Checks the area around the character for a campfire/fireplace/hearth, either as a real item or
//  (in the case of hearths/fireplaces built into a house's floor plan) as a static that was never
//  spawned as a real item.
///////////////////

// 2026-12-10: dropped the unused 'character' param here and in near_an_oven
function near_a_fire(nearby_objtypes)
	if (objtype_in_range_list(nearby_objtypes, 0x045d, 0x0460)) return 1; endif
	if (objtype_in_range_list(nearby_objtypes, 0x0475, 0x048e)) return 1; endif
	if (objtype_in_range_list(nearby_objtypes, 0x0935, 0x096c)) return 1; endif
	if (objtype_in_range_list(nearby_objtypes, 0x0de3, 0x0de8)) return 1; endif
	if (objtype_in_range_list(nearby_objtypes, 0x2352, 0x2366)) return 1; endif // Hearth of Home fireplace
	if (objtype_in_range_list(nearby_objtypes, 0x2a04, 0x2a04)) return 1; endif // Fire pit
	if (objtype_in_range_list(nearby_objtypes, 0x2ddb, 0x2ddc)) return 1; endif // Elven stove
	if (objtype_in_range_list(nearby_objtypes, 0x3651, 0x3653)) return 1; endif // Shadow fire pit
	if (objtype_in_range_list(nearby_objtypes, 0xa2a4, 0xa2ab)) return 1; endif // Wood Stove (crafting-station rollout, 2026-09-12)
	if (objtype_in_range_list(nearby_objtypes, 0x2068, 0x2068)) return 1; endif // Cauldron (crafting-station rollout, 2026-09-12)
	if (objtype_in_range_list(nearby_objtypes, 0x207a, 0x207a)) return 1; endif // Cauldron (crafting-station rollout, 2026-09-12)
	if (objtype_in_range_list(nearby_objtypes, 0x9987, 0x999e)) return 1; endif // Grill (crafting-station rollout, 2026-09-12)
	if (objtype_in_range_list(nearby_objtypes, 0x9d98, 0x9da2)) return 1; endif // Machine Cooking (crafting-station rollout, 2026-09-12)
	return 0;
endfunction


///////////////////
//  Same as above, but for ovens.  Ovens placed via a house's built-in floor plan (as opposed to a
//  crafted/deeded oven) only exist as statics, with no corresponding item, so those have to be
//  checked for separately from real items.
///////////////////

function near_an_oven(nearby_objtypes)
	if (objtype_in_range_list(nearby_objtypes, 0x9d98, 0x9da2)) return 1; endif // Machine Cooking (crafting-station rollout, 2026-09-12)
	if (objtype_in_range_list(nearby_objtypes, 0x0461, 0x046f)) return 1; endif
	if (objtype_in_range_list(nearby_objtypes, 0x092b, 0x0934)) return 1; endif
	return 0;
endfunction


///////////////////
//  Checks an already-fetched list of nearby objtypes (see GetNearbyCookObjtypes) against a range,
//  with no further map/static lookups.
///////////////////

function objtype_in_range_list(nearby_objtypes, min_objtype, max_objtype)
	foreach objtype in nearby_objtypes
		if ((objtype >= min_objtype) and (objtype <= max_objtype))
			return 1;
		endif
	endforeach

	return 0;
endfunction
