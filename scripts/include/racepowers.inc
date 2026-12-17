// racepowers.inc -- 2026-12-17: what the seven races are good at. Every number is here.
//
// Once, when the race is chosen: stats (raceset.inc, RaceStatsGive), never past the normal cap.
// Always: max health, mana and stamina, and how fast they come back (pkg/systems/attributes/hooks/vitalInit.src).
// One ability each, against monsters only, with one shared wait of RACE_WAIT seconds in CProp RacialNext:
//   Barbarian  First Blood         a first hit on a monster at full health does 25% more          RaceDamage here, no wait
//   Dark Elf   Hex                 .racial: one monster does less damage for a while              RaceDamage, :raceplaza:racial
//   Dwarf      Master Craftsman    2% chance that a craft uses no materials                       RaceFreeCraft, no wait
//   Elf        Nature's Blessing   below 30% health: 10% back, 25% for pets near the elf          RaceDamage, :raceplaza:blessing
//   Goblin     Slippery            the first monster hit misses                                   RaceSlips, omegaattack.inc
//   Human      Rally               .racial: the party does 10% more damage to monsters            RaceDamage, :raceplaza:racial
//   Orc        War Cry             .racial: monsters around the orc turn on them                  :raceplaza:racial
// The player reads it all in the race book (:raceplaza:racebook), the virtue symbol on the paperdoll.

use uo;
use os;
use basic;
use util;

include "include/attributes";

const RACE_WAIT          := 300;	// seconds between two uses of an ability
const RACE_FIRST_BLOOD   := 25;		// % more damage
const RACE_RALLY         := 10;		// % more damage
const RACE_FREE_CRAFT    := 2;		// % chance
const RACE_BLESS_BELOW   := 30;		// % health

// "Orc" for an orc of any age, "" for somebody without a race.
function RaceOf( rp_who )

	var rp_title := rp_who.title_race;
	if( !rp_title )
		return "";
	endif
	var rp_races := array{ "Barbarian", "Dark Elf", "Dwarf", "Elf", "Goblin", "Human", "Orc" };
	foreach rp_race in rp_races
		if( Find( rp_title, rp_race, 1 ) == 1 )
			return rp_race;
		endif
	endforeach
	return "";

endfunction

// { Str, Dex, Int given once | % max health, mana, stamina | % faster health, mana, stamina }, or 0 without a race.
// The max part counts the trained stat only, not gear or buffs.
function RaceNumbers( rp_race )

	case( rp_race )
		"Barbarian":	return array{ 10, 0, 0,	12, 0, 0,	0, 0, 20 };
		"Dark Elf":	return array{ 0, 0, 10,	0, 12, 0,	0, 20, 0 };
		"Dwarf":	return array{ 10, 0, 0,	12, 0, 0,	20, 0, 0 };
		"Elf":		return array{ 0, 5, 5,	0, 6, 6,	0, 20, 0 };
		"Goblin":	return array{ 0, 10, 0,	0, 0, 12,	0, 0, 20 };
		"Human":	return array{ 0, 5, 5,	0, 6, 6,	0, 10, 10 };
		"Orc":		return array{ 10, 0, 0,	12, 0, 0,	20, 0, 0 };
	endcase
	return 0;

endfunction

// For vitalInit.src: rp_which 1 = health, 2 = mana, 3 = stamina. Extra points of max health, mana or stamina.
function RaceMaxBonus( rp_who, rp_which, rp_attributeid )

	var rp_numbers := RaceNumbers( RaceOf( rp_who ) );
	if( !rp_numbers )
		return 0;
	endif
	var rp_pct := rp_numbers[3 + rp_which];
	if( !rp_pct )
		return 0;
	endif
	return CInt( GetAttributeBaseValue( rp_who, rp_attributeid ) * rp_pct / 1000.0 + 0.5 );

endfunction

// The same for a regen rate. A rate that something holds at or below zero stays as it is.
function RaceRegen( rp_who, rp_which, rp_rate )

	if( rp_rate <= 0 )
		return rp_rate;
	endif
	var rp_numbers := RaceNumbers( RaceOf( rp_who ) );
	if( !rp_numbers )
		return rp_rate;
	endif
	return CInt( rp_rate * ( 100 + rp_numbers[6 + rp_which] ) / 100.0 );

endfunction

function RaceReady( rp_who )

	return ReadGameClock() >= CInt( GetObjProperty( rp_who, "RacialNext" ) );

endfunction

function RaceSpend( rp_who )

	return SetObjProperty( rp_who, "RacialNext", ReadGameClock() + RACE_WAIT );

endfunction

// A player's pet, summon or hireling is no monster; a monster's own minion is.
function RaceIsMonster( rp_mob )

	if( !rp_mob.isA( POLCLASS_NPC ) )
		return 0;
	endif
	var rp_owner := rp_mob.master;
	if( !rp_owner )
		rp_owner := RaceOwner( rp_mob );
	endif
	if( rp_owner )
		return rp_owner.isA( POLCLASS_NPC );
	endif
	return 1;

endfunction

// Whoever the CProp "master" names, or 0.
function RaceOwner( rp_mob )

	var rp_serial := CInt( GetObjProperty( rp_mob, "master" ) );
	if( !rp_serial )
		return 0;
	endif
	var rp_found := SystemFindObjectBySerial( rp_serial );
	if( !rp_found )
		rp_found := SystemFindObjectBySerial( rp_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	endif
	if( !rp_found )
		return 0;
	endif
	return rp_found;

endfunction

// Percent on a whole number: the part behind the point becomes a chance, or 5% of a small hit would never count.
function RacePercent( rp_dmg, rp_pct )

	var rp_hundredths := CInt( rp_dmg ) * rp_pct;
	var rp_points := CInt( rp_hundredths / 100 );
	if( RandomInt( 100 ) < rp_hundredths - rp_points * 100 )
		rp_points += 1;
	endif
	return rp_points;

endfunction

// Called by ApplyTheDamage (damages.inc) for every blow, just before it lands. Returns the new damage.
function RaceDamage( rp_who, rp_by, rp_dmg )

	if( !rp_by or rp_dmg <= 0 )
		return rp_dmg;
	endif

	if( !rp_by.isA( POLCLASS_NPC ) )
		// a player hits something
		if( !rp_by.isA( POLCLASS_MOBILE ) or !RaceIsMonster( rp_who ) )
			return rp_dmg;
		endif
		var rp_pct := 100;
		if( RaceOf( rp_by ) == "Barbarian" )
			if( GetHP( rp_who ) >= GetMaxHP( rp_who ) )
				rp_pct += RACE_FIRST_BLOOD;
				PrintTextAbovePrivate( rp_who, "*first blood*", rp_by );
			endif
		endif
		if( ReadGameClock() < CInt( GetObjProperty( rp_by, "#Rally" ) ) )
			rp_pct += RACE_RALLY;
		endif
		if( rp_pct == 100 )
			return rp_dmg;
		endif
		return RacePercent( rp_dmg, rp_pct );
	endif

	var rp_hex := GetObjProperty( rp_by, "#Hexed" );	// { game clock it ends, % less }
	if( TypeOf( rp_hex ) == "Array" )
		if( ReadGameClock() < CInt( rp_hex[1] ) )
			rp_dmg := RacePercent( rp_dmg, 100 - CInt( rp_hex[2] ) );
		endif
	endif

	// Nature's Blessing: does this blow take an elf, or an elf's pet, below 30%? A deadly one is not stopped.
	var rp_elf := rp_who;
	if( rp_who.isA( POLCLASS_NPC ) )
		if( rp_who.script != "tamed" )
			return rp_dmg;
		endif
		rp_elf := RaceOwner( rp_who );
		if( !rp_elf )
			return rp_dmg;
		endif
	endif
	if( RaceOf( rp_elf ) != "Elf" )
		return rp_dmg;
	endif
	var rp_after := GetHP( rp_who ) - rp_dmg;
	if( rp_after <= 0 or rp_after * 100 >= GetMaxHP( rp_who ) * RACE_BLESS_BELOW )
		return rp_dmg;
	endif
	if( !RaceReady( rp_elf ) or !RaceIsMonster( rp_by ) )
		return rp_dmg;
	endif
	if( !rp_elf.connected or rp_elf.dead or rp_elf.realm != rp_who.realm )
		return rp_dmg;
	endif
	if( Distance( rp_elf, rp_who ) > 10 )
		return rp_dmg;
	endif
	RaceSpend( rp_elf );	// now, so a second blow at the same moment does not start it again
	Start_Script( ":raceplaza:blessing", rp_elf );
	return rp_dmg;

endfunction

// Called by CheckHitChance (omegaattack.inc) for a blow that would land. 1 = the goblin slips away from it.
function RaceSlips( rp_attacker, rp_defender )

	if( rp_defender.isA( POLCLASS_NPC ) or !rp_attacker.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( RaceOf( rp_defender ) != "Goblin" )
		return 0;
	endif
	if( !RaceReady( rp_defender ) or !RaceIsMonster( rp_attacker ) )
		return 0;
	endif
	RaceSpend( rp_defender );
	PrintTextAbovePrivate( rp_defender, "*you slip away from the blow*", rp_defender );
	return 1;

endfunction

// The crafting scripts ask once for each craft, right before they charge the materials (CraftCharge, resourcemanager.inc).
function RaceFreeCraft( rp_who )

	if( RaceOf( rp_who ) != "Dwarf" )
		return 0;
	endif
	if( RandomInt( 100 ) >= RACE_FREE_CRAFT )
		return 0;
	endif
	SendSysMessage( rp_who, "Master Craftsman: you waste nothing. This one costs no materials.", 3, 67 );
	return 1;

endfunction
