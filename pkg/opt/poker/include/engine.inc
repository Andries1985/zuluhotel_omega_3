// engine.inc -- the rules of one hand of Texas hold'em, no limit (2026-12-28). No windows, no items and no gold in here: the table is
// a struct, every function changes it and says what comes next. table.src runs it.
//
// The table: seats (array of ten, see Poker_FreeSeat), button, turn, street (0 = no hand, 1 before the first cards on the table, 2-4 after
//   three, four and five of them), board, deck, bet (the highest bet of this round), min_raise, small, big, percent, hand_no, blinds
//   (struct{ small, big } = the seats that paid them), results (the pots of the finished hand), best (the five cards that won), raked.
// A seat: serial 0 = free. chips = in front of the player, bet = put in during this round, paid = during this hand.
use basic;

include ":poker:include/cards";

const PK_SEATS := 10;

// What Poker_Next answers.
const PK_NEXT_TURN := "turn";		// somebody has to decide
const PK_NEXT_RUN  := "run";		// nobody can bet any more: show another card after a pause, then call Poker_Next again
const PK_NEXT_OVER := "over";		// the hand is over, results is filled

function Poker_FreeSeat()

	return struct{ serial := 0, name := "", acct := "", chips := 0, bet := 0, paid := 0, cards := array{}, folded := 0, allin := 0, acted := 0,
		last := "", won := 0, back := 0, shown := 0, judged := 0, best := array{}, outside := 0, out_since := 0, gone_since := 0, missed := 0, leaving := 0,
		settled := 0, pid := 0, wish := 0, joined := 0 };

endfunction

function Poker_NewTable( pk_small, pk_big, pk_percent )

	var pk_seats := array{}, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk_seats.append( Poker_FreeSeat() );
	endfor
	return struct{ seats := pk_seats, button := 0, turn := 0, street := 0, board := array{}, deck := array{}, bet := 0, min_raise := pk_big,
		small := pk_small, big := pk_big, percent := pk_percent, hand_no := 0, blinds := struct{ small := 0, big := 0 }, results := array{},
		best := array{}, raked := 0, shown := 0, started_with := 0 };

endfunction

// ---------------------------------------------------------------------------------------------------- who is who

// Can this seat get cards?
function Poker_IsReady( byref pk, pk_no )

	var pk_seat := pk.seats[pk_no];
	return pk_seat.serial and pk_seat.chips > 0 and !pk_seat.outside and !pk_seat.gone_since and !pk_seat.leaving and !pk_seat.settled;

endfunction

// Has cards and has not folded.
function Poker_IsIn( byref pk, pk_no )

	var pk_seat := pk.seats[pk_no];
	return pk_seat.cards.size() > 0 and !pk_seat.folded;

endfunction

function Poker_CanBet( byref pk, pk_no )

	return Poker_IsIn( pk, pk_no ) and !pk.seats[pk_no].allin;

endfunction

function Poker_ReadyCount( byref pk )

	var pk_count := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( Poker_IsReady( pk, pk_i ) )
			pk_count := pk_count + 1;
		endif
	endfor
	return pk_count;

endfunction

function Poker_InCount( byref pk )

	var pk_count := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( Poker_IsIn( pk, pk_i ) )
			pk_count := pk_count + 1;
		endif
	endfor
	return pk_count;

endfunction

function Poker_BetterCount( byref pk )

	var pk_count := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( Poker_CanBet( pk, pk_i ) )
			pk_count := pk_count + 1;
		endif
	endfor
	return pk_count;

endfunction

// The first seat after pk_from, going round the table, that is ready ("ready") or can bet ("bets"); 0 when there is none.
function Poker_SeatAfter( byref pk, pk_from, pk_test )

	var pk_i, pk_no := pk_from;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk_no := pk_no % PK_SEATS + 1;
		if( pk_test == "ready" )
			if( Poker_IsReady( pk, pk_no ) )
				return pk_no;
			endif
		elseif( Poker_CanBet( pk, pk_no ) )
			return pk_no;
		endif
	endfor
	return 0;

endfunction

// Everything that was paid in this hand so far.
function Poker_PotSize( byref pk )

	var pk_sum := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk_sum := pk_sum + pk.seats[pk_i].paid;
	endfor
	return pk_sum;

endfunction

// The chips in front of everybody who got cards in this hand.
function Poker_HandChips( byref pk )

	var pk_sum := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( pk.seats[pk_i].cards.size() )
			pk_sum := pk_sum + pk.seats[pk_i].chips;
		endif
	endfor
	return pk_sum;

endfunction

// ---------------------------------------------------------------------------------------------------- a new hand

// Moves chips from the player into the pot; what they don't have is not asked for. Returns how much it was.
function Poker_Put( byref pk, pk_no, pk_amount )

	if( pk_amount > pk.seats[pk_no].chips )
		pk_amount := pk.seats[pk_no].chips;
	endif
	pk.seats[pk_no].chips := pk.seats[pk_no].chips - pk_amount;
	pk.seats[pk_no].bet := pk.seats[pk_no].bet + pk_amount;
	pk.seats[pk_no].paid := pk.seats[pk_no].paid + pk_amount;
	if( !pk.seats[pk_no].chips )
		pk.seats[pk_no].allin := 1;
	endif
	return pk_amount;

endfunction

function Poker_ClearHand( byref pk )

	var pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk.seats[pk_i].bet := 0;
		pk.seats[pk_i].paid := 0;
		pk.seats[pk_i].cards := array{};
		pk.seats[pk_i].folded := 0;
		pk.seats[pk_i].allin := 0;
		pk.seats[pk_i].acted := 0;
		pk.seats[pk_i].last := "";
		pk.seats[pk_i].won := 0;
		pk.seats[pk_i].back := 0;
		pk.seats[pk_i].shown := 0;
		pk.seats[pk_i].judged := 0;
		pk.seats[pk_i].best := array{};
	endfor
	pk.street := 0;
	pk.turn := 0;
	pk.board := array{};
	pk.deck := array{};
	pk.bet := 0;
	pk.min_raise := pk.big;
	pk.blinds := struct{ small := 0, big := 0 };
	pk.results := array{};
	pk.best := array{};
	pk.raked := 0;
	pk.shown := 0;
	return 1;

endfunction

// Cards for everybody who is ready, and the blinds. pk_deck: a fixed deck for the tests, taken from the front; 0 = a shuffled one.
// Returns 0 with fewer than two players, else what Poker_Next says.
function Poker_StartHand( byref pk, pk_deck := 0 )

	Poker_ClearHand( pk );
	var pk_players := Poker_ReadyCount( pk );
	if( pk_players < 2 )
		return 0;
	endif
	pk.hand_no := pk.hand_no + 1;
	pk.deck := pk_deck ? pk_deck : Poker_NewDeck();
	pk.street := 1;
	pk.button := Poker_SeatAfter( pk, pk.button, "ready" );

	// with two players the one with the button pays the small blind
	var pk_small := pk.button;
	if( pk_players > 2 )
		pk_small := Poker_SeatAfter( pk, pk.button, "ready" );
	endif
	var pk_large := Poker_SeatAfter( pk, pk_small, "ready" );

	var pk_round, pk_i;
	for( pk_round := 1; pk_round <= 2; pk_round := pk_round + 1 )
		var pk_no := pk.button;
		for( pk_i := 1; pk_i <= pk_players; pk_i := pk_i + 1 )
			pk_no := Poker_SeatAfter( pk, pk_no, "ready" );
			pk.seats[pk_no].cards.append( Poker_Draw( pk ) );
		endfor
	endfor

	pk.started_with := Poker_HandChips( pk );
	pk.blinds := struct{ small := pk_small, big := pk_large };
	Poker_Put( pk, pk_small, pk.small );
	pk.seats[pk_small].last := "Small blind";
	Poker_Put( pk, pk_large, pk.big );
	pk.seats[pk_large].last := "Big blind";
	pk.bet := pk.big;
	pk.turn := pk_large;
	return Poker_Next( pk );

endfunction

function Poker_Draw( byref pk )

	var pk_card := pk.deck[1];
	pk.deck.erase( 1 );
	return pk_card;

endfunction

// ---------------------------------------------------------------------------------------------------- betting

// What the seat may do now: struct{ cost (what it costs to stay in, 0 = check), can_raise, low, high (raise to) }.
function Poker_Choices( byref pk, pk_no )

	var pk_seat := pk.seats[pk_no];
	var pk_cost := pk.bet - pk_seat.bet;
	if( pk_cost < 0 )
		pk_cost := 0;
	elseif( pk_cost > pk_seat.chips )
		pk_cost := pk_seat.chips;
	endif
	var pk_high := pk_seat.bet + pk_seat.chips;
	var pk_low := pk.bet + pk.min_raise;
	if( pk_low > pk_high )
		pk_low := pk_high;
	endif
	// no raise: not enough chips, already had a turn and nobody made a full raise since, or nobody left who could answer
	var pk_may := 1;
	if( pk_high <= pk.bet or pk_seat.acted or Poker_BetterCount( pk ) < 2 )
		pk_may := 0;
	endif
	return struct{ cost := pk_cost, can_raise := pk_may, low := pk_low, high := pk_high };

endfunction

// pk_what: "fold", "check", "call", "raise" (to pk_amount), "allin". Returns "" when it is done, else the reason why not.
function Poker_Act( byref pk, pk_no, pk_what, pk_amount := 0 )

	if( !pk.street or pk.turn != pk_no )
		return "It is not your turn.";
	endif
	var pk_can := Poker_Choices( pk, pk_no );
	if( pk_what == "allin" )
		if( pk_can.can_raise )
			pk_what := "raise";
			pk_amount := pk_can.high;
		elseif( pk_can.cost and pk_can.cost == pk.seats[pk_no].chips )
			pk_what := "call";
		else
			return "You can't raise now.";
		endif
	endif

	case( pk_what )
		"fold":
			pk.seats[pk_no].folded := 1;
			pk.seats[pk_no].last := "Folded";
		"check":
			if( pk_can.cost )
				return "You can't check: it costs " + pk_can.cost + " to stay in.";
			endif
			pk.seats[pk_no].last := "Checks";
		"call":
			if( !pk_can.cost )
				pk.seats[pk_no].last := "Checks";
			else
				Poker_Put( pk, pk_no, pk_can.cost );
				pk.seats[pk_no].last := "Calls " + pk_can.cost;
			endif
		"raise":
			pk_amount := CInt( pk_amount );
			if( !pk_can.can_raise )
				return "You can't raise now.";
			elseif( pk_amount < pk_can.low )
				return "The smallest raise is to " + pk_can.low + ".";
			elseif( pk_amount > pk_can.high )
				return "You can raise to " + pk_can.high + " at most.";
			endif
			var pk_more := pk_amount - pk.bet;
			var pk_opens := !pk.bet;
			Poker_Put( pk, pk_no, pk_amount - pk.seats[pk_no].bet );
			pk.bet := pk_amount;
			if( pk_more >= pk.min_raise )	// a smaller one, all in, doesn't let the others raise again
				pk.min_raise := pk_more;
				Poker_AskAgain( pk );
			endif
			pk.seats[pk_no].last := ( pk_opens ? "Bets " : "Raises to " ) + pk_amount;
		default:
			return "That can't be done.";
	endcase
	if( pk.seats[pk_no].allin )
		pk.seats[pk_no].last := "All in: " + pk.seats[pk_no].bet;
	endif
	pk.seats[pk_no].acted := 1;
	return "";

endfunction

function Poker_AskAgain( byref pk )

	var pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk.seats[pk_i].acted := 0;
	endfor
	return 1;

endfunction

// Somebody leaves in the middle of a hand: their cards go away, also when it isn't their turn. All in they stay in.
// Returns 1 when the table must go on with Poker_Next.
function Poker_GiveUp( byref pk, pk_no )

	if( !pk.street or !Poker_CanBet( pk, pk_no ) )
		return 0;
	endif
	pk.seats[pk_no].folded := 1;
	pk.seats[pk_no].last := "Folded";
	return pk.turn == pk_no or Poker_InCount( pk ) == 1;

endfunction

// ---------------------------------------------------------------------------------------------------- what comes next

function Poker_Next( byref pk )

	if( Poker_InCount( pk ) < 2 )
		Poker_ReturnRest( pk );
		Poker_LastOneWins( pk );
		return PK_NEXT_OVER;
	endif

	// somebody who still has to answer?
	var pk_betters := Poker_BetterCount( pk ), pk_no := pk.turn, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk_no := pk_no % PK_SEATS + 1;
		if( Poker_CanBet( pk, pk_no ) )
			if( pk.seats[pk_no].bet < pk.bet or ( !pk.seats[pk_no].acted and pk_betters > 1 ) )
				pk.turn := pk_no;
				return PK_NEXT_TURN;
			endif
		endif
	endfor

	// this round is over
	Poker_ReturnRest( pk );
	pk.turn := 0;
	if( pk.street == 4 )
		Poker_Showdown( pk );
		return PK_NEXT_OVER;
	endif
	pk.street := pk.street + 1;
	pk.bet := 0;
	pk.min_raise := pk.big;
	Poker_AskAgain( pk );
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk.seats[pk_i].bet := 0;
		if( Poker_CanBet( pk, pk_i ) )
			pk.seats[pk_i].last := "";
		endif
	endfor
	var pk_new := ( pk.street == 2 ) ? 3 : 1;
	for( pk_i := 1; pk_i <= pk_new; pk_i := pk_i + 1 )
		pk.board.append( Poker_Draw( pk ) );
	endfor
	if( Poker_BetterCount( pk ) < 2 )
		return PK_NEXT_RUN;
	endif
	pk.turn := Poker_SeatAfter( pk, pk.button, "bets" );
	return PK_NEXT_TURN;

endfunction

// What nobody could match goes back to the one who bet it.
function Poker_ReturnRest( byref pk )

	var pk_top := 0, pk_second := 0, pk_who := 0, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		var pk_paid := pk.seats[pk_i].paid;
		if( pk_paid > pk_top )
			pk_second := pk_top;
			pk_top := pk_paid;
			pk_who := pk_i;
		elseif( pk_paid > pk_second )
			pk_second := pk_paid;
		endif
	endfor
	if( !pk_who )
		return 0;
	elseif( !Poker_IsIn( pk, pk_who ) )
		return 0;
	endif
	var pk_rest := pk_top - pk_second;
	if( pk_rest > pk.seats[pk_who].bet )
		pk_rest := pk.seats[pk_who].bet;
	endif
	if( pk_rest <= 0 )
		return 0;
	endif
	pk.seats[pk_who].paid := pk.seats[pk_who].paid - pk_rest;
	pk.seats[pk_who].bet := pk.seats[pk_who].bet - pk_rest;
	pk.seats[pk_who].chips := pk.seats[pk_who].chips + pk_rest;
	pk.seats[pk_who].back := pk_rest;
	return pk_rest;

endfunction

// ---------------------------------------------------------------------------------------------------- the end of a hand

// Takes the share of the house and gives the rest to the winners; odd coins go to the first of them after the button.
function Poker_PayPot( byref pk, pk_amount, pk_winners, pk_hand_name )

	var pk_house := CInt( pk_amount * pk.percent / 100 );
	var pk_net := pk_amount - pk_house;
	pk.raked := pk.raked + pk_house;
	var pk_each := CInt( pk_net / pk_winners.size() );
	var pk_odd := pk_net - pk_each * pk_winners.size();
	var pk_no := pk.button, pk_i, pk_names := array{};
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		pk_no := pk_no % PK_SEATS + 1;
		if( pk_no in pk_winners )
			var pk_share := pk_each;
			if( pk_odd )
				pk_share := pk_share + 1;
				pk_odd := pk_odd - 1;
			endif
			pk.seats[pk_no].chips := pk.seats[pk_no].chips + pk_share;
			pk.seats[pk_no].won := pk.seats[pk_no].won + pk_share;
			pk_names.append( pk.seats[pk_no].name );
		endif
	endfor
	pk.results.append( struct{ amount := pk_amount, net := pk_net, winners := pk_winners, names := pk_names, hand := pk_hand_name } );
	return 1;

endfunction

function Poker_LastOneWins( byref pk )

	var pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( Poker_IsIn( pk, pk_i ) )
			Poker_PayPot( pk, Poker_PotSize( pk ), array{ pk_i }, "" );
		endif
	endfor
	pk.turn := 0;
	pk.street := 0;
	return 1;

endfunction

// Everybody who is still in shows their cards. Every all-in makes a pot of its own, for those who paid that much.
function Poker_Showdown( byref pk )

	var pk_levels := array{}, pk_i;
	for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
		if( Poker_IsIn( pk, pk_i ) )
			var pk_cards := pk.seats[pk_i].cards;
			var pk_board := pk.board;
			foreach pk_card in pk_board
				pk_cards.append( pk_card );
			endforeach
			pk.seats[pk_i].judged := Poker_Judge( pk_cards );
			pk.seats[pk_i].best := pk.seats[pk_i].judged.five;
			pk.seats[pk_i].shown := 1;
			if( !( pk.seats[pk_i].paid in pk_levels ) )
				pk_levels.append( pk.seats[pk_i].paid );
			endif
		endif
	endfor
	pk_levels.sort();

	var pk_total := Poker_PotSize( pk ), pk_below := 0, pk_given := 0, pk_count := pk_levels.size();
	foreach pk_level in pk_levels
		var pk_amount := 0, pk_score := 0, pk_winners := array{}, pk_name := "";
		for( pk_i := 1; pk_i <= PK_SEATS; pk_i := pk_i + 1 )
			var pk_paid := pk.seats[pk_i].paid;
			if( pk_paid > pk_level )
				pk_paid := pk_level;
			endif
			if( pk_paid > pk_below )
				pk_amount := pk_amount + pk_paid - pk_below;
			endif
			if( Poker_IsIn( pk, pk_i ) and pk.seats[pk_i].paid >= pk_level )
				var pk_judged := pk.seats[pk_i].judged;
				if( pk_judged.score > pk_score )
					pk_score := pk_judged.score;
					pk_winners := array{ pk_i };
					pk_name := Poker_HandName( pk_judged );
				elseif( pk_judged.score == pk_score )
					pk_winners.append( pk_i );
				endif
			endif
		endfor
		if( _pk_level_iter == pk_count )	// what somebody paid above it and then folded
			pk_amount := pk_total - pk_given;
		endif
		pk_given := pk_given + pk_amount;
		if( _pk_level_iter == 1 )
			pk.best := pk.seats[pk_winners[1]].best;
		endif
		Poker_PayPot( pk, pk_amount, pk_winners, pk_name );
		pk_below := pk_level;
	endforeach
	pk.shown := 1;
	pk.turn := 0;
	pk.street := 0;
	return 1;

endfunction
