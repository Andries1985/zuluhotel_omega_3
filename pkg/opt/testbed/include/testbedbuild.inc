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

include "include/npcdescnames";	// 2026-12-25: NpcDescElem and NpcDescNames, the NPCs of every npcdesc.cfg
include ":testbed:testbed";
include "include/managers";
include "include/constants/propids";

const TB_SPAWNPOINT      := 0xA300;
const TB_RESPAWN_MINUTES := 5;		// counted from the monster's death (spawnpoint:spawndeath)

// the low wooden fence, 6 high: nothing walks or flies through, arrows and spells pass over it
const TB_FENCE_EW := 0x085D;
// iron bars, 20 high: they block sight for the server, yet you can look through them (the fence of .testarena)
const TB_BARS_EW  := 0x0823;	// north sides
const TB_BARS_NS  := 0x0821;	// west and east sides

// 2026-12-17: champion arenas, 4 to a square in 2 x 2, each 40 x 40 inside, walled all round with the bars, 65 tiles apart
const TB_ARENA_HALF := 20;		// the inside reaches from the middle -20 to +19
const TB_ARENA_NEAR := 60;		// the middle of the first arena, from the corner of the square
const TB_ARENA_FAR  := 165;		// the middle of the second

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
	// 2026-12-17: a slay type first, as the designers group them: "orc" = orcs, goblins, kobolds and minotaurs together
	var tb_type := TB_TypeOfWord( tb_word );
	if( tb_type != "" )
		var tb_types := TB_SectionTypes();
		var tb_typed := array{};
		foreach tb_section in ( TB_AllSections() )
			if( tb_types[tb_section] == tb_type )
				tb_typed.append( tb_section );
			endif
		endforeach
		return tb_typed;
	endif
	// one part of a slay type; a clan's own name works too (.testbed build pitforge)
	case( tb_word )
		"solen":	return array{ "RedSolen", "BlackSolen" };
		"orcclans":	return array{ "Bloodspike", "Mirefang", "Whitepelt", "Sandjaw", "Fangbreaker", "Gravechant", "Redmask", "Pitforge", "Marrowmaw", "OrcKing" };
		"goblin":
		"goblins":	return array{ "Gutterknife", "Sootfinger", "Howlpack", "Rotcap", "GoblinMother" };
		"kobold":
		"kobolds":	return array{ "Deepdelve", "Rattletrap", "RidgeRiders", "Wyrmsworn", "KoboldVoice" };
		"minotaur":
		"minotaurs":	return array{ "Mazewarden", "Bronzehorn", "Bloodmad", "Asterion" };
		"gazer":
		"gazers":	return array{ "Beholder" };
		"demon":
		"demons":	return array{ "Daemon" };
		// 2026-12-17: every template with CProp Type sChampion, in arenas (TB_BuildArenas)
		"champion":
		"champions":	return array{ "Champion" };
	endcase

	foreach tb_section in ( TB_AllSections() )
		var tb_low := Lower( tb_section );
		if( tb_low == tb_word or tb_low + "s" == tb_word )
			return array{ tb_section };
		endif
	endforeach
	return array{};

endfunction

// 2026-12-17: the slay type of every section: the most common CProp Type of its monsters in npcdesc.cfg (a section without one keeps
// its own name). Worked out once per script: the window asks often.
var tb_section_types := 0;

function TB_SectionTypes()

	if( TypeOf( tb_section_types ) == "Dictionary" )
		return tb_section_types;
	endif
	var tb_counts := dictionary;	// "section|type" -> how many monsters
	var tb_order := array{};
	foreach tb_group in ( TB_AllGroups() )
		var tb_section := tb_group.section;
		if( !( tb_section in tb_order ) )
			tb_order.append( tb_section );
		endif
		var tb_spawns := tb_group.spawns;
		foreach tb_line in tb_spawns
			var tb_words := SplitWords( CStr( tb_line ) );
			var tb_type := TB_SlayTypeOf( tb_words[1] );
			if( tb_type != "" )
				var tb_pair := tb_section + "|" + tb_type;
				tb_counts[tb_pair] := CInt( tb_counts[tb_pair] ) + 1;
			endif
		endforeach
	endforeach

	var tb_result := dictionary;
	var tb_best := dictionary;
	foreach tb_known in tb_order
		tb_result[tb_known] := tb_known;
		tb_best[tb_known] := 0;
	endforeach
	foreach tb_pair in ( tb_counts.keys() )
		var tb_cut := Find( tb_pair, "|", 1 );
		var tb_owner := SubStr( tb_pair, 1, tb_cut - 1 );
		if( tb_counts[tb_pair] > tb_best[tb_owner] )
			tb_best[tb_owner] := tb_counts[tb_pair];
			tb_result[tb_owner] := SubStr( tb_pair, tb_cut + 1, Len( tb_pair ) - tb_cut );
		endif
	endforeach
	tb_section_types := tb_result;
	return tb_result;

endfunction

// Every slay type the test bed can build, in the order of areagroups.cfg.
function TB_SlayTypes()

	var tb_types := TB_SectionTypes();
	var tb_found := array{};
	foreach tb_section in ( TB_AllSections() )
		var tb_type := tb_types[tb_section];
		if( !( tb_type in tb_found ) )
			tb_found.append( tb_type );
		endif
	endforeach
	return tb_found;

endfunction

// "orc" or "orcs" -> "Orc"; "" when the word is no slay type.
function TB_TypeOfWord( tb_word )

	tb_word := Lower( tb_word );
	foreach tb_type in ( TB_SlayTypes() )
		var tb_low := Lower( tb_type );
		if( tb_low == tb_word or tb_low + "s" == tb_word )
			return tb_type;
		endif
	endforeach
	return "";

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

// Every area group in number order: struct{ section, spawns }. Groups with "testbed 0" in areagroups.cfg are left out (2026-12-22).
function TB_AllGroups()

	var tb_cfg := ReadConfigFile( ":areaspawner:areagroups" );
	var tb_numbers := GetConfigIntKeys( tb_cfg );
	tb_numbers.sort();
	var tb_groups := array{};
	foreach tb_number in tb_numbers
		var tb_elem := FindConfigElem( tb_cfg, CInt( tb_number ) );
		if( CStr( GetConfigString( tb_elem, "testbed" ) ) == "0" )
			continue;	// 2026-12-22: townsfolk, helpers of bosses, summons ... have a group, but no pen
		endif
		var tb_label := CStr( GetConfigString( tb_elem, "label" ) );
		var tb_cut := Find( tb_label, "_", 1 );
		if( tb_cut > 1 )
			tb_label := SubStr( tb_label, 1, tb_cut - 1 );
		endif
		tb_groups.append( struct{ "section" := tb_label, "spawns" := GetConfigStringArray( tb_elem, "spawn" ) } );
	endforeach
	return tb_groups;

endfunction

// The monsters of a section, weak to strong, each once: array of struct{ template, name, boss }.
function TB_MonstersOf( tb_section )

	if( tb_section == "Champion" )
		return TB_Champions();
	endif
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
					var tb_elem := NpcDescElem( tb_template );
					if( tb_elem )
						tb_list.append( struct{ "template" := tb_template, "name" := TB_ShortName( CStr( GetConfigString( tb_elem, "Name" ) ), tb_template ), "boss" := TB_IsBoss( tb_elem ) } );
					endif
				endif
			endforeach
		endif
	endforeach
	return tb_list;

endfunction

// 2026-12-17: every champion, by the CProp Type sChampion of its template, by name: array of struct{ template, name, boss }.
function TB_Champions()

	var tb_found := array{};
	foreach tb_template in ( NpcDescNames() )	// 2026-12-25: the packages' own NPCs too
		var tb_elem := NpcDescElem( tb_template );
		foreach tb_prop in ( GetConfigStringArray( tb_elem, "CProp" ) )
			var tb_words := SplitWords( tb_prop );
			if( tb_words.size() >= 2 )
				if( tb_words[1] == "Type" and tb_words[2] == "sChampion" )
					var tb_name := TB_ShortName( CStr( GetConfigString( tb_elem, "Name" ) ), tb_template );
					tb_found.append( array{ tb_name, tb_template } );
				endif
			endif
		endforeach
	endforeach
	tb_found.sort( 1 );
	var tb_list := array{};
	foreach tb_entry in tb_found
		tb_list.append( struct{ "template" := tb_entry[2], "name" := tb_entry[1], "boss" := 1 } );
	endforeach
	return tb_list;

endfunction

// A lesser boss, boss or super boss, by the CProps of its template.

function TB_IsBoss( tb_elem )

	var tb_props := GetConfigStringArray( tb_elem, "CProp" );
	foreach tb_prop in tb_props
		var tb_low := Lower( CStr( tb_prop ) );
		if( Find( tb_low, "boss", 1 ) == 1 or Find( tb_low, "lesserboss", 1 ) == 1 or Find( tb_low, "superboss", 1 ) == 1 )
			return 1;
		endif
	endforeach
	return 0;

endfunction

// "a Ratman Warrior" -> "Ratman Warrior", and "<random> the Orc Archer" -> "Orc Archer (orcarcher)": several templates share such a
// name, so the template tells them apart. A bare "<random>" says nothing, so then the template alone.
function TB_ShortName( tb_name, tb_template )

	var tb_at := Find( tb_name, "<random>", 1 );
	if( !tb_at )
		tb_name := TB_WithoutArticle( tb_name );
		if( tb_name == "" )
			return tb_template;
		endif
		return tb_name;
	endif
	var tb_before := "", tb_after := "";
	if( tb_at > 1 )
		tb_before := SubStr( tb_name, 1, tb_at - 1 );
	endif
	if( Len( tb_name ) > tb_at + 8 )
		tb_after := TB_WithoutArticle( SubStr( tb_name, tb_at + 9, Len( tb_name ) - tb_at - 8 ) );	// 8 letters and a space
	endif
	if( tb_before + tb_after == "" )
		return tb_template;
	endif
	return tb_before + tb_after + " (" + tb_template + ")";

endfunction

function TB_WithoutArticle( tb_name )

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
	TB_PaintGate( tb_gate );	// 2026-12-17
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

// The healer, the banker, the innkeeper and the shops, 13 tiles south of the middle. 2026-12-17: innkeeper added (user).
function TB_PlaceServices( tb_mx, tb_my )

	var tb_people := array{ "healer", "humantownsfolkbanker", "humanmerchantinnkeeper", "humanmerchantmage", "humanmerchantalchemist", "humanmerchantbowyer", "humanmerchantprovisioner", "humantownsfolkanimaltrainer" };	// 2026-12-19: renamed merchants and townsfolk
	foreach tb_person in tb_people
		TB_PlaceSpawnpoint( tb_person, tb_mx + ( _tb_person_iter - 4 ) * 4, tb_my + 13, "service", 0, 5, 1 );
	endforeach

endfunction

// 2026-12-17: the small center of a family square, in the lane just north of where you arrive: a healer and an innkeeper, for a
// ghost or a quick logout. The shops and the banker stay in the main center only (every vendor is a running NPC).
function TB_PlaceSquareCenter( tb_key )

	var tb_entry := TB_EntryOf( tb_key );
	TB_PlaceSpawnpoint( "healer", tb_entry.x - 3, tb_entry.y - 6, "service", 0, 2, 1 );
	TB_PlaceSpawnpoint( "humanmerchantinnkeeper", tb_entry.x + 3, tb_entry.y - 6, "service", 0, 2, 1 );

endfunction

// One stall: its walls, the low fence, the monster, a pad in and a pad out. Returns the pen's record.
// 2026-12-17: no more gate back to the main center at every pen (112 a square): the .testbed window does that.
// tb_used holds the column of every pen in this row: neighbours share the wall between them, and the west one leaves it out.
function TB_PlacePen( tb_key, tb_small, tb_col, tb_row, tb_monster, tb_used )

	var tb_mid := TB_PenMiddle( tb_key, tb_small, tb_col, tb_row );
	var tb_half := tb_mid.half;
	var tb_x0 := tb_mid.x - tb_half - 1, tb_x1 := tb_mid.x + tb_half;
	var tb_y0 := tb_mid.y - tb_half - 1, tb_y1 := tb_mid.y + tb_half;
	var tb_west := ( ( tb_col - 1 ) in tb_used ), tb_east := ( ( tb_col + 1 ) in tb_used );

	var tb_n;
	if( !tb_west )
		TB_Place( TB_BARS_EW, tb_x0, tb_y0, "fence" );
	endif
	for( tb_n := tb_x0 + 1; tb_n <= tb_x1; tb_n := tb_n + 1 )
		TB_Place( TB_BARS_EW, tb_n, tb_y0, "fence" );
		if( tb_n < tb_x1 )
			TB_Place( TB_FENCE_EW, tb_n, tb_y1, "fence" );
		endif
	endfor
	for( tb_n := tb_y0 + 1; tb_n <= tb_y1 + TB_BOOTH; tb_n := tb_n + 1 )
		TB_Place( TB_BARS_NS, tb_x0, tb_n, "fence" );
		if( !tb_east )
			TB_Place( TB_BARS_NS, tb_x1, tb_n, "fence" );
		endif
	endfor

	var tb_pad := TB_PlaceGate( TB_PAD, tb_mid.x, tb_y1 + 2, "pad", "Into the pen: " + tb_monster.name, tb_mid.x + 3, tb_y1 - 2 );
	SetObjProperty( tb_pad, "TestBedSign", tb_monster.name );	// the keeper shows it to whoever walks by
	TB_PlaceGate( TB_PAD, tb_mid.x, tb_y1 - 1, "pad", "Out of the pen", tb_mid.x, tb_y1 + 4 );

	var tb_point := TB_PlaceSpawnpoint( tb_monster.template, tb_mid.x, tb_mid.y, "pen", 3, tb_half - 1, TB_RESPAWN_MINUTES );
	SetObjProperty( tb_point, "TestBedHalf", tb_half );	// how far the keeper lets it go
	return struct{ "template" := tb_monster.template, "name" := tb_monster.name, "boss" := tb_monster.boss, "col" := tb_col, "row" := tb_row,
		"point" := CInt( tb_point.serial ), "spotx" := tb_mid.x, "spoty" := tb_y1 + 4 };

endfunction

// ---------------------------------------------------------------------------------------------------- whole squares

// Writes one square into the list. Read again each time: the list may have changed while this script was placing things.
function TB_Note( tb_key, tb_square )

	var tb_all := TB_Squares();
	tb_all[tb_key] := tb_square;
	SetGlobalProperty( TB_GPROP, tb_all );

endfunction

// 2026-12-22 (layout 3): the monsters of a family cut into rows, weak to strong: array of struct{ small, monsters }. Ordinary monsters stand
// side by side in the small pens. The bosses follow in the big ones, with an empty stall between them: some of their attacks (cave-ins,
// floods ...) do not care about walls.
function TB_PlanRows( tb_monsters )

	var tb_plan := array{};
	var tb_pass;
	for( tb_pass := 0; tb_pass <= 1; tb_pass := tb_pass + 1 )
		var tb_size := TB_Measures( !tb_pass );
		var tb_per_row := CInt( tb_size.cols / ( 1 + tb_pass ) );
		var tb_line := array{};
		foreach tb_monster in tb_monsters
			if( tb_monster.boss == tb_pass )
				tb_line.append( tb_monster );
				if( tb_line.size() >= tb_per_row )
					tb_plan.append( struct{ "small" := !tb_pass, "monsters" := tb_line } );
					tb_line := array{};
				endif
			endif
		endforeach
		if( tb_line.size() )
			tb_plan.append( struct{ "small" := !tb_pass, "monsters" := tb_line } );
		endif
	endfor
	return tb_plan;

endfunction

// Takes the next free row for a family, in a new square when the ones of this kind are full: struct{ key, row }, or 0 when there is no room.
// Written down at once, so that .testbed remove can clear up after a build that was cut short.
function TB_TakeRow( tb_small, tb_family, tb_sections )

	var tb_all := TB_Squares();
	var tb_owner := struct{ "family" := tb_family, "sections" := tb_sections };
	var tb_size := TB_Measures( tb_small );
	foreach tb_key in ( TB_SquareOrder() )
		if( tb_all.exists( tb_key ) )
			var tb_square := tb_all[tb_key];
			var tb_rows := tb_square.rows;
			if( TypeOf( tb_rows ) == "Dictionary" and CInt( tb_square.small ) == CInt( tb_small ) )
				var tb_row;
				for( tb_row := tb_size.rows - 1; tb_row >= 0; tb_row := tb_row - 1 )
					if( !tb_rows.exists( CStr( tb_row ) ) )
						tb_rows[ CStr( tb_row ) ] := tb_owner;
						tb_square.rows := tb_rows;
						TB_Note( tb_key, tb_square );
						return struct{ "key" := tb_key, "row" := tb_row };
					endif
				endfor
			endif
		endif
	endforeach

	var tb_new := TB_FreeSquare();
	if( tb_new == "" )
		return 0;
	endif
	var tb_first := dictionary;
	tb_first[ CStr( tb_size.rows - 1 ) ] := tb_owner;
	var tb_label := "Bosses";
	if( tb_small )
		tb_label := "Monsters";
	endif
	TB_Note( tb_new, struct{ "family" := "shared", "label" := tb_label, "layout" := TB_LAYOUT, "small" := CInt( tb_small ), "rows" := tb_first, "pens" := array{} } );
	TB_PlaceSquareCenter( tb_new );
	return struct{ "key" := tb_new, "row" := tb_size.rows - 1 };

endfunction

// Builds every row of a family, all its sections together. Returns struct{ squares, monsters, missing }.
function TB_BuildFamily( tb_family, tb_title, tb_sections )

	TB_BuildLobby();
	var tb_done := struct{ "squares" := 0, "monsters" := 0, "missing" := 0 };
	var tb_monsters := array{};
	foreach tb_section in tb_sections
		var tb_some := TB_MonstersOf( tb_section );
		foreach tb_monster in tb_some
			tb_monsters.append( tb_monster );
		endforeach
	endforeach
	if( tb_sections.size() == 1 and tb_sections[1] == "Champion" )
		tb_done := TB_BuildArenas( tb_family, tb_title, tb_sections, tb_monsters );
		TB_PlaceCenterGates();
		return tb_done;
	endif

	var tb_touched := array{};
	foreach tb_line in ( TB_PlanRows( tb_monsters ) )
		var tb_in_row := tb_line.monsters;
		var tb_slot_at := TB_TakeRow( tb_line.small, tb_family, tb_sections );
		if( !tb_slot_at )
			tb_done.missing := tb_done.missing + tb_in_row.size();
			continue;
		endif
		var tb_step := 2;
		if( tb_line.small )
			tb_step := 1;
		endif
		var tb_used := array{};
		foreach tb_monster in tb_in_row
			tb_used.append( ( _tb_monster_iter - 1 ) * tb_step );
		endforeach
		var tb_new_pens := array{};
		foreach tb_monster in tb_in_row
			tb_new_pens.append( TB_PlacePen( tb_slot_at.key, tb_line.small, tb_used[_tb_monster_iter], tb_slot_at.row, tb_monster, tb_used ) );
			SleepMS( 20 );
		endforeach
		// read again: the list may have changed while this script was placing things
		var tb_all := TB_Squares();
		var tb_square := tb_all[tb_slot_at.key];
		var tb_pens := tb_square.pens;
		foreach tb_pen in tb_new_pens
			tb_pens.append( tb_pen );
		endforeach
		tb_square.pens := tb_pens;
		TB_Note( tb_slot_at.key, tb_square );
		tb_done.monsters := tb_done.monsters + tb_in_row.size();
		if( !( tb_slot_at.key in tb_touched ) )
			tb_touched.append( tb_slot_at.key );
		endif
	endforeach
	tb_done.squares := tb_touched.size();
	TB_PlaceCenterGates();
	return tb_done;

endfunction

// 2026-12-17: the champions, four arenas to a square. Returns struct{ squares, monsters, missing }.
function TB_BuildArenas( tb_family, tb_title, tb_sections, tb_monsters )

	var tb_done := struct{ "squares" := 0, "monsters" := 0, "missing" := 0 };
	var tb_square_count := CInt( ( tb_monsters.size() + 3 ) / 4 );
	var tb_n;
	for( tb_n := 1; tb_n <= tb_square_count; tb_n := tb_n + 1 )
		var tb_key := TB_FreeSquare();
		var tb_first := ( tb_n - 1 ) * 4 + 1;
		var tb_last := tb_n * 4;
		if( tb_last > tb_monsters.size() )
			tb_last := tb_monsters.size();
		endif
		if( tb_key == "" )
			tb_done.missing := tb_done.missing + tb_last - tb_first + 1;
		else
			var tb_label := tb_title;
			if( tb_square_count > 1 )
				tb_label := tb_label + " " + tb_n;
			endif
			// noted first, so that .testbed remove can clear up after a build that was cut short
			TB_Note( tb_key, struct{ "family" := tb_family, "label" := tb_label, "layout" := TB_LAYOUT, "arena" := 1, "sections" := tb_sections, "pens" := array{} } );
			var tb_pens := array{};
			var tb_m;
			for( tb_m := tb_first; tb_m <= tb_last; tb_m := tb_m + 1 )
				tb_pens.append( TB_PlaceArena( tb_key, tb_m - tb_first, tb_monsters[tb_m] ) );
				SleepMS( 20 );
			endfor
			TB_PlaceSquareCenter( tb_key );
			TB_Note( tb_key, struct{ "family" := tb_family, "label" := tb_label, "layout" := TB_LAYOUT, "arena" := 1, "sections" := tb_sections, "pens" := tb_pens } );
			tb_done.squares := tb_done.squares + 1;
			tb_done.monsters := tb_done.monsters + tb_pens.size();
		endif
	endfor
	return tb_done;

endfunction

// One arena (slot 0 to 3: north-west, north-east, south-west, south-east): bars all round, a pad in from the south and a pad out.
// The pen record carries its middle, its half size and the spot in front of it (TB_PenSpot, TB_PenAround, the keeper).
function TB_PlaceArena( tb_key, tb_slot, tb_monster )

	var tb_corner := TB_CornerOf( tb_key );
	var tb_mx := tb_corner.x + TB_ARENA_NEAR, tb_my := tb_corner.y + TB_ARENA_NEAR;
	if( tb_slot % 2 )
		tb_mx := tb_corner.x + TB_ARENA_FAR;
	endif
	if( tb_slot >= 2 )
		tb_my := tb_corner.y + TB_ARENA_FAR;
	endif
	var tb_x0 := tb_mx - TB_ARENA_HALF - 1, tb_x1 := tb_mx + TB_ARENA_HALF;
	var tb_y0 := tb_my - TB_ARENA_HALF - 1, tb_y1 := tb_my + TB_ARENA_HALF;

	var tb_n;
	for( tb_n := tb_x0; tb_n <= tb_x1; tb_n := tb_n + 1 )
		TB_Place( TB_BARS_EW, tb_n, tb_y0, "fence" );
		TB_Place( TB_BARS_EW, tb_n, tb_y1, "fence" );
	endfor
	for( tb_n := tb_y0 + 1; tb_n < tb_y1; tb_n := tb_n + 1 )
		TB_Place( TB_BARS_NS, tb_x0, tb_n, "fence" );
		TB_Place( TB_BARS_NS, tb_x1, tb_n, "fence" );
	endfor

	var tb_pad := TB_PlaceGate( TB_PAD, tb_mx, tb_y1 + 2, "pad", "Into the arena: " + tb_monster.name, tb_mx + 3, tb_y1 - 5 );
	SetObjProperty( tb_pad, "TestBedSign", tb_monster.name );	// the keeper shows it to whoever walks by
	TB_PlaceGate( TB_PAD, tb_mx, tb_y1 - 1, "pad", "Out of the arena", tb_mx, tb_y1 + 4 );

	var tb_point := TB_PlaceSpawnpoint( tb_monster.template, tb_mx, tb_my, "pen", 3, 15, TB_RESPAWN_MINUTES );
	SetObjProperty( tb_point, "TestBedHalf", TB_ARENA_HALF );	// the keeper lets it roam the whole arena
	return struct{ "template" := tb_monster.template, "name" := tb_monster.name, "boss" := tb_monster.boss, "col" := tb_slot, "row" := -1,
		"point" := CInt( tb_point.serial ), "midx" := tb_mx, "midy" := tb_my, "half" := TB_ARENA_HALF, "spotx" := tb_mx, "spoty" := tb_y1 + 5 };

endfunction

function TB_SectionName( tb_section )


	case( tb_section )
		"RedSolen":	return "Red Solen";
		"BlackSolen":	return "Black Solen";
		"Beholder":	return "Gazers";
		"RidgeRiders":	return "Ridge Riders";
		"OrcKing":	return "King of the orcs";
		"GoblinMother":	return "Mother of the goblins";
		"KoboldVoice":	return "Voice of the kobolds";
		"Champion":	return "Champions";
		"Ethereal":	return "Ethereal Mounts";	// 2026-12-22
		"QuestDaemon":	return "Quest daemons";
		"QuestUndead":	return "Quest undead";
		"QuestDragonkin":	return "Quest dragons";
		"QuestGiantkin":	return "Quest giants";
		"TaintedShrines":	return "Tainted Shrines";
		"EvilPumpkin":	return "Evil Pumpkin";
		"BrigantsCrew":	return "Brigant's Crew";	// 2026-12-18: troll tribes
		"Wakened":	return "The Wakened";
		"Stoneflank":	return "Stoneflank's Host";	// 2026-12-19: giant tribes
		"Bonecrusher":	return "Bonecrusher Ogres";
		"Lithos":	return "Kin of Lithos";
		"Everwinter":	return "Everwinter Yeti";
		"Valley":	return "Valley Cyclopes";
		"Ironheart":	return "Ironheart Clan";
		"Hydros":	return "Kin of Hydros";
		"Stratos":	return "Kin of Stratos";
		"Stormcrown":	return "Stormcrown Titans";
		"Pyros":	return "Kin of Pyros";
	endcase

	return tb_section;

endfunction

// The main center, once.
function TB_BuildLobby()

	var tb_all := TB_Squares();
	if( tb_all.exists( TB_LOBBY ) )
		return 0;
	endif
	TB_Note( TB_LOBBY, struct{ "family" := "lobby", "label" := "Main center", "layout" := TB_LAYOUT, "pens" := array{} } );
	var tb_mid := TB_EntryOf( TB_LOBBY );
	TB_PlaceServices( tb_mid.x, tb_mid.y );
	TB_PlaceGate( TB_GATE, tb_mid.x, tb_mid.y + 6, "gate", "To Shandalaar", TB_EXIT_X, TB_EXIT_Y, TB_EXIT_Z, TB_EXIT_REALM );
	return 1;

endfunction

// The gates between the squares, all new: at the entry of each square one white ring to the main center. 2026-12-17: the moongate
// to every family in the main center and the gates between the squares of one family are gone; the .testbed window (or a double
// click on any moongate) goes everywhere. The main center keeps only its gate to Shandalaar (kind "gate").
function TB_PlaceCenterGates()

	var tb_all := TB_Squares();
	var tb_used := array{};
	foreach tb_key in ( TB_SquareOrder() )
		if( tb_all.exists( tb_key ) )
			tb_used.append( tb_key );
		endif
	endforeach
	var tb_home := TB_EntryOf( TB_LOBBY );

	TB_ClearKind( TB_LOBBY, "link" );	// the family moongates of a test bed built before 2026-12-17
	foreach tb_key in tb_used
		TB_ClearKind( tb_key, "link" );
		var tb_corner := TB_CornerOf( tb_key );
		TB_PlaceGate( TB_GATE, tb_corner.x + 1, tb_corner.y + TB_ENTRY_Y + 4, "link", "Main center", tb_home.x, tb_home.y );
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
	TB_ClearBox( tb_corner.x, tb_corner.y, tb_corner.x + TB_SIZE - 1, tb_corner.y + TB_SIZE - 1, tb_key == TB_LOBBY );
	var tb_all := TB_Squares();
	tb_all.erase( tb_key );
	SetGlobalProperty( TB_GPROP, tb_all );

endfunction

// 2026-12-22: takes one row of pens away, and the whole square when it was the last one.
function TB_ClearRow( tb_key, tb_row )

	var tb_all := TB_Squares();
	var tb_square := tb_all[tb_key];
	var tb_rows := tb_square.rows;
	if( tb_rows.size() <= 1 )
		TB_ClearSquare( tb_key );
		return 1;
	endif
	var tb_corner := TB_CornerOf( tb_key ), tb_size := TB_Measures( tb_square.small );
	var tb_x0 := tb_corner.x + TB_STALL_X, tb_y0 := tb_corner.y + tb_size.top + tb_row * tb_size.stallh;
	TB_ClearBox( tb_x0, tb_y0, tb_x0 + tb_size.cols * tb_size.stallw, tb_y0 + tb_size.stallh - 1, 0 );

	tb_all := TB_Squares();
	tb_square := tb_all[tb_key];
	tb_rows := tb_square.rows;
	tb_rows.erase( CStr( tb_row ) );
	tb_square.rows := tb_rows;
	var tb_left := array{}, tb_pens := tb_square.pens;
	foreach tb_pen in tb_pens
		if( tb_pen.row != tb_row )
			tb_left.append( tb_pen );
		endif
	endforeach
	tb_square.pens := tb_left;
	TB_Note( tb_key, tb_square );
	return 1;

endfunction

// Everything the test bed put in this box, and every monster in it. Visitors go to the main center, or home when that goes itself.
function TB_ClearBox( tb_x0, tb_y0, tb_x1, tb_y1, tb_lobby_too )

	foreach tb_mob in ListMobilesInBox( tb_x0, tb_y0, -128, tb_x1, tb_y1, 127, TB_REALM )
		if( !tb_mob.isA( POLCLASS_NPC ) )
			SendSysMessage( tb_mob, "This part of the test bed is being removed.", color := 33 );
			if( tb_lobby_too )
				TB_SendOut( tb_mob );
			else
				TB_SendToCenter( tb_mob );
			endif
		endif
	endforeach

	// the spawnpoints first: the manager takes their monsters along
	foreach tb_item in ListItemsInBoxOfObjType( TB_SPAWNPOINT, tb_x0, tb_y0, -128, tb_x1, tb_y1, 127, TB_REALM )
		if( GetObjProperty( tb_item, "TestBed" ) )
			SendSpawnPointEvent( EVID_SPAWNPOINT_DESTROYED, tb_item );
		endif
		SleepMS( 5 );
	endforeach
	foreach tb_thing in ListObjectsInBox( tb_x0, tb_y0, -128, tb_x1, tb_y1, 127, TB_REALM )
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

endfunction

// Removes every row (or champion square) that was built with this family word. Returns how many.
function TB_RemoveFamily( tb_family )

	var tb_removed := 0;
	var tb_all := TB_Squares();
	foreach tb_key in ( tb_all.keys() )
		foreach tb_part in ( TB_PartsOf( tb_all[tb_key] ) )
			if( tb_part.family == tb_family )
				if( tb_part.row < 0 )
					TB_ClearSquare( tb_key );
				else
					TB_ClearRow( tb_key, tb_part.row );
				endif
				tb_removed := tb_removed + 1;
			endif
		endforeach
	endforeach
	if( tb_removed )
		TB_PlaceCenterGates();
	endif
	return tb_removed;

endfunction

// The pen whose stall somebody stands in, or 0.
function TB_PenAround( tb_who )

	var tb_key := TB_SquareOf( tb_who );
	if( tb_key == "" )
		return 0;
	endif
	var tb_all := TB_Squares();
	var tb_square := tb_all[tb_key];
	if( tb_square.arena )
		// 2026-12-17: inside an arena or just in front of it
		var tb_arenas := tb_square.pens;
		foreach tb_arena in tb_arenas
			var tb_reach := CInt( tb_arena.half ) + 8;
			var tb_dx := tb_who.x - CInt( tb_arena.midx ), tb_dy := tb_who.y - CInt( tb_arena.midy );
			if( tb_dx >= -tb_reach and tb_dx <= tb_reach and tb_dy >= -tb_reach and tb_dy <= tb_reach )
				return tb_arena;
			endif
		endforeach
		return 0;
	endif
	if( CInt( tb_square.layout ) != TB_LAYOUT )
		return 0;
	endif
	var tb_stall := TB_StallAt( tb_key, tb_square.small, tb_who.x, tb_who.y );
	if( !tb_stall )
		return 0;
	endif
	var tb_pens := tb_square.pens;
	foreach tb_pen in tb_pens
		if( tb_pen.col == tb_stall.col and tb_pen.row == tb_stall.row )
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
		Sleep( 2 );	// its death takes it off the spawnpoint's list and starts the timer
	endif
	EraseObjProperty( tb_point, PROPID_SPAWNPOINT_NEXT_SPAWNING );
	Start_Script( ":spawnpoint:checkpoint", tb_point );
	return 1;

endfunction
