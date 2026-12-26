// nohealing.inc -- the Weeping Bull's wail (2026-12-17): for 4 seconds nobody else can heal the one who heard it. Every script that
// heals somebody other than its user asks here. Set by ai/combat/orcabilities.inc (OrcWail).

use uo;
use os;

include "include/pvprule";	// 2026-12-24: PvP_KeepsOut (the Grand Arena)

// 1 when this healing does nothing. Healing yourself always works.
function HealBlocked( nh_by, nh_who )

	if( !nh_by or !nh_who )
		return 0;
	endif
	if( nh_by.serial == nh_who.serial )
		return 0;
	endif
	if( PvP_KeepsOut( nh_by, nh_who ) )	// 2026-12-24
		SendSysMessage( nh_by, "Nobody can help or be helped from outside during a match in the arena." );
		return 1;
	endif
	if( ReadGameClock() >= CInt( GetObjProperty( nh_who, "#NoHealUntil" ) ) )
		return 0;
	endif
	if( !nh_by.isA( POLCLASS_NPC ) )
		SendSysMessage( nh_by, "The wail still rings in their ears: your healing does nothing." );
	endif
	return 1;

endfunction
