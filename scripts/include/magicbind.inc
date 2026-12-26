// 2026-12-12: magic binding - a creature held by Control Undead, Spellbind or Animate Dead.
//
// The spell saves the end of the binding on the creature ("MagicBindUntil", game clock, durable). The spell's
// own script ends it on time; the pet AI (tamed.src) ends it too when that script is gone, which is what a
// restart does: the creature used to come back as an ordinary pet of the caster for as long as it was fed.
//
// Ending a binding:
//   - Animate Dead: the creature dies (it was a corpse).
//   - Spellbind on another player's pet: the pet goes back to that player (online or not).
//   - Anything else: the creature goes back to its own AI, with no master, and cannot be tamed for 5 minutes.
// Releasing the creature, or the hunger release, ends the binding the same way.

use uo;
use os;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg

const MAGICBIND_UNTIL_PROP	:= "MagicBindUntil";
const MAGICBIND_PREVMASTER_PROP	:= "MagicBindPrevMaster";


function MagicBind_Start( npc, duration, prev_master_serial := 0 )

	var ends := ReadGameClock() + CInt(duration);
	SetObjProperty( npc, MAGICBIND_UNTIL_PROP, ends );
	if( prev_master_serial )
		SetObjProperty( npc, MAGICBIND_PREVMASTER_PROP, CInt(prev_master_serial) );
	else
		EraseObjProperty( npc, MAGICBIND_PREVMASTER_PROP );
	endif
	return ends;

endfunction


function MagicBind_Until( npc )

	return CInt( GetObjProperty( npc, MAGICBIND_UNTIL_PROP ) );

endfunction


// Returns 0 when there was no binding to end, 1 when the creature went back to its own AI, 2 when it went
// back to the player it was taken from, 3 when an animated corpse died. When it returns 1 or 2 the creature's
// script has been restarted: a pet AI that calls this on itself must stop right after.
function MagicBind_End( npc )

	if( !npc )
		return 0;
	elseif( npc.dead )
		return 0;
	elseif( !GetObjProperty( npc, MAGICBIND_UNTIL_PROP ) )
		return 0;
	endif

	EraseObjProperty( npc, MAGICBIND_UNTIL_PROP );

	if( GetObjProperty( npc, "animated" ) )
		var truename := GetObjProperty( npc, "AnimatedName" );
		if( truename )
			npc.name := truename;
		endif
		RevokePrivilege( npc, "invul" );
		npc.kill();
		return 3;
	endif

	var orig_script := GetObjProperty( npc, "charmed" );
	var prev_master := CInt( GetObjProperty( npc, MAGICBIND_PREVMASTER_PROP ) );
	EraseObjProperty( npc, "charmed" );
	EraseObjProperty( npc, MAGICBIND_PREVMASTER_PROP );

	if( prev_master )
		var owner := SystemFindObjectBySerial( prev_master, SYSFIND_SEARCH_OFFLINE_MOBILES );
		if( owner )
			SetObjProperty( npc, "master", prev_master );
			npc.setmaster( owner );
			npc.script := "tamed";
			RestartScript( npc );
			PrintTextAbove( npc, "*returns to " + owner.name + "*" );
			return 2;
		endif
	endif

	if( TypeOf(orig_script) != "String" || !orig_script || orig_script == "tamed" )
		orig_script := NpcDescElem( npc.npctemplate ).script;
	endif

	npc.setmaster( 0 );
	EraseObjProperty( npc, "master" );
	SetObjProperty( npc, "tametimer", ReadGameClock() + 300 );
	npc.script := orig_script;
	RestartScript( npc );
	return 1;

endfunction
