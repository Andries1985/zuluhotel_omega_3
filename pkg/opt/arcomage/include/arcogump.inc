// Arcomage gumps: setup (pick a difficulty), the board, resign confirm, result, and the
// .arcomage stats/leaderboard gump. 2026-10-23: new package.
use uo;
use os;
use basic;

include ":mdgumps:gumps_ex";
include ":arcomage:arcocards";
include ":arcomage:arcorecords";

const ARCO_BTN_OK := 1;
const ARCO_BTN_RESIGN := 2;
const ARCO_BTN_CANCEL := 3;
const ARCO_BTN_START := 10;
const ARCO_BTN_PLAY := 100;      // + hand slot
const ARCO_BTN_DISCARD := 200;   // + hand slot
const ARCO_RADIO_DIFF := 1000;   // + difficulty

const ARCO_HUE_TITLE := 53;
const ARCO_HUE_TEXT := 1152;
const ARCO_HUE_DIM := 999;
const ARCO_HUE_GOOD := 68;
const ARCO_HUE_BAD := 38;

// 2026-10-25: cards made taller (text was hidden behind the buttons) and room for 3 log lines.
// The keeps stand on the info panels' bottom edge and a bar at its goal is exactly as tall
// as the panels, whatever the goal; numbers and names sit under the bars.
const ARCO_BOARD_W := 900;
const ARCO_BOARD_H := 680;
const ARCO_PANEL_Y := 60;
const ARCO_PANEL_H := 205;
const ARCO_TOWER_BASE := 265;     // ARCO_PANEL_Y + ARCO_PANEL_H
const ARCO_TOWER_MAX_H := 205;    // ARCO_PANEL_H
const ARCO_BAR_NUMBER_Y := 269;
const ARCO_KEEP_NAME_Y := 289;
const ARCO_LOG_Y := 315;
const ARCO_LOG_LINES := 3;
const ARCO_CARD_W := 104;
const ARCO_CARD_H := 284;
const ARCO_CARD_GAP := 6;
const ARCO_CARD_Y := 380;

function ArcoResourceHtmlColor( resource, enabled := 1 )

	if( !enabled )
		return "#808080";
	endif
	case( resource )
		"ore":      return "#A8432F";
		"reagents": return "#2F5FA8";
		"recruits": return "#3C7D3F";
	endcase
	return "#333333";

endfunction

function ArcoResourceHue( resource )

	case( resource )
		"ore":      return 38;
		"reagents": return 89;
		"recruits": return 68;
	endcase
	return ARCO_HUE_TEXT;

endfunction

function ArcoResourceIcon( resource )

	case( resource )
		"ore":      return 0x19B9;   // pile of ore
		"reagents": return 0x0F7B;   // blood moss
		"recruits": return 0x13B9;   // sword
	endcase
	return 0x0EED;

endfunction

function ArcoCommas( number )

	var text := CStr( CInt( number ) );
	var joined := "";
	var count := 0;
	var i;
	for( i := len( text ); i >= 1; i := i - 1 )
		if( count == 3 )
			joined := "," + joined;
			count := 0;
		endif
		joined := text[i] + joined;
		count := count + 1;
	endfor
	return joined;

endfunction

// ---------------------------------------------------------------- setup

// Shows the challenge gump. Returns the chosen difficulty, or 0 if the player declines.
function ArcoSetupGump( who, npc_name, rules, rec, default_difficulty := 90 )

	var gump := GFCreateGump( 80, 80, 470, 430 );
	GFResizePic( gump, 0, 0, 9270, 470, 430 );
	GFTextMid( gump, 0, 18, 470, ARCO_HUE_TITLE, npc_name + " plays Arcomage" );

	GFPage( gump, 1 );
	var info := "<BASEFONT COLOR=#FFFFFF>First to a tower of " + CStr( rules.wintower ) + ", or " + CStr( rules.winresource )
		+ " of any one resource, wins - or knock the enemy tower down to nothing.<BR>"
		+ "Both start with tower " + CStr( rules.tower ) + " and wall " + CStr( rules.wall )
		+ ", producing " + CStr( rules.oreprod ) + " ore, " + CStr( rules.reagentprod ) + " reagents and "
		+ CStr( rules.recruitprod ) + " recruits a turn. Hand: " + CStr( rules.handsize ) + " cards.</BASEFONT>";
	GFHTMLArea( gump, 25, 45, 420, 90, info );

	GFTextLine( gump, 25, 140, ARCO_HUE_TITLE, "Pick a difficulty" );
	GFTextLine( gump, 245, 140, ARCO_HUE_DIM, "Daily gold" );
	GFTextLine( gump, 370, 140, ARCO_HUE_DIM, "Your wins" );

	GFSetRadioGroup( gump, 1 );
	var y := 165;
	var diffs := ArcoDifficulties();
	foreach difficulty in diffs
		var checked := 0;
		if( difficulty == default_difficulty )
			checked := 1;
		endif
		GFRadioButton( gump, 25, y, 208, 209, checked, ARCO_RADIO_DIFF + difficulty );
		GFTextLine( gump, 55, y, ARCO_HUE_TEXT, "Difficulty " + CStr( difficulty ) );
		if( ArcoDailyGoldClaimed( who, difficulty ) )
			GFTextLine( gump, 245, y, ARCO_HUE_DIM, "claimed today" );
		else
			GFTextLine( gump, 245, y, ARCO_HUE_GOOD, ArcoCommas( ArcoDailyGoldAmount( difficulty ) ) + " gold" );
		endif
		var wins := ArcoGridWins( rec, rules.id, difficulty );
		if( wins )
			GFTextLine( gump, 370, y, ARCO_HUE_GOOD, CStr( wins ) );
		else
			GFTextLine( gump, 370, y, ARCO_HUE_DIM, "-" );
		endif
		y := y + 30;
	endforeach

	GFHTMLArea( gump, 25, 320, 420, 40, "<BASEFONT COLOR=#B0B0B0>Daily gold is paid for your first win at each difficulty per day, against anyone. 150 plays its best move every time; 30 plays at random.</BASEFONT>" );

	GFAddButton( gump, 25, 380, 4005, 4007, GF_CLOSE_BTN, ARCO_BTN_START );
	GFTextLine( gump, 60, 381, ARCO_HUE_TEXT, "Play" );
	GFAddButton( gump, 165, 380, 4011, 4013, GF_PAGE_BTN, 2 );
	GFTextLine( gump, 200, 381, ARCO_HUE_TEXT, "How to play" );
	GFAddButton( gump, 340, 380, 4017, 4019, GF_CLOSE_BTN, ARCO_BTN_CANCEL );
	GFTextLine( gump, 375, 381, ARCO_HUE_TEXT, "No thanks" );

	GFPage( gump, 2 );
	var rules_text := "<BASEFONT COLOR=#FFFFFF>"
		+ "<B>Your keep.</B> You have a tower and a wall. Damage hits the wall first; whatever the wall can't stop comes off the tower.<BR><BR>"
		+ "<B>Resources.</B> Your Mine makes Ore, your Grove makes Reagents and your Barracks make Recruits. "
		+ "At the start of each of your turns every producer adds its level to your stock.<BR><BR>"
		+ "<B>Your turn.</B> You draw a card, then play one card you can afford or discard one. "
		+ "Some cards let you play again. A card's cost is shown in its resource's colour.<BR><BR>"
		+ "<B>Winning.</B> Build your tower to the goal, stockpile the goal in any one resource, "
		+ "or bring the enemy tower down to 0. If both sides reach a goal on the same card, it's a draw.<BR><BR>"
		+ "<B>Leaving.</B> Walking away from the table or logging out forfeits the game."
		+ "</BASEFONT>";
	GFHTMLArea( gump, 25, 45, 420, 320, rules_text, 0, 1 );
	GFAddButton( gump, 25, 380, 4014, 4016, GF_PAGE_BTN, 1 );
	GFTextLine( gump, 60, 381, ARCO_HUE_TEXT, "Back" );

	var data := GFSendGump( who, gump );
	if( !data || data[0] != ARCO_BTN_START )
		return 0;
	endif

	foreach difficulty in diffs
		if( data[ARCO_RADIO_DIFF + difficulty] )
			return difficulty;
		endif
	endforeach
	return default_difficulty;

endfunction

// ---------------------------------------------------------------- board

function ArcoBarHeight( value, goal )

	value := CInt( value );
	if( value <= 0 )
		return 0;
	endif
	if( goal < 1 )
		goal := 1;
	endif
	var h := CInt( value * ARCO_TOWER_MAX_H / goal );
	if( h > ARCO_TOWER_MAX_H )
		h := ARCO_TOWER_MAX_H;
	elseif( h < 10 )
		h := 10;
	endif
	return h;

endfunction

function ArcoDrawBar( byref gump, x, width, value, goal, gump_id )

	var h := ArcoBarHeight( value, goal );
	if( h > 0 )
		GFResizePic( gump, x, ARCO_TOWER_BASE - h, gump_id, width, h );
	endif
	GFTextMid( gump, x - 10, ARCO_BAR_NUMBER_Y, width + 20, ARCO_HUE_TEXT, CStr( CInt( value ) ) );

endfunction

function ArcoDrawSidePanel( byref gump, x, y, title, side )

	GFResizePic( gump, x, y, 9200, 190, ARCO_PANEL_H );
	GFTextMid( gump, x, y + 10, 190, ARCO_HUE_TITLE, title );

	var rows := array{
		array{ "Tower", side["tower"], ARCO_HUE_TEXT },
		array{ "Wall", side["wall"], ARCO_HUE_TEXT },
		array{ "Mine", side["oreprod"], ArcoResourceHue( "ore" ) },
		array{ "Ore", side["ore"], ArcoResourceHue( "ore" ) },
		array{ "Grove", side["reagentprod"], ArcoResourceHue( "reagents" ) },
		array{ "Reagents", side["reagents"], ArcoResourceHue( "reagents" ) },
		array{ "Barracks", side["recruitprod"], ArcoResourceHue( "recruits" ) },
		array{ "Recruits", side["recruits"], ArcoResourceHue( "recruits" ) }
	};
	var row_y := y + 36;
	var i;
	for( i := 1; i <= rows.size(); i := i + 1 )
		GFTextLine( gump, x + 20, row_y, rows[i][3], rows[i][1] );
		GFTextRight( gump, x + 170, row_y, rows[i][3], CStr( CInt( rows[i][2] ) ) );
		row_y := row_y + 20;
		if( i == 2 )
			row_y := row_y + 4;
		endif
	endfor

endfunction

// affordable colours the name and cost; can_play / can_discard add the buttons.
function ArcoDrawCard( byref gump, x, slot, card, affordable, can_play, can_discard )

	var y := ARCO_CARD_Y;
	GFResizePic( gump, x, y, 9350, ARCO_CARD_W, ARCO_CARD_H );

	var color := ArcoResourceHtmlColor( card.resource, affordable );
	GFHTMLArea( gump, x + 4, y + 6, ARCO_CARD_W - 8, 36, "<CENTER><BASEFONT COLOR=" + color + "><B>" + card.name + "</B></BASEFONT></CENTER>" );
	GFTilePic( gump, x + 30, y + 44, ArcoResourceIcon( card.resource ) );
	GFHTMLArea( gump, x + 4, y + 92, ARCO_CARD_W - 8, 18, "<CENTER><BASEFONT COLOR=" + color + ">" + CStr( card.cost ) + " " + ArcoResourceLabel( card.resource ) + "</BASEFONT></CENTER>" );
	GFHTMLArea( gump, x + 4, y + 112, ARCO_CARD_W - 8, 128, "<BASEFONT COLOR=#2A2A2A>" + card.text + "</BASEFONT>" );

	if( can_play )
		GFAddButton( gump, x + 8, y + 244, 2117, 2118, GF_CLOSE_BTN, ARCO_BTN_PLAY + slot );
		GFTextLine( gump, x + 26, y + 241, 0, "Play" );
	endif
	if( can_discard )
		GFAddButton( gump, x + 8, y + 262, 2117, 2118, GF_CLOSE_BTN, ARCO_BTN_DISCARD + slot );
		GFTextLine( gump, x + 26, y + 259, 0, "Discard" );
	endif

endfunction

// 2026-10-25: one board for solo, both PvP seats and watchers. view is a struct (ArcoNewView):
//   title, rules, left_name, right_name, left_keep, right_keep (labels under the keeps),
//   log (array of lines), discard_mode, can_act (cards get Play/Discard), show_hand,
//   resign (Resign button), closable, status (a highlighted line, "" for none),
//   last_card / last_note / last_discarded (2026-12-03: the card shown in the middle of the art board).
// left is drawn as the viewer's own side; its hand is shown when show_hand is set.
function ArcoNewView( rules, title, left_name, right_name )

	return struct{ "title" := title, "rules" := rules, "left_name" := left_name, "right_name" := right_name,
		"left_keep" := left_name, "right_keep" := right_name, "log" := array, "discard_mode" := 0,
		"can_act" := 0, "show_hand" := 0, "resign" := 0, "closable" := 0, "status" := "",
		"last_card" := 0, "last_note" := "", "last_discarded" := 0, "result" := 0 };

endfunction

// 2026-12-04: the end of a game is shown on the board itself. A result is
// struct{ word ("VICTORY" / "DEFEAT" / "DRAW" / "<name> WINS"), color (HTML), reason,
// lines (array of struct{ text, color }) }; it replaces the log, with an OK button under it.
function ArcoNewResult( word, color, reason, lines := 0 )

	if( !lines )
		lines := array{};
	endif
	return struct{ "word" := word, "color" := color, "reason" := reason, "lines" := lines };

endfunction

// Turns a view into the final board: nothing to play, no Resign, and no right-click close
// (only the OK button ends it).
function ArcoSetResult( byref view, result )

	view.can_act := 0;
	view.discard_mode := 0;
	view.resign := 0;
	view.closable := 0;
	view.status := "";
	view.result := result;

endfunction

// The result word, big and bold. 2026-12-04: CENTER must be the innermost tag - in the client a
// <B> resets the alignment to left, which left-aligned the word when CENTER was outside it.
function ArcoResultWordHtml( result )

	return "<BASEFONT COLOR=" + result.color + "><BIG><B><CENTER>" + result.word + "</CENTER></B></BIG></BASEFONT>";

endfunction

// The reason and any extra lines, centred. Drawn in its own area under the word, so the gap
// between them is a fixed spacer line.
function ArcoResultDetailHtml( result )

	var html := "<CENTER><BASEFONT COLOR=#FFFFFF>" + result.reason + "</BASEFONT>";
	var lines := result.lines;
	foreach line in lines
		html := html + "<BR><BASEFONT COLOR=" + line.color + ">" + line.text + "</BASEFONT>";
	endforeach
	return html + "</CENTER>";

endfunction

// Word box (28 high), a 16 px spacer line, then the details in the rest of the height.
const ARCO_RESULT_WORD_H := 28;
const ARCO_RESULT_SPACER := 16;

function ArcoDrawResult( byref gump, x, y, width, height, result )

	GFHTMLArea( gump, x, y, width, ARCO_RESULT_WORD_H, ArcoResultWordHtml( result ) );
	var detail_y := y + ARCO_RESULT_WORD_H + ARCO_RESULT_SPACER;
	GFHTMLArea( gump, x, detail_y, width, height - ( detail_y - y ), ArcoResultDetailHtml( result ) );

endfunction

// Shows the final board until OK is pressed (it can't be right-clicked away). Gives up after a
// few closes without OK (logged out, or the server closed it), so it can never spin.
function ArcoShowResultBoard( who, view, left, right )

	var tries := 0;
	while( who && tries < 5 )
		var data := GFSendGump( who, ArcoBoardGump( view, left, right, ArcoWantsClassic( who ) ) );
		if( data.errortext )
			return 0;
		elseif( CInt( data[0] ) == ARCO_BTN_OK )
			return 1;
		endif
		tries := tries + 1;
	endwhile
	return 0;

endfunction

// 2026-12-03: the board comes in two looks. The art board (gump art 13000-13115) is the default;
// ".arcomage classic" switches a character to the old text board, ".arcomage art" back.
const ARCO_BOARD_PROP := "ArcomageBoard";	// "classic" = the old text board; plain key so it survives restarts

function ArcoWantsClassic( who )

	return ( GetObjProperty( who, ARCO_BOARD_PROP ) == "classic" );

endfunction

function ArcoBoardGump( view, left, right, classic := 0 )

	if( classic )
		return ArcoClassicBoardGump( view, left, right );
	endif
	return ArcoArtBoardGump( view, left, right );

endfunction

// The log lines that fit, newest last, then the highlighted prompt. Returns array of struct{ text, hue }.
function ArcoBoardLines( view, max_lines )

	var prompt := view.status;
	if( view.can_act && view.discard_mode )
		prompt := "Choose a card to discard.";
	endif
	var log_lines := view.log;
	var first := log_lines.size() - max_lines + 1;
	if( prompt != "" )
		first := first + 1;
	endif
	if( first < 1 )
		first := 1;
	endif
	var lines := array;
	var i;
	for( i := first; i <= log_lines.size(); i := i + 1 )
		lines.append( struct{ "text" := log_lines[i], "hue" := ARCO_HUE_TEXT } );
	endfor
	if( prompt != "" )
		lines.append( struct{ "text" := prompt, "hue" := ARCO_HUE_TITLE } );
	endif
	return lines;

endfunction

// Whether each hand card gets a Play / Discard button. Returns struct{ affordable, can_play, can_discard }.
function ArcoCardActions( view, side, card )

	var affordable := ArcoCanAfford( side, card );
	var can_play := 0;
	var can_discard := 0;
	if( view.can_act )
		if( !view.discard_mode )
			if( affordable )
				can_play := 1;
			endif
		endif
		if( !card.undiscardable )
			can_discard := 1;
		endif
	endif
	return struct{ "affordable" := affordable, "can_play" := can_play, "can_discard" := can_discard };

endfunction

// 2026-12-03: the text board from phase 1, kept as the fallback (".arcomage classic").
function ArcoClassicBoardGump( view, left, right )

	var rules := view.rules;
	var gump := GFCreateGump( 20, 20, ARCO_BOARD_W, ARCO_BOARD_H );
	if( !view.closable )
		GFClosable( gump, 0 );
	endif
	GFResizePic( gump, 0, 0, 9270, ARCO_BOARD_W, ARCO_BOARD_H );

	GFTextMid( gump, 0, 14, ARCO_BOARD_W, ARCO_HUE_TITLE, view.title );
	GFTextMid( gump, 0, 34, ARCO_BOARD_W, ARCO_HUE_DIM, "Goal: tower " + CStr( rules.wintower ) + ", or " + CStr( rules.winresource ) + " of any resource" );
	if( view.resign )
		GFAddButton( gump, ARCO_BOARD_W - 50, 14, 4017, 4019, GF_CLOSE_BTN, ARCO_BTN_RESIGN );
		GFTextRight( gump, ARCO_BOARD_W - 56, 15, ARCO_HUE_DIM, "Resign" );
	endif

	ArcoDrawSidePanel( gump, 15, ARCO_PANEL_Y, view.left_name, left );
	ArcoDrawSidePanel( gump, ARCO_BOARD_W - 205, ARCO_PANEL_Y, view.right_name, right );

	// Keeps: the left side's tower and wall, then the right side's, as a share of the tower goal.
	ArcoDrawBar( gump, 330, 50, left["tower"], rules.wintower, 9350 );
	ArcoDrawBar( gump, 392, 20, left["wall"], rules.wintower, 9200 );
	ArcoDrawBar( gump, 488, 20, right["wall"], rules.wintower, 9200 );
	ArcoDrawBar( gump, 520, 50, right["tower"], rules.wintower, 9350 );
	GFTextMid( gump, 310, ARCO_KEEP_NAME_Y, 120, ARCO_HUE_TEXT, view.left_keep );
	GFTextMid( gump, 470, ARCO_KEEP_NAME_Y, 120, ARCO_HUE_TEXT, view.right_keep );

	// The last few things that happened, newest at the bottom, then the highlighted line.
	// 2026-12-04: at the end of the game the result goes there instead, OK button top right.
	if( view.result )
		ArcoDrawResult( gump, 200, ARCO_LOG_Y - 12, ARCO_BOARD_W - 400, ARCO_CARD_Y - ARCO_LOG_Y + 22, view.result );
		GFAddButton( gump, ARCO_BOARD_W - 80, 12, 247, 248, GF_CLOSE_BTN, ARCO_BTN_OK );
	else
		var lines := ArcoBoardLines( view, ARCO_LOG_LINES );
		var line_y := ARCO_LOG_Y;
		foreach line in lines
			GFTextMid( gump, 0, line_y, ARCO_BOARD_W, line.hue, line.text );
			line_y := line_y + 14;
		endforeach
	endif

	if( !view.show_hand )
		return gump;
	endif
	var hand := left["hand"];
	var count := hand.size();
	var x := CInt( ( ARCO_BOARD_W - count * ( ARCO_CARD_W + ARCO_CARD_GAP ) + ARCO_CARD_GAP ) / 2 );
	var i;
	for( i := 1; i <= count; i := i + 1 )
		var card := ArcoGetCard( hand[i] );
		var acts := ArcoCardActions( view, left, card );
		ArcoDrawCard( gump, x, i, card, acts.affordable, acts.can_play, acts.can_discard );
		x := x + ARCO_CARD_W + ARCO_CARD_GAP;
	endfor

	return gump;

endfunction

// ---------------------------------------------------------------- art board
// 2026-12-03: built on the gump art in gumpartLegacyMUL.uop. Positions inside the panels were
// measured off the art; if the panel art is redrawn, check ArcoArtPanelSpots.
const ARCO_ART_W := 1672;
const ARCO_ART_H := 941;
const ARCO_ART_BACKGROUND := 13106;
const ARCO_ART_PANEL_LEFT := 13104;		// 334x394 (redrawn 2026-12-04), keep column on the left
const ARCO_ART_PANEL_RIGHT := 13105;	// 334x394, keep column on the right
const ARCO_ART_BTN_PLAY := 13102;		// 41x14, fits the card's left slot
const ARCO_ART_BTN_DISCARD := 13103;	// 44x16, fits the card's middle slot
const ARCO_ART_TOWER_CAP := 13107;		// 170x140
const ARCO_ART_TOWER_MID := 13108;		// 170x75
const ARCO_ART_TOWER_FOOT := 13109;		// 170x216 (211 drawn), door and pointed foot
const ARCO_ART_WALL_TOP := 13113;		// 85x86, battlements
const ARCO_ART_WALL_MID := 13114;		// 77x68, sits 4 in from the edges
const ARCO_ART_WALL_FOOT := 13115;		// 85x92
const ARCO_ART_HUE_GREY := 946;			// tint for cards you can't afford and discarded cards

const ARCO_ART_PANEL_Y := 44;
const ARCO_ART_PANEL_LEFT_X := 16;
const ARCO_ART_PANEL_LEFT_W := 334;
const ARCO_ART_PANEL_RIGHT_X := 1322;	// ARCO_ART_W - 334 - 16
const ARCO_ART_PANEL_RIGHT_W := 334;

// 2026-12-03 (second pass): the keeps are stacked from whole pieces, never GFPicTiled - TazUO
// repeats a tiled picture by its trimmed width, which shifted the pieces and left a sliver beside
// them. Third pass (user's pick): the foot is always there and the top sits on it from the first
// step; middle pieces go in under the top as the keep grows. At 0 nothing is drawn (2026-12-04). With N middle pieces the goal splits
// into N+2 even steps: below the first step only the foot shows, then foot + top, then one more
// middle piece per step. Tower (N=3): top at 20%, middles at 40/60/80%. Wall (N=5): top at 1/7,
// middles every further 1/7. Walls have no goal of their own and use the tower goal too.
// A full tower (211+3x75+140 = 576) fills the ground line to the top of the board.
// 2026-12-04: ground raised from 596 to 576 so each keep's number fits under it, above the hand.
const ARCO_ART_GROUND_Y := 576;
const ARCO_ART_KEEP_NUMBER_Y := 578;

const ARCO_ART_TOWER_FOOT_H := 211;
const ARCO_ART_TOWER_MID_H := 75;
const ARCO_ART_TOWER_CAP_H := 140;
const ARCO_ART_TOWER_MIDS := 3;
const ARCO_ART_WALL_FOOT_H := 92;
const ARCO_ART_WALL_MID_H := 68;
const ARCO_ART_WALL_MID_X := 4;
const ARCO_ART_WALL_TOP_H := 86;
const ARCO_ART_WALL_MIDS := 5;
const ARCO_ART_LEFT_TOWER_X := 372;
const ARCO_ART_LEFT_WALL_X := 562;
const ARCO_ART_RIGHT_WALL_X := 1025;
const ARCO_ART_RIGHT_TOWER_X := 1130;

const ARCO_ART_CARD_W := 208;
const ARCO_ART_CARD_H := 337;
const ARCO_ART_CARD_GAP := 14;
const ARCO_ART_HAND_Y := 600;
const ARCO_ART_LAST_X := 732;			// ( ARCO_ART_W - ARCO_ART_CARD_W ) / 2
const ARCO_ART_LAST_Y := 66;
// The log sits in the middle, under the last card and between the two walls; long lines wrap.
const ARCO_ART_LOG_X := 655;
const ARCO_ART_LOG_W := 362;
const ARCO_ART_LOG_Y := 410;
const ARCO_ART_LOG_H := 182;
const ARCO_ART_LOG_LINES := 4;

// Which step a keep is on for value against the tower goal: 0 = foot only, 1 = foot + top,
// 2 to mids+1 = foot, that many minus one middle pieces, and the top.
function ArcoArtKeepStep( value, goal, mids )

	value := CInt( value );
	if( value <= 0 )
		return 0;
	endif
	if( goal < 1 )
		goal := 1;
	endif
	var step_no := CInt( ( value * ( mids + 2 ) ) / goal );
	if( step_no > mids + 1 )
		step_no := mids + 1;
	endif
	return step_no;

endfunction

// The foot on the ground line, the middle pieces stacked on it, and the top on whatever is highest.
function ArcoArtKeepPiece( byref gump, x, value, goal, foot_id, foot_h, mid_id, mid_x, mid_h, mids, top_id, top_h )

	// 2026-12-04: nothing at 0 (a wall knocked down left its foot standing).
	if( CInt( value ) <= 0 )
		return 0;
	endif
	var y := ARCO_ART_GROUND_Y - foot_h;
	GFGumpPic( gump, x, y, foot_id );
	var step_no := ArcoArtKeepStep( value, goal, mids );
	if( step_no < 1 )
		return 0;
	endif
	var k;
	for( k := 2; k <= step_no; k := k + 1 )
		y := y - mid_h;
		GFGumpPic( gump, x + mid_x, y, mid_id );
	endfor
	GFGumpPic( gump, x, y - top_h, top_id );
	return 1;

endfunction

function ArcoArtTower( byref gump, x, value, goal )

	ArcoArtKeepPiece( gump, x, value, goal, ARCO_ART_TOWER_FOOT, ARCO_ART_TOWER_FOOT_H,
		ARCO_ART_TOWER_MID, 0, ARCO_ART_TOWER_MID_H, ARCO_ART_TOWER_MIDS, ARCO_ART_TOWER_CAP, ARCO_ART_TOWER_CAP_H );

endfunction

function ArcoArtWall( byref gump, x, value, goal )

	ArcoArtKeepPiece( gump, x, value, goal, ARCO_ART_WALL_FOOT, ARCO_ART_WALL_FOOT_H,
		ARCO_ART_WALL_MID, ARCO_ART_WALL_MID_X, ARCO_ART_WALL_MID_H, ARCO_ART_WALL_MIDS, ARCO_ART_WALL_TOP, ARCO_ART_WALL_TOP_H );

endfunction

// Where each number goes on a panel: array{ stat, centre x, y }, relative to the panel's corner.
// 2026-12-04: re-measured for the redrawn 334x394 panels. Every number sits in the right-hand part
// of its box, in two straight columns (centre x 140 and 283): Keep and Wall beside their titles,
// Mines and Gems right of their pictures, Grove / Reagents / Barracks / Recruits under their labels.
// Left panel (13104): Keep, Mines, Gems in the left column; Wall, Grove, Reagents, Barracks,
// Recruits in the right one. The right panel (13105) swaps the columns; the rows are the same.
const ARCO_ART_NUM_COL_A := 140;
const ARCO_ART_NUM_COL_B := 283;

function ArcoArtPanelSpots( mirrored )

	var keep_x := ARCO_ART_NUM_COL_A;
	var wall_x := ARCO_ART_NUM_COL_B;
	if( mirrored )
		keep_x := ARCO_ART_NUM_COL_B;
		wall_x := ARCO_ART_NUM_COL_A;
	endif
	return array{
		array{ "tower", keep_x, 44 }, array{ "oreprod", keep_x, 252 }, array{ "ore", keep_x, 330 },
		array{ "wall", wall_x, 44 }, array{ "reagentprod", wall_x, 182 }, array{ "reagents", wall_x, 236 },
		array{ "recruitprod", wall_x, 288 }, array{ "recruits", wall_x, 339 } };

endfunction

// 2026-12-04: a keep's number centred under it, on a dark strip so it reads over the grass.
function ArcoArtKeepNumber( byref gump, x, width, value )

	GFAddAlphaRegion( gump, x + CInt( width / 2 ) - 24, ARCO_ART_KEEP_NUMBER_Y, 48, 20 );
	GFTextMid( gump, x, ARCO_ART_KEEP_NUMBER_Y, width, ARCO_HUE_TITLE, CStr( CInt( value ) ) );

endfunction

function ArcoArtPanel( byref gump, x, width, panel_id, mirrored, name, side )

	GFGumpPic( gump, x, ARCO_ART_PANEL_Y, panel_id );
	GFTextMid( gump, x, ARCO_ART_PANEL_Y - 6, width, ARCO_HUE_TITLE, name );
	var spots := ArcoArtPanelSpots( mirrored );
	foreach spot in spots
		GFTextMid( gump, x + spot[2] - 30, ARCO_ART_PANEL_Y + spot[3], 60, ARCO_HUE_TEXT, CStr( CInt( side[spot[1]] ) ) );
	endforeach

endfunction

// The card's art with its cost in the square bottom-right. A card with no Gump line in cards.cfg
// gets a plain box with its name and text instead.
function ArcoArtCard( byref gump, x, y, card, dim, cost_hue )

	var hue := 0;
	if( dim )
		hue := ARCO_ART_HUE_GREY;
	endif
	if( card.gump )
		GFGumpPic( gump, x, y, card.gump, hue );
	else
		GFResizePic( gump, x, y, 9350, ARCO_ART_CARD_W, ARCO_ART_CARD_H );
		GFHTMLArea( gump, x + 10, y + 12, ARCO_ART_CARD_W - 20, 40, "<CENTER><BASEFONT COLOR=" + ArcoResourceHtmlColor( card.resource, !dim ) + "><B>" + card.name + "</B></BASEFONT></CENTER>" );
		GFHTMLArea( gump, x + 10, y + 120, ARCO_ART_CARD_W - 20, 150, "<CENTER><BASEFONT COLOR=#2A2A2A>" + card.text + "</BASEFONT></CENTER>" );
	endif
	GFTextMid( gump, x + 150, y + 297, 36, cost_hue, CStr( card.cost ) );

endfunction

function ArcoArtBoardGump( view, left, right )

	var rules := view.rules;
	var gump := GFCreateGump( 0, 0, ARCO_ART_W, ARCO_ART_H );
	if( !view.closable )
		GFClosable( gump, 0 );
	endif
	GFGumpPic( gump, 0, 0, ARCO_ART_BACKGROUND );

	GFTextMid( gump, 0, 8, ARCO_ART_W, ARCO_HUE_TITLE, view.title );
	GFTextMid( gump, 0, 26, ARCO_ART_W, ARCO_HUE_TEXT, "Goal: tower " + CStr( rules.wintower ) + ", or " + CStr( rules.winresource ) + " of any resource" );
	if( view.resign )
		GFAddButton( gump, ARCO_ART_W - 60, 8, 4017, 4019, GF_CLOSE_BTN, ARCO_BTN_RESIGN );
		GFTextRight( gump, ARCO_ART_W - 66, 9, ARCO_HUE_TEXT, "Resign" );
	endif

	ArcoArtPanel( gump, ARCO_ART_PANEL_LEFT_X, ARCO_ART_PANEL_LEFT_W, ARCO_ART_PANEL_LEFT, 0, view.left_name, left );
	ArcoArtPanel( gump, ARCO_ART_PANEL_RIGHT_X, ARCO_ART_PANEL_RIGHT_W, ARCO_ART_PANEL_RIGHT, 1, view.right_name, right );

	// Keeps: each side's tower on the outside, its wall towards the middle. A full tower reaches
	// the top of the board, so each keep's number goes under it (2026-12-04), on the ground strip.
	ArcoArtTower( gump, ARCO_ART_LEFT_TOWER_X, left["tower"], rules.wintower );
	ArcoArtWall( gump, ARCO_ART_LEFT_WALL_X, left["wall"], rules.wintower );
	ArcoArtWall( gump, ARCO_ART_RIGHT_WALL_X, right["wall"], rules.wintower );
	ArcoArtTower( gump, ARCO_ART_RIGHT_TOWER_X, right["tower"], rules.wintower );
	ArcoArtKeepNumber( gump, ARCO_ART_LEFT_TOWER_X, 170, left["tower"] );
	ArcoArtKeepNumber( gump, ARCO_ART_LEFT_WALL_X, 85, left["wall"] );
	ArcoArtKeepNumber( gump, ARCO_ART_RIGHT_WALL_X, 85, right["wall"] );
	ArcoArtKeepNumber( gump, ARCO_ART_RIGHT_TOWER_X, 170, right["tower"] );

	// The last card played (or discarded, greyed) in the middle.
	if( view.last_card )
		var last := ArcoGetCard( view.last_card );
		if( last )
			GFTextMid( gump, 0, ARCO_ART_LAST_Y - 20, ARCO_ART_W, ARCO_HUE_TITLE, view.last_note );
			ArcoArtCard( gump, ARCO_ART_LAST_X, ARCO_ART_LAST_Y, last, view.last_discarded, ARCO_HUE_TEXT );
		endif
	endif

	// 2026-12-04: at the end of the game the log strip shows the result, with OK under it.
	if( view.result )
		GFAddAlphaRegion( gump, ARCO_ART_LOG_X, ARCO_ART_LOG_Y, ARCO_ART_LOG_W, ARCO_ART_LOG_H );
		ArcoDrawResult( gump, ARCO_ART_LOG_X + 6, ARCO_ART_LOG_Y + 10, ARCO_ART_LOG_W - 12, ARCO_ART_LOG_H - 52, view.result );
		GFAddButton( gump, ARCO_ART_LOG_X + CInt( ARCO_ART_LOG_W / 2 ) - 31, ARCO_ART_LOG_Y + ARCO_ART_LOG_H - 36, 247, 248, GF_CLOSE_BTN, ARCO_BTN_OK );
		return ArcoArtHand( gump, view, left );
	endif

	// The log on a see-through strip so it reads over the background; HTML so long lines wrap.
	var lines := ArcoBoardLines( view, ARCO_ART_LOG_LINES );
	GFAddAlphaRegion( gump, ARCO_ART_LOG_X, ARCO_ART_LOG_Y, ARCO_ART_LOG_W, ARCO_ART_LOG_H );
	var html := "<CENTER>";
	foreach line in lines
		var color := "#FFFFFF";
		if( line.hue == ARCO_HUE_TITLE )
			color := "#F0D890";
		endif
		html := html + "<BASEFONT COLOR=" + color + ">" + line.text + "</BASEFONT><BR>";
	endforeach
	html := html + "</CENTER>";
	GFHTMLArea( gump, ARCO_ART_LOG_X + 6, ARCO_ART_LOG_Y + 6, ARCO_ART_LOG_W - 12, ARCO_ART_LOG_H - 12, html );

	return ArcoArtHand( gump, view, left );

endfunction

// The viewer's hand along the bottom, with Play / Discard where allowed. Returns the gump.
function ArcoArtHand( byref gump, view, left )

	if( !view.show_hand )
		return gump;
	endif
	var hand := left["hand"];
	var count := hand.size();
	var x := CInt( ( ARCO_ART_W - count * ( ARCO_ART_CARD_W + ARCO_ART_CARD_GAP ) + ARCO_ART_CARD_GAP ) / 2 );
	var y := ARCO_ART_HAND_Y;
	var i;
	for( i := 1; i <= count; i := i + 1 )
		var card := ArcoGetCard( hand[i] );
		var acts := ArcoCardActions( view, left, card );
		var cost_hue := ARCO_HUE_TEXT;
		if( !acts.affordable )
			cost_hue := ARCO_HUE_BAD;
		endif
		ArcoArtCard( gump, x, y, card, !acts.affordable, cost_hue );
		if( acts.can_play )
			GFAddButton( gump, x + 24, y + 295, ARCO_ART_BTN_PLAY, ARCO_ART_BTN_PLAY, GF_CLOSE_BTN, ARCO_BTN_PLAY + i );
		endif
		if( acts.can_discard )
			GFAddButton( gump, x + 80, y + 294, ARCO_ART_BTN_DISCARD, ARCO_ART_BTN_DISCARD, GF_CLOSE_BTN, ARCO_BTN_DISCARD + i );
		endif
		x := x + ARCO_ART_CARD_W + ARCO_ART_CARD_GAP;
	endfor

	return gump;

endfunction

function ArcoConfirmResign( who )

	var gump := GFCreateGump( 300, 250, 300, 120 );
	GFResizePic( gump, 0, 0, 9270, 300, 120 );
	GFTextMid( gump, 0, 20, 300, ARCO_HUE_TITLE, "Resign this game?" );
	GFTextMid( gump, 0, 42, 300, ARCO_HUE_DIM, "It counts as a loss." );
	GFAddButton( gump, 40, 75, 4005, 4007, GF_CLOSE_BTN, ARCO_BTN_OK );
	GFTextLine( gump, 75, 76, ARCO_HUE_TEXT, "Resign" );
	GFAddButton( gump, 170, 75, 4017, 4019, GF_CLOSE_BTN, ARCO_BTN_CANCEL );
	GFTextLine( gump, 205, 76, ARCO_HUE_TEXT, "Keep playing" );

	var data := GFSendGump( who, gump );
	return ( data && data[0] == ARCO_BTN_OK );

endfunction

function ArcoResultGump( who, headline, reason, gold, rec )

	var gump := GFCreateGump( 200, 150, 400, 200 );
	GFResizePic( gump, 0, 0, 9270, 400, 200 );
	GFTextMid( gump, 0, 20, 400, ARCO_HUE_TITLE, headline );
	GFTextMid( gump, 0, 50, 400, ARCO_HUE_TEXT, reason );
	if( gold )
		GFTextMid( gump, 0, 76, 400, ARCO_HUE_GOOD, "You win " + ArcoCommas( gold ) + " gold." );
	endif
	GFTextMid( gump, 0, 106, 400, ARCO_HUE_DIM, "Your record: " + CStr( rec.wins ) + " wins, " + CStr( rec.losses ) + " losses, " + CStr( rec.ties ) + " draws" );
	GFAddButton( gump, 175, 145, 4005, 4007, GF_CLOSE_BTN, ARCO_BTN_OK );
	GFTextLine( gump, 210, 146, ARCO_HUE_TEXT, "OK" );
	GFSendGump( who, gump );

endfunction

// ---------------------------------------------------------------- stats (.arcomage)

// Page 1-2: your wins per NPC per difficulty; page 3: the shard leaderboard.
function ArcoStatsGump( who )

	var rec := ArcoGetRecord( who );
	var board := ArcoLeaderboard( 20 );
	var ids := ArcoAllRuleSetIds();
	var diffs := ArcoDifficulties();
	var per_page := 15;
	var pages := CInt( ( ids.size() + per_page - 1 ) / per_page );

	var gump := GFCreateGump( 60, 60, 560, 470 );
	GFResizePic( gump, 0, 0, 9270, 560, 470 );
	GFTextMid( gump, 0, 14, 560, ARCO_HUE_TITLE, "Arcomage" );
	GFTextMid( gump, 0, 34, 560, ARCO_HUE_TEXT, who.name + ": " + CStr( rec.wins ) + " wins, " + CStr( rec.losses ) + " losses, "
		+ CStr( rec.ties ) + " draws - " + CStr( rec.beaten ) + " of " + CStr( ids.size() ) + " players beaten" );

	var page, row, i, y;
	for( page := 1; page <= pages; page := page + 1 )
		GFPage( gump, page );
		GFTextLine( gump, 20, 62, ARCO_HUE_DIM, "Opponent" );
		var col_x := 300;
		foreach difficulty in diffs
			GFTextLine( gump, col_x, 62, ARCO_HUE_DIM, CStr( difficulty ) );
			col_x := col_x + 50;
		endforeach

		y := 84;
		for( row := 1; row <= per_page; row := row + 1 )
			i := ( page - 1 ) * per_page + row;
			if( i > ids.size() )
				break;
			endif
			var rules := ArcoGetRuleSet( ids[i] );
			GFTextLine( gump, 20, y, ARCO_HUE_TEXT, rules.npcname + " (" + rules.town + ")" );
			col_x := 300;
			foreach difficulty in diffs
				var wins := ArcoGridWins( rec, ids[i], difficulty );
				if( wins )
					GFTextLine( gump, col_x, y, ARCO_HUE_GOOD, CStr( wins ) );
				else
					GFTextLine( gump, col_x, y, ARCO_HUE_DIM, "-" );
				endif
				col_x := col_x + 50;
			endforeach
			y := y + 22;
		endfor

		if( page > 1 )
			GFAddButton( gump, 20, 425, 4014, 4016, GF_PAGE_BTN, page - 1 );
			GFTextLine( gump, 55, 426, ARCO_HUE_TEXT, "Back" );
		endif
		if( page < pages )
			GFAddButton( gump, 200, 425, 4005, 4007, GF_PAGE_BTN, page + 1 );
			GFTextLine( gump, 235, 426, ARCO_HUE_TEXT, "More" );
		endif
		GFAddButton( gump, 400, 425, 4011, 4013, GF_PAGE_BTN, pages + 1 );
		GFTextLine( gump, 435, 426, ARCO_HUE_TEXT, "Leaderboard" );
	endfor

	GFPage( gump, pages + 1 );
	GFTextLine( gump, 20, 62, ARCO_HUE_DIM, "#" );
	GFTextLine( gump, 50, 62, ARCO_HUE_DIM, "Player" );
	GFTextLine( gump, 290, 62, ARCO_HUE_DIM, "Wins" );
	GFTextLine( gump, 360, 62, ARCO_HUE_DIM, "Losses" );
	GFTextLine( gump, 440, 62, ARCO_HUE_DIM, "Beaten" );
	y := 84;
	if( !board.size() )
		GFTextLine( gump, 50, y, ARCO_HUE_DIM, "Nobody has won a game yet." );
	endif
	for( i := 1; i <= board.size(); i := i + 1 )
		var hue := ARCO_HUE_TEXT;
		if( board[i].name == who.name )
			hue := ARCO_HUE_TITLE;
		endif
		GFTextLine( gump, 20, y, hue, CStr( i ) );
		GFTextLine( gump, 50, y, hue, CStr( board[i].name ) );
		GFTextLine( gump, 290, y, hue, CStr( board[i].wins ) );
		GFTextLine( gump, 360, y, hue, CStr( board[i].losses ) );
		GFTextLine( gump, 440, y, hue, CStr( board[i].beaten ) );
		y := y + 16;
	endfor
	GFAddButton( gump, 20, 425, 4014, 4016, GF_PAGE_BTN, 1 );
	GFTextLine( gump, 55, 426, ARCO_HUE_TEXT, "My record" );

	GFSendGump( who, gump );

endfunction
