//////////////////////////////////////////////////////////////////////////////////
//										//
//	spelldata.inc : 							//
//										//
//	This file include all the constant related to existing spells, as	//
//	well as useful fuction about spells. The first line of each spell	//
//	is the spellid, then his SFX anf finally his FX				//
//										//
//////////////////////////////////////////////////////////////////////////////////
use uo;
use os;
use util;
use basic;
use cfgfile;
use polsys;

//Removed Includes
//include ":lootlottery:storedamage";


//include "include/client";
include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/random";
include "::include/constants/syseventids";
include "include/classes";
include "include/damages";
//include "include/areas";
include "include/skillpoints";
include "include/attributes";
include "include/difficulty";
include "include/report";
include "include/buffs";  // 2026-10-25: BuffOff for the Magic Reflection icon in Reflected() (ZH2.5 1.1.5 port, 07e7bc6)


////////////////////////////////
// Spell functions' constants //
////////////////////////////////


// TryToCast return values
const IN_ANTIMAGIC_AREA := 1;
const INTERRUPTED       := 2;
const INVALID_EQUIPMENT := 3;
const NO_REGS           := 4;
const NO_MANA           := 5;
const NO_SKILL          := 6;
const SUCCESS           := 7;


// Casting options
const CASTINGOPT_PROP_NAME      := "CastingOpts";
const PERM_CASTINGOPT_PROP_NAME := "PermCastingOpts";
const CASTINGOPT_ANY_EQUIPMENT  := "ANYEQUIP";
const CASTINGOPT_NO_WORDS       := "NOWORDS";
const CASTINGOPT_NO_DELAY       := "NODELAY";
const CASTINGOPT_NO_REAGENTS    := "NOREGS";
const CASTINGOPT_NO_MANA        := "NOMANA";
const CASTINGOPT_NO_SKILL_CHECK := "NOSKILL";
const CASTINGOPT_SCROLL_SKILL_GAIN := "SCROLLGAIN";
const CASTINGOPT_USE_SCROLL 	:= "USESCROLL";

// CalcSpellDamage options
const SINGLE_TARGET_SPELL := 0;
const AREA_EFFECT_SPELL   := 1;

const SPELL_DAMAGES_MAGERY_DIVIDER    := 5;
const SPELL_DAMAGES_ON_PLAYER_DIVIDER := 3;
const SPELL_DAMAGES_CIRCLE_MULTIPLIER := 3; // number of dices to throw per circle
const SPELL_DAMAGES_DICE_TYPE         := 5; // type of dices to throw


// Immunities constants
const IMMUNED	:= 1;
const CURSED	:= 2;


// Elements contants
const FIRE	:= 0x01;
const AIR	:= 0x02;
const EARTH	:= 0x04;
const WATER	:= 0x08;
const NECRO	:= 0x10;
const HOLY	:= 0x20;


// Error messages
const ERROR_MSG_ANTI_MAGIC_AREA		:= "Spells cannot be cast here.";
const ERROR_MSG_FIZZLE				:= "The spell fizzles.";
const ERROR_MSG_INTERRUPTED			:= "You were interrupted during the casting.";
const ERROR_MSG_LOST_CONCENTRATION	:= "You've lost your concentration!";
const ERROR_MSG_NOT_ENOUGH_REAGENTS	:= "Insufficient Reagents.";
const ERROR_MSG_NOT_ENOUGH_MANA		:= "Insufficient Mana.";
const ERROR_MSG_NOT_ENOUGH_SKILL	:= "This spell is above your magical abilities.";
const ERROR_MSG_NOT_IN_SIGHT		:= "You can't see that.";
const ERROR_MSG_WRONG_EQUIPMENT		:= "Your hands must be free to cast spells.";


//////////////////////////////////////////////////////////////////////////////////////////////////
// Spell functions :										//
//	This include all functions from spellrestrictions.inc, plus some more.			//
//	Don't erase the spellrestrictions however, unless you are certain that you changed	//
//	include "include/spellrestrictions" from ALL pkgs that used it.	Some parameters of	//
//	the functions changed however.								//
//////////////////////////////////////////////////////////////////////////////////////////////////


// 2026-09-21: the player-vs-player area rule that ApplyElementalDamage and
// ApplyPlanarDamage below apply inline, as one call, for spells that deal
// damage WITHOUT going through them. Heal, Greater Heal and Resurrection damage
// a target whose Type is "Undead" through ApplyTheDamage, which has no area
// check -- and pkg/opt/necro/liche.src puts that Type on a PLAYER in Liche
// form. Those spells use a neutral target cursor, so the harmful-target hook
// never saw them either: a liche could be damaged in town, unflagged.
// Reads the same NOPKAREA / InSafeArea CProps the combat code does, so it
// needs no extra include. Returns 1 when the damage must NOT be applied.
function IsSpellPvPBlockedByArea( caster, cast_on )

	return PvpBlockedByArea( caster, cast_on );	// 2026-12-22: one rule with the blows (include/damages.inc)

endfunction


function ApplyElementalDamage( caster, cast_on, circle, dmg, element )

	if(caster.dead) return; endif
	if(cast_on.dead) return; endif
	if(cast_on.hidden) return; endif
	// 2026-12-22: safe areas too (somebody inside, who can't be hurt, could cast at people outside)
	if( IsSpellPvPBlockedByArea( caster, cast_on ) )
		return;
	endif

	var resultprot := GetResultingElementalProt( cast_on, element );
	
	if( resultprot < 100 )
		if( GetObjProperty( caster , CLASSEID_MAGE ) )
			var level := GetClasseLevel(caster);
			resultprot := resultprot - (level * 3);
			resultprot := Cint(dmg * resultprot / 100);
			dmg := dmg - resultprot;	
		else
			dmg := dmg - Cint(dmg * resultprot / 100);	
		endif

		ApplyTheDamage( cast_on , caster , Resisted( caster, cast_on, circle, dmg ) , DMGID_MAGIC + element );
	else
		// Toadstool - heals x% of the damage that;s over 100. so 120% protection heals 20% of the damage
		var amt := CDbl(resultprot)/100.0;
		HealDamage( cast_on , Cint(dmg * CDbl(amt-1)) );
	endif

endfunction


function ApplyElementalDamageNoResist( on_who, by_who, dmg, element )

	if(by_who.dead) return; endif
	if(on_who.dead) return; endif
	if(on_who.hidden) return; endif
	// 2026-12-22: safe areas too (somebody inside, who can't be hurt, could cast at people outside)
	if( IsSpellPvPBlockedByArea( by_who, on_who ) )
		return;
	endif

	var resultprot := GetResultingElementalProt( on_who, element );

	if( resultprot < 100 )
		dmg := dmg - Cint(dmg * resultprot / 100);
		if(DEBUG_MODE)
			PrintTextAbovePrivate( by_who , "I've dealt this much Elemental damage: " +dmg, by_who );
			PrintTextAbovePrivate( on_who , "I received this much Elemental damage: " +dmg, on_who );
		endif
		ApplyTheDamage( on_who , by_who ,dmg, element );
	else
		// Toadstool - heals x% of the damage that;s over 100. so 120% protection heals 20% of the damage
		var amt := CDbl(resultprot)/100.0;
		HealDamage( on_who , Cint(dmg * CDbl(amt-1)) );
	endif

endfunction


function ApplyPlanarDamage( caster, cast_on, circle, dmg, plane )

	if(caster.dead) return; endif
	if(cast_on.dead) return; endif
	if(cast_on.hidden) return; endif
	// 2026-12-22: safe areas too (somebody inside, who can't be hurt, could cast at people outside)
	if( IsSpellPvPBlockedByArea( caster, cast_on ) )
		return;
	endif

	var resultprot := GetResultingPlaneProtection( cast_on, plane );

	if( resultprot < 100 )
		dmg := dmg - Cint(dmg * resultprot / 100);	
		ApplyTheDamage( cast_on , caster , Resisted( caster, cast_on, circle, dmg ) , DMGID_MAGIC + plane );
	else
		// Toadstool - heals x% of the damage that;s over 100. so 120% protection heals 20% of the damage
		var amt := CDbl(resultprot)/100.0;
		HealDamage( cast_on , Cint(dmg * CDbl(amt-1)) );
	endif
	
endfunction


function BurnSelf ( caster , circle )

	if(caster.dead) return; endif

	var dmg;
	var cast_on := caster;
        dmg := CalcSpellDamage( caster , cast_on , circle );
        if( GetObjProperty( caster , CLASSEID_MAGE ) )
        	dmg := Cint( dmg / ClasseBonus( caster , CLASSEID_MAGE ) );
	  elseif( GetObjProperty( caster , CLASSEID_PALADIN ) )
        	dmg := Cint( dmg / ClasseBonus( caster , CLASSEID_PALADIN ) );
        elseif( GetObjProperty( caster , CLASSEID_WARRIOR ) )
        	dmg := Cint( dmg * ClasseBonus( caster , CLASSEID_WARRIOR ) );
        endif

	// 2026-09-23: circle and cast_on were swapped, so the resist maths ran on a number and the burn was always 0.
	ApplyRawDamage( caster , Resisted( caster , cast_on , circle , Cint(dmg / 2) ) );

endfunction


function CalcSpellDamage( caster, cast_on, circle, area_spell := SINGLE_TARGET_SPELL )

	if(caster.dead) return 0; endif
	if(cast_on.dead) return 0; endif
	if(cast_on.hidden) return 0; endif
	// 2026-12-21 (review): monsters are let through as in ApplyElementalDamage; their spells did nothing to players in a No-PK area
	// 2026-12-22: safe areas too (somebody inside, who can't be hurt, could cast at people outside)
	if( IsSpellPvPBlockedByArea( caster, cast_on ) )
		return 0;
	endif

	if( area_spell ) circle := circle-3; endif

	if( circle < 1 ) circle := 1; endif

	var dmg := RandomDiceRoll(
		 circle * SPELL_DAMAGES_CIRCLE_MULTIPLIER+"d"+
		 SPELL_DAMAGES_DICE_TYPE+"+"+
		 CInt( GetEffectiveSkill(caster, SKILLID_MAGERY) / SPELL_DAMAGES_MAGERY_DIVIDER )
	) ;

	if( dmg > CInt(circle * (13 + circle)) ) dmg := CInt(circle * (13 + circle)); endif

	dmg := ModifyWithMagicEfficiency( caster, dmg );
	dmg := CInt( dmg * NpcStatDamageMultiplier( caster, "spell" ) );	// 2026-12-05: opt-in NPC INT spell damage (CProp StatDamage)
	if( caster.isA(POLCLASS_NPC) )
		dmg := CInt( dmg * ParagonDamageMultiplier( caster, "spell" ) );	// 2026-12-11: a paragon's extra spell multiplier
	endif

	if( !cast_on.npctemplate ) 
		dmg := CInt(dmg / SPELL_DAMAGES_ON_PLAYER_DIVIDER);
		if( dmg < 1)
			dmg := 1;
		endif
	endif
	if(cast_on.npctemplate) 
		dmg := CInt(dmg*1.5);
		if( dmg < 1)
			dmg := 1;
		endif
	endif

	return dmg;

endfunction

function colorstuff(who,ncolor)

	var item,i,armor:={0x03,0x04,0x05,0x06,0x07,0x0a,0x0c,0x0d,0x0e,0x11,0x13,0x14,0x16,0x17,0x18};

	for(i:=1;i<=15;i:=i+1)
		item:=getequipmentbylayer(who,armor[i]);
		if (ncolor>=0)
			item.color:=ncolor;
			setobjproperty(item,"X6",1);
		else
			destroyitem(item);
		endif
	endfor

endfunction


function can_cast( me, circle )

	if(me.dead) return 0; endif

	// 2026-12-17: no casting with the house design tool open; a recall out of it left the player concealed or stuck.
	if( me.house_editing )
		SendSysMessage( me, "Close the house design tool first.", color := 33 );
		return 0;
	endif

	// 2026-09-22: a wand cast skips the circle limit: classic wands, any character, the charge is the cost.
	// 2026-12-21 (review): only the wand's own spell. #WandCast holds the process id of that spell's script (magicwands.src);
	// it was a 30 second pass that let any book spell through as well.
	if( CInt( GetObjProperty( me, "#WandCast" ) ) == GetPid() )
		return 1;
	endif

	var max_circle := GetMaxCircle( me );
	if( max_circle )
		if( circle > max_circle )
			PlayObjectCenteredEffect( me , FX_SPELL_FIZZLE , SPEED_SPELL_FIZZLE , LOOP_SPELL_FIZZLE );
			PlaySoundEffect( me, SFX_SPELL_FIZZLE );
			SendSysMessage( me, ERROR_MSG_NOT_ENOUGH_SKILL );
			return 0;
		endif
	endif

	return 1;

endfunction


function CanTargetArea( caster, circle := 1 )

	if (!can_cast(caster, circle))
        	return 0;
	endif

	var cx := caster.x;
	var cy := caster.y;
	var shp := GetHp(caster);

	SetObjProperty(caster, "#Casting", 1);
	Start_script( ":summoning:checkmove", caster );

	var cast_loc := TargetCoordinates( caster );
	if( !cast_loc.x )
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif

	if( (cx != caster.x) or (cy != caster.y) or (shp > GetHP(caster)) || GetObjProperty(caster, "#SpellMove") )
		SendSysMessage( caster, ERROR_MSG_LOST_CONCENTRATION );
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif

	if( !CheckLosAt( caster, cast_loc.x, cast_loc.y, cast_loc.z ) )
        SendSysMessage( caster, ERROR_MSG_NOT_IN_SIGHT );
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif

	if (IsInSafeArea(cast_loc))
		SendSysMessage( caster, "Can't cast spells in safe zone." );
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif
	
	/*
	if( IsInNOPKArea(cast_loc) )
        SendSysMessage( caster, "Can't cast area of effect spells in NO-PK zone." );
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif
	*/
	if(GetObjProperty(caster, "#SpellMove"))
		EraseObjProperty(caster, "#SpellMove");
	endif
	EraseObjProperty(caster, "#Casting");
	return cast_loc;

endfunction


function CanTargetSpell( caster, circle := 1 , TargOpt := TGTOPT_CHECK_LOS )

	if (!can_cast(caster, circle))
        	return 0;
	endif


	var cx := caster.x;
	var cy := caster.y;
	var shp := GetHP(caster);

	SetObjProperty(caster, "#Casting", 1);
	Start_script( ":summoning:checkmove", caster );

	var cast_on := Target( caster, TargOpt );
	if(!cast_on  or !cast_on.isa(POLCLASS_MOBILE))
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif

	if( GetObjProperty(caster, "#TargetRejected") )
		EraseObjProperty(caster, "#TargetRejected");
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		return 0;
	endif

	if ( (cx != caster.x) or (cy != caster.y) or (shp > GetHP(caster)) || GetObjProperty(caster, "#SpellMove") )
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		SendSysMessage( caster, ERROR_MSG_LOST_CONCENTRATION );
		return 0;
	endif
	
	if(GetObjProperty(caster, "#SpellMove"))
		EraseObjProperty(caster, "#SpellMove");
	endif
	EraseObjProperty(caster, "#Casting");
	return cast_on;

endfunction


function CanTargetThing( caster, circle := 1, TargOpt := TGTOPT_CHECK_LOS )

	var cx := caster.x;
	var cy := caster.y;
	var shp := GetHP(caster);

	if(!can_cast(caster, circle))
        	return 0;
	endif
	
	SetObjProperty(caster, "#Casting", 1);
	Start_script( ":summoning:checkmove", caster );

	var cast_on := Target( caster, TargOpt );
	if(!cast_on)
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif

	if ( (cx != caster.x) or (cy != caster.y) or (shp > GetHP(caster)) || GetObjProperty(caster, "#SpellMove") )
		SendSysMessage( caster, ERROR_MSG_LOST_CONCENTRATION );
		if(GetObjProperty(caster, "#SpellMove"))
			EraseObjProperty(caster, "#SpellMove");
		endif
		EraseObjProperty(caster, "#Casting");
		return 0;
	endif
	
	if(GetObjProperty(caster, "#SpellMove"))
		EraseObjProperty(caster, "#SpellMove");
	endif
	EraseObjProperty(caster, "#Casting");
	return cast_on;

endfunction


function CheckForAnotherProtItem( who, item, prot )
	item := item;
	var prots := { "PoisonImmunity",
			 "MagicImmunity",
			 "SpellReflect" };

	if( !(prot in prots) )
		return 0;
	endif

	EraseObjProperty( who, prot );
	foreach thing in ListEquippedItems( who )
		if( GetObjProperty( thing, prot ) )
			SetObjProperty( who, prot, thing.serial );
			break;
		endif
	endforeach

	return 1;

endfunction


function ExtractName( name )

	var words := SplitWords( name );

	//Trunc the articles
	if( (words[1] == "A") or (words[1] == "a") or (words[1] == "An") or (words[1] == "an") )
		name := words[2];
		var i := 3;
		for( i ; i <= len(words) ; i := i + 1 )
			name := name + " " + words[i];
		endfor
	endif


	//Remove the "corpse of" from the name
	words := SplitWords( name );
	if( (words[1] == "corpse") and (words[2] == "of") )
		name := words[3];
		var i := 4;
		if( words[3] == "a" )
			name := words[4];
			i := 5;
		endif

		for( i ; i <= len(words) ; i := i + 1)
			name := name + " " + words[i];
		endfor
	endif


	//Remove the "Reanimated" or "conjured" from the name
	words := SplitWords( name );
	if( (words[1] == "Reanimated") or (words[1] == "conjured") )
		name := words[2];
		var i := 3;
		for( i ; i <= len(words) ; i := i + 1 )
			name := name + " " + words[i];
		endfor
	endif

	if( !name )
		name := "creature";
	endif

	return name;

endfunction


function FindOption( options, wanted )

	if( wanted in options )
		return 1;
	else
		return 0;
	endif

endfunction


function GetCircle( spell )

	var conf   	:= ReadConfigFile(":*:spells");
	var elem   	:= FindConfigElem(conf, spell);
	var circ 	:= GetConfigString(elem, "Circle");
	conf		:= ReadConfigFile(":*:circles");
	var circle	:= conf[circ].UseCircle;
	if (!circle)
		circle 	:= circ;
	endif

	return Cint(circle);

endfunction


function GetMagicEfficiencyPenalty( who )

	var penalty := 0;

	if(who.dead) return 0; endif

	if( who.npctemplate ) return 0; endif

	// 2026-12-21 (review): the list was built again for every worn item, for everybody
	var mage_gear := {};
	if( GetObjProperty( who , CLASSEID_MAGE ) )
		mage_gear := ByPassForMages( CLASSEID_MAGE );
	endif

	foreach item in ListEquippedItems( who )
		if( item.graphic in mage_gear )
		elseif( GetObjProperty( item , "MagicPenalty" ) )
			penalty := penalty + GetObjProperty( item , "MagicPenalty" );
		endif
	endforeach
	if( penalty > 100 )
		penalty := 100;
	endif

	var mageequippedint := 0;
	var magebonusefficiency := 0;
	if( GetObjProperty( who, CLASSEID_MAGE ) )
		foreach mageitem in ListEquippedItems( who )
			if( GetObjProperty( mageitem, "int" ) )
				mageequippedint := mageequippedint + Cint( GetObjProperty( mageitem, "int" ) );
				//Print("Found item with int: " + mageitem.desc + " with int value of " + GetObjProperty( mageitem, "int" ) );
				//Print("Total mage int is now: " + mageequippedint);
			endif
		endforeach
		//Print("Magic efficiency penalty is: " + penalty);
		//Print("Mage equipped int is: " + mageequippedint);
		magebonusefficiency := Cint( mageequippedint / 10 );
		//Print("Mage bonus efficiency is: " + magebonusefficiency);
		penalty := Cint( penalty - magebonusefficiency );
		//Print("In GMEP: Total magic efficiency penalty is: " + penalty);

	endif

	return Cint(penalty);

endfunction


function GetProtLevel( cast_on, element )

	var prot;

	case( element )

		FIRE:	prot := GetObjProperty( cast_on , "FireProtection" );
			break;

		AIR:	prot := GetObjProperty( cast_on , "AirProtection" );
			break;

		EARTH:	prot := GetObjProperty( cast_on , "EarthProtection" );
			break;

		WATER:	prot := GetObjProperty( cast_on , "WaterProtection" );
			break;

		NECRO:	prot := GetObjProperty( cast_on , "NecroProtection" );
			break;

		HOLY:	prot := GetObjProperty( cast_on , "HolyProtection" );
			break;

		default:

	endcase

	if( !prot )
		prot := 0;
	endif

	return prot;

endfunction


function GetResultingElementalProt( cast_on, element )

	// Remove opposing complementing prots, what u get is what u get now
	return GetProtLevel( cast_on, element );
	
	var complementary;
	var opposed;
	case( element )
		FIRE:	complementary 	:= WATER;
			opposed		:= AIR;
			break;

		AIR:	complementary 	:= FIRE;
			opposed		:= EARTH;
			break;

		EARTH:	complementary 	:= AIR;
			opposed		:= WATER;
			break;

		WATER:	complementary 	:= EARTH;
			opposed		:= FIRE;
			break;
	endcase

	var eprot := GetProtLevel( cast_on, element );
	var cprot := GetProtLevel( cast_on, complementary );
	var oprot := GetProtLevel( cast_on, opposed );

	if( oprot < 0 )
		oprot := 6 - oprot;
	endif

	var resultprot := eprot + Cint(cprot / 2) -  Cint(oprot / 2);

	return resultprot;

endfunction


function GetResultingPlaneProtection( cast_on, plane )

	// remove complementary/opposing prots
	return GetProtLevel( cast_on, plane );
	
	var opposed;
	if( plane == NECRO )
		opposed := HOLY;
	elseif( plane == HOLY )
		opposed := NECRO;
	else
		return 0;
	endif

	var planeprot := GetProtLevel( cast_on, plane );
	var opposedprot := GetProtLevel( cast_on, opposed );

	if( opposedprot < 0 )
		opposedprot := 6 - opposedprot;
	endif

	var resultingprot := planeprot - opposedprot;

	return resultingprot;

endfunction


function GetScript( spellid )

	var spellcfg := ReadConfigFile( ":*:spells" );
	var script := spellcfg[spellid].Script;
	if( spellid <= MAX_NORMAL_SPELL )
		script := ":spells:" + script;
	elseif( spellid <= MAX_NECRO_SPELL )
		script := ":necro:" + script;
	elseif( spellid <= MAX_EARTH_SPELL )
		script := ":earth:" + script;
	elseif( spellid <= MAX_RITUAL_SPELL )
		script := ":artificier:" + script;
	elseif( spellid <= 181 and spellid >= 166 )
		script := ":holybook:" + script;
	elseif( spellid <=197 and spellid >= 182 )
		script := ":songbook:" + script;
	endif

	return script;

endfunction


function IsProtected( caster, cast_on, circle, nomsg := 0 )
	
	var protserial := GetObjProperty( cast_on, "MagicImmunity" );
	var protlvl	 := GetObjProperty( cast_on, "PermMagicImmunity" );
	if( !protlvl )
		protlvl := 0;
	endif

	if(GetObjProperty( cast_on , CLASSEID_WARRIOR ))
		//Print($"Target is a warrior!");
		if( protlvl == 0)
			circle := circle * ClasseBonus( cast_on, CLASSEID_WARRIOR );
		elseif( protlvl <= 6)
			circle := circle;
		else
			circle := circle * ClasseBonus( cast_on, CLASSEID_WARRIOR );
		endif
	endif

	var cmi := 0 - protlvl;
	var item;
	var charges;
	var cursed;

	if( protserial )
		foreach thing in ListEquippedItems( cast_on )
			if( thing.serial == protserial )
				item := thing;
				charges := Cint( GetObjProperty( item, "MagicImmunity" ) );
				cursed := GetObjProperty( item, "Cursed" );
				if( !charges )
					EraseObjProperty( cast_on, "MagicImmunity" );
					EraseObjProperty( item, "MagicImmunity" );
					PrintTextAbovePrivate(item, cstr(item.desc + " is out of charges!"), cast_on );
					CheckForAnotherProtItem( cast_on, item, "MagicImmunity" );
					IncRevision(item);
				endif
				break;
			endif
		endforeach
	endif

	if( charges >= circle )
		charges := charges - circle;
		SetObjProperty( item, "MagicImmunity", charges );
		IncRevision(item);
		if( !cursed )
			if(nomsg)
				return IMMUNED;
			endif
			PrintTextAbovePrivate( cast_on, cstr("Your " + item.desc + " protected you from the spell!"), cast_on );
			return IMMUNED;
		else
			return CURSED;
		endif

	elseif( cmi >= circle )
		return CURSED;

	elseif( protlvl >= circle )
		if(nomsg)
			return IMMUNED;
		endif
		PrintTextAbovePrivate( cast_on, cstr(caster.name + "'s spell is absorbed by your magical protection!") , cast_on );
		PrintTextAbovePrivate( cast_on, cstr("The spell dissipates upon contact with " + cast_on.name + "'s magical barrier!") , caster );
		return IMMUNED;
	endif

	return 0;

endfunction


function ModifyWithMagicEfficiency( who, val )

	if( GetObjProperty( who, CLASSEID_MAGE ) )
		val := CInt(val * ClasseBonus( who, CLASSEID_MAGE ));
	elseif( GetObjProperty( who, CLASSEID_MYSTIC_ARCHER ) )
		val := CInt(val * ClasseBonus( who, CLASSEID_MYSTIC_ARCHER ));
	elseif( GetObjProperty( who, CLASSEID_WARRIOR ) )
		val := CInt(val / ClasseBonus( who, CLASSEID_WARRIOR ));
	endif

	var penalty := CInt( GetMagicEfficiencyPenalty( who ) );
	if( penalty >= 100 )
		return 0;
	endif

	return CInt( val * ( 100 - penalty ) / 100 );

endfunction


function ModifyWithBardicEfficiency( who, val )

	if( GetObjProperty( who, CLASSEID_BARD ) )
		val := CInt(val * ClasseBonus( who, CLASSEID_BARD ));
	endif

	var penalty := 0;

	return CInt( val * ( 100 - penalty ) / 100 );

endfunction


// 2026-12-12: kind names the form in the saved "ActiveForm" marker (polymorph, shapeshift, liche, wraithform)
function PolymorphMobile( cast_on, new_form, new_color, duration, modd := 0, liche := 0, kind := "poly" )

	var parms := {};

	parms[1] := cast_on;
	parms[2] := Cint( new_form );
	parms[3] := Cint( new_color );
	parms[4] := Cint( duration );
	parms[5] := modd;
	parms[6] := liche;
	parms[7] := kind;

	Start_script( ":summoning:polymorphing", parms );

endfunction


function Reflect( source, targ )

	if(source.dead) return; endif
	if(targ.dead) return; endif

	PlaySoundEffect( source, SFX_SPELL_MAGIC_REFLECTION );
	PlayObjectCenteredEffect( source, FX_SPELL_MAGIC_REFLECTION , SPEED_SPELL_MAGIC_REFLECTION , LOOP_SPELL_MAGIC_REFLECTION );
	SendSysMessage( source, "Your magic reflect spell saved you!" );
	if( source.SPELL_EFFECT_TYPE_MOVING == 1 )
		Sleep( 1 );
		PlayMovingEffect(source, targ, source.SPELL_EFFECT_ID, source.SPELL_EFFECT_SPEED, source.SPELL_EFFECT_LOOP, explode := 0);
	endif

endfunction


function Reflected( caster, cast_on, circle )

	var source	:= caster;
	var targ	:= cast_on;
	
	if(GetObjProperty( cast_on , CLASSEID_WARRIOR ))
		return targ;
	endif

	if( source == targ )
		return targ;
	endif

	var permmr   := Cint( GetObjProperty( targ, "Permmr" ) );
	var corrupmr := Cint( 0 - permmr );
	var protserial := Cint( GetObjProperty( targ, "SpellReflect") );
	var item;
	var cursed;
	var charges;
	if( protserial )
		set_critical(1);
		foreach thing in ListEquippedItems( targ )
			if( thing.serial == protserial )
				item := thing;
				cursed  := GetObjProperty( item, "Cursed" );
				charges := Cint( GetObjProperty( item, "SpellReflect" ) );
				if( !charges )
					EraseObjProperty( item, "SpellReflect" );
					EraseObjProperty( targ, "SpellReflect" );
					PrintTextAbovePrivate( item, cstr(item.desc + " is out of charges!"), targ );
					CheckForAnotherProtItem( targ, item, "SpellReflect" );
					IncRevision(item);
				endif
				break;
			endif
		endforeach
		set_critical(0);
	endif


	if( charges and charges >= circle )
		charges := Cint(charges - circle);
		SetObjProperty( item, "SpellReflect", charges );
		IncRevision(item);
		if( !cursed )
			PrintTextAbovePrivate( targ , cstr("Your " + item.desc + " reflected the spell!") , targ );
			source := cast_on;
			targ := caster;
			Reflect( source, targ );
			//ReflectBack( caster, cast_on, source, targ, circle );
		else
			PrintTextAbovePrivate( targ, cstr("Your " + item.desc + " prevent all reflections!"), targ );
		endif

	elseif( corrupmr >= circle )
		PrintTextAbovePrivate( targ, cstr("One of your item prevent all reflections!"), targ );

	elseif( Cint(GetObjProperty( targ, "mr" )) >= circle )
		EraseObjProperty(targ, "mr");
		BuffOff( targ , "magicreflection" );  // 2026-10-25: Magic Reflection icon off (ZH2.5 1.1.5 port, 07e7bc6)
		source := cast_on;
		targ := caster;
		Reflect( source, targ );
		//ReflectBack( caster, cast_on, source, targ, circle );

	elseif( permmr >= circle )
		source := cast_on;
		targ := caster;
		Reflect( source, targ );
		//ReflectBack( caster, cast_on, source, targ, circle );
	endif


	if( targ == caster )
		SendSysmessage( caster , "The spell is reflected back to you!" );
	endif

	return targ;

endfunction


function Resisted( caster , cast_on , circle , dmg )

	// 2026-12-15: a spell that hits in waves can outlive its NPC caster. That always did no damage, but printed an error.
	if( !caster || !cast_on ) return 0; endif
	if( cast_on.dead ) return 0; endif
	if( caster.dead ) return 0; endif

	var points 	:= circle * 40;
	var magery 	:= GetEffectiveSkill( caster  , SKILLID_MAGERY );
	var evalint 	:= GetEffectiveSkill( caster  , SKILLID_EVALINT );
	var resist 	:= GetEffectiveSkill( cast_on , SKILLID_MAGICRESISTANCE );
	var chance 	:= Cint( resist / 6);
	var chance2 	:= Cint( resist - ((magery / 4) + (circle * 6)) );

	if( chance2 > chance )
		chance := chance2;
	endif

	if( GetObjProperty( cast_on , CLASSEID_MAGE ) )
		chance := Cint( chance * ClasseBonus( cast_on , CLASSEID_MAGE ) );
	elseif( GetObjProperty( cast_on , CLASSEID_PALADIN ) )
		//Print("Base Chance Pala 1: " + chance);
		var halfmod := ClasseBonus(cast_on , CLASSEID_PALADIN) - 1; // 1.75  - 1   = 0.75
		halfmod := halfmod * 0.5;                                   // 0.75  * 0.5 = 0.375
		halfmod := (1 + halfmod);                                   // 0.375 + 1   = 1.375
		chance := Cint( chance * halfmod );
		//Print("Base Chance Pala 2: " + chance);
	elseif( GetObjProperty( cast_on , CLASSEID_WARRIOR ) )
		var bonus := ClasseBonus( cast_on , CLASSEID_WARRIOR );
		chance := Cint( chance / bonus / 2 );
		resist := Cint( resist / bonus );
	endif

	if( GetObjProperty( caster , CLASSEID_MAGE ) )
		chance := Cint( chance / ClasseBonus( caster , CLASSEID_MAGE ) );
	elseif( GetObjProperty( caster , CLASSEID_PALADIN ) )
		chance := Cint( chance / ClasseBonus( caster , CLASSEID_PALADIN ) );
	elseif( GetObjProperty( caster , CLASSEID_WARRIOR ) )
		var bonus := ClasseBonus( caster , CLASSEID_WARRIOR );
		chance := Cint( chance * bonus * 2 );
		resist := Cint( resist * bonus );
	endif

	if( resist < 35 )
		AwardSkillPoints( cast_on , SKILLID_MAGICRESISTANCE , Cint( points / 3 ) );
	endif

	if( Random(100)+1 <= chance )
		SendSysMessage( cast_on , "You feel yourself resisting magical energy!" );
		PlaySoundEffect( cast_on , SFX_SPELL_WEAKEN );
		PlayObjectCenteredEffect( cast_on , FX_SPELL_CURSE , 5 , 5 );
		dmg := Cint( dmg / 2 );
		if( dmg < 1 )
			dmg := 1;
		endif
		AwardSkillPoints( cast_on , SKILLID_MAGICRESISTANCE , points );
	endif

	dmg := Cint( dmg * (1 + (evalint - resist) / 200) );

	if( GetObjProperty( cast_on , CLASSEID_MAGE ) )
		dmg := Cint( dmg / ClasseBonus( cast_on , CLASSEID_MAGE ) );
	// elseif( GetObjProperty( cast_on , CLASSEID_PALADIN ) )
	// 	dmg := Cint( dmg / ClasseBonus( cast_on , CLASSEID_PALADIN ) );
	elseif( GetObjProperty( cast_on , CLASSEID_WARRIOR ) )
		dmg := Cint( dmg * ClasseBonus( cast_on , CLASSEID_WARRIOR ) );
	endif

	if( dmg < 0 )
		dmg := 1;
	endif

	return dmg;

endfunction


// 2026-12-12: a Magic Resistance roll that also works on NPCs. CheckSkill returns success for every NPC
// (ShilCheckSkill, attributes hooks), so a spell that acts "unless the target resists" never acted on a
// monster: Dispel and Mass Dispel on summons, Paralyze Field, the halving of field damage. A player still
// rolls through CheckSkill (skill gain included). An NPC rolls the chance that hook gives players:
// (skill - difficulty + 20) x 2.5%, at most 98%, and none at all with no Magic Resistance. 1 = resisted.
function MagicResistRoll( who , difficulty , points := 0 )

	if( !who.isa(POLCLASS_NPC) )
		return CheckSkill( who , SKILLID_MAGICRESISTANCE , difficulty , points );
	endif

	var mr_skill := GetEffectiveSkill( who , SKILLID_MAGICRESISTANCE );
	if( mr_skill <= 0 )
		return 0;
	endif

	var mr_chance := CInt( mr_skill - difficulty + 20 );
	if( mr_chance < 0 )
		return 0;
	elseif( mr_chance == 0 )
		mr_chance := 2;
	else
		mr_chance := CInt( mr_chance * 2.5 );
		if( mr_chance > 98 )
			mr_chance := 98;
		endif
	endif

	if( RandomInt( 100 ) < mr_chance )
		return 1;
	endif
	return 0;

endfunction


function ResistedDefinedSkillGain( caster , cast_on , dmg , diff , points := 0 )

	if( cast_on.dead ) return 0; endif
	if(caster.dead) return 0; endif

	var evalint;
	if( caster )
		evalint := GetEffectiveSkill( caster  , SKILLID_EVALINT );
	endif

	if( !evalint )
		evalint := 0;
	endif

	var resist	:= GetEffectiveSkill( cast_on , SKILLID_MAGICRESISTANCE );

	if( MagicResistRoll( cast_on, diff, points ) )	// 2026-12-12: NPCs get a real roll (they always "resisted", so fields did half to every monster)
		dmg := Cint( dmg / 2 );
		if( dmg < 1 )
			dmg := 1;
		endif
	endif

	dmg := Cint( dmg * (1 + (evalint - resist) / 200) );

	if( GetObjProperty( cast_on , CLASSEID_MAGE ) )
		dmg := Cint( dmg / ClasseBonus( cast_on , CLASSEID_MAGE ) );
	elseif( GetObjProperty( cast_on , CLASSEID_PALADIN ) )
		dmg := Cint( dmg / ClasseBonus( cast_on , CLASSEID_PALADIN ) );
	elseif( GetObjProperty( cast_on , CLASSEID_WARRIOR ) )
		dmg := Cint( dmg * ClasseBonus( cast_on , CLASSEID_WARRIOR ) );
	endif

	if( dmg < 0 )
		dmg := 1;
	endif

	return dmg;

endfunction


function Send_Attack( ttarget , source , spellid := 0 )

	var ev := array;
	ev.+type;
	ev.+source;

	ev.type := SYSEVENT_ENGAGED;
	ev.source := source;
	
 	if (spellid)
		ev.+spell;
		ev.type := 0x0800; //spell attack
		ev.spell := spellid;
		SendEvent(ttarget, ev);
 	else
		SendEvent( ttarget , ev );
	endif

endfunction


function SummonCreature( caster , npctemplate , cast_loc , sfx := 0x0218 , delay := 0 )

	var parms := {};

	parms[1] := caster;
	parms[2] := npctemplate;
	parms[3] := cast_loc;
	parms[4] := sfx;
	parms[5] := delay;

	Start_script( ":summoning:summoning" , parms );

endfunction

function TruncPkgName( name )

	if( name[1] == ":" )
		var i;
		for( i := 2 ; i <= len(name) ; i := i + 1 )
			if( name[i] == ":" )
				break;
			endif
		endfor

		return name[i+1,len(name)];

	else
		return name;
	endif

endfunction


// 2026-12-24: was a player hurt since the last look? What poison took is left out (#PoisonLoss, :summoning:processpoisonmod).
// Both byref values are brought up to date.
function HurtWhileCasting( caster, byref last_hp, byref last_poison )
	var now_hp := GetHP( caster );
	var now_poison := CInt( GetObjProperty( caster, "#PoisonLoss" ) );
	var hurt := 0;
	if( now_hp + now_poison - last_poison < last_hp )
		hurt := 1;
	endif
	last_hp := now_hp;
	last_poison := now_poison;
	return hurt;
endfunction

function TryToCast( caster, spell, anim := ANIM_CAST_DIR )
	var allowed_spells := array{
	//Magery Spells
	2, //Create Food
	4, //Heal
	6, //Night Sight
	7, //Reactive Armor
	9, //Agility
	10, //Cunning
	11, //Cure
	14, //Magic Untrap
	15, //Protection
	16, //Strength
	17, //Bless
	21, //Telekinesis
	22, //Teleport
	23, //Unlock
	25, //Arch Cure
	26, //Arch Protection
	29, //Greater heal
	32, //Recall
	35, //Incognito
	36, //Spell Reflection
	44, //Invisibility
	45, //Mark
	48, //Reveal
	52, //Gate
	56, //Polymorph
	59, //Resurrection
	//Necro Book Spells
	78, //Liche
	//Earth Book Spells
	81, //Antidote
	82, //Owl Sight
	86, //Earth Blessing
	87, //Earth Portal
	88, //Nature's Touch
	91, //Shapeshift
	//Holy Book Spells
	166, //Grand Feast
	168, //Light of Day
	169, //Angelic Aura
	171, //Seraphim's Will
	172, //Angelic Gate
	173, //Remove Curse
	177, //Enlightenment
	178, //Revive
	179 //Sanctuary
	};

	var allowed := spell in allowed_spells;
	if(!allowed)
		if( !caster.cmdlevel )
			if( IsInAntiMagicArea( caster ) )
				SendSysMessage( caster, ERROR_MSG_ANTI_MAGIC_AREA );
				return IN_ANTIMAGIC_AREA;
			endif
		endif
	endif

	if (caster.hidden)
		caster.hidden := 0;
	endif
	
	if (caster.dead)
		return 0;
	endif

	// 2026-12-22: silenced for a few seconds by a gargoyle Court Mage (gargoyleabilities.inc, silence)
	if( ReadGameClock() < CInt( GetObjProperty( caster, "#Silenced" ) ) )
		SendSysMessage( caster, "You are silenced and cannot speak the words." );
		return 0;
	endif
	// 2026-12-22: somebody is listening (#Hush): Ishtass (:orcs:thehush) and the Buried King (:orcs:ordanord) hear a spell begin
	if( ReadGameClock() <= CInt( GetObjProperty( caster, "#Hush" ) ) )
		SetObjProperty( caster, "#HushHeard", ReadGameClock() );
	endif

	//Variables declaration and initialisation
	var conf	 := ReadConfigFile( ":*:spells" );
	var elem	 := FindConfigElem( conf, spell );
	var circ	 := GetConfigInt( elem, "Circle" );
	conf	 	 := ReadConfigFile( ":*:circles" );
	var spelldelay := Cint( conf[circ].Delay );
	var value	 := Cint( conf[circ].PointValue );
	var manacost	 := Cint( conf[circ].Mana );
	var difficulty := Cint( conf[circ].Difficulty );
	var circle	:= conf[circ].UseCircle;

	//Casting Options management
	var options := GetObjProperty( caster, CASTINGOPT_PROP_NAME );
	if( !options )
		options := GetObjProperty( caster, PERM_CASTINGOPT_PROP_NAME );
		if( !options )
			options := "";
		endif
	else
		// 2026-12-22: a Magery scroll over the class's circle limit is refused here, with the options still set, so
		// the scroll is kept (ScrollSpellReachedCast). The spell's own check, the same one, only comes after TryToCast.
		if( FindOption( options, CASTINGOPT_USE_SCROLL ) and spell <= 64 )
			if( !can_cast( caster, circ ) )
				return 0;
			endif
		endif
		// 2026-12-24: the same for a weapon in hand that blocks casting; the scroll was used up
		if( FindOption( options, CASTINGOPT_USE_SCROLL ) and !FindOption( options, CASTINGOPT_ANY_EQUIPMENT ) )
			if( HandsBlockCasting( caster ) )
				return INVALID_EQUIPMENT;
			endif
		endif
		EraseObjProperty( caster, CASTINGOPT_PROP_NAME );
	endif
	
	sendDiff( caster, difficulty );
	//Try to cast the spell
	PerformAction( caster, anim );

	//Speak the power words
	if ( !FindOption( options, CASTINGOPT_NO_WORDS ) )	
		SpeakPowerWords( caster, spell );
	endif

	//Check for the equipment in hands
	if( !FindOption( options, CASTINGOPT_ANY_EQUIPMENT ) )

		if( HandsBlockCasting( caster ) )
			return INVALID_EQUIPMENT;
		endif
	endif

	//Delay and interruption management
	if( !FindOption( options, CASTINGOPT_NO_DELAY ) )
		var shp := GetHP(caster);
		var sx := caster.x;
		var sy := caster.y;
		var sz := caster.z;

		//Warriors cast slower
		if( GetObjProperty( caster, CLASSEID_WARRIOR ) )
			spelldelay := Cint( spelldelay * ClasseBonus( caster, CLASSEID_WARRIOR ) );
		endif
		if(spell == 32)
			spelldelay := 5000;
		elseif(spell == 52)
			spelldelay := 8000;
		endif
		var nearbyDanger;
		// 2026-12-24: a hit interrupts every spell of a player, not only Recall and Gate (those keep their own rule below)
		var hit_check := 0;
		if( !caster.isA( POLCLASS_NPC ) && spell != 32 && spell != 52 )
			hit_check := 1;
		endif
		var last_hp := shp;
		var last_poison := CInt( GetObjProperty( caster, "#PoisonLoss" ) );

		while( spelldelay >= 500 )
			if (!can_cast(caster, circle))
				return 0;
			endif
			Sleepms( 500 );
			spelldelay := spelldelay - 500;
			nearbyDanger := ListHostiles(caster,4);
			if( (spell == 32 || spell == 52) && len(nearbyDanger) )
				foreach mob in nearbyDanger
					if(CheckLineOfSight( mob, caster ))
						SendSysmessage( caster, ERROR_MSG_INTERRUPTED );
						PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
						PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
						return INTERRUPTED;
					endif
				endforeach
			endif
			
			if( (spell == 32 || spell == 52) && GetHP(caster) < shp )
				SendSysmessage( caster, ERROR_MSG_INTERRUPTED );
				PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
				PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
				return INTERRUPTED;
			endif

			if( hit_check )
				if( HurtWhileCasting( caster, last_hp, last_poison ) )
					SendSysmessage( caster, ERROR_MSG_INTERRUPTED );
					PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
					PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
					return INTERRUPTED;
				endif
			endif

			// Using a scroll? Not allowed to move then!
			if( FindOption( options , CASTINGOPT_USE_SCROLL ) )
				if( caster.x != sx or caster.y != sy or caster.z != sz )
					SendSysmessage( caster, ERROR_MSG_LOST_CONCENTRATION );
					PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
					PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
					return INTERRUPTED;
				endif
			endif

			// 2026-12-12: Earthquake (57) joins Recall and Gate: move during the cast and it is lost, before any
			// mana or reagents are spent. Unlike those two, nearby hostiles do not interrupt it.
			if(/* circ > 8 || */ spell == 32 || spell == 52 || spell == 57)
				if( caster.x != sx or caster.y != sy or caster.z != sz )
					SendSysmessage( caster, ERROR_MSG_LOST_CONCENTRATION );
					PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
					PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
					return INTERRUPTED;
				endif
			endif
		endwhile

		sleepms( spelldelay );

		if( hit_check )	// 2026-12-24: it compared the health with itself
			if( HurtWhileCasting( caster, last_hp, last_poison ) )
				SendSysmessage( caster , ERROR_MSG_INTERRUPTED );
				PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
				PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
				return INTERRUPTED;
			endif
		endif
/*
		if( caster.x != sx or caster.y != sy or caster.z != sz )
			SendSysmessage( caster, ERROR_MSG_LOST_CONCENTRATION );
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			return INTERRUPTED;
		endif
*/
	endif
	
	//Consume the mana
	if( !FindOption( options, CASTINGOPT_NO_MANA ) )
		if( !ConsumeMana( caster, spell ) )
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE);
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			SendSysMessage( caster, ERROR_MSG_NOT_ENOUGH_MANA );
			return NO_MANA;
		endif
	endif

	//Consume the reagents
	if( !FindOption( options, CASTINGOPT_NO_REAGENTS ) )
		if( !ConsumeReagents( caster, spell ) )
			// 2026-10-03: the spell fails, so the mana taken above comes back (as for a skill fizzle)
			if( !FindOption( options, CASTINGOPT_NO_MANA ) )
				SetMana(caster, GetMana(caster)+manacost);
				if( GetMana(caster) > GetMaxMana(caster) )
					SetMana(caster, GetMaxMana(caster));
				endif
			endif
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE , LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			SendSysMessage( caster, ERROR_MSG_NOT_ENOUGH_REAGENTS );
			return NO_REGS;
		endif
	endif

	// toad - half skill gain for scrolls
	if( FindOption( options , CASTINGOPT_SCROLL_SKILL_GAIN ) )
		value := CInt(value);
	endif

	//Do the skill check and return mana if failure occur
	if( !FindOption( options , CASTINGOPT_NO_SKILL_CHECK ) )
      if( !CheckSkill( caster , SKILLID_MAGERY , difficulty , value ) )
			SetMana(caster, GetMana(caster)+manacost);
			if( GetMana(caster) > GetMaxMana(caster) )
				SetMana(caster, GetMaxMana(caster)); 
			endif
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
			PlaySoundEffect( caster, SFX_SPELL_FIZZLE );
			SendSysmessage( caster, ERROR_MSG_FIZZLE );
			return NO_SKILL;
		endif
	endif

	return SUCCESS;

endfunction

// 2026-12-24: taken out of TryToCast, which asks twice. 1 (with the message and the fizzle) when something in hand blocks casting.
function HandsBlockCasting( caster )

	var hand1	:= GetEquipmentByLayer( caster, LAYER_HAND1 );
	var hand2	:= GetEquipmentByLayer( caster, LAYER_HAND2 );
	if( !hand1 and !hand2 )
		return 0;
	endif

	var weapcfg := ReadConfigFile( ":*:itemdesc" );
	var blocked := 0;
	if( hand1 and weapcfg[hand1.objtype].BlocksCastingIfInHand != 0 )
		blocked := 1;
	endif
	if( hand2 and weapcfg[hand2.objtype].BlocksCastingIfInHand != 0 )
		blocked := 1;
	endif

	if( blocked )
		SendSysmessage( caster, ERROR_MSG_WRONG_EQUIPMENT );
		PlayObjectCenteredEffect( caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect( caster, SFX_SPELL_FIZZLE );
	endif
	return blocked;

endfunction

function SendBoostMessage( mobile, targ, spell, points, delay, a )
// 2026-10-03: the x0.8 is gone; DoTempMod stopped scaling the amount in 3.0.3, so the message showed 80% of what was applied.
points := CInt(points);
	// 2026-12-24: minutes with one decimal at most ("25.1", "5"); it read "25.083333333333332 minutes"
	var tenths := CInt( delay / 6.0 + 0.5 );
	var minutes := CStr( tenths / 10 );
	if( tenths % 10 )
		minutes := minutes + "." + CStr( tenths % 10 );
	endif
	if(!delay)
        if( mobile.serial != targ.serial )
			SendSysMessage( mobile, "You cast "+spell+" on "+targ.name+" for "+points+" points." );
		else
			SendSysMessage( mobile, "You cast "+spell+" on yourself for "+points+" points." );
        endif
 
        if( mobile.serial != targ.serial )
			if( a == 1 )
                 SendSysMessage( targ, "You recieved an "+spell+" boost for "+points+" points." );
			else
                 SendSysMessage( targ, "You recieved a "+spell+" boost for "+points+" points." );
			endif
		endif
	else
        if( mobile.serial != targ.serial )
			SendSysMessage( mobile, "You cast "+spell+" on "+targ.name+" for "+points+" points. The effect will last for "+minutes+" minutes." );
		else
			SendSysMessage( mobile, "You cast "+spell+" on yourself for "+points+" points. The effect will last for "+minutes+" minutes." );
        endif
 
        if( mobile.serial != targ.serial )
			if( a == 1 )
                 SendSysMessage( targ, "You recieved an "+spell+" boost for "+points+" points. The effect will last for "+minutes+" minutes." );
			else
                 SendSysMessage( targ, "You recieved a "+spell+" boost for "+points+" points. The effect will last for "+minutes+" minutes." );
			endif
		endif
	endif
 return 1;
endfunction

function SmartAoE( caster, victims)

	// 2026-12-21 (review): field tiles call this every second or so, mostly with nobody in them
	if( !victims.Size() )
		return victims;
	endif

	// 2026-10-25: NPC casters follow the monster-side / player-side rules in NpcSmartAoE (ZH2.5 1.1.5 port)
	if( caster.isa(POLCLASS_NPC) )
		return NpcSmartAoE( caster, victims );
	endif

	var caster_RPer := GetObjProperty(caster, "IsRPer");
	var caster_noPK := PvpOffAt( caster );	// 2026-12-22: safe areas too
	var caster_CW := GetObjProperty(caster, "cwarring");
	var caster_CWcolor := GetObjProperty(caster,"cwcolor");
	var to_remove := {};
	var i;
	if(DEBUG_MODE)
		SendSysMessage( caster, "caster_noPK "+caster_noPK, color :=53);
		SendSysMessage( caster, "caster_CW "+caster_CW, color :=53);
		SendSysMessage( caster, "caster_CWcolor "+caster_CWcolor, color :=53);
	endif
	for(i:=1; i<=victims.Size(); i:=i+1)
		var victim_RPer := GetObjProperty(victims[i], "IsRPer" );
		var victim_noPK := PvpOffAt( victims[i] );
		var victim_CWcolor := GetObjProperty(victims[i],"cwcolor");
		var same_faction := caster_RPer == victim_RPer;
		var same_CWcolor := 0;
		if (caster_CW)
			if (GetGlobalProperty("cwtype") != "k")
				same_CWcolor := victim_CWcolor == caster_CWcolor;
			endif
		endif
		if(DEBUG_MODE)
			SendSysMessage( caster, victims[i].name, color :=63);
			SendSysMessage( caster, "victim_noPK "+victim_noPK, color :=53);
			SendSysMessage( caster, "same_faction "+same_faction, color :=53);
			SendSysMessage( caster, "same_CWcolor "+same_CWcolor, color :=53);
		endif
		// 2026-09-22: the caster was only ever skipped through the party rule, so a
		// solo caster inside their own area of effect was hit (or frozen) as well.
		if (victims[i].serial == caster.serial)
			to_remove.append(i);
		elseif ((victims[i].isa(POLCLASS_NPC)) && (victims[i].master == caster))
			to_remove.append(i);
		elseif ((victims[i].isa(POLCLASS_NPC)) && victims[i].master && caster.party && (victims[i].master.party == caster.party))
			to_remove.append(i);
		elseif ((!victims[i].isa(POLCLASS_NPC)) && caster.party && (victims[i].party == caster.party))
			to_remove.append(i);
		elseif (( !victims[i].isa(POLCLASS_NPC)) && victims[i].master == caster )
			to_remove.append(i);
		elseif (IsInSafeArea(victims[i]))
			to_remove.append(i);
		endif
		if (!caster.isa(POLCLASS_NPC) && !caster.cmdlevel && !victims[i].isa(POLCLASS_NPC))
			if((caster_noPK) || (victim_noPK) || (!same_faction) || (same_CWcolor) || PvP_KeepsOut(caster, victims[i]))	// 2026-12-24: the Grand Arena
				if (DEBUG_MODE)
					SendSysMessage( caster, "erased", color :=34);
				endif
				// This is a second, independent exclusion check from the
				// party/master/safe-area chain above -- a victim can match both
				// (e.g. a party member also standing in a noPK-flagged area).
				// Guard against appending the same index twice, since the
				// reverse-order erase below assumes each index appears once;
				// a duplicate would erase two different array slots for what
				// was meant to be one victim, incorrectly stripping an extra,
				// unrelated victim from the AoE.
				if(!(i in to_remove))
					to_remove.append(i);
				endif
			endif
		endif
	endfor

	// Erase in reverse order so indices stay valid
	for(i:=to_remove.Size(); i>=1; i:=i-1)
		if(DEBUG_MODE)
			SendSysMessage( caster, "SmartAoE removing: " + victims[to_remove[i]].name, color :=34);
		endif
		victims.erase(to_remove[i]);
	endfor

	return victims;
endfunction

function SmartBoost(caster, affected)

	// 2026-10-25: NPC casters boost their own side only, see NpcSmartBoost (ZH2.5 1.1.5 port)
	if( caster.isa(POLCLASS_NPC) )
		return NpcSmartBoost( caster, affected );
	endif

	var caster_RPer := GetObjProperty(caster, "IsRPer");
	var caster_CW := GetObjProperty(caster, "cwarring");
	var caster_CWcolor := GetObjProperty(caster,"cwcolor");
	var to_remove := {};
	var i;
	if(DEBUG_MODE)
		SendSysMessage( caster, "caster_RPer "+caster_RPer, color :=53);
		SendSysMessage( caster, "caster_CW "+caster_CW, color :=53);
		SendSysMessage( caster, "caster_CWcolor "+caster_CWcolor, color :=53);
	endif
	for(i:=1; i<=affected.Size(); i:=i+1)
		var victim_RPer := GetObjProperty(affected[i], "IsRPer" );
		var victim_CWcolor := GetObjProperty(affected[i],"cwcolor");
		var same_faction := caster_RPer == victim_RPer;
		var same_CWcolor := 1;
		if (caster_CW)
			if (GetGlobalProperty("cwtype") != "k")
				same_CWcolor := victim_CWcolor == caster_CWcolor;
			endif
		endif
		if(DEBUG_MODE)
			SendSysMessage( caster, affected[i].name, color :=63);
			SendSysMessage( caster, "victim_RPer "+victim_RPer, color :=53);
			SendSysMessage( caster, "same_faction "+same_faction, color :=53);
			SendSysMessage( caster, "same_CWcolor "+same_CWcolor, color :=53);
		endif
		if (!caster.isa(POLCLASS_NPC) && !caster.cmdlevel && !affected[i].isa(POLCLASS_NPC))
			if((!same_faction) || (!same_CWcolor) || PvP_KeepsOut(caster, affected[i]))	// 2026-12-24: the Grand Arena
				if (DEBUG_MODE)
					SendSysMessage( caster, "erased", color :=34);
				endif
				to_remove.append(i);
			endif
		endif
	endfor

	// Erase in reverse order so indices stay valid
	for(i:=to_remove.Size(); i>=1; i:=i-1)
		if(DEBUG_MODE)
			SendSysMessage( caster, "SmartBoost removing: " + affected[to_remove[i]].name, color :=34);
		endif
		affected.erase(to_remove[i]);
	endfor

	return affected;

endfunction

// 2026-10-25: NPC versions of SmartAoE/SmartBoost (ZH2.5 1.1.5 port). SmartAoE and SmartBoost hand NPC casters
// to these, so every area spell and song an NPC casts follows the same rules. Monsters (NPCs with no master) are
// on one side, players and their pets on the other: a monster's area spells hit players and pets and boost
// monsters, a pet's do the reverse. Town NPCs, guards and vendors are bystanders that NPC area spells never touch.
// The boss mass specials in npccast.inc (Massgust, Massvatten...) still use their own inline filter.
function IsBystanderNpc( mobile )

	if( !mobile.isa(POLCLASS_NPC) || mobile.master )
		return 0;
	endif

	if( mobile.enabled("invul") )	// 2026-10-25: invul is a privilege; mobiles have no .invul member
		return 1;
	endif

	// Townsfolk, guards, merchants, healers, shrines and player vendors are all alignment good in npcdesc.cfg
	// (also some good creatures: pixies, wisps, unicorns, humuc). 2026-12-25: and so are the ones in a package.
	if( NpcDescElem( mobile.npctemplate ).alignment == "good" )
		return 1;
	endif

	return 0;

endfunction

// 2026-10-25: a monster's own minions (animate dead, NPC summons: master is an NPC) are monster side too.
// Pass is_bystander when the caller already has it, to skip a second npcdesc lookup (-1 = work it out).
function IsMonsterSide( mobile, is_bystander := -1 )

	if( !mobile.isa(POLCLASS_NPC) )
		return 0;
	endif

	var owner := mobile.master;
	if( owner )
		if( owner.isa(POLCLASS_NPC) )
			return 1;
		endif
		return 0;
	endif

	if( is_bystander == -1 )
		is_bystander := IsBystanderNpc( mobile );
	endif
	if( is_bystander )
		return 0;
	endif

	return 1;

endfunction

// 2026-10-25: the player who owns an NPC caster, or 0 for a wild monster or a monster's minion
function NpcCasterPlayerMaster( caster )

	var owner := caster.master;
	if( !owner || owner.isa(POLCLASS_NPC) )
		return 0;
	endif

	return owner;

endfunction

// 2026-12-12: who a Holy Bolt hurts and who it heals (holybook/holybolt.src and the NPC Mass Holy Bolt in
// npccastspells.inc). 1 = holy damage, 0 = heal.
//   player caster: players are healed; evil and neutral creatures are hurt, good ones healed (ZH2.5 6866c55;
//                  it used to hurt undead only and heal every other monster)
//   NPC caster:    players are hurt. An NPC is hurt when the bolt crosses sides: a monster's bolt on a pet,
//                  summon or hireling, or a pet's bolt on an evil or neutral creature nobody owns. Its own
//                  side is healed. It used to heal every NPC, the pets fighting the caster included.
function HolyBoltDamages( caster, cast_on )

	if( !cast_on.isa(POLCLASS_NPC) )
		return caster.isa(POLCLASS_NPC);
	endif

	var hb_owner := NpcCasterPlayerMaster( cast_on );	// the player who owns the target, or 0
	if( caster.isa(POLCLASS_NPC) )
		if( !NpcCasterPlayerMaster( caster ) )
			// a monster's bolt
			if( hb_owner )
				return 1;
			endif
			return 0;
		endif
		// a pet's bolt: players' pets are healed
		if( hb_owner )
			return 0;
		endif
	endif

	// a player's bolt, or a pet's on a creature nobody owns: by the creature's alignment
	var hb_elem := NpcDescElem( cast_on.npctemplate );
	if( !hb_elem )
		return 0;
	endif
	var hb_alignment := Lower( CStr( hb_elem.alignment ) );
	if( hb_alignment == "evil" )
		return 1;
	elseif( hb_alignment == "neutral" )
		return 1;
	endif
	return 0;

endfunction

// A pet's area spell treats players the way its master's own would (party, faction, no-pk areas,
// clan war), so a pet can't hit what its master couldn't.
function NpcPetCanHitPlayer( master, victim )

	if( master.party && victim.party == master.party )
		return 0;
	elseif( master.cmdlevel )
		return 1;
	endif

	var same_faction := GetObjProperty( master, "IsRPer" ) == GetObjProperty( victim, "IsRPer" );
	var same_CWcolor := 0;
	if( GetObjProperty( master, "cwarring" ) && GetGlobalProperty("cwtype") != "k" )
		same_CWcolor := GetObjProperty( victim, "cwcolor" ) == GetObjProperty( master, "cwcolor" );
	endif

	if( PvpOffAt( master ) || PvpOffAt( victim ) || !same_faction || same_CWcolor )
		return 0;
	endif

	return 1;

endfunction

function NpcSmartAoE( caster, victims )

	var master := NpcCasterPlayerMaster( caster );	// 2026-10-25: a monster's minion casts like a monster
	var kept := array;
	foreach victim in victims
		// The caster and bystanders are never hit; safe areas stay safe (same as the player path in SmartAoE)
		if( victim.serial == caster.serial )
			continue;
		endif
		var bystander := IsBystanderNpc( victim );	// 2026-10-25: looked up once per victim
		if( bystander )
			continue;
		endif

		// 2026-12-21 (review): the area lookup comes last, only for those the rules below would hit
		var can_hit := 0;
		if( !master )
			// A monster hits players and pets, never other monsters or its own side's minions
			if( !IsMonsterSide( victim, bystander ) )
				can_hit := 1;
			endif
		elseif( victim.isa(POLCLASS_NPC) )
			// A pet hits monsters and other players' pets, not its master's or his party's pets
			if( !victim.master )
				can_hit := 1;
			elseif( victim.master != master && !(master.party && victim.master.party == master.party) )
				can_hit := 1;
			endif
		elseif( victim.serial != master.serial && NpcPetCanHitPlayer( master, victim ) )
			can_hit := 1;
		endif
		if( can_hit )
			if( !IsInSafeArea( victim ) )
				kept.append( victim );
			endif
		endif
	endforeach

	return kept;

endfunction

function NpcSmartBoost( caster, affected )

	var master := NpcCasterPlayerMaster( caster );	// 2026-10-25: a monster's minion boosts like a monster
	var kept := array;
	foreach mobile in affected
		if( !master )
			// A monster boosts itself and other monsters
			if( mobile.serial == caster.serial || IsMonsterSide( mobile ) )
				kept.append( mobile );
			endif
		elseif( mobile.isa(POLCLASS_NPC) )
			// A pet boosts itself and other pets (2026-10-25: players' pets, not a monster's minions)
			if( mobile.serial == caster.serial || ( mobile.master && !IsMonsterSide( mobile ) ) )
				kept.append( mobile );
			endif
		elseif( mobile.serial == master.serial || master.cmdlevel || ( master.party && mobile.party == master.party ) )
			kept.append( mobile );
		elseif( GetObjProperty( mobile, "IsRPer" ) == GetObjProperty( master, "IsRPer" ) )
			// Same rule as SmartBoost: not across factions or opposing clan war colors
			if( !GetObjProperty( master, "cwarring" ) || GetGlobalProperty("cwtype") == "k" || GetObjProperty( mobile, "cwcolor" ) == GetObjProperty( master, "cwcolor" ) )
				kept.append( mobile );
			endif
		endif
	endforeach

	return kept;

endfunction

function SmartAoEPartyAgnostic( caster, victims)

	var caster_RPer := GetObjProperty(caster, "IsRPer");
	var caster_noPK := PvpOffAt( caster );	// 2026-12-22: safe areas too
	var caster_CW := GetObjProperty(caster, "cwarring");
	var caster_CWcolor := GetObjProperty(caster,"cwcolor");
	var to_remove := {};
	var i;
	if(DEBUG_MODE)
		SendSysMessage( caster, "caster_noPK "+caster_noPK, color :=53);
		SendSysMessage( caster, "caster_CW "+caster_CW, color :=53);
		SendSysMessage( caster, "caster_CWcolor "+caster_CWcolor, color :=53);
	endif
	for(i:=1; i<=victims.Size(); i:=i+1)
		var victim_RPer := GetObjProperty(victims[i], "IsRPer" );
		var victim_noPK := PvpOffAt( victims[i] );
		var victim_CWcolor := GetObjProperty(victims[i],"cwcolor");
		var same_faction := caster_RPer == victim_RPer;
		var same_CWcolor := 0;
		if (caster_CW)
			if (GetGlobalProperty("cwtype") != "k")
				same_CWcolor := victim_CWcolor == caster_CWcolor;
			endif
		endif
		if(DEBUG_MODE)
			SendSysMessage( caster, victims[i].name, color :=63);
			SendSysMessage( caster, "victim_noPK "+victim_noPK, color :=53);
			SendSysMessage( caster, "same_faction "+same_faction, color :=53);
			SendSysMessage( caster, "same_CWcolor "+same_CWcolor, color :=53);
		endif
		// if ((victims[i].isa(POLCLASS_NPC)) && (victims[i].master == caster))
		// 	to_remove.append(i);
		// elseif ((victims[i].isa(POLCLASS_NPC)) && victims[i].master && caster.party && (victims[i].master.party == caster.party))
		// 	to_remove.append(i);
		// elseif ((!victims[i].isa(POLCLASS_NPC)) && caster.party && (victims[i].party == caster.party))
		// 	to_remove.append(i);
		if (!caster.isa(POLCLASS_NPC) && !caster.cmdlevel && !victims[i].isa(POLCLASS_NPC))
			if((caster_noPK) || (victim_noPK) || (!same_faction) || (same_CWcolor) || PvP_KeepsOut(caster, victims[i]))	// 2026-12-24: the Grand Arena
				if (DEBUG_MODE)
					SendSysMessage( caster, "erased", color :=34);
				endif
				to_remove.append(i);
			endif
		endif
	endfor

	// Erase in reverse order so indices stay valid
	for(i:=to_remove.Size(); i>=1; i:=i-1)
		if(DEBUG_MODE)
			SendSysMessage( caster, "SmartAoE removing: " + victims[to_remove[i]].name, color :=34);
		endif
		victims.erase(to_remove[i]);
	endfor

	return victims;

endfunction

function MS_GetSpellsCfgFile()
	// var cfg := ReadConfigFile(":magery:spells");
	var cfg := ReadConfigFile(":*:spells");

	if ( cfg.errortext )
		MS_ReportText("Error::MS_GetSpellsCfgFile() - Unable to open [:*:spells.cfg] ->"+cfg.errortext, MS_REPORT_SYSLOG);
	endif

	return cfg;
endfunction

/*
 * MS_GetSpellsCfgElem(elem_name, cfg_file)
 *
 * Purpose
 * Retrieves an elem from a config file.
 *
 * Parameters
 * elem_name:	A string matching the elem name to be retrieved.
 * cfg_file:	Optional parameter - reference to a config already read in by MS_GetSpellsCfgFile()
 *
 * Return value
 * A config file elem reference.
 *
 */
function MS_GetSpellsCfgElem(elem_name, byref cfg_file:=0)
	if ( !cfg_file )
		cfg_file := MS_GetSpellsCfgFile();
	endif

	var elem := cfg_file[elem_name];

	if ( elem.errortext )
		MS_ReportText("Error::MS_GetSpellsCfgElem() - Unable to find elem ["+elem_name+"] ->"+elem.errortext, MS_REPORT_SYSLOG);
	endif

	return elem;
endfunction

// 2026-12-14: scrolls are used up only once the spell has reached TryToCast, which takes the casting
// options off the caster. A spell that refuses before that (Paladin forbidden spell, Recall in a
// no-recall area, a class or circle refusal) ends with the options still set: the scroll is kept.
// Returns 1 when TryToCast took the options, 0 when the spell script ended without reaching it.
function ScrollSpellReachedCast( who, spell_process )

	// 2026-12-22: a script that has ended has no pid any more, which logged an error for every refused scroll: read it first.
	var spell_pid := spell_process.pid;

	while( GetObjProperty( who, CASTINGOPT_PROP_NAME ) )
		if( !GetProcess( spell_pid ) )
			return 0;
		endif
		SleepMS( 50 );
	endwhile

	return 1;

endfunction

// 2026-12-14: how long the night-sight spells (Owl Sight, Light of Day, Song of Light) guard against
// blinding (#PermNightSight): up to 60 minutes, scaled by skill / 150 and class bonus / 2.5 (so skill 150 at
// class level 6 is the full hour, skill 150 with no class 24 minutes). Never longer than the night sight
// itself and never shorter than the old guard (skill seconds).
function NightSightGuardSeconds( ns_skill, ns_bonus, ns_duration )

	var ns_secs := CInt( 3600.0 * ( CDbl( ns_skill ) / 150.0 ) * ( CDbl( ns_bonus ) / 2.5 ) );
	if( ns_secs > 3600 )
		ns_secs := 3600;
	endif
	if( ns_secs > CInt( ns_duration ) )
		ns_secs := CInt( ns_duration );
	endif
	if( ns_secs < CInt( ns_skill ) )
		ns_secs := CInt( ns_skill );
	endif
	return ns_secs;

endfunction

// 2026-12-14 (review): 1 while who is guarded against blinding: a permanent PermNightSight, or the end time the
// night-sight spells store in #PermNightSight still ahead. A guard that has run out is erased here, so a killed
// spell script (a reload) can no longer leave it on for good.
function NightSightGuarded( ns_who )

	if( GetObjProperty( ns_who, "PermNightSight" ) )
		return 1;
	endif
	var ns_until := CInt( GetObjProperty( ns_who, "#PermNightSight" ) );
	if( !ns_until )
		return 0;
	endif
	if( ns_until > ReadGameClock() )
		return 1;
	endif
	EraseObjProperty( ns_who, "#PermNightSight" );
	return 0;

endfunction

// 2026-12-14 (review): darkness took who's night sight away, so its blinding guard goes with it.
function NightSightGuardEnd( ns_who )

	EraseObjProperty( ns_who, "#PermNightSight" );

endfunction
