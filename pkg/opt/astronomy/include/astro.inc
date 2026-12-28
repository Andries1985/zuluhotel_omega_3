// astro.inc -- the clock, the sky and the names of astronomy (2026-12-28).
//
// A constellation has a place: the part of the night (1-4), the first dial (0-24) and the second dial, counted in steps of 0.2
// (0-450, so 0.0 to 90.0). The place is also its key: "2-14-233".
//
// :astronomy:sky     one element per constellation: Stars (array of { gump, x, y }), No (its number in the book, once it has a name)
// :astronomy:names   one element per number: Key, Part, First, Second, Name, Finder, Serial, At. The element "#meta" holds the last number.
// On a character: AstroFinds (recorded constellations), AstroBook and AstroPrize (what the astronomer gave them already).
// On a chart: StarKey, and ChartName once it has a name.
use uo;
use os;
use basic;
use util;
use math;
use cfgfile;
use datafile;

include "include/clock";
include "include/objtype";
include ":achievements:include/achcount";

const AST_SKY_DF     := ":astronomy:sky";
const AST_NAMES_DF   := ":astronomy:names";
const AST_META_KEY   := "#meta";

const AST_OT_CHART      := 0x305E0;
const AST_OT_BOOK       := 0x305E1;
const AST_OT_PRIZE      := 0x305E2;

const AST_FIRST_MAX  := 24;
const AST_SECOND_MAX := 450;
const AST_NAME_MIN   := 3;
const AST_NAME_MAX   := 30;

function AST_Setting( ast_setting_name, ast_default )

	var ast_elem := FindConfigElem( ReadConfigFile( ":astronomy:settings" ), "General" );
	if( !ast_elem )
		return ast_default;
	endif
	var ast_value := GetConfigInt( ast_elem, ast_setting_name );
	if( TypeOf( ast_value ) != "Integer" )
		return ast_default;
	endif
	return ast_value;

endfunction

// ---------------------------------------------------------------------------------------------------- the clock

// The night in four parts of two hours each: 1 = 22-24, 2 = 0-2, 3 = 2-4, 4 = 4-6. 0 = daylight.
function AST_NightPart()

	var ast_slot := CInt( CInt( GetTime() ) * 12 / AST_DaySeconds() );	// 0-11, two hours each
	case( ast_slot )
		11:			return 1;
		0:			return 2;
		1:			return 3;
		2:			return 4;
		default:	return 0;
	endcase

endfunction

function AST_DaySeconds()

	return CInt( GetDayLength() ) * 60;

endfunction

// Real minutes until this part of the night is over; in daylight, until the first stars. At least 1.
function AST_MinutesLeft()

	var ast_day := AST_DaySeconds();
	var ast_slot_seconds := CInt( ast_day / 12 );
	var ast_now := CInt( GetTime() );
	var ast_left := ast_slot_seconds - ( ast_now % ast_slot_seconds );
	if( !AST_NightPart() )
		ast_left := 11 * ast_slot_seconds - ast_now;
	endif
	return CInt( ( ast_left + 59 ) / 60 );

endfunction

function AST_PartName( ast_part )

	case( ast_part )
		1:			return "Dusk";
		2:			return "Midnight";
		3:			return "Small hours";
		4:			return "Dawn";
		default:	return "Daylight";
	endcase

endfunction

function AST_PartHours( ast_part )

	case( ast_part )
		1:			return "22:00 to 24:00";
		2:			return "0:00 to 2:00";
		3:			return "2:00 to 4:00";
		4:			return "4:00 to 6:00";
		default:	return "6:00 to 22:00";
	endcase

endfunction

// ---------------------------------------------------------------------------------------------------- small helpers

function AST_KeyOf( ast_part, ast_first, ast_second )

	return ast_part + "-" + ast_first + "-" + ast_second;

endfunction

// The second dial as it stands on the telescope: 233 steps = "46.6".
function AST_SecondText( ast_second )

	return CInt( ast_second / 5 ) + "." + ( ( ast_second % 5 ) * 2 );

endfunction

function AST_OpenFile( ast_file )

	var ast_df := OpenDataFile( ast_file );
	if( !ast_df )
		CreateDataFile( ast_file, DF_KEYTYPE_STRING );
		ast_df := OpenDataFile( ast_file );
	endif
	return ast_df;

endfunction

// Letters, digits, spaces, ' and - only, with single spaces.
function AST_CleanName( ast_raw )

	var ast_raw_text := CStr( ast_raw );
	var ast_clean := "", ast_last := " ";
	var ast_i;
	for( ast_i := 1; ast_i <= Len( ast_raw_text ); ast_i := ast_i + 1 )
		var ast_letter := SubStr( ast_raw_text, ast_i, 1 );
		var ast_code := CInt( CAsc( ast_letter ) );
		var ast_good := 0;
		if( ast_code >= 48 and ast_code <= 57 )
			ast_good := 1;
		elseif( ast_code >= 65 and ast_code <= 90 )
			ast_good := 1;
		elseif( ast_code >= 97 and ast_code <= 122 )
			ast_good := 1;
		elseif( ast_code == 39 or ast_code == 45 )
			ast_good := 1;
		elseif( ast_code == 32 and ast_last != " " )
			ast_good := 1;
		endif
		if( ast_good )
			ast_clean := ast_clean + ast_letter;
			ast_last := ast_letter;
		endif
	endfor
	ast_clean := Trim( ast_clean );
	if( Len( ast_clean ) > AST_NAME_MAX )
		ast_clean := Trim( SubStr( ast_clean, 1, AST_NAME_MAX ) );
	endif
	return ast_clean;

endfunction

// "" when the name can be used, else what is wrong with it. ast_not is the number of a constellation that may have it already.
function AST_NameRefusal( ast_name, ast_not := 0 )

	if( Len( ast_name ) < AST_NAME_MIN )
		return "A name needs at least " + AST_NAME_MIN + " letters.";
	endif
	var ast_wanted := Lower( ast_name ), ast_taken := 0;
	var ast_df := AST_OpenFile( AST_NAMES_DF );
	if( !ast_df )
		return "The book of stars can't be opened. Please page staff.";
	endif
	var ast_keys := ast_df.Keys();
	foreach ast_key in ast_keys
		var ast_no := CInt( ast_key );
		if( ast_no > 0 and ast_no != ast_not )
			var ast_elem := ast_df.FindElement( ast_key );
			if( Lower( CStr( ast_elem.GetProp( "Name" ) ) ) == ast_wanted )
				ast_taken := 1;
				break;
			endif
		endif
	endforeach
	UnloadDataFile( AST_NAMES_DF );
	if( ast_taken )
		return "Another constellation has that name already.";
	endif
	return "";

endfunction

// Puts a new item in the pack, or at the feet when the pack is full.
function AST_Hand( who, ast_objtype )

	var ast_new := CreateItemInBackpack( who, ast_objtype, 1 );
	if( !ast_new )
		ast_new := CreateItemAtLocation( who.x, who.y, who.z, ast_objtype, 1, who.realm );
		if( ast_new )
			SendSysMessage( who, "Your backpack is full. It lies at your feet." );
		endif
	endif
	return ast_new;

endfunction

// ---------------------------------------------------------------------------------------------------- the sky

// 4 to 7 stars, at least 45 pixels apart where that fits.
function AST_NewStars()

	var ast_stars := array{};
	var ast_wanted := 4 + RandomInt( 4 );
	while( ast_stars.size() < ast_wanted )
		var ast_x := 0, ast_y := 0, ast_try := 0, ast_free := 0;
		while( !ast_free and ast_try < 20 )
			ast_try := ast_try + 1;
			ast_x := 180 + RandomInt( 260 );
			ast_y := 150 + RandomInt( 230 );
			ast_free := 1;
			foreach ast_other in ast_stars
				if( Abs( ast_other[2] - ast_x ) < 45 and Abs( ast_other[3] - ast_y ) < 45 )
					ast_free := 0;
				endif
			endforeach
		endwhile
		ast_stars.append( array{ 0x668 + RandomInt( 22 ), ast_x, ast_y } );
	endwhile
	return ast_stars;

endfunction

// A constellation there, or one without a name so near on the second dial that the two would share a glimmer.
function AST_IsCrowded( ast_df, ast_part, ast_first, ast_second )

	if( ast_df.FindElement( AST_KeyOf( ast_part, ast_first, ast_second ) ) )
		return 1;
	endif
	return AST_NamelessNear( ast_df, ast_part, ast_first, ast_second, 4 );

endfunction

// Is there one without a name within ast_steps on the second dial?
function AST_NamelessNear( ast_df, ast_part, ast_first, ast_second, ast_steps )

	var ast_i;
	for( ast_i := ast_second - ast_steps; ast_i <= ast_second + ast_steps; ast_i := ast_i + 1 )
		var ast_elem := ast_df.FindElement( AST_KeyOf( ast_part, ast_first, ast_i ) );
		if( ast_elem )
			if( !CInt( ast_elem.GetProp( "No" ) ) )
				return 1;
			endif
		endif
	endfor
	return 0;

endfunction

// Tries one random spot for a new constellation. Returns 1 when it was free. The caller unloads the file.
function AST_TrySpot( ast_part )

	var ast_stars := AST_NewStars();
	var ast_first := RandomInt( AST_FIRST_MAX + 1 ), ast_second := RandomInt( AST_SECOND_MAX + 1 );
	var ast_made := 0;
	set_critical( 1 );
	var ast_df := AST_OpenFile( AST_SKY_DF );
	if( ast_df )
		if( !AST_IsCrowded( ast_df, ast_part, ast_first, ast_second ) )
			var ast_elem := ast_df.CreateElement( AST_KeyOf( ast_part, ast_first, ast_second ) );
			if( ast_elem )
				ast_elem.SetProp( "Stars", ast_stars );
				ast_made := 1;
			endif
		endif
	endif
	set_critical( 0 );
	return ast_made;

endfunction

// A new constellation in the place of one that got a name, so the sky never runs out (2026-12-28). If no spot is found here,
// AST_MakeSky makes it at the next start.
function AST_Refill( ast_part )

	var ast_made := 0, ast_tries := 50;
	while( !ast_made and ast_tries > 0 )
		ast_tries := ast_tries - 1;
		ast_made := AST_TrySpot( ast_part );
	endwhile
	UnloadDataFile( AST_SKY_DF );
	return ast_made;

endfunction

// Makes what is missing, a few at a time so the server stays quick. Those with a name don't count. Returns how many it made.
function AST_MakeSky()

	var ast_each := CInt( AST_Setting( "Constellations", 1000 ) / 4 );
	var ast_have := array{ 0, 0, 0, 0 };
	var ast_df := AST_OpenFile( AST_SKY_DF );
	if( !ast_df )
		Print( "astronomy: the sky can't be opened: " + ast_df.errortext );
		return 0;
	endif
	var ast_keys := ast_df.Keys();
	foreach ast_key in ast_keys
		var ast_in := CInt( SubStr( ast_key, 1, 1 ) );
		if( ast_in >= 1 and ast_in <= 4 )
			var ast_elem := ast_df.FindElement( ast_key );
			if( !CInt( ast_elem.GetProp( "No" ) ) )
				ast_have[ast_in] := ast_have[ast_in] + 1;
			endif
		endif
	endforeach
	UnloadDataFile( AST_SKY_DF );

	var ast_made := 0, ast_part;
	for( ast_part := 1; ast_part <= 4; ast_part := ast_part + 1 )
		var ast_missing := ast_each - ast_have[ast_part];
		var ast_tries := ast_missing * 50;		// a very full sky ends here instead of searching on
		while( ast_missing > 0 and ast_tries > 0 )
			ast_tries := ast_tries - 1;
			if( AST_TrySpot( ast_part ) )
				ast_missing := ast_missing - 1;
				ast_made := ast_made + 1;
			endif
			if( !( ast_tries % 10 ) )
				SleepMS( 5 );
			endif
		endwhile
	endfor
	UnloadDataFile( AST_SKY_DF );
	return ast_made;

endfunction

// How many are waiting for a name.
function AST_WaitingCount()

	var ast_df := AST_OpenFile( AST_SKY_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_keys := ast_df.Keys();
	var ast_size := ast_keys.size();
	UnloadDataFile( AST_SKY_DF );
	return ast_size - AST_NamedCount();

endfunction

// One constellation: struct{ key, part, first, second, stars, num, name, finder }. num 0 = nobody has recorded it yet. 0 = no such place.
function AST_Get( ast_key )

	ast_key := CStr( ast_key );
	var ast_df := AST_OpenFile( AST_SKY_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_elem := ast_df.FindElement( ast_key );
	if( !ast_elem )
		UnloadDataFile( AST_SKY_DF );
		return 0;
	endif
	var ast_bits := SplitWords( ast_key, "-" );
	var ast_found := struct{ key := ast_key, part := CInt( ast_bits[1] ), first := CInt( ast_bits[2] ), second := CInt( ast_bits[3] ),
		stars := ast_elem.GetProp( "Stars" ), num := CInt( ast_elem.GetProp( "No" ) ), name := "", finder := "" };
	UnloadDataFile( AST_SKY_DF );
	if( ast_found.num )
		var ast_entry := AST_EntryOf( ast_found.num );
		if( ast_entry )
			ast_found.name := ast_entry.name;
			ast_found.finder := ast_entry.finder;
		endif
	endif
	return ast_found;

endfunction

// Is there one without a name within ast_steps on the second dial? The book tells where the others are.
function AST_IsNear( ast_part, ast_first, ast_second, ast_steps )

	var ast_df := AST_OpenFile( AST_SKY_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_near := AST_NamelessNear( ast_df, ast_part, ast_first, ast_second, ast_steps );
	UnloadDataFile( AST_SKY_DF );
	return ast_near;

endfunction

// ---------------------------------------------------------------------------------------------------- the names

function AST_ReadEntry( ast_elem, ast_no )

	return struct{ num := ast_no, key := CStr( ast_elem.GetProp( "Key" ) ), part := CInt( ast_elem.GetProp( "Part" ) ),
		first := CInt( ast_elem.GetProp( "First" ) ), second := CInt( ast_elem.GetProp( "Second" ) ),
		name := CStr( ast_elem.GetProp( "Name" ) ), finder := CStr( ast_elem.GetProp( "Finder" ) ),
		serial := CInt( ast_elem.GetProp( "Serial" ) ), at := CInt( ast_elem.GetProp( "At" ) ) };

endfunction

// One line of the book, or 0.
function AST_EntryOf( ast_no )

	var ast_df := AST_OpenFile( AST_NAMES_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_entry := 0;
	var ast_elem := ast_df.FindElement( CStr( ast_no ) );
	if( ast_elem )
		ast_entry := AST_ReadEntry( ast_elem, ast_no );
	endif
	UnloadDataFile( AST_NAMES_DF );
	return ast_entry;

endfunction

// The whole book, in the order the constellations were found.
function AST_AllEntries()

	var ast_list := array{};
	var ast_df := AST_OpenFile( AST_NAMES_DF );
	if( !ast_df )
		return ast_list;
	endif
	var ast_numbers := array{};
	var ast_keys := ast_df.Keys();
	foreach ast_key in ast_keys
		if( CInt( ast_key ) > 0 )
			ast_numbers.append( CInt( ast_key ) );
		endif
	endforeach
	ast_numbers.sort();
	foreach ast_no in ast_numbers
		var ast_elem := ast_df.FindElement( CStr( ast_no ) );
		if( ast_elem )
			ast_list.append( AST_ReadEntry( ast_elem, ast_no ) );
		endif
	endforeach
	UnloadDataFile( AST_NAMES_DF );
	return ast_list;

endfunction

// How many have a name.
function AST_NamedCount()

	var ast_df := AST_OpenFile( AST_NAMES_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_count := 0;
	var ast_meta := ast_df.FindElement( AST_META_KEY );
	if( ast_meta )
		ast_count := CInt( ast_meta.GetProp( "Last" ) );
	endif
	UnloadDataFile( AST_NAMES_DF );
	return ast_count;

endfunction

// Writes a constellation in the book. Returns its number; 0 when somebody was faster or it could not be saved.
function AST_Record( who, ast_key, ast_name )

	ast_key := CStr( ast_key );
	var ast_bits := SplitWords( ast_key, "-" );
	var ast_number := 0;
	set_critical( 1 );
	var ast_sky := AST_OpenFile( AST_SKY_DF );
	var ast_names := AST_OpenFile( AST_NAMES_DF );
	if( ast_sky and ast_names )
		var ast_star := ast_sky.FindElement( ast_key );
		if( ast_star )
			if( !CInt( ast_star.GetProp( "No" ) ) )
				var ast_meta := ast_names.FindElement( AST_META_KEY );
				if( !ast_meta )
					ast_meta := ast_names.CreateElement( AST_META_KEY );
				endif
				ast_number := CInt( ast_meta.GetProp( "Last" ) ) + 1;
				var ast_elem := ast_names.CreateElement( CStr( ast_number ) );
				ast_elem.SetProp( "Key", ast_key );
				ast_elem.SetProp( "Part", CInt( ast_bits[1] ) );
				ast_elem.SetProp( "First", CInt( ast_bits[2] ) );
				ast_elem.SetProp( "Second", CInt( ast_bits[3] ) );
				ast_elem.SetProp( "Name", ast_name );
				ast_elem.SetProp( "Finder", CStr( who.name ) );
				ast_elem.SetProp( "Serial", who.serial );
				ast_elem.SetProp( "At", CInt( POLCore().systime ) );
				ast_meta.SetProp( "Last", ast_number );
				ast_star.SetProp( "No", ast_number );
			endif
		endif
	endif
	UnloadDataFile( AST_SKY_DF );
	UnloadDataFile( AST_NAMES_DF );
	set_critical( 0 );
	return ast_number;

endfunction

function AST_Rename( ast_no, ast_name )

	var ast_df := AST_OpenFile( AST_NAMES_DF );
	if( !ast_df )
		return 0;
	endif
	var ast_done := 0;
	var ast_elem := ast_df.FindElement( CStr( ast_no ) );
	if( ast_elem )
		ast_elem.SetProp( "Name", ast_name );
		ast_done := 1;
	endif
	UnloadDataFile( AST_NAMES_DF );
	return ast_done;

endfunction

// ---------------------------------------------------------------------------------------------------- handing in a chart

// Takes one chart. Returns struct{ taken, words }: what the astronomer says. The chart is gone when it was taken.
function AST_HandIn( who, ast_chart )

	var ast_key := GetObjProperty( ast_chart, "StarKey" );
	if( !ast_key )
		return struct{ taken := 0, words := "There is nothing on this chart." };
	endif
	var ast_sky := AST_Get( ast_key );
	if( !ast_sky )
		return struct{ taken := 0, words := "I don't know that part of the sky." };
	endif
	if( ast_sky.num )
		return struct{ taken := 0, words := "That one is in the book already: " + ast_sky.name + ", found by " + ast_sky.finder + "." };
	endif
	var ast_name := GetObjProperty( ast_chart, "ChartName" );
	if( !ast_name )
		return struct{ taken := 0, words := "This chart has no name yet. Open it and write one on it." };
	endif
	var ast_refused := AST_NameRefusal( ast_name );
	if( ast_refused != "" )
		return struct{ taken := 0, words := ast_name + ": " + ast_refused };
	endif

	if( !ReserveItem( ast_chart ) )
		return struct{ taken := 0, words := "Somebody else has this chart in their hands." };
	endif
	var ast_number := AST_Record( who, ast_key, ast_name );
	if( !ast_number )
		ReleaseItem( ast_chart );
		return struct{ taken := 0, words := "I could not write that one in the book." };
	endif
	DestroyItem( ast_chart );
	AST_Refill( ast_sky.part );
	var ast_finds := CInt( GetObjProperty( who, "AstroFinds" ) ) + 1;
	SetObjProperty( who, "AstroFinds", ast_finds );
	ACH_Count( who, "stars.named" );
	AST_Gifts( who, ast_finds );
	return struct{ taken := 1, words := ast_name + " is number " + ast_number + " in the book of stars!" };

endfunction

// The book with the first one, the orrery with number 50.
function AST_Gifts( who, ast_finds )

	if( !GetObjProperty( who, "AstroBook" ) )
		if( AST_Hand( who, AST_OT_BOOK ) )
			SetObjProperty( who, "AstroBook", 1 );
			SendSysMessage( who, "The astronomer gives you a copy of the book of stars.", 3, 68 );
		endif
	endif
	if( ast_finds >= AST_Setting( "PrizeFinds", 50 ) and !GetObjProperty( who, "AstroPrize" ) )
		var ast_gift := AST_Hand( who, AST_OT_PRIZE );
		if( ast_gift )
			SetName( ast_gift, "orrery of " + who.name );
			SetObjProperty( who, "AstroPrize", 1 );
			SendSysMessage( who, "The astronomer gives you an orrery for your " + ast_finds + " constellations.", 3, 68 );
		endif
	endif
	return 1;

endfunction
