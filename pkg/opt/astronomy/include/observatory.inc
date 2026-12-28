// observatory.inc -- the public observatory: a marble house with the astronomer and the book of stars on the ground floor, the
// big telescope on the top floor, and coloured lamps (2026-12-28). There is one of it. The spots and the pieces of the house and the telescope are in config/observatory.cfg. Everything of it carries the CProp
// "Observatory"; the global property AstroObservatory holds the serials.
use uo;
use os;
use basic;
use cfgfile;

include ":astronomy:include/astro";

const AST_OBS_PROP     := "AstroObservatory";
const AST_OBS_TEMPLATE := ":astronomy:astronomer";
const AST_OBS_PIECE    := 0x305E3;
const AST_OBS_STAND    := 0xA588;	// the book on a golden dragon; the pages turn by themselves
const AST_OBS_LAMP     := 0x305E4;
const AST_OBS_MARBLE   := 0x305E5;

// What stands there now.
function AST_ObservatoryParts()

	var ast_parts := array{};
	var ast_serials := GetGlobalProperty( AST_OBS_PROP );
	if( TypeOf( ast_serials ) != "Array" )
		return ast_parts;
	endif
	foreach ast_serial in ast_serials
		var ast_thing := SystemFindObjectBySerial( ast_serial );
		if( ast_thing )
			if( GetObjProperty( ast_thing, "Observatory" ) )
				ast_parts.append( ast_thing );
			endif
		endif
	endforeach
	return ast_parts;

endfunction

// Takes it all away. Returns how many things that were.
function AST_RemoveObservatory()

	var ast_gone := 0;
	var ast_parts := AST_ObservatoryParts();
	foreach ast_thing in ast_parts
		if( ast_thing.isa( POLCLASS_NPC ) )
			SetObjProperty( ast_thing, "guardkill", 1 );
			RevokePrivilege( ast_thing, "invul" );
			ast_thing.kill();
			ast_gone := ast_gone + 1;
		elseif( DestroyItem( ast_thing ) )
			ast_gone := ast_gone + 1;
		endif
	endforeach
	EraseGlobalProperty( AST_OBS_PROP );
	return ast_gone;

endfunction

function AST_SpotOf( ast_line, ast_realm )

	var ast_bits := SplitWords( ast_line );
	return struct{ x := CInt( ast_bits[1] ), y := CInt( ast_bits[2] ), z := CInt( ast_bits[3] ), realm := ast_realm };

endfunction

// The spots of config/observatory.cfg: struct{ house, scope, book, npc, lamps }, or 0. house is 0 without a House line.
function AST_ObservatoryPlan()

	var ast_elem := FindConfigElem( ReadConfigFile( ":astronomy:observatory" ), "Place" );
	if( !ast_elem )
		return 0;
	endif
	var ast_realm := GetConfigString( ast_elem, "Realm" );
	var ast_lamps := array{};
	var ast_lines := GetConfigStringArray( ast_elem, "Lamp" );
	foreach ast_line in ast_lines
		var ast_lamp_bits := SplitWords( ast_line );
		ast_lamps.append( struct{ picture := CInt( ast_lamp_bits[1] ), x := CInt( ast_lamp_bits[2] ), y := CInt( ast_lamp_bits[3] ), z := CInt( ast_lamp_bits[4] ), realm := ast_realm } );
	endforeach
	var ast_house := 0, ast_house_line := GetConfigString( ast_elem, "House" );
	if( TypeOf( ast_house_line ) == "String" )
		ast_house := AST_SpotOf( ast_house_line, ast_realm );
	endif
	return struct{ house := ast_house, scope := AST_SpotOf( GetConfigString( ast_elem, "Telescope" ), ast_realm ), book := AST_SpotOf( GetConfigString( ast_elem, "Book" ), ast_realm ),
		npc := AST_SpotOf( GetConfigString( ast_elem, "Astronomer" ), ast_realm ), lamps := ast_lamps };

endfunction

// Puts one thing down and writes its serial in ast_serials. Returns the item, or 0.
function AST_PlaceItem( ast_objtype, ast_spot, ast_z, byref ast_serials )

	var ast_new := CreateItemAtLocation( ast_spot.x, ast_spot.y, ast_z, ast_objtype, 1, ast_spot.realm );
	if( !ast_new )
		Print( "astronomy: could not place " + Hex( ast_objtype ) + " at " + ast_spot.x + " " + ast_spot.y + ": " + ast_new.errortext );
		return 0;
	endif
	ast_new.movable := 0;
	ast_new.decayat := 0;
	SetObjProperty( ast_new, "Observatory", 1 );
	ast_serials.append( ast_new.serial );
	return ast_new;

endfunction

// The engine takes the colour of a lamp's light from its picture, but loses it when the world is loaded. Setting the picture again
// brings it back; makesky.src does this at every start.
function AST_RelightLamps()

	var ast_parts := AST_ObservatoryParts();
	foreach ast_thing in ast_parts
		if( ast_thing.objtype == AST_OBS_LAMP )
			ast_thing.graphic := ast_thing.graphic;
		endif
	endforeach
	return 1;

endfunction

// The house: every Part line of the config is a picture and the rectangle it fills. Returns how many pieces it has.
function AST_PlaceHouse( ast_house, byref ast_serials )

	var ast_count := 0;
	var ast_parts := GetConfigStringArray( FindConfigElem( ReadConfigFile( ":astronomy:observatory" ), "House" ), "Part" );
	foreach ast_part_line in ast_parts
		var ast_bits := SplitWords( ast_part_line );
		var ast_picture := CInt( ast_bits[1] ), ast_z := ast_house.z + CInt( ast_bits[4] ), ast_east, ast_south;
		for( ast_east := 0; ast_east < CInt( ast_bits[5] ); ast_east := ast_east + 1 )
			for( ast_south := 0; ast_south < CInt( ast_bits[6] ); ast_south := ast_south + 1 )
				var ast_tile := struct{ x := ast_house.x + CInt( ast_bits[2] ) + ast_east, y := ast_house.y + CInt( ast_bits[3] ) + ast_south, realm := ast_house.realm };
				var ast_piece := AST_PlaceItem( AST_OBS_MARBLE, ast_tile, ast_z, ast_serials );
				if( ast_piece )
					ast_piece.graphic := ast_picture;
				endif
				ast_count := ast_count + 1;
			endfor
		endfor
	endforeach
	return ast_count;

endfunction

// Puts a new one there, after the old one is gone. The house goes first, everything else stands on its floor. Returns struct{ done, wanted }.
function AST_PlaceObservatory( ast_plan )

	AST_RemoveObservatory();
	var ast_serials := array{}, ast_wanted := 2;	// book, astronomer
	if( ast_plan.house )
		ast_wanted := ast_wanted + AST_PlaceHouse( ast_plan.house, ast_serials );
	endif

	var ast_pieces := GetConfigStringArray( FindConfigElem( ReadConfigFile( ":astronomy:observatory" ), "Telescope" ), "Piece" );
	foreach ast_piece in ast_pieces
		var ast_bits := SplitWords( ast_piece );
		var ast_spot := struct{ x := ast_plan.scope.x + CInt( ast_bits[2] ), y := ast_plan.scope.y + CInt( ast_bits[3] ), realm := ast_plan.scope.realm };
		var ast_part := AST_PlaceItem( AST_OBS_PIECE, ast_spot, ast_plan.scope.z, ast_serials );
		if( ast_part )
			ast_part.graphic := CInt( ast_bits[1] );
		endif
		ast_wanted := ast_wanted + 1;
	endforeach

	var ast_book_item := AST_PlaceItem( AST_OT_BOOK, ast_plan.book, ast_plan.book.z, ast_serials );
	if( ast_book_item )
		ast_book_item.graphic := AST_OBS_STAND;
	endif
	var ast_lamps := ast_plan.lamps;
	foreach ast_lamp in ast_lamps
		var ast_post := AST_PlaceItem( AST_OBS_LAMP, ast_lamp, ast_lamp.z, ast_serials );
		if( ast_post )
			ast_post.graphic := ast_lamp.picture;
		endif
		ast_wanted := ast_wanted + 1;
	endforeach

	var ast_npc := CreateNpcFromTemplate( AST_OBS_TEMPLATE, ast_plan.npc.x, ast_plan.npc.y, ast_plan.npc.z, 0, ast_plan.npc.realm, 1 );
	if( ast_npc )
		SetObjProperty( ast_npc, "Observatory", 1 );
		ast_serials.append( ast_npc.serial );
	else
		Print( "astronomy: could not create the astronomer: " + ast_npc.errortext );
	endif
	SetGlobalProperty( AST_OBS_PROP, ast_serials );
	return struct{ done := ast_serials.size(), wanted := ast_wanted };

endfunction
