// fixedsuit.inc -- townsfolk that always wear the same suit, one Equipment set of config/equip.cfg.
//
// 2026-12-24: call it at every start of the AI. It dresses once per suit, so one that was already in the world
// changes too, and nobody is dressed again at every restart.

use uo;
use npc;

function WearFixedSuit( fsu_who, fsu_set )

	if( GetObjProperty( fsu_who, "FixedSuit" ) == fsu_set )
		return;
	endif
	foreach fsu_worn in ListEquippedItems( fsu_who )
		if( fsu_worn.objtype != 0x0E75 )
			DestroyItem( fsu_worn );
		endif
	endforeach
	EquipFromTemplate( fsu_who, fsu_set );
	SetObjProperty( fsu_who, "FixedSuit", fsu_set );

endfunction
