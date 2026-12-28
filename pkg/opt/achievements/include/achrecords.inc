// achrecords.inc -- the achievements whose numbers the record book already keeps (2026-12-27). Words "rec.*".
// Read when the .goals window opens; the record book itself is only read.
use uo;
use basic;

include ":records:include/recstore";
include ":achievements:include/achcount";

function ACH_FromRecords( who )

	if( !ACH_Eligible( who ) )
		return 0;
	endif
	var ach_serial := who.serial;
	ACH_Set( who, "rec.kills", CInt( Rec_PersonProp( ach_serial, "Kills" ) ), 0 );
	ACH_Set( who, "rec.deaths", CInt( Rec_PersonProp( ach_serial, "Deaths" ) ), 0 );
	ACH_Set( who, "rec.gold", CInt( Rec_PersonProp( ach_serial, "Gold" ) ), 0 );
	ACH_Set( who, "rec.wins", CInt( Rec_PersonProp( ach_serial, "Wins" ) ), 0 );

	var ach_list := Rec_PersonProp( ach_serial, "Done" );
	if( TypeOf( ach_list ) != "Dictionary" )
		return 1;
	endif
	var ach_bosses := 0, ach_champ := 0, ach_class := 0, ach_skill130 := 0, ach_skill150 := 0;
	var ach_ids := ach_list.keys();
	foreach ach_id in ach_ids
		var ach_size := Len( ach_id );
		if( SubStr( ach_id, 1, 5 ) == "boss." )
			ach_bosses := ach_bosses + 1;
		elseif( ach_id == "champ" )
			ach_champ := 1;
		elseif( SubStr( ach_id, 1, 6 ) == "class." )
			var ach_level := CInt( SubStr( ach_id, ach_size, 1 ) );	// class.<class>.<level>, levels 1 to 6
			if( ach_level > ach_class )
				ach_class := ach_level;
			endif
		elseif( SubStr( ach_id, 1, 6 ) == "skill." )
			var ach_points := SubStr( ach_id, ach_size - 2, 3 );		// skill.<id>.<points>
			if( ach_points == "130" )
				ach_skill130 := ach_skill130 + 1;
			elseif( ach_points == "150" )
				ach_skill150 := ach_skill150 + 1;
			endif
		endif
	endforeach
	ACH_Set( who, "rec.bosses", ach_bosses, 0 );
	ACH_Set( who, "rec.champ", ach_champ, 0 );
	ACH_Set( who, "rec.class", ach_class, 0 );
	ACH_Set( who, "rec.skill130", ach_skill130, 0 );
	ACH_Set( who, "rec.skill150", ach_skill150, 0 );
	return 1;

endfunction
