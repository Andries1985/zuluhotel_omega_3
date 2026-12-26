// 2026-12-23: CloseDistance for a monster that runs up, casts on the way, looks for a new target when it can't see this one.
// Shared by dragonking, waterdragonking; it used to be pasted into each of them.
use npc;
use os;
use uo;

include "include/attributes";
include "include/anchors";

function CloseDistance( opponent )

	var sleepdelay := GetNpcMoveDelay(me);	// 2026-09-30: MoveSpeed template field / instance override / Dex default (attributes.inc)

		var anchor := GetObjProperty( me, PROPID_MOBILE_ANCHOR );
		var test := me.z;
//RETARGET IF NO LOS
if (!CheckLineOfSight( me, opponent) )
	if (GetObjProperty(me,"lastnolos") != opponent.name)
		if (runrandom(opponent))
			Sleepms(sleepdelay);
		endif
	endif
	SetObjProperty(me,"lastnolos",opponent.name);
	SetObjProperty( me, "#QuickStart", ReadGameClock() );	// 2026-12-21 (review): the setup is done already, a short start will do (ai/setup/modsetup.inc)
	RestartScript(me);
	return;
endif

var rolled := random (110);

	if ( 100 < rolled)
		SetObjProperty( me, "#QuickStart", ReadGameClock() );	// 2026-12-21 (review)
		RestartScript(me);
		return 0;
	endif

var rolling := random (150);
	if ( 100 < rolling)
		spellattack(opponent);
	endif
  
    case (Distance( me, opponent ))
        1:              // the most likely, so first 
        0:
            return 1;
        default:
            RunToward( opponent );
            Sleepms(sleepdelay);
		var test2 := me.z-test;
		if(test2 < -20 or test2 > 20)
		MoveObjectToLocation( me, anchor[1], anchor[2], anchor[5], anchor[6], MOVEOBJECT_FORCELOCATION );
		endif
            return 0;
    endcase

endfunction
