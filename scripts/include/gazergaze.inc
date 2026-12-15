// gazergaze.inc -- the gazers' paralysing gaze (2026-12-14, Beholders rework).
//
// Every gazer template (CProp Type sBeholder) carries GazeEvery / GazeMin / GazeMax. The gaze itself is used by
// ai/combat/npcabilities.inc (every gazer, on its own timer) and by include/gazereyes.inc (the Matriarch's sleep eye).
//   - at a player within GAZE_RANGE tiles in line of sight (never a pet, a GM, a ghost or a hidden player)
//   - paralysed GazeMin to GazeMax seconds; Free Action does NOT block it (the gazers' thing)
//   - a gazed player cannot be gazed again by ANY gazer for GAZE_LOCKOUT seconds after the paralysis, so a pack
//     can never chain-lock anyone

use uo;
use os;
use util;

include "include/dotempmods";		// CanMod, DoTempMod
include "include/client";
include "include/areas";		// IsInSafeArea

const GAZE_RANGE   := 8;
const GAZE_LOCKOUT := 20;

// The player this gazer can gaze at now: its opponent if that is a valid player, else the first valid player in
// range. 0 when there is none.
function GazerGazeTarget( gz_me, gz_opponent )

	if( gz_opponent )
		if( GazerCanGaze( gz_me, gz_opponent ) )
			return gz_opponent;
		endif
	endif
	var gz_near := ListMobilesInLineOfSight( gz_me, GAZE_RANGE );
	foreach gz_mob in gz_near
		if( GazerCanGaze( gz_me, gz_mob ) )
			return gz_mob;
		endif
	endforeach
	return 0;

endfunction

function GazerCanGaze( gz_me, gz_who )

	if( gz_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( gz_who.dead or gz_who.cmdlevel or gz_who.hidden or gz_who.concealed )
		return 0;
	endif
	if( Distance( gz_me, gz_who ) > GAZE_RANGE )
		return 0;
	endif
	if( ReadGameClock() < CInt( GetObjProperty( gz_who, "#GazedUntil" ) ) )
		return 0;
	endif
	if( !CanMod( gz_who, "p" ) )
		return 0;		// already paralysed by something else
	endif
	if( IsInSafeArea( gz_who ) )
		return 0;
	endif
	if( !CheckLineOfSight( gz_me, gz_who ) )
		return 0;
	endif
	return 1;

endfunction

// Paralyse gz_target for gz_secs seconds. 1 when the gaze landed.
function GazerGaze( gz_me, gz_target, gz_secs )

	gz_secs := CInt( gz_secs );
	if( gz_secs < 1 )
		gz_secs := 1;
	endif
	SetObjProperty( gz_target, "#GazedUntil", ReadGameClock() + gz_secs + GAZE_LOCKOUT );
	PrintTextAbove( gz_me, "*" + gz_me.name + " fixes its gaze on " + gz_target.name + "*" );
	PrintTextAbovePrivate( gz_target, "The gaze holds you fast!", gz_target );
	PlaySoundEffect( gz_target, SFX_SPELL_PARALYZE );
	PlayObjectCenteredEffect( gz_target, FX_SPELL_PARALYZE, 10, 10 );
	DoTempMod( gz_target, "p", 1, gz_secs );
	return 1;

endfunction

// The gaze length a gazer's template sets (GazeMin to GazeMax seconds).
function GazerGazeSeconds( gz_me )

	var gz_min := CInt( GetObjProperty( gz_me, "GazeMin" ) );
	var gz_max := CInt( GetObjProperty( gz_me, "GazeMax" ) );
	if( gz_min < 1 )
		gz_min := 1;
	endif
	if( gz_max < gz_min )
		gz_max := gz_min;
	endif
	return gz_min + RandomInt( gz_max - gz_min + 1 );

endfunction
