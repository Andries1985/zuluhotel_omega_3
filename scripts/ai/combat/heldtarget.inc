// heldtarget.inc -- 2026-12-17: a taunt holds a monster to one player (the Orcs' war cry, .racial).
//
// include/holdmonster.inc writes CProp "#HeldBy" = { serial, game clock it ends }. fight.inc and chaosfight.inc read it once a turn:
// the monster turns on that player and on nobody else until it ends. Afterwards it stays where it is, as after any change of target.
// Peacemaking and provocation end it early.

use uo;
use os;

// The player this monster is held to, or 0. Somebody dead, hidden or too far away does not hold it.
function HeldTarget()

	var ht_held := GetObjProperty( me, "#HeldBy" );
	if( TypeOf( ht_held ) != "Array" )
		return 0;
	endif
	if( ReadGameClock() > CInt( ht_held[2] ) )
		EraseObjProperty( me, "#HeldBy" );
		return 0;
	endif
	var ht_who := SystemFindObjectBySerial( CInt( ht_held[1] ) );
	if( !ht_who )
		return 0;
	endif
	if( ht_who.dead or ht_who.hidden or ht_who.concealed or ht_who.cmdlevel )
		return 0;
	endif
	if( ht_who.realm != me.realm or Distance( me, ht_who ) > 18 )
		return 0;
	endif
	return ht_who;

endfunction
