// skywindow.inc -- the sky picture and the book of stars (2026-12-28). The windows with a typing field have no button number 1:
// a right click close can answer 1.
include ":mdgumps:gumps";
include ":astronomy:include/astro";

const ASTW_HUE_TEXT  := 1152;
const ASTW_HUE_NOTE  := 2101;
const ASTW_HUE_GOLD  := 53;

const ASTW_GOLD      := "#FFE9A8";
const ASTW_WHITE     := "#FFFFFF";
const ASTW_DARK      := "#1A2340";

const ASTW_ROWS      := 14;

const ASTW_BTN_PREV  := 2;
const ASTW_BTN_NEXT  := 3;
const ASTW_BTN_ALL   := 4;
const ASTW_BTN_MINE  := 5;
const ASTW_BTN_NOW   := 6;
const ASTW_BTN_ROW   := 1000;	// + the number of the constellation

// The sky behind the glass, by the part of the night.
function AST_SkyPicture( ast_part )

	case( ast_part )
		1:			return 0x67F;
		2:			return 0x686;
		3:			return 0x684;
		4:			return 0x681;
		default:	return 0x67E;
	endcase

endfunction

function AST_DrawStars( byref ast_gump, ast_stars )

	foreach ast_star in ast_stars
		GFGumpPic( ast_gump, ast_star[2], ast_star[3], ast_star[1] );
	endforeach

endfunction

function AST_Centered( byref ast_gump, ast_x, ast_y, ast_width, ast_height, ast_colour, ast_words )

	GFHTMLArea( ast_gump, ast_x, ast_y, ast_width, ast_height, "<CENTER><BASEFONT COLOR=" + ast_colour + ">" + ast_words + "</BASEFONT></CENTER>" );

endfunction

function AST_AddButton( byref ast_gump, ast_x, ast_y, ast_value, ast_label )

	GFAddButton( ast_gump, ast_x, ast_y, 4005, 4007, GF_CLOSE_BTN, ast_value );
	GFTextLine( ast_gump, ast_x + 36, ast_y + 2, ASTW_HUE_TEXT, ast_label );

endfunction

// ---------------------------------------------------------------------------------------------------- the book of stars

function AST_ShowBook( who )

	var ast_view := ASTW_BTN_ALL, ast_page := 1;
	while( who )
		var ast_all := AST_AllEntries();
		var ast_part := AST_NightPart();
		var ast_shown := array{};
		foreach ast_entry in ast_all
			if( ast_view == ASTW_BTN_ALL )
				ast_shown.append( ast_entry );
			elseif( ast_view == ASTW_BTN_MINE and ast_entry.serial == who.serial )
				ast_shown.append( ast_entry );
			elseif( ast_view == ASTW_BTN_NOW and ast_entry.part == ast_part )
				ast_shown.append( ast_entry );
			endif
		endforeach
		var ast_pages := CInt( ( ast_shown.size() + ASTW_ROWS - 1 ) / ASTW_ROWS );
		if( ast_pages < 1 )
			ast_pages := 1;
		endif
		if( ast_page > ast_pages )
			ast_page := ast_pages;
		endif

		var ast_answer := GFSendGump( who, AST_BookPage( ast_shown, ast_all.size(), ast_view, ast_page, ast_pages, ast_part ) );
		var ast_button := CInt( ast_answer[0] );
		if( ast_button > ASTW_BTN_ROW )
			if( !AST_ShowEntry( who, ast_button - ASTW_BTN_ROW ) )
				return 0;
			endif
			continue;
		endif
		case( ast_button )
			ASTW_BTN_PREV:
				if( ast_page > 1 )
					ast_page := ast_page - 1;
				endif
			ASTW_BTN_NEXT:
				ast_page := ast_page + 1;
			ASTW_BTN_ALL:
			ASTW_BTN_MINE:
			ASTW_BTN_NOW:
				ast_view := ast_button;
				ast_page := 1;
			default:
				return 0;
		endcase
	endwhile
	return 0;

endfunction

function AST_BookPage( ast_shown, ast_count, ast_view, ast_page, ast_pages, ast_part )

	var ast_gump := GFCreateGump( 60, 50 );
	GFPage( ast_gump, 0 );
	GFResizePic( ast_gump, 0, 0, 9270, 720, 480 );
	GFTextLine( ast_gump, 24, 16, ASTW_HUE_GOLD, "The book of stars" );
	GFTextLine( ast_gump, 180, 16, ASTW_HUE_TEXT, "With a name: " + ast_count + ". Waiting for one: " + AST_WaitingCount() + "." );

	AST_AddButton( ast_gump, 24, 42, ASTW_BTN_ALL, AST_Marked( "All", ast_view == ASTW_BTN_ALL ) );
	AST_AddButton( ast_gump, 150, 42, ASTW_BTN_MINE, AST_Marked( "Found by me", ast_view == ASTW_BTN_MINE ) );
	AST_AddButton( ast_gump, 330, 42, ASTW_BTN_NOW, AST_Marked( "In the sky now", ast_view == ASTW_BTN_NOW ) );

	GFTextLine( ast_gump, 62, 74, ASTW_HUE_GOLD, "No." );
	GFTextLine( ast_gump, 105, 74, ASTW_HUE_GOLD, "Name" );
	GFTextLine( ast_gump, 330, 74, ASTW_HUE_GOLD, "Found by" );
	GFTextLine( ast_gump, 500, 74, ASTW_HUE_GOLD, "When" );
	GFTextLine( ast_gump, 605, 74, ASTW_HUE_GOLD, "Dials" );

	var ast_row, ast_y := 96;
	for( ast_row := ( ast_page - 1 ) * ASTW_ROWS + 1; ast_row <= ast_page * ASTW_ROWS and ast_row <= ast_shown.size(); ast_row := ast_row + 1 )
		var ast_entry := ast_shown[ast_row];
		GFAddButton( ast_gump, 24, ast_y, 4005, 4007, GF_CLOSE_BTN, ASTW_BTN_ROW + ast_entry.num );
		GFTextLine( ast_gump, 62, ast_y + 2, ASTW_HUE_NOTE, CStr( ast_entry.num ) );
		GFTextCrop( ast_gump, 105, ast_y + 2, 215, 20, ASTW_HUE_TEXT, ast_entry.name );
		GFTextCrop( ast_gump, 330, ast_y + 2, 160, 20, ASTW_HUE_TEXT, ast_entry.finder );
		GFTextLine( ast_gump, 500, ast_y + 2, ASTW_HUE_TEXT, AST_PartName( ast_entry.part ) );
		GFTextLine( ast_gump, 605, ast_y + 2, ASTW_HUE_TEXT, ast_entry.first + " / " + AST_SecondText( ast_entry.second ) );
		ast_y := ast_y + 24;
	endfor
	if( !ast_shown.size() )
		var ast_empty := "Nobody has recorded a constellation yet.";
		if( ast_view == ASTW_BTN_MINE )
			ast_empty := "You have not recorded a constellation yet.";
		elseif( ast_view == ASTW_BTN_NOW )
			ast_empty := "None of the constellations with a name is in the sky now (" + Lower( AST_PartName( ast_part ) ) + ").";
		endif
		GFTextLine( ast_gump, 62, 110, ASTW_HUE_NOTE, ast_empty );
	endif

	if( ast_page > 1 )
		AST_AddButton( ast_gump, 24, 442, ASTW_BTN_PREV, "Back" );
	endif
	GFTextLine( ast_gump, 320, 444, ASTW_HUE_NOTE, "Page " + ast_page + " of " + ast_pages );
	if( ast_page < ast_pages )
		AST_AddButton( ast_gump, 600, 442, ASTW_BTN_NEXT, "Next" );
	endif
	return ast_gump;

endfunction

function AST_Marked( ast_label, ast_chosen )

	if( ast_chosen )
		return "[" + ast_label + "]";
	endif
	return ast_label;

endfunction

// The picture of one constellation. Returns 1 for "back to the list", 0 when the window was closed.
function AST_ShowEntry( who, ast_no )

	var ast_entry := AST_EntryOf( ast_no );
	if( !ast_entry )
		return 1;
	endif
	var ast_sky := AST_Get( ast_entry.key );
	if( !ast_sky )
		return 1;
	endif
	var ast_gump := GFCreateGump( 60, 20 );
	GFPage( ast_gump, 0 );
	GFGumpPic( ast_gump, 0, 0, AST_SkyPicture( ast_entry.part ) );
	AST_DrawStars( ast_gump, ast_sky.stars );
	GFResizePic( ast_gump, 100, 570, 9270, 460, 124 );
	GFTextLine( ast_gump, 122, 586, ASTW_HUE_GOLD, ast_entry.num + ". " + ast_entry.name );
	GFTextLine( ast_gump, 122, 608, ASTW_HUE_TEXT, "Found by " + ast_entry.finder + " on " + StrFormatTime( "%d %B %Y", ast_entry.at ) );
	GFTextLine( ast_gump, 122, 630, ASTW_HUE_TEXT, AST_PartName( ast_entry.part ) + " (" + AST_PartHours( ast_entry.part ) + "), dials at " + ast_entry.first + " and " + AST_SecondText( ast_entry.second ) );
	AST_AddButton( ast_gump, 122, 656, ASTW_BTN_PREV, "Back to the book" );
	var ast_answer := GFSendGump( who, ast_gump );
	return CInt( ast_answer[0] ) == ASTW_BTN_PREV;

endfunction
