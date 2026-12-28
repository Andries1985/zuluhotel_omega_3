// lands.inc -- which land a spot of the big Malas map belongs to (2026-12-28).
//
// Tokuno and Ter Mur stand on the Malas map now, next to Malas itself, and there is new land south and east of them.
// All of it is realm "malas", so a script that wants to know the land asks LandAt. The old names stay the names of the lands:
//   malas     x 0 to 2559, y 0 to 2047
//   tokuno    x 2600 to 4047, y 0 to 1447: the old spot, x + 2600
//   termur    x 4088 to 6047, y 0 to 2047, in pieces: see OldSpotToNew
//   newland   everything from y 2048 on, and everything from x 6048 on
//
// Runes, runebooks and treasure maps made before that day still carry the old maps; OldSpotToNew and OldMarksToNew move them on.

use uo;

const LAND_TOKUNO_X := 2600;

// The land of a spot, or the realm itself on every other map.
function LandAt( realm, x, y )

	if( realm != "malas" )
		return realm;
	elseif( y >= 2048 or x >= 6048 )
		return "newland";
	elseif( x >= 4088 )
		return "termur";
	elseif( x >= LAND_TOKUNO_X )
		return "tokuno";
	endif
	return "malas";

endfunction

function LandName( land )

	case( land )
		"britannia":		return "Britannia";
		"ilshenar":			return "Ilshenar";
		"malas":			return "Malas";
		"tokuno":			return "Tokuno";
		"termur":			return "Ter Mur";
		"newland":			return "The New Land";
	endcase
	return "Sosaria";

endfunction

// Turns a spot on the old Tokuno or Ter Mur map into the same spot on the big one. Returns 1 when it changed something.
// A few empty dungeon parts of Ter Mur did not come along; a spot in there becomes the moongate of Royal City.
function OldSpotToNew( byref x, byref y, byref z, byref realm )

	if( realm == "tokuno" )
		x := CInt( x ) + LAND_TOKUNO_X;
		realm := "malas";
		return 1;
	elseif( realm != "termur" )
		return 0;
	endif

	x := CInt( x );
	y := CInt( y );
	realm := "malas";
	// first and last x, first and last y on the old map, and what to add. The small ones first: they lie inside the big ones.
	var land_pieces := array{
		array{ 0, 183, 16, 247, 4088, 1688 },			// Tomb of Kings
		array{ 264, 487, 88, 231, 4048, 1616 },			// Stygian Dragon Hall
		array{ 0, 127, 296, 439, 4416, 1088 },			// Stygian Dragon Lair
		array{ 1016, 1103, 824, 911, 3400, 744 },		// small room
		array{ 768, 855, 896, 959, 3776, 672 },			// Medusa Lair
		array{ 1160, 1199, 848, 887, 3152, 1040 },		// small room
		array{ 832, 871, 2760, 2799, 3560, 0 - 872 },	// small spot north of the cities
		array{ 968, 1255, 936, 1215, 3120, 448 },		// Underworld
		array{ 296, 1223, 2832, 4087, 3792, 0 - 2744 },	// Royal City, Holy City and the land around them
		array{ 64, 1015, 1336, 2239, 4992, 0 - 1248 },	// jungle
		array{ 296, 1095, 40, 967, 4760, 992 } };		// Stygian Abyss
	foreach land_piece in land_pieces
		if( x >= land_piece[1] and x <= land_piece[2] and y >= land_piece[3] and y <= land_piece[4] )
			x := x + land_piece[5];
			y := y + land_piece[6];
			return 1;
		endif
	endforeach
	x := 4643;
	y := 781;
	z := 0 - 38;
	return 1;

endfunction

// The same for the spot kept on a rune, and for every rune in a runebook. Call it before the spot is read.
function OldMarksToNew( land_item )

	var land_realm := GetObjProperty( land_item, "realm" );
	if( land_realm == "tokuno" or land_realm == "termur" )
		var land_x := GetObjProperty( land_item, "x" ), land_y := GetObjProperty( land_item, "y" ), land_z := GetObjProperty( land_item, "z" );
		OldSpotToNew( land_x, land_y, land_z, land_realm );
		SetObjProperty( land_item, "x", land_x );
		SetObjProperty( land_item, "y", land_y );
		SetObjProperty( land_item, "z", land_z );
		SetObjProperty( land_item, "realm", land_realm );
	endif

	var land_defs := GetObjProperty( land_item, "RuneDefs" );
	if( !land_defs )
		return 0;
	endif
	var land_changed := 0, land_i;
	for( land_i := 1; land_i <= land_defs.size(); land_i := land_i + 1 )
		var land_def := land_defs[land_i];
		var def_realm := land_def.torealm;
		if( def_realm == "tokuno" or def_realm == "termur" )
			var def_x := land_def.tox, def_y := land_def.toy, def_z := land_def.toz;
			OldSpotToNew( def_x, def_y, def_z, def_realm );
			land_def.tox := def_x;
			land_def.toy := def_y;
			land_def.toz := def_z;
			land_def.torealm := def_realm;
			land_defs[land_i] := land_def;
			land_changed := 1;
		endif
	endfor
	if( land_changed )
		SetObjProperty( land_item, "RuneDefs", land_defs );
	endif
	return land_changed;

endfunction
