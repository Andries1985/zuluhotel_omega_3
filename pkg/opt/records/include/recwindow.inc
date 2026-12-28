// recwindow.inc -- the .records window, and the same window with the staff buttons for .recordsadmin (2026-12-26).
//
// Left: whose lists (everybody, the role players, the beta legends) and the groups. Right: the lists of a group with who leads them, or one
// list with everybody on it. No button is number 1 and nothing is typed in the window itself, so a right click always just closes it.
use uo;
use os;
use basic;
use file;

include "include/classes";
include ":mdgumps:gumps";
include ":mdgumps:yesNo";
include ":records:include/recstore";
include ":records:include/reccatalog";
include ":records:include/recgather";
include ":records:include/rectrained";

const RWIN_WIDTH     := 720;
const RWIN_ROWS      := 18;
const RWIN_HEIGHT    := 520;
const RWIN_RIGHT     := 200;		// where the right half starts
const RWIN_HUE_TEXT  := 1152;
const RWIN_HUE_NOTE  := 2101;
const RWIN_HUE_ON    := 68;
const RWIN_HUE_GOLD  := 53;
const RWIN_HUE_STAFF := 33;

// buttons
const RWB_MAIN    := 11;
const RWB_ROLE    := 12;
const RWB_BETA    := 13;
const RWB_MINE    := 14;
const RWB_BACK    := 15;
const RWB_PREV    := 16;
const RWB_NEXT    := 17;
const RWB_CLOSE   := 18;	// staff: close the beta book
const RWB_REOPEN  := 19;	// staff: open the book
const RWB_GROUP   := 20;	// + the number of the group
const RWB_LINE    := 1000;	// + the number of the list
const RWB_HIDE    := 2000;	// + the number of the row, staff
const RWB_REMOVE  := 3000;
const RWB_NAME    := 4000;
const RWB_ALL     := 5000;

function RecWin_Open( who, rw_staff := 0 )

	var rw_side := Rec_SideOf( who ), rw_group := "class", rw_line := 0, rw_page := 1, rw_note := "", rw_mine := 0;
	while( who )
		var rw_gump := GFCreateGump( 60, 40, RWIN_WIDTH, RWIN_HEIGHT );
		GFPage( rw_gump, 0 );
		GFResizePic( rw_gump, 0, 0, 9270, RWIN_WIDTH, RWIN_HEIGHT );
		RecWin_Left( rw_gump, rw_side, rw_group, rw_mine, rw_staff );

		var rw_lines := array{}, rw_rows := array{};
		if( rw_mine )
			RecWin_Mine( rw_gump, who );
		elseif( rw_line )
			rw_rows := Rec_Rows( rw_side, rw_line.id );
			RecWin_List( rw_gump, rw_line, rw_rows, rw_page, rw_staff );
		else
			rw_lines := RecWin_SortedLines( rw_group, rw_side );
			RecWin_Lines( rw_gump, rw_group, rw_side, rw_lines, rw_page );
		endif
		if( rw_note != "" )
			GFTextCrop( rw_gump, RWIN_RIGHT, RWIN_HEIGHT - 34, 330, 20, RWIN_HUE_ON, rw_note );
		endif

		var rw_answer := GFSendGump( who, rw_gump );
		var rw_button := CInt( rw_answer[0] );
		rw_note := "";
		if( !rw_button )
			return 0;
		endif

		if( rw_button >= RWB_HIDE )
			var rw_no := rw_button % 1000;
			if( rw_staff and rw_no >= 1 and rw_no <= rw_rows.size() )
				rw_note := RecWin_StaffRow( who, rw_side, rw_line, rw_rows[rw_no], rw_button - rw_no );
			endif
		elseif( rw_button > RWB_LINE )
			var rw_no := rw_button - RWB_LINE;
			if( rw_no <= rw_lines.size() )
				rw_line := rw_lines[rw_no];
				rw_page := 1;
			endif
		else
			case( rw_button )
				RWB_PREV:	rw_page := rw_page - 1;
				RWB_NEXT:	rw_page := rw_page + 1;
				RWB_MINE:	rw_mine := 1;
				RWB_CLOSE:	rw_note := RecWin_CloseBook( who, rw_staff );
				RWB_REOPEN:	rw_note := RecWin_OpenBook( who, rw_staff );
				default:
					rw_mine := 0;
					rw_page := 1;
					case( rw_button )
						RWB_MAIN:	rw_side := REC_SIDE_MAIN;
						RWB_ROLE:	rw_side := REC_SIDE_ROLE;
						RWB_BETA:	rw_side := REC_SIDE_BETA;
						RWB_BACK:	rw_line := 0;
						default:
							var rw_groups := Rec_Groups(), rw_pick := rw_button - RWB_GROUP;
							if( rw_pick >= 1 and rw_pick <= rw_groups.size() )
								rw_group := rw_groups[rw_pick].key;
								rw_line := 0;
							endif
					endcase
			endcase
		endif
	endwhile
	return 0;

endfunction

function RecWin_Button( byref rw_gump, rw_x, rw_y, rw_value, rw_text, rw_hue )

	GFAddButton( rw_gump, rw_x, rw_y + 3, 2117, 2118, GF_CLOSE_BTN, rw_value );
	GFTextLine( rw_gump, rw_x + 18, rw_y, rw_hue, rw_text );

endfunction

function RecWin_PickHue( rw_picked )

	if( rw_picked )
		return RWIN_HUE_GOLD;
	endif
	return RWIN_HUE_TEXT;

endfunction

function RecWin_Left( byref rw_gump, rw_side, rw_group, rw_mine, rw_staff )

	GFTextLine( rw_gump, 24, 18, RWIN_HUE_GOLD, "The Record Book" );
	RecWin_Button( rw_gump, 24, 52, RWB_MAIN, "Everybody", RecWin_PickHue( rw_side == REC_SIDE_MAIN ) );
	RecWin_Button( rw_gump, 24, 74, RWB_ROLE, "Role players", RecWin_PickHue( rw_side == REC_SIDE_ROLE ) );
	RecWin_Button( rw_gump, 24, 96, RWB_BETA, "Beta legends", RecWin_PickHue( rw_side == REC_SIDE_BETA ) );

	var rw_y := 134;
	foreach rw_entry in ( Rec_Groups() )
		RecWin_Button( rw_gump, 24, rw_y, RWB_GROUP + _rw_entry_iter, rw_entry.title, RecWin_PickHue( rw_entry.key == rw_group and !rw_mine ) );
		rw_y := rw_y + 22;
	endforeach
	RecWin_Button( rw_gump, 24, rw_y + 16, RWB_MINE, "My records", RecWin_PickHue( rw_mine ) );

	if( Rec_Meta( "Paused" ) )
		GFHTMLArea( rw_gump, 24, rw_y + 50, 160, 60, "<basefont color=#FF6666>The book is closed. Nothing is recorded now.</basefont>" );
	endif
	if( rw_staff )
		if( Rec_Meta( "Paused" ) )
			RecWin_Button( rw_gump, 24, RWIN_HEIGHT - 34, RWB_REOPEN, "Open the book", RWIN_HUE_STAFF );
		else
			RecWin_Button( rw_gump, 24, RWIN_HEIGHT - 34, RWB_CLOSE, "Close the beta book", RWIN_HUE_STAFF );
		endif
	endif

endfunction

function RecWin_Paging( byref rw_gump, byref rw_page, rw_count )

	var rw_pages := CInt( ( rw_count + RWIN_ROWS - 1 ) / RWIN_ROWS );
	if( rw_pages < 1 )
		rw_pages := 1;
	endif
	if( rw_page > rw_pages )
		rw_page := rw_pages;
	elseif( rw_page < 1 )
		rw_page := 1;
	endif
	if( rw_page > 1 )
		RecWin_Button( rw_gump, 540, RWIN_HEIGHT - 34, RWB_PREV, "Back", RWIN_HUE_TEXT );
	endif
	GFTextLine( rw_gump, 600, RWIN_HEIGHT - 34, RWIN_HUE_NOTE, rw_page + "/" + rw_pages );
	if( rw_page < rw_pages )
		RecWin_Button( rw_gump, 640, RWIN_HEIGHT - 34, RWB_NEXT, "Next", RWIN_HUE_TEXT );
	endif

endfunction

// The lists of a group. Of the long groups (skills, bosses) the ones somebody is on come first. The beta side shows only those.
function RecWin_SortedLines( rw_group, rw_side )

	var rw_filled := array{}, rw_empty := array{};
	foreach rw_line in ( Rec_Lines( rw_group ) )
		var rw_rows := Rec_Rows( rw_side, rw_line.id );
		if( rw_rows.size() )
			rw_filled.append( rw_line );
		elseif( rw_side != REC_SIDE_BETA )
			if( rw_group == "skill" or rw_group == "boss" )
				rw_empty.append( rw_line );
			else
				rw_filled.append( rw_line );
			endif
		endif
	endforeach
	foreach rw_line in rw_empty
		rw_filled.append( rw_line );
	endforeach
	return rw_filled;

endfunction

function RecWin_Lines( byref rw_gump, rw_group, rw_side, rw_lines, byref rw_page )

	foreach rw_entry in ( Rec_Groups() )
		if( rw_entry.key == rw_group )
			GFTextLine( rw_gump, RWIN_RIGHT, 18, RWIN_HUE_GOLD, rw_entry.title );
		endif
	endforeach
	RecWin_Paging( rw_gump, rw_page, rw_lines.size() );
	if( !rw_lines.size() )
		GFTextLine( rw_gump, RWIN_RIGHT, 52, RWIN_HUE_NOTE, "Nothing here yet." );
		return 0;
	endif

	var rw_y := 52, rw_i;
	for( rw_i := ( rw_page - 1 ) * RWIN_ROWS + 1; rw_i <= rw_lines.size() and rw_i <= rw_page * RWIN_ROWS; rw_i := rw_i + 1 )
		var rw_line := rw_lines[rw_i];
		var rw_rows := Rec_Rows( rw_side, rw_line.id );
		var rw_leader := 0, rw_seen := 0;
		foreach rw_row in rw_rows
			if( !rw_row.hid )
				rw_seen := rw_seen + 1;
				if( _rw_row_iter == 1 )
					rw_leader := rw_row;
				endif
			endif
		endforeach
		if( rw_rows.size() )
			RecWin_Button( rw_gump, RWIN_RIGHT, rw_y, RWB_LINE + rw_i, "", RWIN_HUE_TEXT );
			GFTextCrop( rw_gump, RWIN_RIGHT + 18, rw_y, 180, 20, RWIN_HUE_TEXT, rw_line.title );
			if( rw_leader )
				GFTextCrop( rw_gump, 405, rw_y, 130, 20, RWIN_HUE_ON, rw_leader.name );
				var rw_value := Rec_ValueText( rw_line.id, rw_leader.val );
				if( rw_group == "boss" or rw_value == "" )
					rw_value := Rec_Day( rw_leader.at );
				endif
				GFTextCrop( rw_gump, 540, rw_y, 95, 20, RWIN_HUE_NOTE, rw_value );
			endif
			if( rw_seen > 1 and rw_group != "first" )
				GFTextCrop( rw_gump, 640, rw_y, 65, 20, RWIN_HUE_NOTE, "+" + ( rw_seen - 1 ) + " more" );
			endif
		else
			GFTextCrop( rw_gump, RWIN_RIGHT + 18, rw_y, 180, 20, RWIN_HUE_NOTE, rw_line.title );
			GFTextLine( rw_gump, 405, rw_y, RWIN_HUE_NOTE, "nobody yet" );
		endif
		rw_y := rw_y + 22;
	endfor
	return 1;

endfunction

function RecWin_List( byref rw_gump, rw_line, rw_rows, byref rw_page, rw_staff )

	GFTextLine( rw_gump, RWIN_RIGHT, 18, RWIN_HUE_GOLD, rw_line.title );
	RecWin_Button( rw_gump, 600, 18, RWB_BACK, "All lists", RWIN_HUE_TEXT );

	// players don't see hidden entries, but the places stay what they are
	var rw_shown := array{};
	foreach rw_row in rw_rows
		if( rw_staff or !rw_row.hid )
			rw_shown.append( _rw_row_iter );
		endif
	endforeach
	RecWin_Paging( rw_gump, rw_page, rw_shown.size() );

	var rw_y := 52, rw_i;
	for( rw_i := ( rw_page - 1 ) * RWIN_ROWS + 1; rw_i <= rw_shown.size() and rw_i <= rw_page * RWIN_ROWS; rw_i := rw_i + 1 )
		var rw_no := rw_shown[rw_i];
		var rw_row := rw_rows[rw_no];
		var rw_hue := RWIN_HUE_TEXT;
		if( rw_row.hid )
			rw_hue := RWIN_HUE_NOTE;
		elseif( rw_no == 1 )
			rw_hue := RWIN_HUE_GOLD;
		endif
		var rw_name := rw_row.name;
		if( rw_row.role )
			rw_name := rw_name + " (RP)";
		endif
		GFTextLine( rw_gump, RWIN_RIGHT, rw_y, RWIN_HUE_NOTE, rw_no + "." );
		GFTextCrop( rw_gump, RWIN_RIGHT + 32, rw_y, 130, 20, rw_hue, rw_name );
		GFTextCrop( rw_gump, 366, rw_y, 84, 20, RWIN_HUE_NOTE, Rec_ValueText( rw_line.id, rw_row.val ) );
		if( rw_row.at )
			GFTextLine( rw_gump, 452, rw_y, RWIN_HUE_NOTE, Rec_Day( rw_row.at ) );
		endif
		if( rw_staff and rw_no < 1000 )
			var rw_word := "Hide";
			if( rw_row.hid )
				rw_word := "Show";
			endif
			RecWin_Button( rw_gump, 535, rw_y, RWB_HIDE + rw_no, rw_word, RWIN_HUE_STAFF );
			if( rw_row.serial )
				RecWin_Button( rw_gump, 587, rw_y, RWB_ALL + rw_no, "All", RWIN_HUE_STAFF );
			endif
			RecWin_Button( rw_gump, 626, rw_y, RWB_NAME + rw_no, "Fix", RWIN_HUE_STAFF );
			RecWin_Button( rw_gump, 666, rw_y, RWB_REMOVE + rw_no, "Del", RWIN_HUE_STAFF );
		endif
		rw_y := rw_y + 22;
	endfor

endfunction

// What the character has from training alone, and their own counts.
function RecWin_Mine( byref rw_gump, who )

	GFTextLine( rw_gump, RWIN_RIGHT, 18, RWIN_HUE_GOLD, "My records" );
	GFTextLine( rw_gump, RWIN_RIGHT, 48, RWIN_HUE_NOTE, "The book counts trained skill only, so .showclasse can say a higher level." );

	var rw_values := Rec_TrainedSkills( who ), rw_y := 78;
	foreach rw_classe in ( GetClasseIds() )
		var rw_level := Rec_TrainedLevel( who, rw_classe, rw_values );
		GFTextLine( rw_gump, RWIN_RIGHT, rw_y, RWIN_HUE_TEXT, GetClasseName( rw_classe ) );
		if( rw_level )
			GFTextLine( rw_gump, 310, rw_y, RWIN_HUE_ON, "level " + rw_level );
		else
			GFTextLine( rw_gump, 310, rw_y, RWIN_HUE_NOTE, "-" );
		endif
		rw_y := rw_y + 22;
	endforeach

	rw_y := 78;
	var rw_done := Rec_PersonProp( who.serial, "Done" ), rw_places := 0;
	if( TypeOf( rw_done ) == "Dictionary" )
		rw_places := rw_done.size();
	endif
	RecWin_MyNumber( rw_gump, rw_y, "Entries in the book", rw_places );
	RecWin_MyNumber( rw_gump, rw_y, "Monsters killed", Rec_PersonProp( who.serial, "Kills" ) );
	RecWin_MyNumber( rw_gump, rw_y, "Deaths", Rec_PersonProp( who.serial, "Deaths" ) );
	RecWin_MyNumber( rw_gump, rw_y, "Items trashed", Rec_PersonProp( who.serial, "Trash" ) );
	RecWin_MyNumber( rw_gump, rw_y, "Arcomage wins", Rec_PersonProp( who.serial, "Wins" ) );
	RecWin_MyNumber( rw_gump, rw_y, "My best karma", Rec_PersonProp( who.serial, "BestKarma" ) );
	RecWin_MyNumber( rw_gump, rw_y, "My worst karma", Rec_PersonProp( who.serial, "WorstKarma" ) );
	RecWin_MyNumber( rw_gump, rw_y, "My most fame", Rec_PersonProp( who.serial, "BestFame" ) );

endfunction

function RecWin_MyNumber( byref rw_gump, byref rw_y, rw_title, rw_number )

	GFTextLine( rw_gump, 430, rw_y, RWIN_HUE_TEXT, rw_title );
	GFTextLine( rw_gump, 590, rw_y, RWIN_HUE_ON, Rec_Commas( rw_number ) );
	rw_y := rw_y + 22;

endfunction

// ---------------------------------------------------------------------------------------------------- staff

function RecWin_StaffRow( who, rw_side, rw_line, rw_row, rw_kind )

	var rw_what := rw_row.name + ", " + rw_line.title;
	case( rw_kind )
		RWB_HIDE:
			var rw_word := "hide";
			if( rw_row.hid )
				rw_word := "show";
			endif
			if( Rec_EditRow( rw_side, rw_line.id, rw_row, rw_word ) )
				RecWin_Log( who, rw_word + ": " + rw_what );
				return "Done.";
			endif
		RWB_ALL:
			var rw_all_word := "hide";
			if( rw_row.hid )
				rw_all_word := "show";
			endif
			if( !YesNo( who, Rec_Capital( rw_all_word ) + " " + rw_row.name + " on every list?" ) )
				return "Nothing changed.";
			endif
			var rw_count := Rec_EditPerson( rw_row.serial, rw_all_word );
			RecWin_Log( who, rw_all_word + " everywhere: " + rw_row.name );
			return rw_count + " entries changed.";
		RWB_NAME:
			SendSysMessage( who, "Type the right name for this entry, or press Escape." );
			var rw_name := RequestInput( who, who.backpack, "" );
			if( !rw_name )
				return "Nothing changed.";
			endif
			rw_name := CStr( rw_name );
			if( Len( rw_name ) > 40 )
				return "That name is too long.";
			endif
			if( Rec_EditRow( rw_side, rw_line.id, rw_row, "name", rw_name ) )
				RecWin_Log( who, "name: " + rw_what + " -> " + rw_name );
				return "Done.";
			endif
		RWB_REMOVE:
			if( !YesNo( who, "Remove " + rw_row.name + " from this list for good?" ) )
				return "Nothing changed.";
			endif
			if( Rec_EditRow( rw_side, rw_line.id, rw_row, "remove" ) )
				RecWin_Log( who, "remove: " + rw_what );
				return "Removed.";
			endif
	endcase
	return "That entry has changed meanwhile.";

endfunction

function RecWin_Log( who, rw_text )

	LogToFile( ":records:records.log", who.name + " " + rw_text, LOG_DATETIME );
	Print( "[Records] " + who.name + " " + rw_text );

endfunction

function RecWin_CloseBook( who, rw_staff )

	if( !rw_staff )
		return "";
	endif
	if( !YesNo( who, "Move every record to the beta legends and stop recording?" ) )
		return "Nothing changed.";
	endif
	if( !YesNo( who, "Really? This can't be undone." ) )
		return "Nothing changed.";
	endif
	var rw_count := Rec_CloseBook();
	RecWin_Log( who, "closed the book: " + rw_count + " entries to the beta legends" );
	return rw_count + " entries are beta legends now.";

endfunction

function RecWin_OpenBook( who, rw_staff )

	if( !rw_staff )
		return "";
	endif
	if( !YesNo( who, "Open the empty book and start recording?" ) )
		return "Nothing changed.";
	endif
	Rec_OpenBook();
	RecWin_Log( who, "opened the book" );
	return "Recording starts within a minute.";

endfunction
