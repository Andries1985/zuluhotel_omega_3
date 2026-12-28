// pokermoney.inc -- the chips of everybody at a table (2026-12-28).
//
// Chips are gold that was paid at the table. The datafile :poker:chips has one element per character (the serial): Amount, Table, Name.
// It is written together with the payment, and again when a hand is over, so in the middle of a hand it still has what everybody had
// before it. It is saved with the world, like the gold itself. Whoever stands up gets it as gold coins in the bank box.
// A character has chips at one table only.
use uo;
use os;
use basic;
use cfgfile;
use datafile;

include ":containers:storageAreas";
include ":currency:cheque";

const PK_CHIPS_DF := ":poker:chips";
const PK_HANDS_DF := ":poker:hands";
const PK_PILE     := 60000;

const PK_HUE_GOOD := 68;
const PK_HUE_BAD  := 38;

function Poker_Setting( pk_setting_name, pk_fallback )

	var pk_elem := FindConfigElem( ReadConfigFile( ":poker:settings" ), "General" );
	if( !pk_elem )
		return pk_fallback;
	endif
	var pk_value := GetConfigInt( pk_elem, pk_setting_name );
	if( TypeOf( pk_value ) != "Integer" )
		return pk_fallback;
	endif
	return pk_value;

endfunction

// 12400 -> "12,400"
function Poker_Commas( pk_number )

	var pk_digits := CStr( CInt( pk_number ) ), pk_text := "";
	while( Len( pk_digits ) > 3 )
		pk_text := "," + SubStr( pk_digits, Len( pk_digits ) - 2, 3 ) + pk_text;
		pk_digits := SubStr( pk_digits, 1, Len( pk_digits ) - 3 );
	endwhile
	return pk_digits + pk_text;

endfunction

function Poker_OpenFile( pk_file )

	var pk_df := OpenDataFile( pk_file );
	if( !pk_df )
		CreateDataFile( pk_file, DF_KEYTYPE_STRING );
		pk_df := OpenDataFile( pk_file );
	endif
	if( !pk_df )
		Print( "poker: could not open " + pk_file );
		return 0;
	endif
	return pk_df;

endfunction

// struct{ amount, table, name, owed } of a character, or 0. owed: the game is over, but the bank box was full.
function Poker_Held( pk_serial )

	var pk_df := Poker_OpenFile( PK_CHIPS_DF );
	if( !pk_df )
		return 0;
	endif
	var pk_held := 0, pk_elem := pk_df.FindElement( CStr( pk_serial ) );
	if( pk_elem )
		pk_held := struct{ amount := CInt( pk_elem.GetProp( "Amount" ) ), table := CInt( pk_elem.GetProp( "Table" ) ), name := CStr( pk_elem.GetProp( "Name" ) ), owed := CInt( pk_elem.GetProp( "Owed" ) ) };
	endif
	UnloadDataFile( PK_CHIPS_DF );
	return pk_held;

endfunction

// Writes down what somebody has. 0 takes them out.
function Poker_Hold( pk_serial, pk_amount, pk_table_no, pk_name, pk_owed := 0 )

	var pk_df := Poker_OpenFile( PK_CHIPS_DF );
	if( !pk_df )
		return 0;
	endif
	var pk_key := CStr( pk_serial );
	if( pk_amount <= 0 )
		pk_df.DeleteElement( pk_key );
		UnloadDataFile( PK_CHIPS_DF );
		return 1;
	endif
	var pk_elem := pk_df.FindElement( pk_key );
	if( !pk_elem )
		pk_elem := pk_df.CreateElement( pk_key );
	endif
	if( !pk_elem )
		UnloadDataFile( PK_CHIPS_DF );
		return 0;
	endif
	pk_elem.SetProp( "Amount", CInt( pk_amount ) );
	pk_elem.SetProp( "Table", CInt( pk_table_no ) );
	pk_elem.SetProp( "Name", CStr( pk_name ) );
	pk_elem.SetProp( "Owed", pk_owed );
	UnloadDataFile( PK_CHIPS_DF );
	return 1;

endfunction

// The serials of everybody with chips at this table; 0 = at any.
function Poker_Holders( pk_table_no )

	var pk_found := array{};
	var pk_df := Poker_OpenFile( PK_CHIPS_DF );
	if( !pk_df )
		return pk_found;
	endif
	var pk_keys := pk_df.Keys();
	foreach pk_key in pk_keys
		var pk_elem := pk_df.FindElement( pk_key );
		if( pk_elem )
			if( !pk_table_no or CInt( pk_elem.GetProp( "Table" ) ) == pk_table_no )
				pk_found.append( CInt( pk_key ) );
			endif
		endif
	endforeach
	UnloadDataFile( PK_CHIPS_DF );
	return pk_found;

endfunction

// Takes gold (coins, cheques, platinum) and writes the chips down. pk_before: what they have at this table already.
// Returns 1, or 0 with nothing taken.
function Poker_Buy( who, pk_amount, pk_before, pk_table_no )

	pk_amount := CInt( pk_amount );
	if( pk_amount <= 0 )
		return 0;
	endif
	set_critical( 1 );
	var pk_paid := GoldCheque_Pay( who, pk_amount );
	if( pk_paid )
		if( !Poker_Hold( who.serial, pk_before + pk_amount, pk_table_no, who.name ) )
			pk_paid := 0;
			GoldCheque_MakeCoins( who, pk_amount );
		endif
	endif
	set_critical( 0 );
	return pk_paid;

endfunction

// Pays out everything somebody has, into the bank box; they need not be online. What doesn't fit stays written down for the next try.
// pk_table_no: only what they have at this table; 0 = wherever it is. Returns struct{ paid, left }.
function Poker_PayOut( pk_serial, pk_table_no := 0 )

	var pk_held := Poker_Held( pk_serial );
	if( !pk_held )
		return struct{ paid := 0, left := 0 };
	elseif( pk_table_no and pk_held.table != pk_table_no )
		return struct{ paid := 0, left := 0 };
	endif
	var who := SystemFindObjectBySerial( pk_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	if( !who )
		SysLog( "poker: " + pk_held.name + " (" + pk_serial + ") is gone and had " + pk_held.amount + " gold in chips" );
		Poker_Hold( pk_serial, 0, 0, "" );
		return struct{ paid := 0, left := 0 };
	endif

	var pk_left := pk_held.amount;
	set_critical( 1 );
	var pk_bank := CP_GetStorageContainerForMobile( who, CP_BANK_AREA, CP_CREATE );
	while( pk_left > 0 and pk_bank )
		var pk_pile := pk_left;
		if( pk_pile > PK_PILE )
			pk_pile := PK_PILE;
		endif
		if( !CreateItemInInventory( pk_bank, GOLDCHEQUE_COIN, pk_pile ) )
			break;
		endif
		pk_left := pk_left - pk_pile;
	endwhile
	Poker_Hold( pk_serial, pk_left, pk_held.table, pk_held.name, 1 );
	set_critical( 0 );

	var pk_paid := pk_held.amount - pk_left;
	if( who.connected )
		if( pk_paid )
			SendSysMessage( who, "Your chips are gold again: " + Poker_Commas( pk_paid ) + " is in your bank box.", 3, PK_HUE_GOOD );
		endif
		if( pk_left )
			SendSysMessage( who, "Your bank box is full. The house keeps " + Poker_Commas( pk_left ) + " gold for you: make room and talk to a dealer.", 3, PK_HUE_BAD );
		endif
	endif
	if( pk_left )
		SysLog( "poker: no room in the bank box of " + pk_held.name + " (" + pk_serial + ") for " + pk_left + " gold" );
	endif
	return struct{ paid := pk_paid, left := pk_left };

endfunction

// ---------------------------------------------------------------------------------------------------- the hand log

// Keeps the last hands of a table. pk_lines: array of text.
function Poker_LogHand( pk_table_no, pk_hand_no, pk_lines )

	var pk_df := Poker_OpenFile( PK_HANDS_DF );
	if( !pk_df )
		return 0;
	endif
	var pk_keep := Poker_Setting( "KeepHands", 50 );
	if( pk_keep < 1 )
		return 0;
	endif
	var pk_key := pk_table_no + "." + ( pk_hand_no % pk_keep );
	var pk_elem := pk_df.FindElement( pk_key );
	if( !pk_elem )
		pk_elem := pk_df.CreateElement( pk_key );
	endif
	if( !pk_elem )
		UnloadDataFile( PK_HANDS_DF );
		return 0;
	endif
	pk_elem.SetProp( "Hand", pk_hand_no );
	pk_elem.SetProp( "At", CInt( polcore().systime ) );
	pk_elem.SetProp( "Lines", pk_lines );
	UnloadDataFile( PK_HANDS_DF );
	return 1;

endfunction

// The last hands of a table, the newest first: array of struct{ hand, at, lines }.
function Poker_LoggedHands( pk_table_no )

	var pk_found := array{};
	var pk_df := Poker_OpenFile( PK_HANDS_DF );
	if( !pk_df )
		return pk_found;
	endif
	var pk_i, pk_keep := Poker_Setting( "KeepHands", 50 );
	for( pk_i := 0; pk_i < pk_keep; pk_i := pk_i + 1 )
		var pk_elem := pk_df.FindElement( pk_table_no + "." + pk_i );
		if( pk_elem )
			pk_found.append( array{ 0 - CInt( pk_elem.GetProp( "At" ) ), struct{ hand := CInt( pk_elem.GetProp( "Hand" ) ), at := CInt( pk_elem.GetProp( "At" ) ), lines := pk_elem.GetProp( "Lines" ) } } );
		endif
	endfor
	UnloadDataFile( PK_HANDS_DF );
	pk_found.sort( 1 );
	var pk_hands := array{};
	foreach pk_pair in pk_found
		pk_hands.append( pk_pair[2] );
	endforeach
	return pk_hands;

endfunction
