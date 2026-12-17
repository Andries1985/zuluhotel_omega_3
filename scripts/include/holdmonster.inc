// holdmonster.inc -- 2026-12-17: make a monster turn on one player and stay on them for a while (a taunt).
// The monster's side of it is ai/combat/heldtarget.inc.
//
// CProp TauntResist iN on a template (config/npcdesc.cfg) = the chance in percent that it ignores a taunt; 100 = always.

use uo;
use os;

include "include/random";
include "include/eventid";

// A boss is held for hm_boss_seconds. Returns 1 when it is held, 0 when it ignores it.
function HoldMonster( hm_npc, hm_who, hm_seconds, hm_boss_seconds )

	if( RandomInt( 100 ) < CInt( GetObjProperty( hm_npc, "TauntResist" ) ) )
		return 0;
	endif

	if( GetObjProperty( hm_npc, "Boss" ) or GetObjProperty( hm_npc, "SuperBoss" ) or GetObjProperty( hm_npc, "Champion" ) )
		hm_seconds := hm_boss_seconds;
	endif
	var hm_duel := GetObjProperty( hm_npc, "#Duel" );	// an orc chief's duel (orcabilities.inc) is not broken off
	if( TypeOf( hm_duel ) == "Array" )
		if( ReadGameClock() <= CInt( hm_duel[2] ) and CInt( hm_duel[1] ) != hm_who.serial )
			return 0;
		endif
	endif
	SetObjProperty( hm_npc, "#HeldBy", array{ hm_who.serial, ReadGameClock() + hm_seconds } );

	// one that is not fighting yet only reads the hold once something starts its fight
	SendEvent( hm_npc, struct{ "type" := SYSEVENT_ENGAGED, "source" := hm_who } );
	return 1;

endfunction
