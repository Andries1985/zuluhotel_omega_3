/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	The area spawner windows, 2026-12-23: .areaspawner, .eventareaspawner and .npcpanel's "Open its spawner".
//
//	ASW_Main	one list: kind, map, find box, on/off, go there
//	ASW_Spawner	one spawner: its place and all its monsters in one table
//	ASW_Pick	what to add: family and rung, or part of a name
//
//	The windows stay open for minutes while monsters die and come back, so no loaded record is ever kept across one:
//	AS_SaveEntry, AS_SaveLocation and AS_RemoveEntry (areaspawnergump.inc) load it again and save it in one go.
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

use os;
use uo;
use cfgfile;
use datafile;
use basic;

include "include/npcdescnames";	// 2026-12-25: NpcDescElem and NpcDescNames, the NPCs of every npcdesc.cfg
include ":areaspawner:areaspawner";
include ":areaspawner:areaspawnergump";
include ":areaspawner:spawnplans";
include ":areaspawner:spawnplangump";

const ASW_WIDTH			:= 800;
const ASW_REFILL_MINUTES	:= 120;		// "At once" left empty: an emptied line is full again within this time

const ASW_GFX_FRAME		:= 9270;
const ASW_GFX_TABLE		:= 5054;
const ASW_GFX_FIELD		:= 40004;
const ASW_GFX_PLATE		:= 40019;	// 125 wide
const ASW_GFX_PLATE_ON		:= 40021;
const ASW_GFX_SMALL		:= 40018;	// 64 wide
const ASW_GFX_PREV		:= 40016;
const ASW_GFX_NEXT		:= 40017;
const ASW_GFX_X			:= 40015;
const ASW_GFX_OPEN_0		:= 4005;
const ASW_GFX_OPEN_1		:= 4007;
const ASW_GFX_TICK_0		:= 210;
const ASW_GFX_TICK_1		:= 211;

const ASW_HUE_TEXT		:= 1152;	// the client shows gump text one hue higher: 1153, white
const ASW_WHITE			:= "#FFFFFF";
const ASW_DIM			:= "#B8C4D0";
const ASW_GOLD			:= "#FFD76A";
const ASW_GREEN			:= "#7BE07B";
const ASW_YELLOW		:= "#FFD23F";
const ASW_RED			:= "#FF8A7A";

const ASW_ROWS			:= 12;		// spawners per page
const ASW_ENTRY_ROWS		:= 9;		// monster lines per page
const ASW_PICK_ROWS		:= 10;
const ASW_AREA_ROWS		:= 28;		// two columns of 14
const ASW_FAMILY_ROWS		:= 45;		// three columns of 15

// main window
const ASW_BTN_KIND		:= 10;		// + 1 to 5
const ASW_BTN_REALM		:= 20;		// + 1 to 6
const ASW_BTN_REGULAR		:= 31;
const ASW_BTN_EVENT		:= 32;
const ASW_BTN_FIND		:= 33;
const ASW_BTN_SHOWALL		:= 34;
const ASW_BTN_PROBLEMS		:= 35;
const ASW_BTN_CREATE		:= 36;
const ASW_BTN_PREV		:= 37;
const ASW_BTN_NEXT		:= 38;
const ASW_BTN_PLANS		:= 39;
const ASW_BTN_GROUPLIST		:= 40;
// one spawner
const ASW_BTN_ONOFF		:= 51;
const ASW_BTN_NAMEDAREA		:= 52;
const ASW_BTN_CORNERS		:= 53;
const ASW_BTN_GOTHERE		:= 54;
const ASW_BTN_WATER		:= 55;
const ASW_BTN_ADDLINES		:= 56;
const ASW_BTN_SAVE		:= 57;
const ASW_BTN_REFILL		:= 58;
const ASW_BTN_DELETE		:= 59;
const ASW_BTN_BACK		:= 60;
const ASW_BTN_WILD		:= 61;
const ASW_BTN_FAMILIES		:= 62;
const ASW_BTN_HERE		:= 63;
const ASW_BTN_YES		:= 64;
// rows
const ASW_BTN_ROW_A		:= 100;		// on/off, tick, or pick
const ASW_BTN_ROW_B		:= 200;		// open, or change what it is
const ASW_BTN_ROW_C		:= 300;		// go there, or remove

const ASW_TXT_FIND		:= 500;
const ASW_TXT_NEW		:= 501;
const ASW_TXT_X1		:= 502;
const ASW_TXT_Y1		:= 503;
const ASW_TXT_X2		:= 504;
const ASW_TXT_Y2		:= 505;
const ASW_TXT_AMOUNT		:= 506;
const ASW_TXT_FEWEST		:= 600;		// + row
const ASW_TXT_MOST		:= 620;
const ASW_TXT_MINUTES		:= 640;
const ASW_TXT_ONCE		:= 660;

var asw_group_index := 0;	// filled by ASW_Groups() the first time a window needs it


// ------------------------------------------------------------------------------------------------ drawing

function ASW_New( height, title, sub := "" )
	var g := struct{ layout := array{ "page 0", "resizepic 0 0 "+CStr( ASW_GFX_FRAME )+" "+CStr( ASW_WIDTH )+" "+CStr( height ) }, data := array{} };
	ASW_Label( g, 24, 18, 520, "<BIG>"+title+"</BIG>", ASW_GOLD );
	if( sub != "" )
		ASW_Label( g, 24, 40, 740, sub, ASW_DIM );
	endif
	return g;
endfunction


// Text in an exact colour. Never over a button: the client gives the click to the text.
function ASW_Label( byref g, x, y, width, text, color := ASW_WHITE, height := 20 )
	g.layout.append( "htmlgump "+CStr( x )+" "+CStr( y )+" "+CStr( width )+" "+CStr( height )+" "+CStr( g.data.size() )+" 0 0" );
	g.data.append( "<BASEFONT COLOR="+color+">"+CStr( text ) );
endfunction


function ASW_Art( byref g, x, y, id, gfx_0, gfx_1 )
	g.layout.append( "button "+CStr( x )+" "+CStr( y )+" "+CStr( gfx_0 )+" "+CStr( gfx_1 )+" 1 0 "+CStr( id ) );
endfunction


// A word on a plate; the whole plate is the button. small = the 64 wide one.
function ASW_Plate( byref g, x, y, id, word, chosen := 0, small := 0 )
	var gfx := small ? ASW_GFX_SMALL : ASW_GFX_PLATE;
	var width := small ? 64 : 125;
	if( chosen )
		gfx := ASW_GFX_PLATE_ON;
	endif
	ASW_Art( g, x, y, id, gfx, gfx );
	var indent := CInt( ( width - Len( word ) * 7 ) / 2 );
	if( indent < 5 )
		indent := 5;
	endif
	g.layout.append( "text "+CStr( x + indent )+" "+CStr( y + 2 )+" "+CStr( ASW_HUE_TEXT )+" "+CStr( g.data.size() ) );
	g.data.append( word );
endfunction


function ASW_Tick( byref g, x, y, id, ticked )
	var gfx := ticked ? ASW_GFX_TICK_1 : ASW_GFX_TICK_0;
	ASW_Art( g, x, y, id, gfx, gfx );
endfunction


function ASW_Field( byref g, x, y, width, id, value )
	g.layout.append( "gumppictiled "+CStr( x )+" "+CStr( y )+" "+CStr( width )+" 22 "+CStr( ASW_GFX_FIELD ) );
	g.layout.append( "textentry "+CStr( x + 5 )+" "+CStr( y + 2 )+" "+CStr( width - 8 )+" 20 "+CStr( ASW_HUE_TEXT )+" "+CStr( id )+" "+CStr( g.data.size() ) );
	g.data.append( CStr( value ) );
endfunction


function ASW_Panel( byref g, x, y, width, height )
	g.layout.append( "resizepic "+CStr( x )+" "+CStr( y )+" "+CStr( ASW_GFX_TABLE )+" "+CStr( width )+" "+CStr( height ) );
endfunction


function ASW_Pages( byref g, x, y, page, pages )
	if( pages < 2 )
		return;
	endif
	ASW_Label( g, x, y + 2, 100, "Page "+CStr( page )+" of "+CStr( pages ), ASW_DIM );
	if( page > 1 )
		ASW_Art( g, x + 105, y, ASW_BTN_PREV, ASW_GFX_PREV, ASW_GFX_PREV );
	endif
	if( page < pages )
		ASW_Art( g, x + 142, y, ASW_BTN_NEXT, ASW_GFX_NEXT, ASW_GFX_NEXT );
	endif
endfunction


function ASW_Send( who, g )
	var answer := SendDialogGump( who, g.layout, g.data, 40, 40 );
	// 2026-12-23: a window with typing fields that is closed answers button 1 instead of 0; no button here is number 1
	if( CInt( answer[0] ) == 1 )
		return 0;
	endif
	return answer;
endfunction


// What was typed in a field ("" when the client sent none).
function ASW_Typed( answer, id )
	var typed := answer[id];
	if( !typed )
		return "";
	endif
	return Trim( CStr( typed ) - ( CStr( id )+": " ) );
endfunction


function ASW_PageCount( count, per_page )
	if( count < 1 )
		return 1;
	endif
	return CInt( ( count - 1 ) / per_page ) + 1;
endfunction


function ASW_Confirm( who, question, yes_word )
	var g := ASW_New( 130, "Are you sure?" );
	ASW_Label( g, 24, 46, 750, question );
	ASW_Plate( g, 24, 88, ASW_BTN_YES, yes_word );
	ASW_Plate( g, 160, 88, ASW_BTN_BACK, "No, go back" );
	var answer := ASW_Send( who, g );
	return ( CInt( answer[0] ) == ASW_BTN_YES );
endfunction


// ------------------------------------------------------------------------------------------------ words

function ASW_KindName( kind )
	case( kind )
		"area":		return "Areas";
		"individual":	return "One spot";
		"customnpc":	return "Custom NPCs";
		"item":		return "Items";
		"chest":	return "Chests";
	endcase
	return kind;
endfunction


function ASW_RealmName( realm )
	case( realm )
		"britannia":		return "Old Britannia";
		"britannia_alt":	return "Sosaria";
		"malas":		return "Malas";
		"tokuno":		return "Tokuno";
		"ilshenar":		return "Ilshenar";
		"termur":		return "Ter Mur";
	endcase
	return realm;
endfunction


// The maps in the order of the buttons: the ones in play first.
function ASW_Realms()
	return array{ "britannia_alt", "malas", "tokuno", "ilshenar", "termur", "britannia" };
endfunction


// A spawner made by a spawn plan is called plan_<block>; the plan file has its real title.
function ASW_SpawnerTitle( name )
	if( SubStr( name, 1, 5 ) == SPAWNPLAN_NAME_PREFIX )
		var elem := FindConfigElem( SP_Cfg(), SubStr( name, 6, Len( name ) ) );
		if( elem )
			var title := SP_Str( elem, "Title" );
			if( title != "" )
				return title;
			endif
		endif
	endif
	return name;
endfunction


function ASW_CfgWord( elem, prop )
	var value := GetConfigString( elem, prop );
	if( value == error )
		return "";
	endif
	return CStr( value );
endfunction


function ASW_NpcName( template )
	var elem := NpcDescElem( CStr( template ) );
	if( !elem )
		return CStr( template );
	endif
	var name := Trim( StrReplace( ASW_CfgWord( elem, "Name" ), "<random>", "" ) );
	if( name == "" )
		return CStr( template );
	endif
	return name;
endfunction


// 0 to 8 for the nine rungs (rung 1 to 3, harder low to high, lesser boss, boss, super boss), -1 for anything else.
function ASW_RungOf( last_word )
	case( last_word )
		"Peons":	return 0;
		"Rung1":	return 0;
		"Warband":	return 1;
		"Rung2":	return 1;
		"Horde":	return 2;
		"Rung3":	return 2;
		"HarderLow":	return 3;
		"HarderMedium":	return 4;
		"HarderHigh":	return 5;
		"Elders":	return 6;
		"Archons":	return 7;
		"Titans":	return 8;
	endcase
	return -1;
endfunction


function ASW_RungName( rung )
	var names := array{ "rung 1", "rung 2", "rung 3", "harder low", "harder medium", "harder high", "lesser boss", "boss", "super boss" };
	return names[rung + 1];
endfunction


// The usual timers in minutes (Alryc's spawn rules, 2026-12-23).
function ASW_RungMinutes( rung )
	if( rung < 0 )
		return 5;
	endif
	var minutes := array{ 5, 15, 30, 5, 15, 30, 60, 90, 120 };
	return minutes[rung + 1];
endfunction


// How many have to come back per timer so that an emptied line is full again in two hours.
function ASW_OnceFor( most, minutes )
	var need := CInt( most ) * CInt( minutes );
	var once := CInt( need / ASW_REFILL_MINUTES );
	if( once * ASW_REFILL_MINUTES < need )
		once := once + 1;
	endif
	if( once > CInt( most ) )
		once := most;
	endif
	return ClampEntryBatch( once );
endfunction


function ASW_FullAgain( entry )
	var rounds := CInt( ( CInt( entry.max ) - 1 ) / ClampEntryBatch( entry.per_spawn ) ) + 1;
	var minutes := rounds * CInt( entry.frequency / 60 );
	if( minutes < 60 )
		return CStr( minutes )+" min";
	endif
	var rest := minutes % 60;
	return CStr( CInt( minutes / 60 ) )+" h"+( rest ? " "+CStr( rest ) : "" );
endfunction


// Every group of areagroups.cfg: "Longtooth_Warband" is family "Longtooth", rung 1. Read once per window.
function ASW_Groups()
	if( asw_group_index )
		return asw_group_index;
	endif
	var found := array{};
	var cfg := ReadConfigFile( AREASPAWNER_CFG );
	if( cfg )
		var ids := GetConfigIntKeys( cfg );
		ids.sort();
		foreach id in ids
			var label := ASW_CfgWord( cfg[id], "label" );
			var family := label;
			var last_word := "";
			var i;
			for( i := Len( label ); i > 1; i := i - 1 )
				if( label[i] == "_" )
					family := SubStr( label, 1, i - 1 );
					last_word := SubStr( label, i + 1, Len( label ) );
					break;
				endif
			endfor
			found.append( struct{ id := id, family := StrReplace( family, "_", " " ), last_word := last_word, rung := ASW_RungOf( last_word ) } );
		endforeach
	endif
	asw_group_index := found;
	return asw_group_index;
endfunction


function ASW_GroupTitle( group )
	if( group.rung >= 0 )
		return group.family+", "+ASW_RungName( group.rung );
	elseif( group.last_word != "" )
		return group.family+", "+group.last_word;
	endif
	return group.family;
endfunction


function ASW_GroupMembers( id )
	var elem := FindConfigElem( ReadConfigFile( AREASPAWNER_CFG ), CInt( id ) );
	if( !elem )
		return array{};
	endif
	return GetConfigStringArray( elem, "spawn" );
endfunction


// The monsters of a group, as many as fit in about room letters.
function ASW_MemberNames( id, room )
	var names := "";
	var members := ASW_GroupMembers( id );
	foreach template in members
		var name := ASW_NpcName( template );
		if( names != "" && Len( names ) + Len( name ) > room )
			names := names+" and "+CStr( members.size() - _template_iter + 1 )+" more";
			break;
		endif
		names := names+( names == "" ? "" : ", " )+name;
	endforeach
	return names;
endfunction


function ASW_EntryTitle( entry, prefix )
	case( entry.source )
		"group":
			var groups := ASW_Groups();
			foreach group in groups
				if( group.id == CInt( entry.ref ) )
					return ASW_GroupTitle( group );
				endif
			endforeach
			return "Group "+CStr( entry.ref )+" (not in the list)";
		"npc":
			return ASW_NpcName( entry.ref );
		"customnpc":
			if( entry.overrides )
				if( entry.overrides.name )
					return entry.overrides.name;
				endif
			endif
			return ASW_NpcName( entry.ref );
		"chestgroup":
			var elem := FindConfigElem( ReadConfigFile( ASW_ChestCfg( prefix ) ), CInt( entry.ref ) );
			if( elem )
				return ASW_CfgWord( elem, "label" );
			endif
			return "Chest "+CStr( entry.ref )+" (not in the list)";
	endcase
	return CStr( entry.ref );
endfunction


function ASW_ChestCfg( prefix )
	if( AreaSpawnerIsEventPrefix( prefix ) )
		return AREASPAWNER_EVENT_CHESTS_CFG;
	endif
	return AREASPAWNER_CHESTS_CFG;
endfunction


// Did its last try find no spot to stand? (the engine side pauses a line for good after a few of those)
function ASW_NoRoom( entry )
	if( entry.paused_reason )
		return 1;
	endif
	return ( CInt( entry.fail_cycles ) > 0 );
endfunction


// One line on how the spawner is doing.
function ASW_State( record )
	if( !record )
		return struct{ text := "Can't be read", color := ASW_RED, problem := 1 };
	endif
	if( !record.enabled )
		if( record.disabled_reason )
			return struct{ text := "Stopped itself: "+record.disabled_reason, color := ASW_RED, problem := 1 };
		endif
		return struct{ text := record.entries.size() ? "Off" : "Off, nothing in it yet", color := ASW_DIM, problem := 0 };
	endif
	if( !record.entries.size() )
		return struct{ text := "Nothing in it yet", color := ASW_YELLOW, problem := 1 };
	endif
	var up := 0;
	var target_sum := 0;
	var entries := record.entries;
	foreach entry in entries
		if( entry.config_error )
			return struct{ text := "Stuck: "+entry.config_error, color := ASW_RED, problem := 1 };
		elseif( ASW_NoRoom( entry ) )
			return struct{ text := entry.paused_reason ? "Stuck: no room" : "No room found so far", color := ASW_YELLOW, problem := 1 };
		endif
		up := up + entry.serials.size();
		target_sum := target_sum + entry.target;
	endforeach
	if( up < target_sum )
		return struct{ text := "Working, filling up", color := ASW_GREEN, problem := 0 };
	endif
	return struct{ text := "Working, full", color := ASW_GREEN, problem := 0 };
endfunction


// ------------------------------------------------------------------------------------------------ the list

function ASW_Main( who, is_event := 0 )
	set_script_option( SCRIPTOPT_NO_RUNAWAY, 1 );
	var kinds := AreaSpawnerKinds();
	var realms_shown := ASW_Realms();
	var view := struct{ kind := "area", realm := Lower( who.realm ), is_event := is_event, wanted := "", problems := 0, page := 1 };

	while( who )
		var prefix := AreaSpawnerKindPrefix( view.kind, view.is_event );
		var rows := ASW_MainRows( view, prefix );
		var pages := ASW_PageCount( rows.size(), ASW_ROWS );
		if( view.page > pages )
			view.page := pages;
		endif

		var g := ASW_New( 640, view.is_event ? "Event spawners" : "Area spawners" );
		ASW_Plate( g, 518, 16, ASW_BTN_REGULAR, "Regular", !view.is_event );
		ASW_Plate( g, 646, 16, ASW_BTN_EVENT, "Event", view.is_event );
		var i;
		for( i := 1; i <= kinds.size(); i := i + 1 )
			ASW_Plate( g, 18 + ( i - 1 ) * 128, 52, ASW_BTN_KIND + i, ASW_KindName( kinds[i] ), kinds[i] == view.kind );
		endfor
		for( i := 1; i <= realms_shown.size(); i := i + 1 )
			ASW_Plate( g, 18 + ( i - 1 ) * 128, 82, ASW_BTN_REALM + i, ASW_RealmName( realms_shown[i] ), realms_shown[i] == view.realm );
		endfor

		ASW_Label( g, 24, 120, 40, "Find" );
		ASW_Field( g, 62, 118, 220, ASW_TXT_FIND, view.wanted );
		ASW_Plate( g, 288, 118, ASW_BTN_FIND, "Find", 0, 1 );
		if( view.wanted != "" )
			ASW_Plate( g, 356, 118, ASW_BTN_SHOWALL, "Clear", 0, 1 );
		endif
		ASW_Tick( g, 440, 118, ASW_BTN_PROBLEMS, view.problems );
		ASW_Label( g, 466, 120, 140, "Only problems" );
		ASW_Label( g, 620, 120, 160, "<div align=right>"+CStr( rows.size() )+( rows.size() == 1 ? " spawner" : " spawners" )+"</div>", ASW_DIM );

		ASW_Panel( g, 16, 148, 768, 396 );
		ASW_Label( g, 30, 156, 30, "On", ASW_DIM );
		ASW_Label( g, 100, 156, 200, "Name", ASW_DIM );
		ASW_Label( g, 414, 156, 80, "Up now", ASW_DIM );
		ASW_Label( g, 494, 156, 200, "How it is doing", ASW_DIM );
		if( !rows.size() )
			ASW_Label( g, 100, 190, 660, ( view.wanted != "" || view.problems ) ? "Nothing matches." : "No spawners of this kind on this map yet. Make one below.", ASW_YELLOW );
		endif

		var shown := array{};
		for( i := ( view.page - 1 ) * ASW_ROWS + 1; i <= rows.size() && shown.size() < ASW_ROWS; i := i + 1 )
			var row := rows[i];
			shown.append( row );
			var slot := shown.size();
			var y := 180 + ( slot - 1 ) * 30;
			var record := LoadAreaSpawner( view.realm, row.name, prefix );
			var state := ASW_State( record );
			ASW_Tick( g, 28, y, ASW_BTN_ROW_A + slot, record.enabled );
			ASW_Art( g, 58, y - 1, ASW_BTN_ROW_B + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
			ASW_Label( g, 100, y + 1, 306, row.title );
			ASW_Label( g, 414, y + 1, 78, StrReplace( AreaSpawnerPopulationSummary( record ), "/", " of " ) );
			ASW_Label( g, 494, y + 1, 208, state.text, state.color );
			ASW_Plate( g, 708, y - 1, ASW_BTN_ROW_C + slot, "Go", 0, 1 );
		endfor

		ASW_Label( g, 24, 562, 90, "New spawner" );
		ASW_Field( g, 122, 560, 240, ASW_TXT_NEW, "" );
		ASW_Plate( g, 368, 560, ASW_BTN_CREATE, "Make", 0, 1 );
		ASW_Pages( g, 600, 560, view.page, pages );
		ASW_Plate( g, 18, 598, ASW_BTN_PLANS, "Spawn plans" );
		ASW_Plate( g, 146, 598, ASW_BTN_GROUPLIST, "Group list" );
		ASW_Label( g, 290, 600, 490, "The tick turns a spawner on or off at once. The arrow opens it.", ASW_DIM );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		if( !pressed )
			return;
		endif

		var typed_find := ASW_Typed( answer, ASW_TXT_FIND );
		if( typed_find != view.wanted )
			view.wanted := typed_find;
			view.page := 1;
		endif

		if( pressed > ASW_BTN_ROW_A )
			var idx := pressed % 100;
			if( idx < 1 || idx > shown.size() )
				continue;
			endif
			var name := shown[idx].name;
			case( pressed - idx )
				ASW_BTN_ROW_A:
					ASW_SetOn( who, view.realm, name, prefix );
				ASW_BTN_ROW_B:
					if( ASW_Spawner( who, view.realm, name, prefix ) == "close" )
						return;
					endif
				ASW_BTN_ROW_C:
					ASW_Go( who, view.realm, name, prefix );
			endcase
			continue;
		endif

		if( pressed > ASW_BTN_KIND && pressed <= ASW_BTN_KIND + kinds.size() )
			view.kind := kinds[pressed - ASW_BTN_KIND];
			view.page := 1;
			continue;
		elseif( pressed > ASW_BTN_REALM && pressed <= ASW_BTN_REALM + realms_shown.size() )
			view.realm := realms_shown[pressed - ASW_BTN_REALM];
			view.page := 1;
			continue;
		endif

		case( pressed )
			ASW_BTN_REGULAR:
				view.is_event := 0;
				view.page := 1;
			ASW_BTN_EVENT:
				view.is_event := 1;
				view.page := 1;
			ASW_BTN_SHOWALL:
				view.wanted := "";
				view.page := 1;
			ASW_BTN_PROBLEMS:
				view.problems := !view.problems;
				view.page := 1;
			ASW_BTN_PREV:
				view.page := view.page - 1;
			ASW_BTN_NEXT:
				view.page := view.page + 1;
			ASW_BTN_PLANS:
				SP_ShowPlanList( who );
			ASW_BTN_GROUPLIST:
				Start_Script( ":areaspawner:areaspawnergroupbrowser", who );
			ASW_BTN_CREATE:
				var new_name := ASW_Typed( answer, ASW_TXT_NEW );
				if( new_name == "" )
					SendSysMessage( who, "Type a name for the new spawner first.", 3, COLOR_RED );
				elseif( SubStr( new_name, 1, 5 ) == SPAWNPLAN_NAME_PREFIX )
					SendSysMessage( who, "Names that start with "+SPAWNPLAN_NAME_PREFIX+" belong to the spawn plans.", 3, COLOR_RED );
				elseif( !CreateAreaSpawner( view.realm, new_name, who, prefix ) )
					SendSysMessage( who, "There already is a spawner called "+new_name+" here.", 3, COLOR_RED );
				elseif( ASW_Spawner( who, view.realm, new_name, prefix ) == "close" )
					return;
				endif
		endcase
	endwhile
endfunction


// The spawners of one kind on one map, by title.
function ASW_MainRows( view, prefix )
	var sorted := array{};
	var names := GetAreaSpawnerNames( view.realm, prefix );
	foreach name in names
		sorted.append( ASW_SpawnerTitle( name )+"\t"+name );
	endforeach
	sorted.sort();

	var rows := array{};
	var wanted := Lower( view.wanted );
	foreach line in sorted
		var tab := Find( line, "\t", 1 );
		var row := struct{ title := SubStr( line, 1, tab - 1 ), name := SubStr( line, tab + 1, Len( line ) ) };
		if( wanted != "" )
			if( !Find( Lower( line ), wanted, 1 ) )
				continue;
			endif
		endif
		if( view.problems )
			var state := ASW_State( LoadAreaSpawner( view.realm, row.name, prefix ) );
			if( !state.problem )
				continue;
			endif
		endif
		rows.append( row );
	endforeach
	return rows;
endfunction


// Turns a spawner on or off, whichever it is not.
function ASW_SetOn( who, realm, name, prefix )
	set_critical( 1 );
	var record := LoadAreaSpawner( realm, name, prefix );
	if( !record )
		set_critical( 0 );
		SendSysMessage( who, "That spawner no longer exists.", 3, COLOR_RED );
		return 0;
	endif
	record.enabled := !record.enabled;
	record.disabled_reason := "";
	SaveAreaSpawner( realm, name, record, who, prefix );
	if( record.enabled )
		// what failed before it was off must not hold it back now; a kick saves, with nothing to kick the reset is saved here
		AreaSpawnerResetEntryCooldowns( record );
		if( !AreaSpawnerKickAllEntries( realm, name, prefix, record, 0 ) )
			SaveAreaSpawner( realm, name, record, who, prefix );
		endif
	endif
	set_critical( 0 );
	return 1;
endfunction


function ASW_Go( who, realm, name, prefix )
	var record := LoadAreaSpawner( realm, name, prefix );
	if( !record )
		return 0;
	endif
	if( !record.minx && !record.miny )
		SendSysMessage( who, "It has no place yet.", 3, COLOR_RED );
		return 0;
	endif
	var spot := SP_FindStandingSpot( realm, record.minx, record.maxx, record.miny, record.maxy );
	if( !spot )
		SendSysMessage( who, "No spot to stand on near the middle of it.", 3, COLOR_RED );
		return 0;
	endif
	MoveObjectToLocation( who, spot.x, spot.y, spot.z, realm, MOVEOBJECT_FORCELOCATION );
	return 1;
endfunction


// ------------------------------------------------------------------------------------------------ one spawner

// Returns "close" when the window was closed, "" for Back.
function ASW_Spawner( who, realm, name, prefix )
	set_script_option( SCRIPTOPT_NO_RUNAWAY, 1 );
	var kind := AreaSpawnerKindFromPrefix( prefix );
	var uses_box := AreaSpawnerKindUsesBox( kind );
	var things := ( kind == "item" ) ? "items" : ( ( kind == "chest" ) ? "chests" : "monsters" );	// the brackets are needed: a second ?: belongs to the whole first one here
	var page := 1;

	while( who )
		var record := LoadAreaSpawner( realm, name, prefix );
		if( !record )
			SendSysMessage( who, "That spawner no longer exists.", 3, COLOR_RED );
			return "";
		endif
		var state := ASW_State( record );
		var pages := ASW_PageCount( record.entries.size(), ASW_ENTRY_ROWS );
		if( page > pages )
			page := pages;
		endif

		var sub := ASW_RealmName( realm )+", "+Lower( ASW_KindName( kind ) )+( AreaSpawnerIsEventPrefix( prefix ) ? ", event" : "" );
		if( record.plan )
			sub := sub+". Made by the spawn plan "+SP_PlanTitle( record.plan )+": a rebuild of the plan undoes changes made here.";
		endif
		var g := ASW_New( 640, ASW_SpawnerTitle( name ), sub );

		// place
		ASW_Panel( g, 16, 66, 768, 106 );
		ASW_Tick( g, 28, 76, ASW_BTN_ONOFF, record.enabled );
		ASW_Label( g, 56, 78, 716, record.enabled ? "On. "+state.text : state.text+". Tick the box to turn it on.", state.color );
		if( uses_box )
			ASW_Label( g, 28, 108, 60, "From x" );
			ASW_Field( g, 78, 106, 56, ASW_TXT_X1, record.minx );
			ASW_Label( g, 140, 108, 12, "y" );
			ASW_Field( g, 154, 106, 56, ASW_TXT_Y1, record.miny );
			ASW_Label( g, 220, 108, 40, "to x" );
			ASW_Field( g, 250, 106, 56, ASW_TXT_X2, record.maxx );
			ASW_Label( g, 312, 108, 12, "y" );
			ASW_Field( g, 326, 106, 56, ASW_TXT_Y2, record.maxy );
			ASW_Plate( g, 392, 106, ASW_BTN_NAMEDAREA, "Pick an area" );
			ASW_Plate( g, 520, 106, ASW_BTN_CORNERS, "Click 2 corners" );
		else
			ASW_Label( g, 28, 108, 60, "Spot x" );
			ASW_Field( g, 78, 106, 56, ASW_TXT_X1, record.minx );
			ASW_Label( g, 140, 108, 12, "y" );
			ASW_Field( g, 154, 106, 56, ASW_TXT_Y1, record.miny );
			ASW_Plate( g, 392, 106, ASW_BTN_CORNERS, "Click the spot" );
		endif
		ASW_Plate( g, 648, 106, ASW_BTN_GOTHERE, "Go there" );
		if( kind != "item" && kind != "chest" )
			ASW_Tick( g, 28, 138, ASW_BTN_WATER, record.allow_water );
			ASW_Label( g, 56, 140, 200, "Also on water" );
		endif
		var place_note := record.area_label ? record.area_label : "";
		if( record.skip )
			if( record.skip.size() )
				place_note := place_note+( place_note == "" ? "" : ", " )+"leaves out "+CStr( record.skip.size() )+( record.skip.size() == 1 ? " part" : " parts" )+" of the box";
			endif
		endif
		ASW_Label( g, 392, 140, 380, place_note, ASW_DIM );

		// the table
		ASW_Panel( g, 16, 180, 768, 368 );
		ASW_Label( g, 72, 188, 240, "What", ASW_DIM );
		ASW_Label( g, 372, 188, 50, "Fewest", ASW_DIM );
		ASW_Label( g, 426, 188, 50, "Most", ASW_DIM );
		ASW_Label( g, 480, 188, 60, "Minutes", ASW_DIM );
		ASW_Label( g, 536, 188, 60, "At once", ASW_DIM );
		ASW_Label( g, 598, 188, 60, "Up now", ASW_DIM );
		ASW_Label( g, 660, 188, 80, "Full again", ASW_DIM );
		if( !record.entries.size() )
			ASW_Label( g, 72, 222, 690, "Nothing in it yet. Press Add "+things+".", ASW_YELLOW );
		endif

		var shown := array{};
		var i;
		for( i := ( page - 1 ) * ASW_ENTRY_ROWS + 1; i <= record.entries.size() && shown.size() < ASW_ENTRY_ROWS; i := i + 1 )
			var entry := record.entries[i];
			var slot := shown.size() + 1;
			var y := 212 + ( slot - 1 ) * 37;
			var line := struct{ id := entry.id, source := entry.source, ref := entry.ref, fewest := CStr( entry.min ), most := CStr( entry.max ),
				minutes := CStr( CInt( entry.frequency / 60 ) ), once := CStr( ClampEntryBatch( entry.per_spawn ) ) };
			shown.append( line );
			ASW_Art( g, 28, y - 1, ASW_BTN_ROW_B + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
			ASW_Label( g, 72, y - 2, 296, ASW_EntryTitle( entry, prefix ) );
			var note := "";
			var note_color := ASW_DIM;
			if( entry.config_error )
				note := entry.config_error;
				note_color := ASW_RED;
			elseif( ASW_NoRoom( entry ) )
				note := "No room for it in this box, "+CStr( entry.fail_cycles )+( entry.fail_cycles == 1 ? " try" : " tries" )+". Land or water?";
				note_color := ASW_YELLOW;
			elseif( entry.source == "group" )
				note := ASW_MemberNames( entry.ref, 36 );
			elseif( entry.source != "chestgroup" )
				note := CStr( entry.ref );
			endif
			ASW_Label( g, 72, y + 14, 296, "<SMALL>"+note+"</SMALL>", note_color, 18 );
			ASW_Field( g, 372, y, 44, ASW_TXT_FEWEST + slot, line.fewest );
			ASW_Field( g, 426, y, 44, ASW_TXT_MOST + slot, line.most );
			ASW_Field( g, 480, y, 44, ASW_TXT_MINUTES + slot, line.minutes );
			ASW_Field( g, 536, y, 44, ASW_TXT_ONCE + slot, line.once );
			ASW_Label( g, 598, y + 2, 60, CStr( entry.serials.size() )+" of "+CStr( entry.target ) );
			ASW_Label( g, 660, y + 2, 80, ASW_FullAgain( entry ) );
			ASW_Art( g, 748, y, ASW_BTN_ROW_C + slot, ASW_GFX_X, ASW_GFX_X );
		endfor

		ASW_Label( g, 24, 556, 560, "Leave At once empty and it is full again in 2 hours. Every button saves what you typed.", ASW_DIM );
		ASW_Pages( g, 600, 554, page, pages );
		ASW_Plate( g, 18, 594, ASW_BTN_ADDLINES, "Add "+things );
		ASW_Plate( g, 146, 594, ASW_BTN_SAVE, "Save" );
		ASW_Plate( g, 274, 594, ASW_BTN_REFILL, "Fresh start" );
		ASW_Plate( g, 402, 594, ASW_BTN_DELETE, "Delete" );
		ASW_Plate( g, 658, 594, ASW_BTN_BACK, "Back" );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		if( !pressed )
			return "close";
		endif

		ASW_SaveTyped( who, realm, name, prefix, uses_box, record, shown, answer );

		if( pressed > ASW_BTN_ROW_A )
			var idx := pressed % 100;
			if( idx >= 1 && idx <= shown.size() )
				if( pressed - idx == ASW_BTN_ROW_B )
					ASW_ChangeLine( who, realm, name, prefix, kind, shown[idx].id );
				elseif( pressed - idx == ASW_BTN_ROW_C )
					if( ASW_Confirm( who, "Take this line out? What it has standing around now goes too.", "Take it out" ) )
						AS_RemoveEntry( who, realm, name, prefix, shown[idx].id );
					endif
				endif
			endif
			continue;
		endif

		case( pressed )
			ASW_BTN_BACK:
				return "";
			ASW_BTN_PREV:
				page := page - 1;
			ASW_BTN_NEXT:
				page := page + 1;
			ASW_BTN_SAVE:
				SendSysMessage( who, "Saved.", 3, COLOR_GREEN );
			ASW_BTN_ONOFF:
				ASW_SetOn( who, realm, name, prefix );
			ASW_BTN_WATER:
				ASW_SetWater( who, realm, name, prefix );
			ASW_BTN_GOTHERE:
				ASW_Go( who, realm, name, prefix );
			ASW_BTN_NAMEDAREA:
				var area_id := ASW_PickArea( who, realm );
				if( area_id != "" )
					var box := LookupAreaCfgBox( realm, area_id );
					if( box )
						AS_SaveLocation( who, realm, name, prefix, box.label, CInt( box.minx ), CInt( box.maxx ), CInt( box.miny ), CInt( box.maxy ) );
						ASW_TryAgain( who, realm, name, prefix );
					endif
				endif
			ASW_BTN_CORNERS:
				ASW_ClickPlace( who, realm, name, prefix, uses_box );
			ASW_BTN_ADDLINES:
				ASW_AddLines( who, realm, name, prefix, kind );
				page := 99;
			ASW_BTN_REFILL:
				if( ASW_Confirm( who, "Everything of this spawner that is out there now goes, and all of it comes back at once.", "Fresh start" ) )
					Start_Script( ":areaspawner:areaspawnerfullrespawn", array{ realm, name, prefix } );
					Sleep( 2 );
				endif
			ASW_BTN_DELETE:
				if( ASW_Confirm( who, "Delete "+ASW_SpawnerTitle( name )+"? Everything it has standing around goes too.", "Delete it" ) )
					DeleteAreaSpawner( realm, name, prefix );
					SendSysMessage( who, "Deleted "+ASW_SpawnerTitle( name )+".", 3, COLOR_YELLOW );
					return "";
				endif
		endcase
	endwhile
	return "close";
endfunction


// Saves the place and the lines whose numbers were changed. A line that was left alone is not touched: saving one starts
// its timer again.
function ASW_SaveTyped( who, realm, name, prefix, uses_box, drawn, shown, answer )
	var x1 := CInt( ASW_Typed( answer, ASW_TXT_X1 ) );
	var y1 := CInt( ASW_Typed( answer, ASW_TXT_Y1 ) );
	var x2 := x1;
	var y2 := y1;
	if( uses_box )
		x2 := CInt( ASW_Typed( answer, ASW_TXT_X2 ) );
		y2 := CInt( ASW_Typed( answer, ASW_TXT_Y2 ) );
	endif
	if( x1 != CInt( drawn.minx ) || y1 != CInt( drawn.miny ) || x2 != CInt( drawn.maxx ) || y2 != CInt( drawn.maxy ) )
		// 2026-12-23: a half-typed box was saved as one from 0,0 and filled at once
		if( x1 < 1 || y1 < 1 || x2 < 1 || y2 < 1 )
			SendSysMessage( who, uses_box ? "The box was not saved: fill in all four numbers, 1 or higher." : "The place was not saved: fill in both numbers, 1 or higher.", 3, COLOR_RED );
		else
			ASW_SaveBox( who, realm, name, prefix, x1, y1, x2, y2 );
		endif
	endif

	foreach line in shown
		var fewest := ASW_Typed( answer, ASW_TXT_FEWEST + _line_iter );
		var most := ASW_Typed( answer, ASW_TXT_MOST + _line_iter );
		var minutes := ASW_Typed( answer, ASW_TXT_MINUTES + _line_iter );
		var once := ASW_Typed( answer, ASW_TXT_ONCE + _line_iter );
		if( fewest == line.fewest && most == line.most && minutes == line.minutes && once == line.once )
			continue;
		endif
		if( CInt( most ) < CInt( fewest ) )
			// only one of the two was typed: the other follows
			if( most == line.most )
				most := fewest;
			else
				fewest := most;
			endif
		endif
		if( CInt( minutes ) < 1 )
			minutes := 1;
		endif
		if( CInt( once ) < 1 )
			once := ASW_OnceFor( most, minutes );
		endif
		AS_SaveEntry( who, realm, name, prefix, line.id, line.source, line.ref, CInt( fewest ), CInt( most ), CInt( minutes ) * 60, 0, CInt( once ) );
	endforeach
endfunction


// The corners in any order.
function ASW_SaveBox( who, realm, name, prefix, x1, y1, x2, y2 )
	var swap;
	if( x1 > x2 )
		swap := x1;
		x1 := x2;
		x2 := swap;
	endif
	if( y1 > y2 )
		swap := y1;
		y1 := y2;
		y2 := swap;
	endif
	AS_SaveLocation( who, realm, name, prefix, "", x1, x2, y1, y2 );
	ASW_TryAgain( who, realm, name, prefix );
endfunction


// A new place can free a line that found no room: forget the failed tries and start whatever is short.
function ASW_TryAgain( who, realm, name, prefix )
	set_critical( 1 );
	var record := LoadAreaSpawner( realm, name, prefix );
	if( record )
		if( record.enabled )
			AreaSpawnerResetEntryCooldowns( record );
			if( !AreaSpawnerKickAllEntries( realm, name, prefix, record, 0 ) )
				SaveAreaSpawner( realm, name, record, who, prefix );
			endif
		endif
	endif
	set_critical( 0 );
endfunction


function ASW_SetWater( who, realm, name, prefix )
	set_critical( 1 );
	var record := LoadAreaSpawner( realm, name, prefix );
	if( record )
		record.allow_water := !record.allow_water;
		SaveAreaSpawner( realm, name, record, who, prefix );
	endif
	set_critical( 0 );
	ASW_TryAgain( who, realm, name, prefix );
endfunction


function ASW_ClickPlace( who, realm, name, prefix, uses_box )
	if( Lower( who.realm ) != realm )
		SendSysMessage( who, "This spawner is in "+ASW_RealmName( realm )+". Go there first.", 3, COLOR_RED );
		return;
	endif
	SendSysMessage( who, uses_box ? "Click one corner of the box." : "Click the spot.", 3, COLOR_YELLOW );
	var first := TargetCoordinates( who );
	if( !first )
		return;
	endif
	if( !uses_box )
		ASW_SaveBox( who, realm, name, prefix, CInt( first.x ), CInt( first.y ), CInt( first.x ), CInt( first.y ) );
		return;
	endif
	SendSysMessage( who, "Now click the opposite corner. You can walk there first.", 3, COLOR_YELLOW );
	var second := TargetCoordinates( who );
	if( !second )
		return;
	endif
	ASW_SaveBox( who, realm, name, prefix, CInt( first.x ), CInt( first.y ), CInt( second.x ), CInt( second.y ) );
endfunction


function ASW_ChangeLine( who, realm, name, prefix, kind, entry_id )
	if( kind == "customnpc" )
		ShowCustomNpcEntryEditor( who, realm, name, entry_id, prefix );
		return;
	endif
	var picked := ASW_Pick( who, kind, prefix, 1 );
	var chosen := picked.lines;
	if( !chosen.size() )
		return;
	endif
	var record := LoadAreaSpawner( realm, name, prefix );
	var at := FindAreaSpawnerEntryIndex( record, entry_id );
	if( !at )
		return;
	endif
	var entry := record.entries[at];
	if( chosen[1].rung >= 6 )
		// a boss does not take over the numbers of the pack it replaces
		AS_SaveEntry( who, realm, name, prefix, entry_id, chosen[1].source, chosen[1].ref, 1, 1, ASW_RungMinutes( chosen[1].rung ) * 60, 0, 1 );
	else
		AS_SaveEntry( who, realm, name, prefix, entry_id, chosen[1].source, chosen[1].ref, entry.min, entry.max, entry.frequency, 0, entry.per_spawn );
	endif
endfunction


function ASW_AddLines( who, realm, name, prefix, kind )
	if( kind == "customnpc" )
		ShowCustomNpcEntryEditor( who, realm, name, 0, prefix );
		return;
	endif
	var picked := ASW_Pick( who, kind, prefix, 0 );
	var chosen := picked.lines;
	foreach line in chosen
		var most := picked.amount;
		var minutes := ASW_RungMinutes( line.rung );
		if( line.rung >= 6 )
			most := 1;
			if( picked.wild )
				minutes := minutes * 2;
			endif
		endif
		if( kind == "individual" || kind == "item" )
			most := 1;
		endif
		AS_SaveEntry( who, realm, name, prefix, 0, line.source, line.ref, most, most, minutes * 60, 0, ASW_OnceFor( most, minutes ) );
	endforeach
endfunction


// ------------------------------------------------------------------------------------------------ choosing what

// Returns struct{ lines (source, ref, rung), amount, wild }. single = one press picks one thing.
function ASW_Pick( who, kind, prefix, single )
	var things := ( kind == "item" ) ? "item" : ( ( kind == "chest" ) ? "chest" : "monster" );
	var picked := struct{ lines := array{}, amount := 5, wild := 0 };
	var chosen := dictionary{};
	var wanted := "";
	var family := "";
	var page := 1;

	while( who )
		// what is on show: the families, the rungs of one family, or what the find box found
		var rows := array{};
		var show_families := 0;
		var tell := "";
		if( kind == "chest" )
			rows := ASW_ChestRows( prefix, wanted );
		elseif( wanted != "" )
			rows := ( kind == "item" ) ? ASW_FindItems( wanted ) : ASW_FindMonsters( wanted, kind == "area" );
			tell := CStr( rows.size() )+" found for "+wanted;
		elseif( family != "" )
			rows := ASW_FamilyRows( family );
			tell := family;
		elseif( kind == "area" )
			show_families := 1;
			tell := "Pick a family, or type part of a name.";
		else
			tell := "Type part of a name.";
		endif

		var families := array{};
		if( show_families )
			families := ASW_Families();
		endif
		var per_page := show_families ? ASW_FAMILY_ROWS : ASW_PICK_ROWS;
		var pages := ASW_PageCount( show_families ? families.size() : rows.size(), per_page );
		if( page > pages )
			page := pages;
		endif

		var g := ASW_New( 640, single ? "Change this line" : "Add "+things+"s" );
		ASW_Label( g, 24, 52, 40, "Find" );
		ASW_Field( g, 62, 50, 220, ASW_TXT_FIND, wanted );
		ASW_Plate( g, 288, 50, ASW_BTN_FIND, "Find", 0, 1 );
		if( kind == "area" )
			ASW_Plate( g, 658, 50, ASW_BTN_FAMILIES, "All families", show_families );
		endif
		ASW_Label( g, 366, 52, 280, tell, ASW_DIM );
		ASW_Panel( g, 16, 82, 768, 462 );

		var i;
		var slot := 0;
		var first := ( page - 1 ) * per_page;
		if( show_families )
			for( i := first + 1; i <= families.size() && slot < per_page; i := i + 1 )
				slot := slot + 1;
				var column := CInt( ( slot - 1 ) / 15 );
				var x := 28 + column * 250;
				var fy := 90 + ( ( slot - 1 ) % 15 ) * 30;
				ASW_Art( g, x, fy, ASW_BTN_ROW_B + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
				ASW_Label( g, x + 38, fy + 2, 205, families[i] );
			endfor
		else
			for( i := first + 1; i <= rows.size() && slot < per_page; i := i + 1 )
				slot := slot + 1;
				var row := rows[i];
				var y := 90 + ( slot - 1 ) * 45;
				if( single )
					ASW_Art( g, 28, y + 4, ASW_BTN_ROW_A + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
				else
					ASW_Tick( g, 32, y + 4, ASW_BTN_ROW_A + slot, chosen.exists( row.key ) );
				endif
				ASW_Label( g, 72, y, 480, row.title );
				ASW_Label( g, 72, y + 18, 700, "<SMALL>"+row.sub+"</SMALL>", ASW_DIM, 20 );
				ASW_Label( g, 560, y, 212, "<div align=right>"+row.tell+"</div>", ASW_DIM );
			endfor
			if( wanted != "" && !rows.size() )
				ASW_Label( g, 72, 96, 690, "Nothing found.", ASW_YELLOW );
			endif
		endif

		if( !single )
			if( kind == "area" || kind == "chest" )
				ASW_Label( g, 24, 556, 126, "How many of each" );
				ASW_Field( g, 150, 554, 44, ASW_TXT_AMOUNT, picked.amount );
			endif
			if( kind == "area" || kind == "individual" )
				ASW_Tick( g, 212, 554, ASW_BTN_WILD, picked.wild );
				ASW_Label( g, 238, 556, 356, "Out in the wild: bosses take twice as long to come back", ASW_DIM );
			endif
			ASW_Plate( g, 18, 594, ASW_BTN_ADDLINES, "Add "+CStr( chosen.size() )+" picked" );
			if( kind == "area" || kind == "individual" )
				ASW_Label( g, 152, 596, 480, "Bosses always come one at a time, on your usual timers.", ASW_DIM );
			endif
		endif
		ASW_Pages( g, 600, 554, page, pages );
		ASW_Plate( g, 658, 594, ASW_BTN_BACK, "Back" );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		if( !single )
			var amount := CInt( ASW_Typed( answer, ASW_TXT_AMOUNT ) );
			if( amount > 0 )
				picked.amount := ClampEntryCount( amount );
			endif
		endif
		if( !pressed || pressed == ASW_BTN_BACK )
			return picked;
		endif
		var typed_find := ASW_Typed( answer, ASW_TXT_FIND );

		case( pressed )
			ASW_BTN_PREV:
				page := page - 1;
				continue;
			ASW_BTN_NEXT:
				page := page + 1;
				continue;
			ASW_BTN_WILD:
				picked.wild := !picked.wild;
				continue;
			ASW_BTN_FIND:
				wanted := typed_find;
				page := 1;
				continue;
			ASW_BTN_FAMILIES:
				wanted := "";
				family := "";
				page := 1;
				continue;
			ASW_BTN_ADDLINES:
				var all := chosen.keys();
				foreach key in all
					picked.lines.append( chosen[key] );
				endforeach
				if( !picked.lines.size() )
					SendSysMessage( who, "Tick something first.", 3, COLOR_RED );
					continue;
				endif
				return picked;
		endcase

		var idx := pressed % 100;
		if( pressed - idx == ASW_BTN_ROW_B )
			if( show_families && first + idx <= families.size() )
				family := families[first + idx];
				wanted := "";
				page := 1;
			endif
		elseif( pressed - idx == ASW_BTN_ROW_A && first + idx <= rows.size() )
			var row := rows[first + idx];
			var line := struct{ source := row.source, ref := row.ref, rung := row.rung };
			if( single )
				picked.lines.append( line );
				return picked;
			endif
			if( chosen.exists( row.key ) )
				chosen.erase( row.key );
			else
				chosen.insert( row.key, line );
			endif
		endif
	endwhile
	return picked;
endfunction


function ASW_Families()
	var names := array{};
	var seen := dictionary{};
	var groups := ASW_Groups();
	foreach group in groups
		if( !seen.exists( group.family ) )
			seen.insert( group.family, 1 );
			names.append( group.family );
		endif
	endforeach
	names.sort();
	return names;
endfunction


function ASW_GroupRow( group )
	return struct{ key := "group "+CStr( group.id ), source := "group", ref := group.id, rung := group.rung, title := ASW_GroupTitle( group ),
		sub := ASW_MemberNames( group.id, 95 ), tell := "group "+CStr( group.id ) };
endfunction


function ASW_FamilyRows( family )
	var rows := array{};
	var groups := ASW_Groups();
	foreach group in groups
		if( group.family == family )
			rows.append( ASW_GroupRow( group ) );
		endif
	endforeach
	return rows;
endfunction


// Groups first (by their name, or by a monster in them), then the single monsters.
function ASW_FindMonsters( wanted, with_groups )
	var rows := array{};
	var hits := dictionary{};	// templates whose name or template matches
	var singles := array{};
	wanted := Lower( wanted );
	foreach template in ( NpcDescNames() )	// 2026-12-25: a package's own NPC by its full name, the only one the game takes
		var elem := NpcDescElem( template );
		if( Find( Lower( template+" "+ASW_CfgWord( elem, "Name" ) ), wanted, 1 ) )
			if( !CInt( GetConfigInt( elem, "NoSpawner" ) ) )	// 2026-12-24: templates no spawner may use
				hits.insert( Lower( template ), 1 );
				singles.append( template );
			endif
		endif
	endforeach

	if( with_groups )
		var groups := ASW_Groups();
		foreach group in groups
			var match := Find( Lower( ASW_GroupTitle( group ) ), wanted, 1 );
			if( !match )
				var members := ASW_GroupMembers( group.id );
				foreach template in members
					if( hits.exists( Lower( template ) ) )
						match := 1;
						break;
					endif
				endforeach
			endif
			if( match )
				rows.append( ASW_GroupRow( group ) );
			endif
		endforeach
	endif

	singles.sort();
	foreach template in singles
		var elem := NpcDescElem( template );
		var rung := ASW_BossRung( elem );
		rows.append( struct{ key := "npc "+template, source := "npc", ref := template, rung := rung, title := ASW_NpcName( template ),
			sub := template, tell := ( rung < 0 ) ? "one monster" : "one monster, "+ASW_RungName( rung ) } );
	endforeach
	return rows;
endfunction


function ASW_BossRung( elem )
	var props := GetConfigStringArray( elem, "CProp" );
	if( !props )
		return -1;
	endif
	foreach prop in props
		var word := Lower( SplitWords( prop )[1] );
		if( word == "lesserboss" )
			return 6;
		elseif( word == "boss" )
			return 7;
		elseif( word == "superboss" )
			return 8;
		endif
	endforeach
	return -1;
endfunction


function ASW_FindItems( wanted )
	var rows := array{};
	wanted := Lower( wanted );
	var cfg := ReadConfigFile( CFGFILE_ITEMS_ALL );
	foreach elem in cfg
		var name := ASW_CfgWord( elem, "Name" );
		if( name == "" )
			continue;
		endif
		if( Find( Lower( name+" "+ASW_CfgWord( elem, "Desc" ) ), wanted, 1 ) )
			rows.append( struct{ key := "item "+name, source := "item", ref := name, rung := -1, title := name, sub := ASW_CfgWord( elem, "Desc" ), tell := "" } );
			if( rows.size() >= 300 )
				break;
			endif
		endif
	endforeach
	return rows;
endfunction


function ASW_ChestRows( prefix, wanted )
	var rows := array{};
	var cfg := ReadConfigFile( ASW_ChestCfg( prefix ) );
	if( !cfg )
		return rows;
	endif
	var ids := GetConfigIntKeys( cfg );
	ids.sort();
	foreach id in ids
		var label := ASW_CfgWord( cfg[id], "label" );
		if( wanted != "" )
			if( !Find( Lower( label ), Lower( wanted ), 1 ) )
				continue;
			endif
		endif
		rows.append( struct{ key := "chest "+CStr( id ), source := "chestgroup", ref := id, rung := -1, title := label,
			sub := "Loot, lock and trap are rolled when it appears.", tell := "chest "+CStr( id ) } );
	endforeach
	return rows;
endfunction


// ------------------------------------------------------------------------------------------------ choosing a named area

// The id of an area from areas.cfg, or "".
function ASW_PickArea( who, realm )
	var infos := array{};
	var here := 0;
	var here_size := 0;
	var lines := GetRealmAreaLines( realm );
	foreach line in lines
		var info := ParseAreaLine( line );
		if( info == error || !info )
			continue;
		endif
		info.+wide := info.max_x - info.min_x + 1;
		info.+high := info.max_y - info.min_y + 1;
		infos.append( info );
		// the smallest area around you
		if( Lower( who.realm ) == realm && who.x >= info.min_x && who.x <= info.max_x && who.y >= info.min_y && who.y <= info.max_y )
			// an area longer than 2,000 tiles is the whole map: never a sensible box for a spawner
			if( info.wide <= 2000 && info.high <= 2000 && ( !here || info.wide * info.high < here_size ) )
				here := info;
				here_size := info.wide * info.high;
			endif
		endif
	endforeach

	var wanted := "";
	var page := 1;
	while( who )
		var sorted := array{};
		foreach info in infos
			if( wanted != "" )
				if( !Find( Lower( info.name ), Lower( wanted ), 1 ) )
					continue;
				endif
			endif
			sorted.append( info.name+"\t"+CStr( _info_iter ) );
		endforeach
		sorted.sort();
		var pages := ASW_PageCount( sorted.size(), ASW_AREA_ROWS );
		if( page > pages )
			page := pages;
		endif

		var g := ASW_New( 640, "Pick an area", ASW_RealmName( realm )+": the named areas from the areas window" );
		ASW_Label( g, 24, 70, 40, "Find" );
		ASW_Field( g, 62, 68, 220, ASW_TXT_FIND, wanted );
		ASW_Plate( g, 288, 68, ASW_BTN_FIND, "Find", 0, 1 );
		if( here )
			ASW_Plate( g, 392, 68, ASW_BTN_HERE, "Where I stand" );
			ASW_Label( g, 526, 70, 250, here.name, ASW_DIM );
		endif
		ASW_Panel( g, 16, 100, 768, 440 );
		var shown := array{};
		var i;
		for( i := ( page - 1 ) * ASW_AREA_ROWS + 1; i <= sorted.size() && shown.size() < ASW_AREA_ROWS; i := i + 1 )
			var info := infos[CInt( SubStr( sorted[i], Find( sorted[i], "\t", 1 ) + 1, 9 ) )];
			shown.append( info );
			var slot := shown.size();
			var x := ( slot > 14 ) ? 408 : 28;
			var y := 110 + ( ( slot - 1 ) % 14 ) * 30;
			ASW_Art( g, x, y, ASW_BTN_ROW_A + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
			ASW_Label( g, x + 38, y + 2, 220, info.name );
			ASW_Label( g, x + 264, y + 2, 100, "<div align=right>"+CStr( info.wide )+" x "+CStr( info.high )+"</div>", ASW_DIM );
		endfor
		ASW_Pages( g, 600, 554, page, pages );
		ASW_Plate( g, 658, 594, ASW_BTN_BACK, "Back" );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		var idx := pressed - ASW_BTN_ROW_A;
		if( idx >= 1 && idx <= shown.size() )
			return shown[idx].area_id;
		endif
		case( pressed )
			ASW_BTN_FIND:
				wanted := ASW_Typed( answer, ASW_TXT_FIND );
				page := 1;
			ASW_BTN_PREV:
				page := page - 1;
			ASW_BTN_NEXT:
				page := page + 1;
			ASW_BTN_HERE:
				return here.area_id;
			default:
				return "";
		endcase
	endwhile
	return "";
endfunction
