// 2026-12-09 (Elementals designer): an NPC template can give a protection CProp as a dice string, e.g.
//	CProp	FireProtection	s1d21+99
// The engine stores that as the string "1d21+99". RollTemplateCProps turns each listed CProp that still holds a
// string into a rolled whole number. It runs on every AI start (ai/setup/modsetup.inc), but only a string is rolled,
// so the number stays for the NPC's life (restarts included). Readers (spelldata.inc, damages.inc, the hit scripts)
// then see a plain integer as before.
// Needs include "include/random" (RandomDiceStr) in the including script; modsetup.inc has it.

function NpcRollPropNames()

	// 2026-12-11: tamableAt (the per-NPC tame skill taming.src reads before the template's tameskill): the slimes
	// carry it as a dice string, so each spawn rolls its own tame skill inside the card's band
	return { "FireProtection", "WaterProtection", "AirProtection", "EarthProtection", "NecroProtection",
	// 2026-12-21 (Mounts designer): the bard and thief difficulties too, so each mount rolls them inside its rung's band
	// (provocation, peacemaking, taunt, snooping and stealing read the CProp before the template field)
	         "HolyProtection", "PhysicalProtection", "PermPoisonImmunity", "Permmr", "tamableAt",
	         "provoke", "peacemake", "entice", "snoopme", "stealme" };

endfunction

function RollTemplateCProps( roll_mob )

	if( !roll_mob.isA(POLCLASS_NPC) )
		return 0;
	endif

	var rolled := 0;
	var roll_names := NpcRollPropNames();
	foreach roll_name in roll_names
		var roll_val := GetObjProperty( roll_mob, roll_name );
		if( TypeOf(roll_val) == "String" )
			if( Find( Lower(roll_val), "d", 1 ) )
				SetObjProperty( roll_mob, roll_name, CInt( RandomDiceStr( Lower(roll_val) ) ) );
			else
				SetObjProperty( roll_mob, roll_name, CInt( roll_val ) );
			endif
			rolled := rolled + 1;
		endif
	endforeach

	return rolled;

endfunction
