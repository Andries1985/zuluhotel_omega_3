// achcount.inc -- counting towards the achievements (2026-12-27).
//
//   ACH_Count( who, word, amount := 1 )   something was done: kill.orc, gather.log, craft.tailoring, tame.any
//   ACH_Visit( who, region name )         a player walked into another region
//
// The words are the block names in config/goals.cfg; a word without a goal costs one look in that file and nothing is stored.
// The counts are one property on the character (not a datafile): they are saved with the character, move with it, and there is
// nothing to open, unload or clean up. NPCs and staff are not counted.
// Call it outside critical sections: it ends one.
use uo;
use os;
use basic;
use cfgfile;

const ACH_PROP_COUNT := "AchCount";		// dictionary word -> number
const ACH_PROP_DONE  := "AchDone";		// dictionary "word|number" -> time reached
const ACH_SFX        := 0x5A;

function ACH_Eligible( who )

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

function ACH_Goal( ach_word )

	var ach_elem := FindConfigElem( ReadConfigFile( ":achievements:goals" ), ach_word );
	if( !ach_elem )
		return 0;
	endif
	return ach_elem;

endfunction

// The steps of a goal: array of struct{ amount, title }; title "" when the step gives none.
function ACH_Steps( ach_elem )

	var ach_rungs := array{};
	var ach_lines := GetConfigStringArray( ach_elem, "Step" );
	foreach ach_line in ach_lines
		var ach_cut := Find( ach_line, " ", 1 );
		var ach_title := "";
		var ach_amount := CInt( ach_line );
		if( ach_cut )
			ach_amount := CInt( SubStr( ach_line, 1, ach_cut - 1 ) );
			ach_title := Trim( SubStr( ach_line, ach_cut + 1, Len( ach_line ) - ach_cut ) );
		endif
		if( ach_title == "-" )
			ach_title := "";
		endif
		ach_rungs.append( struct{ amount := ach_amount, title := ach_title } );
	endforeach
	return ach_rungs;

endfunction

function ACH_Commas( ach_number )

	var ach_digits := CStr( CInt( ach_number ) );
	var ach_text := "";
	while( Len( ach_digits ) > 3 )
		ach_text := "," + SubStr( ach_digits, Len( ach_digits ) - 2, 3 ) + ach_text;
		ach_digits := SubStr( ach_digits, 1, Len( ach_digits ) - 3 );
	endwhile
	return ach_digits + ach_text;

endfunction

function ACH_GoalText( ach_elem, ach_amount )

	var ach_text := CStr( GetConfigString( ach_elem, "Text" ) );
	if( Find( ach_text, "#", 1 ) )
		ach_text := StrReplace( ach_text, "#", ACH_Commas( ach_amount ) );
	endif
	return ach_text;

endfunction

function ACH_Dict( who, ach_prop )

	var ach_held := GetObjProperty( who, ach_prop );
	if( TypeOf( ach_held ) != "Dictionary" )
		ach_held := dictionary;
	endif
	return ach_held;

endfunction

// ach_add 1: ach_value is added to the count. 0: the count is raised to ach_value, never lowered (numbers kept elsewhere).
function ACH_Set( who, ach_word, ach_value, ach_add )

	ach_word := Lower( ach_word );
	var ach_elem := ACH_Goal( ach_word );
	if( !ach_elem )
		return 0;
	endif
	var ach_rungs := ACH_Steps( ach_elem );
	var ach_reached := array{};

	set_critical( 1 );
	var ach_counts := ACH_Dict( who, ACH_PROP_COUNT );
	var ach_old := 0;
	if( ach_counts.exists( ach_word ) )
		ach_old := CInt( ach_counts[ach_word] );
	endif
	var ach_new := ach_value;
	if( ach_add )
		ach_new := ach_old + ach_value;
	endif
	if( ach_new <= ach_old )
		set_critical( 0 );
		return 0;
	endif
	ach_counts[ach_word] := ach_new;
	SetObjProperty( who, ACH_PROP_COUNT, ach_counts );

	var ach_done := ACH_Dict( who, ACH_PROP_DONE );
	foreach ach_step in ach_rungs
		if( ach_new >= ach_step.amount )
			var ach_key := ach_word + "|" + ach_step.amount;
			if( !ach_done.exists( ach_key ) )
				ach_done[ach_key] := CInt( POLCore().systime );
				ach_reached.append( ach_step );
			endif
		endif
	endforeach
	if( ach_reached.size() )
		SetObjProperty( who, ACH_PROP_DONE, ach_done );
	endif
	set_critical( 0 );

	if( !ach_reached.size() )
		return 1;
	endif
	foreach ach_got in ach_reached
		SendSysMessage( who, "Achievement: " + ACH_GoalText( ach_elem, ach_got.amount ) + "!", 3, 68 );
		if( ach_got.title != "" )
			SendSysMessage( who, "New title: " + ach_got.title + ". Say .goals to wear it.", 3, 68 );
		endif
	endforeach
	PlaySoundEffectPrivate( who, ACH_SFX, who );

	var ach_also := GetConfigString( ach_elem, "Also" );
	if( ach_also != error and ach_also != "" )
		ACH_Set( who, ach_also, ach_reached.size(), 1 );
	endif
	return 1;

endfunction

function ACH_Count( who, ach_word, ach_amount := 1 )

	if( !ACH_Eligible( who ) )
		return 0;
	endif
	ach_amount := CInt( ach_amount );
	if( ach_amount < 1 )
		return 0;
	endif
	return ACH_Set( who, ach_word, ach_amount, 1 );

endfunction

// A place counts once.
function ACH_Visit( who, ach_region )

	if( !ACH_Eligible( who ) )
		return 0;
	endif
	var ach_word := Lower( "place." + CStr( ach_region ) );
	if( !ACH_Goal( ach_word ) )
		return 0;
	endif
	var ach_counts := ACH_Dict( who, ACH_PROP_COUNT );
	if( ach_counts.exists( ach_word ) )
		return 0;
	endif
	return ACH_Set( who, ach_word, 1, 1 );

endfunction
