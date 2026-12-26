// 2026-12-23: CloseDistance for a monster that walks the last two tiles, runs when further away.
// Shared by cstguard, menogguard; it used to be pasted into each of them.
use npc;
use uo;

function CloseDistance( opponent )
    case (Distance( me, opponent ))
        1:              // the most likely, so first 
        0:
            return 1;
        
        2:
            WalkToward( opponent );
            return 0;

        default:
            RunToward( opponent );
            return 0;
    endcase
endfunction
