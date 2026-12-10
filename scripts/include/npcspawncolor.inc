// npcspawncolor.inc -- a random hue for an NPC when it first spawns.
//
// 2026-12-09: one place for the npcdesc.cfg hue keys, called by the AI setup includes
// (scripts/ai/setup/setup, spellsetup, killpcssetup, archersetup, animalsetup):
//   colorlist   2164 1161 0x845    one hue picked from the list (decimal or 0x hex)
//   colorrange  1100 1200          any hue from low to high, both ends included
// colorlist wins when a template has both. Before this, colorrange could never roll its top
// value (Random(high - low) + low) and left truecolor at the template hue, so anything that
// restores the true colour put the NPC back to it.

use uo;
use basic;
use util;

// Returns the hue set, or -1 when the template has neither key (the NPC keeps its template Color).
function ApplySpawnHue( mob, npcelem )

	var hue := -1;

	if( npcelem.colorlist )
		var hues := SplitWords( npcelem.colorlist );
		if( len( hues ) )
			hue := CInt( hues[ RandomInt( len( hues ) ) + 1 ] );
		endif
	elseif( npcelem.colorrange )
		var parms := SplitWords( npcelem.colorrange );
		var low  := CInt( parms[1] );
		var high := CInt( parms[2] );
		if( high < low )
			var swap := low;
			low  := high;
			high := swap;
		endif
		hue := low + RandomInt( ( high - low ) + 1 );
	endif

	if( hue < 0 )
		return -1;
	endif

	mob.color     := hue;
	mob.truecolor := hue;
	SetObjProperty( mob, "color", hue );	// kept: the old colorrange code stored it too

	return hue;

endfunction
