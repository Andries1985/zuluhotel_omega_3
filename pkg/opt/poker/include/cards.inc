// cards.inc -- the deck and what a hand is worth (2026-12-28).
// A card is a number from 1 to 52: 1-13 spades two to ace, 14-26 hearts, 27-39 clubs, 40-52 diamonds.
use basic;
use util;

const PK_SPADES   := 1;
const PK_HEARTS   := 2;
const PK_CLUBS    := 3;
const PK_DIAMONDS := 4;

const PK_HIGH     := 1;
const PK_PAIR     := 2;
const PK_TWOPAIR  := 3;
const PK_THREE    := 4;
const PK_STRAIGHT := 5;
const PK_FLUSH    := 6;
const PK_FULL     := 7;
const PK_FOUR     := 8;
const PK_STRFLUSH := 9;

// 2-14, the ace is 14
function Poker_Rank( pk_card )

	return ( pk_card - 1 ) % 13 + 2;

endfunction

function Poker_Suit( pk_card )

	return CInt( ( pk_card - 1 ) / 13 ) + 1;

endfunction

function Poker_NewDeck()

	var pk_deck := array{}, pk_i;
	for( pk_i := 1; pk_i <= 52; pk_i := pk_i + 1 )
		pk_deck.append( pk_i );
	endfor
	for( pk_i := 52; pk_i > 1; pk_i := pk_i - 1 )
		var pk_other := RandomInt( pk_i ) + 1;
		var pk_held := pk_deck[pk_i];
		pk_deck[pk_i] := pk_deck[pk_other];
		pk_deck[pk_other] := pk_held;
	endfor
	return pk_deck;

endfunction

function Poker_RankLetter( pk_rank )

	case( pk_rank )
		14:			return "A";
		13:			return "K";
		12:			return "Q";
		11:			return "J";
		default:	return CStr( pk_rank );
	endcase

endfunction

function Poker_RankName( pk_rank )

	var pk_names := array{ "ace", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten", "jack", "queen", "king", "ace" };
	return pk_names[pk_rank];

endfunction

function Poker_RankPlural( pk_rank )

	if( pk_rank == 6 )
		return "sixes";
	endif
	return Poker_RankName( pk_rank ) + "s";

endfunction

// The diamond isn't in the fonts of the client; the filled one next to it is.
function Poker_SuitSign( pk_suit )

	case( pk_suit )
		PK_SPADES:	return CChr( 0x2660 );
		PK_HEARTS:	return CChr( 0x2665 );
		PK_CLUBS:	return CChr( 0x2663 );
		default:	return CChr( 0x25C6 );
	endcase

endfunction

// "Ks" for the hand log
function Poker_CardText( pk_card )

	var pk_letters := array{ "s", "h", "c", "d" };
	return Poker_RankLetter( Poker_Rank( pk_card ) ) + pk_letters[Poker_Suit( pk_card )];

endfunction

function Poker_CardsText( pk_cards )

	var pk_text := "";
	foreach pk_card in pk_cards
		if( pk_text != "" )
			pk_text := pk_text + " ";
		endif
		pk_text := pk_text + Poker_CardText( pk_card );
	endforeach
	return pk_text;

endfunction

// The cards from the highest to the lowest.
function Poker_Sorted( pk_cards )

	var pk_sorted := array{};
	foreach pk_card in pk_cards
		var pk_at := pk_sorted.size() + 1;
		while( pk_at > 1 )
			if( Poker_Rank( pk_sorted[pk_at - 1] ) >= Poker_Rank( pk_card ) )
				break;
			endif
			pk_at := pk_at - 1;
		endwhile
		if( pk_at > pk_sorted.size() )
			pk_sorted.append( pk_card );
		else
			pk_sorted.insert( pk_at, pk_card );
		endif
	endforeach
	return pk_sorted;

endfunction

// Five in a row out of these cards, the highest first; 0 if there are none. The ace also counts as one.
function Poker_RowOf( pk_cards )

	var pk_held := array{}, pk_i, pk_top;
	for( pk_i := 1; pk_i <= 14; pk_i := pk_i + 1 )
		pk_held.append( 0 );
	endfor
	foreach pk_card in pk_cards
		pk_held[Poker_Rank( pk_card )] := pk_card;
	endforeach
	pk_held[1] := pk_held[14];
	for( pk_top := 14; pk_top >= 5; pk_top := pk_top - 1 )
		var pk_row := array{};
		for( pk_i := pk_top; pk_i > pk_top - 5; pk_i := pk_i - 1 )
			if( !pk_held[pk_i] )
				break;
			endif
			pk_row.append( pk_held[pk_i] );
		endfor
		if( pk_row.size() == 5 )
			return pk_row;
		endif
	endfor
	return 0;

endfunction

// Two judged hands compare by their score alone. ranks: what the name is made of.
function Poker_Judged( pk_kind, pk_ranks, pk_five )

	var pk_score := pk_kind, pk_i;
	for( pk_i := 1; pk_i <= 5; pk_i := pk_i + 1 )
		var pk_rank := 0;
		if( pk_i <= pk_ranks.size() )
			pk_rank := pk_ranks[pk_i];
		endif
		pk_score := pk_score * 15 + pk_rank;
	endfor
	return struct{ kind := pk_kind, ranks := pk_ranks, five := pk_five, score := pk_score };

endfunction

// Fills up to five cards with the highest others and puts their ranks behind.
function Poker_WithKickers( pk_kind, pk_ranks, pk_five, pk_sorted )

	foreach pk_card in pk_sorted
		if( pk_five.size() >= 5 )
			break;
		endif
		if( !( Poker_Rank( pk_card ) in pk_ranks ) )
			pk_five.append( pk_card );
			pk_ranks.append( Poker_Rank( pk_card ) );
		endif
	endforeach
	return Poker_Judged( pk_kind, pk_ranks, pk_five );

endfunction

function Poker_FirstOf( pk_cards, pk_count )

	var pk_first := array{};
	foreach pk_card in pk_cards
		if( pk_first.size() < pk_count )
			pk_first.append( pk_card );
		endif
	endforeach
	return pk_first;

endfunction

function Poker_RanksOf( pk_cards )

	var pk_ranks := array{};
	foreach pk_card in pk_cards
		pk_ranks.append( Poker_Rank( pk_card ) );
	endforeach
	return pk_ranks;

endfunction

// The best hand in two to seven cards: struct{ kind, ranks, five (the cards that make it), score }.
function Poker_Judge( pk_cards )

	var pk_sorted := Poker_Sorted( pk_cards );
	var pk_by_rank := array{}, pk_by_suit := array{ array{}, array{}, array{}, array{} }, pk_i;
	for( pk_i := 1; pk_i <= 14; pk_i := pk_i + 1 )
		pk_by_rank.append( array{} );
	endfor
	foreach pk_card in pk_sorted
		pk_by_rank[Poker_Rank( pk_card )].append( pk_card );
		pk_by_suit[Poker_Suit( pk_card )].append( pk_card );
	endforeach

	var pk_flush := 0;
	foreach pk_same in pk_by_suit
		if( pk_same.size() >= 5 )
			pk_flush := pk_same;
		endif
	endforeach
	if( pk_flush )
		var pk_best_row := Poker_RowOf( pk_flush );
		if( pk_best_row )
			return Poker_Judged( PK_STRFLUSH, array{ Poker_Rank( pk_best_row[1] ) }, pk_best_row );
		endif
	endif

	var pk_four := 0, pk_threes := array{}, pk_pairs := array{};
	for( pk_i := 14; pk_i >= 2; pk_i := pk_i - 1 )
		case( pk_by_rank[pk_i].size() )
			4:	if( !pk_four )
					pk_four := pk_i;
				endif
			3:	pk_threes.append( pk_i );
			2:	pk_pairs.append( pk_i );
		endcase
	endfor
	if( pk_four )
		return Poker_WithKickers( PK_FOUR, array{ pk_four }, pk_by_rank[pk_four], pk_sorted );
	endif

	if( pk_threes.size() )
		var pk_over := 0;
		if( pk_threes.size() >= 2 )
			pk_over := pk_threes[2];
		endif
		if( pk_pairs.size() )
			if( pk_pairs[1] > pk_over )
				pk_over := pk_pairs[1];
			endif
		endif
		if( pk_over )
			var pk_full := pk_by_rank[pk_threes[1]];
			var pk_two := Poker_FirstOf( pk_by_rank[pk_over], 2 );
			foreach pk_card in pk_two
				pk_full.append( pk_card );
			endforeach
			return Poker_Judged( PK_FULL, array{ pk_threes[1], pk_over }, pk_full );
		endif
	endif
	if( pk_flush )
		var pk_five := Poker_FirstOf( pk_flush, 5 );
		return Poker_Judged( PK_FLUSH, Poker_RanksOf( pk_five ), pk_five );
	endif
	var pk_row := Poker_RowOf( pk_sorted );
	if( pk_row )
		return Poker_Judged( PK_STRAIGHT, array{ Poker_Rank( pk_row[1] ) }, pk_row );
	endif
	if( pk_threes.size() )
		return Poker_WithKickers( PK_THREE, array{ pk_threes[1] }, pk_by_rank[pk_threes[1]], pk_sorted );
	endif
	if( pk_pairs.size() >= 2 )
		var pk_both := pk_by_rank[pk_pairs[1]];
		var pk_low := pk_by_rank[pk_pairs[2]];
		foreach pk_card in pk_low
			pk_both.append( pk_card );
		endforeach
		return Poker_WithKickers( PK_TWOPAIR, array{ pk_pairs[1], pk_pairs[2] }, pk_both, pk_sorted );
	endif
	if( pk_pairs.size() )
		return Poker_WithKickers( PK_PAIR, array{ pk_pairs[1] }, pk_by_rank[pk_pairs[1]], pk_sorted );
	endif
	return Poker_WithKickers( PK_HIGH, array{}, array{}, pk_sorted );

endfunction

// "full house, kings over twos"
function Poker_HandName( pk_judged )

	var pk_ranks := pk_judged.ranks;
	case( pk_judged.kind )
		PK_STRFLUSH:
			if( pk_ranks[1] == 14 )
				return "royal flush";
			endif
			return "straight flush, " + Poker_RankName( pk_ranks[1] ) + " high";
		PK_FOUR:		return "four " + Poker_RankPlural( pk_ranks[1] );
		PK_FULL:		return "full house, " + Poker_RankPlural( pk_ranks[1] ) + " over " + Poker_RankPlural( pk_ranks[2] );
		PK_FLUSH:		return "flush, " + Poker_RankName( pk_ranks[1] ) + " high";
		PK_STRAIGHT:	return "straight, " + Poker_RankName( pk_ranks[1] ) + " high";
		PK_THREE:		return "three " + Poker_RankPlural( pk_ranks[1] );
		PK_TWOPAIR:		return "two pairs, " + Poker_RankPlural( pk_ranks[1] ) + " and " + Poker_RankPlural( pk_ranks[2] );
		PK_PAIR:		return "pair of " + Poker_RankPlural( pk_ranks[1] );
		default:		return Poker_RankName( pk_ranks[1] ) + " high";
	endcase

endfunction
