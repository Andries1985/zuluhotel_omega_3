// orcdamage.inc -- the orc clans' damage rules (2026-12-17). Called by include/brooddamage.inc, so by ApplyTheDamage: what a monster
// with CProp BroodHook i1 takes, and what any monster deals. The "#" values are set by ai/combat/orcabilities.inc.

use uo;
use os;
use util;
use math;
use vitals;

// The compass direction of a step from one spot to another: 0 north, clockwise. A diagonal only when neither side is twice the other.
function OrcCompass( od_dx, od_dy )

	if( Abs( od_dx ) > 2 * Abs( od_dy ) )
		od_dy := 0;
	elseif( Abs( od_dy ) > 2 * Abs( od_dx ) )
		od_dx := 0;
	endif
	if( od_dy < 0 )
		if( od_dx > 0 )
			return 1;
		elseif( od_dx < 0 )
			return 7;
		endif
		return 0;
	elseif( od_dy > 0 )
		if( od_dx > 0 )
			return 3;
		elseif( od_dx < 0 )
			return 5;
		endif
		return 4;
	elseif( od_dx > 0 )
		return 2;
	endif
	return 6;

endfunction

// The player behind a blow: themselves, or the master of a pet. 0 for anybody else.
function OrcPlayerOf( od_by )

	if( !od_by )
		return 0;
	endif
	var od_player := od_by;
	if( od_by.isA( POLCLASS_NPC ) )
		od_player := FindMaster( od_by );
	endif
	if( !od_player )
		return 0;
	endif
	if( od_player.isA( POLCLASS_NPC ) )
		return 0;
	endif
	return od_player;

endfunction

// A percentage with an end: array{ percent, until }. 100 when it is not there or over.
function OrcPercentOf( od_who, od_prop )

	var od_value := GetObjProperty( od_who, od_prop );
	if( TypeOf( od_value ) != "Array" )
		return 100;
	endif
	if( ReadGameClock() > CInt( od_value[2] ) )
		EraseObjProperty( od_who, od_prop );
		return 100;
	endif
	return CInt( od_value[1] );

endfunction

function OrcDamageTaken( od_who, od_by, od_dmg, od_type )

	// a copy of the Scaled Voice: one hit breaks it
	if( GetObjProperty( od_who, "OneHit" ) )
		if( OrcPlayerOf( od_by ) )
			return CInt( GetHP( od_who ) ) + 10;
		endif
		return od_dmg;
	endif

	// 2026-12-18: Meltzar asleep (trollabilities.inc, longsleep): nothing reaches him
	if( ReadGameClock() <= CInt( GetObjProperty( od_who, "#SleepUntil" ) ) )
		return 0;
	endif

	var od_physical := ( CInt( od_type ) & 0x0100 );

	// shield wall or closed ranks, the better of the two; over 100 = it takes more (winding down, stunned)
	var od_take := OrcPercentOf( od_who, "#OrcTake" );
	var od_wall := OrcPercentOf( od_who, "#OrcWall" );
	if( od_take > 100 )
		od_dmg := CInt( od_dmg * od_take / 100 );
		od_take := 100;
	endif
	if( od_wall < od_take )
		od_take := od_wall;
	endif
	if( od_take < 100 )
		od_dmg := CInt( od_dmg * od_take / 100 );
	endif

	// a duel: a quarter more from the one it fights, half from everybody else
	var od_duel := GetObjProperty( od_who, "#Duel" );
	if( TypeOf( od_duel ) == "Array" )
		if( ReadGameClock() <= CInt( od_duel[2] ) )
			var od_foe := OrcPlayerOf( od_by );
			if( od_foe )
				if( od_foe.serial == CInt( od_duel[1] ) )
					od_dmg := CInt( od_dmg * 125 / 100 );
				else
					od_dmg := CInt( od_dmg / 2 );
				endif
			endif
		endif
	endif

	// the white mask: weapons do half
	if( od_physical )
		if( GetObjProperty( od_who, "#WhiteMask" ) )
			od_dmg := CInt( od_dmg / 2 );
		endif
	endif

	if( !od_by or od_dmg < 1 )
		return od_dmg;
	endif
	if( od_by.serial == od_who.serial )
		return od_dmg;
	endif

	// 2026-12-19: stone skin (the Kin of Lithos, CProp StoneSkin i1): swords, axes, spears and arrows do a quarter less
	if( od_physical )
		if( GetObjProperty( od_who, "StoneSkin" ) )
			var od_skill := CStr( od_by.weapon.attribute );
			if( od_skill in array{ "Swordsmanship", "Swords", "Fencing", "Archery", "Throwing" } )
				od_dmg := CInt( od_dmg * 3 / 4 );
			endif
		endif
	endif

	// the plug in the Automaton's heel: weapons from behind do double
	if( od_physical )
		if( GetObjProperty( od_who, "#HeelPlug" ) )
			var od_off := Abs( CInt( od_who.facing ) - OrcCompass( od_by.x - od_who.x, od_by.y - od_who.y ) );
			if( od_off > 4 )
				od_off := 8 - od_off;
			endif
			if( od_off >= 3 )
				od_dmg := od_dmg * 2;
			endif
		endif
	endif

	// the Mask Guardian's guard: half of everything comes straight back
	if( ReadGameClock() <= CInt( GetObjProperty( od_who, "#GuardUntil" ) ) )
		if( !od_by.dead )
			ApplyTheDamage( od_by, od_who, CInt( od_dmg / 2 ), DMGID_NO_RESIST, 0 );
		endif
	endif

	// red hot: a melee hit burns whoever struck it
	if( od_physical )
		if( ReadGameClock() <= CInt( GetObjProperty( od_who, "#RedHotUntil" ) ) )
			if( Distance( od_who, od_by ) <= 2 and !od_by.dead )
				var od_prot := CInt( GetObjProperty( od_by, "FireProtection" ) );
				if( od_prot < 100 )
					ApplyTheDamage( od_by, od_who, CInt( ( 40 + RandomInt( 21 ) ) * ( 100 - od_prot ) / 100 ), DMGID_FIRE, 0 );
				endif
			endif
		endif
	endif
	return od_dmg;

endfunction

// For a monster with CProp HitHook i1 (mud, ice plates, acid under the attacker): who hit it with what, read and emptied by its own
// abilities (orcabilities.inc, OrcHitsTaken). Needed because a fighting AI gets no SYSEVENT_DAMAGED: fight.inc adds the event numbers
// up (0x2 + 0x8 + 0x206 = 0x210), which leaves that bit out.
function OrcNoteHit( od_who, od_by, od_type )

	var od_hits := GetObjProperty( od_who, "#HitsTaken" );
	if( TypeOf( od_hits ) != "Array" )
		od_hits := array{};
	endif
	if( od_hits.size() >= 10 )
		return 0;
	endif
	var od_serial := 0;
	if( od_by )
		od_serial := CInt( od_by.serial );
	endif
	od_hits.append( array{ od_serial, CInt( od_type ) } );
	SetObjProperty( od_who, "#HitsTaken", od_hits );
	return 1;

endfunction

// 2026-12-18: the Frozen Mother (CProp RemembersFire i1): who burned her, how much and when, the last 10 seconds. Read by
// trollabilities.inc TrollRemembersFire. Called by damages.inc for fire damage.
function TrollNoteFire( od_who, od_by, od_dmg )

	var od_player := OrcPlayerOf( od_by );
	if( !od_player )
		return 0;
	endif
	var od_now := ReadGameClock();
	var od_list := GetObjProperty( od_who, "#FireBy" );
	var od_keep := array{};
	if( TypeOf( od_list ) == "Array" )
		foreach od_hit in od_list
			if( od_now - CInt( od_hit[3] ) <= 10 )
				od_keep.append( od_hit );
			endif
		endforeach
	endif
	if( od_keep.size() >= 40 )
		od_keep.erase( 1 );
	endif
	od_keep.append( array{ CInt( od_player.serial ), CInt( od_dmg ), od_now } );
	SetObjProperty( od_who, "#FireBy", od_keep );
	return 1;

endfunction

// Yarra cannot die while her wolf lives: never her last hit point.
function OrcHpFloor( od_who, od_dmg )

	if( ReadGameClock() > CInt( GetObjProperty( od_who, "#HpFloor" ) ) )
		return od_dmg;
	endif
	if( od_dmg >= CInt( GetHP( od_who ) ) )
		return CInt( GetHP( od_who ) ) - 1;
	endif
	return od_dmg;

endfunction

function OrcDamageDealt( od_by, od_dmg, od_who )

	// out of hiding: the first hit counts double
	var od_first := GetObjProperty( od_by, "#FirstHit" );
	if( od_first )
		EraseObjProperty( od_by, "#FirstHit" );
		if( ReadGameClock() <= CInt( od_first ) )
			od_dmg := od_dmg * 2;
		endif
	endif

	// a duel: 25% harder at the one it fights
	var od_duel := GetObjProperty( od_by, "#Duel" );
	if( TypeOf( od_duel ) == "Array" )
		if( ReadGameClock() <= CInt( od_duel[2] ) and od_who.serial == CInt( od_duel[1] ) )
			od_dmg := CInt( od_dmg * 125 / 100 );
		endif
	endif

	// the King wears the cold of the Whitepelt: his hits slow a player's swing
	if( GetObjProperty( od_by, "#ColdHands" ) )
		if( ReadGameClock() <= CInt( GetObjProperty( od_by, "#ColdHands" ) ) )
			if( !od_who.isA( POLCLASS_NPC ) and !GetObjProperty( od_who, "#SlowSwing" ) )
				if( !ListItemsNearLocationOfType( od_who.x, od_who.y, od_who.z, 3, 0x0DE3, od_who.realm ).size() )	// a campfire
					Start_Script( ":orcs:slowswing", array{ od_who, 25, 3 } );
					SendSysMessage( od_who, "The cold numbs your arms." );
				endif
			endif
		endif
	endif
	return od_dmg;

endfunction

// Vessik, below half health: every fire spell a player lands on a monster within 8 tiles of her feeds her half of its damage.
function OrcScaleDrinker( od_who, od_dmg )

	var od_drinker := GetGlobalProperty( "#ScaleDrinker" );
	if( TypeOf( od_drinker ) != "Array" )
		return 0;
	endif
	if( ReadGameClock() > CInt( od_drinker[2] ) )
		EraseGlobalProperty( "#ScaleDrinker" );
		return 0;
	endif
	var od_chief := SystemFindObjectBySerial( CInt( od_drinker[1] ) );
	if( !od_chief )
		return 0;
	endif
	if( od_chief.dead or od_chief.realm != od_who.realm or od_chief.serial == od_who.serial )
		return 0;
	endif
	if( Distance( od_chief, od_who ) > 8 )
		return 0;
	endif
	HealDamage( od_chief, CInt( od_dmg / 2 ) );
	PlayObjectCenteredEffect( od_chief, 0x373A, 10, 10 );
	return 1;

endfunction
