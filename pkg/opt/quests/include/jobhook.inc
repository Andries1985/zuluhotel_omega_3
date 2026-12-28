// jobhook.inc -- the town jobs' one call in scripts/misc/death.src (2026-12-27): a monster died. Only when somebody on its hit list (or the
// owner of a pet on it) has a hunting job does anything start; the counting happens in jobkill.src. Before AdviseAttackers, which erases the hit list.
use uo;
use os;

const QJH_HIT_SECONDS := 300;	// a hit counts this long, as for karma and fame

function QJH_NpcDeath( qh_corpse )

	var qh_type := GetObjProperty( qh_corpse, "Type" );
	if( !qh_type or qh_type == "Townsfolk" )
		return 0;
	endif
	var qh_template := CStr( GetObjProperty( qh_corpse, "npctemplate" ) );
	if( qh_template[1] == ":" or qh_corpse.realm == "britannia" )
		return 0;	// a package's own people, and the old map with the test pens
	endif
	if( GetObjProperty( qh_corpse, "master" ) or GetObjProperty( qh_corpse, "WarriorForHire" ) or GetObjProperty( qh_corpse, "summoned" ) )
		return 0;
	endif
	// a body that gets up again isn't dead yet: the last death counts
	if( GetObjProperty( qh_corpse, "rise" ) and !GetObjProperty( qh_corpse, "RiseLeavesLoot" ) )
		return 0;
	endif

	var qh_hunters := array{};
	var qh_serials := array{ CInt( GetObjProperty( qh_corpse, "KilledBySerial" ) ) };
	var qh_hitlist := GetObjProperty( qh_corpse, "Hitlist" );
	if( TypeOf( qh_hitlist ) == "Array" )
		foreach qh_hit in qh_hitlist
			if( CInt( qh_hit[3] ) + QJH_HIT_SECONDS > ReadGameClock() )
				qh_serials.append( CInt( qh_hit[1] ) );
			endif
		endforeach
	endif
	foreach qh_serial in qh_serials
		if( !qh_serial )
			continue;
		endif
		var qh_who := SystemFindObjectBySerial( qh_serial );
		if( !qh_who )
			continue;
		endif
		if( qh_who.npctemplate )	// a pet fights for its owner
			qh_who := SystemFindObjectBySerial( CInt( GetObjProperty( qh_who, "master" ) ) );
		endif
		if( !qh_who )
			continue;
		endif
		if( GetObjProperty( qh_who, "QJobHunt" ) and !( qh_who.serial in qh_hunters ) )
			qh_hunters.append( qh_who.serial );
		endif
	endforeach
	if( qh_hunters.size() )
		Start_Script( ":quests:jobkill", array{ qh_type, qh_template, qh_hunters } );
	endif
	return 1;

endfunction
