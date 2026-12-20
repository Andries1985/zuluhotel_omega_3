// oneeye.inc -- the Valley Cyclopes' one eye (2026-12-19, Giantkin designer). A monster with CProp OneEye i1 that is blinded by
// Darkness, a blinding weapon, blinding armour or the dark cloak swings at whoever is nearest for 5 seconds (giantabilities.inc, oneeye).

use uo;

function OneEyeBlind( oe_who )

	if( !oe_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( !GetObjProperty( oe_who, "OneEye" ) )
		return 0;
	endif
	SetObjProperty( oe_who, "#OneEyeUntil", ReadGameClock() + 5 );
	return 1;

endfunction
