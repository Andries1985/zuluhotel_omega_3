// pvparena.inc -- 2026-12-24: the PvP arena is the Grand Arena south of Luna (it was level 4 of the Wisp Dungeon).
// Shared by items/pvp.src (the match), include/pvpcleanup.inc (logout and login) and start.src (the stone).

use uo;

const PVP_REALM := "malas";
const PVP_Z := -90;

// the sand between the stands
const PVP_PIT_X1 := 929;
const PVP_PIT_X2 := 951;
const PVP_PIT_Y1 := 633;
const PVP_PIT_Y2 := 641;

// where the fighters start
const PVP_START_Y := 637;
const PVP_START_WEST_X := 930;
const PVP_START_EAST_X := 950;

// the forecourt outside the east entrance: the stone, the challenge, and where everybody ends up afterwards
const PVP_COURT_X1 := 953;
const PVP_COURT_X2 := 962;
const PVP_COURT_Y1 := 630;
const PVP_COURT_Y2 := 644;
const PVP_EXIT_X := 955;
const PVP_EXIT_Y := 637;
const PVP_STONE_X := 955;
const PVP_STONE_Y := 633;
const PVP_STONE_TYPE := 0xa394;

function PvP_InCourt( mob )

	if( mob.realm != PVP_REALM )
		return 0;
	endif
	return ( mob.x >= PVP_COURT_X1 && mob.x <= PVP_COURT_X2 && mob.y >= PVP_COURT_Y1 && mob.y <= PVP_COURT_Y2 );

endfunction

function PvP_InPit( mob )

	if( mob.realm != PVP_REALM )
		return 0;
	endif
	return ( mob.x >= PVP_PIT_X1 && mob.x <= PVP_PIT_X2 && mob.y >= PVP_PIT_Y1 && mob.y <= PVP_PIT_Y2 );

endfunction

function PvP_SendToExit( mob )

	return MoveObjectToLocation( mob, PVP_EXIT_X, PVP_EXIT_Y, PVP_Z, PVP_REALM, MOVEOBJECT_FORCELOCATION );

endfunction

// The stone is never saved (SaveOnExit 0 in itemdesc.cfg), start.src puts it back at every server start.
function PvP_PlaceStone()

	return CreateItemAtLocation( PVP_STONE_X, PVP_STONE_Y, PVP_Z, PVP_STONE_TYPE, 1, PVP_REALM );

endfunction
