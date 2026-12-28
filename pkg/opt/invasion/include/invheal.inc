// invheal.inc -- healing somebody else during an invasion counts for the pot (2026-12-27). Call it BEFORE the healing: only what
// the patient really missed counts.
use uo;
use vitals;

function INV_Healed( inv_healer, inv_patient, inv_points )

	var inv_now := GetGlobalProperty( "#Invasion" );
	if( !inv_now )
		return 0;
	endif
	if( !inv_healer or !inv_patient )
		return 0;
	endif
	if( inv_healer.npctemplate or inv_patient.npctemplate or inv_healer.cmdlevel or inv_healer.serial == inv_patient.serial )
		return 0;
	endif
	if( inv_patient.realm != inv_now.realm )
		return 0;
	endif
	if( inv_patient.x < inv_now.x1 - 30 or inv_patient.x > inv_now.x2 + 30 or inv_patient.y < inv_now.y1 - 30 or inv_patient.y > inv_now.y2 + 30 )
		return 0;
	endif
	var inv_missing := CInt( ( GetVitalMaximumValue( inv_patient, "Life" ) - GetVital( inv_patient, "Life" ) ) / 100 );
	inv_points := CInt( inv_points );
	if( inv_points > inv_missing )
		inv_points := inv_missing;
	endif
	if( inv_points <= 0 )
		return 0;
	endif
	var inv_prop := "#InvH_" + inv_healer.serial;
	return SetGlobalProperty( inv_prop, CInt( GetGlobalProperty( inv_prop ) ) + inv_points );

endfunction
