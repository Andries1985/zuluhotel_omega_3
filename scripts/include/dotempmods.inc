use uo;
use os;
use util;
use basic;
use polsys;

include "include/dismount";
include "include/client";
include "include/spelldata";
include "include/classes";
include "include/random";
include "include/constants/locations";
include ":adminpanel:include/adminpanel";
include ":attributes:regen";
include "include/spellprots";	// 2026-10-25: spell protection levels (ZH2.5 1.1.5 port)
include "include/buffs";	// 2026-10-25: BuffOn / BuffOff / SendBuffPacket moved to buffs.inc (ZH2.5 1.1.5 port)
include "include/paragonread";	// 2026-12-11: ParagonPoisonBonus (a paragon's poison is one level stronger)


function AddToPersistedMods( byref allmods , byref mmod )

	set_critical(1);
	var i;
	for( i := 1 ; i <= len(allmods) ; i := i + 1 )
		if ( allmods[i][1] == mmod[1] )
			return 0;
		endif
	endfor

	allmods.append( mmod );
	set_critical(0);
	
	return i;

endfunction


function AddToPoisonMod( byref currentmod , byref mmod )

	set_critical(1);
	if( mmod[1] > currentmod[1] )
		currentmod[1] := mmod[1];
	endif
	
	if( mmod[2] > currentmod[2] )
		currentmod[2] := mmod[2];
	endif
	set_critical(0);

endfunction


function AddToStatMods( byref allmods , byref mmod )

	set_critical(1);
	var i;
	for( i := 1 ; i <= len(allmods) ; i := i + 1 )
		if ( TempModConflicts( allmods[i][1] , mmod[1] ) )
			return 0;
		endif
	endfor

	allmods.append( mmod );
	set_critical(0);
	
	return i;

endfunction


function TempModTouchesStrength( modname )

	return ( modname == "str" || modname == "cstr" );

endfunction


function TempModTouchesDexterity( modname )

	return ( modname == "dex" || modname == "cdex" );

endfunction


function TempModTouchesIntelligence( modname )

	return ( modname == "int" || modname == "cint" );

endfunction


function TempModIsSingleStat( modname )

	return (
		TempModTouchesStrength(modname) ||
		TempModTouchesDexterity(modname) ||
		TempModTouchesIntelligence(modname)
	);

endfunction


function TempModIsBlessPoly( modname )

	return (
		modname == "all" || modname == "call" ||
		modname == "ebless" || modname == "cebless" ||
		modname == "poly" || modname == "cpoly"
	);

endfunction


function TempModIsPoly( modname )

	return ( modname == "poly" || modname == "cpoly" );

endfunction


function TempModTouchesArmor( modname )

	return ( modname == "ar" || modname == "car" );

endfunction


function TempModTouchesParalyze( modname )

	return ( modname == "p" );

endfunction


function TempModConflicts( existing_mod , incoming_mod )

	if( existing_mod == incoming_mod )
		return 1;
	endif

	// Same-attribute stat mods conflict with each other, but different stat mods can coexist.
	if( (TempModTouchesStrength(existing_mod) && TempModTouchesStrength(incoming_mod)) ||
		(TempModTouchesDexterity(existing_mod) && TempModTouchesDexterity(incoming_mod)) ||
		(TempModTouchesIntelligence(existing_mod) && TempModTouchesIntelligence(incoming_mod)) )
		return 1;
	endif

	// One of: bless/all/poly family at a time.
	if( TempModIsBlessPoly(existing_mod) && TempModIsBlessPoly(incoming_mod) )
		return 1;
	endif

	// One AR instance at a time for direct AR buffs.
	if( TempModTouchesArmor(existing_mod) && TempModTouchesArmor(incoming_mod) )
		return 1;
	endif

	// Poly contributes AR as well, so do not allow AR buffs with active poly.
	if( (TempModIsPoly(existing_mod) && TempModTouchesArmor(incoming_mod)) ||
		(TempModTouchesArmor(existing_mod) && TempModIsPoly(incoming_mod)) )
		return 1;
	endif

	if( TempModTouchesParalyze(existing_mod) && TempModTouchesParalyze(incoming_mod) )
		return 1;
	endif

	return 0;

endfunction


// 2026-09-26: COMMENTED OUT (audit after the vitals/regen port). No callers left, and it returned
// 100 -- the pre-port regen scale; the default is now CORE_SETTINGS_DEFAULT_REGEN_RATE (1200).
// It was the source of the old "poison clear leaves 1/12 regen" bug. Delete once verified in game.
//function BaseRegenRate( who )
//
//	var baseregen := GetObjProperty(who,"baseregen");
//
//	if (!baseregen)
//		return 100;
//	endif
//
//	return baseregen;
//
//endfunction


function CanMod( who , stat , persistedprop := 0 )

	var modarray := "#mods";
	if( persistedprop )
		modarray := "mods";
	endif

	var currentmods := GetObjProperty( who , modarray );
	if (!currentmods)
		return 1;
	endif
	
	foreach mmod in currentmods
		if ( mmod[1] == stat )
			return 0;
		endif
	endforeach
		
	return 1;

endfunction


// 2026-10-03: CanMod only matches the SAME mod name, but AddToStatMods also refuses a mod that
// CONFLICTS with a running one (TempModConflicts: poly vs an armor buff, for instance). A form
// spell that changed the body and then had its "poly" mod refused left the body changed with no
// timer to revert it. Check this BEFORE touching the graphic.
function CanModNoConflict( who , stat )

	var currentmods := GetObjProperty( who , "#mods" );
	if( !currentmods )
		return 1;
	endif

	foreach mmod in currentmods
		if( TempModConflicts( mmod[1] , stat ) )
			return 0;
		endif
	endforeach

	return 1;

endfunction


function CurePoison( who , sound := 0 , msg := 0)

	Set_Critical( 1 );
	
	var currentmod := GetObjProperty( who , "poison" );
	if( !currentmod && !who.poisoned)
		Set_Critical( 0 );
		return;
	endif

	EraseObjProperty(who, "poison_level");
	EraseObjProperty( who , "poison" );
	ClearVitalRegenRateMod(who, VITALID_LIFE, "poison");
	who.SetPoisoned( 0 );
	BuffOff( who , "poison" );	// 2026-10-25: poison icon off (ZH2.5 1.1.5 port)
	IncRevision(who);
	Set_Critical( 0 );
	
	if( sound )
		PlaySoundEffectPrivate( who , sound , who );
	endif
	
	if( msg )
		PrintTextAbovePrivate( who , msg , who );
	endif

endfunction


//for name, graphic and color changes!
function DoPersistedMod( who , prop , newvalue , oldvalue , duration )

	var parms := {};
	parms[1] := who;
	parms[2] := prop;
	parms[3] := newvalue;
	parms[4] := oldvalue;
	parms[5] := duration;
	
	Start_Script( ":summoning:processpersistedmod" , parms );
	Sleepms(250);

endfunction


//for nonpersistedmods
function DoTempMod( who , stat , amt , duration , liche := 0)

	var parms := {};
	parms[1] := who;
	parms[2] := stat;
	parms[3] := CInt(amt);
	parms[4] := duration;
	if(liche)
		parms[5] := liche;
	endif
	
	Start_Script( ":summoning:processtempmod" , parms );
	Sleepms(250);

endfunction


function GetModAmount( who ) 

	var magery := GetEffectiveSkill( who , SKILLID_MAGERY );
	var amount := 5 + Cint(magery/7);
	if (GetObjProperty( who, CLASSEID_MAGE ))
		amount := ModifyWithMagicEfficiency( who, amount );
	endif
	if( !amount )
		amount := 1;
	endif

	return Cint(amount);

endfunction


function GetModDuration( who )

	var magery := GetEffectiveSkill( who , SKILLID_MAGERY );
	var duration := (magery * 20) + 5;
	//duration := ModifyWithMagicEfficiency( who , duration );
	if( !duration )
		duration := 1;
	endif
	//duration := (duration * 2);
	return Cint(duration);

endfunction


// 2026-12-12: the size of a stat curse that rides on an elemental spell (Shifting Earth's Dexterity curse).
// The target's protection against that element takes its share off (40% protection = 60% of the curse,
// 100% or more = none) and a cursed item doubles it. The spells used to work out a protection-reduced
// Magery and never use it (GetModAmount once took that Magery; it reads the caster's skill now), so an
// earth-immune target still took the full curse. 0 = no curse.
function ElementalCurseAmount( caster , cast_on , circle , element , cursed_item := 0 )

	var ec_amount := GetModAmount( caster );
	if( cursed_item )
		ec_amount := ec_amount * 2;
	endif

	var ec_prot := CInt( GetResultingElementalProt( cast_on , element ) );
	if( ec_prot >= 100 )
		return 0;
	elseif( ec_prot > 0 )
		ec_amount := CInt( ec_amount * ( 100 - ec_prot ) / 100 );
	endif
	if( ec_amount < 1 )
		return 0;
	endif

	return Resisted( caster , cast_on , circle , ec_amount );

endfunction


function GetPoisonRegenMod( plvl )

	case (plvl)
		0: return 100;
		1: return -500;
		2: return -750;
		3: return -2500;
		4: return -5000;
		5: return -5500;
		6: return -6000;
	endcase

/*	
		0: return 0;
		1: return -500;
		2: return -1000;
		3: return -2000;
		4: return -4000;
		5: return -8000;
		6: return -16000;
*/

endfunction


function PoisonLevel( who )

	var currentmod := GetObjProperty( who , "poison" );
	if( !currentmod )
		currentmod := {};
	endif
	
	if( !len(currentmod) )
		return 0;
	else
		return Cint( currentmod[1] );
	endif

endfunction


function PoisonProtected( cast_on , plvl, thiefPoison := 0 )

	if(thiefPoison)
		return 0;
	endif

	//var prot := "PoisonImmunity";
	var protserial := GetObjProperty( cast_on , "PoisonImmunity" );
	var protlvl := GetPoisonImmunityLevel( cast_on );	// 2026-10-25: higher of gear and Sanctuary/Antidote level, curses win (ZH2.5 1.1.5 port)
	
	var cmi := 0 - protlvl;
	var item;
	var charges;
	var cursed;
	
	if( protserial )
		foreach thing in ListEquippedItems( cast_on )
			if ( thing.serial == protserial )
				item := thing;
				charges := GetObjProperty( item , "PoisonImmunity" );
				cursed := GetObjProperty( item , "Cursed" );
				if (!charges)
					EraseObjProperty( cast_on , "PoisonImmunity" );
					EraseObjProperty( item, "PoisonImmunity" );
					PrintTextAbovePrivate(item , item.desc + " is out of charges!", cast_on );
					CheckForAnotherProtItem( cast_on , item , "PoisonImmunity" );
					IncRevision(item);
				endif
				break;
			endif
		endforeach
	endif

	if( charges >= plvl ) 
		charges := charges - plvl;
		setobjproperty( item , "PoisonImmunity" , charges );
		IncRevision(item);
		if( !cursed )
			PrintTextAbovePrivate( cast_on , "Your " + item.desc + " protected you from the poison!" , cast_on );
			return IMMUNED;
		else
			return CURSED;
		endif
		
	elseif( cmi >= plvl )
		return CURSED;
		
	elseif( protlvl >= plvl )
		PrintTextAbovePrivate( cast_on , "Your poison immunity protected you from the poison!" , cast_on );
		return IMMUNED;
	endif
		
	return 0;

	
endfunction


function RandomHairColor()

	return Random(46)+1102;

endfunction


// 2026-10-29: new credit param (ZH2.5 1.1.5 port). caster picks the damage table, duration and protection
// rules in processpoisonmod; credit is only who gets the kill (pass it alone when the poisoner must not
// change the damage, e.g. a dropped poison weapon). Defaults to the caster.
function SetPoison( who , plvl , msg := 0, caster := 0, shuriken := 0, credit := 0)
	
	if( plvl < 1 ) 
		plvl := 1;
	endif

	// 2026-12-11 (paragons): poison from a paragon is stronger by the layer's PoisonBonus. The poisoner is the
	// caster, or the credit when only that is passed (weapon poison). The two poison AIs pass neither and add it themselves.
	var poison_source := caster;
	if( !poison_source )
		poison_source := credit;
	endif
	if( poison_source )
		plvl := plvl + ParagonPoisonBonus( poison_source );
	endif

	// 2026-10-29: PoisonedBy is now written by processpoisonmod's SetPoisonCredit, only when the poisoning lands (ZH2.5 1.1.5 port)
	// 2026-12-21 (review): the poison history too (RecordCharacterPoisoning); from here it also listed blocked poisonings
	if( !credit )
		credit := caster;
	endif

	var parms := {};
	parms[1] := who;
	parms[2] := plvl;
	parms[3] := Cstr( msg );
	parms[4] := caster;
	parms[5] := shuriken;
	parms[6] := credit;
	
	Start_script( ":summoning:processpoisonmod" , parms );
	Sleepms(250);

endfunction


// 2026-12-29: the armor a form gives. Half its stat bonus, unless its entry carries an amount of its own in the
// Liche slot (Shapeshift). processtempmod.src puts it on and UndoTheMod takes it off, both through here.
function Form_Armor( amt , extra )

	if( TypeOf( extra ) == "Struct" )
		return CInt( extra.armor );
	endif
	return CInt( amt / 2 );

endfunction


function UndoTheMod( who , prop , amt , liche := 0 )

	var 	msg,
		sound;
		
	var 	oldvalue := amt;

	case (prop)
		"cstr":
		"str" :		SetStrengthMod(who, GetStrengthMod(who) - amt); 
					if(amt > 0)
						BuffOff(who, "strength");
					else
						BuffOff(who, "weaken");
					endif
		"cdex":
		"dex" :		SetDexterityMod(who, GetDexterityMod(who)-amt);
					if(amt > 0)
						BuffOff(who, "agility");
					else
						BuffOff(who, "clumsy");
					endif
		
		"cint":
		"int" :		SetIntelligenceMod(who, GetIntelligenceMod(who)-amt);
					if(amt > 0)
						BuffOff(who, "cunning");
					else
						BuffOff(who, "feeblemind");
					endif
		
		"car":
		"ar"  :		who.ar_mod := who.ar_mod - amt;
					msg := "Armor is now " + who.ar;
					sound := 0x01E3;
					BuffOff(who, "protection");
				
		"p"   :		who.SetParalyzed( 0 );
					BuffOff(who, "paralyze");
		"call":
		"all" :		SetStrengthMod(who, GetStrengthMod(who) - amt);
					SetDexterityMod(who, GetDexterityMod(who) - amt);
					SetIntelligenceMod(who, GetIntelligenceMod(who) - amt);
					if(amt > 0)
						BuffOff(who, "bless");
					else
						BuffOff(who, "curse");
					endif
		"cebless":
		"ebless": 
					SetStrengthMod(who, GetStrengthMod(who) - amt);
					SetDexterityMod(who, GetDexterityMod(who) - amt);
					SetIntelligenceMod(who, GetIntelligenceMod(who) - amt);
					if(amt > 0)
						BuffOff(who, "bless");
					else
						BuffOff(who, "curse");
					endif
		"cpoly":
		"poly":
					// 2026-12-12: Liche passes { Int bonus, Dex penalty }. An older entry passed the Int bonus alone
					// and its Dex penalty was the Strength amount.
					if( TypeOf( liche ) == "Struct" || ( !liche && !GetObjProperty( who, "IsLiche" ) ) )
						who.ar_mod := who.ar_mod - Form_Armor( amt , liche );
						msg := "Armor is now " + who.ar;
						SetStrengthMod(who, GetStrengthMod(who) - amt);
						SetDexterityMod(who, GetDexterityMod(who)-amt);
						SetIntelligenceMod(who, GetIntelligenceMod(who)-amt);
					else
						var liche_int := CInt(liche);
						var liche_dex := amt;
						if( TypeOf(liche) == "Array" )
							liche_int := CInt(liche[1]);
							liche_dex := CInt(liche[2]);
						endif
						SetStrengthMod(who, GetStrengthMod(who) - amt);
						SetDexterityMod(who, GetDexterityMod(who) - liche_dex);
						SetIntelligenceMod(who, GetIntelligenceMod(who) - liche_int);
					endif
					SendSysMessage( who , "You resume to your true form." );
					Form_RestoreBody( who );	// 2026-12-12: body, colour, Liche flags and the form marker
					sound := 0x01E3;
					BuffOff(who, "polymorph");
				
        "name": 	who.name := oldvalue;
					msg := "Your name is now " + who.name;
					sound := 0x01E3;
				
		"graphic" : 	who.graphic := oldvalue;
		
		"color"   :
					// 2026-12-17: a player goes back to their own skin. oldvalue could be a form's colour, when the
					// tint began inside one. A form that is still running keeps its colour; it ends by itself.
					if( who.isA(POLCLASS_NPC) )
						who.color := oldvalue;
					elseif( !who.dead && !Form_IsActive( who ) )
						who.color := who.truecolor;
					endif
		
		"spiritspeak":	if (!amt)
							RevokePrivilege( who, "hearghosts" );
						endif
				
        "title_prefix": who.title_prefix := oldvalue;
        	
        "title_suffix": who.title_suffix := oldvalue;
        	
		"gender":	who.gender := oldvalue;
		
		"hair":
					DestroyItem( GetEquipmentByLayer( who , LAYER_HAIR ));
					if (oldvalue)
						var newhair := CreateItemAtLocation(DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, oldvalue, 1, DEFAULT_LOCATION_ITEM_CREATION_R);
						newhair.color := GetObjProperty(who,"haircolor");
						EquipItem(who,newhair);
					endif
		"beard":
					DestroyItem(GetEquipmentByLayer(who,LAYER_BEARD));
					if (oldvalue)
						var newhair := CreateItemAtLocation(DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, oldvalue, 1, DEFAULT_LOCATION_ITEM_CREATION_R);
						newhair.color := GetObjProperty(who,"haircolor");
						EquipItem(who,newhair);
					endif
		"poison":
					ClearVitalRegenRateMod(who, VITALID_LIFE, "poison");
					who.SetPoisoned( 0 );
	endcase

	if( sound )
		PlaySoundEffectPrivate(who, sound, who);
	endif
	
	if( msg )
		PrintTextAbovePrivate(who,msg,who);
	endif
	IncRevision(who);
endfunction


function WipeMods( who )

	Set_Critical( 1 );

	var had_mods := 0;

	// 2026-12-12: end a form first (its "#mods" entry, or just the body when the entry is gone)
	if( Form_IsActive( who ) )
		EndForm( who );
		had_mods := 1;
	endif
	var modarray := GetObjProperty( who , "#mods" );
	if( !modarray )
		modarray := {};
	else
		had_mods := 1;
	endif
	
	foreach mmod in modarray
		if(mmod[4])
			UndoTheMod( who , mmod[1] , mmod[2] , mmod[4] );
		else
			UndoTheMod( who , mmod[1] , mmod[2] );
		endif
	endforeach
	EraseObjProperty( who , "#mods" );
	
	
	var persitedmodarray := GetObjProperty( who , "mods" );
	var newmods := {};
	if( !persitedmodarray )
		persitedmodarray := {};
	else
		had_mods := 1;
	endif
	
	foreach mmod in persitedmodarray
		if( mmod[1] != "poison" )
			UndoTheMod( who , mmod[1] , mmod[2] );
		else
			newmods.append( mmod );
		endif
	endforeach
	
	if( len(newmods) )
		SetObjProperty( who , "mods" , newmods );
	else
		EraseObjProperty( who , "mods" );
	endif

	// 2026-10-25: timed buffs that don't go through the mods arrays (ZH2.5 1.1.5 port). Their casting
	// scripts are still asleep; they check ownership (pid) on waking and find nothing to undo.
	if( GetObjProperty( who , SPELLPROT_POISON ) )
		EraseObjProperty( who , SPELLPROT_POISON );
		BuffOff( who , "poisonimmunity" );
		had_mods := 1;
	endif

	if( GetObjProperty( who , SPELLPROT_DRAGONSKIN ) )
		EraseObjProperty( who , SPELLPROT_DRAGONSKIN );
		BuffOff( who , "dragonskin" );
		had_mods := 1;
	endif

	if( GetObjProperty( who , "ReactiveArmor" ) )
		EraseObjProperty( who , "ReactiveArmor" );
		EraseObjProperty( who , "#ReactiveArmorPid" );
		BuffOff( who , "reactivearmor" );
		had_mods := 1;
	endif

	// Incognito safety net (the spell is disabled): put the real name back
	var realname := GetObjProperty( who , "realname" );
	if( realname )
		SetName( who , realname );
		EraseObjProperty( who , "realname" );
		BuffOff( who , "incognito" );
		had_mods := 1;
	endif
	
	Set_Critical(0);
	
	return had_mods;

endfunction


// ---------------------------------------------------------------------------------------------------------
// 2026-12-12: forms (Polymorph, Shapeshift, Liche, Wraithform). polymorphing.src saves "ActiveForm"
// (kind, start, ends, colour) as a plain, durable property, so a form can always be found and ended:
// at logoff, death and login, when the 5-second watchdog (checkboost) finds no stat entry behind it or its
// time long gone, and from WipeMods (dispel, help, Song of Dismissal). Staff are covered too.
// ---------------------------------------------------------------------------------------------------------

function Form_IsActive( who )

	if( GetObjProperty( who , "ActiveForm" ) )
		return 1;
	elseif( GetObjProperty( who , "IsLiche" ) )
		return 1;
	endif
	return 0;

endfunction


// A player on a mount keeps the mount's body, so a form is refused while riding (and mounting while in a form
// is refused by tamed.src and the Omega Mount whistle).
function Form_BlockedByMount( who )

	if( who.isA(POLCLASS_NPC) )
		return 0;
	endif
	if( GetEquipmentByLayer( who , 25 ) )
		return 1;
	endif
	return 0;

endfunction


function Form_Start( who , kind , duration )

	var form := struct;
	form.+kind	:= kind;
	form.+start	:= ReadGameClock();
	form.+ends	:= ReadGameClock() + CInt(duration);
	form.+color	:= who.color;
	SetObjProperty( who , "ActiveForm" , form );

endfunction


// Body, colour and the Liche flags back; the form marker gone. Stats are UndoTheMod's job.
function Form_RestoreBody( who )

	var old_color := GetObjProperty( who , "old_colah" );
	var form := GetObjProperty( who , "ActiveForm" );
	if( form )
		if( form.color != error )
			old_color := form.color;
		endif
	endif
	if( old_color == error )
		old_color := who.truecolor;
	endif
	// 2026-12-17: the colour saved at the start can be a potion's tint that has worn off since: then it is the
	// player's own skin again. A ghost has none (the engine gives it back at resurrection).
	if( !who.isA(POLCLASS_NPC) )
		if( who.dead )
			old_color := 0;
		elseif( CanMod( who , "color" , 1 ) )
			old_color := who.truecolor;
		endif
	endif

	if( who.dead )
		who.graphic := who.trueobjtype + 2;
	else
		who.graphic := who.trueobjtype;
	endif
	who.color := CInt( old_color );

	if( GetObjProperty( who , "IsLiche" ) )
		EraseObjProperty( who , "IsLiche" );
		// an undead NPC is undead by template; only a player's Type came from the form
		if( !who.isA(POLCLASS_NPC) )
			if( GetObjProperty( who , "Type" ) == "Undead" )
				EraseObjProperty( who , "Type" );
			endif
		endif
	endif
	EraseObjProperty( who , "ActiveForm" );
	EraseObjProperty( who , "old_colah" );

endfunction


function Form_HasPolyMod( who )

	var allmods := GetObjProperty( who , "#mods" );
	if( !allmods )
		return 0;
	endif
	foreach mmod in allmods
		if( mmod[1] == "poly" || mmod[1] == "cpoly" )
			return 1;
		endif
	endforeach
	return 0;

endfunction


// Ends the form now: undoes its "#mods" entry (UndoTheMod restores stats, body, colour and flags) or, when the
// entry is gone (a restart, a refused mod), restores the body. Returns 1 when there was a form to end.
function EndForm( who )

	var ended := 0;
	var allmods := GetObjProperty( who , "#mods" );
	if( allmods )
		var newmods := {};
		foreach mmod in allmods
			if( mmod[1] == "poly" || mmod[1] == "cpoly" )
				UndoTheMod( who , mmod[1] , mmod[2] , mmod[4] );
				ended := 1;
			else
				newmods.append( mmod );
			endif
		endforeach
		if( len(newmods) )
			SetObjProperty( who , "#mods" , newmods );
		else
			EraseObjProperty( who , "#mods" );
		endif
	endif

	if( !ended )
		if( Form_IsActive( who ) )
			Form_RestoreBody( who );
			BuffOff( who , "polymorph" );
			ended := 1;
		endif
	endif

	return ended;

endfunction


// The watchdog's check (checkboost.src, every 5 seconds per online character). Gives a new form 5 seconds
// for its stat entry to appear, then ends it when the entry is missing or its time is more than 10 seconds gone.
function Form_WatchdogCheck( who )

	var form := GetObjProperty( who , "ActiveForm" );
	if( form )
		if( ReadGameClock() < CInt(form.start) + 5 )
			return 0;
		endif
		if( !Form_HasPolyMod( who ) )
			return EndForm( who );
		elseif( ReadGameClock() > CInt(form.ends) + 10 )
			return EndForm( who );
		endif
	elseif( GetObjProperty( who , "IsLiche" ) )
		// a Liche flag saved by the old code, with no form behind it
		if( !Form_HasPolyMod( who ) )
			return EndForm( who );
		endif
	endif
	return 0;

endfunction


// 2026-12-12: Incognito (switched off in incognito.src). The real name is saved in "realname" and the end time in
// "IncognitoUntil", both durable, so logoff, login (before the name check), death, WipeMods and the watchdog can
// put the name back even after a restart.
function Incognito_Restore( who )

	var realname := GetObjProperty( who , "realname" );
	if( !realname )
		EraseObjProperty( who , "IncognitoUntil" );
		return 0;
	endif
	SetName( who , CStr(realname) );
	EraseObjProperty( who , "realname" );
	EraseObjProperty( who , "IncognitoUntil" );
	BuffOff( who , "incognito" );
	return 1;

endfunction


function Incognito_WatchdogCheck( who )

	if( !GetObjProperty( who , "realname" ) )
		return 0;
	endif
	var incog_ends := CInt( GetObjProperty( who , "IncognitoUntil" ) );
	if( !incog_ends || ReadGameClock() > incog_ends + 10 )
		return Incognito_Restore( who );
	endif
	return 0;

endfunction


// 2026-12-12: the spell poison level (Poison, Wyvern Strike, Plague): 1 plus one for every 56 points of Magery
// and Evaluating Intelligence added up, 6 at 140 and 140. A monster goes off its Magery alone, counted for both.
// A cursed item on the target doubles it; 6 is the highest level defined. No class bonus.
function SpellPoisonLevel( caster , cursed_item := 0 )

	var p_magery := GetEffectiveSkill( caster , SKILLID_MAGERY );
	var p_evalint := GetEffectiveSkill( caster , SKILLID_EVALINT );
	if( caster.isa(POLCLASS_NPC) )
		p_evalint := p_magery;
	endif
	var p_level := 1 + CInt( ( p_magery + p_evalint ) / 56 );
	if( cursed_item )
		p_level := p_level * 2;
	endif
	if( p_level > 6 )
		p_level := 6;
	endif
	return p_level;

endfunction


// The target's resistance can lower the level but never raise it, and a poison that lands is never below 1.
function SpellPoisonResisted( caster , cast_on , circle , p_level )

	var resisted_level := Resisted( caster , cast_on , circle , p_level );
	if( resisted_level < p_level )
		p_level := resisted_level;
	endif
	if( p_level < 1 )
		p_level := 1;
	endif
	return p_level;

endfunction
