// 2026-12-23: CloseDistance for a monster that walks up to the target (the player killers' own wording of close_walk).
// Shared by barracoon, chaoskillpcs, killpcs, mimickillpcs; it used to be pasted into each of them.
use npc;
use os;
use uo;

include "include/attributes";

function CloseDistance( opponent )

	var sleepdelay := GetNpcMoveDelay(me);	// 2026-09-30: MoveSpeed template field / instance override / Dex default (attributes.inc)

	if( Distance( me, opponent ) <= 1)
		return 1;
	else
		WalkToward( opponent );
		Sleepms(sleepdelay);
		return 0;
	endif

endfunction
