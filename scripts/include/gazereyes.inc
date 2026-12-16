// gazereyes.inc -- the Eye Tyrant Matriarch's seven eyes (2026-12-14, Beholders rework).
//
// A caster with CProp Eyes opens one of its eyes every time its AI casts (npccast.inc cast_offensive_spell), so its
// cast chance (cast_pct), its casts a fight (num_casts) and its mana keep their meaning. Never the same eye twice in a
// row; the two mass eyes (storm, thunder) share one cooldown.
//   1 Sleep     the paralysing gaze (include/gazergaze.inc) for GazeMin to GazeMax seconds, at most once every
//               GazeEvery seconds (Free Action does not block it)
//   2 Drain     Mana Vampire on its target
//   3 Beam      Energy Bolt on its target
//   4 Storm     an Energy Bolt at every player and pet within 8 tiles in sight (the NPC area rules, NpcSmartAoE)
//   5 Lightning Lightning on its target
//   6 Thunder   Mass Call Lightning (the NPC special masscalllightning)
//   7 Holy      Holy Bolt on its target
//
// Included by include/npccast.inc, which provides castspell().

use uo;
use os;
use util;

include "include/gazergaze";

const GAZEREYE_MASS_DELAY := 10;
const GAZEREYE_STORM_RANGE := 8;

// 1 when an eye opened (it counts as a cast), 0 when none could.
function GazerEyeCast( ge_me, ge_target )

	var ge_clock := ReadGameClock();
	var ge_last := CInt( GetObjProperty( ge_me, "#LastEye" ) );
	var ge_mass_ready := ( ge_clock >= CInt( GetObjProperty( ge_me, "#NextMassEye" ) ) );
	var ge_gaze_target := 0;
	if( ge_clock >= CInt( GetObjProperty( ge_me, "#NextGaze" ) ) )
		ge_gaze_target := GazerGazeTarget( ge_me, ge_target );
	endif

	var ge_open := array;
	var ge_eye;
	for( ge_eye := 1; ge_eye <= 7; ge_eye := ge_eye + 1 )
		if( ge_eye != ge_last )
			if( ge_eye == 1 )
				if( ge_gaze_target )
					ge_open.append( ge_eye );
				endif
			elseif( ge_eye == 4 or ge_eye == 6 )
				if( ge_mass_ready )
					ge_open.append( ge_eye );
				endif
			else
				ge_open.append( ge_eye );
			endif
		endif
	endfor
	if( !ge_open.size() )
		return 0;
	endif
	ge_eye := ge_open[ RandomInt( ge_open.size() ) + 1 ];
	SetObjProperty( ge_me, "#LastEye", ge_eye );

	case( ge_eye )
		1:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its sleep eye*" );
			SetObjProperty( ge_me, "#NextGaze", ge_clock + CInt( GetObjProperty( ge_me, "GazeEvery" ) ) );
			return GazerGaze( ge_me, ge_gaze_target, GazerGazeSeconds( ge_me ) );
		2:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its draining eye*" );
			return castspell( ge_me, ge_target, "manavamp" );
		3:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its burning eye*" );
			return castspell( ge_me, ge_target, "ebolt" );
		4:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its storm eye*" );
			SetObjProperty( ge_me, "#NextMassEye", ge_clock + GAZEREYE_MASS_DELAY );
			return GazerEyeStorm( ge_me );
		5:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its lightning eye*" );
			return castspell( ge_me, ge_target, "lightning" );
		6:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its thunder eye*" );
			SetObjProperty( ge_me, "#NextMassEye", ge_clock + GAZEREYE_MASS_DELAY );
			return castspell( ge_me, ge_target, "masscalllightning" );
		7:
			PrintTextAbove( ge_me, "*" + ge_me.name + " opens its holy eye*" );
			return castspell( ge_me, ge_target, "holybolt" );
	endcase
	return 0;

endfunction

// An Energy Bolt at every valid victim in sight (no mass Energy Bolt spell exists).
function GazerEyeStorm( ge_me )

	var ge_near := ListMobilesInLineOfSight( ge_me, GAZEREYE_STORM_RANGE );
	ge_near := NpcSmartAoE( ge_me, ge_near );
	var ge_cast := 0;
	foreach ge_victim in ge_near
		if( !ge_victim.dead and !ge_victim.cmdlevel )
			if( castspell( ge_me, ge_victim, "ebolt" ) )
				ge_cast := ge_cast + 1;
			endif
		endif
	endforeach
	return ( ge_cast > 0 );

endfunction
