// recnpcdeath.inc -- the record book's one call in scripts/misc/death.src (2026-12-26): a monster died. Everything is copied out of the
// corpse here, before AdviseAttackers erases its hit list; the counting happens in event.src.
use uo;
use os;
use basic;

const REC_HIT_SECONDS := 300;	// a hit counts this long, as for karma and fame (DELAY_TO_GET_KARMA_FAME)

function Rec_NpcDeath( rc_corpse )

	if( rc_corpse.realm == "britannia" )
		return 0;	// the old map: the test pens and the race plaza
	endif
	var rc_template := GetObjProperty( rc_corpse, "npctemplate" );
	if( !rc_template )
		return 0;
	endif
	if( SubStr( CStr( rc_template ), 1, 1 ) == ":" )
		return 0;	// a package's own people, such as the adventurers of the town life
	endif
	if( GetObjProperty( rc_corpse, "master" ) or GetObjProperty( rc_corpse, "WarriorForHire" ) )
		return 0;	// somebody's pet or hireling
	endif
	// a body that gets up again isn't dead yet: the last death counts (the Rat King)
	if( GetObjProperty( rc_corpse, "rise" ) and !GetObjProperty( rc_corpse, "RiseLeavesLoot" ) )
		return 0;
	endif

	var rc_hitters := array{}, rc_newest := 0, rc_newest_time := -1;
	var rc_hitlist := GetObjProperty( rc_corpse, "Hitlist" );
	if( TypeOf( rc_hitlist ) == "Array" )
		foreach rc_hit in rc_hitlist
			if( CInt( rc_hit[3] ) + REC_HIT_SECONDS > ReadGameClock() )
				rc_hitters.append( CInt( rc_hit[1] ) );
			endif
			if( CInt( rc_hit[3] ) > rc_newest_time )
				rc_newest := CInt( rc_hit[1] );
				rc_newest_time := CInt( rc_hit[3] );
			endif
		endforeach
	endif
	var rc_killer := CInt( GetObjProperty( rc_corpse, "KilledBySerial" ) );
	if( !rc_killer )
		rc_killer := rc_newest;		// poison and the like: whoever hit it last
	endif
	if( !rc_killer )
		return 0;
	endif
	Start_Script( ":records:event", array{ "kill", rc_killer, CStr( rc_template ), rc_hitters } );
	return 1;

endfunction
