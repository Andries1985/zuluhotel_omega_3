// 2026-12-24: moved here from logoff.src so logon.src can run it too (a restart in mid-match).
// 2026-12-24: items/pvp.src lets its fighters go with it as well, so there is one way out of the arena.

use uo;

include "include/pvparena";

// Puts back what a match in the arena (items/pvp.src) saved about this player, and takes them to the exit. Does nothing for
// anybody who is not in a match. The match itself goes on with, or ends for, the opponent in pvp.src.
function PvP_ClearMatchState( who )

	// "!= error", so a karma or fame of 0 is put back too
	var saved_karma := GetObjProperty( who, "lkarma" );
	if( saved_karma != error )
		SetObjProperty( who, "Karma", saved_karma );
	endif
	var saved_fame := GetObjProperty( who, "lfame" );
	if( saved_fame != error )
		SetObjProperty( who, "Fame", saved_fame );
	endif

	// Only what the match saved: a murderer who logged out in a match used to come back blue.
	var was_murderer := GetObjProperty( who, "pvpmurd" );
	if( was_murderer != error )
		who.setmurderer( was_murderer );
	endif
	var was_criminal := GetObjProperty( who, "pvpcrim" );
	if( was_criminal != error )
		who.setcriminal( was_criminal );
	endif

	// A fighter who died has no pvping left (misc/chrdeath.src), but the saved karma is still there.
	if( GetObjProperty( who, "pvping" ) || saved_karma != error )
		who.frozen := 0;	// both are held still for a moment when a match ends
		who.setwarmode( 0 );
		PvP_SendToExit( who );
	endif

	foreach prop in ( { "lkarma", "lfame", "pvpmurd", "pvpcrim", "pvping", "pvptype" } )
		EraseObjProperty( who, prop );
	endforeach

endfunction
