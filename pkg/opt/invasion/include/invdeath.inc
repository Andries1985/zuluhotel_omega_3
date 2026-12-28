// invdeath.inc -- an invader leaves nothing but a few silver coins (2026-12-27); the reward is the pot at the end.
use uo;
use util;

function INV_NpcDeath( inv_corpse )

	var inv_strength_v := CInt( GetObjProperty( inv_corpse, "#Invader" ) );
	if( inv_strength_v <= 0 )
		return 0;
	endif
	return CreateItemInContainer( inv_corpse, 0x0EF0, 5 * inv_strength_v + RandomInt( 10 * inv_strength_v ) );

endfunction
