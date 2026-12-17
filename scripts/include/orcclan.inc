// orcclan.inc -- clan mates and the boosts they give each other (2026-12-17, orc clans). Needs no "me".

use uo;
use os;

// The living monsters of a clan around a spot. Nobody's pets.
function OrcMatesOf( om_clan, om_x, om_y, om_z, om_range, om_realm )

	var om_found := array{};
	foreach om_mob in ListMobilesNearLocation( om_x, om_y, om_z, om_range, om_realm )
		if( om_mob.isA( POLCLASS_NPC ) )
			if( GetObjProperty( om_mob, "Clan" ) == om_clan )
				if( !om_mob.dead and !om_mob.hidden and om_mob.script != "tamed" )
					om_found.append( om_mob );
				endif
			endif
		endif
	endforeach
	return om_found;

endfunction

// om_percent of its damage for om_secs (brooddamage.inc, #HiveHit). Standard, banner, war horn and shout do not add up: the biggest
// counts, and the mark of a fallen standard (under 100) gives way to any of them.
function OrcBoost( om_mob, om_percent, om_secs )

	var om_now := ReadGameClock();
	if( om_now <= CInt( GetObjProperty( om_mob, "#HiveHitUntil" ) ) )
		if( CInt( GetObjProperty( om_mob, "#HiveHit" ) ) > om_percent )
			return 0;
		endif
		if( CInt( GetObjProperty( om_mob, "#HiveHit" ) ) == om_percent and CInt( GetObjProperty( om_mob, "#HiveHitUntil" ) ) >= om_now + om_secs )
			return 0;
		endif
	endif
	SetObjProperty( om_mob, "#HiveHit", om_percent );
	SetObjProperty( om_mob, "#HiveHitUntil", om_now + om_secs );
	return 1;

endfunction
