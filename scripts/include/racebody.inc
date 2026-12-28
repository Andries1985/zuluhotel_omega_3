// racebody.inc
//
// 2026-12-19: which body a race has, for players (race plaza) and townsfolk alike.
// Elf, Dark Elf and Orc (twisted elves) have the elf body, Gargoyle (townsfolk only for now) the gargoyle body,
// every other race the human body. The real body is kept in the engine's trueobjtype, which spells, potions
// and racial forms already return to when they end; .race follows it (0 human, 1 elf, 2 gargoyle).
// Hair and beards: every human and elf style is open to both bodies (tested in TazUO 2026-12-19),
// except elf style 0x2FD2 for women, whose paperdoll picture is an OSI art error (a breastplate).

use uo;

const RB_HUMAN_MALE		:= 400;		// 0x190; woman 401, ghosts 402 / 403
const RB_ELF_MALE		:= 605;		// 0x25D; woman 606, ghosts 607 / 608
const RB_GARGOYLE_MALE		:= 0x29A;	// woman 0x29B, ghosts 0x2B6 / 0x2B7

// "human", "elf" or "gargoyle": the body family of a race name ("Dark Elf", "Orc", ...)
function RB_FamilyOfRace( rb_race )

	case( rb_race )
		"Elf":		return "elf";
		"Dark Elf":	return "elf";
		"Orc":		return "elf";
		"Gargoyle":	return "gargoyle";
	endcase
	return "human";

endfunction

// "human", "elf", "gargoyle", or "" for any other body (a monster form, a staff body)
function RB_FamilyOfBody( rb_body )

	case( CInt( rb_body ) )
		400: 401: 402: 403:		return "human";
		605: 606: 607: 608:		return "elf";
		0x29A: 0x29B: 0x2B6: 0x2B7:	return "gargoyle";
	endcase
	return "";

endfunction

// the living body for a family and gender (0 man, 1 woman)
function RB_BodyFor( rb_family, rb_gender )

	var rb_add := 0;
	if( CInt( rb_gender ) )
		rb_add := 1;
	endif
	case( rb_family )
		"elf":		return RB_ELF_MALE + rb_add;
		"gargoyle":	return RB_GARGOYLE_MALE + rb_add;
	endcase
	return RB_HUMAN_MALE + rb_add;

endfunction

// the ghost of a living body; 0 for a body that has no ghost
function RB_GhostOf( rb_body )

	case( CInt( rb_body ) )
		400:	return 402;
		401:	return 403;
		605:	return 607;
		606:	return 608;
		0x29A:	return 0x2B6;
		0x29B:	return 0x2B7;
	endcase
	return 0;

endfunction

// the engine's race number for a body family
function RB_RaceNumber( rb_family )

	case( rb_family )
		"elf":		return 1;
		"gargoyle":	return 2;
	endcase
	return 0;

endfunction

// true for a living or dead human or elf body (the bodies that wear human and elf hair and clothes)
function RB_IsPersonBody( rb_body )

	var rb_family := RB_FamilyOfBody( rb_body );
	if( rb_family == "human" or rb_family == "elf" )
		return 1;
	endif
	return 0;

endfunction

// Gives a mobile a new real body. It shows at once unless the mobile is in a spell or racial form
// (then the form ends on it) or dead (then it gets that body's ghost, and comes back in the new body).
function RB_SetBody( rb_who, rb_body )

	var rb_family := RB_FamilyOfBody( rb_body );
	var rb_shown := rb_who.graphic;
	var rb_was := rb_who.trueobjtype;
	rb_who.trueobjtype := rb_body;
	rb_who.race := RB_RaceNumber( rb_family );
	if( rb_who.dead )
		if( RB_GhostOf( rb_body ) )
			rb_who.graphic := RB_GhostOf( rb_body );
		endif
	elseif( rb_shown == rb_was or RB_FamilyOfBody( rb_shown ) != "" )
		rb_who.graphic := rb_body;
	endif

endfunction

// the body a race gives, in the mobile's own gender
function RB_SetRaceBody( rb_who, rb_race )

	RB_SetBody( rb_who, RB_BodyFor( RB_FamilyOfRace( rb_race ), rb_who.gender ) );

endfunction

// Hair item types open to a human or elf body: every human and elf style for that gender (0 man, 1 woman).
function RB_HairItems( rb_gender )

	if( !CInt( rb_gender ) )
		return array{ 0x203b, 0x203c, 0x203d, 0x2044, 0x2045, 0x2047, 0x2048, 0x204a, 0xa1a4, 0xa1a5, 0xa1a6, 0xa1a7,
			0x2fbf, 0x2fc0, 0x2fc1, 0x2fc2, 0x2fcc, 0x2fcd, 0x2fce, 0x2fcf, 0x2fd0, 0x2fd1, 0x2fd2, 0xa1b0, 0xa1b1, 0xa1b2, 0xa1b3 };
	endif
	// no 0x2fd2 for women: its paperdoll picture is the women's Breastplate of Justice (OSI art error)
	return array{ 0x203b, 0x203c, 0x203d, 0x2045, 0x2046, 0x2047, 0x2049, 0x204a, 0xa1ac, 0xa1ad, 0xa1ae, 0xa1af,
		0x2fbf, 0x2fc0, 0x2fc1, 0x2fc2, 0x2fcc, 0x2fcd, 0x2fce, 0x2fcf, 0x2fd0, 0x2fd1, 0xa1b4, 0xa1b5, 0xa1b6, 0xa1b7 };

endfunction

// Beard item types for a man with a human or elf body.
function RB_BeardItems()

	return array{ 0x203e, 0x203f, 0x2040, 0x2041, 0x204b, 0x204c, 0x204d, 0xa1a8, 0xa1a9, 0xa1aa, 0xa1ab };

endfunction
