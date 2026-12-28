// pokertable.inc -- placing and finding the tables (2026-12-28).
//
// The global property PokerTables: array of struct{ no, kind, main (the serial of the first piece), serials, x, y, z, realm }.
// Everything of a table carries the CProp PokerTable (its number), a chair also PokerSeat. The first piece keeps PokerHandNo, and
// "#PokerPid" while its game runs.
use uo;
use os;
use basic;
use cfgfile;

const PK_TABLES_PROP := "PokerTables";
const PK_OT_TABLE    := 0x305E6;
const PK_OT_CHAIR    := 0x305E7;
const PK_OT_THING    := 0x305E8;
const PK_DEALER_NPC  := ":poker:pokerdealer";
const PK_PID_PROP    := "#PokerPid";

// The settings of a kind of table (config/tables.cfg), or 0.
function Poker_Kind( pk_word )

	var pk_elem := FindConfigElem( ReadConfigFile( ":poker:tables" ), Lower( CStr( pk_word ) ) );
	if( !pk_elem )
		return 0;
	endif
	return struct{ word := Lower( CStr( pk_word ) ), name := GetConfigString( pk_elem, "Name" ), dealer := GetConfigString( pk_elem, "Dealer" ),
		small := GetConfigInt( pk_elem, "SmallBlind" ), big := GetConfigInt( pk_elem, "BigBlind" ), least := GetConfigInt( pk_elem, "BringMin" ),
		most := GetConfigInt( pk_elem, "BringMax" ), hue := GetConfigInt( pk_elem, "Hue" ) };

endfunction

function Poker_Tables()

	var pk_list := GetGlobalProperty( PK_TABLES_PROP );
	if( TypeOf( pk_list ) != "Array" )
		return array{};
	endif
	return pk_list;

endfunction

function Poker_TableByNo( pk_no )

	var pk_list := Poker_Tables();
	foreach pk_table in pk_list
		if( pk_table.no == pk_no )
			return pk_table;
		endif
	endforeach
	return 0;

endfunction

function Poker_MainPiece( pk_table )

	return SystemFindObjectBySerial( pk_table.main );

endfunction

// The game that runs at this table: its process, or 0.
function Poker_GameOf( pk_table )

	var pk_main := Poker_MainPiece( pk_table );
	if( !pk_main )
		return 0;
	endif
	var pk_pid := CInt( GetObjProperty( pk_main, PK_PID_PROP ) );
	if( !pk_pid )
		return 0;
	endif
	var pk_proc := GetProcess( pk_pid );
	if( !pk_proc or pk_proc.errortext )
		return 0;
	endif
	return pk_proc;

endfunction

// The same, and starts one when there is none.
function Poker_StartGame( pk_table )

	set_critical( 1 );
	var pk_proc := Poker_GameOf( pk_table );
	if( !pk_proc )
		var pk_main := Poker_MainPiece( pk_table );
		if( pk_main )
			pk_proc := Start_Script( ":poker:table", array{ pk_table.no } );
			if( pk_proc )
				SetObjProperty( pk_main, PK_PID_PROP, pk_proc.pid );
			endif
		endif
	endif
	set_critical( 0 );
	return pk_proc;

endfunction

function Poker_RoomElem( pk_name )

	return FindConfigElem( ReadConfigFile( ":poker:room" ), pk_name );

endfunction

function Poker_Numbers( pk_line )

	var pk_numbers := array{}, pk_words := SplitWords( CStr( pk_line ) );
	foreach pk_word in pk_words
		pk_numbers.append( CInt( pk_word ) );
	endforeach
	return pk_numbers;

endfunction

// Puts one thing of a table down and writes its serial in the list. Returns it, or 0.
function Poker_PutDown( byref pk_table, pk_objtype, pk_picture, pk_east, pk_south, pk_up, pk_hue := 0 )

	var pk_item := CreateItemAtLocation( pk_table.x + pk_east, pk_table.y + pk_south, pk_table.z + pk_up, pk_objtype, 1, pk_table.realm );
	if( !pk_item )
		Print( "poker: could not place " + Hex( pk_picture ) + ": " + pk_item.errortext );
		return 0;
	endif
	pk_item.graphic := pk_picture;
	pk_item.color := pk_hue;
	pk_item.movable := 0;
	pk_item.decayat := 0;
	SetObjProperty( pk_item, "PokerTable", pk_table.no );
	pk_table.serials.append( pk_item.serial );
	return pk_item;

endfunction

// A new table with its north-west tile there. Returns it, or 0.
function Poker_PlaceTable( pk_word, pk_x, pk_y, pk_z, pk_realm )

	var pk_kind := Poker_Kind( pk_word );
	if( !pk_kind )
		return 0;
	endif
	var pk_no := 1;
	while( Poker_TableByNo( pk_no ) )
		pk_no := pk_no + 1;
	endwhile
	var pk_table := struct{ no := pk_no, kind := pk_kind.word, main := 0, serials := array{}, x := pk_x, y := pk_y, z := pk_z, realm := pk_realm };

	var pk_lines := GetConfigStringArray( Poker_RoomElem( "Table" ), "Piece" );
	foreach pk_line in pk_lines
		var pk_bits := Poker_Numbers( pk_line );
		var pk_piece := Poker_PutDown( pk_table, PK_OT_TABLE, pk_bits[1], pk_bits[2], pk_bits[3], pk_bits[4], pk_kind.hue );
		if( pk_piece )
			SetName( pk_piece, "poker table, blinds " + pk_kind.small + " / " + pk_kind.big );
			if( !pk_table.main )
				pk_table.main := pk_piece.serial;
			endif
		endif
	endforeach
	pk_lines := GetConfigStringArray( Poker_RoomElem( "Chairs" ), "Chair" );
	foreach pk_line in pk_lines
		var pk_bits := Poker_Numbers( pk_line );
		var pk_chair := Poker_PutDown( pk_table, PK_OT_CHAIR, pk_bits[2], pk_bits[3], pk_bits[4], 0 );
		if( pk_chair )
			SetObjProperty( pk_chair, "PokerSeat", pk_bits[1] );
		endif
	endforeach

	var pk_things := Poker_RoomElem( "Things" );
	var pk_deck := Poker_Numbers( GetConfigString( pk_things, "Deck" ) );
	var pk_deck_item := Poker_PutDown( pk_table, PK_OT_THING, pk_deck[1], pk_deck[2], pk_deck[3], pk_deck[4] );
	if( pk_deck_item )
		SetName( pk_deck_item, "a deck of cards" );
	endif
	var pk_pot := Poker_Numbers( GetConfigString( pk_things, "Pot" ) );
	var pk_pile := Poker_PutDown( pk_table, PK_OT_THING, Poker_PileFor( 1, 1 ), pk_pot[1], pk_pot[2], pk_pot[3] );
	if( pk_pile )
		SetObjProperty( pk_pile, "PokerPot", 1 );
		pk_pile.invisible := 1;
	endif

	var pk_spot := Poker_Numbers( GetConfigString( pk_things, "Dealer" ) );
	var pk_npc := CreateNpcFromTemplate( PK_DEALER_NPC, pk_x + pk_spot[1], pk_y + pk_spot[2], pk_z, 0, pk_realm, 1 );
	if( pk_npc )
		SetName( pk_npc, pk_kind.dealer );
		pk_npc.facing := pk_spot[3];
		SetObjProperty( pk_npc, "PokerTable", pk_no );
		pk_table.serials.append( pk_npc.serial );
	else
		Print( "poker: could not create the dealer: " + pk_npc.errortext );
	endif

	var pk_list := Poker_Tables();
	pk_list.append( pk_table );
	SetGlobalProperty( PK_TABLES_PROP, pk_list );
	return pk_table;

endfunction

// Takes a table away. Its game must have been closed before.
function Poker_RemoveTable( pk_no )

	var pk_table := Poker_TableByNo( pk_no );
	if( !pk_table )
		return 0;
	endif
	var pk_serials := pk_table.serials;
	foreach pk_serial in pk_serials
		var pk_thing := SystemFindObjectBySerial( pk_serial );
		if( pk_thing )
			if( pk_thing.isa( POLCLASS_NPC ) )
				SetObjProperty( pk_thing, "guardkill", 1 );
				RevokePrivilege( pk_thing, "invul" );
				pk_thing.kill();
			else
				DestroyItem( pk_thing );
			endif
		endif
	endforeach
	var pk_rest := array{}, pk_list := Poker_Tables();
	foreach pk_other in pk_list
		if( pk_other.no != pk_no )
			pk_rest.append( pk_other );
		endif
	endforeach
	SetGlobalProperty( PK_TABLES_PROP, pk_rest );
	return 1;

endfunction

// The first thing of a table with this CProp, or 0.
function Poker_ThingWith( pk_table, pk_prop, pk_value := 1 )

	var pk_serials := pk_table.serials;
	foreach pk_serial in pk_serials
		var pk_thing := SystemFindObjectBySerial( pk_serial );
		if( pk_thing )
			if( CInt( GetObjProperty( pk_thing, pk_prop ) ) == pk_value )
				return pk_thing;
			endif
		endif
	endforeach
	return 0;

endfunction

// The picture of the chips for a pot, or 0 for an empty one.
function Poker_PileFor( pk_pot, pk_big )

	if( pk_pot <= 0 )
		return 0;
	endif
	var pk_things := Poker_RoomElem( "Things" );
	var pk_piles := Poker_Numbers( GetConfigString( pk_things, "Pile" ) );
	var pk_from := Poker_Numbers( GetConfigString( pk_things, "PileAt" ) );
	var pk_picture := pk_piles[1], pk_i;
	for( pk_i := 1; pk_i <= pk_piles.size(); pk_i := pk_i + 1 )
		if( pk_pot >= pk_from[pk_i] * pk_big )
			pk_picture := pk_piles[pk_i];
		endif
	endfor
	return pk_picture;

endfunction

// How far somebody is from the middle of the table; 999 on another map.
function Poker_FarFrom( pk_table, who )

	if( who.realm != pk_table.realm )
		return 999;
	endif
	return CoordinateDistance( who.x, who.y, pk_table.x + 1, pk_table.y );

endfunction
