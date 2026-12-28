// townsfolkrace.inc
//
// 2026-12-19: the race table for townsfolk. A townsperson's race is its CProp Race ("Dwarf", "Dark Elf", ...);
// merchants and six townsfolk get it from their template (one copy per race), nobles, peasants and town people
// roll it at spawn (CProp RandomRace). Hue, title word, body and name list all come from here.

use uo;
use os;
use util;

include "include/randname_util";
include "include/racebody";	// 2026-12-19: RB_SetBody, the race's body

function TFR_Races()

	return array{ "Human", "Barbarian", "Dark Elf", "Dwarf", "Elf", "Goblin", "Orc", "Gargoyle" };

endfunction

// "" for a townsperson without a race
function TFR_Race( tfr_who )

	var tfr_rname := GetObjProperty( tfr_who, "Race" );
	if( !tfr_rname )
		return "";
	endif
	return tfr_rname;

endfunction

function TFR_IsGargoyle( tfr_who )

	return ( TFR_Race( tfr_who ) == "Gargoyle" );

endfunction

// the race plaza's player skins; gargoyles keep their body's own colour (0)
function TFR_Hue( tfr_rname )

	case( tfr_rname )
		"Human":	return 33784;
		"Barbarian":	return 33804;
		"Dark Elf":	return 33877;
		"Dwarf":	return 33888;
		"Elf":		return 770;
		"Goblin":	return 34186;
		"Orc":		return 2212;
	endcase
	return 0;

endfunction

// the word that goes in a title: "the Dwarven Blacksmith"
function TFR_Word( tfr_rname )

	case( tfr_rname )
		"Human":	return "Human";
		"Barbarian":	return "Barbarian";
		"Dark Elf":	return "Dark Elven";
		"Dwarf":	return "Dwarven";
		"Elf":		return "Elven";
		"Goblin":	return "Goblin";
		"Orc":		return "Orcish";
		"Gargoyle":	return "Gargish";
	endcase
	return "";

endfunction

// names.cfg list for the race and gender, 0 when the townsperson has no race
function TFR_NameList( tfr_who )

	var tfr_female := ( tfr_who.gender == 1 );
	case( TFR_Race( tfr_who ) )
		"Human":	if( tfr_female ) return FEMALE_IDX; endif return MALE_IDX;
		"Barbarian":	if( tfr_female ) return BARBARIAN_FEMALE_IDX; endif return BARBARIAN_MALE_IDX;
		"Dark Elf":	if( tfr_female ) return DARKELF_FEMALE_IDX; endif return DARKELF_MALE_IDX;
		"Dwarf":	if( tfr_female ) return DWARF_FEMALE_IDX; endif return DWARF_MALE_IDX;
		"Elf":		if( tfr_female ) return ELF_FEMALE_IDX; endif return ELF_MALE_IDX;
		"Goblin":	if( tfr_female ) return GOBLIN_FEMALE_IDX; endif return GOBLIN_MALE_IDX;
		"Orc":		if( tfr_female ) return ORC_FEMALE_IDX; endif return ORC_MALE_IDX;
		"Gargoyle":	if( tfr_female ) return GARGOYLE_FEMALE_IDX; endif return GARGOYLE_MALE_IDX;
	endcase
	return 0;

endfunction

// the body for the townsperson's race and gender (racebody.inc): the elf body for Elf, Dark Elf and Orc (2026-12-19),
// the gargoyle body for gargoyles, the human body for everyone else. Sets the true body too, so the AI setup keeps it.
function TFR_SetBody( tfr_who )

	RB_SetBody( tfr_who, RB_BodyFor( RB_FamilyOfRace( TFR_Race( tfr_who ) ), tfr_who.gender ) );

endfunction

// a race at random, equal chance for all eight; sets the CProp, the skin and the body
function TFR_RollRace( tfr_who )

	var tfr_all := TFR_Races();
	var tfr_rname := tfr_all[RandomInt( tfr_all.size() ) + 1];
	SetObjProperty( tfr_who, "Race", tfr_rname );
	var tfr_skin := TFR_Hue( tfr_rname );
	tfr_who.color := tfr_skin;
	tfr_who.truecolor := tfr_skin;
	TFR_SetBody( tfr_who );
	return tfr_rname;

endfunction

// puts the race word into a title: "Grak the Peasant" -> "Grak the Orcish Peasant", "X, Master Builder" -> "X, Dwarven Master Builder"
function TFR_Worded( tfr_who, tfr_text )

	var tfr_wd := TFR_Word( TFR_Race( tfr_who ) );
	if( !tfr_wd )
		return tfr_text;
	endif
	var tfr_at := Find( tfr_text, " the ", 1 );
	if( tfr_at )
		return tfr_text[1, tfr_at + 4] + tfr_wd + " " + tfr_text[tfr_at + 5, Len( tfr_text )];
	endif
	tfr_at := Find( tfr_text, ", ", 1 );
	if( tfr_at )
		return tfr_text[1, tfr_at + 1] + tfr_wd + " " + tfr_text[tfr_at + 2, Len( tfr_text )];
	endif
	return tfr_text;

endfunction

// 2026-12-25: for a townsperson that is already in the world: one that has no job suit yet gets one
function TFR_CheckSuit( tfr_who )

	if( !GetObjProperty( tfr_who, "TownSuit" ) )
		TFR_Dress( tfr_who, "suit" );
	endif

endfunction

// dresses through dressme: a job suit from config/townsuits.cfg, or the style when the job has none
function TFR_Dress( tfr_who, tfr_style )

	var tfr_parms := array{ tfr_who, tfr_style };
	start_script( "::/misc/dressme", tfr_parms );

endfunction
