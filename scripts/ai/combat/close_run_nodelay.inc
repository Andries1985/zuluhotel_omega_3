// 2026-12-23: CloseDistance for a monster that runs up to the target without a step delay.
// Shared by cat, crier, townguard, wolf; it used to be pasted into each of them.
use npc;
use uo;

function CloseDistance( opponent )

    case (Distance( me, opponent ))
        1:              // the most likely, so first 
        0:
            return 1;
        default:
            RunToward( opponent );
            return 0;
    endcase

endfunction
