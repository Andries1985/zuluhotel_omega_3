// testbedbuild.inc -- building and removing test bed squares (2026-12-15). Staff only, through .testbed.
//
// What a family is comes from pkg/opt/areaspawner/config/areagroups.cfg: the labels before the "_" are the sections (Ratkin,
// Terathan, RedSolen ...), the groups run from weak to strong, and monsters that are only called up by others are not in them.
// So a reworked family needs nothing here: .testbed remove it and build it again.

use uo;
use os;
use basic;
use cfgfile;
use polsys;

include ":testbed:testbed";
include "include/managers";
include "include/constants/propids";

const TB_SPAWNPOINT      := 0xA300;
const TB_PER_SQUARE      := 24;
const TB_RESPAWN_MINUTES := 10;		// counted from the monster's death (spawnpoint:spawndeath)

// the low wooden fence, 6 high: nothing walks or flies through, arrows and spells pass over it
const TB_FENCE_CORNER := 0x085C;	// south-east corner
const TB_FENCE_EW     := 0x085D;	// north and south sides
const TB_FENCE_NS     := 0x085E;	// west and east sides
const TB_FENCE_POST   := 0x085F;	// north-west corner

// Squares the old city rules do not cover (they ignore the map), in the order they are used. Row 0 is free all along; in rows 1
// and 2 columns 8 and 9 lie on old Minoc. From column 18 on the light rules make it dark.
function TB_SquareOrder()

	var tb_order := array{};
	var tb_col, tb_row;
	for( tb_row := 0; tb_row <= 2; tb_row := tb_row + 1 )
		for( tb_col := 0; tb_col <= 17; tb_col := tb_col + 1 )
			if( !( tb_row > 0 and ( tb_col == 8 or tb_col == 9 ) ) )
				if( tb_row or tb_col )
					tb_order.append( CStr( tb_col ) + "," + CStr( tb_row ) );
				endif
			endif
		endfor
	endfor
	return tb_order;

endfunction

// The next square that is not in use and where nothing else stands, or "".
function TB_FreeSquare()

	var tb_all := TB_Squares();
	foreach tb_key in ( TB_SquareOrder() )
		if( !tb_all.exists( tb_key ) )
			var tb_corner := TB_CornerOf( tb_key );
			var tb_things := ListObjectsInBox( tb_corner.x, tb_corner.y, -128, tb_corner.x + TB_SIZE - 1, tb_corner.y + TB_SIZE - 1, 127, TB_REALM );
			if( !tb_things.size() )
				return tb_key;
			endif
		endif
	endforeach
	return "";

endfunction

// The sections a word stands for: "ratkin" -> { Ratkin }, "broodkin" -> its five peoples. Empty when there is no such family.
function TB_SectionsFor( tb_word )

	tb_word := Lower( tb_word );
	case( tb_word )
		"broodkin":	return array{ "Terathan", "Ophidian", "RedSolen", "BlackSolen", "Naga" };
		"solen":	return array{ "RedSolen", "BlackSolen" };
		"gazer":
		"gazers":	return array{ "Beholder" };
		"demon":
		"demons":	return array{ "Daemon" };
	endcase
	foreach tb_section in ( TB_AllSections() )
		var tb_low := Lower( tb_section );
		if( tb_low == tb_word or tb_low + "s" == tb_word )
			return array{ tb_section };
		endif
	endforeach
	return array{};

endfunction

function TB_AllSections()

	var tb_found := array{};
	foreach tb_group in ( TB_AllGroups() )
		if( !( tb_group.section in tb_found ) )
			tb_found.append( tb_group.section );
		endif
	endforeach
	return tb_found;

endfunction

// Every area group in number order: struct{ section, spawns }.
function TB_AllGroups()

	var tb_cfg := ReadConfigFile( ":areaspawner:areagroups" );
	var tb_numbers := GetConfigIntKeys( tb_cfg );
	tb_numbers.sort();
	var tb_groups := array{};
	foreach tb_number in tb_numbers
		var tb_elem := FindConfigElem( tb_cfg, CInt( tb_number ) );
		var tb_label := CStr( GetConfigString( tb_elem, "label" ) );
		var tb_cut := Find( tb_label, "_", 1 );
		if( tb_cut > 1 )
			tb_label := SubStr( tb_label, 1, tb_cut - 1 );
		endif
		tb_groups.append( struct{ "section" := tb_label, "spawns" := GetConfigStringArray( tb_elem, "spawn" ) } );
	endforeach
	return tb_groups;

endfunction

// The monsters of a section, weak to strong, each once: array of struct{ template, name }.
function TB_MonstersOf( tb_section )

	var tb_npcs := ReadConfigFile( "::npcdesc" );
	var tb_seen := dictionary;
	var tb_list := array{};
	foreach tb_group in ( TB_AllGroups() )
		if( tb_group.section == tb_section )
			var tb_spawns := tb_group.spawns;
			foreach tb_line in tb_spawns
				var tb_words := SplitWords( CStr( tb_line ) );
				var tb_template := tb_words[1];
				var tb_low := Lower( tb_template );
				if( !tb_seen.exists( tb_low ) )
					tb_seen[tb_low] := 1;
					var tb_elem := FindConfigElem( tb_npcs, tb_template );
					if( tb_elem )
						tb_list.append( struct{ "template" := tb_template, "name" := TB_ShortName( CStr( GetConfigString( tb_elem, "Name" ) ), tb_template ) } );
					endif
				endif
			endforeach
		endif
	endforeach
	return tb_list;

endfunction

// "a Ratman Warrior" -> "Ratman Warrior". A personal name ("<random> ...") says nothing, so then the template's.
function TB_ShortName( tb_name, tb_template )

	if( Find( tb_name, "<", 1 ) or tb_name == "" )
		return tb_template;
	endif
	var tb_low := Lower( tb_name );
	foreach tb_article in ( array{ "a ", "an ", "the " } )
		var tb_len := Len( tb_article );
		if( Len( tb_name ) > tb_len )
			if( SubStr( tb_low, 1, tb_len ) == tb_article )
				return SubStr( tb_name, tb_len + 1, Len( tb_name ) - tb_len );
			endif
		endif
	endforeach
	return tb_name;

endfunction

// ---------------------------------------------------------------------------------------------------- placing things

function TB_Place( tb_objtype, tb_x, tb_y, tb_kind, tb_name := "" )

	var tb_item := CreateItemAtLocation( tb_x, tb_y, 0, tb_objtype, 1, TB_REALM );
	if( !tb_item )
		return 0;
	endif
	tb_item.movable := 0;
	tb_item.decayat := 0;
	SetObjProperty( tb_item, "TestBed", tb_kind );
	if( tb_name != "" )
		SetName( tb_item, tb_name );
	endif
	return tb_item;

endfunction

function TB_PlaceGate( tb_objtype, tb_x, tb_y, tb_kind, tb_name, tb_to_x, tb_to_y, tb_to_z := 0, tb_to_realm := TB_REALM )

	var tb_gate := TB_Place( tb_objtype, tb_x, tb_y, tb_kind, tb_name );
	if( !tb_gate )
		return 0;
	endif
	SetObjProperty( tb_gate, "DestX", tb_to_x );
	SetObjProperty( tb_gate, "DestY", tb_to_y );
	SetObjProperty( tb_gate, "DestZ", tb_to_z );
	SetObjProperty( tb_gate, "DestRealm", tb_to_realm );
	return tb_gate;

endfunction

// A spawnpoint that is complete the moment it exists, as decoratefacets makes them: its settings travel on the item descriptor,
// and DecorateFacetsStatic tells the spawnpoint manager not to put its own in their place.
function TB_PlaceSpawnpoint( tb_template, tb_x, tb_y, tb_kind, tb_spread, tb_wander, tb_minutes )

	var tb_desc := GetItemDescriptor( TB_SPAWNPOINT );
	tb_desc.Movable := 0;
	tb_desc.CProps.Insert( PROPID_SPAWNPOINT_SETTING, array{ "NPC", tb_template, 1, tb_spread, tb_wander, tb_minutes, 0, 0, 1, 0, 0, 0, 0, "Test bed", 0 } );
	tb_desc.CProps.Insert( "DecorateFacetsStatic", 1 );
	tb_desc.CProps.Insert( "TestBed", tb_kind );
	return CreateItemAtLocation( tb_x, tb_y, 0, tb_desc, 1, TB_REALM );

endfunction

// The healer, the banker and the shops, 13 tiles south of the middle.
function TB_PlaceServices( tb_mx, tb_my )

	var tb_people := array{ "healer", "Banker", "mage", "alchemist", "bowyer", "provisioner", "AnimalTrainer" };
	foreach tb_person in tb_people
		TB_PlaceSpawnpoint( tb_person, tb_mx + ( _tb_person_iter - 4 ) * 4, tb_my + 13, "service", 0, 1, 1 );
	endforeach

endfunction

// One pen: the fence, the monster, a pad in, a pad out, and the gate back to the center. Returns its record.
function TB_PlacePen( tb_key, tb_col, tb_row, tb_monster )

	var tb_mid := TB_CellMiddle( tb_key, tb_col, tb_row );
	var tb_hub := TB_CellMiddle( tb_key, 2, 2 );
	var tb_x0 := tb_mid.x - TB_PEN_LOW - 1, tb_x1 := tb_mid.x + TB_PEN_HIGH + 1;
	var tb_y0 := tb_mid.y - TB_PEN_LOW - 1, tb_y1 := tb_mid.y + TB_PEN_HIGH + 1;

	var tb_n;
	for( tb_n := tb_x0 + 1; tb_n <= tb_x1; tb_n := tb_n + 1 )
		TB_Place( TB_FENCE_EW, tb_n, tb_y0, "fence" );
		if( tb_n < tb_x1 )
			TB_Place( TB_FENCE_EW, tb_n, tb_y1, "fence" );
		endif
	endfor
	for( tb_n := tb_y0 + 1; tb_n <= tb_y1; tb_n := tb_n + 1 )
		TB_Place( TB_FENCE_NS, tb_x0, tb_n, "fence" );
		if( tb_n < tb_y1 )
			TB_Place( TB_FENCE_NS, tb_x1, tb_n, "fence" );
		endif
	endfor
	TB_Place( TB_FENCE_POST, tb_x0, tb_y0, "fence" );
	TB_Place( TB_FENCE_CORNER, tb_x1, tb_y1, "fence" );

	TB_PlaceGate( TB_PAD, tb_mid.x, tb_y1 + 2, "pad", "Into the pen: " + tb_monster.name, tb_mid.x + 3, tb_mid.y + 5 );
	TB_PlaceGate( TB_PAD, tb_mid.x, tb_mid.y + TB_PEN_HIGH, "pad", "Out of the pen", tb_mid.x, tb_y1 + 4 );
	TB_PlaceGate( TB_GATE, tb_mid.x + 3, tb_y1 + 4, "gate", "Back to the center", tb_hub.x, tb_hub.y );

	var tb_point := TB_PlaceSpawnpoint( tb_monster.template, tb_mid.x, tb_mid.y, "pen", 3, 5, TB_RESPAWN_MINUTES );
	return struct{ "template" := tb_monster.template, "name" := tb_monster.name, "col" := tb_col, "row" := tb_row, "point" := CInt( tb_point.serial ) };

endfunction

// The spot outside a pen where its gate and .testbed <monster> bring you: 4 tiles south of the fence.
function TB_PenSpot( tb_key, tb_pen )

	var tb_mid := TB_CellMiddle( tb_key, tb_pen.col, tb_pen.row );
	return struct{ "x" := tb_mid.x, "y" := tb_mid.y + TB_PEN_HIGH + 5 };

endfunction

// ---------------------------------------------------------------------------------------------------- whole squares

// Writes one square into the list. Read again each time: the list may have changed while this script was placing things.
function TB_Note( tb_key, tb_square )

	var tb_all := TB_Squares();
	tb_all[tb_key] := tb_square;
	SetGlobalProperty( TB_GPROP, tb_all );

endfunction

// Builds one square with up to 24 monsters. Returns its key, or "" when no square is free.
function TB_BuildSquare( tb_family, tb_label, tb_monsters )

	var tb_key := TB_FreeSquare();
	if( tb_key == "" )
		return "";
	endif
	// noted first, so that .testbed remove can clear up after a build that was cut short
	TB_Note( tb_key, struct{ "family" := tb_family, "label" := tb_label, "pens" := array{} } );

	var tb_hub := TB_CellMiddle( tb_key, 2, 2 );
	TB_PlaceServices( tb_hub.x, tb_hub.y );
	var tb_pens := array{};
	var tb_cell := 0;
	foreach tb_monster in tb_monsters
		if( tb_cell == 12 )
			tb_cell := 13;	// the center itself
		endif
		var tb_col := tb_cell % 5;
		var tb_row := CInt( tb_cell / 5 );
		tb_cell := tb_cell + 1;
		var tb_pen := TB_PlacePen( tb_key, tb_col, tb_row, tb_monster );
		tb_pens.append( tb_pen );
		// the gates in the center stand like the pens around it
		var tb_spot := TB_PenSpot( tb_key, tb_pen );
		TB_PlaceGate( TB_GATE, tb_hub.x + ( tb_col - 2 ) * 4, tb_hub.y + ( tb_row - 2 ) * 4, "gate", tb_monster.name, tb_spot.x, tb_spot.y );
		SleepMS( 20 );
	endforeach

	TB_Note( tb_key, struct{ "family" := tb_family, "label" := tb_label, "pens" := tb_pens } );
	return tb_key;

endfunction

// Builds every square of a family. Returns struct{ squares, monsters, missing }.
function TB_BuildFamily( tb_family, tb_sections )

	TB_BuildLobby();
	var tb_done := struct{ "squares" := 0, "monsters" := 0, "missing" := 0 };
	foreach tb_section in tb_sections
		var tb_monsters := TB_MonstersOf( tb_section );
		var tb_count := CInt( ( tb_monsters.size() + TB_PER_SQUARE - 1 ) / TB_PER_SQUARE );
		var tb_part;
		for( tb_part := 1; tb_part <= tb_count; tb_part := tb_part + 1 )
			var tb_some := array{};
			var tb_n;
			for( tb_n := ( tb_part - 1 ) * TB_PER_SQUARE + 1; tb_n <= tb_part * TB_PER_SQUARE; tb_n := tb_n + 1 )
				if( tb_n <= tb_monsters.size() )
					tb_some.append( tb_monsters[tb_n] );
				endif
			endfor
			var tb_label := TB_SectionName( tb_section );
			if( tb_count > 1 )
				tb_label := tb_label + " " + tb_part;
			endif
			if( TB_BuildSquare( tb_family, tb_label, tb_some ) == "" )
				tb_done.missing := tb_done.missing + tb_some.size();
			else
				tb_done.squares := tb_done.squares + 1;
				tb_done.monsters := tb_done.monsters + tb_some.size();
			endif
		endfor
	endforeach
	TB_PlaceCenterGates();
	return tb_done;

endfunction

function TB_SectionName( tb_section )

	case( tb_section )
		"RedSolen":	return "Red Solen";
		"BlackSolen":	return "Black Solen";
		"Beholder":	return "Gazers";
	endcase
	return tb_section;

endfunction

// The main center, once.
function TB_BuildLobby()

	var tb_all := TB_Squares();
	if( tb_all.exists( TB_LOBBY ) )
		return 0;
	endif
	TB_Note( TB_LOBBY, struct{ "family" := "lobby", "label" := "Main center", "pens" := array{} } );
	var tb_mid := TB_CellMiddle( TB_LOBBY, 2, 2 );
	TB_PlaceServices( tb_mid.x, tb_mid.y );
	TB_PlaceGate( TB_GATE, tb_mid.x, tb_mid.y + 6, "gate", "To Shandalaar", TB_EXIT_X, TB_EXIT_Y, TB_EXIT_Z, TB_EXIT_REALM );
	return 1;

endfunction

// The gates between the squares, all new: in the main center one to every square, in rows of 9 north of where you arrive; in
// each square one to the main center and one to every other square of its family.
function TB_PlaceCenterGates()

	var tb_all := TB_Squares();
	var tb_used := array{};
	foreach tb_key in ( TB_SquareOrder() )
		if( tb_all.exists( tb_key ) )
			tb_used.append( tb_key );
		endif
	endforeach
	var tb_lobby := TB_CellMiddle( TB_LOBBY, 2, 2 );

	TB_ClearKind( TB_LOBBY, "link" );
	foreach tb_key in tb_used
		var tb_there := TB_CellMiddle( tb_key, 2, 2 );
		var tb_n := _tb_key_iter - 1;
		var tb_square := tb_all[tb_key];
		TB_PlaceGate( TB_GATE, tb_lobby.x + ( tb_n % 9 - 4 ) * 4, tb_lobby.y - 4 - CInt( tb_n / 9 ) * 4, "link", tb_square.label, tb_there.x, tb_there.y );
	endforeach

	foreach tb_key in tb_used
		TB_ClearKind( tb_key, "link" );
		var tb_mid := TB_CellMiddle( tb_key, 2, 2 );
		var tb_square := tb_all[tb_key];
		TB_PlaceGate( TB_GATE, tb_mid.x - 4, tb_mid.y - 12, "link", "Main center", tb_lobby.x, tb_lobby.y );
		var tb_step := 0;
		foreach tb_other_key in tb_used
			var tb_other := tb_all[tb_other_key];
			if( tb_other_key != tb_key and tb_other.family == tb_square.family and tb_step < 8 )
				var tb_there := TB_CellMiddle( tb_other_key, 2, 2 );
				// four to the east of it, then a second row behind those
				TB_PlaceGate( TB_GATE, tb_mid.x + ( tb_step % 4 ) * 4, tb_mid.y - 12 - CInt( tb_step / 4 ) * 4, "link", tb_other.label, tb_there.x, tb_there.y );
				tb_step := tb_step + 1;
			endif
		endforeach
	endforeach
	return tb_used.size();

endfunction

function TB_ClearKind( tb_key, tb_kind )

	var tb_corner := TB_CornerOf( tb_key );
	foreach tb_item in ListItemsInBoxOfObjType( TB_GATE, tb_corner.x, tb_corner.y, -128, tb_corner.x + TB_SIZE - 1, tb_corner.y + TB_SIZE - 1, 127, TB_REALM )
		if( GetObjProperty( tb_item, "TestBed" ) == tb_kind )
			DestroyItem( tb_item );
		endif
	endforeach

endfunction

// Takes a square away with everything the test bed put there, and sends its visitors to the main center (or home).
function TB_ClearSquare( tb_key )

	var tb_corner := TB_CornerOf( tb_key );
	var tb_x1 := tb_corner.x + TB_SIZE - 1, tb_y1 := tb_corner.y + TB_SIZE - 1;

	foreach tb_mob in ListMobilesInBox( tb_corner.x, tb_corner.y, -128, tb_x1, tb_y1, 127, TB_REALM )
		if( !tb_mob.isA( POLCLASS_NPC ) )
			SendSysMessage( tb_mob, "This part of the test bed is being removed.", color := 33 );
			if( tb_key == TB_LOBBY )
				TB_SendOut( tb_mob );
			else
				TB_SendToCenter( tb_mob, TB_LOBBY );
			endif
		endif
	endforeach

	// the spawnpoints first: the manager takes their monsters along
	foreach tb_item in ListItemsInBoxOfObjType( TB_SPAWNPOINT, tb_corner.x, tb_corner.y, -128, tb_x1, tb_y1, 127, TB_REALM )
		if( GetObjProperty( tb_item, "TestBed" ) )
			SendSpawnPointEvent( EVID_SPAWNPOINT_DESTROYED, tb_item );
		endif
		SleepMS( 5 );
	endforeach
	foreach tb_thing in ListObjectsInBox( tb_corner.x, tb_corner.y, -128, tb_x1, tb_y1, 127, TB_REALM )
		if( tb_thing.isA( POLCLASS_ITEM ) )
			if( GetObjProperty( tb_thing, "TestBed" ) )
				DestroyItem( tb_thing );
			endif
		elseif( tb_thing.isA( POLCLASS_NPC ) )
			if( !GetObjProperty( tb_thing, "master" ) and tb_thing.script != "tamed" )
				SetObjProperty( tb_thing, "guardkill", 1 );	// called up by a monster that is gone
				RevokePrivilege( tb_thing, "invul" );
				tb_thing.kill();
			endif
		endif
	endforeach

	var tb_all := TB_Squares();
	tb_all.erase( tb_key );
	SetGlobalProperty( TB_GPROP, tb_all );

endfunction

// Removes every square of a family. Returns how many.
function TB_RemoveFamily( tb_family )

	var tb_removed := 0;
	var tb_all := TB_Squares();
	foreach tb_key in ( tb_all.keys() )
		var tb_square := tb_all[tb_key];
		if( tb_square.family == tb_family )
			TB_ClearSquare( tb_key );
			tb_removed := tb_removed + 1;
		endif
	endforeach
	if( tb_removed )
		TB_PlaceCenterGates();
	endif
	return tb_removed;

endfunction

// The pen of the cell somebody stands in, or 0.
function TB_PenAround( tb_who )

	var tb_key := TB_SquareOf( tb_who );
	if( tb_key == "" )
		return 0;
	endif
	var tb_corner := TB_CornerOf( tb_key );
	var tb_col := CInt( ( tb_who.x - tb_corner.x ) / TB_CELL );
	var tb_row := CInt( ( tb_who.y - tb_corner.y ) / TB_CELL );
	var tb_all := TB_Squares();
	var tb_square := tb_all[tb_key];
	var tb_pens := tb_square.pens;
	foreach tb_pen in tb_pens
		if( tb_pen.col == tb_col and tb_pen.row == tb_row )
			return tb_pen;
		endif
	endforeach
	return 0;

endfunction

// A fresh monster in this pen, now. Whatever lives in it goes first, without loot.
function TB_RespawnPen( tb_pen )

	var tb_point := SystemFindObjectBySerial( CInt( tb_pen.point ) );
	if( !tb_point )
		return 0;
	endif
	var tb_serials := GetObjProperty( tb_point, PROPID_SPAWNPOINT_SPAWNED_OBJECTS );
	if( TypeOf( tb_serials ) == "Array" )
		foreach tb_serial in tb_serials
			var tb_mob := SystemFindObjectBySerial( CInt( tb_serial ) );
			if( tb_mob )
				SetObjProperty( tb_mob, "guardkill", 1 );
				tb_mob.kill();
			endif
		endforeach
		Sleep( 2 );	// its death takes it off the spawnpoint's list and starts the ten minutes
	endif
	EraseObjProperty( tb_point, PROPID_SPAWNPOINT_NEXT_SPAWNING );
	Start_Script( ":spawnpoint:checkpoint", tb_point );
	return 1;

endfunction
