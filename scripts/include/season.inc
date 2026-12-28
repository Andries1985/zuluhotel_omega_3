// season.inc -- is a season on? (2026-12-27) The seasons are in config/seasons.cfg, the staff override is the
// global property SN_Force (season name -> "on" / "off"). Real dates of the server's clock.
use uo;
use util;
use basic;
use cfgfile;

const SN_PROP_FORCE := "SN_Force";

function SN_Elem( sn_name )

	return FindConfigElem( ReadConfigFile( "::seasons" ), Lower( CStr( sn_name ) ) );

endfunction

// "10 24" -> 1024. Read digit by digit: CInt would take "09" as a broken octal number.
function SN_Number( sn_word )

	var sn_text := CStr( sn_word ), sn_value := 0;
	for sn_i := 1 to Len( sn_text )
		var sn_digit := CInt( Find( "0123456789", SubStr( sn_text, sn_i, 1 ), 1 ) );
		if( sn_digit )
			sn_value := sn_value * 10 + sn_digit - 1;
		endif
	endfor
	return sn_value;

endfunction

function SN_MonthDay( sn_elem_v, sn_key )

	var sn_words := SplitWords( CStr( GetConfigString( sn_elem_v, sn_key ) ) );
	if( sn_words.size() < 2 )
		return 0;
	endif
	return SN_Number( sn_words[1] ) * 100 + SN_Number( sn_words[2] );

endfunction

function SN_Today()

	var sn_now := CInt( POLCore().systime );
	return SN_Number( StrFormatTime( "%m", sn_now ) ) * 100 + SN_Number( StrFormatTime( "%d", sn_now ) );

endfunction

// 1 when today is between the two dates, whatever Force says.
function SN_InDates( sn_name )

	var sn_elem_v := SN_Elem( sn_name );
	if( !sn_elem_v )
		return 0;
	endif
	var sn_from := SN_MonthDay( sn_elem_v, "From" );
	var sn_to := SN_MonthDay( sn_elem_v, "To" );
	if( !sn_from or !sn_to )
		return 0;
	endif
	var sn_day := SN_Today();
	if( sn_from <= sn_to )
		return ( sn_day >= sn_from and sn_day <= sn_to ) ? 1 : 0;
	endif
	return ( sn_day >= sn_from or sn_day <= sn_to ) ? 1 : 0;

endfunction

// "auto", "on" or "off": the staff override when there is one, else the cfg.
function SN_Mode( sn_name )

	var sn_forced := GetGlobalProperty( SN_PROP_FORCE );
	if( sn_forced )
		var sn_key := Lower( CStr( sn_name ) );
		if( sn_forced.exists( sn_key ) )
			return sn_forced[sn_key];
		endif
	endif
	var sn_elem_v := SN_Elem( sn_name );
	if( !sn_elem_v )
		return "off";
	endif
	var sn_mode_v := GetConfigString( sn_elem_v, "Force" );
	if( sn_mode_v == error )
		return "auto";
	endif
	return Lower( CStr( sn_mode_v ) );

endfunction

function SN_IsOn( sn_name )

	var sn_mode_v := SN_Mode( sn_name );
	if( sn_mode_v == "on" )
		return 1;
	elseif( sn_mode_v == "off" )
		return 0;
	endif
	return SN_InDates( sn_name );

endfunction

// "auto" takes the override away, so the cfg counts again.
function SN_SetForce( sn_name, sn_mode_v )

	var sn_forced := GetGlobalProperty( SN_PROP_FORCE );
	if( !sn_forced )
		sn_forced := dictionary;
	endif
	var sn_key := Lower( CStr( sn_name ) );
	if( sn_mode_v == "auto" )
		sn_forced.erase( sn_key );
	else
		sn_forced[sn_key] := sn_mode_v;
	endif
	SetGlobalProperty( SN_PROP_FORCE, sn_forced );
	return 1;

endfunction

// The year this run of the season began, so that a season over New Year stays one season.
function SN_Tag( sn_name )

	var sn_now := CInt( POLCore().systime );
	var sn_year := SN_Number( StrFormatTime( "%Y", sn_now ) );
	var sn_elem_v := SN_Elem( sn_name );
	if( sn_elem_v )
		var sn_from := SN_MonthDay( sn_elem_v, "From" );
		var sn_to := SN_MonthDay( sn_elem_v, "To" );
		if( sn_from > sn_to and SN_Today() <= sn_to )
			sn_year := sn_year - 1;
		endif
	endif
	return sn_year;

endfunction
