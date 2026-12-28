// recount.inc -- works out a house's free lockdowns and secures from what really is fixed in place.
// 2026-12-24: moved here from :statichousing:housereset so deed house signs can use it too.
use uo;
use basic;

// Everything inside, each item once (boxes of a house may overlap).
function STH_ListContents(sign)
	var seen := dictionary;
	var found := {};
	var contents := sign.GetItemsInHouse();
	foreach thing in contents
		if (!seen.Exists(thing.serial))
			seen[thing.serial] := 1;
			found.append(thing);
		endif
	endforeach
	return found;
endfunction

// Locked down, secured or placed by another house: two houses may share a wall.
// 2026-12-15 (review): not a loose item, nor one fixed by this house. Releasing an item used to leave its old
// "houseserial" behind, so goods that once stood in another house were not packed.
// 2026-12-24: house_serial is a deed house's multi: its lockdowns carry that serial, not the sign's.
function STH_BelongsElsewhere(sign, thing, house_serial := 0)
	if (thing.movable)
		return 0;
	endif
	var fixed_by := array{"lockeddown", "secured", "signserial", "displaycontainer"};
	foreach mark_name in fixed_by
		if (CInt(GetObjProperty(thing, mark_name)) == sign.serial)
			return 0;
		endif
	endforeach
	var links := array{"houseserial", "signserial", "lockeddown", "secured"};
	foreach link_name in links
		var linked := CInt(GetObjProperty(thing, link_name));
		if (linked > 1 && linked != sign.serial && linked != house_serial)
			if (SystemFindObjectBySerial(linked))
				return 1;
			endif
		endif
	endforeach
	return 0;
endfunction

///////////////////
// Limits
///////////////////

// Works out the free lockdowns and secures from what really is fixed in place. They
// were never used up before 2026-12-15. Furniture from a deed counts once, however
// many pieces it has. Never below zero, so a house over its limit keeps what it has
// but can't add more.
function STH_RecountLimits(sign, house_serial := 0)
	var locked := 0;
	var secured := 0;
	var counted_sets := dictionary;
	var contents := STH_ListContents(sign);
	foreach thing in contents
		if (STH_BelongsElsewhere(sign, thing, house_serial))
			continue;
		endif
		if (GetObjProperty(thing, "secure"))
			secured := secured + 1;
		elseif (GetObjProperty(thing, "lockeddown"))
			var set_parts := GetObjProperty(thing, "OtherItems");
			if (set_parts)
				if (!counted_sets.Exists(set_parts[1]))
					counted_sets[set_parts[1]] := 1;
					locked := locked + 1;
				endif
			else
				locked := locked + 1;
			endif
		endif
	endforeach

	var free_lockdowns := CInt(GetObjProperty(sign, "MaxLockdowns")) - locked;
	if (free_lockdowns < 0)
		free_lockdowns := 0;
	endif
	var free_secures := CInt(GetObjProperty(sign, "MaxSecures")) - secured;
	if (free_secures < 0)
		free_secures := 0;
	endif
	SetObjProperty(sign, "RemainingLockdowns", free_lockdowns);
	SetObjProperty(sign, "RemainingSecures", free_secures);
endfunction
