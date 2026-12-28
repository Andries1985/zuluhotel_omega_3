// recstore.inc -- the record book itself (2026-12-26).
//
// Two datafiles, both saved with the world in data/ds/records:
//   :records:book     one element per list, named "<side>|<record>", with Rows = array of struct{ serial, name, at, val, hid, role }
//                       side    "main", "role" (role players, their own lists) or "beta" (the beta legends)
//                       at      server time it happened, 0 = not known    val    the number that goes with it, 0 = none
//                       hid     1 = staff took it out of sight             role   1 = a role player, only used on the beta list
//                     and the element "meta": Paused, Filled, ClosedAt
//   :records:people   one element per character serial: the counts, the best karma and fame, and Done = the records they already have.
//                     Done is why something staff removed doesn't come back by itself. BoardMarks and BoardNames = what staff did to them
//                     on a "right now" list, which is made anew every round.
//
// Every function that changes something does it between set_critical( 1 ) and ( 0 ): several scripts write here at the same time.
// Nothing here ever leaves the server but names, dates and numbers (recpublic.inc).
use uo;
use os;
use basic;
use basicio;
use util;
use cfgfile;
use datafile;

const REC_BOOK_DF   := ":records:book";
const REC_PEOPLE_DF := ":records:people";

const REC_SIDE_MAIN := "main";
const REC_SIDE_ROLE := "role";
const REC_SIDE_BETA := "beta";

const REC_TELL_FONT := 0;
const REC_TELL_HUE  := 2038;	// the colour .showclasse always announced the firsts in

function Rec_Open( rc_name )

	var rc_df := OpenDataFile( rc_name );
	if( !rc_df )
		CreateDataFile( rc_name, DF_KEYTYPE_STRING );
		rc_df := OpenDataFile( rc_name );
	endif
	if( !rc_df )
		Print( "[Records] Could not open " + rc_name );
		return 0;
	endif
	return rc_df;

endfunction

function Rec_Setting( rc_name, rc_default )

	var rc_elem := FindConfigElem( ReadConfigFile( ":records:settings" ), "General" );
	if( !rc_elem )
		return rc_default;
	endif
	var rc_value := GetConfigInt( rc_elem, rc_name );
	if( !rc_value )
		return rc_default;
	endif
	return CInt( rc_value );

endfunction

function Rec_SettingList( rc_name )

	var rc_elem := FindConfigElem( ReadConfigFile( ":records:settings" ), "General" );
	if( !rc_elem )
		return array{};
	endif
	var rc_list := GetConfigIntArray( rc_elem, rc_name );
	if( TypeOf( rc_list ) != "Array" )
		return array{};
	endif
	return rc_list;

endfunction

function Rec_Now()

	return CInt( polcore().systime );

endfunction

// "2026-12-26", or "" when the day isn't known.
function Rec_Day( rc_at )

	rc_at := CInt( rc_at );
	if( !rc_at )
		return "";
	endif
	return StrFormatTime( "%Y-%m-%d", rc_at );

endfunction

function Rec_Commas( rc_number )

	rc_number := CInt( rc_number );
	var rc_minus := "";
	if( rc_number < 0 )
		rc_minus := "-";
		rc_number := 0 - rc_number;
	endif
	var rc_digits := CStr( rc_number );
	var rc_text := "";
	while( Len( rc_digits ) > 3 )
		rc_text := "," + SubStr( rc_digits, Len( rc_digits ) - 2, 3 ) + rc_text;
		rc_digits := SubStr( rc_digits, 1, Len( rc_digits ) - 3 );
	endwhile
	return rc_minus + rc_digits + rc_text;

endfunction

// "the Dark Father" -> "The Dark Father"
function Rec_Capital( rc_text )

	if( Len( rc_text ) < 2 )
		return Upper( rc_text );
	endif
	return Upper( SubStr( rc_text, 1, 1 ) ) + SubStr( rc_text, 2, Len( rc_text ) - 1 );

endfunction

// ---------------------------------------------------------------------------------------------------- who counts

// A player character, not staff.
function Rec_Counts( who )

	if( !who )
		return 0;
	endif
	if( who.IsA( POLCLASS_NPC ) )
		return 0;
	endif
	if( who.cmdlevel )
		return 0;
	endif
	return 1;

endfunction

// The player behind a serial, online or not; a pet, summon or hireling stands for its master. 0 = nobody who counts.
function Rec_Player( rc_serial )

	rc_serial := CInt( rc_serial );
	if( !rc_serial )
		return 0;
	endif
	var rc_who := SystemFindObjectBySerial( rc_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	if( !rc_who )
		return 0;
	endif
	if( rc_who.IsA( POLCLASS_NPC ) )
		var rc_master := CInt( GetObjProperty( rc_who, "master" ) );
		if( !rc_master )
			return 0;
		endif
		rc_who := SystemFindObjectBySerial( rc_master, SYSFIND_SEARCH_OFFLINE_MOBILES );
	endif
	if( !Rec_Counts( rc_who ) )
		return 0;
	endif
	return rc_who;

endfunction

// The character's own name: Incognito and the shape spells keep it in a property while they last.
function Rec_NameOf( who )

	var rc_real := GetObjProperty( who, "realname" );
	if( rc_real )
		return CStr( rc_real );
	endif
	rc_real := GetObjProperty( who, "tn" );
	if( rc_real )
		return CStr( rc_real );
	endif
	return CStr( who.name );

endfunction

// Did staff take this character out of sight everywhere? Then the shard isn't told about them either.
function Rec_Hidden( who )

	return CInt( Rec_PersonProp( who.serial, "Hide" ) );

endfunction

function Rec_SideOf( who )

	if( GetObjProperty( who, "IsRPer" ) )
		return REC_SIDE_ROLE;
	endif
	return REC_SIDE_MAIN;

endfunction

// ---------------------------------------------------------------------------------------------------- the state of the book

function Rec_Meta( rc_prop )

	var rc_value := 0;
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_elem := rc_df.FindElement( "meta" );
		if( rc_elem )
			rc_value := CInt( rc_elem.GetProp( rc_prop ) );
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	return rc_value;

endfunction

function Rec_SetMeta( rc_prop, rc_value )

	var rc_df := Rec_Open( REC_BOOK_DF );
	if( !rc_df )
		return 0;
	endif
	var rc_elem := rc_df.FindElement( "meta" );
	if( !rc_elem )
		rc_elem := rc_df.CreateElement( "meta" );
	endif
	rc_elem.SetProp( rc_prop, rc_value );
	UnloadDataFile( REC_BOOK_DF );
	return 1;

endfunction

// Nothing is recorded between "Close the beta book" and "Open the book" in .recordsadmin, nor before the keeper has gone past every
// character once (Filled): until then nobody can say what is new.
function Rec_IsOpen()

	if( Rec_Meta( "Paused" ) )
		return 0;
	endif
	return Rec_Meta( "Filled" );

endfunction

// At most one message per list in TellSeconds, for the lists that change hands all the time.
function Rec_MayTell( rc_id )

	var rc_prop := "Told." + rc_id;
	if( Rec_Now() - Rec_Meta( rc_prop ) < Rec_Setting( "TellSeconds", 3600 ) )
		return 0;
	endif
	Rec_SetMeta( rc_prop, Rec_Now() );
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------------- reading a list

function Rec_Key( rc_side, rc_id )

	return rc_side + "|" + rc_id;

endfunction

function Rec_RowsOf( rc_elem )

	if( !rc_elem )
		return array{};
	endif
	var rc_rows := rc_elem.GetProp( "Rows" );
	if( TypeOf( rc_rows ) != "Array" )
		return array{};
	endif
	return rc_rows;

endfunction

function Rec_Rows( rc_side, rc_id )

	var rc_df := Rec_Open( REC_BOOK_DF );
	if( !rc_df )
		return array{};
	endif
	var rc_rows := Rec_RowsOf( rc_df.FindElement( Rec_Key( rc_side, rc_id ) ) );
	UnloadDataFile( REC_BOOK_DF );
	return rc_rows;

endfunction

function Rec_NewRow( rc_serial, rc_name, rc_at, rc_val, rc_hid := 0 )

	return struct{ "serial" := CInt( rc_serial ), "name" := CStr( rc_name ), "at" := CInt( rc_at ), "val" := CInt( rc_val ), "hid" := CInt( rc_hid ), "role" := 0 };

endfunction

// ---------------------------------------------------------------------------------------------------- one character's own page

function Rec_PersonProp( rc_serial, rc_prop )

	var rc_value := 0;
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( rc_df )
		var rc_elem := rc_df.FindElement( CStr( CInt( rc_serial ) ) );
		if( rc_elem )
			rc_value := rc_elem.GetProp( rc_prop );
			if( !rc_value )
				rc_value := 0;
			endif
		endif
		UnloadDataFile( REC_PEOPLE_DF );
	endif
	return rc_value;

endfunction

// The caller has the file open and is in a critical section.
function Rec_PersonElem( byref rc_df, rc_serial )

	var rc_key := CStr( CInt( rc_serial ) );
	var rc_elem := rc_df.FindElement( rc_key );
	if( !rc_elem )
		rc_elem := rc_df.CreateElement( rc_key );
		rc_elem.SetProp( "Seen", Rec_Now() );
	endif
	return rc_elem;

endfunction

// rc_props: dictionary property -> value
function Rec_SetPerson( rc_serial, rc_props )

	set_critical( 1 );
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( rc_df )
		var rc_elem := Rec_PersonElem( rc_df, rc_serial );
		var rc_names := rc_props.keys();
		foreach rc_prop in rc_names
			rc_elem.SetProp( rc_prop, rc_props[rc_prop] );
		endforeach
		UnloadDataFile( REC_PEOPLE_DF );
	endif
	set_critical( 0 );

endfunction

function Rec_CountOne( who, rc_prop )

	set_critical( 1 );
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( rc_df )
		var rc_elem := Rec_PersonElem( rc_df, who.serial );
		if( !rc_elem.GetProp( "Name" ) )	// a changed name is left to Rec_CheckPerson, which corrects the old entries too
			rc_elem.SetProp( "Name", Rec_NameOf( who ) );
			rc_elem.SetProp( "Side", Rec_SideOf( who ) );
		endif
		rc_elem.SetProp( rc_prop, CInt( rc_elem.GetProp( rc_prop ) ) + 1 );
		UnloadDataFile( REC_PEOPLE_DF );
	endif
	set_critical( 0 );

endfunction

// Does this character have the record already? (Also when staff removed it from the list.)
function Rec_HasDone( rc_serial, rc_id )

	var rc_done := Rec_PersonProp( rc_serial, "Done" );
	if( TypeOf( rc_done ) != "Dictionary" )
		return 0;
	endif
	return rc_done.exists( rc_id );

endfunction

function Rec_MarkDone( rc_serial, rc_id )

	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( !rc_df )
		return 0;
	endif
	var rc_elem := Rec_PersonElem( rc_df, rc_serial );
	var rc_done := rc_elem.GetProp( "Done" );
	if( TypeOf( rc_done ) != "Dictionary" )
		rc_done := dictionary;
	endif
	rc_done[rc_id] := 1;
	rc_elem.SetProp( "Done", rc_done );
	UnloadDataFile( REC_PEOPLE_DF );
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------------- adding

// Puts a character on a list that keeps everybody, or takes the only place of a first (rc_most 1).
// Returns the place, or 0 when they were on it, had it before, or it is taken. rc_at 0 = the day isn't known.
// rc_count 1: the row's number counts how often; somebody already on the list gets one more and 0 comes back.
function Rec_Add( who, rc_id, rc_most := 0, rc_count := 0, rc_at := -1 )

	var rc_serial := who.serial;
	var rc_name := Rec_NameOf( who );
	var rc_side := Rec_SideOf( who );
	if( rc_at < 0 )
		rc_at := Rec_Now();
	endif
	var rc_had := Rec_HasDone( rc_serial, rc_id );
	if( rc_had and !rc_count )
		return 0;
	endif
	var rc_hide := CInt( Rec_PersonProp( rc_serial, "Hide" ) );
	var rc_filling := !Rec_Meta( "Filled" );

	var rc_place := 0;
	set_critical( 1 );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_key := Rec_Key( rc_side, rc_id );
		// somebody who became a role player keeps their old place, and its count, on the list where they earned it
		if( rc_had )
			foreach rc_try in ( array{ REC_SIDE_MAIN, REC_SIDE_ROLE } )
				var rc_try_rows := Rec_RowsOf( rc_df.FindElement( Rec_Key( rc_try, rc_id ) ) );
				foreach rc_row in rc_try_rows
					if( rc_row.serial == rc_serial )
						rc_key := Rec_Key( rc_try, rc_id );
					endif
				endforeach
			endforeach
		endif
		var rc_elem := rc_df.FindElement( rc_key );
		if( !rc_elem )
			rc_elem := rc_df.CreateElement( rc_key );
		endif
		var rc_rows := Rec_RowsOf( rc_elem );
		var rc_i, rc_found := 0;
		for( rc_i := 1; rc_i <= rc_rows.size(); rc_i := rc_i + 1 )
			if( rc_rows[rc_i].serial == rc_serial )
				rc_found := rc_i;
			elseif( rc_filling and !rc_rows[rc_i].serial and Lower( rc_rows[rc_i].name ) == Lower( rc_name ) )
				rc_found := rc_i;	// a name from before the book (Rec_OldFirsts): now we know who it is. Only in the first round: later the name can be somebody else's
				rc_rows[rc_i].serial := rc_serial;
			endif
		endfor
		if( rc_found )
			if( rc_count )
				rc_rows[rc_found].val := rc_rows[rc_found].val + 1;
			endif
			rc_elem.SetProp( "Rows", rc_rows );
			Rec_MarkDone( rc_serial, rc_id );
		elseif( !rc_had )
			if( !rc_most or rc_rows.size() < rc_most )
				rc_rows.append( Rec_NewRow( rc_serial, rc_name, rc_at, rc_count, rc_hide ) );
				rc_elem.SetProp( "Rows", rc_rows );
				Rec_MarkDone( rc_serial, rc_id );
				rc_place := rc_rows.size();
			endif
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );
	return rc_place;

endfunction

// Is a better than b? rc_low: the lowest number wins (worst karma).
function Rec_Beats( rc_a, rc_b, rc_low )

	if( rc_low )
		return rc_a < rc_b;
	endif
	return rc_a > rc_b;

endfunction

// Puts a row where its number belongs; behind equal numbers, so whoever got there first stays ahead.
function Rec_InsertRow( byref rc_rows, rc_row, rc_low )

	var rc_i, rc_at_place := rc_rows.size() + 1;
	for( rc_i := 1; rc_i <= rc_rows.size(); rc_i := rc_i + 1 )
		if( Rec_Beats( rc_row.val, rc_rows[rc_i].val, rc_low ) )
			rc_at_place := rc_i;
			break;
		endif
	endfor
	rc_rows.insert( rc_at_place, rc_row );
	return rc_at_place;

endfunction

// A record people can beat: the best rows, one per character. Returns struct{ place, before }: place 0 = not good enough; before = the row
// that led until now, 0 when nobody did.
function Rec_Best( who, rc_id, rc_val, rc_low := 0 )

	var rc_result := struct{ "place" := 0, "before" := 0 };
	var rc_most := Rec_Setting( "Places", 10 );
	var rc_serial := who.serial;
	var rc_side := Rec_SideOf( who );
	var rc_row := Rec_NewRow( rc_serial, Rec_NameOf( who ), Rec_Now(), rc_val, CInt( Rec_PersonProp( rc_serial, "Hide" ) ) );

	set_critical( 1 );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_key := Rec_Key( rc_side, rc_id );
		var rc_elem := rc_df.FindElement( rc_key );
		if( !rc_elem )
			rc_elem := rc_df.CreateElement( rc_key );
		endif
		var rc_rows := Rec_RowsOf( rc_elem );
		if( rc_rows.size() )
			rc_result.before := rc_rows[1];
		endif
		var rc_i, rc_mine := 0;
		for( rc_i := 1; rc_i <= rc_rows.size(); rc_i := rc_i + 1 )
			if( rc_rows[rc_i].serial == rc_serial )
				rc_mine := rc_i;
			endif
		endfor
		var rc_better := 1;
		if( rc_mine )
			rc_better := Rec_Beats( rc_row.val, rc_rows[rc_mine].val, rc_low );
			if( rc_better )
				rc_row.hid := rc_rows[rc_mine].hid;
				rc_rows.erase( rc_mine );
			endif
		endif
		if( rc_better )
			rc_result.place := Rec_InsertRow( rc_rows, rc_row, rc_low );
			while( rc_rows.size() > rc_most )
				rc_rows.erase( rc_rows.size() );
			endwhile
			if( rc_result.place > rc_rows.size() )
				rc_result.place := 0;
			endif
			rc_elem.SetProp( "Rows", rc_rows );
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );
	return rc_result;

endfunction

// ---------------------------------------------------------------------------------------------------- telling the shard

function Rec_Tell( rc_text )

	Broadcast( rc_text, REC_TELL_FONT, REC_TELL_HUE );
	Print( "[Records] " + rc_text );

endfunction

function Rec_SideWords( rc_side )

	if( rc_side == REC_SIDE_ROLE )
		return " among the role players";
	endif
	return "";

endfunction

// ---------------------------------------------------------------------------------------------------- staff

function Rec_SameRow( rc_a, rc_b )

	if( rc_a.serial != rc_b.serial )
		return 0;
	endif
	if( rc_a.at != rc_b.at )
		return 0;
	endif
	return rc_a.name == rc_b.name;

endfunction

// rc_what: "hide", "show", "remove" or "name" (rc_name = the new one). The row is looked up again: the list can have moved on while the
// window was open. Returns 1 when it was found.
function Rec_EditRow( rc_side, rc_id, rc_row, rc_what, rc_name := "" )

	var rc_ok := 0;
	set_critical( 1 );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_elem := rc_df.FindElement( Rec_Key( rc_side, rc_id ) );
		var rc_rows := Rec_RowsOf( rc_elem );
		var rc_i;
		for( rc_i := rc_rows.size(); rc_i >= 1; rc_i := rc_i - 1 )
			if( !rc_ok and Rec_SameRow( rc_rows[rc_i], rc_row ) )
				rc_ok := 1;
				case( rc_what )
					"hide":		rc_rows[rc_i].hid := 1;
					"show":		rc_rows[rc_i].hid := 0;
					"name":		rc_rows[rc_i].name := rc_name;
					"remove":	rc_rows.erase( rc_i );
				endcase
			endif
		endfor
		if( rc_ok )
			rc_elem.SetProp( "Rows", rc_rows );
		endif
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );
	if( rc_ok and rc_side != REC_SIDE_BETA and SubStr( rc_id, 1, 5 ) == "live." )
		Rec_MarkBoard( rc_row.serial, rc_id, rc_what, rc_name );
	endif
	return rc_ok;

endfunction

// The "right now" lists are made anew every round, so what staff did to a row there is kept with the character.
function Rec_MarkBoard( rc_serial, rc_id, rc_what, rc_name )

	var rc_prop := "BoardMarks", rc_value := rc_what;
	if( rc_what == "name" )
		rc_prop := "BoardNames";
		rc_value := rc_name;
	endif
	var rc_notes := Rec_PersonProp( rc_serial, rc_prop );
	if( TypeOf( rc_notes ) != "Dictionary" )
		rc_notes := dictionary;
	endif
	rc_notes[rc_id] := rc_value;
	var rc_props := dictionary;
	rc_props[rc_prop] := rc_notes;
	Rec_SetPerson( rc_serial, rc_props );

endfunction

// Changes every row of one character: a new name, or in or out of sight everywhere. Returns how many rows changed.
function Rec_EditPerson( rc_serial, rc_what, rc_name := "" )

	var rc_changed := 0;
	rc_serial := CInt( rc_serial );
	if( !rc_serial )
		return 0;
	endif
	set_critical( 1 );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		var rc_keys := rc_df.Keys();
		foreach rc_key in rc_keys
			var rc_elem := rc_df.FindElement( rc_key );
			var rc_rows := Rec_RowsOf( rc_elem );
			var rc_touched := 0, rc_i;
			for( rc_i := 1; rc_i <= rc_rows.size(); rc_i := rc_i + 1 )
				if( rc_rows[rc_i].serial == rc_serial )
					rc_touched := rc_touched + 1;
					case( rc_what )
						"hide":	rc_rows[rc_i].hid := 1;
						"show":	rc_rows[rc_i].hid := 0;
						"name":	rc_rows[rc_i].name := rc_name;
					endcase
				endif
			endfor
			if( rc_touched )
				rc_elem.SetProp( "Rows", rc_rows );
				rc_changed := rc_changed + rc_touched;
			endif
		endforeach
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );

	var rc_props := dictionary;
	if( rc_what == "name" )
		rc_props["BoardNames"] := dictionary;	// a new name replaces one staff corrected
	else
		// hidden or shown everywhere counts for the "right now" lists too; a removal there stays
		var rc_marks := Rec_PersonProp( rc_serial, "BoardMarks" );
		if( TypeOf( rc_marks ) != "Dictionary" )
			rc_marks := dictionary;
		endif
		var rc_ids := rc_marks.keys();
		foreach rc_id in rc_ids
			if( rc_marks[rc_id] != "remove" )
				rc_marks.erase( rc_id );
			endif
		endforeach
		rc_props["BoardMarks"] := rc_marks;
		if( rc_what == "hide" )
			rc_props["Hide"] := 1;
		else
			rc_props["Hide"] := 0;
		endif
	endif
	Rec_SetPerson( rc_serial, rc_props );
	return rc_changed;

endfunction

function Rec_ForgetPeople()

	set_critical( 1 );
	var rc_df := Rec_Open( REC_PEOPLE_DF );
	if( rc_df )
		var rc_keys := rc_df.Keys();
		foreach rc_key in rc_keys
			rc_df.DeleteElement( rc_key );
		endforeach
		UnloadDataFile( REC_PEOPLE_DF );
	endif
	set_critical( 0 );

endfunction

// "Close the beta book": every list goes to the beta legends, the role players' with a mark, and the book is empty and shut until
// Rec_OpenBook. The serials are dropped: a new world hands the same numbers to other characters. Returns how many entries moved.
function Rec_CloseBook()

	var rc_moved := 0;
	set_critical( 1 );
	Rec_SetMeta( "Paused", 1 );
	Rec_SetMeta( "ClosedAt", Rec_Now() );
	var rc_df := Rec_Open( REC_BOOK_DF );
	if( rc_df )
		foreach rc_side in ( array{ REC_SIDE_MAIN, REC_SIDE_ROLE } )
			var rc_front := rc_side + "|";
			var rc_keys := rc_df.Keys();
			foreach rc_key in rc_keys
				if( SubStr( rc_key, 1, Len( rc_front ) ) == rc_front )
					var rc_id := SubStr( rc_key, Len( rc_front ) + 1, Len( rc_key ) - Len( rc_front ) );
					var rc_rows := Rec_RowsOf( rc_df.FindElement( rc_key ) );
					var rc_beta_key := Rec_Key( REC_SIDE_BETA, rc_id );
					var rc_beta := rc_df.FindElement( rc_beta_key );
					if( !rc_beta )
						rc_beta := rc_df.CreateElement( rc_beta_key );
					endif
					var rc_beta_rows := Rec_RowsOf( rc_beta );
					var rc_by_number := ( SubStr( rc_id, 1, 5 ) == "best." or SubStr( rc_id, 1, 5 ) == "live." );
					foreach rc_row in rc_rows
						rc_row.serial := 0;
						if( rc_side == REC_SIDE_ROLE )
							rc_row.role := 1;
						endif
						if( rc_by_number )
							Rec_InsertRow( rc_beta_rows, rc_row, Rec_IsLowest( rc_id ) );
						else
							// lists in order of time: in behind everybody who was as early or earlier
							var rc_i, rc_to := rc_beta_rows.size() + 1;
							for( rc_i := rc_beta_rows.size(); rc_i >= 1; rc_i := rc_i - 1 )
								if( rc_beta_rows[rc_i].at > rc_row.at )
									rc_to := rc_i;
								endif
							endfor
							rc_beta_rows.insert( rc_to, rc_row );
						endif
						rc_moved := rc_moved + 1;
					endforeach
					rc_beta.SetProp( "Rows", rc_beta_rows );
					rc_df.DeleteElement( rc_key );
				endif
			endforeach
		endforeach
		UnloadDataFile( REC_BOOK_DF );
	endif
	set_critical( 0 );
	Rec_ForgetPeople();
	return rc_moved;

endfunction

// "Open the book" on launch day. The keeper then looks at every character once without telling the shard; on a new world that is nobody.
function Rec_OpenBook()

	Rec_ForgetPeople();
	Rec_SetMeta( "Filled", 0 );
	Rec_SetMeta( "Paused", 0 );
	return 1;

endfunction

// The records where the lowest number wins.
function Rec_IsLowest( rc_id )

	return ( rc_id == "best.evil" or rc_id == "live.evil" );

endfunction
