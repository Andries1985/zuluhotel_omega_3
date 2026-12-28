//Edited September 6, 2024

use uo;
use os;
use util;
use cfgfile;
use vitals;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/classes";
include ":combat:hitscriptinc";
include ":armor:armorZones";
include "include/random";
include "include/racepowers";	// 2026-12-17: RaceSlips
include ":quivers:include/quiver";	// 2026-12-27: ammunition out of a worn quiver

// 2026-12-06: graphic -> array of attack actions it can play, built on the first swing (OmegaSwingAction). Literal here
// on purpose: this include is also pulled in by warrior.src, spellonhit.src and spellstrikescript.src.
var g_swing_body_actions := 0;

function OmegaAttack(attacker, defender)

	//var attackerweaponType := cfg[attacker.weapon.objtype];

	// 2026-09-21: was ":combat:itemdesc" -- the 14 weapons defined in other
	// packages (the astral weapons, shepherd's crook, young oak staff, ...)
	// resolved to nothing here: no swing animation, never a miss, and base
	// damage forced to "1d1". GetShieldAbsorption already reads ":*:itemdesc".
	var weapfile := ReadConfigFile( ":*:itemdesc" );
	var attackerweaponType := weapfile[attacker.weapon.objtype];

	// 2026-12-17: a thing that can be attacked (itemdesc Attackable 1: the orc clans' banners, kegs, fire bowls and walls)
	if( defender.isA( POLCLASS_ITEM ) )
		OmegaAttackItem( attacker, defender, attackerweaponType );
		return;
	endif

	// 2026-12-21 (Mounts designer): nobody spars with an Omega whistle mount: a player's swing at one does nothing
	// (dismount.inc gives the walking mount CProp OmegaMount)
	if( !attacker.isA( POLCLASS_NPC ) )
		if( GetObjProperty( defender, "OmegaMount" ) )
			SendSysMessage( attacker, "You cannot fight an Omega Mount." );
			return;
		endif
	endif

//	var listofanim	:=	GetConfigIntArray( attackerweaponType, "Anim" );

//	Print($"listofanim " +listofanim);

//	var Anim := listofanim[(Random(3)+1)];
//	Print($"animation " +Anim);

	if(attacker.weapon.attribute == ATTRIBUTEID_ARCHERY || attacker.weapon.attribute == ATTRIBUTEID_THROWING)
		if (!checkForAndDecrementAmmunition( attacker, attackerweaponType))
			return;
		endif
		if(attacker.weapon.attribute == ATTRIBUTEID_ARCHERY)
			if (!ValidArcheryWeapon(attackerweaponType))
				return;
			endif
		else
			if (!ValidThrowingWeapon(attackerweaponType))
				return;
			endif
		endif
		PerformAction( attacker, OmegaSwingAction( attacker, attackerweaponType.Anim ) );	// 2026-12-06: the swing this body can play
		if(attacker.weapon.attribute == ATTRIBUTEID_ARCHERY)
			// 2026-12-17: no flying picture at arm's length for a monster that throws and then fights (ai/throwkillpcs)
			if( attacker.script != "throwkillpcs" or Distance( attacker, defender ) > 1 )
				PlayArcheryAnimation(attacker, defender, attackerweaponType);
			endif
		else
			PlayThrowAnimation(attacker, defender, attackerweaponType);
		endif
		if(CheckHitChance(attacker, defender))
			if(attackerweaponType.HitSound)
				PlaySoundEffect( attacker, attackerweaponType.ProjectileSound );
				PlaySoundEffect( defender, attackerweaponType.ProjectileSound );
			endif
		else
			if(attackerweaponType.MissSound)
				PlaySoundEffect( attacker, attackerweaponType.MissSound );
				PlaySoundEffect( defender, attackerweaponType.MissSound );
			endif
			return;
		endif
	else
		PerformAction( attacker, OmegaSwingAction( attacker, attackerweaponType.Anim ) );	// 2026-12-06: the swing this body can play
		if(CheckHitChance(attacker, defender))
			if(attackerweaponType.HitSound)
				PlaySoundEffect( attacker, attackerweaponType.HitSound );
				PlaySoundEffect( defender, attackerweaponType.HitSound );
			endif
		else
			if(attackerweaponType.MissSound)
				PlaySoundEffect( attacker, attackerweaponType.MissSound );
				PlaySoundEffect( defender, attackerweaponType.MissSound );
			endif
			// 2026-09-21: this return sat INSIDE the MissSound check, so a melee
			// weapon with no miss sound (Pickaxe, GhostWeapon, BatWeapon) fell
			// through on a miss and landed the hit anyway. Matches the ranged
			// branch above now.
			GazerMissWear( attacker, defender );	// 2026-12-14: a miss against a gazer can wear the weapon
			return;
		endif
	endif

	var hitscript := attacker.weapon.hitscript;

	// 2026-09-21: an NPC template with AttackSpeed/AttackDamage but no
	// AttackHitScript (the 64 town merchants/bankers/shrines) gets a built-in
	// weapon with an EMPTY hit script -- that was the source of the staff spam
	// below, and meant those NPCs could never deal damage. Nested ifs on
	// purpose: this repo compiles with ShortCircuitEvaluation=0.
	if(!hitscript)
		if(attacker.weapon.intrinsic)
			hitscript := ":combat:mainhit";
		endif
	endif

	// Used to spam the staff for every swing of a built-in NPC weapon (handled
	// just above now). What still reaches this is a REAL weapon item with no
	// Hitscript in its itemdesc -- a config error worth hearing about.
 	if(!hitscript)
		// Broadcast to staff
		var msg := "Can't find a weapon hitscript: " + hitscript +"From attacker: "+ attacker.name + " using item: "+attackerweaponType;
		foreach staff in EnumerateOnlineCharacters()
			if( staff.cmdlevel >= 4 )
				SendSysMessage( staff, msg, 3, 4359 );
			endif
		endforeach
		return;
	endif 
	//now we're sure there's a hit so check for damage on the weapon
	CheckEquipmentDamage(attacker, attacker.weapon);

	var weapDMG := attackerweaponType.damage;

	// 2026-09-21: every built-in NPC weapon shares objtype 0x1F020, so the
	// lookup above always found the PLAYER Wrestling entry (1d5) for it. Take
	// the dice from the NPC's own template instead. NPCs with no AttackDamage
	// really do fight with the wrestling weapon and keep its 1d5.
	if(attacker.isa(POLCLASS_NPC))
		if(attacker.weapon.intrinsic)
			var npc_attack_dice := NpcDescElem( attacker.npctemplate ).AttackDamage;
			if(npc_attack_dice)
				weapDMG := npc_attack_dice;
			endif
		endif
	endif

	if(!weapDMG)
		weapDMG := "1d1";
	endif

	var wbasedamage:= RandomDiceRoll( weapDMG ); 
	if(attacker.weapon.dmg_mod)
		wbasedamage += attacker.weapon.dmg_mod;
	endif

	//find random piece of armor to hit -- need this for onhit script and damage
	var def_armor:=GetHitArmor(defender);	
	
	start_script(hitscript, {attacker, defender, attacker.weapon, def_armor, wbasedamage, 0});
	
endfunction


// 2026-12-17: a swing at a thing. It always lands and takes 1 of its health whatever the weapon; no skill gain, no hit script, no wear.
// A bow still needs its arrow. The thing's control script sees to the rest (pkg/opt/orcs/thing.src).
function OmegaAttackItem( attacker, defender, attackerweaponType )

	if(attacker.weapon.attribute == ATTRIBUTEID_ARCHERY || attacker.weapon.attribute == ATTRIBUTEID_THROWING)
		if (!checkForAndDecrementAmmunition( attacker, attackerweaponType))
			return 0;
		endif
		PerformAction( attacker, OmegaSwingAction( attacker, attackerweaponType.Anim ) );
		if(attacker.weapon.attribute == ATTRIBUTEID_ARCHERY)
			PlayArcheryAnimation(attacker, defender, attackerweaponType);
		else
			PlayThrowAnimation(attacker, defender, attackerweaponType);
		endif
	else
		PerformAction( attacker, OmegaSwingAction( attacker, attackerweaponType.Anim ) );
	endif
	if(attackerweaponType.HitSound)
		PlaySoundEffect( attacker, attackerweaponType.HitSound );
	endif
	SetObjProperty( defender, "#HitBy", attacker.serial );	// 2026-12-20: a mimic's chest springs at whoever hit it (:orcs:mimicchest)
	return ApplyRawDamage( defender, 1 );

endfunction

// 2026-12-14 (Beholders rework, Ultima Underworld II): a player's melee miss against any gazer (CProp Type "Beholder")
// wears the weapon 1 in 10: 1 durability, never below 2. Wrestling, newbie and no-durability weapons are left alone.
function GazerMissWear( gm_attacker, gm_defender )

	if( gm_attacker.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( GetObjProperty( gm_defender, "Type" ) != "Beholder" )	// npcdesc "CProp Type sBeholder": the s is the string marker
		return 0;
	endif
	var gm_weapon := gm_attacker.weapon;
	if( !gm_weapon )
		return 0;
	endif
	if( gm_weapon.intrinsic or gm_weapon.newbie )
		return 0;
	endif
	if( RandomInt( 10 ) )
		return 0;
	endif
	if( CInt( gm_weapon.hp ) <= 2 )
		return 0;
	endif
	gm_weapon.hp := gm_weapon.hp - 1;
	IncRevision( gm_weapon );
	SendSysMessage( gm_attacker, "The gazer's eye warps your " + gm_weapon.desc + " as it misses." );
	return 1;

endfunction

function GetLowestClassSkillValue(who)
	var classe := GetClass(who);
	var skills := GetClasseSkills(classe);
	var lowest_skill := 0;

	foreach s in (skills)
		var sval := GetEffectiveSkill(who, s);
		if (lowest_skill == 0)
			lowest_skill := sval;
		elseif (sval < lowest_skill)
			lowest_skill := sval;
		endif
	endforeach

	return lowest_skill;

endfunction


function CheckHitChance(attacker, defender)

	var skill_factor := 214.285714285714;
	var class_factor := 0.0238;
	// 2026-12-06: hunger 0-5 costs no hit chance; each level above 5 costs 5%,
	// so famished (15) is -50% as before the 0-15 rescale (it was -5% per level
	// from hunger 1, up to -75%).
	var hunger_factor := 0.05;
	var hunger_free := 5.0;
	var min_hit_chance := 0.1;
	var weapon := attacker.weapon;
	var wep_attr := attacker.weapon.attribute;
	var wep_skill := GetSkillIdByAttributeId(wep_attr);
	var hunger := CDBl(GetObjProperty(attacker, "hunger")) - hunger_free;
	if( hunger < 0.0 )
		hunger := 0.0;
	endif
	var class_level := CDbl(GetClasseLevel(attacker));
	var attacker_wep_skill;
	//award skill points regardless of hit or miss
	CombatAdvancement( attacker, weapon, defender );
	// Thief moved off the lowest-of-8 blend as of the Throwing rework -- with a
	// real weapon skill now (Throwing, same as every other combat class), hit
	// chance should track what they actually trained for the weapon in hand,
	// not get capped by whichever unrelated class skill (Lockpicking, Stealth...)
	// they happen to have neglected. Mage/Bard are untouched, out of scope here.
	// 2026-12-05: NPCs skip the class-skill rule and use their weapon skill (ZH2.5 373d236); IsMage bosses were stuck at the 10% floor
	if(!attacker.isA(POLCLASS_NPC) && (GetObjProperty( attacker , CLASSEID_MAGE) || GetObjProperty( attacker , CLASSEID_BARD)))
		attacker_wep_skill := CDbl(GetLowestClassSkillValue(attacker));
	else
		attacker_wep_skill := CDbl(GetEffectiveSkill(attacker, wep_skill));
	endif

	var class_chance := 1 + (class_level * class_factor);
	var skill_chance := attacker_wep_skill / skill_factor;
	var hunger_penalty := 1 - (hunger * hunger_factor);

	var hit_chance := skill_chance * class_chance * hunger_penalty;
	var chance := RandomFloat(1.0);

	if (hit_chance < min_hit_chance)
		hit_chance := min_hit_chance;
	endif
	
	// 2026-12-06: .combatlog - one SWING line per attack (hit chance and result)
	var landed := 0;
	if( chance < hit_chance )
		landed := 1;
		if( RaceSlips( attacker, defender ) )	// 2026-12-17: the goblins' Slippery (include/racepowers.inc)
			landed := 0;
		endif
	endif
	CLogSwing( attacker, defender, hit_chance, landed );
	return landed;
	
endfunction


function ValidArcheryWeapon(weaponType)

	//returns true if itemdesc elem contains the miniumum required props for processing
	if(!weaponType.ProjectileAnim || !weaponType.Anim || !weaponType.hitSound || !weaponType.projectileSound ||
		!weaponType.hitscript || !weaponType.damage || !weaponType.Projectile || !weaponType.ProjectileType )
		return 0;
	endif

	return 1;

endfunction

// Same shape as ValidArcheryWeapon(), minus ProjectileType -- a NonConsumingProjectile
// throwing weapon has no real ammo, so it shouldn't be forced to fake one just to pass.
function ValidThrowingWeapon(weaponType)

	if(!weaponType.ProjectileAnim || !weaponType.Anim || !weaponType.hitSound || !weaponType.projectileSound ||
		!weaponType.hitscript || !weaponType.damage || !weaponType.Projectile )
		return 0;
	endif

	return 1;

endfunction


function checkForAndDecrementAmmunition( who, weaponType )

	if (GetObjProperty(who.weapon, "NonConsumingProjectile"))
		return 1;
	endif

	// 2026-12-21 (review): ask for the one ammo type instead of listing the whole backpack on every shot. Only the
	// potion shooter (type 1, any potion of the list below) and a pile another script holds still need the list.
	var ammo_type := weaponType.ProjectileType;
	if( ammo_type != 1 )
		// 2026-12-27: the worn quiver first, then the backpack
		var quivered := QV_FindAmmo( who, ammo_type );
		if( quivered )
			if( SubtractAmount( quivered, weaponType.Projectile ) )
				return 1;
			endif
		endif
		var ammo := FindObjtypeInContainer( who.backpack, ammo_type );
		if( !ammo )
			return 0;
		elseif( SubtractAmount( ammo, weaponType.Projectile ) )
			return 1;
		endif
	endif

	var mypack := EnumerateItemsInContainer( who.backpack );
	var expotions := {0xdc08, 0xdc09, 0xdc07, 0xff2f, 0xff30, 0xff31, 0xff32, 0xff33, 0xff34, 0xff35, 0xff36};
	var type;

	foreach item in mypack
		if( item.objtype == weaponType.ProjectileType )
			if(SubtractAmount( item, weaponType.Projectile))
				return 1;
			endif
		elseif ( weaponType.ProjectileType == 1 && item.objtype in expotions)
			type := item.objtype;
			if(SubtractAmount( item, weaponType.Projectile))
				SetObjProperty(who, "#LastExplosionShot", type);
				return 1;
			endif
		endif
	endforeach

	return 0;

endfunction

function PlayArcheryAnimation(attacker, defender, attackerweaponType)
	var animation := attackerweaponType.ProjectileAnim;
	var color := 0;

	// Cains crossbow special!
	if (GetObjProperty(attacker.weapon, "#Activated") && attacker.weapon.objtype == 0xda15)
		color := 1304;
		animation := 0x183e;
	endif

	// Defaults here match what every existing archery weapon already got
	// hardcoded before these became tunable per-weapon itemdesc fields.
	var fxspeed := attackerweaponType.ProjectileSpeed;
	if(!fxspeed)
		fxspeed := 2;
	endif

	var fxduration := attackerweaponType.ProjectileLoop;
	if(!fxduration)
		fxduration := 0;
	endif

	var fxexplode := attackerweaponType.ProjectileExplode;
	if(!fxexplode)
		fxexplode := 0;
	endif

	PlayMovingEffectXYZEx( attacker.x, attacker.y, attacker.z+9, defender.x, defender.y, defender.z+5, defender.realm, animation, fxspeed, fxduration, color, 0, 0, fxexplode);
endfunction

// Isolated from PlayArcheryAnimation() on purpose -- Throwing weapons use the
// object-based moving-effect call (same pattern as fanofknives.src) instead of
// the XYZ-coordinate one Archery uses, so testing/tuning this never touches
// Bow/Crossbow/Dreams Bow's existing, working visual.
function PlayThrowAnimation(attacker, defender, attackerweaponType)
	var animation := attackerweaponType.ProjectileAnim;

	var fxspeed := attackerweaponType.ProjectileSpeed;
	if(!fxspeed)
		fxspeed := 5;
	endif

	var fxloop := attackerweaponType.ProjectileLoop;
	if(!fxloop)
		fxloop := 0;
	endif

	var fxexplode := attackerweaponType.ProjectileExplode;
	if(!fxexplode)
		fxexplode := 0;
	endif

	var fxhue := attackerweaponType.ProjectileHue;
	if(!fxhue)
		fxhue := 0;
	endif

	var fxrender := attackerweaponType.ProjectileRender;
	if(!fxrender)
		fxrender := 0;
	endif

	// Last three (effect3d/effect3dexplode/effect3dsound) are always 0 -- not exposed as options.
	PlayMovingEffectXYZEx( attacker.x, attacker.y, attacker.z+9, defender.x, defender.y, defender.z+5, defender.realm, animation, fxspeed, fxloop, fxhue, fxrender, 0, fxexplode, 0, 0, 0 );
endfunction

function CombatAdvancement( attacker, weapon, unused defender )
	
	AwardSkillPoints( attacker, GetSkillIdByAttributeId( weapon.attribute ), 20 );

	// Don't raise tactics with archery
	if (weapon.attribute != ATTRIBUTEID_ARCHERY)
		AwardSkillPoints( attacker, SKILLID_TACTICS, 20 );
	endif

endfunction

function GetHitArmor(who)

	var hit_zone := CS_GetRandomArmorZone();
	var armor_hit := CS_GetEquipmentInArmorZone(who, hit_zone);
	
	if ( armor_hit.Size() < 1 )
		return 0;
	endif

	var best_armor := struct;
	best_armor.name := "nothing-"+hit_zone;
	best_armor.desc := "nothing"+hit_zone;
	best_armor.ar := 0;

	// 2026-12-22: armor worn down so far that its AR rounds to 0 (ordinary platemail at 2 durability) was passed over
	// here, so it never took its last hits and never broke. It is hit now when nothing better covers the spot.
	var worn_out := 0;
	var desc_cfg := ReadConfigFile( ":*:itemdesc" );

	foreach item in ( armor_hit )
		if ( item.ar > best_armor.ar )
			best_armor := item;
		elseif ( !worn_out and !item.ar and CInt( desc_cfg[item.objtype].AR ) > 0 )
			worn_out := item;
		endif
		SleepMS(2);
	endforeach
	if (best_armor.ar)
		return best_armor;
	else
		return worn_out;
	endif

endfunction


// 2026-12-06: the attack animation this attacker's body can actually play. config/animxlate.cfg translates script
// actions per body type: on Monster bodies 4-6 are attacks 1-3 and 7-9 / 13-14 are undefined, so a weapon's human swing
// (0x9 sword, 0xD axe/staff, 0x12 bow) played nothing and 0xA / 0xB played get-hit / eat; Animal and Sea bodies attack
// with 5-6. Human and Equipment bodies (and any body not listed) keep the weapon's own Anim.
// A body whose client art lacks some of those attacks only picks from its Action lines in config/swingactions.cfg.
function OmegaSwingAction( attacker, weapon_anim )
	if( !g_swing_body_actions )
		g_swing_body_actions := dictionary;
		var xlate := ReadConfigFile( "::animxlate" );
		var kinds := array{ "Monster", "Animal", "Sea" };
		foreach kind in kinds
			var kind_actions := array{ 5, 6 };
			if( kind == "Monster" )
				kind_actions := array{ 4, 5, 6 };
			endif
			var graphics := GetConfigIntArray( FindConfigElem( xlate, kind ), "Graphic" );
			foreach gfx in graphics
				g_swing_body_actions[gfx] := kind_actions;
			endforeach
		endforeach
		var limited := ReadConfigFile( ":combat:swingactions" );
		if( limited )
			var limited_bodies := g_swing_body_actions.keys();
			foreach gfx in limited_bodies
				var body_elem := FindConfigElem( limited, gfx );
				if( body_elem )
					var body_actions := GetConfigIntArray( body_elem, "Action" );
					if( body_actions.size() )
						g_swing_body_actions[gfx] := body_actions;
					endif
				endif
			endforeach
		endif
	endif

	var actions := g_swing_body_actions[attacker.graphic];
	if( actions )
		return actions[RandomInt( actions.size() ) + 1];
	endif

	if( !weapon_anim )
		return 0x9;
	endif
	return weapon_anim;
endfunction
