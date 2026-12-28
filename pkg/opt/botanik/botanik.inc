use uo;
use cfgfile;
use os;
include ":mdgumps:yesNo";

// Every picture a planted tree can have (tree.cfg): seedlings, leaves, trunks and the three parts of a grapevine.
function IsTreePiece( objtype )

	return objtype in array{ 0xe006, 0xe007, 0xe008, 0xcab, 0xca8, 0xcaa,
				 0xd94, 0xd96, 0xd98, 0xd9a, 0xd9e, 0xda0, 0xda2, 0xda4, 0xda6, 0xda8, 0xdaa,
				 0xd1b, 0xd1d, 0xd1e };

endfunction

// Sets up a freshly placed piece. FruitTime: the game time "amt" was right, see TreeFruit().
function fixtree( tree, amount, PlacedBy )

	SetObjProperty( tree, "amt", CInt( amount ) );
	SetObjProperty( tree, "FruitTime", ReadGameClock() );
	SetObjProperty( tree, "PlacedBy", PlacedBy );
	tree.movable := 0;

endfunction

// 2026-12-24: the fruit on a tree now, with what grew since the last look: one more every "regrown" seconds, up to
// "maxamount" (tree.cfg). It is worked out from the time, so it goes on growing over a server restart.
function TreeFruit( tree, elem )

	var most := CInt( elem.maxamount );
	var wait := CInt( elem.regrown );
	var fruit := CInt( GetObjProperty( tree, "amt" ) );
	var since := CInt( GetObjProperty( tree, "FruitTime" ) );
	var now := ReadGameClock();

	if( !since )
		// planted before this day: full until the first harvest, as it was
		if( !GetObjProperty( tree, "FirstSetup" ) )
			fruit := most;
		endif
		since := now;
	elseif( wait > 0 and fruit < most )
		var grown := CInt( ( now - since ) / wait );
		fruit := fruit + grown;
		since := since + grown * wait;
	endif

	if( fruit >= most )
		fruit := most;
		since := now;
	endif

	SetObjProperty( tree, "amt", fruit );
	SetObjProperty( tree, "FruitTime", since );
	return fruit;

endfunction

// Farm plants, with the scissors.
function DestroyTree( me, tree )

	if( YesNo( me, "Destroy it?" ) )
		DestroyItem( tree );
	endif

endfunction
