// queststanding.inc -- a player's standing in the two Broodkin wars (2026-12-15): red against black Solen, Terathans against Ophidians.
//
// One number per side (the CProp Feud words redsolen, blacksolen, terathan, ophidian) from -1000 to 1000, in the dictionary CProp
// "FeudStanding" on the player. Helping one side costs half as much with its rival.
//   below -300   Enemy      the envoy refuses to talk
//   -300 to 299  Stranger
//   300          Known      harder quests
//   700          Friend     that side leaves the player alone unless struck first (scripts/ai/main/feud.inc FeudFriend)
//   1000         Champion   the last quest and a title, kept for good ("FeudTitles"; a Skill Title Master can put it on)
// Kills alone stop at 299. Nobody can be a friend of both rivals: at 700 the rival's standing drops to 299 at most.

use uo;
use os;
use basic;

const FEUD_STANDING_MAX    := 1000;
const FEUD_STANDING_FRIEND := 700;
const FEUD_STANDING_KNOWN  := 300;
const FEUD_STANDING_ENEMY  := -300;
const FEUD_STANDING_KILLS  := 299;

function FeudSides()

	return array{ "redsolen", "blacksolen", "terathan", "ophidian" };

endfunction

function FeudSideName( fs_side )

	case( CStr( fs_side ) )
		"redsolen":	return "the Red Hive";
		"blacksolen":	return "the Black Hive";
		"terathan":	return "the Terathans";
		"ophidian":	return "the Ophidians";
	endcase
	return "nobody";

endfunction

function FeudSideRival( fs_side )

	case( CStr( fs_side ) )
		"redsolen":	return "blacksolen";
		"blacksolen":	return "redsolen";
		"terathan":	return "ophidian";
		"ophidian":	return "terathan";
	endcase
	return "";

endfunction

function FeudStandingOf( fs_who, fs_side )

	var fs_all := GetObjProperty( fs_who, "FeudStanding" );
	if( TypeOf( fs_all ) != "Dictionary" )
		return 0;
	endif
	return CInt( fs_all[CStr( fs_side )] );

endfunction

function FeudStandingWord( fs_value )

	if( fs_value >= FEUD_STANDING_MAX )
		return "Champion";
	elseif( fs_value >= FEUD_STANDING_FRIEND )
		return "Friend";
	elseif( fs_value >= FEUD_STANDING_KNOWN )
		return "Known";
	elseif( fs_value < FEUD_STANDING_ENEMY )
		return "Enemy";
	endif
	return "Stranger";

endfunction

// Moves one side's number. A gain never lifts it past fs_cap (a loss always counts). Tells the player about a new level.
function FeudMoveStanding( fs_who, fs_side, fs_amount, fs_cap := FEUD_STANDING_MAX )

	fs_side := CStr( fs_side );
	fs_amount := CInt( fs_amount );
	if( !fs_amount or fs_side == "" )
		return 0;
	endif
	var fs_all := GetObjProperty( fs_who, "FeudStanding" );
	if( TypeOf( fs_all ) != "Dictionary" )
		fs_all := dictionary;
	endif
	var fs_old := CInt( fs_all[fs_side] );
	var fs_new := fs_old + fs_amount;
	if( fs_amount > 0 and fs_new > fs_cap )
		fs_new := fs_cap;
		if( fs_old > fs_cap )
			fs_new := fs_old;
		endif
	endif
	if( fs_new < 0 - FEUD_STANDING_MAX )
		fs_new := 0 - FEUD_STANDING_MAX;
	endif
	if( fs_new == fs_old )
		return 0;
	endif
	fs_all[fs_side] := fs_new;

	// never a friend of both
	var fs_rival := FeudSideRival( fs_side );
	if( fs_new >= FEUD_STANDING_FRIEND )
		if( CInt( fs_all[fs_rival] ) > FEUD_STANDING_KILLS )
			fs_all[fs_rival] := FEUD_STANDING_KILLS;
			SendSysMessage( fs_who, "To " + FeudSideName( fs_rival ) + " you are only a stranger now: you chose their enemy.", 3, 37 );
		endif
	endif
	SetObjProperty( fs_who, "FeudStanding", fs_all );

	if( FeudStandingWord( fs_new ) != FeudStandingWord( fs_old ) )
		SendSysMessage( fs_who, "To " + FeudSideName( fs_side ) + " you are now: " + FeudStandingWord( fs_new ) + ".", 3, 73 );
	endif
	if( fs_new >= FEUD_STANDING_MAX )
		FeudGrantTitle( fs_who, fs_side );
	endif
	return 1;

endfunction

// A finished quest: the side gains it, the rival loses half of it.
function FeudQuestStanding( fs_who, fs_side, fs_amount )

	fs_amount := CInt( fs_amount );
	if( fs_amount <= 0 )
		return 0;
	endif
	FeudMoveStanding( fs_who, fs_side, fs_amount );
	FeudMoveStanding( fs_who, FeudSideRival( fs_side ), 0 - CInt( fs_amount / 2 ) );
	SendSysMessage( fs_who, "Your standing with " + FeudSideName( fs_side ) + " is now " + FeudStandingOf( fs_who, fs_side ) + ".", 3, 73 );
	return 1;

endfunction

// A kill: 1 (5 for a harder monster, 50 for a boss) off its side and up with the rival, to 299 at most. The hive fears the
// void-touched Terathans too, so killing those never costs standing with the Terathans.
function FeudKillStanding( fs_who, fs_side, fs_template, fs_worth )

	var fs_void := array{ "corruptedterathan", "anlorzen", "terathanvoidmage", "voidspitter", "anlorlem", "anlorvaglem", "insectlord" };
	if( !( CStr( fs_template ) in fs_void ) )
		FeudMoveStanding( fs_who, fs_side, 0 - fs_worth );
	endif
	FeudMoveStanding( fs_who, FeudSideRival( fs_side ), fs_worth, FEUD_STANDING_KILLS );
	return 1;

endfunction

function FeudTitleOf( fs_side )

	case( CStr( fs_side ) )
		"redsolen":	return "Champion of the Red Hive";
		"blacksolen":	return "Champion of the Black Hive";
		"terathan":	return "Champion of the Terathans";
		"ophidian":	return "Champion of the Ophidians";
	endcase
	return "";

endfunction

// Titles earned so far, for the Skill Title Master.
function FeudEarnedTitles( fs_who )

	var fs_titles := GetObjProperty( fs_who, "FeudTitles" );
	if( TypeOf( fs_titles ) != "Array" )
		return array{};
	endif
	return fs_titles;

endfunction

function FeudGrantTitle( fs_who, fs_side )

	var fs_title := FeudTitleOf( fs_side );
	var fs_titles := FeudEarnedTitles( fs_who );
	if( fs_title == "" or ( fs_title in fs_titles ) )
		return 0;
	endif
	fs_titles.append( fs_title );
	SetObjProperty( fs_who, "FeudTitles", fs_titles );
	SendSysMessage( fs_who, "You have earned the title " + fs_title + "!", 0, 2213 );
	if( CStr( fs_who.title_suffix ) == "" )
		fs_who.title_suffix := ", " + fs_title;
		SendSysMessage( fs_who, "It now shows after your name. A Skill Title Master can remove it or put it back.", 3, 2213 );
	else
		SendSysMessage( fs_who, "Say 'title' to a Skill Title Master to wear it.", 3, 2213 );
	endif
	return 1;

endfunction
