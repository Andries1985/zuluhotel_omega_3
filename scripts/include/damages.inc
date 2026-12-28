//Edited August 25, 2024

use uo;
use os;
use guilds;
use vitals;
use cfgfile;	// 2026-12-05: NpcStatDamageMultiplier reads :combat:settings

const DMGID_FIRE	:= 0x0001;
const DMGID_AIR		:= 0x0002;
const DMGID_EARTH	:= 0x0004;
const DMGID_WATER	:= 0x0008;
const DMGID_NECRO	:= 0x0010;
const DMGID_HOLY	:= 0x0020;
const DMGID_POISON	:= 0x0040;
const DMGID_ACID	:= 0x0080;
const DMGID_PHYSICAL	:= 0x0100;
const DMGID_MAGIC	:= 0x0200;
const DMGID_ASTRAL	:= 0x0400;
const DMGID_NO_RESIST	:= 0x0800;

//Removed Includes
//Moved Stored Damage function to Damages include
//include "include/storedamage";

include "include/attributes";
include "include/combatlog";	// 2026-12-06: CLogDamage (.combatlog)
include "include/paragonread";	// 2026-12-11: ParagonDamageMultiplier (a paragon's own damage multiplier)
//include "include/constants";
include ":karmafame:karmafame";
//include "include/mobileutil";
include "include/astralfights";
include "include/brooddamage";	// 2026-12-15: BroodDamageTaken / BroodDamageDealt (the Broodkin bosses)
include "include/racepowers";	// 2026-12-17: RaceDamage (the races' abilities)
include "include/pvprule";	// 2026-12-24: PvP_KeepsOut (the Grand Arena)
//include ":combat:shilcombat";
//include "include/areas";
//include "include/classes";
//include "include/client";


const MAX_SERIAL_IN_HITLIST := 5;

// 2026-12-05: NPC stat damage, opt-in per template with CProp StatDamage i1. Per-point values live in
// pkg/systems/combat/config/settings.cfg Elem NpcStatDamage (uncapped). nsd_kind: "melee", "ranged" or "spell".
// Players and NPCs without the CProp always get 1.0.
function NpcStatDamageMultiplier( who, nsd_kind )

	if( !who.isa(POLCLASS_NPC) )
		return 1.0;
	endif
	if( !GetObjProperty( who, "StatDamage" ) )
		return 1.0;
	endif

	var nsd_elem := FindConfigElem( ReadConfigFile( ":combat:settings" ), "NpcStatDamage" );
	if( !nsd_elem )
		return 1.0;
	endif

	case( nsd_kind )
		"melee":
			return ( 1.0 + GetStrength( who ) * CDbl( GetConfigReal( nsd_elem, "StrMelee" ) ) ) * ( 1.0 + GetDexterity( who ) * CDbl( GetConfigReal( nsd_elem, "DexMelee" ) ) );
		"ranged":
			return 1.0 + GetDexterity( who ) * CDbl( GetConfigReal( nsd_elem, "DexRanged" ) );
		"spell":
			return 1.0 + GetIntelligence( who ) * CDbl( GetConfigReal( nsd_elem, "IntSpell" ) );
	endcase

	return 1.0;

endfunction

// 2026-12-09: SlainOnlyBy hint over the NPC, at most every 10 s ("#SlainHint" holds the next allowed time)
function SlainOnlyByHint( who, slain_mask )

	if( ReadGameClock() < CInt( GetObjProperty( who, "#SlainHint" ) ) )
		return 0;
	endif
	SetObjProperty( who, "#SlainHint", ReadGameClock() + 10 );

	var hint_names := array;
	var hint_pairs := { {DMGID_FIRE, "fire"}, {DMGID_AIR, "air"}, {DMGID_EARTH, "earth"}, {DMGID_WATER, "water"}, {DMGID_NECRO, "necromancy"}, {DMGID_HOLY, "holy power"} };
	foreach hint_pair in hint_pairs
		if( slain_mask & hint_pair[1] )
			hint_names.append( hint_pair[2] );
		endif
	endforeach
	if( !hint_names.size() )
		hint_names.append( "the right kind of blow" );	// 2026-12-09: a mask with none of the six element bits
	endif
	var hint_text := hint_names[1];
	for hint_i := 2 to hint_names.size()
		hint_text := hint_text + " or " + hint_names[hint_i];
	endfor
	PrintTextAbove( who, "*It clings on... only " + hint_text + " can end it*" );
	return 1;

endfunction

// 2026-10-29: pvp_cut 0 skips the global PvP slowdown below; used by poison ticks (processpoisonmod's
// PoisonTick(), which pre-applies its own PvP factor) (ZH2.5 1.1.5 port)
// 2026-12-12: the engine ignores any single ApplyRawDamage above 65535
// (vitalmod.cpp, USHRT_MAX), so a lethal GetHP+3 blow on an NPC past that
// (paragons reach 100,000 HP) did nothing at all. Deal it in 65535 pieces.
function Damages_RawDamageChunked( who, dmg )
	var result := 0;
	while( dmg > 65535 )
		result := ApplyRawDamage( who, 65535 );
		dmg := dmg - 65535;
		if( !result or who.dead )
			return result;
		endif
	endwhile
	return ApplyRawDamage( who, dmg );
endfunction

function ApplyTheDamage( who, by_who, dmg, attack_type := DMGID_PHYSICAL, pvp_cut := 1 )

	//Print("In ApplyTheDamage with damage: " + dmg);
	var olddmg := 0;
	var newdmg := 0;

	dmg := Cint(dmg);
	if( !who.IsA(POLCLASS_MOBILE) )
		return 0;
	elseif( dmg <= 0 )
		return 0;
	elseif( who.dead )
		return 0;
	elseif( IsImmunedFromThisDamageType( who, dmg, attack_type ) )
		return 0;
	endif

	// 2026-12-11 (Slimes): an NPC remembers when fire last reached it ("#": not saved). A slime does not split
	// within 10 seconds of it, and a FleesFire creature runs (ai/combat/slimecombatevent.inc, npcabilities.inc).
	if( attack_type & DMGID_FIRE )
		if( who.isA(POLCLASS_NPC) )
			SetObjProperty( who, "#FireHit", ReadGameClock() );
			if( GetObjProperty( who, "RemembersFire" ) )
				TrollNoteFire( who, by_who, dmg );	// 2026-12-18: the Frozen Mother (include/orcdamage.inc)
			endif
			if( ( attack_type & DMGID_MAGIC ) and OrcPlayerOf( by_who ) )
				OrcScaleDrinker( who, dmg );	// 2026-12-17: fire spells near Vessik feed her (include/orcdamage.inc)
			endif
		endif
	endif

	if (Getobjproperty(who, "LottoDrops"))
		StoreDamage(by_who, who, dmg);
	endif

	//================================= Global changes ===================================\\
	// Global PvP slowdown.
	// A player-controlled pet attacking is still "player-caused" for this
	// purpose -- mirrors the equivalent fix already applied to
	// spelldata.inc's ApplyElementalDamage/ApplyPlanarDamage in this same
	// patch. Without this, a player's tamed/summoned pet attacking another
	// player bypassed the PvP damage nerf entirely.
	// 2026-10-31: the master CProp counts as well as .master, as in CalcPhysicalDamage (a summon with only the CProp
	// skipped this cut); self-damage (traps, fields with no caster, a reflected Mind Blast) is not PvP
	var pvp_by := by_who;
	if( by_who.IsA(POLCLASS_NPC) )
		var pvp_master := by_who.master;
		if( !pvp_master )
			pvp_master := FindMaster(by_who);
		endif
		if( pvp_master )
			pvp_by := pvp_master;
		endif
	endif
	if( PvP_KeepsOut( pvp_by, who ) )	// 2026-12-24: a match in the Grand Arena
		return 0;
	endif
	if( pvp_cut && !pvp_by.isA(POLCLASS_NPC) && !who.isA(POLCLASS_NPC) && (by_who.serial != who.serial) )
		//if( !defender.isA(POLCLASS_NPC))
		//Print("Applying Overall PvP reduction. Damage is: " + dmg);
		olddmg := CInt(dmg);
		dmg := CInt( dmg * 0.6);
		newdmg := CInt(dmg);
		//Print("Damage after Overall PvP reduction is: " + dmg);
		//endif
	endif
	
	// 2026-12-15: the Broodkin bosses' damage rules (include/brooddamage.inc)
	if( by_who )
		if( by_who.isA(POLCLASS_NPC) )
			dmg := BroodDamageDealt( by_who, dmg, who );
		endif
	endif
	if( who.isA(POLCLASS_NPC) )
		if( GetObjProperty( who, "BroodHook" ) )
			dmg := BroodDamageTaken( who, by_who, dmg, attack_type );
			dmg := OrcHpFloor( who, dmg );	// 2026-12-17: Yarra, while her wolf lives (include/orcdamage.inc)
		endif
		if( GetObjProperty( who, "HitHook" ) )
			OrcNoteHit( who, by_who, attack_type );	// 2026-12-17: its abilities answer a hit (include/orcdamage.inc)
		endif
	endif
	dmg := RaceDamage( who, by_who, dmg );	// 2026-12-17: First Blood, Rally, Hex and Nature's Blessing (include/racepowers.inc)
	if( dmg <= 0 )
		return 0;
	endif

	// 2026-12-09: CProp SlainOnlyBy (the Tainted shrines): a DMGID_* mask; a lethal blow of any other type leaves
	// the NPC at 1 HP (staff .kill calls mobile.kill() and is not affected)
	if( who.isA(POLCLASS_NPC) )
		var slain_mask := CInt( GetObjProperty( who, "SlainOnlyBy" ) );
		if( slain_mask && dmg >= GetHP(who) )
			if( !(CInt(attack_type) & slain_mask) )
				dmg := GetHP(who) - 1;
				SlainOnlyByHint( who, slain_mask );
				if( dmg <= 0 )
					return 0;
				endif
			endif
		endif
	endif

	// 2026-12-06: .combatlog - final damage (after immunity and the PvP cut), logged once before every exit below
	CLogDamage( by_who, who, dmg, attack_type );

	var factor := 1.0;
	if( by_who.IsA(POLCLASS_NPC) )
		var master := FindMaster(by_who);
		if( master )
			by_who := master;
			factor := factor * VALUE_MULTIPLIER_FOR_TAMED;
		endif
	endif
	
	if( !who.IsA(POLCLASS_MOBILE) )	// 2026-12-25: something else killed it meanwhile
		return 0;
	endif
	if( dmg < GetHP(who) )
		factor := factor*VALUE_MULTIPLIER_FOR_ALLIES;
	else
		if( GetObjProperty(who,PROPID_MOBILE_RISE) )
			if( TryToInflictFinalDeath( who, attack_type ) )
				// 2026-10-29: RecordKiller only records a mobile attacker (was Uninit serial for none) (ZH2.5 1.1.5 port)
				RecordKiller( who, by_who );
			else
				factor := factor * VALUE_MULTIPLIER_FOR_ALLIES;
			endif
		else
			RecordKiller( who, by_who );
		endif
	endif
	
	if( !by_who )
		if(DEBUG_MODE)
			PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
			PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
		endif
		return Damages_RawDamageChunked( who, dmg );
	elseif( !by_who.IsA(POLCLASS_MOBILE) )
		if(DEBUG_MODE)
			PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
			PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
		endif
		return Damages_RawDamageChunked( who, dmg );
		if(DEBUG_MODE)
			PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
			PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
		endif
	elseif( by_who == who )
		return Damages_RawDamageChunked( who, dmg );
	endif
	
	SetScriptController(by_who);
	
	if( !by_who.IsA(POLCLASS_NPC) )
		if( !by_who.cmdlevel )
			// The defender is a npc
			if( who.IsA(POLCLASS_NPC) )
				GenerateHitlist( who, by_who.serial, factor );
				if( GetObjProperty( who, "#Invader" ) )	// 2026-12-27: a town invasion: what the player did counts for the pot (:invasion:)
					var inv_dealt := ( dmg > GetHP( who ) ) ? GetHP( who ) : dmg;
					SetGlobalProperty( "#InvD_" + by_who.serial, CInt( GetGlobalProperty( "#InvD_" + by_who.serial ) ) + CInt( inv_dealt ) );
				endif
			else
				// 2026-12-24: the two players' real guilds (nothing sets "guild_id")
				var guild1 := by_who.guild;
				if( guild1 )
					var guild2 := who.guild;
					if( guild2 )
						if( guild1.guildid == guild2.guildid )
							if(DEBUG_MODE)
								PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
								PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
							endif
							return Damages_RawDamageChunked( who, dmg );
						else
							if( guild1.IsEnemyGuild(guild2) )
								if(DEBUG_MODE)
									PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
									PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
								endif
								return Damages_RawDamageChunked( who, dmg );
							elseif( guild1.IsAllyGuild(guild2) )
								if(DEBUG_MODE)
									PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
									PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
								endif
								return Damages_RawDamageChunked( who, dmg );
							endif
						endif
					endif
				endif
				
				var defending;
				foreach entry in (by_who.reportables)
					if( who.serial == entry.serial )
						// The attacker is defending himself
						defending := 1;
					endif
				endforeach
				
				if( defending )	
					if( GetKarma(who) < GetKarma(by_who) )
						// Add to hitlist only if the target have less karma
						GenerateHitlist( who, by_who.serial, factor );
					endif
				else
					// The attacker is the agressor
					GenerateHitlist( who, by_who.serial, factor );
				endif
			endif
		endif
	endif
	
	if(DEBUG_MODE)
		PrintTextAbovePrivate( by_who , "I've dealt this much damage: " +dmg, by_who );
		PrintTextAbovePrivate( who , "I received this much damage: " +dmg, who );
	endif
	//Print("In applythedamage: Old damage was : " + olddmg + " New damage is: " + newdmg + " damage is being applied to " + who.name + " by " + by_who.name + " with attack type " + Hex(attack_type));

	return Damages_RawDamageChunked( who, dmg );

endfunction

function ApplyTheAstralDamage( who, by_who, dmg, attack_type := DMGID_ASTRAL )

	dmg := Cint(dmg);
	if( dmg <= 0 )
		return 0;
	elseif( who.dead )
		return 0;
	elseif( IsImmunedFromThisDamageType( who, dmg, attack_type ) )
		return 0;
	endif
	
	var factor := 1.0;	
	var master := FindMaster(by_who);
	if( master )
		by_who := master;
		factor := factor * VALUE_MULTIPLIER_FOR_TAMED;
	endif
	if( PvP_KeepsOut( by_who, who ) )	// 2026-12-24: a match in the Grand Arena
		return 0;
	endif
	
	if( dmg <= GetMana(who) ) // 2026-09-23: was who.mana, which is not a member here (always false)
		factor := factor * VALUE_MULTIPLIER_FOR_ALLIES;
		SetMana(who, GetMana(who)-dmg); 
	else
		dmg := dmg - GetMana(who);
		SetMana( who, 0 ); // 2026-09-23: was who.mana := 0, a no-op
		
		if( dmg <= GetStamina(who) )
			factor := factor * VALUE_MULTIPLIER_FOR_ALLIES;
			SetStamina(who, GetStamina(who)-dmg);
		else
			if( GetObjProperty( who, PROPID_MOBILE_RISE ) )
				TryToInflictFinalDeath( who, attack_type );
			endif
		
			SetStamina( who, 0 ); // 2026-09-23: was who.stamina := 0, a no-op
			SetAstralIncapacity( who );
		endif
	endif
	
	if( !by_who )
		return 1;
	elseif( by_who.IsA(POLCLASS_NPC) )
		return 1;
	elseif( by_who.cmdlevel )
		return 1;
	else
		if( IsSummoned(who) || IsAnimated(who) || IsCharmed(who) )
			master := FindMaster(who);
			if( master )
				GenerateHitlist( master, by_who.serial, factor );
			else
				GenerateHitlist( who, by_who.serial, factor );
			endif
		else
			GenerateHitlist( who, by_who.serial, factor );
		endif

		return 1;
	endif

endfunction

// 2026-10-29: the corpse copies these props when the mobile dies (death.src, loot, champion altar).
// Only a mobile is recorded, since by_who.serial of a missing attacker would be saved as Uninit; a blow
// with no attacker clears any earlier killer so this death isn't credited to the last one (ZH2.5 1.1.5 port)
function RecordKiller( who, by_who )

	if( !by_who.IsA(POLCLASS_MOBILE) )
		EraseObjProperty( who, PROPID_MOBILE_KILLED_BY );
		EraseObjProperty( who, "KilledBySerial" );
		return 0;
	endif

	SetObjProperty( who, PROPID_MOBILE_KILLED_BY, by_who.name );
	SetObjProperty( who, "KilledBySerial", by_who.serial );
	return 1;

endfunction

function GenerateHitlist( who, serial, factor )

	var hitlist := GetObjProperty( who, PROPID_MOBILE_HITLIST );
	if( !hitlist )
		hitlist := array;
	endif
	
	if( len(hitlist) > MAX_SERIAL_IN_HITLIST )
		ReplaceOldestInHitlist( hitlist, serial, factor );
	else
		AddSerialToHitlist( hitlist, serial, factor );
	endif
	
	SetObjProperty( who, PROPID_MOBILE_HITLIST, hitlist );
	
endfunction

function ReplaceOldestInHitlist( byref hitlist, serial, factor )

	var min_timer	:= ReadGameClock();
	var min_pos	:= 0;
	var current;
	
	for( current := 1; current <= len(hitlist); current := current + 1 )
		if( hitlist[current][1] == serial )
			hitlist[current][3] := ReadGameClock();
			if( hitlist[current][2] < factor )
				hitlist[current][2] := factor;
			endif
			return hitlist;
			
		elseif( hitlist[current][3] < min_timer )
			min_timer := hitlist[current][3];
			min_pos   := current;
		endif
	endfor
	
	if( min_pos )
		hitlist[min_pos][1]	:= serial;
		hitlist[min_pos][2]	:= factor;
		hitlist[min_pos][3]	:= ReadGameClock();
	endif
	
	return 1;
	
endfunction

function AddSerialToHitlist( byref hitlist, serial, factor )

	foreach arr in hitlist
		if( arr[1] == serial )
			arr[3] := ReadGameClock();
			if( arr[2] < factor )
				arr[2] := factor;
			endif
			return 1;
		endif
	endforeach
	
	var add	:= { serial, factor, ReadGameClock() };
	return hitlist.append(add);
	
endfunction

function IsImmunedFromThisDamageType( who, byref dmg, attack_type )

	var immunities := GetObjProperty( who, PROPID_MOBILE_ATTACK_TYPE_IMMUNITIES );
	if( !immunities )
		return 0;
	endif
	
	if( attack_type & DMGID_NO_RESIST )
		return 0;
	endif

	var attack_amount	:= 0;
	var is_immuned_amount	:= 0;      
	foreach bit in { DMGID_FIRE, DMGID_AIR, DMGID_EARTH, DMGID_WATER, DMGID_NECRO, DMGID_HOLY, DMGID_POISON, DMGID_ACID, DMGID_PHYSICAL, DMGID_MAGIC, DMGID_ASTRAL }
		if( attack_type & bit )
			attack_amount := attack_amount + 1;
			if( immunities & bit )
				is_immuned_amount := is_immuned_amount + 1;
			endif
		endif
	endforeach
	
	if( !attack_amount || attack_amount == is_immuned_amount )
		return 1;
	else
		dmg := Cint( dmg * Cint(attack_amount-is_immuned_amount) / attack_amount );
		return 0;
	endif
	
endfunction

function TryToInflictFinalDeath( who, attack_type )
	
	var final_death := GetObjProperty(who, PROPID_MOBILE_FINAL_DEATH);
	if( !final_death )
		return 0;
	endif
	
	final_death := Cint(final_death);
	foreach bit in { DMGID_FIRE, DMGID_AIR, DMGID_EARTH, DMGID_WATER, DMGID_NECRO, DMGID_HOLY, DMGID_POISON, DMGID_ACID, DMGID_PHYSICAL, DMGID_MAGIC, DMGID_ASTRAL }
		if( final_death & bit )
			if( !(attack_type & bit) )
				return 0;
			endif
		endif
	endforeach
	
	return 1;
	
endfunction

// 2026-12-22: 1 while this player stands in a No-PK or safe area (EnterAreaDelay.src keeps the two CProps).
function PvpOffAt( mob )

	if( GetObjProperty( mob, "NOPKAREA" ) )
		return 1;
	endif
	if( GetObjProperty( mob, "InSafeArea" ) )
		return 1;
	endif
	return 0;

endfunction

// 2026-12-22: the player behind a pet, summon or hireling, or 0. An energy vortex is its own .master, so the
// master CProp is asked as well.
function PetOwnerPlayer( mob )

	var owner := mob.master;
	if( !owner || owner.isa(POLCLASS_NPC) )
		owner := FindMaster( mob );
	endif
	if( !owner || owner.isa(POLCLASS_NPC) )
		return 0;
	endif
	return owner;

endfunction

// 2026-12-22: 1 when what this attacker does to this player must have no effect, because either side stands in a
// No-PK or safe area. A pet, summon or hireling counts as its owner; monsters nobody owns are never stopped.
function PvpBlockedByArea( attacker, defender )

	if( !defender.isa(POLCLASS_MOBILE) || defender.isa(POLCLASS_NPC) || defender == attacker )
		return 0;
	endif
	var by := attacker;
	if( attacker.isa(POLCLASS_NPC) )
		by := PetOwnerPlayer( attacker );
		if( !by )
			return 0;
		endif
	endif
	if( by.cmdlevel )
		return 0;
	endif
	if( PvpOffAt( by ) )
		return 1;
	endif
	if( PvP_KeepsOut( by, defender ) )	// 2026-12-24: a match in the Grand Arena
		return 1;
	endif
	return PvpOffAt( defender );

endfunction

function FindMaster( byref mobile )

	var serial := Cint( GetObjProperty( mobile, PROPID_MOBILE_MASTER_SERIAL ) );
	if( !serial )
		return 0;
	endif

	return FindMobile( serial );
	
endfunction

function FindMobile( byref serial )

	if( !serial )
		return 0;
	endif
	
	var mobile := SystemFindObjectBySerial( serial );
	
	if( !mobile )
		mobile := SystemFindObjectBySerial( serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	endif
	
	return mobile;
	
endfunction

function IsAnimated( byref mobile )

	return GetObjProperty( mobile, PROPID_MOBILE_ANIMATED );
	
endfunction

function IsCharmed( byref mobile )

	return GetObjProperty( mobile, PROPID_MOBILE_CHARMED );
	
endfunction

function IsSummoned( byref mobile )

	return GetObjProperty( mobile, PROPID_MOBILE_SUMMONED );

endfunction

function StoreDamage(attacker, defender, damage)

	var attacker_list := GetObjProperty(defender, "AttackerList");

	if (!attacker_list)
		attacker_list := dictionary;
	endif

	var attacker_serial := CInt(attacker.serial);
	
	if (!attacker_list.Exists(attacker_serial))
		attacker_list[attacker_serial] := damage;
	else
		attacker_list[attacker_serial] += damage;
	endif
	SetObjProperty(defender, "AttackerList", attacker_list);

	if (!GetObjProperty(defender, "MyMaxHP"))
		SetObjProperty(defender, "MyMaxHP", GetMaxHP(defender));
	endif

endfunction