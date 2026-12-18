// The race plaza: where it is, and whether this server has it. 2026-12-16.
// Kept small on purpose: scripts/misc/oncreate.src includes it too.

use uo;
use os;

const PLAZA_REALM := "britannia";
const PLAZA_X1 := 25;
const PLAZA_Y1 := 3600;
const PLAZA_X2 := 250;
const PLAZA_Y2 := 3825;
const PLAZA_START_X := 137;		// the stone circle in the meadow
const PLAZA_START_Y := 3712;
const PLAZA_VOID := 0x1FA;		// landtile around the plaza; plain grass means the plaza map is not installed
const PLAZA_BUILT_PROP := "RacePlazaBuilt";	// global property, set while the guides and gates are placed

function PLAZA_IsInstalled()

	var plaza_info := GetMapInfo( PLAZA_X1, PLAZA_Y1, PLAZA_REALM );
	return CInt( plaza_info.landtile ) == PLAZA_VOID;

endfunction

// 1 when new characters can be sent here: the map is there, and so are the guides.
function PLAZA_IsReady()

	if( !GetGlobalProperty( PLAZA_BUILT_PROP ) )
		return 0;
	endif
	return PLAZA_IsInstalled();

endfunction

// 2026-12-17: is this character inside the plaza?
function PLAZA_Contains( who )

	if( who.realm != PLAZA_REALM )
		return 0;
	endif
	if( who.x < PLAZA_X1 or who.x > PLAZA_X2 )
		return 0;
	endif
	return ( who.y >= PLAZA_Y1 and who.y <= PLAZA_Y2 );

endfunction

// 2026-12-17: to the stone circle, for .race, .raceplaza send and the help menu's "stuck" option.
function PLAZA_SendToStart( who )

	var plaza_move := MoveObjectToLocation( who, PLAZA_START_X, PLAZA_START_Y, 0, PLAZA_REALM, MOVEOBJECT_FORCELOCATION );
	if( !plaza_move )
		Print( "raceplaza: could not move " + who.name + " to the plaza: " + plaza_move.errortext );
		return 0;
	endif
	return 1;

endfunction
