//Edited August 25, 2024

use uo;
use os;
use npc;
use cfgfile;

include "include/attributes";
include "include/random";
include ":attributes:regen";
include ":attributes:npcvitals";	// 2026-09-30: HITSREGEN / MANAREGEN / STAMREGEN template fields
include ":karmafame:karmafame";	// 2026-12-06: NpcTemplateKarmaFame (ZH2.5 1cf11dc port)
include "include/npcrollprops";	// 2026-12-09: RollTemplateCProps (dice-string protections)
include "ai/setup/nameoption";	// 2026-12-15: ApplyNameOption (NameOption lines)
include "include/npceditar";	// 2026-12-10: NpcApplyEditedAR (.npcedit's armour edit)

var modnpc := Self();

// 2026-12-15: a template with NameOption lines gets one of them as its name, once per NPC
ApplyNameOption( modnpc );

// 2026-12-09: dice-string protection CProps (CProp FireProtection s1d21+99) become a rolled number, once per NPC
RollTemplateCProps( modnpc );

// 2026-09-30: the BaseStrmod/BaseIntmod/BaseDexmod CProps were folded into each template's
// STR/INT/DEX (and RunSpeed pinned to the old DEX), so there is no stat mod to apply here any
// more. The engine fills HP/Mana/Stam to max itself when an NPC spawns (npc.cpp).


// 2026-09-30: template regen comes from the HITSREGEN / MANAREGEN / STAMREGEN fields (points per
// minute, dice allowed; the old BaseHpRegen/BaseManaRegen CProps were converted x12/100 in the
// npcdesc reformat). GetNpcVitalSetting resolves the field x100 = the engine's hundredths per
// minute, caches it per NPC, and honours a tool override (SetNpcVitalOverride) first. -1 = no
// field: the engine default applies and any stale "template" entry is cleared.
ApplyTemplateRegen( modnpc, "HITSREGEN", VITALID_LIFE );
ApplyTemplateRegen( modnpc, "MANAREGEN", VITALID_MANA );
ApplyTemplateRegen( modnpc, "STAMREGEN", VITALID_STAMINA );

function ApplyTemplateRegen( who, field, vitalid )

	var setting := GetNpcVitalSetting( who, field );
	if( setting >= 0 )
		SetVitalRegenRateMod( who, vitalid, "template", setting - CORE_SETTINGS_DEFAULT_REGEN_RATE );
	else
		ClearVitalRegenRateMod( who, vitalid, "template" );
	endif

endfunction

// 2026-10-29: this runs on every AI start. A Warrior for Hire dresses itself once (SetMeUp) and keeps what its
// master gives it, so re-equipping its template here would hand out free items on each restart. Needed now that
// "::npcdesc" below really reads config/npcdesc.cfg for package AIs (ZH2.5 1.1.5 port)
if( !GetObjProperty(modnpc, "WarriorForHire") )
	var equip_cfg := ReadConfigFile(":*:equip");
	if( equip_cfg )
	var npccfg := readconfigfile("::npcdesc");	// 2026-10-29: "::" so a package AI reads config/, not its own package config
		var equip_elem := FindConfigelem(equip_cfg, npccfg[modnpc.npctemplate].equip);
		if( equip_elem )
			EquipFromTemplate(modnpc, npccfg[modnpc.npctemplate].equip);
		endif
	endif
endif


// 2026-12-10: an armour rating set with .npcedit (CProp EditedAR) is put back here, after the gear above
// is on: the engine does not save ar_mod, so it would be lost at every server restart.
NpcApplyEditedAR( modnpc );


// 2026-12-06 (ZH2.5 1cf11dc port): karma and fame come from the template's alignment / Karma / Fame
// fields (npcdesc.cfg header). Kill awards read the template directly; these CProps are kept for the
// other checks that read an NPC's karma or fame (Wrath of God, the corpse-raising AIs, stealing, the
// hit-list karma check). Set on every AI start so template changes take effect. The old stats x AR
// formula (with its hitscript / protection bonuses and +-10% roll) is gone.
var kf_values := NpcKillKarmaFame( modnpc, modnpc.npctemplate );	// 2026-12-10: or this NPC's own values (.npcedit)
if( kf_values )
	if( CInt(GetObjProperty( modnpc , "Karma" )) != kf_values.karma )
		SetObjProperty( modnpc , "Karma" , kf_values.karma );
	endif
	if( CInt(GetObjProperty( modnpc , "Fame" )) != kf_values.fame )
		SetObjProperty( modnpc , "Fame" , kf_values.fame );
	endif
endif


if( !GetObjProperty( modnpc , "AiSerial" ) or GetObjProperty( modnpc , "AiSerial" ) != modnpc.serial )
	SetObjProperty( modnpc , "AiSerial" , modnpc.serial );
endif


if( GetProperty( "Anchor" ) )
	// 2026-09-23: the live spawner (:spawnpoint:checkpoint) stores this as a six-slot array
	// {x, y, range, psub, z, realm}; only the treasure-map guardians use the named-field struct.
	// Reading array slots as struct fields gave 0s, and SetAnchor with a range of 0 switches the
	// anchor off, so spawned NPCs were never leashed to their point.
	var anchor := GetProperty( "Anchor" );
	if( anchor.x )
		SetAnchor( cint(anchor.x), cint(anchor.y), cint(anchor.range), cint(anchor.psub) );
	else
		SetAnchor( cint(anchor[1]), cint(anchor[2]), cint(anchor[3]), cint(anchor[4]) );
	endif
endif