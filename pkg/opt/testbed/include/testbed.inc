// testbed.inc -- the NPC test bed on the britannia map (2026-12-15): where things are, and travel.
// What is allowed there (safe, no PK, no looting, no marking, forbidden) is set with .areas britannia: "Test Bed 1" and so on in
// pkg/opt/areas/areas.cfg, the same squares and centers as regions of type City in regions/regions.cfg.
//
// That map is empty: squares of 226 x 226 grass with 49 tiles of blocking void between them. Square 0,0 is the main center with
// the healer, the banker, the innkeeper, the shops and the gate to Shandalaar. 2026-12-17: every family square has a small center at
// its entry (healer, innkeeper, white ring to the main center); the family moongates are gone, the .testbed window travels instead.
// 2026-12-22 (layout 3): the slay types share the squares, each starting on a row of its own. Two kinds of square: ordinary monsters in
// 9 rows of 19 pens of 10 x 10, 171 in all, and bosses in 8 rows of 14 pens of 14 x 14, every other one empty. A pen's north, west and
// east sides are iron bars 20 high, which nothing sees, shoots or casts through; its south side is a fence 6 high. The bars run on
// for 8 tiles south of the fence, so the spot in front of a pen is a booth that only its own monster can see into. South of the
// booths is a walkway of 3 tiles, and along the west side of the square a lane that joins all walkways.
//
// Global property TestBedSquares: dictionary "column,row" -> struct{ family, label, layout, small, rows, pens }. rows: dictionary "row" ->
// struct{ family, sections }, whose row of pens it is (family is the word it was built with). pens: array of struct{ template, name, boss,
// col, row, point, spotx, spoty }. The champion squares have arena, family and sections instead of rows. A square without layout 3 is from
// before 2026-12-22: remove it. Everything placed carries CProp TestBed (its kind).

use uo;
use os;
use basic;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg

const TB_REALM       := "britannia";
const TB_FIRST       := 25;		// first grass tile of square 0
const TB_PITCH       := 275;	// from one square to the next
const TB_SIZE        := 226;
const TB_LAYOUT      := 3;
const TB_CENTER      := 112;	// the middle of a square, from its corner
const TB_STALL_X     := 12;		// the west wall of column 0, from the corner of the square
const TB_BOOTH       := 8;		// how far the side walls run on past the fence
const TB_ENTRY_X     := 6;		// where you arrive in a square: the lane, beside the walkway of the southern row
const TB_ENTRY_Y     := 219;
const TB_LOBBY       := "0,0";

const TB_GATE        := 0x4000D7;
const TB_PAD         := 0x4000D8;

const TB_GATE_RING   := 0x33DF;	// the ring portal, for every way back to the main center
const TB_HUE_RING    := 1153;	// white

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

// The measures of one kind of square: pens side by side, rows, the size of a stall (north wall, pen, fence, booth 8, walkway 3), the north
// wall of row 0 from the corner, and half a pen: its inside reaches from the middle -half to +half-1.
function TB_Measures( tb_small )

	if( tb_small )
		return struct{ "cols" := 19, "rows" := 9, "stallw" := 11, "stallh" := 23, "top" := 14, "half" := 5 };
	endif
	return struct{ "cols" := 14, "rows" := 8, "stallw" := 15, "stallh" := 27, "top" := 5, "half" := 7 };

endfunction

// The middle tile of a pen. Columns from 0 in the west, rows from 0 in the north.
function TB_PenMiddle( tb_key, tb_small, tb_col, tb_row )

	var tb_corner := TB_CornerOf( tb_key ), tb_size := TB_Measures( tb_small );
	return struct{ "x" := tb_corner.x + TB_STALL_X + tb_col * tb_size.stallw + tb_size.half + 1, "y" := tb_corner.y + tb_size.top + tb_row * tb_size.stallh + tb_size.half + 1, "half" := tb_size.half };

endfunction

// The pen whose stall (pen, booth and the walkway in front) holds this spot: struct{ col, row }, or 0 in the lane and at the edge.
function TB_StallAt( tb_key, tb_small, tb_x, tb_y )

	var tb_corner := TB_CornerOf( tb_key ), tb_size := TB_Measures( tb_small );
	var tb_dx := CInt( tb_x ) - tb_corner.x - TB_STALL_X, tb_dy := CInt( tb_y ) - tb_corner.y - tb_size.top;
	if( tb_dx < 0 or tb_dy < 0 or tb_dx >= tb_size.cols * tb_size.stallw or tb_dy >= tb_size.rows * tb_size.stallh )
		return 0;
	endif
	return struct{ "col" := CInt( tb_dx / tb_size.stallw ), "row" := CInt( tb_dy / tb_size.stallh ) };

endfunction

// The spot in the lane beside the walkway of a row: where Go of a slay type brings you.
function TB_RowSpot( tb_key, tb_small, tb_row )

	var tb_corner := TB_CornerOf( tb_key ), tb_size := TB_Measures( tb_small );
	return struct{ "x" := tb_corner.x + TB_ENTRY_X, "y" := tb_corner.y + tb_size.top + ( tb_row + 1 ) * tb_size.stallh - 2 };

endfunction

// Who has what in a square: array of struct{ family, sections, row }. A champion square is one part with row -1, as in its pens.
function TB_PartsOf( tb_square )

	var tb_parts := array{};
	if( tb_square.arena )
		tb_parts.append( struct{ "family" := tb_square.family, "sections" := tb_square.sections, "row" := -1 } );
		return tb_parts;
	endif
	var tb_rows := tb_square.rows;
	if( TypeOf( tb_rows ) != "Dictionary" )
		return tb_parts;	// the main center, or built before layout 3
	endif
	foreach tb_name in ( tb_rows.keys() )
		var tb_owner := tb_rows[tb_name];
		tb_parts.append( struct{ "family" := tb_owner.family, "sections" := tb_owner.sections, "row" := CInt( tb_name ) } );
	endforeach
	return tb_parts;

endfunction

// Where you arrive: the middle of the main center, or the south-west entry of a family square.
function TB_EntryOf( tb_key )

	var tb_corner := TB_CornerOf( tb_key );
	if( tb_key == TB_LOBBY )
		return struct{ "x" := tb_corner.x + TB_CENTER, "y" := tb_corner.y + TB_CENTER };
	endif
	return struct{ "x" := tb_corner.x + TB_ENTRY_X, "y" := tb_corner.y + TB_ENTRY_Y };

endfunction

// The spot in the booth where the menu, .testbed <monster> and the pad out of the pen bring you: 4 tiles south of the fence.
function TB_PenSpot( tb_pen )

	return struct{ "x" := CInt( tb_pen.spotx ), "y" := CInt( tb_pen.spoty ) };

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

// Every way back to the main center is a white ring (2026-12-17). The gate to Shandalaar stays the blue moongate of itemdesc.cfg.
function TB_PaintGate( tb_gate )

	if( tb_gate.objtype != TB_GATE or GetObjProperty( tb_gate, "DestRealm" ) != TB_REALM )
		return 0;
	endif
	if( TB_KeyAt( CInt( GetObjProperty( tb_gate, "DestX" ) ), CInt( GetObjProperty( tb_gate, "DestY" ) ) ) != TB_LOBBY )
		return 0;
	endif
	tb_gate.graphic := TB_GATE_RING;
	tb_gate.color := TB_HUE_RING;
	return 1;

endfunction

// "Orc" for CProp Type sOrc in npcdesc.cfg, or "".
function TB_SlayTypeOf( tb_template )

	var tb_elem := NpcDescElem( CStr( tb_template ) );
	foreach tb_line in ( GetConfigStringArray( tb_elem, "CProp" ) )
		var tb_words := SplitWords( tb_line );
		if( tb_words.size() >= 2 )
			if( tb_words[1] == "Type" )
				return SubStr( tb_words[2], 2, Len( tb_words[2] ) - 1 );
			endif
		endif
	endforeach
	return "";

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

function TB_SendToCenter( tb_who )

	var tb_spot := TB_EntryOf( TB_LOBBY );
	return TB_MoveWithPets( tb_who, tb_spot.x, tb_spot.y, 0, TB_REALM );

endfunction

function TB_SendOut( tb_who )

	return TB_MoveWithPets( tb_who, TB_EXIT_X, TB_EXIT_Y, TB_EXIT_Z, TB_EXIT_REALM );

endfunction
