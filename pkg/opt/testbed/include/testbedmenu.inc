// testbedmenu.inc -- the test bed window and everything it and .testbed do (2026-12-17). Opened by .testbed with no words and by a
// double click on any moongate of the test bed (gatelist.src).
//
// One row per slay type (2026-12-17), as the designers group them: Orc holds the orcs, goblins, kobolds and minotaurs.
// Everybody: Main center, Leave, Respawn this pen, and per family Go (its first row) and Monsters (every pen, with Go and Respawn).
// A player may respawn only an empty pen (its monster is dead and waiting for the timer); staff always, which kills what is in it.
// Administrators and developers also: Build, Rebuild and Remove per family, Build all and Remove all, with a Yes/No before removing.
// Reworked slay types (TBM_ReworkedTypes) come first, in gold; the rest are grey, and Build all leaves them out.
// BETA: the window and player respawn are open to every player on purpose (user, 2026-12-17); see the release checklist.
//
// The TC_ functions came over unchanged from textcmd/player/testbed.src, which now holds only the word commands.

use uo;
use os;
use basic;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include ":testbed:testbed";
include ":testbed:testbedbuild";
include "include/attributes";
include "include/areas";
include "include/constants/propids";
include ":raceplaza:raceplaza";	// 2026-12-17: PLAZA_Contains
include ":mdgumps:gumps";
include ":mdgumps:yesNo";

const TB_STAFF := 4;

// the window
const TBM_WIDTH      := 660;
const TBM_ROWS       := 20;		// families on one page
const TBM_PER_COL    := 18;		// pens in one column of the monster page, two columns
const TBM_COL_WIDTH  := 310;
const TBM_HUE_TEXT   := 1152;
const TBM_HUE_NOTE   := 2101;
const TBM_HUE_ON     := 68;
const TBM_HUE_STAFF  := 33;
const TBM_HUE_GOLD   := 53;		// 2026-12-17: the reworked families (user: gold/yellow so they stand out)

// buttons
const TBM_CENTER     := 1;
const TBM_LEAVE      := 2;
const TBM_RESPAWN    := 3;
const TBM_BUILD_ALL  := 4;
const TBM_REMOVE_ALL := 5;
const TBM_PAGE_BACK  := 6;
const TBM_PAGE_NEXT  := 7;
const TBM_FAMILIES   := 8;		// from the monster page back to the families
const TBM_LEGEND     := 9;		// 2026-12-17: the tier colours of the monster page
const TBM_GO         := 100;	// + the number of the family
const TBM_MONSTERS   := 200;
const TBM_BUILD      := 300;
const TBM_REBUILD    := 400;
const TBM_REMOVE     := 500;
const TBM_PEN_GO     := 1000;	// + the number of the pen in the family's list
const TBM_PEN_NEW    := 5000;

// ---------------------------------------------------------------------------------------------------- the window

function TBM_Open( who )

	var tm_page := 1;
	var tm_family := "";		// "" = the family list, else the monster page of this family
	var tm_note := "";
	while( who )
		var tm_list := TBM_FamilyList();
		var tm_button := 0;
		if( tm_family == "" )
			tm_button := TBM_ShowFamilies( who, tm_list, tm_page, tm_note );
		else
			tm_button := TBM_ShowMonsters( who, tm_family, tm_list, tm_page, tm_note );
		endif
		tm_note := "";
		if( !tm_button )
			return 0;
		endif

		case( tm_button )
			TBM_CENTER:	return TC_GoToCenter( who );
			TBM_LEAVE:	return TC_Leave( who );
			TBM_PAGE_BACK:	tm_page := tm_page - 1;
			TBM_PAGE_NEXT:	tm_page := tm_page + 1;
			TBM_LEGEND:	TBM_ShowLegend( who );
			TBM_FAMILIES:	tm_family := "";
					tm_page := 1;
			TBM_RESPAWN:	tm_note := TBM_RespawnHere( who );
			TBM_BUILD_ALL:	tm_note := TBM_BuildAll( who, tm_list );
			TBM_REMOVE_ALL:	tm_note := TBM_RemoveAll( who );
			default:
				if( tm_button >= TBM_PEN_GO )
					var tm_result := TBM_PenButton( who, tm_family, tm_button );
					if( tm_result == "gone" )
						return 1;	// moved to the pen
					endif
					tm_note := tm_result;
				else
					var tm_no := tm_button % 100;
					var tm_kind := tm_button - tm_no;
					if( tm_no < 1 or tm_no > tm_list.size() )
						return 0;
					endif
					var tm_key := tm_list[tm_no].key;
					case( tm_kind )
						TBM_GO:		return TC_GoToFamily( who, tm_key );
						TBM_MONSTERS:	tm_family := tm_key;
								tm_page := 1;
						TBM_BUILD:	tm_note := TBM_StaffBuild( who, tm_key, 0 );
						TBM_REBUILD:	tm_note := TBM_StaffBuild( who, tm_key, 1 );
						TBM_REMOVE:	tm_note := TBM_StaffRemove( who, tm_list[tm_no] );
					endcase
				endif
		endcase
	endwhile
	return 0;

endfunction

// 2026-12-17: the slay types whose rework is finished, lower case as .testbed build takes them. ADD ONE HERE when its rework is done:
// the window lists these first, in gold, and Build all builds only these. The rest still have their old monsters.
function TBM_ReworkedTypes()

	return array{ "broodkin", "orc", "ratkin", "elemental", "slime", "beholder", "champion", "troll", "giantkin", "animated", "plant", "animal", "undead", "daemon", "gargoyle", "human", "dragonkin" };	// champion: ready to test, user 2026-12-17; troll 2026-12-18; giantkin 2026-12-19; animated, plant 2026-12-20; the last six 2026-12-22

endfunction

function TBM_IsReworked( tm_key )

	var tm_done := TBM_ReworkedTypes();
	return ( tm_key in tm_done );

endfunction

// The window row a part of a square belongs to (TB_PartsOf): the slay type of its first section in lower case, or its family word if that
// section is unknown.
function TBM_PartType( tm_part )

	var tm_types := TB_SectionTypes();
	var tm_sections := tm_part.sections;
	var tm_first := tm_sections[1];
	if( tm_types.exists( tm_first ) )
		return Lower( tm_types[tm_first] );
	endif
	return CStr( tm_part.family );

endfunction

// 2026-12-22: what stands of every slay type, counted in one go: dictionary type -> struct{ pens, squares }. Reading the list of squares
// once for the whole page matters: it holds every pen.
function TBM_CountBuilt()

	var tm_counts := dictionary;
	var tm_all := TB_Squares();
	foreach tm_square in tm_all
		if( CInt( tm_square.layout ) == TB_LAYOUT )
			var tm_row_type := dictionary, tm_seen := array{};
			foreach tm_part in ( TB_PartsOf( tm_square ) )
				var tm_type := TBM_PartType( tm_part );
				tm_row_type[ CStr( tm_part.row ) ] := tm_type;
				if( !tm_counts.exists( tm_type ) )
					tm_counts[tm_type] := struct{ "pens" := 0, "squares" := 0 };
				endif
				if( !( tm_type in tm_seen ) )
					tm_seen.append( tm_type );
					tm_counts[tm_type].squares := tm_counts[tm_type].squares + 1;
				endif
			endforeach
			var tm_pens := tm_square.pens;
			foreach tm_pen in tm_pens
				var tm_owner := tm_row_type[ CStr( tm_pen.row ) ];
				if( tm_counts.exists( tm_owner ) )
					tm_counts[tm_owner].pens := tm_counts[tm_owner].pens + 1;
				endif
			endforeach
		endif
	endforeach
	return tm_counts;

endfunction

// One row per slay type, as the designers group them (user, 2026-12-17: "orc all together"): array of struct{ key, title, reworked },
// the reworked ones first. The key is the word .testbed build takes ("orc" builds orcs, goblins, kobolds and minotaurs as Orc 1, 2 ...).
// Squares built some other way (one clan alone, an old "orcs" build) show under their slay type.
function TBM_FamilyList()

	var tm_seen := dictionary;
	var tm_rows := array{};
	foreach tm_type in ( TB_SlayTypes() )
		var tm_key := Lower( tm_type );
		if( !tm_seen.exists( tm_key ) )
			tm_seen[tm_key] := 1;
			tm_rows.append( array{ TB_SectionName( tm_type ), tm_key } );
		endif
	endforeach
	// 2026-12-17: the champions are in no area group, so they get their row here (arenas, TB_BuildArenas)
	var tm_champions := TB_Champions();
	if( tm_champions.size() and !tm_seen.exists( "champion" ) )
		tm_seen["champion"] := 1;
		tm_rows.append( array{ "Champions", "champion" } );
	endif
	var tm_all := TB_Squares();
	foreach tm_square in tm_all
		foreach tm_part in ( TB_PartsOf( tm_square ) )
			var tm_key := TBM_PartType( tm_part );
			if( !tm_seen.exists( tm_key ) )
				tm_seen[tm_key] := 1;
				tm_rows.append( array{ Upper( SubStr( tm_key, 1, 1 ) ) + SubStr( tm_key, 2, Len( tm_key ) - 1 ), tm_key } );
			endif
		endforeach
	endforeach
	// reworked first, then by name: "1Gazers" sorts before "2Animal"
	var tm_sorted := array{};
	foreach tm_row in tm_rows
		var tm_group := "2";
		if( TBM_IsReworked( tm_row[2] ) )
			tm_group := "1";
		endif
		tm_sorted.append( array{ tm_group + tm_row[1], tm_row[1], tm_row[2], tm_group == "1" } );
	endforeach
	tm_sorted.sort( 1 );

	var tm_list := array{};
	foreach tm_row in tm_sorted
		tm_list.append( struct{ "title" := tm_row[2], "key" := tm_row[3], "reworked" := tm_row[4] } );
	endforeach
	return tm_list;

endfunction

// Where a slay type stands: array of struct{ key, small, row, family }, the ordinary monsters first and the weakest of them at the front.
function TBM_RowsOf( tm_type_key )

	var tm_small := array{}, tm_big := array{};
	var tm_all := TB_Squares();
	foreach tm_key in ( TB_SquareOrder() )
		if( tm_all.exists( tm_key ) )
			var tm_square := tm_all[tm_key];
			if( CInt( tm_square.layout ) == TB_LAYOUT )
				var tm_parts := TB_PartsOf( tm_square );
				tm_parts.reverse();	// the southern rows are filled first
				foreach tm_part in tm_parts
					if( TBM_PartType( tm_part ) == tm_type_key )
						var tm_found := struct{ "key" := tm_key, "small" := CInt( tm_square.small ), "row" := tm_part.row, "family" := tm_part.family };
						if( tm_found.small )
							tm_small.append( tm_found );
						else
							tm_big.append( tm_found );
						endif
					endif
				endforeach
			endif
		endif
	endforeach
	foreach tm_entry in tm_big
		tm_small.append( tm_entry );
	endforeach
	return tm_small;

endfunction

// The family words of every row of a slay type, each once: what Remove and Rebuild take away.
function TBM_FamiliesOf( tm_type_key )

	var tm_families := array{};
	foreach tm_place in ( TBM_RowsOf( tm_type_key ) )
		if( !( tm_place.family in tm_families ) )
			tm_families.append( tm_place.family );
		endif
	endforeach
	return tm_families;

endfunction

// 2026-12-17: loot tier 11 down to 1 (then no magic), and by name inside a tier (user). Array of struct{ key, pen, tier }.
function TBM_PensOf( tm_family )

	var tm_sorted := array{};
	var tm_all := TB_Squares();
	var tm_here := dictionary;	// square -> its rows of this slay type
	foreach tm_place in ( TBM_RowsOf( tm_family ) )
		if( !tm_here.exists( tm_place.key ) )
			tm_here[tm_place.key] := array{};
		endif
		tm_here[tm_place.key].append( tm_place.row );
	endforeach
	foreach tm_key in ( tm_here.keys() )
		var tm_square := tm_all[tm_key], tm_rows_here := tm_here[tm_key];
		var tm_some := tm_square.pens;
		foreach tm_pen in tm_some
			if( !( tm_pen.row in tm_rows_here ) )
				continue;
			endif
			var tm_tier := TBM_TierOf( tm_pen.template );
			var tm_order := CStr( 20 - tm_tier );
			if( Len( tm_order ) < 2 )
				tm_order := "0" + tm_order;
			endif
			tm_sorted.append( array{ tm_order + Lower( CStr( tm_pen.name ) ), tm_key, tm_pen, tm_tier } );
		endforeach
	endforeach
	tm_sorted.sort( 1 );
	var tm_pens := array{};
	foreach tm_entry in tm_sorted
		tm_pens.append( struct{ "key" := tm_entry[2], "pen" := tm_entry[3], "tier" := tm_entry[4] } );
	endforeach
	return tm_pens;

endfunction

// 2026-12-17: the loot tier of a template: the highest MagicItemLevel it can roll (a number, a range "8-9", a list "8,9,9" or dice
// "1d2+7", as RollLootNumber in include/starteqp reads it), 0 for no magic loot.
function TBM_TierOf( tm_template )

	var tm_elem := NpcDescElem( CStr( tm_template ) );
	if( !tm_elem )
		return 0;
	endif
	var tm_text := Lower( CStr( GetConfigString( tm_elem, "MagicItemLevel" ) ) );
	var tm_tier := 0;
	if( Find( tm_text, ",", 1 ) )
		foreach tm_pick in ( SplitWords( tm_text, "," ) )
			if( CInt( tm_pick ) > tm_tier )
				tm_tier := CInt( tm_pick );
			endif
		endforeach
	elseif( Find( tm_text, "d", 1 ) )
		var tm_cut := Find( tm_text, "d", 1 );
		var tm_dice := 1;
		if( tm_cut > 1 )
			tm_dice := CInt( SubStr( tm_text, 1, tm_cut - 1 ) );
		endif
		var tm_rest := SubStr( tm_text, tm_cut + 1, Len( tm_text ) - tm_cut );
		var tm_add := 0;
		var tm_sign := Find( tm_rest, "+", 1 );
		if( tm_sign )
			tm_add := CInt( SubStr( tm_rest, tm_sign + 1, Len( tm_rest ) - tm_sign ) );
		else
			tm_sign := Find( tm_rest, "-", 1 );
			if( tm_sign )
				tm_add := 0 - CInt( SubStr( tm_rest, tm_sign + 1, Len( tm_rest ) - tm_sign ) );
			endif
		endif
		tm_tier := tm_dice * CInt( tm_rest ) + tm_add;
	elseif( Find( tm_text, "-", 2 ) )
		var tm_bounds := SplitWords( tm_text, "-" );
		tm_tier := CInt( tm_bounds[1] );
		if( CInt( tm_bounds[2] ) > tm_tier )
			tm_tier := CInt( tm_bounds[2] );
		endif
	else
		tm_tier := CInt( tm_text );
	endif
	if( tm_tier < 0 )
		return 0;
	elseif( tm_tier > 11 )
		return 11;
	endif
	return tm_tier;

endfunction

// 2026-12-17: the colour of a loot tier on the monster page (user picked the colours from a preview of the shard's hues.mul;
// gump text hue N shows hue N + 1 of that file).
function TBM_TierHue( tm_tier )

	case( CInt( tm_tier ) )
		11:	return 1160;	// gold
		10:	return 38;	// red
		9:	return 48;	// orange
		8:	return 25;	// pink
		7:	return 19;	// purple
		6:	return 98;	// blue
		5:	return 89;	// cyan
		4:	return 367;	// green
		3:	return 70;	// light green
		2:	return 1152;	// white
		1:	return 905;	// light grey
	endcase
	return 803;	// no magic: dark grey

endfunction

// 2026-12-17: what the colours and marks of the monster page mean. Any button or closing it goes back.
function TBM_ShowLegend( who )

	var tm_height := 112 + 12 * 22;
	var tm_gump := GFCreateGump( 120, 90, 360, tm_height );
	GFPage( tm_gump, 0 );
	GFResizePic( tm_gump, 0, 0, 9270, 360, tm_height );
	GFTextLine( tm_gump, 24, 16, TBM_HUE_ON, "Legend: the loot tier of each monster" );
	var tm_y := 46;
	var tm_tier;
	for( tm_tier := 11; tm_tier >= 0; tm_tier := tm_tier - 1 )
		var tm_label := "Tier " + tm_tier;
		if( !tm_tier )
			tm_label := "No magic loot";
		endif
		GFTextLine( tm_gump, 40, tm_y, TBM_TierHue( tm_tier ), tm_label );
		tm_y := tm_y + 22;
	endfor
	GFTextLine( tm_gump, 24, tm_y + 4, TBM_HUE_TEXT, "*  a lesser boss, boss, super boss or champion" );
	GFTextLine( tm_gump, 24, tm_y + 26, TBM_HUE_TEXT, "(empty)  its monster is dead: Respawn works" );
	GFAddButton( tm_gump, 24, tm_y + 54, 2117, 2118, GF_CLOSE_BTN, 1 );
	GFTextLine( tm_gump, 42, tm_y + 51, TBM_HUE_TEXT, "Back" );
	GFSendGump( who, tm_gump );
	return 1;

endfunction

function TBM_TitleOf( tm_family, tm_list )

	foreach tm_entry in tm_list
		if( tm_entry.key == tm_family )
			return tm_entry.title;
		endif
	endforeach
	return tm_family;

endfunction

// The top of both pages. Returns the y where the page goes on.
function TBM_Head( who, byref tm_gump, tm_title, tm_note )

	GFTextLine( tm_gump, 24, 16, TBM_HUE_ON, tm_title );
	var tm_x := 24;
	foreach tm_top in ( array{ array{ TBM_CENTER, "Main center" }, array{ TBM_LEAVE, "Leave to Shandalaar" }, array{ TBM_RESPAWN, "Respawn this pen" } } )
		GFAddButton( tm_gump, tm_x, 47, 2117, 2118, GF_CLOSE_BTN, tm_top[1] );
		GFTextLine( tm_gump, tm_x + 18, 44, TBM_HUE_TEXT, tm_top[2] );
		tm_x := tm_x + 26 + Len( tm_top[2] ) * 7;
	endforeach
	if( who.cmdlevel >= TB_STAFF )
		GFAddButton( tm_gump, tm_x, 47, 2117, 2118, GF_CLOSE_BTN, TBM_BUILD_ALL );
		GFTextLine( tm_gump, tm_x + 18, 44, TBM_HUE_STAFF, "Build all" );
		tm_x := tm_x + 90;
		GFAddButton( tm_gump, tm_x, 47, 2117, 2118, GF_CLOSE_BTN, TBM_REMOVE_ALL );
		GFTextLine( tm_gump, tm_x + 18, 44, TBM_HUE_STAFF, "Remove all" );
	endif
	if( tm_note != "" )
		GFTextCrop( tm_gump, 24, 68, TBM_WIDTH - 48, 20, TBM_HUE_NOTE, tm_note );
	endif
	return 94;

endfunction

function TBM_Paging( byref tm_gump, tm_height, tm_page, tm_pages, tm_right )

	var tm_foot := tm_height - 34;
	if( tm_pages > 1 )
		GFTextLine( tm_gump, CInt( TBM_WIDTH / 2 ) - 40, tm_foot, TBM_HUE_TEXT, "Page " + tm_page + " of " + tm_pages );
		if( tm_page > 1 )
			GFAddButton( tm_gump, 24, tm_foot, 4014, 4015, GF_CLOSE_BTN, TBM_PAGE_BACK );
		endif
		if( tm_page < tm_pages )
			GFAddButton( tm_gump, TBM_WIDTH - 54, tm_foot, 4005, 4006, GF_CLOSE_BTN, TBM_PAGE_NEXT );
		endif
	endif
	if( tm_right != "" )
		GFTextLine( tm_gump, TBM_WIDTH - 240, tm_foot, TBM_HUE_NOTE, tm_right );
	endif

endfunction

// The families, one row each. Returns the button, 0 when closed.
function TBM_ShowFamilies( who, tm_list, byref tm_page, tm_note )

	var tm_pages := CInt( ( tm_list.size() + TBM_ROWS - 1 ) / TBM_ROWS );
	if( tm_pages < 1 )
		tm_pages := 1;
	endif
	if( tm_page > tm_pages )
		tm_page := tm_pages;
	elseif( tm_page < 1 )
		tm_page := 1;
	endif
	var tm_staff := ( who.cmdlevel >= TB_STAFF );
	var tm_height := 150 + TBM_ROWS * 22;
	var tm_gump := GFCreateGump( 60, 60, TBM_WIDTH, tm_height );
	GFPage( tm_gump, 0 );
	GFResizePic( tm_gump, 0, 0, 9270, TBM_WIDTH, tm_height );
	var tm_y := TBM_Head( who, tm_gump, "NPC Test Bed", tm_note );

	GFTextLine( tm_gump, 24, tm_y, TBM_HUE_NOTE, "Family" );
	GFTextLine( tm_gump, 180, tm_y, TBM_HUE_NOTE, "Built" );
	GFTextLine( tm_gump, 260, tm_y, TBM_HUE_NOTE, "gold: ready, grey: old" );
	if( tm_staff )
		GFTextLine( tm_gump, 490, tm_y, TBM_HUE_STAFF, "Staff" );
	endif
	tm_y := tm_y + 24;

	var tm_built := 0, tm_counts := TBM_CountBuilt();
	foreach tm_entry in tm_list
		var tm_count := 0;
		if( tm_counts.exists( tm_entry.key ) )
			tm_count := tm_counts[tm_entry.key];
			tm_built := tm_built + 1;
		endif
		var tm_no := _tm_entry_iter;
		if( tm_no > ( tm_page - 1 ) * TBM_ROWS and tm_no <= tm_page * TBM_ROWS )
			var tm_name_hue := TBM_HUE_GOLD;
			if( !tm_entry.reworked )
				tm_name_hue := TBM_HUE_NOTE;	// 2026-12-17: not reworked yet
			endif
			GFTextCrop( tm_gump, 24, tm_y, 150, 20, tm_name_hue, tm_entry.title );
			if( tm_count )
				var tm_what := tm_count.pens + " monsters, " + tm_count.squares + " square";
				if( tm_count.squares > 1 )
					tm_what := tm_what + "s";
				endif
				GFTextCrop( tm_gump, 180, tm_y, 160, 20, TBM_HUE_ON, tm_what );
				GFAddButton( tm_gump, 345, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_GO + tm_no );
				GFTextLine( tm_gump, 363, tm_y, TBM_HUE_TEXT, "Go" );
				GFAddButton( tm_gump, 395, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_MONSTERS + tm_no );
				GFTextLine( tm_gump, 413, tm_y, TBM_HUE_TEXT, "Monsters" );
				if( tm_staff )
					GFAddButton( tm_gump, 490, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_REBUILD + tm_no );
					GFTextLine( tm_gump, 508, tm_y, TBM_HUE_STAFF, "Rebuild" );
					GFAddButton( tm_gump, 568, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_REMOVE + tm_no );
					GFTextLine( tm_gump, 586, tm_y, TBM_HUE_STAFF, "Remove" );
				endif
			else
				GFTextLine( tm_gump, 180, tm_y, TBM_HUE_NOTE, "not built" );
				if( tm_staff )
					GFAddButton( tm_gump, 490, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_BUILD + tm_no );
					GFTextLine( tm_gump, 508, tm_y, TBM_HUE_STAFF, "Build" );
				endif
			endif
			tm_y := tm_y + 22;
		endif
	endforeach

	TBM_Paging( tm_gump, tm_height, tm_page, tm_pages, tm_built + " of " + tm_list.size() + " families built" );
	var tm_answer := GFSendGump( who, tm_gump );
	return CInt( tm_answer[0] );

endfunction

// The pens of one family, two columns, each with Go and Respawn. Returns the button, 0 when closed.
function TBM_ShowMonsters( who, tm_family, tm_list, byref tm_page, tm_note )

	var tm_pens := TBM_PensOf( tm_family );
	var tm_per_page := 2 * TBM_PER_COL;
	var tm_pages := CInt( ( tm_pens.size() + tm_per_page - 1 ) / tm_per_page );
	if( tm_pages < 1 )
		tm_pages := 1;
	endif
	if( tm_page > tm_pages )
		tm_page := tm_pages;
	elseif( tm_page < 1 )
		tm_page := 1;
	endif
	var tm_height := 150 + TBM_PER_COL * 22;
	var tm_gump := GFCreateGump( 60, 60, TBM_WIDTH, tm_height );
	GFPage( tm_gump, 0 );
	GFResizePic( tm_gump, 0, 0, 9270, TBM_WIDTH, tm_height );
	var tm_y := TBM_Head( who, tm_gump, TBM_TitleOf( tm_family, tm_list ) + ": " + tm_pens.size() + " pens", tm_note );

	GFAddButton( tm_gump, 24, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_FAMILIES );
	GFTextLine( tm_gump, 42, tm_y, TBM_HUE_TEXT, "Back to the families" );
	GFAddButton( tm_gump, 260, tm_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_LEGEND );
	GFTextLine( tm_gump, 278, tm_y, TBM_HUE_TEXT, "Legend" );
	GFTextLine( tm_gump, 350, tm_y, TBM_HUE_NOTE, "colour = loot tier, 11 at the top" );
	tm_y := tm_y + 24;

	if( !tm_pens.size() )
		GFTextLine( tm_gump, 24, tm_y, TBM_HUE_NOTE, "Nothing of this family is built right now." );
	endif
	var tm_n;
	for( tm_n := ( tm_page - 1 ) * tm_per_page + 1; tm_n <= tm_page * tm_per_page; tm_n := tm_n + 1 )
		if( tm_n <= tm_pens.size() )
			var tm_place := tm_n - ( tm_page - 1 ) * tm_per_page - 1;
			var tm_x := 24 + CInt( tm_place / TBM_PER_COL ) * TBM_COL_WIDTH, tm_row_y := tm_y + ( tm_place % TBM_PER_COL ) * 22;
			var tm_entry := tm_pens[tm_n];
			var tm_pen := tm_entry.pen;
			var tm_text := CStr( tm_pen.name );
			if( tm_pen.boss )
				tm_text := tm_text + " *";
			endif
			if( !TBM_PenHasMonster( tm_pen ) )
				tm_text := tm_text + " (empty)";
			endif
			GFTextCrop( tm_gump, tm_x, tm_row_y, 175, 20, TBM_TierHue( tm_entry.tier ), tm_text );
			GFAddButton( tm_gump, tm_x + 180, tm_row_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_PEN_GO + tm_n );
			GFTextLine( tm_gump, tm_x + 198, tm_row_y, TBM_HUE_TEXT, "Go" );
			GFAddButton( tm_gump, tm_x + 225, tm_row_y + 3, 2117, 2118, GF_CLOSE_BTN, TBM_PEN_NEW + tm_n );
			GFTextLine( tm_gump, tm_x + 243, tm_row_y, TBM_HUE_TEXT, "Respawn" );
		endif
	endfor

	TBM_Paging( tm_gump, tm_height, tm_page, tm_pages, "" );
	var tm_answer := GFSendGump( who, tm_gump );
	return CInt( tm_answer[0] );

endfunction

// Go or Respawn on the monster page. Returns "gone" when the player was moved to the pen, else a line for the window.
function TBM_PenButton( who, tm_family, tm_button )

	var tm_pens := TBM_PensOf( tm_family );
	var tm_n := tm_button - TBM_PEN_GO;
	var tm_respawn := 0;
	if( tm_button >= TBM_PEN_NEW )
		tm_n := tm_button - TBM_PEN_NEW;
		tm_respawn := 1;
	endif
	if( tm_n < 1 or tm_n > tm_pens.size() )
		return "That pen has just been removed.";
	endif
	var tm_entry := tm_pens[tm_n];
	var tm_pen := tm_entry.pen;
	if( tm_respawn )
		return TBM_FillPen( who, tm_pen );
	endif
	if( !TC_MayTravel( who ) )
		return "";
	endif
	var tm_all := TB_Squares();
	if( !tm_all.exists( tm_entry.key ) )
		SendSysMessage( who, "That pen has just been removed.", color := 33 );
		return "gone";
	endif
	var tm_spot := TB_PenSpot( tm_pen );
	if( TB_MoveWithPets( who, tm_spot.x, tm_spot.y, 0, TB_REALM ) )
		SendSysMessage( who, "This is the pen of: " + tm_pen.name + ".", color := 66 );
	endif
	return "gone";

endfunction

// 1 while the pen's monster is alive.
function TBM_PenHasMonster( tm_pen )

	var tm_point := SystemFindObjectBySerial( CInt( tm_pen.point ) );
	if( !tm_point )
		return 0;
	endif
	var tm_serials := GetObjProperty( tm_point, PROPID_SPAWNPOINT_SPAWNED_OBJECTS );
	if( TypeOf( tm_serials ) != "Array" )
		return 0;
	endif
	foreach tm_serial in tm_serials
		var tm_mob := SystemFindObjectBySerial( CInt( tm_serial ) );
		if( tm_mob )
			if( !tm_mob.dead )
				return 1;
			endif
		endif
	endforeach
	return 0;

endfunction

// A player may only fill an empty pen; staff may always, which takes away what is in it.
function TBM_FillPen( who, tm_pen )

	if( who.cmdlevel < TB_STAFF and TBM_PenHasMonster( tm_pen ) )
		return tm_pen.name + " is still alive. You can respawn a pen once its monster is dead.";	// 2026-12-18: no "The " in front (names carry their own)
	endif
	if( !TB_RespawnPen( tm_pen ) )
		return "The spawnpoint of this pen is gone. Staff must remove the family and build it again.";
	endif
	return "A fresh " + tm_pen.name + " is on its way.";

endfunction

function TBM_RespawnHere( who )

	var tm_pen := TB_PenAround( who );
	if( !tm_pen )
		return "Stand in front of a pen of the test bed first.";
	endif
	return TBM_FillPen( who, tm_pen );

endfunction

function TBM_IsStaff( who )

	if( who.cmdlevel < TB_STAFF )
		SendSysMessage( who, "Only staff can do that.", color := 33 );
		return 0;
	endif
	set_script_option( SCRIPTOPT_NO_RUNAWAY, 1 );
	return 1;

endfunction

// Build, or with tm_again Rebuild: remove first, then build.
function TBM_StaffBuild( who, tm_key, tm_again )

	if( !TBM_IsStaff( who ) )
		return "";
	endif
	if( tm_again )
		if( !YesNo( who, "Rebuild " + tm_key + "? Its pens and monsters are removed first.", "Yes, rebuild", "No" ) )
			return "Nothing was changed.";
		endif
		if( TBM_RemoveType( who, tm_key ) < 0 )	// 2026-12-18 (code review): busy, so nothing was removed: do not build on top
			return "Not rebuilt: the test bed is being changed right now. Try again in a moment.";
		endif
	endif
	if( TC_Build( who, tm_key ) )
		return "Built: " + tm_key + ".";
	endif
	return "Not built: see the message in your journal.";

endfunction

function TBM_StaffRemove( who, tm_entry )

	if( !TBM_IsStaff( who ) )
		return "";
	endif
	if( !YesNo( who, "Remove " + tm_entry.title + " with all its pens and monsters?", "Yes, remove", "No" ) )
		return "Nothing was changed.";
	endif
	var tm_count := TBM_RemoveType( who, tm_entry.key );	// 2026-12-18 (code review): report what really happened
	if( tm_count < 0 )
		return "Not removed: the test bed is being changed right now. Try again in a moment.";
	elseif( !tm_count )
		return "Nothing to remove: " + tm_entry.title + " is not built.";
	endif
	return "Removed: " + tm_entry.title + ".";

endfunction

// Every row of a slay type, whatever word it was built with ("orc", or an old "orcs" and "goblins"). Returns how many, or -1 when
// another build or remove is running and nothing was done (2026-12-18).
function TBM_RemoveType( who, tm_key )

	var tm_families := TBM_FamiliesOf( tm_key );
	if( !tm_families.size() )
		return 0;
	endif
	if( !TC_Claim( who ) )
		return -1;
	endif
	SendSysMessage( who, "Removing...", color := 88 );
	var tm_count := 0;
	foreach tm_family in tm_families
		tm_count := tm_count + TB_RemoveFamily( tm_family );
	endforeach
	EraseGlobalProperty( "#TestBedBusy" );
	SendSysMessage( who, tm_count + " row(s) of pens removed.", color := 66 );
	return tm_count;

endfunction

function TBM_RemoveAll( who )

	if( !TBM_IsStaff( who ) )
		return "";
	endif
	if( !YesNo( who, "Remove the WHOLE test bed, the main center included?", "Yes, remove all", "No" ) )
		return "Nothing was changed.";
	endif
	// 2026-12-21 (review): -1 = another build or remove is running and nothing was done
	if( TC_Remove( who, "all" ) < 0 )
		return "Not removed: the test bed is being changed right now. Try again in a moment.";
	endif
	return "The test bed is gone.";

endfunction

// Every REWORKED family and the champions that are not built yet (2026-12-17: the old ones only by their own Build button). One that shares a section
// with something already built is skipped by TC_Build itself.
function TBM_BuildAll( who, tm_list )

	if( !TBM_IsStaff( who ) )
		return "";
	endif
	var tm_count := 0;
	foreach tm_entry in tm_list
		var tm_built_rows := TBM_RowsOf( tm_entry.key );
		if( !tm_built_rows.size() and tm_entry.reworked )	// 2026-12-17: only the gold ones (reworked, and the champions)
			if( TC_Build( who, tm_entry.key ) )
				tm_count := tm_count + 1;
			endif
		endif
	endforeach
	return tm_count + " reworked families built.";

endfunction

// ---------------------------------------------------------------------------------------------------- travel

// May this player be moved now? Says why not. Outside the test bed they stand still for 5 seconds first, so the command is no
// way out of a fight.
function TC_MayTravel( who )

	if( who.cmdlevel )
		return 1;
	endif
	// 2026-12-17: a new character leaves the race plaza by choosing a race, not through the test bed
	if( PLAZA_Contains( who ) and !who.title_race )
		SendSysMessage( who, "Choose your race first. The guides here will help you.", color := 33 );
		return 0;
	endif
	var tc_lobby := TB_EntryOf( TB_LOBBY );
	var tc_map := TB_REALM;
	if( HasPolicy( GetAreaPolicyMaskAtLocation( tc_lobby.x, tc_lobby.y, tc_map ), AREA_POLICY_FORBIDDEN ) )
		SendSysMessage( who, "The test bed is closed.", color := 33 );
		return 0;
	endif
	if( TB_SquareOf( who ) != "" )
		return 1;	// here already, also as a ghost: the healer is in the center
	endif
	if( who.dead )
		SendSysMessage( who, "You can't do that while you are dead.", color := 33 );
		return 0;
	endif
	var tc_acct := who.acct;
	if( CInt( tc_acct.GetProp( PROPID_ACCOUNT_RELEASE_TIME ) ) )
		SendSysMessage( who, "You can't leave jail that way.", color := 33 );
		return 0;
	endif
	if( GetObjProperty( who, "pvping" ) or GetObjProperty( who, "bmPlayer" ) or GetObjProperty( who, "cwarring" ) or who.house_editing )
		SendSysMessage( who, "Finish what you are doing first.", color := 33 );
		return 0;
	endif

	SendSysMessage( who, "Stand still for " + TB_STILL_SECONDS + " seconds...", color := 88 );
	var tc_x := who.x, tc_y := who.y, tc_health := GetHP( who );
	var tc_n;
	for( tc_n := 1; tc_n <= TB_STILL_SECONDS; tc_n := tc_n + 1 )
		Sleep( 1 );
		if( !who or who.dead )
			return 0;
		endif
		if( who.x != tc_x or who.y != tc_y )
			SendSysMessage( who, "You moved, so you stay here.", color := 33 );
			return 0;
		endif
		if( GetHP( who ) < tc_health )
			SendSysMessage( who, "You were hurt, so you stay here.", color := 33 );
			return 0;
		endif
		tc_health := GetHP( who );
	endfor
	return 1;

endfunction

function TC_GoToCenter( who )

	var tc_all := TB_Squares();
	if( !tc_all.exists( TB_LOBBY ) )
		SendSysMessage( who, "The test bed has not been built yet.", color := 33 );
		if( who.cmdlevel >= TB_STAFF )
			SendSysMessage( who, "Build a family first: .testbed, then Build in the window.", color := 88 );
		endif
		return 0;
	endif
	if( !TC_MayTravel( who ) )
		return 0;
	endif
	if( !TB_SendToCenter( who ) )
		return 0;
	endif
	// 2026-12-17: the window replaced the family moongates of the main center
	SendSysMessage( who, "Welcome to the test bed. Type .testbed or double-click a moongate for the menu of every family and pen.", color := 66 );
	SendSysMessage( who, ".testbed <monster> goes straight to a pen, .testbed leave goes to Shandalaar.", color := 88 );
	return 1;

endfunction

// The first row of a slay type, from the window (2026-12-22; it was its first square). Champions: the entry of their first square.
function TC_GoToFamily( who, tc_family )

	var tc_rows := TBM_RowsOf( tc_family );
	if( !tc_rows.size() )
		SendSysMessage( who, "That family is not built right now.", color := 33 );
		return 0;
	endif
	if( !TC_MayTravel( who ) )
		return 0;
	endif
	var tc_first := tc_rows[1];
	var tc_spot := TB_EntryOf( tc_first.key );
	if( tc_first.row >= 0 )
		tc_spot := TB_RowSpot( tc_first.key, tc_first.small, tc_first.row );
	endif
	if( !TB_MoveWithPets( who, tc_spot.x, tc_spot.y, 0, TB_REALM ) )
		return 0;
	endif
	SendSysMessage( who, "The first pens of this family are just east of you. A healer and an innkeeper stand near the south end of this lane.", color := 66 );
	return 1;

endfunction

function TC_Leave( who )

	if( TB_SquareOf( who ) == "" )
		SendSysMessage( who, "You are not in the test bed.", color := 33 );
		return 0;
	endif
	if( who.dead )
		SendSysMessage( who, "You can't do that while you are dead.", color := 33 );
		return 0;
	endif
	return TB_SendOut( who );

endfunction

function TC_GoToMonster( who, tc_text )

	var tc_found := 0, tc_exact := 0;
	var tc_others := array{};
	var tc_all := TB_Squares();
	foreach tc_key in ( tc_all.keys() )
		var tc_square := tc_all[tc_key];
		var tc_pens := array{};
		if( CInt( tc_square.layout ) == TB_LAYOUT )
			tc_pens := tc_square.pens;
		endif
		foreach tc_pen in tc_pens
			var tc_name := Lower( tc_pen.name );
			var tc_template := Lower( tc_pen.template );
			var tc_hit := 0;
			if( tc_name == tc_text or tc_template == tc_text )
				tc_hit := 2;
			elseif( Find( tc_name, tc_text, 1 ) or Find( tc_template, tc_text, 1 ) )
				tc_hit := 1;
			endif
			if( tc_hit )
				if( !tc_found or ( tc_hit == 2 and !tc_exact ) )
					// the exact name beats everything found so far
					if( tc_found )
						tc_others.append( tc_found.name );
					endif
					tc_found := tc_pen;
					if( tc_hit == 2 )
						tc_exact := 1;
					endif
				else
					tc_others.append( tc_pen.name );
				endif
			endif
		endforeach
	endforeach
	if( !tc_found )
		SendSysMessage( who, "No pen in the test bed holds \"" + tc_text + "\".", color := 33 );
		return 0;
	endif
	if( !TC_MayTravel( who ) )
		return 0;
	endif
	var tc_spot := TB_PenSpot( tc_found );
	if( !TB_MoveWithPets( who, tc_spot.x, tc_spot.y, 0, TB_REALM ) )
		return 0;
	endif
	SendSysMessage( who, "This is the pen of: " + tc_found.name + ".", color := 66 );
	if( tc_others.size() )
		var tc_line := "";
		foreach tc_other in tc_others
			if( _tc_other_iter <= 8 )
				if( tc_line != "" )
					tc_line := tc_line + ", ";
				endif
				tc_line := tc_line + tc_other;
			endif
		endforeach
		SendSysMessage( who, "Also found: " + tc_line, color := 88 );
	endif
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------------- staff

// 1 when nobody else is building or removing. "#": gone after a restart, so a cut-short build never locks it for good.
function TC_Claim( who )

	if( GetGlobalProperty( "#TestBedBusy" ) )
		SendSysMessage( who, "The test bed is being changed right now. Try again in a minute.", color := 33 );
		return 0;
	endif
	SetGlobalProperty( "#TestBedBusy", 1 );
	return 1;

endfunction

function TC_Build( who, tc_word )

	var tc_sections := array{};
	if( tc_word != "" )
		tc_sections := TB_SectionsFor( tc_word );
	endif
	if( !tc_sections.size() )
		var tc_line := "";
		foreach tc_type in ( TB_SlayTypes() )
			if( tc_line != "" )
				tc_line := tc_line + ", ";
			endif
			tc_line := tc_line + Lower( tc_type );
		endforeach
		SendSysMessage( who, "Usage: .testbed build <slay type>: " + tc_line, color := 33 );
		SendSysMessage( who, "Or one part of it: goblins, kobolds, minotaurs, orcclans, solen, or any section or clan name.", color := 33 );
		return 0;
	endif

	// no section twice (solen and broodkin overlap), and nothing beside pens of the old kind
	var tc_all := TB_Squares();
	foreach tc_key in ( tc_all.keys() )
		var tc_square := tc_all[tc_key];
		if( CInt( tc_square.layout ) != TB_LAYOUT )
			SendSysMessage( who, "The test bed was built the old way. Use .testbed remove all first, then build every family again.", color := 33 );
			return 0;
		endif
		foreach tc_part in ( TB_PartsOf( tc_square ) )
			var tc_there := tc_part.sections;
			foreach tc_section in tc_sections
				if( tc_section in tc_there )
					SendSysMessage( who, TB_SectionName( tc_section ) + " is built already. Use .testbed remove " + tc_part.family + " first.", color := 33 );
					return 0;
				endif
			endforeach
		endforeach
	endforeach

	if( !TC_Claim( who ) )
		return 0;
	endif
	var tc_family := TC_FamilyName( tc_word, tc_sections );
	var tc_title := Upper( SubStr( tc_family, 1, 1 ) ) + SubStr( tc_family, 2, Len( tc_family ) - 1 );
	if( tc_sections.size() == 1 )
		tc_title := TB_SectionName( tc_sections[1] );
	endif
	SendSysMessage( who, "Building " + tc_title + "...", color := 88 );
	var tc_done := TB_BuildFamily( tc_family, tc_title, tc_sections );
	EraseGlobalProperty( "#TestBedBusy" );
	SendSysMessage( who, tc_title + ": " + tc_done.monsters + " monster(s) in " + tc_done.squares + " square(s).", color := 66 );
	if( tc_done.missing )
		SendSysMessage( who, "No free square left for " + tc_done.missing + " monster(s).", color := 33 );
	endif
	return 1;

endfunction

// One name for a family, whatever word was used for it: "gazer" and "gazers" are both "beholder".
function TC_FamilyName( tc_word, tc_sections )

	// 2026-12-17: a slay type is one family: "orc" and "orcs" are both "orc" (orcs, goblins, kobolds and minotaurs together)
	var tc_type := TB_TypeOfWord( tc_word );
	if( tc_type != "" )
		return Lower( tc_type );
	endif
	if( tc_word == "goblin" or tc_word == "kobold" or tc_word == "minotaur" )
		return tc_word + "s";
	endif
	if( tc_sections.size() > 1 )
		return tc_word;
	endif
	return Lower( tc_sections[1] );

endfunction

function TC_Remove( who, tc_word )

	if( tc_word == "" )
		SendSysMessage( who, "Usage: .testbed remove <family>, or .testbed remove all", color := 33 );
		return 0;
	endif
	if( !TC_Claim( who ) )
		return -1;	// 2026-12-21 (review): was 0, the same as "no squares"; TBM_RemoveAll tells them apart
	endif
	SendSysMessage( who, "Removing...", color := 88 );
	var tc_count := 0;
	if( tc_word == "all" )
		var tc_all := TB_Squares();
		foreach tc_key in ( tc_all.keys() )
			if( tc_key != TB_LOBBY )
				TB_ClearSquare( tc_key );
				tc_count := tc_count + 1;
			endif
		endforeach
		TB_ClearSquare( TB_LOBBY );
	else
		var tc_family := tc_word;
		var tc_sections := TB_SectionsFor( tc_word );
		if( tc_sections.size() and !TC_IsBuiltFamily( tc_word ) )	// 2026-12-17: an old "orcs" build is still removed by its own word
			tc_family := TC_FamilyName( tc_word, tc_sections );
		endif
		if( tc_family != "lobby" )
			tc_count := TB_RemoveFamily( tc_family );
		endif
	endif
	EraseGlobalProperty( "#TestBedBusy" );
	var tc_unit := " row(s) of pens removed.";
	if( tc_word == "all" )
		tc_unit := " square(s) removed.";
	endif
	SendSysMessage( who, tc_count + tc_unit, color := 66 );
	return tc_count;

endfunction

// 1 when some row was built under exactly this family word.
function TC_IsBuiltFamily( tc_word )

	var tc_all := TB_Squares();
	foreach tc_square in tc_all
		foreach tc_part in ( TB_PartsOf( tc_square ) )
			if( tc_part.family == tc_word )
				return 1;
			endif
		endforeach
	endforeach
	return 0;

endfunction

function TC_Respawn( who )

	var tc_pen := TB_PenAround( who );
	if( !tc_pen )
		SendSysMessage( who, "Stand in front of a pen of the test bed first.", color := 33 );
		return 0;
	endif
	if( !TB_RespawnPen( tc_pen ) )
		SendSysMessage( who, "The spawnpoint of this pen is gone. Remove the family and build it again.", color := 33 );
		return 0;
	endif
	SendSysMessage( who, "A fresh " + tc_pen.name + " is on its way.", color := 66 );
	return 1;

endfunction

function TC_List( who )

	var tc_all := TB_Squares();
	var tc_keys := tc_all.keys();
	if( !tc_keys.size() )
		SendSysMessage( who, "Nothing is built yet.", color := 33 );
		return 0;
	endif
	var tc_order := TB_SquareOrder();
	foreach tc_key in tc_keys
		var tc_spot := TB_EntryOf( tc_key );
		var tc_square := tc_all[tc_key];
		var tc_pens := tc_square.pens;
		var tc_families := array{}, tc_who := "";
		foreach tc_part in ( TB_PartsOf( tc_square ) )
			if( !( tc_part.family in tc_families ) )
				tc_families.append( tc_part.family );
				tc_who := tc_who + " " + tc_part.family;
			endif
		endforeach
		if( tc_who != "" )
			tc_who := " (" + SubStr( tc_who, 2, Len( tc_who ) - 1 ) + ")";
		endif
		var tc_area := "Test Bed Main Center";
		if( tc_key != TB_LOBBY )
			tc_area := "Test Bed " + ( tc_key in tc_order );
		endif
		SendSysMessage( who, tc_area + ": " + tc_square.label + tc_who + ": " + tc_pens.size() + " pens, entry at " + tc_spot.x + " " + tc_spot.y, color := 88 );
		if( CInt( tc_square.layout ) != TB_LAYOUT )
			SendSysMessage( who, "   built the old way: use .testbed remove all and build it again", color := 33 );
		endif
	endforeach
	return 1;

endfunction
