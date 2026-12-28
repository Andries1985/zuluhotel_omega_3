// 2026-12-23: CloseDistance for a caster that keeps its distance while it has mana and casts left, else closes in.
// The script needs its own "var runaway".
// Shared by bardok, spellkillpcs; it used to be pasted into each of them.
use npc;
use os;
use uo;

include "include/attributes";
include "include/anchors";

function CloseDistance( opponent )

//	return 1 if we DON'T need to move
//	return 0 if we DO need to move

	var sleepdelay := GetNpcMoveDelay(me);	// 2026-09-30: MoveSpeed template field / instance override / Dex default (attributes.inc)

	var d:=distance(me,opponent);
	if ( d > 10 )
		WalkToward( opponent );
		Sleepms(sleepdelay);
		return 0;
	endif

    case (d)
        1:              // the most likely, so first 
        0:
		if ( runaway < 15 )
			if (CasterKeepsDistance())	// 2026-12-06: mana AND casts left (num_casts)
				RunAwayFrom( opponent );
				Sleepms(sleepdelay);
				return 3;
			endif
			runaway := runaway + 1;
			if (runaway == 15)
				turntoward( opponent );
			endif
		endif
            	return 1;
	default:
		runaway := 0;
		if (!CasterKeepsDistance())	// 2026-12-06: out of mana or casts: close in and fight
			WalkToward( opponent );
			Sleepms(sleepdelay);
			return 0;
		elseif (!CheckLineOfSight( me, opponent) )
			if (runrandom(opponent))
			Sleepms(sleepdelay);
				return 2;
			endif
		else
			spellattack(opponent);
		endif
		return 1;
    endcase

endfunction
