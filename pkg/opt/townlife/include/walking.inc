// walking.inc -- how the people of this package walk (2026-12-27, out of ai/adventurer.src): one leg at a time, through doors and past people.
// The script that includes it has  var me := Self();  var tla_hold := 0;  (it stands still until then) and a function TLA_Handle( tla_ev )
// for the events that come in on the way, which returns 1 when it has to stop walking.

use npc;
use os;
use uo;
use math;

include ":townlife:townlife";

const TLA_WATCH_RANGE := 22;		// a player this close keeps it going

// Hidden staff and ghosts count too: somebody is watching.
function TLA_PlayerNear( tla_x, tla_y, tla_z )

	var tla_seen := ListMobilesNearLocationEx( tla_x, tla_y, tla_z, TLA_WATCH_RANGE,
		LISTEX_FLAG_NORMAL + LISTEX_FLAG_HIDDEN + LISTEX_FLAG_GHOST + LISTEX_FLAG_CONCEALED + LISTEX_FLAG_PLAYERS_ONLY, me.realm );
	return ( tla_seen.size() > 0 );

endfunction

// Next to a spot and on the same floor.
function TLA_IsAt( tla_x, tla_y, tla_z )

	if( Abs( me.z - tla_z ) >= 10 )
		return 0;
	endif
	return ( CoordinateDistance( me.x, me.y, tla_x, tla_y ) <= 1 );

endfunction

// 2026-12-25: a door that stands in the way goes to its other side: a closed one opens, and an open one, which stands on the tile it
// swung to, closes. closedoor.src shuts what was opened here.
function TLA_SwingDoors( tla_x, tla_y, tla_z )

	var tla_things := ListItemsNearLocation( tla_x, tla_y, tla_z, 0, me.realm );
	foreach tla_door in tla_things
		if( tla_door.IsA( POLCLASS_DOOR ) )
			if( tla_door.isopen )
				tla_door.close();
				PlaySoundEffect( tla_door, 0xF2 );
			elseif( !tla_door.locked )
				Start_Script( ":townlife:closedoor", array{ tla_door, tla_door.x, tla_door.y } );
				tla_door.open();
				PlaySoundEffect( tla_door, 0xEB );
			endif
		endif
	endforeach
	return 1;

endfunction

// Clears the next tile of doors; a slanted step also needs the two tiles beside it.
function TLA_ClearWay( tla_x, tla_y, tla_z )

	if( me.x != tla_x and me.y != tla_y )
		TLA_SwingDoors( me.x, tla_y, tla_z );
		TLA_SwingDoors( tla_x, me.y, tla_z );
	endif
	return TLA_SwingDoors( tla_x, tla_y, tla_z );

endfunction

// The first search goes straight through people and doors, they may be gone by the time it gets there. When that way was blocked
// the next one goes around the people, and the one after that around the doors too, as they stand (2026-12-25).
function TLA_SearchPath( tla_x, tla_y, tla_z, tla_search )

	var tla_flags := TLC_PATH_FLAGS;
	if( tla_search == 2 )
		tla_flags := FP_IGNORE_DOORS;
	elseif( tla_search == 3 )
		tla_flags := 0;
	endif
	var tla_path := FindPath( me.x, me.y, me.z, tla_x, tla_y, tla_z, me.realm, tla_flags, 5 );
	if( TypeOf( tla_path ) != "Array" and tla_flags != TLC_PATH_FLAGS )
		tla_path := FindPath( me.x, me.y, me.z, tla_x, tla_y, tla_z, me.realm, TLC_PATH_FLAGS, 5 );
	endif
	if( TypeOf( tla_path ) != "Array" )
		tla_path := FindPath( me.x, me.y, me.z, tla_x, tla_y, tla_z, me.realm, TLC_PATH_FLAGS, 12 );	// a longer way around
	endif
	return tla_path;

endfunction

// Past somebody who stands in a gap: from in front of them to the tile behind them, when nobody is there. Returns 1 when it got there.
function TLA_SqueezePast( tla_there, tla_behind )

	var tla_who := ListMobilesNearLocation( tla_there.x, tla_there.y, tla_there.z, 0, me.realm );
	if( !tla_who.size() )
		return 0;
	endif
	tla_who := ListMobilesNearLocation( tla_behind.x, tla_behind.y, tla_behind.z, 0, me.realm );
	if( tla_who.size() )
		return 0;
	endif
	if( !MoveObjectToLocation( me, tla_behind.x, tla_behind.y, tla_behind.z, me.realm, MOVEOBJECT_NORMAL ) )
		return 0;
	endif
	return 1;

endfunction

// One leg, 20 steps at most. Next to the goal counts as there: somebody may be standing on it.
function TLA_WalkLeg( tla_x, tla_y, tla_z )

	var tla_searches := 0;
	while( tla_searches < 4 )
		if( TLA_IsAt( tla_x, tla_y, tla_z ) )
			return 1;
		endif
		tla_searches := tla_searches + 1;
		var tla_path := TLA_SearchPath( tla_x, tla_y, tla_z, tla_searches );
		if( TypeOf( tla_path ) != "Array" )
			return 0;
		endif

		var tla_blocked := 0;
		var tla_n := 1;
		while( tla_n <= tla_path.size() and tla_blocked < 4 )
			var tla_ev := os::wait_for_event( 0 );
			if( tla_ev )
				if( TLA_Handle( tla_ev ) )
					return 0;
				endif
			endif
			while( ReadGameClock() < tla_hold )	// somebody asked it something on the way
				tla_ev := os::wait_for_event( 2 );
				if( tla_ev )
					if( TLA_Handle( tla_ev ) )
						return 0;
					endif
				endif
			endwhile

			var tla_next := tla_path[tla_n];
			TLA_ClearWay( tla_next.x, tla_next.y, tla_next.z );
			WalkTowardLocation( tla_next.x, tla_next.y );
			if( me.x == tla_next.x and me.y == tla_next.y )
				if( Abs( me.z - tla_next.z ) > 4 )
					// 2026-12-25: at some stairs a step ends on the other floor than the path search said
					MoveObjectToLocation( me, tla_next.x, tla_next.y, tla_next.z, me.realm, MOVEOBJECT_NORMAL );
				endif
				tla_n := tla_n + 1;
				tla_blocked := 0;
			else
				tla_blocked := tla_blocked + 1;
				SleepMS( 250 );		// 2026-12-25: whoever stands there may walk on
				if( CoordinateDistance( me.x, me.y, tla_next.x, tla_next.y ) > 1 )
					tla_blocked := 4;	// stepped aside for somebody: look for the way again
				elseif( tla_blocked == 3 and tla_searches >= 2 and tla_n < tla_path.size() )
					// 2026-12-25: no way around whoever stands there
					if( TLA_SqueezePast( tla_next, tla_path[tla_n + 1] ) )
						tla_n := tla_n + 2;
						tla_blocked := 0;
					endif
				endif
			endif
		endwhile
	endwhile
	return TLA_IsAt( tla_x, tla_y, tla_z );

endfunction
