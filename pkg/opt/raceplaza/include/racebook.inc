// racebook.inc -- 2026-12-17: the race book: what a player's race gives them, and a button for an ability they use themselves.
// Opened by the virtue symbol on the paperdoll (scripts/misc/virtuebutton.src). The numbers come from include/racepowers.inc.

use uo;
use os;

include ":mdgumps:gumps_ex";
include ":raceplaza:racial";

const BOOK_INK   := "<BASEFONT COLOR=#3A2A16>";
const BOOK_RED   := "<BASEFONT COLOR=#7A1F10>";
const BOOK_GREEN := "<BASEFONT COLOR=#22551C>";
const BOOK_USE   := 1;

function ShowRaceBook( who )

	var book_race := RaceOf( who );
	if( !book_race )
		SendSysMessage( who, "You have no race yet. Type .race to go to the race plaza and choose one.", 3, 67 );
		return 0;
	endif

	var book_old := CInt( GetObjProperty( who, "#RaceBook" ) );	// one book at a time
	if( book_old )
		var book_script := GetProcess( book_old );
		if( !book_script.errortext )
			CloseGump( who, book_old );
		endif
	endif
	SetObjProperty( who, "#RaceBook", GetPid() );

	var book_page := RaceBookPage( book_race );
	var gump := GFCreateGump( 100, 100 );
	GFPage( gump, 0 );
	GFGumpPic( gump, 0, 0, 0x2B29 );

	GFHTMLArea( gump, 58, 24, 140, 20, "<CENTER>" + BOOK_RED + book_race + "</CENTER>" );
	GFPicTiled( gump, 62, 46, 130, 4, 0x0835 );
	GFHTMLArea( gump, 60, 52, 142, 164, BOOK_INK + RaceBookBonuses( RaceNumbers( book_race ) ) );

	GFGumpPic( gump, 224, 22, book_page.icon );
	GFHTMLArea( gump, 274, 26, 86, 40, BOOK_RED + book_page.title );
	GFHTMLArea( gump, 224, 70, 134, 112, BOOK_INK + book_page.words );
	if( book_page.waits )
		var book_state := BOOK_GREEN + "Ready";
		if( !RaceReady( who ) )
			book_state := BOOK_RED + "In " + RaceBookClock( who );
		endif
		if( book_page.button )
			GFAddButton( gump, 224, 184, 4005, 4007, GF_CLOSE_BTN, BOOK_USE );
			GFHTMLArea( gump, 258, 186, 34, 20, BOOK_INK + "Use" );
			GFHTMLArea( gump, 290, 186, 70, 20, book_state );
		else
			GFHTMLArea( gump, 224, 186, 134, 20, book_state );
		endif
	endif

	var answer := GFSendGump( who, gump );
	if( CInt( GetObjProperty( who, "#RaceBook" ) ) == GetPid() )
		EraseObjProperty( who, "#RaceBook" );
	endif
	if( !answer )
		return 0;
	endif
	if( CInt( answer[0] ) == BOOK_USE and book_page.button )
		return UseRacial( who );
	endif
	return 1;

endfunction

// The seconds and percentages in these lines are the constants of racepowers.inc, racial.inc and blessing.src.
function RaceBookPage( book_race )

	var page_info := struct{ "icon" := 0, "title" := "", "words" := "", "waits" := 1, "button" := 0 };
	case( book_race )
		"Barbarian":
			page_info.icon := 0x5DDB;
			page_info.title := "First Blood";
			page_info.words := "Your first hit on a monster at full health does 25% more damage.";
			page_info.waits := 0;
		"Dark Elf":
			page_info.icon := 0x5DD4;
			page_info.title := "Hex";
			page_info.words := "Pick a monster. It does 15% less damage for 30 seconds, a boss 5% less. Or type .racial";
			page_info.button := 1;
		"Dwarf":
			page_info.icon := 0x5DDC;
			page_info.title := "Master Craftsman";
			page_info.words := "When you craft something, there is a 2% chance that it costs no materials.";
			page_info.waits := 0;
		"Elf":
			page_info.icon := 0x5DD1;
			page_info.title := "Nature's Blessing";
			page_info.words := "When a monster takes you or a pet below 30% health, you get 10% back, and pets near you 25%.";
		"Goblin":
			page_info.icon := 0x5DD7;
			page_info.title := "Slippery";
			page_info.words := "The first monster that would hit you with a weapon, claws or teeth misses.";
		"Human":
			page_info.icon := 0x5DD3;
			page_info.title := "Rally";
			page_info.words := "You and your party nearby do 10% more damage to monsters for 15 seconds. Or type .racial";
			page_info.button := 1;
		"Orc":
			page_info.icon := 0x5DD8;
			page_info.title := "War Cry";
			page_info.words := "Every monster within 8 tiles turns on you for 15 seconds, a boss for 8. Or type .racial";
			page_info.button := 1;
	endcase
	return page_info;

endfunction

function RaceBookBonuses( book_numbers )

	var bonus_names := array{ " Strength", " Dexterity", " Intelligence", "% max health", "% max mana", "% max stamina", "% health regen", "% mana regen", "% stamina regen" };
	var bonus_text := "When you joined:<br>";
	var bonus_no, bonus_count := 0;
	for( bonus_no := 1; bonus_no <= 9; bonus_no := bonus_no + 1 )
		if( bonus_no == 4 )
			if( bonus_count < 2 )
				bonus_text += "<br>";	// a page holds eight lines, and the humans need them all
			endif
			bonus_text += "Always:<br>";
		endif
		if( book_numbers[bonus_no] )
			bonus_text += "+" + book_numbers[bonus_no] + bonus_names[bonus_no] + "<br>";
			bonus_count += 1;
		endif
	endfor
	return bonus_text;

endfunction

// The wait as 4:59
function RaceBookClock( who )

	var clock_seconds := CInt( GetObjProperty( who, "RacialNext" ) ) - ReadGameClock();
	var clock_minutes := CInt( clock_seconds / 60 );
	clock_seconds := clock_seconds - clock_minutes * 60;
	if( clock_seconds < 10 )
		return clock_minutes + ":0" + clock_seconds;
	endif
	return clock_minutes + ":" + clock_seconds;

endfunction
