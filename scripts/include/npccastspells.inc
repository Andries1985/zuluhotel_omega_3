use uo;
use os;
use npc;

include "include/client";
include "include/dotempmods";
include "include/spelldata";
include "include/random";
include "include/fields";
include "include/objtype";
include "include/attributes";
include "include/classes";

function SpecialSorcerersBane(caster, cast_on)
	var circle := GetCircle( SPELLID_SORCERERS_BANE );
	var element1 := FIRE;
	var element2 := WATER;
	var fromhit;

		PlayMovingEffect(caster, 
                                 cast_on, 
                                 FX_SPELL_SORCERERS_BANE, 
                                 SPEED_SPELL_SORCERERS_BANE, 
                                 LOOP_SPELL_SORCERERS_BANE, 
                                 explode := 0);
	
	
	PlaySoundEffect( cast_on , SFX_SPELL_SORCERERS_BANE );
	
	var immunity := IsProtected( caster , cast_on , circle );
	
	if( immunity == IMMUNED )
		return;
	endif

	if( immunity == CURSED )
		circle := circle * 2;
	endif
	
	var dmg := CalcSpellDamage( caster ,cast_on , circle );
	ApplyElementalDamage( caster , cast_on , circle , Cint( dmg / 2 ) , element1 );
	
	if( !caster or !cast_on )	// 2026-12-25: one of them died: no mana to steal
		return;
	endif
	var stolen := Resisted( caster , cast_on , circle , ModifyWithMagicEfficiency( caster , GetMana(cast_on) ) );
	stolen := Cint( stolen / ClasseBonus( cast_on , CLASSEID_MAGE ) );

	if(caster.isa(POLCLASS_NPC))
		stolen := stolen/2;
	endif

	var wProt := GetProtLevel(cast_on, element2);
	if(wProt)
		wProt := CDbl(wProt);
		wProt := wProt / 100;
		wProt := 1.00 - wProt;
		stolen := stolen*wProt;
		stolen := CInt(stolen);
		if(stolen < 0)
			stolen := 0;
		endif
	endif

	if( stolen > GetMana(cast_on) )
		stolen := GetMana(cast_on);
	endif
	SetMana(cast_on, (GetMana(cast_on)-stolen));

	var stolenMana := GetMana(caster) + stolen;
	if( stolenMana > GetMaxMana(caster) )
		stolenMana := GetMaxMana(caster);
	endif
	SetMana(caster, stolenMana);
		
	PlaySoundEffect( caster , SFX_SPELL_SUMMON_ELEMENTAL );
	var x := cast_on.x;
	var y := cast_on.y;
	var z := cast_on.z;

	if(!cast_on)
		return;
	endif

	PlayStationaryEffect( cint(x), cint(y), cint(z+110), 0x350b, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x), cint(y), cint(z+110), 0x34ed, 0, 0, 0, caster.realm );
	var i;
	
	var waterfall_array := {};
	var waterfall_base := {};

	for(i := 10; i >= 0; i := i - 1)
		PlayStationaryEffect( cint(x), cint(y), cint(z+i*10), 0x3517, 0, 0, 0, caster.realm );
		PlayStationaryEffect( cint(x), cint(y), cint(z+i*10), 0x34f9, 0, 0, 0, caster.realm );
		sleepms( 10 );
	endfor
	
	
	PlayStationaryEffect( cint(x), cint(y+1), cint(z), 0x17a1, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x+1), cint(y), cint(z), 0x179d, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x), cint(y-1), cint(z), 0x179f, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x-1), cint(y), cint(z), 0x17a3, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x+1), cint(y+1), cint(z), 0x17a7, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x-1), cint(y+1), cint(z), 0x17a8, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x+1), cint(y-1), cint(z), 0x17a5, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x-1), cint(y-1), cint(z), 0x17a6, 0, 0, 0, caster.realm );
	PlayStationaryEffect( cint(x), cint(y), cint(z), 0x1797, 0, 0, 0, caster.realm );

	PlaySoundEffect(caster, 0x11);
	
	ApplyElementalDamage( caster , cast_on , circle , Cint( dmg / 2 ) , element2 );
endfunction

function SpecialGustOfAir(caster, cast_on)
	var circle := GetCircle( SPELLID_GUST_OF_AIR );
	var element := AIR;
		PlayStationaryEffect( cast_on.x,
				      cast_on.y,
				      cast_on.z,
				      FX_SPELL_GUST_OF_AIR,
				      SPEED_SPELL_GUST_OF_AIR,
				      LOOP_SPELL_GUST_OF_AIR,
				      0,
				      cast_on.realm ); // 2026-12-14: realm added, was invisible
	
	PlaySoundEffect( cast_on , SFX_SPELL_GUST_OF_AIR1 );
	PlaySoundEffect( cast_on , SFX_SPELL_GUST_OF_AIR2 );
	
	var immunity := IsProtected( caster , cast_on , circle );
	if( immunity == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	var magery  	:= Cint(GetEffectiveSkill( caster , SKILLID_MAGERY ) / 10 );
	if( immunity == CURSED )
		circle := circle * 2;
		magery := magery * 2;
	endif
	
	var dmg := CalcSpellDamage( caster ,cast_on , circle );
	ApplyElementalDamage( caster , cast_on , circle , dmg , element );
endfunction

function SpecialWyvernStrike(caster, cast_on)
	var circle := GetCircle( SPELLID_WYVERN_STRIKE );
	var plane := NECRO;
		PlayMovingEffect(caster, 
                                 cast_on, 
                                 FX_SPELL_WYVERN_STRIKE, 
                                 SPEED_SPELL_WYVERN_STRIKE, 
                                 LOOP_SPELL_WYVERN_STRIKE, 
                                 explode := 0);
	
	
	PlaySoundEffect( cast_on , SFX_SPELL_WYVERN_STRIKE );

	var protected := IsProtected( caster , cast_on , circle );
	if( protected == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif
		
	if( protected == CURSED )
		circle := circle * 2;
	endif
	
	var dmg	:= CalcSpellDamage( caster , cast_on , circle );
	// 2026-12-12: the Poison spell's level (Magery + Eval Int, monsters on Magery alone, 6 at most, no Mage
	// bonus); resistance can only lower it. Was Magery / 40 + 1 with the Mage bonus, capped at 4 (Mage up to 10).
	var plvl	:= SpellPoisonLevel( caster , ( protected == CURSED ) );
	plvl := SpellPoisonResisted( caster , cast_on , circle , plvl );
		
	EraseObjProperty( caster , "#Casting" );
	ApplyPlanarDamage( caster , cast_on , circle , dmg , plane );
	var resultprot := GetResultingElementalProt( cast_on, 0x0010 );
	if( plvl && resultprot < 100 )
		SetPoison( cast_on , plvl , "You were poisonned by " + caster.name + "'s Wyvern's Strike spell!", caster );
	endif
endfunction

function SpecialKill(caster, cast_on)
	var circle := GetCircle( SPELLID_KILL );
	var plane := NECRO;
		var graph := PlayObjectCenteredEffect(cast_on, 
                                         FX_SPELL_KILL,
                                         SPEED_SPELL_KILL,
                                         LOOP_SPELL_KILL);
	
	
	PlaySoundEffect( cast_on , SFX_SPELL_KILL) ;

	var protected := IsProtected( caster , cast_on , circle );
	if( protected == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif
	

	var multiplier;
	if (!cast_on.npctemplate)
		multiplier := 1;
	else
		multiplier := 2;
	endif
	
	multiplier := ModifyWithMagicEfficiency( caster , multiplier );

	if( protected == CURSED )
		circle := circle * 2;
		multiplier := multiplier * 2;
	endif
	
	
	var alternative := CalcSpellDamage( caster , cast_on , circle );
	var protection  := GetResultingPlaneProtection( cast_on , plane );
	var casterskill := GetEffectiveSkill( caster , SKILLID_EVALINT );
	var magery	  := GetEffectiveSkill( caster , SKILLID_MAGERY );
	var victimlevel := GetHP(cast_on);
	var instantkill := Cint( magery * multiplier / 3 );
	
	// 2026-12-12: necro protection is a percent (40 keeps 60% of the threshold, 100 or more leaves no instant
	// kill, a weakness raises it). It was read as a level from 1 to 5: 4% cut the threshold to 1 HP.
	if( protection )
		instantkill := Cint( instantkill * ( 100 - protection ) / 100 );
		if( instantkill < 0 )
			instantkill := 0;
		endif
	endif
	
	if( victimlevel <= instantkill )
		ApplyTheDamage( cast_on , caster , GetHP(cast_on)+3 , DMGID_MAGIC + plane );
	
	elseif( victimlevel <= Cint( instantkill * 1.5 ) )
		var victimskill  := GetEffectiveSkill( cast_on , SKILLID_MAGICRESISTANCE );
		var resistchance := Cint( (victimskill / multiplier) -  (casterskill / 3) ); ;
		if( RandomDiceStr("1d100") <= resistchance )
			ApplyPlanarDamage( caster , cast_on , circle , alternative , plane );
		else
			ApplyTheDamage( cast_on , caster , GetHP(cast_on) + 3 , DMGID_MAGIC + plane );
		endif
	
	else
		ApplyPlanarDamage( caster , cast_on , circle , alternative , plane );
	endif
endfunction

function SpecialCallLightning(caster, cast_on)
	var circle := GetCircle( SPELLID_CALL_LIGHTNING );
	var element := AIR;
		PlayLightningBoltEffect( cast_on );
		PlaySoundEffect( cast_on , SFX_SPELL_CALL_LIGHTNING );
		PlayLightningBoltEffect( cast_on );
		PlaySoundEffect( cast_on , SFX_SPELL_CALL_LIGHTNING );
	
	
	var immunity := IsProtected( caster , cast_on , circle );
	
	if( immunity == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	if( immunity == CURSED )
		circle := circle * 2;
	endif
	
	var dmg := CalcSpellDamage( caster ,cast_on , circle );
	dmg := dmg+10;
	ApplyElementalDamage( caster , cast_on , circle , dmg , element );
endfunction

function SpecialIcestrike(caster, cast_on)
	var circle := GetCircle( SPELLID_ICE_STRIKE );
	var element := WATER;
	PlayObjectCenteredEffectEx( cast_on, FX_SPELL_ICE_STRIKE, SPEED_SPELL_ICE_STRIKE, 40 );
	PlaySoundEffect( cast_on , SFX_SPELL_ICE_STRIKE1 );
	PlaySoundEffect( cast_on , SFX_SPELL_ICE_STRIKE2 );
	
	var immunity := IsProtected( caster , cast_on , circle );
	if( immunity == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	if( immunity == CURSED )
		circle := circle * 2;
	endif
	
	var dmg := CalcSpellDamage( caster ,cast_on , circle );
	ApplyElementalDamage( caster , cast_on , circle , dmg , element );
endfunction

function SpecialShiftingEarth(caster, cast_on)
	var circle := GetCircle( SPELLID_SHIFTING_EARTH );
	var element := EARTH;
	
	PlayObjectCenteredEffect(cast_on, FX_SPELL_SHIFTING_EARTH, SPEED_SPELL_SHIFTING_EARTH, LOOP_SPELL_SHIFTING_EARTH);
	PlaySoundEffect( cast_on , SFX_SPELL_SHIFTING_EARTH );

	var immunity := IsProtected( caster , cast_on , circle );

	if( immunity == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	var curse_doubled := 0;
	if( immunity == CURSED )
		SendSysmessage( cast_on , "One of your equipped items increases the effect of the spell!" );
		curse_doubled := 1;
		circle := circle * 2;
	endif

	var dmg := CalcSpellDamage( caster , cast_on , circle );
	ApplyElementalDamage( caster , cast_on , circle , dmg , element );

	if( !CanMod( cast_on , "dex" ) )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	EraseObjProperty( caster , "#Casting" );
	// 2026-12-12: the curse is scaled by the target's earth protection and doubled by a cursed item
	// (ElementalCurseAmount, dotempmods.inc); the protection maths that sat here was never used
	var mod_amount := ElementalCurseAmount( caster , cast_on , circle , element , curse_doubled );
	if( mod_amount > 0 )
		DoTempMod( cast_on , "dex" , 0 - mod_amount , GetModDuration( caster ) );
	endif
endfunction

// 2026-10-29: Champfire hits for fixed dice, whatever the caster's skills or the target's resist and class:
// only the elemental protection of the rolled element reduces it (ApplyElementalDamageNoResist: no Magic
// Resistance, class or Eval Int adjustment and no Mage protection pierce; 2026-10-31).
// About 170 for the bolt and 42 a field tick before protection (ZH2.5 1.1.5 port)
const CHAMPFIRE_BOLT_DICE  := "10d10+115";
const CHAMPFIRE_FIELD_DICE := "8d8+6";

function SpecialChampFire(caster, cast_on, element)

	var circle := 8;
	// 2026-10-29: case labels are the element constants (ChampFire() passes them now, not strings) (ZH2.5 d5d232a port)
	var elecolor;
	case(element)
		EARTH: elecolor := 1134;
		WATER: elecolor := 1167;
		FIRE: elecolor := 3015;
		AIR: elecolor := 1161;
		NECRO: elecolor := 3021;
		HOLY: elecolor := 1153;
	endcase

	var eleName;
	case(element)
		EARTH: eleName := "Earth";
		WATER: eleName := "Water";
		FIRE: eleName := "Fire";
		AIR: eleName := "Air";
		NECRO: eleName := "Necro";
		HOLY: eleName := "Holy";
	endcase

	PlayMovingEffectEx(caster, cast_on, FX_SPELL_FIREBALL, SPEED_SPELL_FIREBALL, LOOP_SPELL_FIREBALL, elecolor);
	PlaySoundEffect( caster, SFX_SPELL_FIREBALL );
	
	var immunity := IsProtected( caster , cast_on , circle );
	
	if( immunity == IMMUNED )
		return;
	endif

	// 2026-10-29: fixed dice instead of CalcSpellDamage, unresistable; cursed equipment doubles the roll (it used to double the circle) (ZH2.5 1.1.5 port)
	var dmg := RandomDiceStr( CHAMPFIRE_BOLT_DICE );
	if( immunity == CURSED )
		dmg := dmg * 2;
	endif

	ApplyElementalDamageNoResist( cast_on , caster , dmg , element );	// 2026-10-31: protection only

	var fields := {};
	var counter := 0;
	var duration := 60;
	// 2026-10-31: no field script may tick before every field has its props: each CreateItemAtLocation starts
	// firecontrol, which hits before its first sleep. Only item creation and CProps inside, so it is short
	set_critical(1);
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x , cast_on.y , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+1 , cast_on.y , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+2 , cast_on.y , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-1 , cast_on.y , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-2 , cast_on.y , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );

	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x , cast_on.y+1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+1 , cast_on.y+1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+2 , cast_on.y+1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-1 , cast_on.y+1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-2 , cast_on.y+1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x , cast_on.y-1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+1 , cast_on.y-1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+2 , cast_on.y-1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-1 , cast_on.y-1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-2 , cast_on.y-1 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );

	
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x , cast_on.y+2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+1 , cast_on.y+2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-1 , cast_on.y+2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x , cast_on.y-2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x+1 , cast_on.y-2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );
	counter := counter  + 1;
	fields[counter] := CreateItemAtLocation( cast_on.x-1 , cast_on.y-2 , cast_on.z , 0x398c , 1, cast_on.realm );
	fields[counter].color := elecolor;
	fields[counter].name := "Field of "+eleName;
	SetObjProperty(fields[counter], "specialELE", element);
	SetObjProperty( fields[counter] , "ByTrueMage" , 1 );

	// 2026-10-29: every field gets the caster as Creator, its dice and Unresistable; firecontrol reads them each tick.
	// Without a Creator firecontrol made the victim the caster (victim's own skills + PvP cut) (ZH2.5 1.1.5 port)
	foreach fld in fields
		if( fld )
			SetObjProperty( fld , "Creator" , caster.serial );
			SetObjProperty( fld , "FieldDice" , CHAMPFIRE_FIELD_DICE );
			SetObjProperty( fld , "Unresistable" , 1 );
		endif
	endforeach
	set_critical(0);

	MoveObjectToLocation( cast_on, cast_on.x, cast_on.y, cast_on.z, cast_on.realm, MOVEOBJECT_FORCELOCATION);
	var buffParms := {fields, duration};
	Start_script( ":summoning:npcremovefields", buffParms );
endfunction

function SpecialHolyBolt(caster, cast_on)
	var circle := GetCircle( SPELLID_HOLY_BOLT );
	var plane := HOLY;
	var graph := PlayLightningBoltEffect( cast_on );
	PlaySoundEffect( cast_on , SFX_SPELL_HOLY_BOLT );
			
	var immunity := IsProtected( caster , cast_on , circle );
	if( immunity == IMMUNED )
		EraseObjProperty( caster , "#Casting" );
		return;
	endif

	if( immunity == CURSED )
		circle := circle * 2;
	endif
	
	var dmg := (CalcSpellDamage( caster ,cast_on , circle ));
	if( HolyBoltDamages( caster , cast_on ) )	// 2026-12-12: by alignment and side (spelldata.inc); it healed pets
		ApplyPlanarDamage( caster , cast_on , circle , dmg , plane );
	else
		HealDamage( cast_on , dmg);
	endif
	EraseObjProperty( caster , "#Casting" );
endfunction