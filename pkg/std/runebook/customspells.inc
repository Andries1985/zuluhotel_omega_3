/////////////////////////////////////////////////////
// customspells.inc -- Simplified gate and recall code
//                     for use with runebook.src
//
// Author(s): Racalac
// Revisions: 1.0, 11/13/99: Gate, Recall
//                           Mana, Reagent consumption
//                           Normal Spell Restrictions
//
// Notes: (rev1.0) - None
//
// Dependencies: (rev1.0) - client.inc
//                          objtype.inc
//                          spellrestrictions.inc
//
/////////////////////////////////////////////////////

use uo;
use os;

include "include/objtype";
include "include/spelldata";
include "include/areas";
include "include/client";
//include ":housing:utility";
include "../pkg/multis/house/include/utility";
include "include/traveldebug";	// 2026-10-01 TEMP debug: console tracing for the recall-into-house report
include "include/housetravel";	// 2026-10-02: FindHouseAtSpot / CanTravelIntoHouse

// 2026-10-02: CustomRecall / CustomGate return this when the destination is inside a house the
// caster may not enter; the caller (runebookactions.inc) then removes that entry from the book.
const TRAVEL_REFUSED_BY_HOUSE := -1;

const RECALL_DELAY_MS	:= 5000;
const GATE_DELAY_MS	:= 8000;


function CustomRecall( caster, x, y, z, realm, from_charge := 0 )

	// 2026-12-17: checked before anything is paid; the book may have been open before the house design tool was.
	if( caster.house_editing )
		SendSysMessage( caster, "Close the house design tool first.", color := 33 );
		return 0;
	endif

	var shp	:= GetHP(caster);
	var sx	:= caster.x;
	var sy	:= caster.y;
	var sz	:= caster.z;
	var srealm := caster.realm;
	var smana	:= GetMana(caster);
	var circle	:= 1;
	var spelldelay := RECALL_DELAY_MS;

	caster.hidden := 0;
	PerformAction( caster , ANIM_CAST_DIR );
        SpeakPowerWords( caster , SPELLID_RECALL );

	if( !CanUseBook( caster ) )
		return 0;
	endif
	
	var nearbyDanger;
	while( spelldelay >= 500 )
		Sleepms( 500 );
		spelldelay := spelldelay - 500;
		if( GetHP(caster) < shp )
			SendSysmessage( caster , "You were interrupted during the casting" );
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			return 0;
		endif

		if( caster.x != sx or caster.y != sy or caster.z != sz or caster.realm != srealm )
			SendSysmessage( caster , "You've lost your concentration!" );
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			return 0;
		endif

		nearbyDanger := ListHostiles(caster, 4);
		if( len(nearbyDanger) )
			foreach mob in nearbyDanger
				if(CheckLineOfSight( mob, caster ))
					SendSysmessage( caster , "You've lost your concentration!" );
					PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
					PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
					return 0;
				endif
			endforeach
		endif
	endwhile
	/*
	Sleepms( spelldelay );

	if( GetHP(caster) < shp )
		SendSysmessage( caster , "You were interrupted during the casting" );
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
		return 0;
	endif

	if( caster.x != sx or caster.y != sy or caster.z != sz )
		SendSysmessage( caster , "You've lost your concentration!" );
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
		return 0;
	endif*/

	// 2026-09-21: from_charge (the argument) replaces the saved "betatest" flag
	// -- see RecallWithCharges in runebookactions.inc. A charged recall still
	// costs no reagents, mana or skill check; an uncharged one pays all three.
	if(!from_charge)
        	if(!ConsumeReagents( caster, SPELLID_RECALL ))
		   	PrintTextAbovePrivate(caster,"*No reagents*", caster);
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
           		return 0;
        	endif

        	if(!ConsumeMana( caster , SPELLID_RECALL ))
		   	PrintTextAbovePrivate(caster,"*No mana*", caster);
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
           		return 0;
        	endif

	        if(!CheckSkill( caster , SKILLID_MAGERY , GetSpellDifficulty(SPELLID_RECALL), 50 ) )
        		SetMana(caster, smana);
			PrintTextAbovePrivate(caster,"*The spell fizzle*", caster);
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
           		return 0;
        	endif
        endif

	EraseObjProperty( caster, "betatest" ); // 2026-09-21: clears the old saved flag if a character still carries one
	if( !can_cast( caster , circle ) )
		return 0;
	endif

	if( IsForbiddenAreaToRecallFrom( caster ) )
		SendSysMessage( caster, "You can't recall from there." );
		return 0;
	endif

	var tox := x;
	var toy := y;
	var toz := z;
	var torealm := realm;

	if( !Checkpoz(tox,toy) )
		SendSysMessage( caster , "The destination is a magic place with protection." );
		return 0;
	endif

	if( IsForbiddenAreaToRecallTo( caster , tox , toy, torealm ) )
		SendsysMessage( caster , "The destination is a magic place with protection." );
		return 0;
	endif
	
	var owner;
	var lamp;
	var Near_Items := ListItemsNearLocation(tox, toy, toz, 10, torealm);
	foreach thing in Near_Items
		if (thing.objtype == 0xf156)
			lamp := thing;
			owner := GetObjProperty(lamp,"Owner");
		endif
	endforeach
	if (lamp and owner)
		if (caster.serial != owner)
			SendSysMessage( caster, "You can't recall to this house." );
			return;
		endif
	endif
	
	
	TravelDebugDest( "RUNEBOOK RECALL", caster, tox, toy, toz, torealm );	// 2026-10-01 TEMP debug

	// 2026-10-02: the destination's house is found by footprint, ignoring the rune's z (see
	// scripts/include/housetravel.inc). The old test, GetStandingHeight at the rune's z, saw no
	// house when the rune was marked higher than the floor of a house placed there later.
	var house := FindHouseAtSpot( tox, toy, toz, torealm );
	var allowed := CanTravelIntoHouse( caster, house, RECALL_TO );
	TravelDebugHouse( "RUNEBOOK RECALL", caster, house, allowed );	// 2026-10-01 TEMP debug
	if( !allowed )
		SendSysMessage( caster, "You can't recall to this house." );
		if( house.isa( POLCLASS_BOAT ) )
			return 0;
		endif
		return TRAVEL_REFUSED_BY_HOUSE;
	endif

	var from_house := FindHouseAtSpot( sx, sy, sz, srealm );
	if( !CanTravelIntoHouse( caster, from_house, RECALL_TO ) )
		SendSysMessage( caster, "You can't recall from this house." );
		return 0;
	endif

	PlaySoundEffect( caster, SFX_SPELL_RECALL1 );
	sleepms(250);

	var moved := MoveObjectToLocation( caster, tox, toy, toz, torealm );
	TravelDebugLanded( "RUNEBOOK RECALL", caster, moved );	// 2026-10-01 TEMP debug
	// 2026-10-02: the move can fail (something now stands on that spot); it used to fail silently.
	if( !moved )
		SendSysMessage( caster, "Something blocks that location." );
		return 0;
	endif
	PlaySoundEffect( caster, SFX_SPELL_RECALL2 );

        return 1;

endfunction


function CustomGate( caster, x, y, z, realm, guild_only := 0 )

	// 2026-12-17: checked before anything is paid; the book may have been open before the house design tool was.
	if( caster.house_editing )
		SendSysMessage( caster, "Close the house design tool first.", color := 33 );
		return 0;
	endif

	if( guild_only and !caster.guild )
		SendSysMessage( caster, "You must be in a guild to use Guild Travel." );
		return 0;
	endif

	var shp	:= GetHP(caster);
	var sx	:= caster.x;
	var sy	:= caster.y;
	var sz	:= caster.z;
	var srealm := caster.realm;
	var smana	:= GetMana(caster);
	var circle	:= 7;
	var spelldelay := GATE_DELAY_MS;

	caster.hidden := 0;
	PerformAction( caster , ANIM_CAST_DIR );
        SpeakPowerWords( caster , SPELLID_GATE_TRAVEL );

	if( !CanUseBook( caster ) )
		return 0;
	endif
	
	var nearbyDanger;

	while( spelldelay >= 500 )
		Sleepms( 500 );
		spelldelay := spelldelay - 500;
		if( getHP(caster) < shp )
			SendSysmessage( caster , "You were interrupted during the casting" );
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			return 0;
		endif

		if( caster.x != sx or caster.y != sy or caster.z != sz or caster.realm != srealm )
			SendSysmessage( caster , "You've lost your concentration!" );
			PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE,LOOP_SPELL_FIZZLE );
			PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
			return 0;
		endif

		nearbyDanger := ListHostiles(caster, 4);
		if( len(nearbyDanger) )
			foreach mob in nearbyDanger
				if(CheckLineOfSight( mob, caster ))
					SendSysmessage( caster , "You've lost your concentration!" );
					PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
					PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
					return 0;
				endif
			endforeach
		endif
	endwhile

	/*Sleepms( spelldelay );

	if( GetHP(Caster) < shp )
		SendSysmessage( caster , "You were interrupted during the casting" );
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
		return 0;
	endif

	if( caster.x != sx or caster.y != sy or caster.z != sz )
		SendSysmessage( caster , "You've lost your concentration!" );
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
		return 0;
	endif*/

        if(!ConsumeReagents( caster, SPELLID_GATE_TRAVEL ))
	   	PrintTextAbovePrivate(caster,"*No reagents!*", caster);
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
        	return 0;
        endif

        if(!ConsumeMana( caster , SPELLID_GATE_TRAVEL ))
	   	PrintTextAbovePrivate(caster,"*No mana!*", caster);
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
        	return 0;
        endif

        if(!CheckSkill( caster , SKILLID_MAGERY, GetSpellDifficulty(SPELLID_GATE_TRAVEL), 50 ) )
	       	SetMana(caster, smana);
		PlayObjectCenteredEffect(caster, FX_SPELL_FIZZLE, SPEED_SPELL_FIZZLE, LOOP_SPELL_FIZZLE );
		PlaySoundEffect(caster, SFX_SPELL_FIZZLE);
		SendSysmessage(caster, "The spell fizzles");
        	return 0;
        endif

	if( !can_cast(caster, circle) )
		return 0;
	endif

	if( IsForbiddenAreaToGateFrom( caster ) )
		SendSysMessage( caster, "You can't gate from there." );
		return 0;
	endif

	var antigate := ListItemsNearLocation(caster.x, caster.y, caster.z, 10, caster.realm);
	foreach item in antigate
		if (item.objtype == 0xa3c9)
			SendSysMessage( caster, "You can't gate from here." );
			return;
		endif
	endforeach
	
	// 2026-10-02: footprint test (housetravel.inc). A gate is two-way, so opening one from inside a
	// house lets everyone at the far end in.
	var from_house := FindHouseAtSpot( caster.x, caster.y, caster.z, caster.realm );
	if( !CanTravelIntoHouse( caster, from_house, GATE_FROM ) )
		SendSysMessage( caster, "You can't gate from this house." );
		return 0;
	endif
	
	var tox := x;
	var toy := y;
	var toz := z;
	var torealm := realm;

	if( IsForbiddenAreaToGateTo( caster, tox, toy, torealm ) )
		SendSysMessage(caster, "The destination is a magic place with protection.");
		return 0;
	endif
		var owner;
	var lamp;
	var Near_Items := ListItemsNearLocation(tox, toy, toz, 10, torealm);
	foreach thing in Near_Items
		if (thing.objtype== 0xf156)
			lamp := thing;
			owner := GetObjProperty(lamp,"Owner");
		endif
	endforeach
	if (lamp and owner)
		if (caster.serial != owner)
			SendSysMessage( caster, "You can't gate to this house." );
			return;
		endif
	endif

	var antigate2 := ListItemsNearLocation(tox, toy, toz, 10, torealm);
	foreach item in antigate2
		if (item.objtype == 0xa3c9)
			SendSysMessage( caster, "You can't gate there." );
			return;
		endif
	endforeach
	
	TravelDebugDest( "RUNEBOOK GATE", caster, tox, toy, toz, torealm );	// 2026-10-01 TEMP debug

	// 2026-10-02: footprint test, ignoring the rune's z (see CustomRecall).
	var house := FindHouseAtSpot( tox, toy, toz, torealm );
	var allowed := CanTravelIntoHouse( caster, house, GATE_TO );
	TravelDebugHouse( "RUNEBOOK GATE", caster, house, allowed );	// 2026-10-01 TEMP debug
	if( !allowed )
		SendSysMessage( caster, "You can't gate to this house." );
		if( house.isa( POLCLASS_BOAT ) )
			return 0;
		endif
		return TRAVEL_REFUSED_BY_HOUSE;
	endif

	var gate1 := CreateItemAtLocation( caster.x, caster.y, caster.z, 0x99b1, 1, caster.realm );
	gate1.facing := 1;

	var gate2 := CreateItemAtLocation( tox, toy, toz, 0x99b1, 1, torealm );
	gate2.facing := 2;

	if (!gate1 or !gate2)
		DestroyItem(gate1);
		DestroyItem(gate2);
		return 0;
	endif

	TravelDebugGate( "RUNEBOOK GATE", gate2, toz );	// 2026-10-01 TEMP debug
	SetObjProperty( gate1, "GateDestX", gate2.x );
	SetObjProperty( gate1, "GateDestY", gate2.y );
	SetObjProperty( gate1, "GateDestZ", gate2.z );
	SetObjProperty( gate1, "GateDestRealm", gate2.realm );
	SetObjProperty( gate2, "GateDestX", gate1.x );
	SetObjProperty( gate2, "GateDestY", gate1.y );
	SetObjProperty( gate2, "GateDestZ", gate1.z );
	SetObjProperty( gate2, "GateDestRealm", gate1.realm );

	if( guild_only )
		SetObjProperty( gate1, "GuildOnly", CInt(caster.guild.guildid) );
		SetObjProperty( gate2, "GuildOnly", CInt(caster.guild.guildid) );

		// Same "GuildColour" property/unset-handling as guilds.inc's
		// GuildPropInt, inlined here rather than pulling in that whole
		// include chain (it drags in itemdesc/gumps/guildstone includes that
		// risk duplicate-function collisions this file's many callers can't
		// afford -- customspells.inc is included by every recall/gate script).
		var guild_color := caster.guild.getprop( "GuildColour" );
		if( guild_color == error )
			guild_color := 0;
		elseif( guild_color and guild_color.errortext )
			guild_color := 0;
		elseif( !guild_color )
			guild_color := 0;
		else
			guild_color := CInt(guild_color);
		endif

		if( guild_color )
			gate1.color := guild_color;
			gate2.color := guild_color;
		endif
	endif

	Detach();

	set_critical(0);

	PlaySoundEffect( caster, SFX_SPELL_GATE_TRAVEL );

	Sleep(30);

	set_critical(1);
	DestroyItem( gate1 );
	DestroyItem( gate2 );
	set_critical(0);

        return 1;

endfunction


function CanUseBook( me )

	var hand1 := GetEquipmentByLayer( me , LAYER_HAND1 );
	var hand2 := GetEquipmentByLayer( me , LAYER_HAND2 );

	if( hand1 or hand2 )
		var weapcfg := ReadConfigFile( ":*:itemdesc" );

		if( hand1 and weapcfg[hand1.objtype].BlocksCastingIfInHand != 0 )
			SendSysmessage( me , "Your hands must be free to use that." );
			PlayObjectCenteredEffect( me , FX_SPELL_FIZZLE , SPEED_SPELL_FIZZLE , LOOP_SPELL_FIZZLE );
			PlaySoundEffect( me , SFX_SPELL_FIZZLE );
			return 0;
		endif

		if( hand2 and weapcfg[hand2.objtype].BlocksCastingIfInHand != 0)
			SendSysmessage( me , "Your hand must be free to use that." );
			PlayObjectCenteredEffect( me , FX_SPELL_FIZZLE , SPEED_SPELL_FIZZLE , LOOP_SPELL_FIZZLE );
			PlaySoundEffect( me , SFX_SPELL_FIZZLE );
			return 0;
		endif
	endif

	return 1;

endfunction

