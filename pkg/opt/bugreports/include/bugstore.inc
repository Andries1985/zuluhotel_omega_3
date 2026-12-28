// bugstore.inc -- the saved bug reports (2026-12-27). Numbers only go up, so nothing is ever written over.
// :bugreports:reports  one element per number with the prop Report: struct{ num, serial, name, acct, realm, x, y, z, at,
//                      report, pointed, done, doneat, doneby, note }. The element "#meta" holds the last number.
// :bugreports:tell     one element per character serial with the prop Lines: what to say at the next login.
use uo;
use os;
use basic;
use util;
use cfgfile;
use datafile;

const BR_REPORTS_DF := ":bugreports:reports";
const BR_TELL_DF    := ":bugreports:tell";
const BR_META_KEY   := "#meta";

function BR_Setting( br_setting_name, br_default )

	var br_elem := FindConfigElem( ReadConfigFile( ":bugreports:settings" ), "General" );
	if( !br_elem )
		return br_default;
	endif
	var br_value := CInt( GetConfigInt( br_elem, br_setting_name ) );
	if( !br_value )
		return br_default;
	endif
	return br_value;

endfunction

function BR_Clock()

	return CInt( POLCore().systime );

endfunction

function BR_Open( br_file )

	var br_df := OpenDataFile( br_file );
	if( !br_df )
		CreateDataFile( br_file, DF_KEYTYPE_STRING );
		br_df := OpenDataFile( br_file );
	endif
	return br_df;

endfunction

// Plain letters, digits and signs only. The pointed brackets would be read as tags in the staff window.
function BR_CleanText( br_raw )

	var br_raw_text := CStr( br_raw );
	var br_clean := "";
	var br_i;
	for( br_i := 1; br_i <= Len( br_raw_text ); br_i := br_i + 1 )
		var br_letter := SubStr( br_raw_text, br_i, 1 );
		var br_code := CInt( CAsc( br_letter ) );
		if( br_letter == "<" )
			br_letter := "(";
		elseif( br_letter == ">" )
			br_letter := ")";
		elseif( br_code < 32 or br_code > 126 )
			br_letter := "?";
		endif
		br_clean := br_clean + br_letter;
	endfor
	return Trim( br_clean );

endfunction

// Every report, oldest first.
function BR_All()

	var br_list := array{};
	var br_df := BR_Open( BR_REPORTS_DF );
	if( !br_df )
		return br_list;
	endif
	var br_numbers := array{};
	var br_keys := br_df.Keys();
	foreach br_key in br_keys
		if( CInt( br_key ) > 0 )
			br_numbers.append( CInt( br_key ) );
		endif
	endforeach
	br_numbers.sort();
	foreach br_number in br_numbers
		var br_elem := br_df.FindElement( CStr( br_number ) );
		if( br_elem )
			var br_saved := br_elem.GetProp( "Report" );
			if( br_saved )
				br_list.append( br_saved );
			endif
		endif
	endforeach
	UnloadDataFile( BR_REPORTS_DF );
	return br_list;

endfunction

function BR_Get( br_number )

	var br_df := BR_Open( BR_REPORTS_DF );
	if( !br_df )
		return 0;
	endif
	var br_found := 0;
	var br_elem := br_df.FindElement( CStr( br_number ) );
	if( br_elem )
		br_found := br_elem.GetProp( "Report" );
	endif
	UnloadDataFile( BR_REPORTS_DF );
	return br_found;

endfunction

function BR_Put( br_report )

	var br_df := BR_Open( BR_REPORTS_DF );
	if( !br_df )
		return 0;
	endif
	var br_elem := br_df.FindElement( CStr( br_report.num ) );
	if( !br_elem )
		br_elem := br_df.CreateElement( CStr( br_report.num ) );
	endif
	br_elem.SetProp( "Report", br_report );
	UnloadDataFile( BR_REPORTS_DF );
	return 1;

endfunction

// Gives the report its number and saves it. Returns the number, or 0.
function BR_Add( br_report )

	set_critical( 1 );
	var br_df := BR_Open( BR_REPORTS_DF );
	if( !br_df )
		set_critical( 0 );
		return 0;
	endif
	var br_meta := br_df.FindElement( BR_META_KEY );
	if( !br_meta )
		br_meta := br_df.CreateElement( BR_META_KEY );
	endif
	var br_number := CInt( br_meta.GetProp( "Last" ) ) + 1;
	br_meta.SetProp( "Last", br_number );
	UnloadDataFile( BR_REPORTS_DF );
	br_report.num := br_number;
	var br_saved_ok := BR_Put( br_report );
	set_critical( 0 );
	if( !br_saved_ok )
		return 0;
	endif
	return br_number;

endfunction

// "" when this account may send another one, else what to tell them.
function BR_Refusal( who )

	if( who.cmdlevel )
		return "";
	endif
	var br_now := BR_Clock();
	var br_today := 0, br_last := 0;
	var br_reports := BR_All();
	foreach br_one in br_reports
		if( br_one.acct == who.acctname )
			if( br_one.at > br_last )
				br_last := br_one.at;
			endif
			if( !br_one.done and br_one.at > br_now - 86400 )
				br_today := br_today + 1;
			endif
		endif
	endforeach
	if( br_now - br_last < BR_Setting( "DelaySeconds", 60 ) )
		return "Please wait a minute before you report another bug.";
	endif
	if( br_today >= BR_Setting( "MaxPerDay", 5 ) )
		return "You already have " + br_today + " open reports from today. Please try again tomorrow.";
	endif
	return "";

endfunction

// Finished reports past their time go.
function BR_ClearOld()

	var br_limit := BR_Clock() - BR_Setting( "KeepDoneDays", 90 ) * 86400;
	var br_reports := BR_All();
	var br_df := BR_Open( BR_REPORTS_DF );
	if( !br_df )
		return 0;
	endif
	foreach br_one in br_reports
		if( br_one.done and br_one.doneat < br_limit )
			br_df.DeleteElement( CStr( br_one.num ) );
		endif
	endforeach
	UnloadDataFile( BR_REPORTS_DF );
	return 1;

endfunction

// Says it now when the character is online, else keeps it for the next login.
function BR_Tell( br_serial, br_line )

	var br_online := SystemFindObjectBySerial( br_serial );
	var br_hears := 0;
	if( br_online )
		br_hears := br_online.connected;	// a character stays in the world for a while after its player is gone
	endif
	if( br_hears )
		SendSysMessage( br_online, br_line );
		return 1;
	endif
	var br_df := BR_Open( BR_TELL_DF );
	if( !br_df )
		return 0;
	endif
	var br_elem := br_df.FindElement( CStr( br_serial ) );
	if( !br_elem )
		br_elem := br_df.CreateElement( CStr( br_serial ) );
	endif
	var br_lines := br_elem.GetProp( "Lines" );
	if( TypeOf( br_lines ) != "Array" )
		br_lines := array{};
	endif
	br_lines.append( br_line );
	br_elem.SetProp( "Lines", br_lines );
	UnloadDataFile( BR_TELL_DF );
	return 1;

endfunction

function BR_SayWaiting( who )

	var br_df := BR_Open( BR_TELL_DF );
	if( !br_df )
		return 0;
	endif
	var br_elem := br_df.FindElement( CStr( who.serial ) );
	if( br_elem )
		var br_lines := br_elem.GetProp( "Lines" );
		if( TypeOf( br_lines ) == "Array" )
			foreach br_line in br_lines
				SendSysMessage( who, br_line );
			endforeach
		endif
		br_df.DeleteElement( CStr( who.serial ) );
	endif
	UnloadDataFile( BR_TELL_DF );
	return 1;

endfunction
