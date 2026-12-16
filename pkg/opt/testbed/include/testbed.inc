// testbed.inc -- the NPC test bed on the britannia map (2026-12-15): where things are, and travel.
// What is allowed there (safe, no PK, no looting, no marking, forbidden) is set with .areas britannia: "Test Bed 1" and so on in
// pkg/opt/areas/areas.cfg, the same squares and centers as regions of type City in regions/regions.cfg.
//
// That map is empty: squares of 226 x 226 grass with 49 tiles of blocking void between them. Square 0,0 is the main center with
// a moongate to every other square. A family square has 5 x 5 cells of 45 tiles: the middle one is a center with a healer, a
// banker and shops, the other 24 are pens of 14 x 14 behind a fence 6 high. Line of sight ends at 20 tiles and the fences are
// 29 apart, so nobody can be hit from another pen while standing near their own.
//
// Global property TestBedSquares: dictionary "column,row" -> struct{ family, label, pens }, pens an array of
// struct{ template, name, col, row, point }. Everything placed carries CProp TestBed (its kind).

use uo;
use os;
use basic;

const TB_REALM       := "britannia";
const TB_FIRST       := 25;		// first grass tile of square 0
const TB_PITCH       := 275;	// from one square to the next
const TB_SIZE        := 226;
const TB_CELL        := 45;
const TB_CENTER      := 112;	// the middle of a square, from its corner
const TB_PEN_LOW     := 7;		// the inside of a pen reaches from its middle -7 ...
const TB_PEN_HIGH    := 6;		// ... to +6
const TB_LOBBY       := "0,0";

const TB_GATE        := 0x4000D7;
const TB_PAD         := 0x4000D8;

const TB_GPROP       := "TestBedSquares";

const TB_EXIT_X      := 1675;	// beside the Shandalaar moongate
const TB_EXIT_Y      := 2008;
const TB_EXIT_Z      := 0;
const TB_EXIT_REALM  := "britannia_alt";

const TB_STILL_SECONDS := 5;

function TB_Squares()

	var tb_all := GetGlobalProperty( TB_GPROP );
	if( TypeOf( tb_all ) != "Dictionary" )
		return dictionary;
	endif
	return tb_all;

endfunction

// "column,row" of a spot, or "" in the void and on the plain in the east.
function TB_KeyAt( tb_x, tb_y )

	if( tb_x < TB_FIRST or tb_y < TB_FIRST )
		return "";
	endif
	var tb_col := CInt( ( tb_x - TB_FIRST ) / TB_PITCH );
	var tb_row := CInt( ( tb_y - TB_FIRST ) / TB_PITCH );
	if( tb_col > 21 or tb_row > 13 )
		return "";
	endif
	if( tb_x - TB_FIRST - tb_col * TB_PITCH >= TB_SIZE or tb_y - TB_FIRST - tb_row * TB_PITCH >= TB_SIZE )
		return "";
	endif
	return CStr( tb_col ) + "," + CStr( tb_row );

endfunction

// The north-west corner of a square: struct{ x, y }.
function TB_CornerOf( tb_key )

	var tb_words := SplitWords( tb_key, "," );
	return struct{ "x" := TB_FIRST + CInt( tb_words[1] ) * TB_PITCH, "y" := TB_FIRST + CInt( tb_words[2] ) * TB_PITCH };

endfunction

// The middle tile of a pen. Columns and rows are 0 to 4; 2,2 is the center of the square.
function TB_CellMiddle( tb_key, tb_col, tb_row )

	var tb_corner := TB_CornerOf( tb_key );
	return struct{ "x" := tb_corner.x + 22 + tb_col * TB_CELL, "y" := tb_corner.y + 22 + tb_row * TB_CELL };

endfunction

// The key of the test bed square this mobile or item stands in, or "".
function TB_SquareOf( tb_what )

	if( tb_what.realm != TB_REALM )
		return "";
	endif
	var tb_key := TB_KeyAt( CInt( tb_what.x ), CInt( tb_what.y ) );
	if( tb_key == "" )
		return "";
	endif
	var tb_all := TB_Squares();
	if( !tb_all.exists( tb_key ) )
		return "";
	endif
	return tb_key;

endfunction

// Moves somebody, with the pets beside them.
function TB_MoveWithPets( tb_who, tb_x, tb_y, tb_z, tb_realm )

	var tb_pets := array{};
	foreach tb_mob in ListMobilesNearLocation( tb_who.x, tb_who.y, tb_who.z, 4, tb_who.realm )
		if( tb_mob.isA( POLCLASS_NPC ) )
			if( CInt( GetObjProperty( tb_mob, "master" ) ) == tb_who.serial )
				tb_pets.append( tb_mob );
			endif
		endif
	endforeach
	if( !MoveObjectToLocation( tb_who, tb_x, tb_y, tb_z, tb_realm, MOVEOBJECT_FORCELOCATION ) )
		return 0;
	endif
	foreach tb_mob in tb_pets
		MoveObjectToLocation( tb_mob, tb_x, tb_y, tb_z, tb_realm, MOVEOBJECT_FORCELOCATION );
	endforeach
	return 1;

endfunction

function TB_SendToCenter( tb_who, tb_key )

	var tb_spot := TB_CellMiddle( tb_key, 2, 2 );
	return TB_MoveWithPets( tb_who, tb_spot.x, tb_spot.y, 0, TB_REALM );

endfunction

function TB_SendOut( tb_who )

	return TB_MoveWithPets( tb_who, TB_EXIT_X, TB_EXIT_Y, TB_EXIT_Z, TB_EXIT_REALM );

endfunction
