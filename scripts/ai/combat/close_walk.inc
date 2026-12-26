// 2026-12-23: CloseDistance for a monster that walks up to the target, at the monster's own step delay.
// Shared by assassinkillpcs, barker, doppel, dumbkillpcs, killany, slime, spiders, vortexai; it used to be pasted into each of them.
use npc;
use os;
use uo;

include "include/attributes";

function CloseDistance( opponent )
	var sleepdelay := GetNpcMoveDelay(me);	// 2026-09-30: MoveSpeed template field / instance override / Dex default (attributes.inc)

    case (Distance( me, opponent ))
        1:              // the most likely, so first 
        0:
            return 1;
        default:
            WalkToward( opponent );
            Sleepms(sleepdelay);
            return 0;
    endcase
    

endfunction
