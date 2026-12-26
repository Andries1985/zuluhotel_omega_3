// paragon.inc -- turning an NPC into a paragon (2026-12-11).
//
// MakeParagon( npc, layer ) applies one layer of config/paragon.cfg to a live NPC whose AI has finished
// its first setup (so its name, colour and weapon are final): max HP, base stats and skills, HP regen,
// bard difficulty, speed, the untamable flag, the layer's hue and name tag, and the CProp "Paragon"
// struct the combat, loot, karma and AI code read (scripts/include/paragonread.inc lists its members).
//
// Everything written is a base value or a plain CProp, because the engine does not save temporary
// attribute mods: a paragon is still the same paragon after a server restart.
//
// Callers: makeparagon.src (spawners, the rise chain, .createnpc) and the .paragon staff command.
// The AI reads its flee point, cast cap and notice range once, at start, so the caller restarts the
// AI afterwards (makeparagon.src does).

use uo;
use os;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/attributes";
include "include/paragonread";
include ":attributes:npcvitals";	// GetNpcVitalSetting / SetNpcVitalOverride
include ":paragon:include/paragoncfg";

const PARAGON_HP_CEILING := 100000;	// the engine clamps a vital's maximum at 100,000 points

// "regular", "lesser", "boss" or "super", from the rank CProps the templates carry (the corpse keeps them).
function ParagonRankOf( pg_obj )

	if( GetObjProperty( pg_obj, "SuperBoss" ) )
		return "super";
	elseif( GetObjProperty( pg_obj, "Boss" ) )
		return "boss";
	elseif( GetObjProperty( pg_obj, "LesserBoss" ) )
		return "lesser";
	endif
	return "regular";

endfunction

// The parts of an NPC's damage a second that its stats and skills decide. Only ever used as a ratio
// (after the boost / before it), so constant factors (weapon dice, weapon speed) are left out.
// Mirrors: hit chance = weapon skill / 214.29, floor 10% (combat/hooks/omegaattack.inc CheckHitChance);
// swings a second follow DEX + 100 (engine); NPC melee x(1 + Tactics x 0.00025) (hitscriptinc.inc);
// CProp StatDamage NPCs x the :combat:settings NpcStatDamage factors (damages.inc).
function ParagonWeaponFactor( pg_npc, pg_kind )

	var pg_attr := ATTRIBUTEID_WRESTLING;
	var pg_weapon := pg_npc.weapon;
	if( pg_weapon )
		if( pg_weapon.attribute )
			pg_attr := pg_weapon.attribute;
		endif
	endif

	var pg_hit := CDbl( GetAttribute( pg_npc, pg_attr ) ) / 214.285714285714;
	if( pg_hit < 0.1 )
		pg_hit := 0.1;
	elseif( pg_hit > 1.0 )
		pg_hit := 1.0;
	endif

	var pg_factor := pg_hit * ( CDbl( GetDexterity( pg_npc ) ) + 100.0 );
	if( pg_kind == "melee" )
		pg_factor := pg_factor * ( 1.0 + CDbl( GetAttribute( pg_npc, ATTRIBUTEID_TACTICS ) ) * 0.00025 );
	endif
	return pg_factor * ParagonStatDamageFactor( pg_npc, pg_kind );

endfunction

// A spell's damage is dice + Magery / 5; a sixth-circle spell (18d5, 54 on average) stands in for
// "a spell" here. INT only counts for CProp StatDamage NPCs.
function ParagonSpellFactor( pg_npc )

	var pg_factor := 54.0 + CDbl( GetAttribute( pg_npc, ATTRIBUTEID_MAGERY ) ) / 5.0;
	return pg_factor * ParagonStatDamageFactor( pg_npc, "spell" );

endfunction

// The same numbers NpcStatDamageMultiplier (scripts/include/damages.inc) applies in a fight.
function ParagonStatDamageFactor( pg_npc, pg_kind )

	if( !GetObjProperty( pg_npc, "StatDamage" ) )
		return 1.0;
	endif
	var pg_sd := FindConfigElem( ReadConfigFile( ":combat:settings" ), "NpcStatDamage" );
	if( !pg_sd )
		return 1.0;
	endif
	if( pg_kind == "melee" )
		return ( 1.0 + GetStrength( pg_npc ) * CDbl( GetConfigReal( pg_sd, "StrMelee" ) ) ) * ( 1.0 + GetDexterity( pg_npc ) * CDbl( GetConfigReal( pg_sd, "DexMelee" ) ) );
	elseif( pg_kind == "ranged" )
		return 1.0 + GetDexterity( pg_npc ) * CDbl( GetConfigReal( pg_sd, "DexRanged" ) );
	elseif( pg_kind == "spell" )
		return 1.0 + GetIntelligence( pg_npc ) * CDbl( GetConfigReal( pg_sd, "IntSpell" ) );
	endif
	return 1.0;

endfunction

// "melee" or "ranged", by the weapon in hand.
function ParagonWeaponKind( pg_npc )

	var pg_weapon := pg_npc.weapon;
	if( pg_weapon )
		if( pg_weapon.attribute == ATTRIBUTEID_ARCHERY or pg_weapon.attribute == ATTRIBUTEID_THROWING )
			return "ranged";
		endif
	endif
	return "melee";

endfunction

// Applies a layer. Returns the Paragon struct, or an error with errortext.
function MakeParagon( pg_npc, pg_layer )

	if( !pg_npc )
		return error{ "errortext" := "No NPC." };
	endif
	if( !pg_npc.isA( POLCLASS_NPC ) )
		return error{ "errortext" := "That is not an NPC." };
	endif
	if( pg_npc.dead )
		return error{ "errortext" := "That NPC is dead." };
	endif
	if( ParagonInfo( pg_npc ) )
		return error{ "errortext" := "That NPC is already a paragon." };
	endif
	pg_layer := CInt( pg_layer );
	var pg_cfg := ParagonLayerElem( pg_layer );
	if( !pg_cfg )
		return error{ "errortext" := "Paragon layer " + pg_layer + " is not in paragon.cfg." };
	endif

	var pg_rank := ParagonRankOf( pg_npc );
	var pg_tag := CStr( GetConfigString( pg_cfg, "Name" ) );
	var pg_total := ParagonReal( pg_cfg, "DamageTotal", 1.0 );

	// ---- what its stats and skills are worth before the boost
	var pg_kind := ParagonWeaponKind( pg_npc );
	var pg_weapon_before := ParagonWeaponFactor( pg_npc, pg_kind );
	var pg_spell_before := ParagonSpellFactor( pg_npc );
	var pg_basehp := CInt( GetMaxHp( pg_npc ) );
	if( pg_basehp < 1 )
		pg_basehp := 1;
	endif

	// ---- base stats and every skill
	SetBaseStrength( pg_npc, CInt( GetBaseStrength( pg_npc ) * ParagonReal( pg_cfg, "StrMult", 1.0 ) + 0.5 ) );
	SetBaseDexterity( pg_npc, CInt( GetBaseDexterity( pg_npc ) * ParagonReal( pg_cfg, "DexMult", 1.0 ) + 0.5 ) );
	SetBaseIntelligence( pg_npc, CInt( GetBaseIntelligence( pg_npc ) * ParagonReal( pg_cfg, "IntMult", 1.0 ) + 0.5 ) );

	var pg_skillmult := ParagonReal( pg_cfg, "SkillMult", 1.0 );
	var pg_skillids := GetSkillIds();
	foreach pg_skillid in pg_skillids
		var pg_tenths := CInt( GetBaseSkillBaseValue( pg_npc, pg_skillid ) );
		if( pg_tenths > 0 )
			var pg_new_tenths := CInt( pg_tenths * pg_skillmult + 0.5 );
			if( pg_new_tenths > CORE_SETTINGS_MAX_ATTRIBUTE )
				pg_new_tenths := CORE_SETTINGS_MAX_ATTRIBUTE;
			endif
			SetBaseSkillBaseValue( pg_npc, pg_skillid, pg_new_tenths );
		endif
	endforeach

	// ---- the extra damage multipliers that bring the total to the layer's number
	var pg_dmg := pg_total;
	var pg_weapon_after := ParagonWeaponFactor( pg_npc, pg_kind );
	if( pg_weapon_before > 0.0 and pg_weapon_after > 0.0 )
		pg_dmg := pg_total * pg_weapon_before / pg_weapon_after;
	endif
	var pg_spelldmg := pg_total;
	var pg_spell_after := ParagonSpellFactor( pg_npc );
	if( pg_spell_before > 0.0 and pg_spell_after > 0.0 )
		pg_spelldmg := pg_total * pg_spell_before / pg_spell_after;
	endif

	// ---- hit points (bosses on their own multiplier), filled to the new maximum
	var pg_hpmult := ParagonReal( pg_cfg, "HpMult", 1.0 );
	if( pg_rank != "regular" )
		pg_hpmult := ParagonReal( pg_cfg, "BossHpMult", 1.0 );
	endif
	var pg_newhp := CInt( pg_basehp * pg_hpmult + 0.5 );
	if( pg_newhp > PARAGON_HP_CEILING )
		pg_newhp := PARAGON_HP_CEILING;
	endif
	if( pg_newhp < pg_basehp )
		pg_newhp := pg_basehp;
	endif
	SetNpcVitalOverride( pg_npc, "HITS", pg_newhp );
	SetHp( pg_npc, pg_newhp );

	// ---- HP regeneration: the template's rate (or the engine default) x RegenMult. modsetup.inc
	// applies the stored rate at the next AI start.
	var pg_regen := GetNpcVitalSetting( pg_npc, "HITSREGEN" );	// hundredths a minute; -1 = no template field
	if( pg_regen < 0 )
		pg_regen := CORE_SETTINGS_DEFAULT_REGEN_RATE;
	endif
	SetNpcVitalOverride( pg_npc, "HITSREGEN", CDbl( pg_regen ) / 100.0 * ParagonReal( pg_cfg, "RegenMult", 1.0 ) );

	// ---- bard difficulty: an instance value the three skills read before the template's
	var pg_bard := CInt( GetConfigInt( pg_cfg, "BardBonus" ) );
	if( pg_bard )
		var pg_tpl := NpcDescElem( pg_npc.npctemplate );
		var pg_fields := array{ "provoke", "peacemake", "entice" };
		foreach pg_field in pg_fields
			var pg_own := GetObjProperty( pg_npc, pg_field );
			var pg_diff := 0;
			var pg_skip := 0;
			if( TypeOf( pg_own ) != "Error" )
				pg_diff := CInt( pg_own );
				if( pg_diff == 0 )
					pg_skip := 1;	// 0 on the NPC = cannot be provoked / peaced at all: leave it
				endif
			elseif( pg_tpl )
				pg_diff := CInt( GetConfigInt( pg_tpl, pg_field ) );
			endif
			if( !pg_skip )
				if( pg_diff <= 0 )
					pg_diff := 100;	// the skills' own default for a template without the field
				endif
				pg_diff := pg_diff + pg_bard;
				if( pg_diff > 150 )
					pg_diff := 150;
				endif
				SetObjProperty( pg_npc, pg_field, pg_diff );
			endif
		endforeach
	endif

	// ---- speed: the engine's move delay is 1000 - run_speed x 3 ms (half that when running), then
	// the AI's own think delay (GetNpcMoveDelay). SpeedMult shortens the whole step.
	var pg_speedmult := ParagonReal( pg_cfg, "SpeedMult", 1.0 );
	if( pg_speedmult > 1.0 )
		var pg_think := CDbl( GetNpcMoveDelay( pg_npc ) );
		var pg_delay := 1000.0 - CDbl( pg_npc.run_speed ) * 3.0;
		if( pg_delay > 0.0 )
			var pg_step := ( pg_delay / 2.0 + pg_think ) / pg_speedmult;
			var pg_newdelay := ( pg_step - pg_think ) * 2.0;
			if( pg_newdelay < 0.0 )
				pg_newdelay := 0.0;
			endif
			var pg_newspeed := CInt( ( 1000.0 - pg_newdelay ) / 3.0 + 0.5 );
			if( pg_newspeed > CInt( pg_npc.run_speed ) )
				pg_npc.run_speed := pg_newspeed;
			endif
		endif
	endif

	// ---- never tamed, herded, bonded, spellbound or controlled
	SetObjProperty( pg_npc, "untamable", 1 );

	// ---- the record everything else reads
	var pg_info := struct;
	pg_info.+layer    := pg_layer;
	pg_info.+tag      := pg_tag;
	pg_info.+rank     := pg_rank;
	pg_info.+dmg      := pg_dmg;
	pg_info.+spelldmg := pg_spelldmg;
	pg_info.+dmgtotal := pg_total;
	pg_info.+basehp   := pg_basehp;
	pg_info.+hpmult   := CDbl( pg_newhp ) / CDbl( pg_basehp );
	pg_info.+kf       := ParagonReal( pg_cfg, "KarmaFameMult", 1.0 );
	pg_info.+chance   := CInt( GetConfigInt( pg_cfg, "ChanceBoost" ) );
	pg_info.+bump     := CInt( GetConfigInt( pg_cfg, "LevelBump" ) );
	pg_info.+bumpmax  := CInt( GetConfigInt( pg_cfg, "BumpMaxLevel" ) );
	pg_info.+coins    := ParagonReal( pg_cfg, "CoinMult", 1.0 );
	pg_info.+chestx   := ParagonReal( pg_cfg, "ChestRolls", 0.0 );
	pg_info.+casts    := CInt( GetConfigInt( pg_cfg, "Casts" ) );
	pg_info.+songs    := CInt( GetConfigInt( pg_cfg, "Songs" ) );
	pg_info.+aggro    := CInt( GetConfigInt( pg_cfg, "AggroBonus" ) );
	pg_info.+poison   := CInt( GetConfigInt( pg_cfg, "PoisonBonus" ) );
	pg_info.+announce := CInt( GetConfigInt( pg_cfg, "Announce" ) );
	pg_info.+hue      := CInt( GetConfigInt( pg_cfg, "Hue" ) );
	pg_info.+chesthue := CInt( GetConfigInt( pg_cfg, "ChestHue" ) );
	pg_info.+npcname  := pg_npc.name;
	pg_info.+ready    := 1;

	// ---- the look: the layer's hue (truecolor too, so effects that restore the colour keep it) and
	// the name tag, "a ratman (Gold Paragon)"
	if( pg_info.hue )
		pg_npc.color := pg_info.hue;
		pg_npc.truecolor := pg_info.hue;
		// 2026-12-11 (review): a template with colorlist / colorrange keeps its spawn hue in CProp "color",
		// and death.src paints the corpse with it; without this the corpse lost the layer's colour
		if( GetObjProperty( pg_npc, "color" ) )
			SetObjProperty( pg_npc, "color", pg_info.hue );
		endif
	endif
	var pg_suffix := " (" + pg_tag + " Paragon)";
	if( !Find( pg_npc.name, pg_suffix, 1 ) )
		SetName( pg_npc, pg_npc.name + pg_suffix );
	endif
	pg_info.npcname := pg_npc.name;

	SetObjProperty( pg_npc, PARAGON_CPROP, pg_info );
	return pg_info;

endfunction
