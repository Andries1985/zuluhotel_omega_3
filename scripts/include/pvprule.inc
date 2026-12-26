// pvprule.inc -- 2026-12-24: only the two fighters of a match in the Grand Arena (items/pvp.src) can hurt or heal each other.
// Many monster scripts load this through include/damages.inc and are nearly full, so it stays small.

use uo;

// 1 when exactly one of the two fights a match (CProp pvping), so whatever pk_by does to the player pk_who must do nothing.
// Only players are kept out: a fighter's own summons can still be fought.
function PvP_KeepsOut( pk_by, pk_who )

	if( !pk_by || !pk_who )
		return 0;
	endif
	if( pk_by.isA( POLCLASS_NPC ) || pk_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( pk_by.serial == pk_who.serial )
		return 0;
	endif
	if( GetObjProperty( pk_by, "pvping" ) )
		if( GetObjProperty( pk_who, "pvping" ) )
			return 0;
		endif
		return 1;
	endif
	if( GetObjProperty( pk_who, "pvping" ) )
		return 1;
	endif
	return 0;

endfunction
