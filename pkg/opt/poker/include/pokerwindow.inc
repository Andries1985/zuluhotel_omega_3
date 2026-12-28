// pokerwindow.inc -- the windows of the poker tables (2026-12-28). Windows with a typing field have no button number 1: closing them
// with a right click can answer 1.
//
// The table window is made from a "view" (table.src, Table_ViewFor): what one person may know. Cards nobody showed them are 0 in it.
use uo;
use os;
use basic;
use math;

include ":mdgumps:gumps";
include ":poker:include/cards";
include ":poker:include/pokermoney";

const PKW_W := 900;
const PKW_H := 612;

const PKW_FELT   := 0x5B4;		// green cloth in a wooden frame
const PKW_PANEL  := 9270;		// a seat
const PKW_TURN   := 40000;		// the seat whose turn it is
const PKW_WINNER := 39925;		// the seat that won
const PKW_CLOTH  := 0x5B8;		// a piece of the same green cloth
const PKW_SQUARE := 0x13B;		// a light square of 40 by 40, the one that gets coloured

// The cards are cut out of plain spots in bigger pictures. The client leaves a cut out picture uncoloured, so each colour has its own;
// 64 by 86 is the most that fits.
const PKW_WHITE := 1;
const PKW_DARK  := 2;
const PKW_BACK  := 3;	// red velvet

// colours for the light square; the client counts them one lower than items do
const PKW_C_GOLD  := 4743;
const PKW_C_FOLD  := 4941;
const PKW_C_STAY  := 5869;
const PKW_C_RAISE := 496;

const PKW_HUE_TEXT := 1152;
const PKW_HUE_NOTE := 2101;
const PKW_HUE_GOLD := 53;

const PKW_BTN_FOLD   := 11;
const PKW_BTN_STAY   := 12;	// check or call
const PKW_BTN_RAISE  := 13;
const PKW_BTN_ALLIN  := 14;
const PKW_BTN_STAND  := 15;
const PKW_BTN_SITOUT := 16;
const PKW_BTN_CHIPS  := 17;
const PKW_BTN_RANKS  := 18;
const PKW_BTN_WATCH  := 19;
const PKW_BTN_JOIN   := 20;
const PKW_BTN_OK     := 21;
const PKW_BTN_POT    := 22;
const PKW_BTN_HALF   := 23;
const PKW_FIELD      := 100;

// ---------------------------------------------------------------------------------------------------- small pieces

function Poker_Cut( byref pk_gump, pk_x, pk_y, pk_width, pk_height, pk_kind )

	case( pk_kind )
		PKW_WHITE:	GFPicInPic( pk_gump, pk_x, pk_y, 0x114, 16, 180, pk_width, pk_height );
		PKW_DARK:	GFPicInPic( pk_gump, pk_x, pk_y, 0x15DC, 0, 288, pk_width, pk_height );
		PKW_BACK:	GFPicInPic( pk_gump, pk_x, pk_y, 0x9CCA, 464, 256, pk_width, pk_height );
	endcase

endfunction

// A coloured field, put together from squares; at least 40 by 40.
function Poker_Fill( byref pk_gump, pk_x, pk_y, pk_width, pk_height, pk_colour )

	var pk_across := 0;
	while( pk_across < pk_width )
		var pk_down := 0;
		while( pk_down < pk_height )
			GFGumpPic( pk_gump, pk_x + Min( pk_across, pk_width - 40 ), pk_y + Min( pk_down, pk_height - 40 ), PKW_SQUARE, pk_colour );
			pk_down := pk_down + 40;
		endwhile
		pk_across := pk_across + 40;
	endwhile

endfunction

// CENTER has to be the innermost tag: <B> sets the text back to the left.
function Poker_Middle( byref pk_gump, pk_x, pk_y, pk_width, pk_height, pk_colour, pk_words, pk_big := 0 )

	if( pk_big )
		GFHTMLArea( pk_gump, pk_x, pk_y, pk_width, pk_height, "<BASEFONT COLOR=" + pk_colour + "><BIG><B><CENTER>" + pk_words + "</CENTER></B></BIG></BASEFONT>" );
	else
		GFHTMLArea( pk_gump, pk_x, pk_y, pk_width, pk_height, "<BASEFONT COLOR=" + pk_colour + "><CENTER>" + pk_words + "</CENTER></BASEFONT>" );
	endif

endfunction

function Poker_Button( byref pk_gump, pk_x, pk_y, pk_value, pk_label )

	GFAddButton( pk_gump, pk_x, pk_y, 4005, 4007, GF_CLOSE_BTN, pk_value );
	GFTextLine( pk_gump, pk_x + 36, pk_y + 2, PKW_HUE_TEXT, pk_label );

endfunction

// A coloured one for the four things to do in a turn.
function Poker_BigButton( byref pk_gump, pk_x, pk_y, pk_width, pk_value, pk_colour, pk_label )

	Poker_Fill( pk_gump, pk_x, pk_y, pk_width, 40, pk_colour );
	GFAddButton( pk_gump, pk_x + 6, pk_y + 9, 4005, 4007, GF_CLOSE_BTN, pk_value );
	GFTextLine( pk_gump, pk_x + 42, pk_y + 11, PKW_HUE_TEXT, pk_label );

endfunction

// One card. 0 = its back. pk_gold: it is one of the five that won.
function Poker_DrawCard( byref pk_gump, pk_x, pk_y, pk_width, pk_height, pk_card, pk_gold := 0 )

	if( pk_gold )
		Poker_Fill( pk_gump, pk_x - 4, pk_y - 4, pk_width + 8, pk_height + 8, PKW_C_GOLD );
	endif
	Poker_Cut( pk_gump, pk_x, pk_y, pk_width, pk_height, PKW_DARK );
	Poker_Cut( pk_gump, pk_x + 1, pk_y + 1, pk_width - 2, pk_height - 2, PKW_WHITE );
	if( !pk_card )
		Poker_Cut( pk_gump, pk_x + 3, pk_y + 3, pk_width - 6, pk_height - 6, PKW_BACK );
		return 1;
	endif
	var pk_suit := Poker_Suit( pk_card );
	var pk_colour := "#101010";
	if( pk_suit == PK_HEARTS or pk_suit == PK_DIAMONDS )
		pk_colour := "#C00010";
	endif
	var pk_top := pk_y + CInt( pk_height / 2 ) - 21;
	// SIZE=BIG is a plain font; the one of <BIG> has a J that looks like a 3
	GFHTMLArea( pk_gump, pk_x, pk_top, pk_width, 22, "<BASEFONT SIZE=BIG COLOR=" + pk_colour + "><B><CENTER>" + Poker_RankLetter( Poker_Rank( pk_card ) ) + "</CENTER></B></BASEFONT>" );
	Poker_Middle( pk_gump, pk_x, pk_top + 19, pk_width, 22, pk_colour, Poker_SuitSign( pk_suit ), 1 );
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------------- the table

function Poker_DrawSeat( byref pk_gump, pk_x, pk_y, pk_no, pk_seat, pk_view )

	var pk_frame := PKW_PANEL;
	if( pk_seat.won and pk_view.phase == "show" )
		pk_frame := PKW_WINNER;
	elseif( pk_view.turn == pk_no )
		pk_frame := PKW_TURN;
	endif
	GFResizePic( pk_gump, pk_x, pk_y, pk_frame, 164, 118 );
	if( !pk_seat.name )
		Poker_Middle( pk_gump, pk_x, pk_y + 48, 164, 20, "#9A9A9A", "Free seat" );
		return 1;
	endif

	GFTextCrop( pk_gump, pk_x + 14, pk_y + 11, 108, 20, ( pk_view.me == pk_no ) ? PKW_HUE_GOLD : PKW_HUE_TEXT, pk_seat.name );
	if( pk_seat.mark != "" )
		Poker_Cut( pk_gump, pk_x + 124, pk_y + 12, 26, 18, PKW_WHITE );
		Poker_Middle( pk_gump, pk_x + 124, pk_y + 12, 26, 18, "#101010", pk_seat.mark );
	endif
	GFTextLine( pk_gump, pk_x + 14, pk_y + 30, PKW_HUE_GOLD, Poker_Commas( pk_seat.chips ) );

	var pk_i, pk_cards := pk_seat.cards;
	for( pk_i := 1; pk_i <= pk_cards.size(); pk_i := pk_i + 1 )
		var pk_golden := 0;
		if( pk_seat.won and pk_cards[pk_i] )
			if( pk_cards[pk_i] in pk_seat.best )
				pk_golden := 1;
			endif
		endif
		Poker_DrawCard( pk_gump, pk_x + 14 + ( pk_i - 1 ) * 36, pk_y + 54, 32, 46, pk_cards[pk_i], pk_golden );
	endfor

	var pk_text_x := pk_cards.size() ? ( pk_x + 90 ) : ( pk_x + 14 );
	var pk_text_width := pk_x + 154 - pk_text_x;
	if( pk_seat.won and pk_view.phase == "show" )
		GFHTMLArea( pk_gump, pk_text_x, pk_y + 52, pk_text_width, 54, "<BASEFONT COLOR=#FFD75E>Wins " + Poker_Commas( pk_seat.won ) + "</BASEFONT>" );
	else
		GFHTMLArea( pk_gump, pk_text_x, pk_y + 52, pk_text_width, 54, "<BASEFONT COLOR=" + ( pk_view.turn == pk_no ? "#FFD75E" : "#E8E8E8" ) + ">" + pk_seat.last + "</BASEFONT>" );
	endif
	return 1;

endfunction

function Poker_TableWindow( pk_view )

	var pk_gump := GFCreateGump( 40, 30 );
	if( pk_view.me )
		GFClosable( pk_gump, 0 );
	endif
	GFPage( pk_gump, 0 );
	GFResizePic( pk_gump, 0, 0, PKW_FELT, PKW_W, PKW_H );
	GFTextLine( pk_gump, 26, 14, PKW_HUE_GOLD, "Texas hold'em" );
	GFTextLine( pk_gump, 140, 14, PKW_HUE_TEXT, pk_view.title );

	// seats 1 to 5 along the top, 6 to 10 back along the bottom: round the table with the clock
	var pk_i, pk_seats := pk_view.seats;
	for( pk_i := 1; pk_i <= 5; pk_i := pk_i + 1 )
		Poker_DrawSeat( pk_gump, 24 + ( pk_i - 1 ) * 172, 38, pk_i, pk_seats[pk_i], pk_view );
		Poker_DrawSeat( pk_gump, 24 + ( pk_i - 1 ) * 172, 350, 11 - pk_i, pk_seats[11 - pk_i], pk_view );
	endfor

	// the cards of the table
	var pk_board := pk_view.board;
	for( pk_i := 1; pk_i <= 5; pk_i := pk_i + 1 )
		var pk_card_x := 281 + ( pk_i - 1 ) * 69;
		if( pk_i <= pk_board.size() )
			Poker_DrawCard( pk_gump, pk_card_x, 170, 62, 84, pk_board[pk_i], pk_board[pk_i] in pk_view.best );
		else
			Poker_Cut( pk_gump, pk_card_x, 170, 62, 84, PKW_DARK );
			GFPicTiled( pk_gump, pk_card_x + 1, 171, 60, 82, PKW_CLOTH );
		endif
	endfor
	if( pk_view.pot )
		Poker_Middle( pk_gump, 24, 200, 250, 24, "#FFD75E", "Pot: " + Poker_Commas( pk_view.pot ) );
	endif
	Poker_Middle( pk_gump, 630, 194, 246, 60, "#E8E8E8", pk_view.side );
	var pk_words := "", pk_lines := pk_view.lines;
	foreach pk_line in pk_lines
		pk_words := pk_words + ( pk_words != "" ? "<BR>" : "" ) + pk_line;
	endforeach
	Poker_Middle( pk_gump, 24, 264, 852, 80, pk_view.phase == "show" ? "#FFD75E" : "#FFFFFF", pk_words );

	if( pk_view.me )
		Poker_OwnBar( pk_gump, pk_view );
	else
		GFTextLine( pk_gump, 30, 490, PKW_HUE_TEXT, "You are watching. You see the cards of the players when the hand is over." );
		Poker_Button( pk_gump, 30, 560, PKW_BTN_STAND, "Stop watching" );
		Poker_Button( pk_gump, 200, 560, PKW_BTN_JOIN, "Take a seat" );
		Poker_Button( pk_gump, 370, 560, PKW_BTN_RANKS, "Which hand wins" );
	endif
	return pk_gump;

endfunction

// The own cards and what can be done.
function Poker_OwnBar( byref pk_gump, pk_view )

	var pk_i, pk_cards := pk_view.my_cards;
	for( pk_i := 1; pk_i <= pk_cards.size(); pk_i := pk_i + 1 )
		Poker_DrawCard( pk_gump, 34 + ( pk_i - 1 ) * 69, 482, 62, 84, pk_cards[pk_i], pk_view.my_won and ( pk_cards[pk_i] in pk_view.my_best ) );
	endfor
	var pk_x := 190;
	GFTextLine( pk_gump, pk_x, 478, PKW_HUE_TEXT, pk_view.my_text );
	GFTextLine( pk_gump, pk_x + 300, 478, pk_view.can ? PKW_HUE_GOLD : PKW_HUE_NOTE, pk_view.my_turn_text );

	if( pk_view.can )
		var pk_can := pk_view.can;
		Poker_BigButton( pk_gump, pk_x, 500, 100, PKW_BTN_FOLD, PKW_C_FOLD, "Fold" );
		Poker_BigButton( pk_gump, pk_x + 110, 500, 150, PKW_BTN_STAY, PKW_C_STAY, pk_can.cost ? ( "Call " + Poker_Commas( pk_can.cost ) ) : "Check" );
		if( pk_can.can_raise )
			Poker_BigButton( pk_gump, pk_x + 270, 500, 120, PKW_BTN_RAISE, PKW_C_RAISE, pk_view.bet ? "Raise to" : "Bet" );
			GFResizePic( pk_gump, pk_x + 396, 509, 3000, 100, 26 );
			GFTextEntry( pk_gump, pk_x + 404, 512, 86, 20, 0, CStr( pk_can.low ), PKW_FIELD, 9 );
			Poker_BigButton( pk_gump, pk_x + 506, 500, 180, PKW_BTN_ALLIN, PKW_C_RAISE, "All in: " + Poker_Commas( pk_can.high ) );
			GFTextLine( pk_gump, pk_x + 270, 545, PKW_HUE_NOTE, "From " + Poker_Commas( pk_can.low ) + " to " + Poker_Commas( pk_can.high ) );
		endif
	endif

	Poker_Button( pk_gump, pk_x, 568, PKW_BTN_STAND, "Stand up" );
	Poker_Button( pk_gump, pk_x + 130, 568, PKW_BTN_SITOUT, pk_view.outside ? "I'm back" : "Sit out" );
	Poker_Button( pk_gump, pk_x + 260, 568, PKW_BTN_CHIPS, "Bring more gold" );
	Poker_Button( pk_gump, pk_x + 440, 568, PKW_BTN_RANKS, "Which hand wins" );
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------------- the other windows

// Joining: struct{ join, watch, amount }, or 0. pk_free: free seats. pk_seat_no: the chair that was clicked, 0 = any.
function Poker_AskJoin( who, pk_kind, pk_free, pk_seat_no, pk_players, pk_note )

	while( who )
		var pk_gump := GFCreateGump( 200, 140 );
		GFPage( pk_gump, 0 );
		GFResizePic( pk_gump, 0, 0, PKW_FELT, 440, 326 );
		Poker_Middle( pk_gump, 20, 22, 400, 24, "#FFD75E", "Texas hold'em: " + pk_kind.name, 1 );
		var pk_text := "Blinds " + Poker_Commas( pk_kind.small ) + " and " + Poker_Commas( pk_kind.big ) + ", no limit. The house keeps "
			+ Poker_Setting( "HousePercent", 5 ) + "% of every pot.<BR>At the table: " + pk_players + ". Free seats: " + pk_free + ".<BR><BR>Bring "
			+ Poker_Commas( pk_kind.least ) + " to " + Poker_Commas( pk_kind.most ) + " gold. It is taken from your backpack: coins, cheques, platinum. "
			+ "When you stand up, your chips go into your bank box as gold.";
		GFHTMLArea( pk_gump, 28, 54, 384, 126, "<BASEFONT COLOR=#FFFFFF>" + pk_text + "</BASEFONT>" );
		if( pk_note != "" )
			GFHTMLArea( pk_gump, 28, 178, 384, 40, "<BASEFONT COLOR=#FF9A8A>" + pk_note + "</BASEFONT>" );
		endif
		if( pk_free )
			GFTextLine( pk_gump, 28, 222, PKW_HUE_TEXT, "Gold to bring:" );
			GFResizePic( pk_gump, 130, 219, 3000, 120, 26 );
			GFTextEntry( pk_gump, 138, 222, 106, 20, 0, CStr( pk_kind.least ), PKW_FIELD, 9 );
			Poker_Button( pk_gump, 262, 220, PKW_BTN_JOIN, pk_seat_no ? "Take this chair" : "Take a seat" );
		endif
		Poker_Button( pk_gump, 28, 272, PKW_BTN_WATCH, "Watch" );
		Poker_Button( pk_gump, 140, 272, PKW_BTN_RANKS, "Which hand wins" );
		Poker_Button( pk_gump, 320, 272, PKW_BTN_OK, "Close" );
		var pk_answer := GFSendGump( who, pk_gump );
		case( CInt( pk_answer[0] ) )
			PKW_BTN_JOIN:	return struct{ join := 1, watch := 0, amount := Poker_Typed( pk_answer ) };
			PKW_BTN_WATCH:	return struct{ join := 0, watch := 1, amount := 0 };
			PKW_BTN_RANKS:	Poker_ShowRanks( who );
			default:		return 0;
		endcase
	endwhile
	return 0;

endfunction

// The number in the typing field, commas and dots allowed; 0 for anything else. The engine puts the number of the field in front: "100: 400".
function Poker_Typed( byref pk_answer )

	var pk_field := pk_answer[PKW_FIELD];
	if( TypeOf( pk_field ) != "String" )
		return 0;
	endif
	var pk_front := Len( CStr( PKW_FIELD ) + ": " );
	var pk_digits := "", pk_i;
	for( pk_i := pk_front + 1; pk_i <= Len( pk_field ); pk_i := pk_i + 1 )
		var pk_letter := SubStr( pk_field, pk_i, 1 );
		if( pk_letter in array{ "0", "1", "2", "3", "4", "5", "6", "7", "8", "9" } )
			pk_digits := pk_digits + pk_letter;
		elseif( !( pk_letter in array{ ",", ".", " " } ) )
			return 0;
		endif
	endfor
	if( Len( pk_digits ) > 9 )
		return 0;
	endif
	return CInt( pk_digits );

endfunction

function Poker_AskMore( who, pk_least, pk_most )

	var pk_gump := GFCreateGump( 240, 180 );
	GFPage( pk_gump, 0 );
	GFResizePic( pk_gump, 0, 0, PKW_FELT, 360, 190 );
	Poker_Middle( pk_gump, 20, 20, 320, 24, "#FFD75E", "Bring more gold", 1 );
	GFHTMLArea( pk_gump, 28, 50, 304, 50, "<BASEFONT COLOR=#FFFFFF>You can bring " + Poker_Commas( pk_least ) + " to " + Poker_Commas( pk_most ) + " more. In the middle of a hand it comes when the hand is over.</BASEFONT>" );
	GFResizePic( pk_gump, 28, 106, 3000, 120, 26 );
	GFTextEntry( pk_gump, 36, 109, 106, 20, 0, CStr( pk_most ), PKW_FIELD, 9 );
	Poker_Button( pk_gump, 28, 146, PKW_BTN_OK, "Bring it" );
	Poker_Button( pk_gump, 180, 146, PKW_BTN_STAND, "Close" );
	var pk_answer := GFSendGump( who, pk_gump );
	if( CInt( pk_answer[0] ) != PKW_BTN_OK )
		return 0;
	endif
	return Poker_Typed( pk_answer );

endfunction

// Standing up in the middle of a hand: 1 = yes.
function Poker_AskStand( who )

	var pk_gump := GFCreateGump( 260, 200 );
	GFPage( pk_gump, 0 );
	GFResizePic( pk_gump, 0, 0, PKW_FELT, 340, 150 );
	Poker_Middle( pk_gump, 20, 24, 300, 60, "#FFFFFF", "You are still in this hand. If you stand up now, you fold and lose what you have bet." );
	Poker_Button( pk_gump, 40, 100, PKW_BTN_OK, "Stand up" );
	Poker_Button( pk_gump, 190, 100, PKW_BTN_STAND, "Stay" );
	var pk_answer := GFSendGump( who, pk_gump );
	return CInt( pk_answer[0] ) == PKW_BTN_OK;

endfunction

function Poker_ShowRanks( who )

	var pk_rows := array{
		struct{ title := "Straight flush", text := "five in a row of one suit; up to the ace it is a royal flush", cards := array{ 8, 7, 6, 5, 4 } },
		struct{ title := "Four of a kind", text := "the same card in all suits", cards := array{ 11, 24, 37, 50, 6 } },
		struct{ title := "Full house", text := "three of one kind and two of another", cards := array{ 12, 25, 51, 14, 27 } },
		struct{ title := "Flush", text := "five of one suit", cards := array{ 26, 23, 20, 17, 15 } },
		struct{ title := "Straight", text := "five in a row; the ace is high or low", cards := array{ 10, 22, 34, 46, 6 } },
		struct{ title := "Three of a kind", text := "", cards := array{ 6, 19, 45, 12, 28 } },
		struct{ title := "Two pairs", text := "", cards := array{ 12, 38, 14, 40, 9 } },
		struct{ title := "Pair", text := "", cards := array{ 13, 26, 35, 6, 41 } },
		struct{ title := "High card", text := "the highest card decides", cards := array{ 13, 24, 34, 44, 2 } } };
	var pk_gump := GFCreateGump( 120, 40 );
	GFPage( pk_gump, 0 );
	GFResizePic( pk_gump, 0, 0, PKW_FELT, 620, 596 );
	Poker_Middle( pk_gump, 20, 18, 580, 24, "#FFD75E", "Which hand wins, the best first", 1 );
	foreach pk_row in pk_rows
		var pk_y := 46 + ( _pk_row_iter - 1 ) * 53, pk_cards := pk_row.cards;
		foreach pk_card in pk_cards
			Poker_DrawCard( pk_gump, 30 + ( _pk_card_iter - 1 ) * 36, pk_y, 32, 46, pk_card );
		endforeach
		GFTextLine( pk_gump, 226, pk_y + 4, PKW_HUE_GOLD, pk_row.title );
		GFTextLine( pk_gump, 226, pk_y + 22, PKW_HUE_TEXT, pk_row.text );
	endforeach
	GFHTMLArea( pk_gump, 30, 526, 420, 50, "<BASEFONT COLOR=#FFFFFF>You make the best five out of your two cards and the five on the table. Same hand: the higher cards decide, then the pot is shared.</BASEFONT>" );
	Poker_Button( pk_gump, 500, 540, PKW_BTN_OK, "Close" );
	GFSendGump( who, pk_gump );
	return 1;

endfunction
