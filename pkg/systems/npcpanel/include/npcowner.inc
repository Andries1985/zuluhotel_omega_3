// Who an NPC belongs to (2026-12-10). Light on purpose (uo only): .akill includes it.
use uo;

// Serial of the PLAYER an NPC belongs to (pet, hireling, summon, player vendor, Omega Mount), or 0.
// An NPC whose master is another NPC (a caster's summon) is not player-owned.
function NP_OwnerSerial(npc)
	var candidates := array{ CInt(GetObjProperty(npc, "master")), CInt(GetObjProperty(npc, "OmegaMountOwner")), 0 };
	var engine_master := npc.master;
	if(engine_master)
		candidates[3] := CInt(engine_master.serial);
	endif
	foreach serial in candidates
		if(serial)
			var owner := SystemFindObjectBySerial(serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
			if(owner)
				if(owner.isa(POLCLASS_MOBILE))
					if(!owner.isa(POLCLASS_NPC))
						return serial;
					endif
				endif
			endif
		endif
	endforeach
	return 0;
endfunction
