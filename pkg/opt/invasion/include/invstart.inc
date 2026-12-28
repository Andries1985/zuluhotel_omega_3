// invstart.inc -- starts an invasion (2026-12-27), for .invasion and the timer.
use uo;
use os;

include "include/areas";
include ":invasion:include/invcore";

// Returns "" when it goes, else why not. inv_by: who did it, for the log.
function INV_Begin( inv_town_id, inv_family_id, inv_strength_v, inv_by )

	if( INV_Running() )
		return "There is an invasion already.";
	endif
	var inv_town_v := INV_LoadTown( inv_town_id );
	if( !inv_town_v )
		return "towns.cfg has no such town, or it has no Entry or Post.";
	endif
	inv_strength_v := CInt( inv_strength_v );
	if( inv_strength_v < 1 or inv_strength_v > 5 )
		return "The strength goes from 1 to 5.";
	endif
	var inv_family_v := INV_LoadFamily( inv_family_id, inv_strength_v );
	if( !inv_family_v )
		return "families.cfg has no such family, or a line for strength " + inv_strength_v + " is missing.";
	endif
	var inv_spot := struct{ x := inv_town_v.square.x, y := inv_town_v.square.y, z := inv_town_v.square.z, realm := inv_town_v.realm };
	if( IsInSafeArea( inv_spot ) )
		return inv_town_v.name + " is a safe area, nobody can fight there.";
	endif

	set_critical( 1 );
	if( GetGlobalProperty( INVC_NOW ) )
		set_critical( 0 );
		return "There is an invasion already.";
	endif
	EraseGlobalProperty( INVC_HALT );
	SetGlobalProperty( INVC_NOW, struct{ town := inv_town_v.id, name := inv_town_v.name, realm := inv_town_v.realm,
		x1 := inv_town_v.x1, y1 := inv_town_v.y1, x2 := inv_town_v.x2, y2 := inv_town_v.y2,
		family := inv_family_v.id, foes := inv_family_v.name, strength := inv_strength_v,
		stage := "warning", wave := 0, waves := 0, alive := 0, ends := 0 } );
	var inv_script := Start_Script( ":invasion:director", array{ inv_town_v.id, inv_family_v.id, inv_strength_v } );
	if( !inv_script )
		EraseGlobalProperty( INVC_NOW );
		set_critical( 0 );
		return "The script did not start: " + inv_script.errortext;
	endif
	SetGlobalProperty( INVC_PID, inv_script.pid );
	set_critical( 0 );
	SetGlobalProperty( INVC_LAST, inv_town_v.id );
	SysLog( "invasion: " + inv_family_v.name + ", strength " + inv_strength_v + ", against " + inv_town_v.name + ", started by " + inv_by );
	return "";

endfunction
