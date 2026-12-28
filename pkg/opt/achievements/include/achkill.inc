// achkill.inc -- the achievements' one call in scripts/misc/death.src (2026-12-27): a monster died. The hit list is copied out of
// the corpse here, before AdviseAttackers erases it; the counting happens in killcount.src.
use uo;
use os;
use basic;

const ACH_HIT_SECONDS := 300;		// a hit counts this long, as for the record book

function ACH_NpcDeath( ach_corpse )

	if( ach_corpse.realm == "britannia" )
		return 0;	// the old map: the test pens and the race plaza
	endif
	var ach_type := GetObjProperty( ach_corpse, "Type" );
	if( !ach_type )
		return 0;
	endif
	var ach_template := CStr( GetObjProperty( ach_corpse, "npctemplate" ) );
	if( SubStr( ach_template, 1, 1 ) == ":" )
		return 0;	// a package's own people, such as the adventurers of the town life
	endif
	if( GetObjProperty( ach_corpse, "master" ) or GetObjProperty( ach_corpse, "summoned" ) or GetObjProperty( ach_corpse, "guardkill" ) )
		return 0;
	endif
	if( GetObjProperty( ach_corpse, "rise" ) and !GetObjProperty( ach_corpse, "RiseLeavesLoot" ) )
		return 0;	// it gets up again: the last death counts
	endif

	var ach_hitters := array{};
	var ach_hitlist := GetObjProperty( ach_corpse, "Hitlist" );
	if( TypeOf( ach_hitlist ) == "Array" )
		foreach ach_hit in ach_hitlist
			if( CInt( ach_hit[3] ) + ACH_HIT_SECONDS > ReadGameClock() )
				ach_hitters.append( CInt( ach_hit[1] ) );
			endif
		endforeach
	endif
	var ach_killer := CInt( GetObjProperty( ach_corpse, "KilledBySerial" ) );
	if( ach_killer )
		ach_hitters.append( ach_killer );
	endif
	if( !ach_hitters.size() )
		return 0;
	endif
	Start_Script( ":achievements:killcount", array{ Lower( "kill." + CStr( ach_type ) ), ach_hitters } );
	return 1;

endfunction
