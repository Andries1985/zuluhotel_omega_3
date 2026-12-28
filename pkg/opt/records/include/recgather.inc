// recgather.inc -- reading a character for the record book, and the "right now" lists (2026-12-26).
use uo;
use os;
use basic;
use datafile;
use storage;

include "include/attributes";
include "include/classes";
include ":records:include/recstore";
include ":records:include/reccatalog";
include ":records:include/rectrained";
include ":currency:cheque";

const REC_GOLD_COIN  := 0x0EED;
const REC_KARMA_TOP  := 10500;		// the limits of pkg/opt/karmafame/karmafame.inc
const REC_KARMA_LOW  := -20500;
const REC_FAME_TOP   := 10500;
const REC_ACCT_SLOTS := 7;			// CharacterSlots in pol.cfg

// ---------------------------------------------------------------------------------------------------- telling

// One name: "X is ...". rc_text starts with a space.
function Rec_First( who, rc_id, rc_text )

	if( !Rec_Add( who, rc_id, 1 ) )
		return 0;
	endif
	if( Rec_Hidden( who ) )
		return 1;
	endif
	Rec_Tell( Rec_NameOf( who ) + rc_text + Rec_SideWords( Rec_SideOf( who ) ) + "!" );
	return 1;

endfunction

// "A", "A and B", "A, B and C"
function Rec_NameLine( rc_names )

	var rc_text := "", rc_i;
	for( rc_i := 1; rc_i <= rc_names.size(); rc_i := rc_i + 1 )
		if( rc_i == 1 )
			rc_text := rc_names[rc_i];
		elseif( rc_i == rc_names.size() )
			rc_text := rc_text + " and " + rc_names[rc_i];
		else
			rc_text := rc_text + ", " + rc_names[rc_i];
		endif
	endfor
	return rc_text;

endfunction

// Several players who did the same thing together, on a list that counts. One message for all who are new on it.
// rc_first: " slain the Dark Father before anybody else", rc_later: " slain the Dark Father for the first time"
function Rec_AddTogether( rc_players, rc_id, rc_first, rc_later )

	foreach rc_side in ( array{ REC_SIDE_MAIN, REC_SIDE_ROLE } )
		var rc_names := array{}, rc_leads := 0;
		foreach rc_player in rc_players
			if( Rec_SideOf( rc_player ) == rc_side )
				var rc_place := Rec_Add( rc_player, rc_id, 0, 1 );
				if( rc_place and !Rec_Hidden( rc_player ) )
					rc_names.append( Rec_NameOf( rc_player ) );
				endif
				if( rc_place == 1 )
					rc_leads := 1;
				endif
			endif
		endforeach
		if( rc_names.size() )
			var rc_verb := " has";
			if( rc_names.size() > 1 )
				rc_verb := " have";
			endif
			if( rc_leads )
				Rec_Tell( Rec_NameLine( rc_names ) + rc_verb + rc_first + Rec_SideWords( rc_side ) + "!" );
			else
				Rec_Tell( Rec_NameLine( rc_names ) + rc_verb + rc_later + "." );
			endif
		endif
	endforeach

endfunction

// ---------------------------------------------------------------------------------------------------- one character

function Rec_CountMoney( rc_box, byref rc_gold, byref rc_platinum, rc_platinum_type )

	if( !rc_box )
		return 0;
	endif
	foreach rc_item in EnumerateItemsInContainer( rc_box, ENUMERATE_IGNORE_LOCKED )
		if( rc_item.objtype == REC_GOLD_COIN )
			rc_gold := rc_gold + rc_item.amount;
		elseif( rc_item.objtype == GOLDCHEQUE_OBJTYPE )
			rc_gold := rc_gold + GoldCheque_Amount( rc_item );
		elseif( rc_platinum_type )
			if( rc_item.objtype == rc_platinum_type )
				rc_platinum := rc_platinum + rc_item.amount;
			endif
		endif
	endforeach
	return 1;

endfunction

// struct{ gold, platinum }: coins and cheques in the backpack and the bank box together, bags inside them included. Platinum coins also
// count in the gold, at what a banker gives for them (2026-12-27). The bank box is only looked up here,
// never made (the names are the ones :containers:storageAreas uses).
function Rec_Money( who )

	var rc_gold := 0, rc_platinum := 0, rc_type := Rec_Setting( "PlatinumType", 0 );
	Rec_CountMoney( who.backpack, rc_gold, rc_platinum, rc_type );
	var rc_area := FindStorageArea( "World Bank" );
	if( rc_area )
		Rec_CountMoney( FindRootItemInStorageArea( rc_area, "[Root Container] Bankbox of " + Hex( who.serial ) ), rc_gold, rc_platinum, rc_type );
	endif
	return struct{ "gold" := rc_gold + rc_platinum * PLATINUM_WORTH, "platinum" := rc_platinum };

endfunction

function Rec_ArcomageWins( rc_serial )

	var rc_wins := 0;
	var rc_df := OpenDataFile( ":arcomage:records" );
	if( rc_df )
		var rc_elem := rc_df.FindElement( CStr( rc_serial ) );
		if( rc_elem )
			rc_wins := CInt( rc_elem.GetProp( "Wins" ) );
		endif
		UnloadDataFile( ":arcomage:records" );
	endif
	return rc_wins;

endfunction

// Best ever for one of karma and fame. Goes to the book only when the character beats their own best, so the check costs next to nothing.
function Rec_CheckPeak( who, rc_id, rc_prop, rc_val, rc_tell, rc_text )

	var rc_low := Rec_IsLowest( rc_id );
	if( !Rec_Beats( rc_val, CInt( Rec_PersonProp( who.serial, rc_prop ) ), rc_low ) )
		return 0;	// never got this far, or never left 0
	endif
	var rc_props := dictionary;
	rc_props[rc_prop] := rc_val;
	Rec_SetPerson( who.serial, rc_props );
	var rc_result := Rec_Best( who, rc_id, rc_val, rc_low );
	if( !rc_tell or rc_result.place != 1 or !rc_result.before )
		return 0;
	endif
	if( rc_result.before.serial == who.serial )
		return 0;	// raising their own record; a message for every point would be too much
	endif
	if( Rec_Hidden( who ) )
		return 0;
	endif
	if( Rec_MayTell( rc_id ) )
		Rec_Tell( Rec_NameOf( who ) + rc_text + Rec_Commas( rc_val ) + Rec_SideWords( Rec_SideOf( who ) ) + "!" );
	endif
	return 1;

endfunction

function Rec_CheckKarmaFame( who, rc_tell := 1 )

	if( !Rec_Counts( who ) or Rec_Meta( "Paused" ) )
		return 0;
	endif
	var rc_karma := CInt( GetObjProperty( who, "Karma" ) );
	var rc_fame := CInt( GetObjProperty( who, "Fame" ) );
	if( rc_karma > 0 )
		Rec_CheckPeak( who, "best.karma", "BestKarma", rc_karma, rc_tell, " has reached the best karma this shard has ever seen: " );
	elseif( rc_karma < 0 )
		Rec_CheckPeak( who, "best.evil", "WorstKarma", rc_karma, rc_tell, " has sunk to the worst karma this shard has ever seen: " );
	endif
	if( rc_fame > 0 )
		Rec_CheckPeak( who, "best.fame", "BestFame", rc_fame, rc_tell, " has more fame than anybody ever had: " );
	endif
	if( rc_karma >= REC_KARMA_TOP )
		Rec_AtLimit( who, "first.karma", " is the first to reach the very top of karma", rc_tell );
	elseif( rc_karma <= REC_KARMA_LOW )
		Rec_AtLimit( who, "first.evil", " is the first to sink to the very bottom of karma", rc_tell );
	endif
	if( rc_fame >= REC_FAME_TOP )
		Rec_AtLimit( who, "first.fame", " is the first to reach the very top of fame", rc_tell );
	endif
	return 1;

endfunction

// In the first round over an old world whoever is found at a limit goes in without a date and without a message.
function Rec_AtLimit( who, rc_id, rc_text, rc_tell )

	if( !rc_tell )
		return Rec_Add( who, rc_id, 1, 0, 0 );
	endif
	return Rec_First( who, rc_id, rc_text );

endfunction

// Everything that is read from the character itself: name, class levels, skills, gold, and the counts other systems keep.
// rc_tell 0: the first round over an existing world; nothing is announced and the entries get no date.
function Rec_CheckPerson( who, rc_tell := 1 )

	if( !Rec_Counts( who ) or Rec_Meta( "Paused" ) )
		return 0;	// staff can close the book while the keeper is still going past everybody
	endif
	var rc_serial := who.serial;
	var rc_name := Rec_NameOf( who );
	var rc_side := Rec_SideOf( who );
	var rc_at := -1;
	if( !rc_tell )
		rc_at := 0;
	endif

	var rc_old_name := Rec_PersonProp( rc_serial, "Name" );
	if( rc_old_name )
		if( rc_old_name != rc_name )
			Rec_EditPerson( rc_serial, "name", rc_name );
		endif
	endif

	var rc_done := Rec_PersonProp( rc_serial, "Done" );
	if( TypeOf( rc_done ) != "Dictionary" )
		rc_done := dictionary;
	endif
	var rc_news := array{}, rc_id, rc_place;

	// class levels: a jump over several levels fills every one of them, the shard hears about the highest
	var rc_values := Rec_TrainedSkills( who );
	foreach rc_classe in ( GetClasseIds() )
		var rc_level := Rec_TrainedLevel( who, rc_classe, rc_values );
		if( rc_level > REC_CLASS_LEVELS )
			rc_level := REC_CLASS_LEVELS;
		endif
		var rc_text := "", rc_i;
		for( rc_i := 1; rc_i <= rc_level; rc_i := rc_i + 1 )
			rc_id := "class." + rc_classe + "." + rc_i;
			if( !rc_done.exists( rc_id ) )
				rc_place := Rec_Add( who, rc_id, 0, 0, rc_at );
				if( rc_place )
					rc_text := Rec_NewsLine( rc_place, "level " + rc_i + " " + GetClasseName( rc_classe ), rc_side );
				endif
			endif
		endfor
		if( rc_text != "" )
			rc_news.append( rc_text );
		endif
	endforeach

	// skills
	var rc_steps := Rec_SettingList( "SkillSteps" );
	foreach rc_skillid in ( GetSkillIds() )
		foreach rc_points in rc_steps
			if( rc_values[rc_skillid + 1] >= rc_points )
				rc_id := "skill." + rc_skillid + "." + rc_points;
				if( !rc_done.exists( rc_id ) )
					rc_place := Rec_Add( who, rc_id, 0, 0, rc_at );
					if( rc_place )
						rc_news.append( Rec_NewsLine( rc_place, rc_points + " " + Rec_SkillTitle( rc_skillid ), rc_side ) );
					endif
				endif
			endif
		endforeach
	endforeach

	// gold
	var rc_money := Rec_Money( who );
	foreach rc_amount in ( Rec_SettingList( "GoldSteps" ) )
		if( rc_money.gold >= rc_amount )
			rc_id := "gold." + rc_amount;
			if( !rc_done.exists( rc_id ) )
				rc_place := Rec_Add( who, rc_id, 0, 0, rc_at );
				if( rc_place )
					rc_news.append( Rec_NewsLine( rc_place, Rec_Commas( rc_amount ) + " gold", rc_side ) );
				endif
			endif
		endif
	endforeach
	if( rc_money.platinum and rc_tell )
		Rec_First( who, "first.platinum", " is the first to own a platinum coin" );
	endif

	Rec_CheckKarmaFame( who, rc_tell );

	Rec_SetPerson( rc_serial, dictionary{
		"Name" -> rc_name,
		"Side" -> rc_side,
		"Gold" -> rc_money.gold,
		"Karma" -> CInt( GetObjProperty( who, "Karma" ) ),
		"Fame" -> CInt( GetObjProperty( who, "Fame" ) ),
		"Trash" -> CInt( GetObjProperty( who, "TrashedAmt" ) ),
		"Wins" -> Rec_ArcomageWins( rc_serial ),
		"Seen" -> Rec_Now() } );

	if( !rc_tell or !rc_news.size() or Rec_Hidden( who ) )
		return 1;
	endif
	if( rc_news.size() > 3 )	// the role player stone gives eight class levels at once
		Rec_Tell( rc_name + " enters the record book " + rc_news.size() + " times at once. See .records." );
	else
		foreach rc_line in rc_news
			Rec_Tell( rc_name + rc_line );
		endforeach
	endif
	return 1;

endfunction

function Rec_NewsLine( rc_place, rc_what, rc_side )

	if( rc_place == 1 )
		return " is the first to reach " + rc_what + Rec_SideWords( rc_side ) + "!";
	endif
	return " has reached " + rc_what + ", number " + rc_place + Rec_SideWords( rc_side ) + ".";

endfunction

// ---------------------------------------------------------------------------------------------------- everybody

// The names .showclasse kept before the record book: one name per class and level in a global property, no date. They lead the lists.
function Rec_OldFirsts()

	var rc_letters := dictionary{
		CLASSEID_MAGE -> "m", CLASSEID_RANGER -> "r", CLASSEID_WARRIOR -> "w", CLASSEID_THIEF -> "t", CLASSEID_CRAFTER -> "c",
		CLASSEID_BARD -> "b", CLASSEID_POWERPLAYER -> "p", CLASSEID_PALADIN -> "pa", CLASSEID_BLADESINGER -> "bs", CLASSEID_MYSTIC_ARCHER -> "ma" };
	set_critical( 1 );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		foreach rc_classe in ( GetClasseIds() )
			var rc_i;
			for( rc_i := 1; rc_i <= REC_CLASS_LEVELS; rc_i := rc_i + 1 )
				var rc_name := GetGlobalProperty( CStr( rc_i ) + rc_letters[rc_classe] );
				if( rc_name )
					var rc_key := Rec_Key( REC_SIDE_MAIN, "class." + rc_classe + "." + rc_i );
					if( !rc_df.FindElement( rc_key ) )
						var rc_elem := rc_df.CreateElement( rc_key );
						rc_elem.SetProp( "Rows", array{ Rec_NewRow( 0, rc_name, 0, 0 ) } );
					endif
				endif
			endfor
		endforeach
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );

endfunction

// Every character of every account, online or not. rc_tell as in Rec_CheckPerson. Characters that are gone (deleted, or staff now) leave the
// people file, and with it the "right now" lists; what they earned stays in the book.
function Rec_WalkEverybody( rc_tell )

	var rc_start := Rec_Now(), rc_count := 0;
	foreach rc_acctname in ( ListAccounts() )
		var rc_acct := FindAccount( rc_acctname );
		if( rc_acct )
			var rc_i;
			for( rc_i := 1; rc_i <= REC_ACCT_SLOTS; rc_i := rc_i + 1 )
				var rc_char := rc_acct.GetCharacter( rc_i );
				if( rc_char )
					if( Rec_CheckPerson( rc_char, rc_tell ) )
						rc_count := rc_count + 1;
					endif
					SleepMS( 20 );
				endif
			endfor
		endif
		SleepMS( 5 );
	endforeach

	set_critical( 1 );
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( rc_df )
		var rc_keys := rc_df.Keys();
		foreach rc_key in rc_keys
			var rc_elem := rc_df.FindElement( rc_key );
			if( CInt( rc_elem.GetProp( "Seen" ) ) < rc_start )
				rc_df.DeleteElement( rc_key );
			endif
		endforeach
		UnloadDataFile( REC_PEOPLE_DF );
	endif
	set_critical( 0 );
	Print( "[Records] Read " + rc_count + " characters." );
	return rc_count;

endfunction

// ---------------------------------------------------------------------------------------------------- the "right now" lists

// Everybody on the people file, copied out so the file isn't held while the lists are sorted.
function Rec_ReadPeople()

	var rc_people := array{};
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( !rc_df )
		return rc_people;
	endif
	var rc_boards := Rec_Boards();
	var rc_keys := rc_df.Keys();
	foreach rc_key in rc_keys
		var rc_elem := rc_df.FindElement( rc_key );
		if( rc_elem )
			var rc_name := rc_elem.GetProp( "Name" );
			if( rc_name )
				var rc_numbers := dictionary;
				foreach rc_board in rc_boards
					rc_numbers[rc_board.prop] := CInt( rc_elem.GetProp( rc_board.prop ) );
				endforeach
				rc_people.append( struct{ "serial" := CInt( rc_key ), "name" := rc_name, "side" := rc_elem.GetProp( "Side" ),
					"hide" := CInt( rc_elem.GetProp( "Hide" ) ), "marks" := rc_elem.GetProp( "BoardMarks" ), "names" := rc_elem.GetProp( "BoardNames" ),
					"numbers" := rc_numbers } );
			endif
		endif
	endforeach
	UnloadDataFile( REC_PEOPLE_DF );
	return rc_people;

endfunction

// What staff did to somebody on one "right now" list (Rec_MarkBoard), or "".
function Rec_BoardNote( rc_notes, rc_id )

	if( TypeOf( rc_notes ) != "Dictionary" )
		return "";
	endif
	if( !rc_notes.exists( rc_id ) )
		return "";
	endif
	return rc_notes[rc_id];

endfunction

function Rec_BuildBoards()

	var rc_people := Rec_ReadPeople();
	var rc_most := Rec_Setting( "Places", 10 );
	foreach rc_board in ( Rec_Boards() )
		foreach rc_side in ( array{ REC_SIDE_MAIN, REC_SIDE_ROLE } )
			Rec_BuildBoard( rc_people, rc_board, rc_side, rc_most );
			SleepMS( 10 );
		endforeach
	endforeach

endfunction

function Rec_BuildBoard( byref rc_people, rc_board, rc_side, rc_most )

	var rc_low := Rec_IsLowest( rc_board.id );
	var rc_ranks := dictionary;		// where everybody stood last time: on equal numbers, whoever was ahead stays ahead
	var rc_before := Rec_Rows( rc_side, rc_board.id );
	foreach rc_row in rc_before
		rc_ranks[rc_row.serial] := _rc_row_iter;
	endforeach

	var rc_rows := array{};
	foreach rc_person in rc_people
		var rc_numbers := rc_person.numbers;
		var rc_val := rc_numbers[rc_board.prop];
		var rc_mark := Rec_BoardNote( rc_person.marks, rc_board.id );
		if( rc_person.side == rc_side and Rec_Beats( rc_val, 0, rc_low ) and rc_mark != "remove" )
			var rc_rank := 99, rc_i, rc_to := rc_rows.size() + 1;
			if( rc_ranks.exists( rc_person.serial ) )
				rc_rank := rc_ranks[rc_person.serial];
			endif
			for( rc_i := rc_rows.size(); rc_i >= 1; rc_i := rc_i - 1 )
				var rc_other := rc_rows[rc_i];
				var rc_ahead := Rec_Beats( rc_val, rc_other.val, rc_low );
				if( rc_val == rc_other.val )
					var rc_other_rank := 99;
					if( rc_ranks.exists( rc_other.serial ) )
						rc_other_rank := rc_ranks[rc_other.serial];
					endif
					rc_ahead := ( rc_rank < rc_other_rank );
				endif
				if( !rc_ahead )
					break;
				endif
				rc_to := rc_i;
			endfor
			if( rc_to <= rc_most )
				var rc_hid := rc_person.hide, rc_name := Rec_BoardNote( rc_person.names, rc_board.id );
				if( rc_mark == "hide" )
					rc_hid := 1;
				elseif( rc_mark == "show" )
					rc_hid := 0;
				endif
				if( rc_name == "" )
					rc_name := rc_person.name;
				endif
				rc_rows.insert( rc_to, Rec_NewRow( rc_person.serial, rc_name, 0, rc_val, rc_hid ) );
				if( rc_rows.size() > rc_most )
					rc_rows.erase( rc_rows.size() );
				endif
			endif
		endif
		if( _rc_person_iter % 50 == 0 )
			SleepMS( 2 );
		endif
	endforeach

	var rc_leader := 0, rc_told := 0;
	if( rc_rows.size() )
		rc_leader := rc_rows[1];
	endif
	set_critical( 1 );
	if( !Rec_IsOpen() )
		set_critical( 0 );
		return 0;	// staff closed the book while the list was sorted
	endif
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_key := Rec_Key( rc_side, rc_board.id );
		var rc_elem := rc_df.FindElement( rc_key );
		if( !rc_elem )
			rc_elem := rc_df.CreateElement( rc_key );
		endif
		rc_elem.SetProp( "Rows", rc_rows );
		rc_told := CInt( rc_elem.GetProp( "Top" ) );	// the leader the shard knows about
		if( rc_leader and !rc_told )
			rc_elem.SetProp( "Top", rc_leader.serial );
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );

	if( !rc_leader or !rc_told )
		return 1;
	endif
	if( rc_leader.serial == rc_told or rc_leader.hid )
		return 1;
	endif
	if( !Rec_MayTell( Rec_Key( rc_side, rc_board.id ) ) )
		return 1;	// told within the hour: if they still lead then, it is told then
	endif
	set_critical( 1 );
	rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_board_elem := rc_df.FindElement( Rec_Key( rc_side, rc_board.id ) );
		if( rc_board_elem )
			rc_board_elem.SetProp( "Top", rc_leader.serial );
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );
	var rc_text := rc_leader.name + StrReplace( rc_board.tell, "#", Rec_Commas( rc_leader.val ) );
	if( rc_side == REC_SIDE_ROLE )
		rc_text := "Among the role players: " + rc_text;
	endif
	Rec_Tell( rc_text );
	return 1;

endfunction
