// dragonbreath.inc -- what a breathing dragon breathes (2026-12-22, Dragonkin designer). Read by ai/combat/firecombatevent.inc (wild) and ai/tamed.src.
//   CProp BreathElement s<Fire|Air|Earth|Water|Necro|Holy>   fire without it
//   CProp BreathShare i<n>                                   the wild breath does health / n, health / 30 without it; a pet's follows in the same measure

// array{ element, colour of the bolt }
function BreathElement( br_npc )

	case( CStr( GetObjProperty( br_npc, "BreathElement" ) ) )
		"Air":		return array{ AIR, 1154 };
		"Earth":	return array{ EARTH, 1271 };
		"Water":	return array{ WATER, 1266 };
		"Necro":	return array{ NECRO, 1109 };
		"Holy":		return array{ HOLY, 1153 };
	endcase
	return array{ FIRE, 0 };

endfunction

function BreathDamage( br_npc, br_hp, br_part )

	var br_share := CInt( GetObjProperty( br_npc, "BreathShare" ) );
	if( br_share < 1 )
		br_share := 30;
	endif
	return CInt( br_hp * 30 / ( br_part * br_share ) );

endfunction
