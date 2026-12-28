// Giving a character a race, shared by the old race gates (walkon_racegate.src) and the race plaza (:raceplaza:walkgate).
// 2026-12-16: moved here from walkon_racegate.src, so both write the same race line and colour.

use uo;
use os;

include "include/attributes";
include "include/racepowers";	// 2026-12-17: RaceOf, RaceNumbers
include "include/racebody";	// 2026-12-19: the race's body (elf body for Elf, Dark Elf and Orc)

function SetRace( who, race )

	var age := GetGlobalProperty( "Age" );
	var agename := "";

	if( who.acct.GetProp( "FirstGen" ) )
		age := 1;
	endif

	case( CInt( age ) )
		1: agename := " - 1st Age";
		2: agename := " - 2nd Age";
		3: agename := " - 3rd Age";
		4: agename := " - 4th Age";
		5: agename := " - 5th Age";
		default: agename := "";
	endcase

	who.title_race := race + agename;
	RB_SetRaceBody( who, race );	// 2026-12-19: Elf, Dark Elf and Orc get the elf body; hair stays as it is

endfunction

const RACE_SKIN_PROP := "OriginalSkin";	// the skin picked at character creation, kept while somebody has a race
const RACE_HUMAN_SKIN := 1002;		// for somebody whose own skin is not known any more

// A human keeps the skin colour the player picked at character creation.
// 2026-12-17: that colour is remembered, so RemoveRace can give it back. The old race's colour used to stay on
// somebody whose race was taken away, and a former orc who then chose human stayed green for good.
function SetRaceColour( who, race, colour )

	var skin := GetObjProperty( who, RACE_SKIN_PROP );
	if( TypeOf( skin ) != "Integer" )
		skin := who.truecolor;	// not .color: that can be a potion's tint
		if( skin in array{ 770, 33877, 34186, 33888, 2212 } )
			skin := RACE_HUMAN_SKIN;	// left over from a race taken away before 2026-12-17
		endif
		SetObjProperty( who, RACE_SKIN_PROP, skin );
	endif

	if( race == "Human" )
		if( skin != 0 )
			colour := skin;
		endif
	endif
	who.color := colour;
	who.truecolor := colour;

endfunction

// 2026-12-17: the stats a race gives once, when it is chosen. They stop at the normal cap. What was really given is kept in CProp
// RaceStats (tenths, Str Dex Int), so nobody gets them twice and RemoveRace can take exactly that away again.
function RaceStatsGive( who )

	if( TypeOf( GetObjProperty( who, "RaceStats" ) ) == "Array" )
		return 0;
	endif
	var rs_numbers := RaceNumbers( RaceOf( who ) );
	if( !rs_numbers )
		return 0;
	endif

	var rs_matrix := GetObjProperty( who, "statMatrix" );	// what stat potions added to the cap
	var rs_stats := array{ ATTRIBUTEID_STRENGTH, ATTRIBUTEID_DEXTERITY, ATTRIBUTEID_INTELLIGENCE };
	var rs_names := array{ "Strength", "Dexterity", "Intelligence" };
	var rs_given := array{ 0, 0, 0 };
	var rs_no;
	for( rs_no := 1; rs_no <= 3; rs_no := rs_no + 1 )
		if( rs_numbers[rs_no] )
			var rs_cap := BASE_CAP;
			if( rs_matrix )
				rs_cap += CInt( rs_matrix[rs_no] ) * 10;
			endif
			var rs_old := GetAttributeBaseValue( who, rs_stats[rs_no] );
			var rs_new := rs_old + rs_numbers[rs_no] * 10;
			if( rs_new > rs_cap )
				rs_new := rs_cap;
			endif
			if( rs_new > rs_old )
				SetAttributeBaseValue( who, rs_stats[rs_no], rs_new );
				rs_given[rs_no] := rs_new - rs_old;
				SendSysMessage( who, "Your people's blood makes you stronger: +" + CInt( ( rs_new - rs_old ) / 10 ) + " " + rs_names[rs_no] + ".", 3, 67 );
			endif
		endif
	endfor
	SetObjProperty( who, "RaceStats", rs_given );
	RecalcVitalsIfOnline( who );
	return 1;

endfunction

function RaceStatsTake( who )

	var rs_given := GetObjProperty( who, "RaceStats" );
	EraseObjProperty( who, "RaceStats" );
	if( TypeOf( rs_given ) == "Array" )
		var rs_stats := array{ ATTRIBUTEID_STRENGTH, ATTRIBUTEID_DEXTERITY, ATTRIBUTEID_INTELLIGENCE };
		var rs_no;
		for( rs_no := 1; rs_no <= 3; rs_no := rs_no + 1 )
			if( CInt( rs_given[rs_no] ) > 0 )
				var rs_left := GetAttributeBaseValue( who, rs_stats[rs_no] ) - CInt( rs_given[rs_no] );
				if( rs_left < 10 )
					rs_left := 10;
				endif
				SetAttributeBaseValue( who, rs_stats[rs_no], rs_left );
			endif
		endfor
	endif
	return RecalcVitalsIfOnline( who );	// the race's share of health, mana and stamina goes as well

endfunction

// 2026-12-17: takes the race away and gives the skin back. Used by .adminpanel, .info and .raceplaza reset.
// Returns 0 when there was no race.
function RemoveRace( who )

	if( !who.title_race )
		return 0;
	endif

	var skin := GetObjProperty( who, RACE_SKIN_PROP );
	if( Find( who.title_race, "Human", 1 ) == 1 )
		skin := who.truecolor;
	elseif( TypeOf( skin ) != "Integer" )
		skin := RACE_HUMAN_SKIN;	// got the race before 2026-12-17
	endif

	who.title_race := "";
	if( RB_FamilyOfBody( who.trueobjtype ) == "elf" )	// 2026-12-19: back to the human body
		RB_SetBody( who, RB_BodyFor( "human", who.gender ) );
	endif
	RaceStatsTake( who );
	EraseObjProperty( who, RACE_SKIN_PROP );
	who.truecolor := skin;
	if( !who.dead and !GetObjProperty( who, "ActiveForm" ) )	// a ghost and a form get it back when they end
		who.color := skin;
	endif
	return 1;

endfunction
