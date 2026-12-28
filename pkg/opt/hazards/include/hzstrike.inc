// hzstrike.inc -- the warning and the hit of a hazard spot (2026-12-27). Only players and their pets are hurt,
// never staff, and a hit always leaves at least 1 hit point.
use uo;
use os;
use util;
use math;
use vitals;

include "include/spelldata";
include "include/spellprots";
include "include/dotempmods";
include "include/attributes";
include ":hazards:include/hzcore";

function HZ_IsVictim( hz_mob )

	if( !hz_mob or hz_mob.dead or hz_mob.concealed )
		return 0;
	endif
	if( !hz_mob.isa( POLCLASS_NPC ) )
		return hz_mob.cmdlevel ? 0 : 1;
	endif
	var hz_owner := PetOwnerPlayer( hz_mob );
	if( !hz_owner )
		return 0;
	endif
	return hz_owner.cmdlevel ? 0 : 1;

endfunction

function HZ_Victims( hz_item )

	var hz_list := array{};
	var hz_near := ListMobilesNearLocationEx( hz_item.x, hz_item.y, LIST_IGNORE_Z, HZ_Range( hz_item ), LISTEX_FLAG_NORMAL + LISTEX_FLAG_HIDDEN, hz_item.realm );
	foreach hz_mob in hz_near
		if( HZ_IsVictim( hz_mob ) )
			// same floor, and not through a wall
			if( Abs( hz_mob.z - hz_item.z ) <= 10 and CheckLineOfSight( hz_item, hz_mob ) )
				hz_list.append( hz_mob );
			endif
		endif
	endforeach
	return hz_list;

endfunction

// A random tile inside the reach of the spot, as { x, y }.
function HZ_Tile( hz_item, hz_reach )

	return array{ hz_item.x + RandomInt( hz_reach * 2 + 1 ) - hz_reach, hz_item.y + RandomInt( hz_reach * 2 + 1 ) - hz_reach };

endfunction

function HZ_Puff( hz_item, hz_x, hz_y, hz_effect, hz_hue )

	PlayStationaryEffectEx( hz_x, hz_y, hz_item.z, hz_item.realm, hz_effect, 10, 15, hz_hue );

endfunction

// Two seconds before the hit: something to see and to hear, so that a player can step away.
function HZ_Warn( hz_item )

	var hz_kind_v := HZ_Kind( hz_item ), hz_reach := HZ_Range( hz_item ), hz_text := "";
	var hz_sound := 0, hz_effect := 0x3728, hz_hue := 0;
	case( hz_kind_v )
		"rocks":
			hz_sound := 0x220;
			hz_text := "Dust and grit fall from above!";
		"steam":
			hz_sound := 0x1DF;
			hz_text := "You hear a sharp hiss from the ground!";
		"gas":
			hz_sound := 0x1DF;
			hz_hue := 63;
			hz_text := "A foul green mist rises!";
		"fire":
			hz_sound := 0x1DE;
			hz_effect := 0x376A;
			hz_text := "The ground begins to glow!";
		"lightning":
			hz_sound := 0x15;
			hz_effect := 0x376A;
			hz_hue := 88;
			hz_text := "The air crackles around you!";
	endcase

	PlaySoundEffectXYZ( hz_item.x, hz_item.y, hz_item.z, hz_sound, hz_item.realm );
	HZ_Puff( hz_item, hz_item.x, hz_item.y, hz_effect, hz_hue );
	for hz_i := 1 to hz_reach * 2
		var hz_tile_v := HZ_Tile( hz_item, hz_reach );
		HZ_Puff( hz_item, hz_tile_v[1], hz_tile_v[2], hz_effect, hz_hue );
	endfor
	var hz_victims_v := HZ_Victims( hz_item );
	foreach hz_mob in hz_victims_v
		if( !hz_mob.isa( POLCLASS_NPC ) )
			SendSysMessage( hz_mob, hz_text );
		endif
	endforeach
	return 1;

endfunction

function HZ_Strike( hz_item )

	var hz_kind_v := HZ_Kind( hz_item ), hz_reach := HZ_Range( hz_item ), hz_percent_v := HZ_Percent( hz_item );
	var hz_victims_v := HZ_Victims( hz_item );
	var hz_x := hz_item.x, hz_y := hz_item.y, hz_z := hz_item.z, hz_realm := hz_item.realm;

	case( hz_kind_v )
		"rocks":
			PlaySoundEffectXYZ( hz_x, hz_y, hz_z, 0x21E, hz_realm );
			for hz_i := 1 to hz_reach * 3
				var hz_tile_v := HZ_Tile( hz_item, hz_reach );
				PlayMovingEffectXYZ( hz_tile_v[1], hz_tile_v[2], hz_z + 40, hz_tile_v[1], hz_tile_v[2], hz_z, 0x1363, 8, 0, 0, hz_realm );
			endfor
			foreach hz_mob in hz_victims_v
				PlayMovingEffectXYZ( hz_mob.x, hz_mob.y, hz_mob.z + 40, hz_mob.x, hz_mob.y, hz_mob.z, 0x1364, 8, 0, 0, hz_realm );
			endforeach
		"steam":
			PlaySoundEffectXYZ( hz_x, hz_y, hz_z, 0x1DF, hz_realm );
			HZ_Puff( hz_item, hz_x, hz_y, 0x3730, 0 );
			foreach hz_mob in hz_victims_v
				HZ_Puff( hz_item, hz_mob.x, hz_mob.y, 0x3730, 0 );
			endforeach
		"gas":
			PlaySoundEffectXYZ( hz_x, hz_y, hz_z, 0x247, hz_realm );
			HZ_Puff( hz_item, hz_x, hz_y, 0x372A, 63 );
			foreach hz_mob in hz_victims_v
				HZ_Puff( hz_item, hz_mob.x, hz_mob.y, 0x372A, 63 );
			endforeach
		"fire":
			PlaySoundEffectXYZ( hz_x, hz_y, hz_z, 0x209, hz_realm );
			HZ_Puff( hz_item, hz_x, hz_y, 0x3709, 0 );
			for hz_i := 1 to hz_reach * 3
				var hz_tile_v := HZ_Tile( hz_item, hz_reach );
				HZ_Puff( hz_item, hz_tile_v[1], hz_tile_v[2], 0x3709, 0 );
			endfor
		"lightning":
			PlaySoundEffectXYZ( hz_x, hz_y, hz_z, 0x29, hz_realm );
			if( !hz_victims_v.size() )
				PlayLightningBoltEffect( hz_item );
			endif
			foreach hz_mob in hz_victims_v
				PlayLightningBoltEffect( hz_mob );
			endforeach
	endcase

	foreach hz_mob in hz_victims_v
		HZ_Hurt( hz_mob, hz_kind_v, hz_percent_v );
	endforeach
	return 1;

endfunction

// hz_percent of the victim's maximum health, lowered by the victim's protection, never the last hit point.
function HZ_Hurt( hz_mob, hz_kind_v, hz_percent_v )

	if( !hz_mob or hz_mob.dead )
		return 0;
	endif

	// swamp gas only poisons. The stronger the spot, the higher the level, and nobody who could die of it is poisoned
	if( hz_kind_v == "gas" )
		var hz_level := HZ_Clamp( 1 + CInt( hz_percent_v / 8 ), 1, 4 );
		var hz_worst := ( hz_level + 2 ) * 12;
		if( hz_mob.isa( POLCLASS_NPC ) )
			hz_worst := hz_worst * 3;
		endif
		if( GetHP( hz_mob ) > hz_worst )
			SetPoison( hz_mob, hz_level, "You breathe in the swamp gas!" );
		endif
		return 1;
	endif

	var hz_dmg := CInt( GetMaxHP( hz_mob ) * hz_percent_v / 100 );
	if( hz_dmg < 1 )
		hz_dmg := 1;
	endif

	var hz_type := DMGID_PHYSICAL;
	if( hz_kind_v == "rocks" )
		// each point of physical protection takes off 5 percent, as against blows
		hz_dmg := CInt( hz_dmg * ( 1 - CInt( GetPhysicalProtection( hz_mob ) ) * 0.05 ) );
	else
		var hz_element := FIRE;
		if( hz_kind_v == "steam" )
			hz_element := WATER;
			hz_type := DMGID_WATER;
		elseif( hz_kind_v == "lightning" )
			hz_element := AIR;
			hz_type := DMGID_AIR;
		else
			hz_type := DMGID_FIRE;
		endif
		// as the spells and traps do: over 100 protection heals
		var hz_prot := CInt( GetResultingElementalProt( hz_mob, hz_element ) );
		if( hz_prot >= 100 )
			HealDamage( hz_mob, CInt( hz_dmg * ( hz_prot - 100 ) / 100 ) );
			return 1;
		endif
		hz_dmg := hz_dmg - CInt( hz_dmg * hz_prot / 100 );
	endif

	var hz_most := GetHP( hz_mob ) - 1;
	if( hz_dmg > hz_most )
		hz_dmg := hz_most;
	endif
	if( hz_dmg < 1 )
		return 0;
	endif
	// no attacker and no PvP cut
	ApplyTheDamage( hz_mob, 0, hz_dmg, hz_type, 0 );
	return 1;

endfunction
