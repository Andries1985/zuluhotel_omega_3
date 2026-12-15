// 2026-12-14: player vendors in houses, shared by the deed, custom and static
// house scripts (split out of housing.inc, which custom housing can't include).
use uo;
use os;

// There are three vendor templates; the house checks used to know only the first.
function IsPlayerVendorNpc(mob)
	if (mob.npctemplate in array{"playervendor", "playervendorelf", "playervendorgargoyle"})
		return 1;
	endif
	return 0;
endfunction

function ListHasPlayerVendor(mobs)
	foreach mob in mobs
		if (IsPlayerVendorNpc(mob))
			return 1;
		endif
	endforeach
	return 0;
endfunction

// Closes every player vendor in the list, for a house that is going away. Each
// vendor runs its own closing routine, which sends stock and gold to the owner's
// bank (or escrow). Never .kill() one instead: its death wipes the stored stock.
// Returns how many were told to close.
function CloseVendorList(mobs)
	var closed := {};
	foreach mob in mobs
		if (IsPlayerVendorNpc(mob) && !(mob.serial in closed))
			var vendor_proc := mob.process;
			if (vendor_proc)
				var close_event := struct{
					"type" := "pm_force_fire",
					"source" := struct{ "serial" := CInt(GetObjProperty(mob, "master")), "cmdlevel" := 0 },
					"reason" := "house demolished",
					"force_escrow" := 0
				};
				if (vendor_proc.SendEvent(close_event))
					closed.append(mob.serial);
				endif
			endif
		endif
	endforeach
	return len(closed);
endfunction
