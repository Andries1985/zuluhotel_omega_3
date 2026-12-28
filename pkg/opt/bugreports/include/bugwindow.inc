// bugwindow.inc -- the .bug window for players and the .bugs window for staff (2026-12-27). Both have typing fields, so
// no button is number 1: a right click close can answer 1.
use uo;
use os;
use basic;
use util;

include ":mdgumps:gumps";
include ":bugreports:include/bugstore";

const BRW_LINES      := 5;
const BRW_LINE_MAX   := 100;
const BRW_FIELD      := 100;	// + the number of the typing field
const BRW_ROWS       := 14;

const BRW_BTN_SEND       := 2;
const BRW_BTN_POINT      := 3;
const BRW_OPENLIST   := 4;
const BRW_DONELIST   := 5;
const BRW_PREV       := 6;
const BRW_NEXT       := 7;
const BRW_GO         := 8;
const BRW_DONE       := 9;
const BRW_AGAIN      := 10;
const BRW_BACK       := 11;
const BRW_ROW        := 1000;	// + the number of the report

const BRW_HUE_TEXT   := 1152;
const BRW_HUE_NOTE   := 2101;
const BRW_HUE_GOLD   := 53;

// What stands in a typing field. The engine puts the number of the field in front: "101: text".
function BRW_Typed( byref br_answer, br_field_no )

	var br_field := br_answer[BRW_FIELD + br_field_no];
	if( TypeOf( br_field ) != "String" )
		return "";
	endif
	var br_front := Len( CStr( BRW_FIELD + br_field_no ) + ": " );
	if( Len( br_field ) <= br_front )
		return "";
	endif
	return BR_CleanText( SubStr( br_field, br_front + 1, Len( br_field ) - br_front ) );

endfunction

function BRW_Button( byref br_gump, br_x, br_y, br_value, br_label )

	GFAddButton( br_gump, br_x, br_y, 4005, 4007, GF_CLOSE_BTN, br_value );
	GFTextLine( br_gump, br_x + 36, br_y + 2, BRW_HUE_TEXT, br_label );

endfunction

// ---------------------------------------------------------------------------------------------------- the player

// What was pointed at, as struct{ name, objtype, serial, npctype, realm, x, y, z, inside }. 0 = cancelled.
function BRW_Point( who )

	SendSysMessage( who, "Point at the thing that is wrong." );
	var br_spot := TargetCoordinates( who );
	if( !br_spot )
		return 0;
	endif
	var br_what := struct{ name := "ground or scenery", objtype := CInt( br_spot.objtype ), serial := 0, npctype := "",
		realm := who.realm, x := br_spot.x, y := br_spot.y, z := br_spot.z, inside := "" };
	var br_thing := 0;
	if( br_spot.mobile )
		br_thing := br_spot.mobile;
		br_what.name := BR_CleanText( br_thing.name );
		if( br_thing.isa( POLCLASS_NPC ) )
			br_what.npctype := CStr( br_thing.npctemplate );
		endif
	elseif( br_spot.item )
		br_thing := br_spot.item;
		br_what.name := BR_CleanText( br_thing.desc );
	endif
	if( br_thing )
		br_what.objtype := br_thing.objtype;
		br_what.serial := br_thing.serial;
		// an item in a pack or on somebody: its place is that of whatever holds it
		var br_top := br_thing;
		while( br_top.container )
			br_top := br_top.container;
		endwhile
		if( br_top.serial != br_thing.serial )
			br_what.inside := BR_CleanText( br_top.name );
		endif
		br_what.realm := br_top.realm;
		br_what.x := br_top.x;
		br_what.y := br_top.y;
		br_what.z := br_top.z;
	endif
	return br_what;

endfunction

function BRW_ReportWindow( who )

	var br_refused := BR_Refusal( who );
	if( br_refused != "" )
		SendSysMessage( who, br_refused );
		return 0;
	endif

	var br_typed := array{ "", "", "", "", "" };
	var br_pointed := 0;
	while( who )
		var br_gump := GFCreateGump( 60, 60 );
		GFPage( br_gump, 0 );
		GFResizePic( br_gump, 0, 0, 9270, 700, 320 );
		GFTextLine( br_gump, 24, 18, BRW_HUE_GOLD, "Report a bug" );
		GFTextLine( br_gump, 24, 44, BRW_HUE_TEXT, "What went wrong, and what were you doing?" );
		var br_i;
		for( br_i := 1; br_i <= BRW_LINES; br_i := br_i + 1 )
			var br_y := 44 + br_i * 28;
			GFResizePic( br_gump, 24, br_y, 9350, 652, 24 );
			GFTextEntry( br_gump, 30, br_y + 2, 640, 20, 0, br_typed[br_i], BRW_FIELD + br_i, BRW_LINE_MAX );
		endfor
		if( br_pointed )
			GFTextCrop( br_gump, 24, 222, 650, 20, BRW_HUE_NOTE, "Pointing at: " + br_pointed.name );
		endif
		BRW_Button( br_gump, 24, 266, BRW_BTN_SEND, "Send" );
		BRW_Button( br_gump, 180, 266, BRW_BTN_POINT, "Point at something" );

		var br_answer := GFSendGump( who, br_gump );
		var br_button := CInt( br_answer[0] );
		if( br_button != BRW_BTN_SEND and br_button != BRW_BTN_POINT )
			return 0;
		endif
		for( br_i := 1; br_i <= BRW_LINES; br_i := br_i + 1 )
			br_typed[br_i] := BRW_Typed( br_answer, br_i );
		endfor

		if( br_button == BRW_BTN_POINT )
			var br_new := BRW_Point( who );
			if( br_new )
				br_pointed := br_new;
			endif
		else
			var br_whole := "";
			foreach br_part in br_typed
				if( br_part != "" )
					br_whole := br_whole + br_part + " ";
				endif
			endforeach
			br_whole := Trim( br_whole );
			if( br_whole == "" )
				SendSysMessage( who, "Write what is wrong first." );
			else
				return BRW_Send( who, br_whole, br_pointed );
			endif
		endif
	endwhile
	return 0;

endfunction

function BRW_Send( who, br_whole, br_pointed )

	var br_refused := BR_Refusal( who );
	if( br_refused != "" )
		SendSysMessage( who, br_refused );
		return 0;
	endif
	var br_number := BR_Add( struct{ num := 0, serial := who.serial, name := BR_CleanText( who.name ), acct := who.acctname,
		realm := who.realm, x := who.x, y := who.y, z := who.z, at := BR_Clock(), report := br_whole, pointed := br_pointed,
		done := 0, doneat := 0, doneby := "", note := "" } );
	if( !br_number )
		SendSysMessage( who, "Your report could not be saved. Please page staff." );
		return 0;
	endif
	SendSysMessage( who, "Thank you. Your bug report is number " + br_number + "." );
	var br_short := br_whole;
	if( Len( br_short ) > 60 )
		br_short := SubStr( br_short, 1, 60 ) + "...";
	endif
	foreach br_staff in EnumerateOnlineCharacters()
		if( br_staff.cmdlevel >= 1 )
			var br_pages := GetObjProperty( br_staff, "Pages" );
			if( br_pages != "OFF" and br_pages != "STEALTH" )
				SendSysMessage( br_staff, "Bug report " + br_number + " from " + who.name + ": " + br_short + " (.bugs)" );
			endif
		endif
	endforeach
	return br_number;

endfunction

// ---------------------------------------------------------------------------------------------------- staff

function BRW_When( br_at )

	return StrFormatTime( "%d %b %H:%M", br_at );

endfunction

function BRW_StaffWindow( who )

	BR_ClearOld();
	var br_show_done := 0, br_page := 1, br_open_no := 0;
	while( who )
		var br_gump := GFCreateGump( 50, 40 );
		GFPage( br_gump, 0 );
		GFResizePic( br_gump, 0, 0, 9270, 720, 500 );

		var br_current := 0;
		if( br_open_no )
			br_current := BR_Get( br_open_no );
		endif
		if( br_current )
			BRW_OneReport( br_gump, br_current );
		else
			br_open_no := 0;
			br_page := BRW_List( br_gump, br_show_done, br_page );
		endif

		var br_answer := GFSendGump( who, br_gump );
		var br_button := CInt( br_answer[0] );
		if( br_button >= BRW_ROW )
			br_open_no := br_button - BRW_ROW;
			continue;
		endif
		case( br_button )
			BRW_OPENLIST:
				br_show_done := 0;
				br_page := 1;
			BRW_DONELIST:
				br_show_done := 1;
				br_page := 1;
			BRW_PREV:	br_page := br_page - 1;
			BRW_NEXT:	br_page := br_page + 1;
			BRW_BACK:	br_open_no := 0;
			BRW_GO:
				if( br_current )
					MoveObjectToLocation( who, br_current.x, br_current.y, br_current.z, br_current.realm, MOVEOBJECT_FORCELOCATION );
				endif
				return 1;
			BRW_DONE:	BRW_MarkDone( who, br_open_no, BRW_Typed( br_answer, 1 ) );
			BRW_AGAIN:	BRW_OpenAgain( br_open_no );
			default:
				return 0;
		endcase
	endwhile
	return 0;

endfunction

// Returns the page it showed.
function BRW_List( byref br_gump, br_show_done, br_page )

	var br_reports := BR_All();
	var br_shown := array{};
	var br_i;
	for( br_i := br_reports.size(); br_i >= 1; br_i := br_i - 1 )
		var br_one := br_reports[br_i];
		if( br_one.done == br_show_done )
			br_shown.append( br_one );
		endif
	endfor

	var br_title := "Open bug reports";
	if( br_show_done )
		br_title := "Finished bug reports";
	endif
	GFTextLine( br_gump, 24, 18, BRW_HUE_GOLD, br_title + " (" + br_shown.size() + ")" );
	BRW_Button( br_gump, 440, 16, BRW_OPENLIST, "Open" );
	BRW_Button( br_gump, 560, 16, BRW_DONELIST, "Done" );

	var br_pages := CInt( ( br_shown.size() + BRW_ROWS - 1 ) / BRW_ROWS );
	if( br_pages < 1 )
		br_pages := 1;
	endif
	if( br_page > br_pages )
		br_page := br_pages;
	endif
	if( br_page < 1 )
		br_page := 1;
	endif

	var br_y := 56;
	for( br_i := ( br_page - 1 ) * BRW_ROWS + 1; br_i <= br_shown.size() and br_i <= br_page * BRW_ROWS; br_i := br_i + 1 )
		var br_row := br_shown[br_i];
		GFAddButton( br_gump, 24, br_y, 4005, 4007, GF_CLOSE_BTN, BRW_ROW + br_row.num );
		GFTextLine( br_gump, 60, br_y + 2, BRW_HUE_NOTE, "#" + br_row.num );
		GFTextLine( br_gump, 115, br_y + 2, BRW_HUE_NOTE, BRW_When( br_row.at ) );
		GFTextCrop( br_gump, 220, br_y + 2, 120, 20, BRW_HUE_GOLD, br_row.name );
		GFTextCrop( br_gump, 350, br_y + 2, 345, 20, BRW_HUE_TEXT, br_row.report );
		br_y := br_y + 28;
	endfor

	if( br_page > 1 )
		BRW_Button( br_gump, 440, 462, BRW_PREV, "Back" );
	endif
	GFTextLine( br_gump, 540, 464, BRW_HUE_NOTE, br_page + "/" + br_pages );
	if( br_page < br_pages )
		BRW_Button( br_gump, 600, 462, BRW_NEXT, "Next" );
	endif
	return br_page;

endfunction

function BRW_OneReport( byref br_gump, br_current )

	GFTextLine( br_gump, 24, 18, BRW_HUE_GOLD, "Bug report #" + br_current.num );
	BRW_Button( br_gump, 560, 16, BRW_BACK, "All reports" );
	GFTextLine( br_gump, 24, 48, BRW_HUE_TEXT, br_current.name + " (account " + br_current.acct + "), " + BRW_When( br_current.at ) );
	GFTextLine( br_gump, 24, 70, BRW_HUE_NOTE, "Stood at " + br_current.x + " " + br_current.y + " " + br_current.z + " in " + br_current.realm );
	GFHTMLArea( br_gump, 24, 98, 672, 160, br_current.report, 1, 1 );

	var br_what := br_current.pointed;
	if( br_what )
		var br_line := "Pointed at: " + br_what.name + ", objtype " + Hex( br_what.objtype );
		if( br_what.serial )
			br_line := br_line + ", serial " + Hex( br_what.serial );
		endif
		if( br_what.npctype != "" )
			br_line := br_line + ", template " + br_what.npctype;
		endif
		GFTextCrop( br_gump, 24, 270, 672, 20, BRW_HUE_TEXT, br_line );
		br_line := "Its place: " + br_what.x + " " + br_what.y + " " + br_what.z + " in " + br_what.realm;
		if( br_what.inside != "" )
			br_line := br_line + " (inside or on " + br_what.inside + ")";
		endif
		GFTextCrop( br_gump, 24, 292, 672, 20, BRW_HUE_NOTE, br_line );
	endif

	BRW_Button( br_gump, 24, 330, BRW_GO, "Go there" );
	if( br_current.done )
		GFTextLine( br_gump, 24, 372, BRW_HUE_GOLD, "Done by " + br_current.doneby + ", " + BRW_When( br_current.doneat ) );
		GFTextCrop( br_gump, 24, 394, 672, 20, BRW_HUE_TEXT, br_current.note );
		BRW_Button( br_gump, 24, 440, BRW_AGAIN, "Open again" );
	else
		GFTextLine( br_gump, 24, 372, BRW_HUE_TEXT, "A note for the player (may stay empty):" );
		GFResizePic( br_gump, 24, 396, 9350, 672, 24 );
		GFTextEntry( br_gump, 30, 398, 660, 20, 0, "", BRW_FIELD + 1, BRW_LINE_MAX );
		BRW_Button( br_gump, 24, 440, BRW_DONE, "Mark as done" );
	endif

endfunction

function BRW_MarkDone( who, br_number, br_note )

	set_critical( 1 );
	var br_current := BR_Get( br_number );
	if( !br_current )
		set_critical( 0 );
		return 0;
	endif
	if( br_current.done )
		set_critical( 0 );
		return 0;
	endif
	br_current.done := 1;
	br_current.doneat := BR_Clock();
	br_current.doneby := BR_CleanText( who.name );
	br_current.note := br_note;
	BR_Put( br_current );
	set_critical( 0 );
	var br_line := "Your bug report " + br_number + " is done. Thank you.";
	if( br_note != "" )
		br_line := br_line + " " + br_note;
	endif
	BR_Tell( br_current.serial, br_line );
	return 1;

endfunction

function BRW_OpenAgain( br_number )

	set_critical( 1 );
	var br_current := BR_Get( br_number );
	if( br_current )
		br_current.done := 0;
		br_current.doneat := 0;
		BR_Put( br_current );
	endif
	set_critical( 0 );
	return 1;

endfunction
