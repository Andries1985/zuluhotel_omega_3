// 2026-12-10 (.npcedit): an NPC's edited armour rating.
//
// CProp EditedAR holds the AR staff want it to have. The engine keeps an NPC's AR as its armour
// plus ar_mod and does not save ar_mod for mobiles, so the difference is put back at every AI start
// (ai/setup/modsetup.inc) and whenever the editor changes it. "#EditedARApplied" (a "#" property,
// never saved) is the part of ar_mod that is ours: spell buffs also live in ar_mod and are left alone.
// After a server restart both ar_mod and "#EditedARApplied" are 0 again, so the two stay in step.
// No effect on the few templates with their own AR line: the engine ignores ar_mod for those.
use uo;

// Brings ar_mod in line with EditedAR (or takes our part back out when EditedAR is gone).
function NpcApplyEditedAR( ar_npc )

	var ar_applied := CInt( GetObjProperty( ar_npc, "#EditedARApplied" ) );
	var ar_total := CInt( ar_npc.ar_mod );
	var ar_wanted := GetObjProperty( ar_npc, "EditedAR" );

	if( TypeOf( ar_wanted ) != "Integer" )
		if( ar_applied )
			ar_npc.ar_mod := ar_total - ar_applied;
			EraseObjProperty( ar_npc, "#EditedARApplied" );
		endif
		return 0;
	endif

	// .ar is the armour plus all of ar_mod: take ar_mod off to get what its armour alone gives
	var ar_own := CInt( ar_npc.ar ) - ar_total;
	var ar_ours := ar_wanted - ar_own;
	ar_npc.ar_mod := ar_total - ar_applied + ar_ours;
	SetObjProperty( ar_npc, "#EditedARApplied", ar_ours );
	return 1;

endfunction
