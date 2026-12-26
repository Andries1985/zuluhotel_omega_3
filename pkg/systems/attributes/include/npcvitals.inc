// npcvitals.inc -- NPC template HITS/MANA/STAM lookup plus the per-instance override API.
//
// 2026-09-30: replaces the retired CustomHitsLevel/CustomManaLevel/CustomStaminaLevel CProps.
// Every NpcTemplate in config/npcdesc.cfg now carries explicit HITS/MANA/STAM fields (plain
// numbers or dice strings). The value resolved for an instance lives x100 (engine fixed-point)
// in the "RolledNpcVitals" dictionary CProp, keyed "HITS"/"MANA"/"STAM". That dictionary is both
// the dice-roll cache and the override slot: whatever is in it wins over the template field, so a
// tool that wants to raise a boss's ceiling just writes the entry (SetNpcVitalOverride).
// 2026-09-30: the same lookup serves the HITSREGEN / MANAREGEN / STAMREGEN fields (points per
// minute, decimals allowed): x100 is exactly the engine's hundredths-per-minute regen unit, and
// modsetup.inc applies it as the "template" regen-rate mod.

use uo;
use cfgfile;
use util;          // RandomDiceRoll
use vitals;        // RecalcVitals

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/attributes";

const NPCVITALS_CACHE_CPROP := "RolledNpcVitals";


// x100 value for this instance: cached/override entry first, else the template field (a dice
// string is rolled once and cached so it never drifts). Returns -1 when the template has no such
// field -- distinct from an explicit 0.
function GetNpcVitalSetting( who, vitalfield )

	var cache := GetObjProperty( who, NPCVITALS_CACHE_CPROP );
	if( !cache )
		cache := dictionary;
	endif

	if( cache.exists( vitalfield ) )
		return Cint( cache[vitalfield] );
	endif

	var elem := NpcDescElem( who.npctemplate );	// 2026-12-25: a package's NPCs too
	if( !elem )
		return -1;
	endif
	var raw := GetConfigString( elem, vitalfield );
	if( !raw )
		return -1;
	endif

	var value;
	if( Find( raw, "d", 1 ) )
		value := RandomDiceRoll( raw );
		if( value.errortext )
			value := 0;
		endif
		value := Cint( value ) * 100;
	else
		value := Cint( CDbl( raw ) * 100 + 0.5 );	// 2026-09-30: decimals allowed (HITSREGEN 2.5 -> 250); +0.5 rounds, Cint alone truncates 1.15 to 114
	endif

	cache.insert( vitalfield, value );
	SetObjProperty( who, NPCVITALS_CACHE_CPROP, cache );

	return value;

endfunction

// Per-instance ceiling in real points (300 = 300 HP). Recalcs the vital; callers fill the
// current value themselves (SetHp/SetMana/SetStamina) if they want it topped up.
function SetNpcVitalOverride( who, vitalfield, points )

	var cache := GetObjProperty( who, NPCVITALS_CACHE_CPROP );
	if( !cache )
		cache := dictionary;
	endif

	cache.insert( vitalfield, Cint( CDbl( points ) * 100 + 0.5 ) );	// 2026-09-30: decimals allowed, rounded
	SetObjProperty( who, NPCVITALS_CACHE_CPROP, cache );

	// 2026-09-30: the regen fields are read by modsetup.inc at AI (re)start, not by the max-value
	// hooks, so a recalc here would be wasted work on the spawn path.
	if( Find( vitalfield, "REGEN", 1 ) )
		return 1;
	endif

	return RecalcVitals( who );

endfunction

// The instance's resolved value in real points, or -1 if nothing has been resolved yet.
// 2026-09-30: returns a Double when the value is not a whole number (HITSREGEN 2.5), an Integer
// otherwise, so CStr() of it matches what the template line says.
function GetNpcVitalOverride( who, vitalfield )

	var cache := GetObjProperty( who, NPCVITALS_CACHE_CPROP );
	if( cache and cache.exists( vitalfield ) )
		var hundredths := Cint( cache[vitalfield] );
		if( hundredths % 100 )
			return CDbl( hundredths ) / 100;
		endif
		return hundredths / 100;
	endif

	return -1;

endfunction

// Drops the instance entry so the next calc re-reads (and re-rolls) the template field.
function ClearNpcVitalOverride( who, vitalfield )

	var cache := GetObjProperty( who, NPCVITALS_CACHE_CPROP );
	if( !cache or !cache.exists( vitalfield ) )
		return 0;
	endif

	cache.erase( vitalfield );
	if( cache.size() )
		SetObjProperty( who, NPCVITALS_CACHE_CPROP, cache );
	else
		EraseObjProperty( who, NPCVITALS_CACHE_CPROP );
	endif

	return RecalcVitals( who );

endfunction

// Raw template field as written in npcdesc.cfg ("300", "1d20+180"), or "" if absent.
function GetNpcVitalTemplateValue( who, vitalfield )

	var elem := NpcDescElem( who.npctemplate );
	if( !elem )
		return "";
	endif
	var raw := GetConfigString( elem, vitalfield );
	if( !raw )
		return "";
	endif

	return raw;

endfunction
