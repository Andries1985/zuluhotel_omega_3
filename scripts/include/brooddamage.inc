// brooddamage.inc -- the Broodkin bosses' damage rules (2026-12-15). Included by include/damages.inc: ApplyTheDamage calls
// BroodDamageTaken for a defender whose template has CProp BroodHook i1, and BroodDamageDealt for every NPC attacker.
// The "#" values are set by ai/combat/broodabilities.inc.

use uo;
use os;
use vitals;

include "include/orcdamage";	// 2026-12-17: the orc clans' rules

// What is left of dmg for a Broodkin boss, 0 for nothing.
function BroodDamageTaken( bd_who, bd_by, bd_dmg, bd_type )

	bd_dmg := OrcDamageTaken( bd_who, bd_by, bd_dmg, bd_type );	// 2026-12-17
	if( bd_dmg < 1 )
		return 0;
	endif

	// the Great Hierophant (0 while a serpent lives), the Broodlord (50 while a broodling lives)
	var bd_take := GetObjProperty( bd_who, "#BroodTake" );
	if( bd_take != error )
		if( CInt( bd_take ) <= 0 )
			BroodGrudge( bd_who, bd_by );
			PrintTextAbove( bd_who, "*cannot be hurt*" );
			return 0;
		endif
		bd_dmg := CInt( bd_dmg * CInt( bd_take ) / 100 );
	endif

	// the Knight-Errant takes 40% of it: array{ serial, until }. Never his last hit point, so a kill is always credited.
	// 2026-12-17: two more values say how many percent and within how many tiles (the orc Elite Guard: 33, 4)
	var bd_guard := GetObjProperty( bd_who, "#BroodGuard" );
	if( TypeOf( bd_guard ) == "Array" )
		if( ReadGameClock() <= CInt( bd_guard[2] ) )
			var bd_knight := SystemFindObjectBySerial( CInt( bd_guard[1] ) );
			if( bd_knight )
				if( !bd_knight.dead )
					var bd_part := 40, bd_near := 8;
					if( bd_guard.size() >= 4 )
						bd_part := CInt( bd_guard[3] );
						bd_near := CInt( bd_guard[4] );
					endif
					if( Distance( bd_knight, bd_who ) <= bd_near )
						var bd_share := CInt( bd_dmg * bd_part / 100 );
						var bd_left := CInt( GetHP( bd_knight ) ) - 1;
						if( bd_share > bd_left )
							bd_share := bd_left;
						endif
						if( bd_share > 0 )
							Damages_RawDamageChunked( bd_knight, bd_share );
							bd_dmg := bd_dmg - bd_share;
						endif
					endif
				endif
			endif
		endif
	endif

	// the Brood Matriarch's prayer: the hardest single hit so far
	var bd_max := GetObjProperty( bd_who, "#BroodMaxHit" );
	if( bd_max != error )
		if( bd_dmg > CInt( bd_max ) )
			SetObjProperty( bd_who, "#BroodMaxHit", bd_dmg );
		endif
	endif

	// the Queen's cold blood
	if( CInt( bd_type ) & 0x0008 )
		SetObjProperty( bd_who, "#BroodCold", CInt( GetObjProperty( bd_who, "#BroodCold" ) ) + bd_dmg );
	endif

	// from here on only a player's damage counts, a pet's for its master
	if( !bd_by )
		return bd_dmg;
	endif
	var bd_player := bd_by;
	if( bd_player.isA( POLCLASS_NPC ) )
		bd_player := FindMaster( bd_by );
	endif
	if( !bd_player )
		return bd_dmg;
	endif
	if( bd_player.isA( POLCLASS_NPC ) )
		return bd_dmg;
	endif

	var bd_tally := GetObjProperty( bd_who, "#BroodTally" );
	if( TypeOf( bd_tally ) != "Dictionary" )
		bd_tally := dictionary;
	endif
	bd_tally[bd_player.serial] := CInt( bd_tally[bd_player.serial] ) + bd_dmg;
	SetObjProperty( bd_who, "#BroodTally", bd_tally );

	// the Great Hierophant's balance: this player did too much alone, so this hit heals him
	if( CInt( GetObjProperty( bd_who, "#BroodHealFrom" ) ) == bd_player.serial )
		EraseObjProperty( bd_who, "#BroodHealFrom" );
		BroodGrudge( bd_who, bd_by );
		HealDamage( bd_who, bd_dmg );
		PrintTextAbove( bd_who, "*the blow heals him: share the work*" );
		return 0;
	endif

	// the Justicar's judgement: half of it comes back
	var bd_judged := GetObjProperty( bd_who, "#Judged" );
	if( TypeOf( bd_judged ) == "Array" )
		if( CInt( bd_judged[1] ) == bd_player.serial and ReadGameClock() <= CInt( bd_judged[2] ) )
			if( !bd_player.dead )
				ApplyTheDamage( bd_player, bd_who, CInt( bd_dmg / 2 ), DMGID_NO_RESIST );
			endif
		endif
	endif

	return bd_dmg;

endfunction

// A blow that does no damage never reaches the hit list, which is how a side notices that a friend turned on it
// (ai/main/feud.inc FeudFriend, 2 minutes). Noted here instead.
function BroodGrudge( bd_who, bd_by )

	var bd_side := GetObjProperty( bd_who, "Feud" );
	if( !bd_side or !bd_by )
		return 0;
	endif
	var bd_player := bd_by;
	if( bd_player.isA( POLCLASS_NPC ) )
		bd_player := FindMaster( bd_by );
	endif
	if( !bd_player )
		return 0;
	endif
	SetObjProperty( bd_player, "#FeudGrudge" + bd_side, ReadGameClock() + 120 );
	return 1;

endfunction

// An NPC attacker with #BroodHit (the Insect Lord) or #HiveHit (the Matriarch's hive) does that percentage of its damage until
// #BroodHitUntil or #HiveHitUntil; both count when it has both.
function BroodDamageDealt( bd_by, bd_dmg, bd_who )

	bd_dmg := OrcDamageDealt( bd_by, bd_dmg, bd_who );	// 2026-12-17
	bd_dmg := BroodDamageShare( bd_by, bd_dmg, "#BroodHit" );
	return BroodDamageShare( bd_by, bd_dmg, "#HiveHit" );

endfunction

function BroodDamageShare( bd_by, bd_dmg, bd_prop )

	var bd_hit := GetObjProperty( bd_by, bd_prop );
	if( !bd_hit )
		return bd_dmg;
	endif
	if( ReadGameClock() > CInt( GetObjProperty( bd_by, bd_prop + "Until" ) ) )
		EraseObjProperty( bd_by, bd_prop );
		EraseObjProperty( bd_by, bd_prop + "Until" );
		return bd_dmg;
	endif
	return CInt( bd_dmg * CInt( bd_hit ) / 100 );

endfunction
