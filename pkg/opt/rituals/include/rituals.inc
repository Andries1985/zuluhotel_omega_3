/*
        Maintened by *Edwards

        2010-11-11
*/
use uo;
use os;

include "include/client";
include ":itemutils:itemUtil";
include ":mdgumps:yesNo";
include "include/attributes";
//include ":mounts:mounts";
include ":karmafame:karmafame";
include ":rituals:settings";
include "include/spelldata";
include "include/classes";
include "include/string";

// 2026-09-22: how long one drawing step keeps the screen darkened for the
// people within ten tiles; the next step refreshes it, a bystander who
// walks off sees it expire (it used to be an override until logoff).
const RITUAL_LIGHT_STEP_SECONDS := 120;
const RITUAL_MAX_CRYSTALS := 4; // 2026-10-04: filled mana crystals that count towards a ritual's mana floor

var magic_circle := array{},
    captor;

// The full 15-property jewelry-exclusive family, used only for the
// ritual-side "already has a different enchantment" check. The shared
// `immunities` array in namingbyenchant.inc only has 12 of these 15 - it's
// missing PoisonImmunity/MagicImmunity/SpellReflect because those three use
// RenameByProt instead of RenameByImmunity for naming purposes, a naming-
// only distinction that correctly stays as-is and isn't touched here.
var ritual_immunity_family := { "AirProtection", "EarthProtection", "FireProtection", "WaterProtection",
                                 "HolyProtection", "NecroProtection", "FreeAction", "HealingIncrease",
                                 "PhysicalProtection", "PoisonImmunity", "MagicImmunity", "SpellReflect",
                                 "PermPoisonImmunity", "PermMagicImmunity", "Permmr" };

// True if item already carries one of the 15-property family other than
// own_property - the Group 1 exclusivity rule every ritual in that family
// must check before granting or reinforcing its own property.
function RitualHasOtherImmunity( item, own_property )

        foreach prop in ritual_immunity_family
                if( prop != own_property && GetObjProperty( item, prop ))
                        return 1;
                endif
                SleepMS(5);
        endforeach

        return 0;
endfunction

// A weapon/armor piece has exactly one hitscript/onhitscript slot - Fury,
// Slayer, and Poisonlvl are mutually exclusive with each other, since they'd
// all be competing for this same single field. 2026-09-28: this used to also
// be checked against Group 3 (damage/AR/durability/stat mods) as if the two
// were mutually exclusive too - they never were. Confirmed against
// starteqp.inc/namingbyenchant.inc, and a real item in itemdesc.cfg already
// combines a Hitscript with a SlayType. RitualHasGroup3Property(), which
// existed only to enforce that false exclusion, has been removed.
function RitualHasHitscript( item )

        // 2026-12-05: every plain weapon carries the default :combat:mainhit (or ctf_mainhit), which
        // is no proc; it counted as one, so Perilous and Racial Theurgy refused every weapon.
        if( item.IsA( POLCLASS_WEAPON ))
                if( CInt( GetObjProperty( item, "HitscriptNumber" )) > 0 )
                        return 1;
                endif
                var hit_script := Lower( CStr( item.hitscript ));
                if( !hit_script || hit_script["mainhit"] )
                        return 0;
                endif
                return 1;
        endif

        return CInt( GetObjProperty( item, "OnHitscriptNumber" )) > 0;
endfunction

// 2026-12-05: PerformRitual is now two halves so a ritual can run its own checks and ask its
// choices (element, stat, owner) after the item is picked and before anything is paid:
//   item := RitualSelectItem(); choice := RitualPrecheck( mobile, item ) [in the ritual script];
//   RitualPerform( mobile, spell_id, item ); ApplyRitualEffect( mobile, item, choice ).
// Rituals with nothing to ask still call PerformRitual, which runs both halves.
function PerformRitual( mobile, spell_id )

        var item := RitualSelectItem( mobile, spell_id );
        if( !item )
                return 0;
        endif

        return RitualPerform( mobile, spell_id, item );
endfunction

// Equipment, circle space, target, tier cap and Magery gate. Returns the item, or 0 (and the
// casting flag cleared) when refused.
function RitualSelectItem( mobile, spell_id )

        SetObjProperty( mobile, "#Casting", GetPid() );

	if( !CheckRitualEquip( mobile, spell_id ))
		RITUAL_ClearCasting( mobile );
		return 0;
        endif

        if( !CheckRitualCircle( mobile ))
		RITUAL_ClearCasting( mobile );
		return 0;
	endif

        // Target selection moved ahead of circle-drawing so Gate 1 (the hard
        // Magery floor) can be checked - and can fail cleanly, before any of
        // the chant or mana cost - now that it needs to know the target's
        // current tier for the 8 reinforcement-style rituals.
        var item := GetRitualItem( mobile, spell_id );
        if( !item )
                RITUAL_ClearCasting( mobile );
                return 0;
        endif

        if( RitualIsAlreadyMaxed( mobile, spell_id, item ))
                RITUAL_ClearCasting( mobile );
                return 0;
        endif

        var gate_info := GetRitualGateInfo( spell_id, item );
        if( mobile.cmdlevel < 4 && GetEffectiveSkill( mobile, SKILLID_MAGERY ) < gate_info[1] )
                SendSysMessage( mobile, "Your skill with Magery isn't strong enough to attempt this ritual." );
                RITUAL_ClearCasting( mobile );
                return 0;
        endif

        return item;
endfunction

// Draws the circle, chants and rolls. Returns the item on success, 0 otherwise (everything
// already torn down).
function RitualPerform( mobile, spell_id, item )

        var gate_info := GetRitualGateInfo( spell_id, item ); // same item, same tier as at selection

        if( !DrawRitualCircle( mobile, spell_id ))
                // 2026-12-05: a disconnect while drawing just tears the circle down (nothing is at stake yet)
                DestroyDone( mobile, mobile.connected );
		return 0;
	endif

        var result := ProcessRitual( mobile, spell_id, item, gate_info );
        if( result == 0 )
                DestroyDone( mobile, 1, item );
		return 0;
	elseif( result == -1 )
                // Gate 2 already resolved (fizzle/backfire/catastrophic) and
                // cleaned up the circle/item/caster itself - don't double it.
		return 0;
	endif

        DestroyDone( mobile );

	return item;
endfunction

function CheckRitualEquip( mobile, spell_id )

        if( mobile.cmdlevel > 3 )
                return 1;
        endif
        
        if( spell_id != 134 )
		// 2026-12-24: the young oak staff's picture is a one-handed one; only the other hand was looked at
		var staff := GetEquipmentByLayer( mobile, LAYER_HAND1 ),
	   	    robe  := GetEquipmentByLayer( mobile, LAYER_ROBE );
		if( !staff.IsOakStaff() )
			staff := GetEquipmentByLayer( mobile, LAYER_HAND2 );
		endif
     
        	if( !robe.IsRitualRobe() )
			SendSysMessage( mobile, "You must wear a consecrated ritual robe to perform a ritual." );
			return 0;
		elseif( !staff.IsOakStaff() )
			SendSysMessage( mobile, "You must wear a consecrated young oak staff to perform a ritual." );
			return 0;
		elseif( GetObjProperty( robe, "Consecrated" ) != mobile.serial )
			SendSysMessage( mobile, "Your ritual robe is not consecrated." );
			return 0;
		elseif( GetObjProperty( staff, "Consecrated" ) != mobile.serial )
			SendSysMessage( mobile, "Your ritual oak staff isn't consecrated." );
			return 0;
		endif
        endif
         
	// if( MP_GetMount( mobile ))
	// 	SendSysMessage( mobile, "You can't perform a ritual while mounted." );
	// 	return 0;
	// endif

	return 1;
endfunction

function CheckRitualCircle( mobile )

        // Gate 0 - a hard floor underneath every ritual's own Magery
        // threshold (all of which sit at 100+ already), but the only check
        // Demonstration itself is gated by, since it has no mana cost or
        // Gate 1/2 of its own.
        if( mobile.cmdlevel < 4 && GetEffectiveSkill( mobile, SKILLID_MAGERY ) < 75 )
                SendSysMessage( mobile, "Your Magery isn't strong enough to even attempt drawing a magic circle." );
                return 0;
        endif

	//Check if the caster want to use his personnal circle
        var existing_circle;
	foreach thing in ListItemsAtLocation( mobile.x, mobile.y, mobile.z, mobile.realm );
		if( thing.IsRitualRune() )
			existing_circle := thing;
			break;
		endif
  
                SleepMS(5);
	endforeach
 
        if( existing_circle )
		SendSysMessage( mobile, "You can't perform a ritual by using an existing magic circle." );
                return 0;
        elseif( Len( ListItemsNearLocation( mobile.x, mobile.y+5, mobile.z, 6, mobile.realm )) && mobile.cmdlevel < 4 )
		SendSysMessage( mobile, "You don't have the necessary space to draw a magic circle here." );
		return 0;
	endif

	return 1;
endfunction

// Every failure branch in DrawRitualCircle/UndoRitualCircle used to just
// silently return 0 - no feedback at all about what went wrong, which made
// the ritual choreography impossible to learn from a failed attempt. This
// puts the reason in bright red text above the caster's head every time.
function RITUAL_FailFeedback( mobile, message )

        PrintTextAbove( mobile, message, FONT_NORMAL, FONTCOLOR_RED );

endfunction

// 2026-12-05: the spoken words are matched without caring about capitalisation
// (a plain substring test was case-sensitive). Shared by every chant loop.
function RITUAL_SpokeWords( spoken, words )

        if( Lower( CStr( spoken ))[Lower( CStr( words ))] )
                return 1;
        endif

        return 0;
endfunction

// 2026-12-05: a disconnect mid-ritual. Beta rules (RITUAL_BETA_RULES, settings.inc): the ritual
// fizzles, nothing lost. Live rules: it fails on the ritual's own risk rung. Always resolves the
// circle, so callers return -1 (or 0 from UndoRitualCircle) without tearing anything down again.
function RITUAL_ResolveDisconnect( mobile, item, rung )

        var beta_rules := RITUAL_BETA_RULES; // a local, so the compiler keeps the live branch
        if( beta_rules )
                RITUAL_EndCircleSurvivingItem( mobile, item, 0 );
        else
                RITUAL_ResolveFailure( mobile, item, rung );
        endif

        return 1;
endfunction

// 2026-12-05: the ritual scroll is spent when the chant begins, not when the scroll is used, so
// an instant refusal (no robe, wrong item, cancel) keeps it. scroll/use.src leaves the scroll's
// serial in #RitualScroll. Returns 0 if the scroll is no longer in the caster's possession.
function RITUAL_SpendScroll( mobile )

        if( mobile.cmdlevel >= 4 )
                return 1;
        endif

        // 2026-12-05: a player's ritual only ever starts from a scroll (scroll/use.src), so no scroll
        // on record means it was lost or cleared: refuse rather than run for free.
        var scroll_serial := CInt( GetObjProperty( mobile, "#RitualScroll" ));
        if( !scroll_serial )
                return 0;
        endif

        var scroll := SystemFindObjectBySerial( scroll_serial );
        if( !scroll || !scroll.amount )
                return 0;
        endif
        var pack_items := EnumerateItemsInContainer( mobile.backpack );
        if( !( scroll in pack_items ))
                return 0;
        endif

        EraseObjProperty( mobile, "#RitualScroll" );
        SubtractAmount( scroll, 1 );

        return 1;
endfunction

// 2026-09-22: PerformRitual writes its process id into #Casting and nothing
// erased it; the earth, holy, necro and song books and .cast only test that
// the flag is set, so every ritual left them refusing until relog.
function RITUAL_ClearCasting( mobile )

        EraseObjProperty( mobile, "#Casting" );
        EraseObjProperty( mobile, "#RitualScroll" ); // 2026-12-05: see RITUAL_SpendScroll

endfunction

function DrawRitualCircle( mobile, spell_id )

        var elem_drawing := RITUAL_GetSettingsCfgElem( "DrawCircle" ),
            elem_settings := RITUAL_GetSettingsCfgElem( "General" ),
            speech_delay := elem_settings.DelaySpeech,
            base_light := elem_settings.LightLevel,
            //base_hp := AP_GetVital( mobile, HITS ),
			base_hp := GetHP( mobile ),
            current_speech := 1;

	var x := mobile.x,
	    y := mobile.y,
	    z := mobile.z,
            realm := mobile.realm,
	    center_y := y+5;

        CreateSpeechCaptor( mobile, x, center_y, z, spell_id );

	SendSysMessage( mobile, "You can start to draw the circle" );
	while( mobile.connected )
                
                var speech := GetConfigString( elem_drawing, "Speech"+current_speech );
                if( !speech )
                	break;
                elseif( !captor )
                	RITUAL_FailFeedback( mobile, "*The ritual circle collapses - something disrupted it!*" );
                	return 0;
                endif

		var text := GetConfigString( elem_drawing, "Print"+current_speech ),
		    x_mod := GetConfigInt( elem_drawing, "Xmod"+current_speech ),
		    y_mod := GetConfigInt( elem_drawing, "Ymod"+current_speech ),
		    facing := GetConfigInt( elem_drawing, "Facing"+current_speech ),
		    appear := GetConfigInt( elem_drawing, "Appear"+current_speech );

                SendSysMessage( mobile, "Ritual: "+speech, 3, 553 );

                var starting_delay := ReadGameClock();
		while( mobile.connected )

                	if( !captor )
                		RITUAL_FailFeedback( mobile, "*The ritual circle collapses - something disrupted it!*" );
                		return 0;
                	elseif( ReadGameClock() - starting_delay > speech_delay )
				RITUAL_FailFeedback( mobile, "*You took too long to speak the words!*" );
				return 0;
			//elseif( AP_GetVital( mobile, HITS ) < base_hp )
			elseif( GetHP( mobile ) < base_hp )
				RITUAL_FailFeedback( mobile, "*You were hurt and lost your concentration!*" );
				return 0;
			endif

		        var event := os::Wait_For_Event(1);
			if( event && event.source == mobile )
				if( event.type == SYSEVENT_SPEECH )
					if( RITUAL_SpokeWords( event.text, speech ))
                                                break;
                                        else
						RITUAL_FailFeedback( mobile, "*Those weren't the right words!*" );
						return 0;
                                        endif
				endif
			endif
		endwhile

                Sleep(1);

                if( mobile.x != ( x+x_mod ) || mobile.y != ( y+y_mod ))
			RITUAL_FailFeedback( mobile, "*You are standing in the wrong spot for this step!*" );
			return 0;
                elseif( facing != mobile.facing )
			RITUAL_FailFeedback( mobile, "*You are facing the wrong direction for this step!*" );
			return 0;
                endif

		if( text )
			PrintTextAbove( mobile, text );
		endif
		if( appear )
			var itemx_mod := GetConfigInt( elem_drawing, "Xmod"+( current_speech+1 ));
			var itemy_mod := GetConfigInt( elem_drawing, "Ymod"+( current_speech+1 ));

			magic_circle.Append( CreateItemAtLocation( x+itemx_mod, y+itemy_mod, z, appear, 1, realm ));
		endif

		ChangeLightLevel( mobile, CInt( base_light*current_speech ));

		current_speech += 1;
	endwhile

        if( !mobile.connected )
                return 0; // 2026-12-05: see above
        endif

	CreateMagicCircle( x, y, z, realm );
	CreateCandles( mobile, x, y, z, realm );
	CircleUnDecayable( mobile );

	return 1;
endfunction

// 2026-12-05: rung is the ritual's risk rung. A mistake while closing the circle fails on it
// (RITUAL_UndoFailed; it used to destroy the item and kill the caster on every ritual), and so
// does a disconnect under live rules. A practice circle just tears down.
function UndoRitualCircle( mobile, item:=0, practice:=0, rung:=3 )

        var north_rune := GetRitualRuneNorth( mobile );
        if( !north_rune )
		SendSysMessage( mobile, "Your circle was corrupted!" );
                RITUAL_UndoFailed( mobile, item, practice, rung );
                return 0;
        endif
            
        var elem_drawing := RITUAL_GetSettingsCfgElem( "UndoCircle" ),
            elem_settings := RITUAL_GetSettingsCfgElem( "General" ),
            speech_delay := elem_settings.DelaySpeech,
            //base_hp := AP_GetVital( mobile, HITS ),
			base_hp := GetHP( mobile ),
            current_speech := 1,
            x := north_rune.x,
	    y := north_rune.y;;

	SendSysMessage( mobile, "You must now undo the magic circle to successfully finish the ritual." );
	while( mobile.connected )

                var speech := GetConfigString( elem_drawing, "Speech"+current_speech );
                if( !speech )
                	break;
                elseif( !captor )
                	RITUAL_FailFeedback( mobile, "*The ritual circle collapses - something disrupted it!*" );
                	RITUAL_UndoFailed( mobile, item, practice, rung ); // 2026-09-22: the circle and the item were left on the ground here
                	return 0;
                endif

		var text := GetConfigString( elem_drawing, "Print"+current_speech ),
		    x_mod := GetConfigInt( elem_drawing, "Xmod"+current_speech ),
		    y_mod := GetConfigInt( elem_drawing, "Ymod"+current_speech ),
		    facing := GetConfigInt( elem_drawing, "Facing"+current_speech );

                SendSysMessage( mobile, "Ritual: "+speech, 3, 553 );

                var starting_delay := ReadGameClock();
		while( mobile.connected )

                	if( !captor )
                		RITUAL_FailFeedback( mobile, "*The ritual circle collapses - something disrupted it!*" );
                		RITUAL_UndoFailed( mobile, item, practice, rung ); // 2026-09-22: the circle and the item were left on the ground here
                		return 0;
                	elseif( ReadGameClock() - starting_delay > speech_delay )
                                RITUAL_FailFeedback( mobile, "*You took too long to speak the words!*" );
                                RITUAL_UndoFailed( mobile, item, practice, rung );
				return 0;
			//elseif( AP_GetVital( mobile, HITS ) < base_hp )
			elseif( GetHP( mobile ) < base_hp )
                                RITUAL_FailFeedback( mobile, "*You were hurt and lost your concentration!*" );
                                RITUAL_UndoFailed( mobile, item, practice, rung );
				return 0;
			endif

		        var event := os::Wait_For_Event(1);
			if( event && event.source == mobile )
				if( event.type == SYSEVENT_SPEECH )
					if( RITUAL_SpokeWords( event.text, speech ))
                                                break;
                                        else
                                                RITUAL_FailFeedback( mobile, "*Those weren't the right words!*" );
                                                RITUAL_UndoFailed( mobile, item, practice, rung );
						return 0;
                                        endif
				endif
			endif
		endwhile

                if( !mobile.connected )
                        RITUAL_UndoDisconnected( mobile, item, practice, rung );
                        return 0;
                endif

                Sleep(1);

                if( mobile.x != ( x+x_mod ) || mobile.y != ( y+y_mod ))
                        RITUAL_FailFeedback( mobile, "*You are standing in the wrong spot for this step!*" );
                        RITUAL_UndoFailed( mobile, item, practice, rung );
			return 0;
                elseif( facing != mobile.facing )
                        RITUAL_FailFeedback( mobile, "*You are facing the wrong direction for this step!*" );
                        RITUAL_UndoFailed( mobile, item, practice, rung );
			return 0;
                endif

		if( text )
			PrintTextAbove( mobile, text );
		endif

		current_speech += 1;
	endwhile

        if( !mobile.connected )
                RITUAL_UndoDisconnected( mobile, item, practice, rung );
                return 0; // 2026-12-05: a disconnect used to fall through and count as closed
        endif
 
        Sleep(2);
        
        DestroyDone( mobile );

	return 1;
endfunction

// 2026-12-05: a mistake while closing the circle.
function RITUAL_UndoFailed( mobile, item, practice, rung )

        if( practice )
                DestroyDone( mobile, 0, item );
        else
                RITUAL_ResolveFailure( mobile, item, rung );
        endif

        return 1;
endfunction

// 2026-12-05: a disconnect while closing the circle.
function RITUAL_UndoDisconnected( mobile, item, practice, rung )

        if( practice )
                DestroyDone( mobile, 0, item );
        else
                RITUAL_ResolveDisconnect( mobile, item, rung );
        endif

        return 1;
endfunction

function CreateMagicCircle( x, y, z, realm )

	magic_circle.Append( CreateItemAtLocation( x+2, y+7, z, 0x1cf1, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+7, z, 0x1cf2, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+7, z, 0x1cf3, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+7, z, 0x1cf4, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-2, y+7, z, 0x1cf5, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-2, y+6, z, 0x1cf6, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-2, y+5, z, 0x1cf7, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-2, y+4, z, 0x1cf8, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-2, y+3, z, 0x1cf9, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+3, z, 0x1cfa, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+2, z, 0x1cfb, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+2, z, 0x1cfc, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+2, z, 0x1cfd, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+2, y+2, z, 0x1cfe, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+3, y+2, z, 0x1cff, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+3, y+3, z, 0x1d00, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+3, y+4, z, 0x1d01, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+3, y+5, z, 0x1d02, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+3, y+6, z, 0x1d03, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+2, y+6, z, 0x1d04, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+6, z, 0x1d05, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+6, z, 0x1d06, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+6, z, 0x1d07, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+5, z, 0x1d08, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x-1, y+4, z, 0x1d09, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+3, z, 0x1d0a, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+3, z, 0x1d0b, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+2, y+3, z, 0x1d0c, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+2, y+4, z, 0x1d0d, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+2, y+5, z, 0x1d0e, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+5, z, 0x1d0f, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+5, z, 0x1d10, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x, y+4, z, 0x1d11, 1, realm ));
	magic_circle.Append( CreateItemAtLocation( x+1, y+4, z, 0x1d12, 1, realm ));

        return 1;
endfunction

function CreateCandles( mobile, x, y, z, realm )

	PerformAction( mobile, ANIM_CAST_AREA );
        Sleep(1);
	magic_circle.Append( CreateItemAtLocation(  x, y+2, z, 0x1854, 1, realm ));
	SetName( magic_circle[ Len( magic_circle )], "magic candle" );
	PlaySoundEffect( magic_circle[Len( magic_circle )], 0x022b );

	PerformAction( mobile, ANIM_CAST_AREA );
        Sleep(1);
	magic_circle.Append( CreateItemAtLocation( x+3, y+3, z, 0x1854, 1, realm ));
	SetName( magic_circle[ Len( magic_circle )], "magic candle" );
	PlaySoundEffect( magic_circle[Len( magic_circle )], 0x022b );

	PerformAction( mobile, ANIM_CAST_AREA );
        Sleep(1);
	magic_circle.Append( CreateItemAtLocation( x+2, y+6, z, 0x1854, 1, realm ));
	SetName( magic_circle[ Len( magic_circle )], "magic candle" );
	PlaySoundEffect( magic_circle[Len( magic_circle )], 0x022b );

	PerformAction( mobile, ANIM_CAST_AREA );
        Sleep(1);
	magic_circle.Append( CreateItemAtLocation( x-1, y+7, z, 0x1854, 1, realm ));
	SetName( magic_circle[ Len( magic_circle )], "magic candle" );
	PlaySoundEffect( magic_circle[Len( magic_circle )], 0x022b );

	PerformAction( mobile, ANIM_CAST_AREA );
        Sleep(1);
	magic_circle.Append( CreateItemAtLocation( x-2, y+4, z, 0x1854, 1, realm ));
	SetName( magic_circle[ Len( magic_circle )], "magic candle" );
	PlaySoundEffect( magic_circle[Len( magic_circle )], 0x022b );
 
	Sleep(1);

        return 1;
endfunction

function GetRitualRuneNorth( mobile )

	foreach thing in ( ListItemsNearLocation( mobile.x, mobile.y+5, mobile.z, 6, mobile.realm ))
		if( thing.IsRitualRune() == "north" )
			return thing;
		endif

                SleepMS(5);
	endforeach
 
        return 0;
endfunction

function CreateSpeechCaptor( mobile, x, y, z, spell_id )

	captor := CreateItemAtLocation( x, y, z, 0xBA2B, 1, mobile.realm );
        if( captor.errortext )
                SendSysMessage( mobile, "Error creating ritual captor -->"+captor.errortext );
                return 0;
        endif

	RegisterForSpeechEvents( captor, 6 );
	EnableEvents( SYSEVENT_SPEECH, 6 );
        
        SetObjProperty( captor, "#MasterSerial", mobile.serial );
        SetObjProperty( captor, "SpellId", spell_id );
 
	magic_circle.Append( captor );

        return 1;
endfunction

function CircleUnDecayable( mobile )

	foreach item in magic_circle
 
                SetObjProperty( item, "#PermMagicCircle", mobile.serial );
                item.movable := 0;
		item.DecayAt := 0;
                item.SaveOnExit := 0;
                
                SleepMS(5);
	endforeach

        return 1;
endfunction

function DestroyDone( mobile, forced:=0, item:=0 )

	foreach item in magic_circle
		DestroyItem( item );
                SleepMS(5);
	endforeach
 
        if( item )
                DestroyItem( item );
        endif
        
        // 2026-09-22: every teardown clears the bystanders' light and the caster's
        // casting flag; both used to survive a failed ritual.
        ChangeLightLevel( mobile, 0 );
        RITUAL_ClearCasting( mobile );

        if( forced )
		PrintTextAbove( mobile, "*The mystic energy go out of control and unleash itself upon "+mobile.name+"!*" );
                if( mobile.cmdlevel < 4 )
		        mobile.Kill();
                endif
        endif
 
        return 1;
endfunction

function ChangeLightLevel( mobile, level )

        foreach player in ListMobilesNearLocation( mobile.x, mobile.y, mobile.z, 10, mobile.realm );
                SleepMS(5);
                if( player.IsA( POLCLASS_NPC ))
                        continue;
                endif

                // 2026-09-22: was SetLightLevel( level, -1 ), an override that lasts until
                // logoff; a bystander who walked off kept the darkness. Each step now
                // expires on its own and level 0 clears the override (duration 0).
                if( level > 0 )
                        player.SetLightLevel( level, RITUAL_LIGHT_STEP_SECONDS );
                else
                        player.SetLightLevel( 0, 0 );
                endif
        endforeach
        
        return 1;
endfunction

function GetRitualItem( mobile, spell_id )

	var ritual_cfg := RITUAL_GetSettingsCfgElem( spell_id ),
	    targ_options := GetConfigString( ritual_cfg, "TargOptions" ),
            item;

	while( mobile.connected )

		SendSysMessage( mobile, "Choose the item you wish to enchant." );
		item := Target( mobile );
                if( !item )
			SendSysMessage( mobile, "The ritual is cancelled." );
                        return 0;
       		elseif( !useItem_check( mobile, item, ITEM_INCONTAINER ))
			continue;
                elseif( GetObjProperty( item, "UnEnchantable" ) || item.newbie )
			SendSysMessage( mobile, "You can't enchant this item." );
			continue;
                endif

                // 2026-12-04: the item checks are plain functions from itemutil.inc (via include/classes),
                // matched against the loot pool's enchantableitems.cfg groups: IsJewel, IsEnchantableArmor
                // (armour + shields), IsEnchantableClothing. They were item.IsJewel()/IsBoneArmor()/IsCloth()
                // etc., methods no Item SystemMethod defines, so they errored and refused every target.
                case( targ_options )
                        "crystal":
                                if( !item.IsCrystalMana() )
				        SendSysMessage( mobile, "You must target a mana crystal." );
                                        continue;
                                endif
                                break;
                        "ritual":
                                if( !item.IsRitualRobe() && !item.IsOakStaff() )
				        SendSysMessage( mobile, "You must target a ritual robe or a young oak staff." );
                                        continue;
                                endif
                                break;
                        "jewel":
                                if( !IsJewel( item ) )
				        SendSysMessage( mobile, "You must target a jewel." );
                                        continue;
                                endif
                                break;
                        "armor":
                                if( !IsEnchantableArmor( item ) )
				        SendSysMessage( mobile, "You must target an armor." );
                                        continue;
                                endif
                                break;
                        "hp":
                                if( !item.hp )
				        SendSysMessage( mobile, "You must target an item with HP." );
                                        continue;
                                endif
                                break;
                        "jewelArmor":
                                if( !IsEnchantableArmor( item ) && !IsJewel( item ) )
				        SendSysMessage( mobile, "You must target a piece of armor or a jewel." );
                                        continue;
                                endif
                                break;
                        "weapon":
                                if( !item.IsA( POLCLASS_WEAPON ))
				        SendSysMessage( mobile, "You must target a weapon." );
                                        continue;
                                endif
                                break;
                        "cloth":
                                if( !IsEnchantableClothing( item ) )
				        SendSysMessage( mobile, "You must target clothes." );
                                        continue;
                                endif
                                break;
                        "equippable":
                                if( !item.IsA( POLCLASS_EQUIPMENT ))
				        SendSysMessage( mobile, "You must target an equipment." );
                                        continue;
                                endif
                                break;
                        "clothJewel":
                                if( !IsEnchantableClothing( item ) && !IsJewel( item ) )
				        SendSysMessage( mobile, "You must target clothing or a jewel." );
                                        continue;
                                endif
                                break;
                        "wearable":
                                if( !IsEnchantableArmor( item ) && !IsJewel( item ) && !IsEnchantableClothing( item ) )
				        SendSysMessage( mobile, "You must target a piece of armor, clothing, or a jewel." );
                                        continue;
                                endif
                                break;
                        "weaponArmor":
                                // 2026-12-05: no jewels (Perilous Theurgy, the only user): a jewel is never the
                                // armour piece that gets hit, so its Fury could never fire
                                if( !IsEnchantableArmor( item ) && !item.IsA( POLCLASS_WEAPON ) )
					        SendSysMessage( mobile, "You must target a weapon or a piece of armor." );
                                        continue;
                                endif
                                break;
                        "cursed":
                                // 2026-12-05: Purification took items that carry no curse
                                if( !GetObjProperty( item, "Cursed" ))
					        SendSysMessage( mobile, "That item carries no curse." );
                                        continue;
                                endif
                                break;
                        default:
                                break;
                endcase

                var cursed := GetObjProperty( item, "Cursed" );
		if( cursed && targ_options != "cursed" )
			SendSysMessage( mobile, "You can't target cursed items." );
			continue;
		endif

                return item;
	endwhile

        return 0;
endfunction

function ProcessRitual( mobile, spell_id, item, gate_info )

        var north_rune := GetRitualRuneNorth( mobile );
        if( !north_rune )
		SendSysMessage( mobile, "Your circle was corrupted!" );
                // 2026-12-05: nothing is paid yet and the item is still in the backpack; this used to
                // destroy the item and kill the caster on every ritual
                RITUAL_EndCircleSurvivingItem( mobile, 0, 0 );
                return -1;
        endif

        // 2026-12-05: the item must still be the caster's; it was force-moved into the circle from
        // wherever it had gone (traded or sold while the circle was drawn or a choice was open)
        var pack_items := EnumerateItemsInContainer( mobile.backpack );
        if( !item || !( item in pack_items ))
		SendSysMessage( mobile, "The item you chose is no longer in your backpack. The ritual is called off." );
                RITUAL_EndCircleSurvivingItem( mobile, 0, 0 );
                return -1;
        endif

	var x := north_rune.x,
	    y := north_rune.y,
	    z := north_rune.z,
            realm := north_rune.realm;
 
        if( item )
		item.movable := 1;
		MoveObjectToLocation( item, x, y+5, z, realm, MOVEOBJECT_FORCELOCATION );
		item.movable := 0;
                // Excluded from every world save (periodic or otherwise) for as long as it
                // sits out here immovable - without this, a save landing mid-ritual followed
                // by a crash reloads the item stuck on the ground forever. Reset to 1 at every
                // point the item returns to the backpack: the success path below and
                // RITUAL_EndCircleSurvivingItem() (Fizzle/Backfire-survives). The
                // Catastrophic/interrupted-chant paths destroy the item outright via
                // DestroyDone(), so they need no reset.
                item.SaveOnExit := 0;
        endif
        
	// 2026-10-04: crystal mana is pooled, not poured into the caster. It used to go through SetMana,
	// which clamps to the caster's maximum, so a crystal could never lift anyone to a ritual's mana
	// floor. Up to RITUAL_MAX_CRYSTALS filled crystals are selected, their charge is added to the
	// caster's own mana for the floor check below, and the crystals are only emptied once the check
	// has passed (a refused ritual keeps its crystals).
	var crystals := array;
	var crystal_serials := array;
	var crystal_pool := 0;
	if( YesNo( mobile, "Use mana crystals? (up to "+RITUAL_MAX_CRYSTALS+")" ))
		while( mobile.connected && crystals.size() < RITUAL_MAX_CRYSTALS )
			SendSysMessage( mobile, "Select a mana crystal to access ("+crystals.size()+"/"+RITUAL_MAX_CRYSTALS+" chosen), Hit Esc to finish." );
			var crystal := Target( mobile );
			if( !crystal )
                                SendSysMessage( mobile, "Done choosing mana crystals." );
				break;
       			elseif( !useItem_check( mobile, crystal, ITEM_INCONTAINER ))
				continue;
                        elseif( !crystal.IsCrystalMana() )
				SendSysMessage( mobile, "That is not a mana crystal." );
				continue;
                        elseif( crystal.serial in crystal_serials )
				SendSysMessage( mobile, "You already chose that crystal." );
				continue;
                        endif

                        var crystal_level := CInt( GetObjProperty( crystal, "ManaLevel" ));
                        if( !crystal_level )
				SendSysMessage( mobile, "This crystal have no mystic energy left to use." );
				continue;
			endif

                        crystals.append( crystal );
                        crystal_serials.append( crystal.serial );
                        crystal_pool := crystal_pool + crystal_level;
                        SendSysMessage( mobile, "The crystal's stored energy is ready: "+crystal_pool+" mana pooled from "+crystals.size()+" crystal(s)." );
		endwhile
	endif

        if( !mobile.connected )
                RITUAL_EndCircleSurvivingItem( mobile, item, 0 ); // 2026-12-05: nothing paid yet
                return -1;
        endif

        // Gate 2's mana floor, checked here (after the crystal offer, before
        // the chant below starts draining a quarter of current mana per
        // line) rather than at the very end against whatever the chant left
        // behind - checking it post-drain made it fail rituals the caster
        // had clearly brought enough mana for, and did so via a forced
        // destroy+kill rather than the rung this ritual is actually supposed
        // to use. Running short on mana isn't a failed casting, so nothing
        // is destroyed and no one is hurt - the ritual is just called off.
        // Mana cost comes from gate_info[4] rather than spells.cfg's
        // ManaCost - 9 of these rituals need it to scale with the target's
        // current tier, which a single flat per-spell value can't express.
        if( mobile.cmdlevel < 4 && ( GetMana( mobile ) + crystal_pool ) < gate_info[4] )
                SendSysMessage( mobile, "You don't have enough mana to continue this ritual! It needs "+gate_info[4]+" (your mana plus your crystals: "+( GetMana( mobile ) + crystal_pool )+")." );
                RITUAL_EndCircleSurvivingItem( mobile, item, 0 );
                return -1;
        endif

        // 2026-12-05: the scroll is spent here, as the chant begins (it was spent on use)
        if( !RITUAL_SpendScroll( mobile ))
                SendSysMessage( mobile, "Your ritual scroll is no longer in your backpack, so the ritual can't begin." );
                RITUAL_EndCircleSurvivingItem( mobile, item, 0 );
                return -1;
        endif

        // the floor is met: the chosen crystals are spent
        foreach used_crystal in crystals
                EraseObjProperty( used_crystal, "ManaLevel" );
                // 2026-12-21 (review): the label kept saying "Charges: N", so an empty crystal could be sold as a full one
                SetObjProperty( used_crystal, "NameSpec", "Uncharged" );
        endforeach
        if( crystals.size() )
                SendSysMessage( mobile, "The crystals' stored energy is spent on the ritual." );
        endif

	PrintTextAbove( item, "*The ritual has started*" );
	Sleep(5);

        var ritual_cfg := RITUAL_GetSettingsCfgElem( spell_id ),
            elem_settings := RITUAL_GetSettingsCfgElem( "General" ),
            speech_delay := elem_settings.DelaySpeech,
            //base_hp := AP_GetVital( mobile, HITS ),
			base_hp := GetHP( mobile ),
            current_speech := 1;
        
	var cloud_z := 1;
	while( GetConfigString( ritual_cfg, "Speech"+cloud_z ))
		cloud_z += 1;
                SleepMS(5);
	endwhile

	var mana_cloud := CreateItemAtLocation( item.x, item.y, item.z+( 4 * cloud_z ), 0x3789, 1, realm );
        if( mana_cloud.errortext )
                PrintTextAbove( item, "Error creating mana cloud -->"+mana_cloud.errortext );
        else
		SetName( mana_cloud, "mana cloud" );
  
		mana_cloud.movable := 0;
		mana_cloud.saveonexit := 0;
        	magic_circle.Append( mana_cloud );
        endif

	while( mobile.connected )

                var speech := GetConfigString( ritual_cfg, "Speech"+current_speech );
                if( !speech )
                	break;
                elseif( !captor )
                	return RITUAL_ChantFailed( mobile, item, gate_info, "*The ritual circle collapses - something disrupted it!*" );
                endif

		var text := GetConfigString( ritual_cfg, "Print"+current_speech ),
		    // 2026-12-24: CInt, a step without Xmod or Ymod means 0; a number plus a missing value is an error
		    x_mod := CInt( GetConfigInt( ritual_cfg, "Xmod"+current_speech )),
		    y_mod := CInt( GetConfigInt( ritual_cfg, "Ymod"+current_speech )),
		    facing := GetConfigInt( ritual_cfg, "Facing"+current_speech ),
		    action := GetConfigInt( ritual_cfg, "Action"+current_speech ),
		    appear := GetConfigString( ritual_cfg, "Appear"+current_speech ),
		    anim := GetConfigInt( ritual_cfg, "Anim"+current_speech ),
		    sfx := GetConfigInt( ritual_cfg, "Sfx"+current_speech );

                SendSysMessage( mobile, "Ritual: "+speech, 3, 553 );

                var starting_delay := ReadGameClock();
		while( mobile.connected )

                	if( !captor )
                		return RITUAL_ChantFailed( mobile, item, gate_info, "*The ritual circle collapses - something disrupted it!*" );
                	elseif( ReadGameClock() - starting_delay > speech_delay )
				return RITUAL_ChantFailed( mobile, item, gate_info, "*You took too long to speak the words!*" );
			//elseif( AP_GetVital( mobile, HITS ) < base_hp )
			elseif( GetHP( mobile ) < base_hp )
				return RITUAL_ChantFailed( mobile, item, gate_info, "*You were hurt and lost your concentration!*" );
			endif

		        var event := os::Wait_For_Event(1);
			if( event && event.source == mobile )
				if( event.type == SYSEVENT_SPEECH )
					if( RITUAL_SpokeWords( event.text, speech ))
                                                break;
                                        else
						return RITUAL_ChantFailed( mobile, item, gate_info, "*Those weren't the right words!*" );
                                        endif
				endif
			endif
		endwhile

                if( !mobile.connected )
                        RITUAL_ResolveDisconnect( mobile, item, gate_info[3] ); // 2026-12-05: used to skip the chant
                        return -1;
                endif

                Sleep(1);

                if( mobile.x != ( x+x_mod ) || mobile.y != ( y+y_mod ))
			return RITUAL_ChantFailed( mobile, item, gate_info, "*You are standing in the wrong spot for this step!*" );
                elseif( facing != mobile.facing )
			return RITUAL_ChantFailed( mobile, item, gate_info, "*You are facing the wrong direction for this step!*" );
                endif
                
		if( text )
			PrintTextAbove( mobile, text );
		endif
		if( action )
			PerformAction( mobile, action );
		endif
		if( anim )
			PlayObjectCenteredEffect( mobile, anim, 0xa, 0xa );
		endif
		if( sfx )
			PlaySoundEffect( mobile, sfx );
		endif

                
		//var mana_amount := CInt( AP_GetVital( mobile, MANA ) / 4 );
		var mana_amount := CInt( GetMana( mobile ) / 4 );
        //AP_ConsumeVital( mobile, MANA, mana_amount );
		SetMana( mobile, CInt( GetMana( mobile ) - mana_amount ));
  
		PlayMovingEffect( mobile, mana_cloud, 0x3789, 0xa, 0xa );
		PlayObjectCenteredEffect( item, 0x79FD, 0xa, 0xa );

		if( item )
			PrintTextAbove( item, "*the mystic energy channels above the item*" );
		endif

		if( appear )
			var the_items := SplitWords( appear ),
			    item_x_mods := SplitWords( GetConfigString( ritual_cfg, "IXmod"+current_speech )),
			    item_y_mods := SplitWords( GetConfigString( ritual_cfg, "IYmod"+current_speech ));

			var i;
			for( i:=1; i<=Len( the_items ); i+=1 )
				var to_be_created := CInt( the_items[i] ),
				    item_x_mod := CInt( item_x_mods[i] ),
				    item_y_mod := CInt( item_y_mods[i] );
         
				if( !to_be_created )
					to_be_created := GetObjtypeByName( the_items[i] );
				endif

				magic_circle.Append( CreateItemAtLocation( x+item_x_mod, y+item_y_mod, z, to_be_created, 1, realm ));
				magic_circle[Len( magic_circle )].movable := 0;

				SleepMS(5);
			endfor
		endif

		if( item )
			item.movable := 1;
			MoveObjectToLocation( item, item.x, item.y, item.z+2, realm, MOVEOBJECT_FORCELOCATION );
			item.movable := 0;
		endif

		mana_cloud.movable := 1;
		MoveObjectToLocation( mana_cloud, mana_cloud.x, mana_cloud.y, mana_cloud.z-2, realm, MOVEOBJECT_FORCELOCATION );
		mana_cloud.movable := 0;

		current_speech += 1;
		Sleep(2);
	endwhile

        if( !mobile.connected )
                RITUAL_ResolveDisconnect( mobile, item, gate_info[3] ); // 2026-12-05: see above
                return -1;
        endif
 
	Sleep(7);

	PrintTextAbove( item, "*All the mystic energy goes through "+item.desc+" as the final ritual process begins*" );
	PlaySoundEffect( mobile, 0x01fe );

        // Finalization is purely the visual mana-cloud effect now - the chant
        // loop above already drained the caster's own mana once per line, and
        // any crystal charge was never taken from the caster in the first
        // place. Draining total_mana a second time here re-billed the caster
        // for the full pooled total on top of what they'd already paid.
        var i;
	for( i:=1; i<=10; i+=1 )
		PlayMovingEffect( mana_cloud, mobile, 0x3789, 0xa, 0xa );
		SleepMS(500);
	endfor

	DestroyItem( mana_cloud );

        var gate_result := RitualSkillCheck( mobile, item, gate_info );
        if( gate_result == 0 )
                return 0;
        elseif( gate_result == -1 )
                return -1;
        endif

        var undo_ok := UndoRitualCircle( mobile, item, 0, gate_info[3] );
        if( !undo_ok )
                return -1;
        endif
        ChangeLightLevel( mobile, 0 );

	item.movable := 1;
        item.SaveOnExit := 1;
	MoveItemToContainer( item, mobile.backpack );

	return 1;
endfunction

// 2026-12-05: a mistake during the chant (wrong words, too slow, hurt, wrong spot or facing,
// circle broken) fails on the ritual's own risk rung and says why. It used to destroy the item
// and kill the caster with no message on every ritual, even the fizzle-only ones.
function RITUAL_ChantFailed( mobile, item, gate_info, message )

        RITUAL_FailFeedback( mobile, message );
        RITUAL_ResolveFailure( mobile, item, gate_info[3] );

        return -1;
endfunction

// Gate 2 - the real risk, at the very end of the chant. The mana floor is
// checked earlier in ProcessRitual, before the chant starts draining mana;
// this only rolls the success percentage. Returns 1 on success, or -1 once
// a fizzle/backfire/catastrophic outcome has already been fully resolved
// (circle cleaned up, item and caster handled) so the caller must not
// destroy anything a second time.
function RitualSkillCheck( mobile, item, gate_info )

	var success_pct := gate_info[2],
            rung := gate_info[3];

        if( mobile.cmdlevel < 4 )
		if( Random( 100 ) + 1 > success_pct )
                        RITUAL_ResolveFailure( mobile, item, rung );
                        return -1;
		endif
	endif

	Sleep(5);

	PrintTextAbove( item, "The item absorbed the enchantment successfully!" );

        PlaySoundEffect( item, 0x1FB );
        PlayObjectCenteredEffectEx( item, 0x7A06, 4, 0 );

	AwardFame( mobile, CInt( gate_info[1] ));

	return 1;
endfunction

// The three-rung consequence ladder. rung 1 = Fizzle (item and caster both
// untouched), rung 2 = Backfire (item survives, 50% chance the caster dies
// anyway), rung 3 = Catastrophic Failure (item destroyed, caster force-
// killed - the old uniform behavior, now reserved for the highest-risk
// casts instead of every failure).
function RITUAL_ResolveFailure( mobile, item, rung )

        if( rung == 1 )
                SendSysMessage( mobile, "The ritual fizzles - the enchantment fails to take hold, but nothing is lost." );
                RITUAL_EndCircleSurvivingItem( mobile, item, 0 );
        elseif( rung == 2 )
                SendSysMessage( mobile, "The ritual backfires!" );
                RITUAL_EndCircleSurvivingItem( mobile, item, 50 );
        else
                PrintTextAbove( mobile, "*The mystic energy spirals catastrophically out of control!*" );
                DestroyDone( mobile, 1, item );
        endif

        return 1;
endfunction

// Tears down the circle and returns the item to the caster's backpack
// unenchanted, with an optional percent chance of a forced kill (used by
// Backfire's coin-flip; pass 0 for Fizzle's no-risk outcome).
function RITUAL_EndCircleSurvivingItem( mobile, item, kill_pct )

        foreach circle_item in magic_circle
                DestroyItem( circle_item );
                SleepMS(5);
        endforeach

        if( item )
                item.movable := 1;
                item.SaveOnExit := 1;
                MoveItemToContainer( item, mobile.backpack );
        endif

        ChangeLightLevel( mobile, 0 ); // 2026-09-22: see DestroyDone
        RITUAL_ClearCasting( mobile );

        if( kill_pct && Random( 100 ) + 1 <= kill_pct )
                PrintTextAbove( mobile, "*The backlash proves too much for "+mobile.name+" to bear!*" );
                if( mobile.cmdlevel < 4 )
                        mobile.Kill();
                endif
        endif

        return 1;
endfunction

// 2026-09-01: previously each ritual's own item cap was only checked in its
// ApplyRitualEffect(), which runs after PerformRitual() has already spent
// the mana, drawn the circle, and resolved the Gate 2 risk roll -- so
// casting a tiered ritual on an already-maxed item could still destroy the
// item and kill the caster via a Catastrophic failure for zero possible
// benefit. Called from PerformRitual() right after the item is targeted,
// before any mana/circle cost. Mirrors each ritual's own existing cap
// condition and message (still the authoritative check inside
// ApplyRitualEffect, unchanged, as a safety net) rather than replacing it
// with a new formula. Rituals whose outcome depends on an interactive
// choice (which stat/element to bind) only reject here when every option is
// already maxed; if any option is still open, this passes through and lets
// ApplyRitualEffect's own logic handle the choice exactly as before.
function RitualIsAlreadyMaxed( mobile, spell_id, item )

        var item_desc := TruncateArticle( item.desc );

        case( spell_id )
                133: // Blood Seeking - dmg_mod cap
                        if( CInt( item.dmg_mod ) >= 30 )
                                SendSysMessage( mobile, "There's already a stronger enchantment on this item." );
                                return 1;
                        endif
                139: // Hardening - ar_mod cap
                        if( CInt( item.ar_mod ) >= 30 )
                                SendSysMessage( mobile, "There's already a stronger enchantment on "+item_desc+"." );
                                return 1;
                        endif
                149: // Resilience - maxhp_mod cap
                        if( CInt( item.maxhp_mod ) >= 30 )
                                SendSysMessage( mobile, "There's already have a more powerfull enchantment on "+item_desc+"." );
                                return 1;
                        endif
                154: // Vital Infusion - only reject if the item's already-bound stat (if any) is capped
                        if( (CInt( GetObjProperty( item, "str" )) >= 12) ||
                            (CInt( GetObjProperty( item, "int" )) >= 12) ||
                            (CInt( GetObjProperty( item, "dex" )) >= 12) )
                                SendSysMessage( mobile, "There's already a stronger enchantment on "+item_desc+"." );
                                return 1;
                        endif
                137: // Elemental Ward - only reject if the item's already-bound element (if any) is at 95
                        if( Max( Max( CInt( GetObjProperty( item, "FireProtection" )), CInt( GetObjProperty( item, "WaterProtection" ))),
                                 Max( CInt( GetObjProperty( item, "AirProtection" )), CInt( GetObjProperty( item, "EarthProtection" )))) >= 95 )
                                SendSysMessage( mobile, "There's already a stronger enchantment on "+item_desc+"." );
                                return 1;
                        endif
                144: // Planard Ward - same, Holy/NecroProtection
                        if( Max( CInt( GetObjProperty( item, "HolyProtection" )), CInt( GetObjProperty( item, "NecroProtection" ))) >= 95 )
                                SendSysMessage( mobile, "There's already a stronger enchantment on "+item_desc+"." );
                                return 1;
                        endif
                147: // Quick Healing - HealingIncrease cap, 6-tier ladder like Blood Seeking/Hardening
                        if( CInt( GetObjProperty( item, "HealingIncrease" )) >= 6 )
                                SendSysMessage( mobile, "This "+item_desc+" already have a powerful enchantment on it." );
                                return 1;
                        endif
                143: // Physical Ward - PhysicalProtection cap, 6-tier ladder like Blood Seeking/Hardening
                        if( CInt( GetObjProperty( item, "PhysicalProtection" )) >= 6 )
                                SendSysMessage( mobile, "This "+item_desc+" already have a more powerful enchantment on it." );
                                return 1;
                        endif
                131: // Advanced Theurgy - Enchanted variant cap at Stygian, its final step
                        // 2026-12-05: compared "stygian" against the stored "Stygian" (case-sensitive), so it
                        // never refused; now also refuses a weapon with no Mystical/Swift/Stygian form
                        if( RITUAL_TheurgyStage( item ) == "stygian" )
                                SendSysMessage( mobile, "This "+item_desc+" is already in its strongest form." );
                                return 1;
                        elseif( !RITUAL_TheurgyNextName( item ))
                                SendSysMessage( mobile, "This "+item_desc+" has no stronger form to take." );
                                return 1;
                        endif
        endcase

        return 0;
endfunction

// Gate 1 + Gate 2 + consequence-rung lookup, computed per-ritual so a blank
// item's first push gates low and a near-maxed item's last push gates at
// the top of the scale. Returns array{ difficulty, success_pct, rung, mana }.
// rung: 1 = Fizzle only, 2 = up to Backfire, 3 = always Catastrophic.
function GetRitualGateInfo( spell_id, item )

        if( spell_id == 136 )
                return RITUAL_CursingGateInfo( item );
        elseif( spell_id == 131 )
                return RITUAL_TheurgyGateInfo( item );
        endif

        var next_tier := RITUAL_GetNextTier( spell_id, item );
        if( next_tier >= 0 )
                case( spell_id )
                        133: // Blood Seeking
                        143: // Physical Ward
                        147: // Quick Healing
                        154: // Vital Infusion
                                return RITUAL_SteepTierGateInfo( next_tier );
                        default: // Hardening, Resilience, Elemental Ward, Planard Ward
                                return RITUAL_TierGateInfo( next_tier );
                endcase
        endif

        // Flat, non-tiered rituals - fixed risk band per ritual.
        case( spell_id )
                132: // Attunement
                134: // Consecration
                135: // Create Focus
                146: // Purification
                        return array{ 100, 98, 1, 500 };
                140: // Mana Dissimal
                141: // Mana Flux
                152: // Venom Bane
                138: // Free Movement
                145: // Protective Aura
                        return array{ 115, 90, 1, 500 };
                150: // Spell Bouncing
                151: // Spell Warding
                153: // Venom Mastery
                        return array{ 140, 27, 3, 2000 };
                142: // Perilous Theurgy - locked at a flat 10%
                148: // Racial Theurgy - locked at a flat 10%
                        return array{ 150, 10, 3, 2500 };
                default:
                        return array{ 100, 98, 1, 500 };
        endcase

endfunction

// Returns the tier (1-6) this cast would push the item to if it's one of
// the 8 reinforcement-style rituals, or -1 if spell_id isn't tier-scaled
// (Cursing is handled separately; everything else falls through to the
// flat risk-band table in GetRitualGateInfo).
function RITUAL_GetNextTier( spell_id, item )

        case( spell_id )
                133: // Blood Seeking - dmg_mod: 0/5/10/15/20/25/30
                        return ( CInt( item.dmg_mod ) / 5 ) + 1;
                139: // Hardening - ar_mod: 0/5/10/15/20/25/30 (2026-12-29, was 0..6)
                        return ( CInt( item.ar_mod ) / 5 ) + 1;
                149: // Resilience - maxhp_mod: 0/5/10/15/20/25/30
                        return ( CInt( item.maxhp_mod ) / 5 ) + 1;
                154: // Vital Infusion - str/int/dex: 0/2/4/6/8/10/12
                        var statval := CInt( GetObjProperty( item, "str" )) +
                                       CInt( GetObjProperty( item, "int" )) +
                                       CInt( GetObjProperty( item, "dex" ));
                        return ( statval / 2 ) + 1;
                147: // Quick Healing - HealingIncrease: 0/1/2/3/4/5/6, one full tier ladder like Hardening
                        return CInt( GetObjProperty( item, "HealingIncrease" )) + 1;
                143: // Physical Ward - PhysicalProtection: 0/1/2/3/4/5/6, one full tier ladder like Hardening
                        return CInt( GetObjProperty( item, "PhysicalProtection" )) + 1;
                137: // Elemental Ward - Fire/Water/Air/EarthProtection: 0/25/50/65/75/85/95
                        return RITUAL_ProtLevelToTier( Max( Max( CInt( GetObjProperty( item, "FireProtection" )), CInt( GetObjProperty( item, "WaterProtection" ))),
                                                             Max( CInt( GetObjProperty( item, "AirProtection" )), CInt( GetObjProperty( item, "EarthProtection" ))))) + 1;
                144: // Planard Ward - Holy/NecroProtection: 0/25/50/65/75/85/95
                        return RITUAL_ProtLevelToTier( Max( CInt( GetObjProperty( item, "HolyProtection" )), CInt( GetObjProperty( item, "NecroProtection" )))) + 1;
                default:
                        return -1;
        endcase

endfunction

// Maps a stored protection value (0/25/50/65/75/85/95) to its tier index
// (0-6) on the real shard scale.
function RITUAL_ProtLevelToTier( level )

        case( CInt( level ))
                95: return 6;
                85: return 5;
                75: return 4;
                65: return 3;
                50: return 2;
                25: return 1;
                default: return 0;
        endcase

endfunction

// Gate info from the tier this cast would push the item to (1-6), on the
// shared ladder used by Hardening/Resilience/Elemental Ward/Planard Ward. A
// blank item's first push (tier 1) gates low; the last push into tier 5-6
// gates at the top of the scale and can only ever be Catastrophic on a miss.
function RITUAL_TierGateInfo( next_tier )

        var difficulty, mana, success_pct, rung;

        case( next_tier )
                1: difficulty := 100; mana := 500;  success_pct := 90;
                2: difficulty := 110; mana := 800;  success_pct := 81;
                3: difficulty := 120; mana := 1150; success_pct := 74;
                4: difficulty := 130; mana := 1550; success_pct := 67;
                5: difficulty := 140; mana := 2000; success_pct := 60;
                default: difficulty := 150; mana := 2500; success_pct := 53;
        endcase

        if( next_tier >= 5 )
                rung := 3;
        elseif( next_tier >= 3 )
                rung := 2;
        else
                rung := 1;
        endif

        return array{ difficulty, success_pct, rung, mana };
endfunction

// Same Magery/mana per tier as RITUAL_TierGateInfo, but a steeper success
// curve (odds fall a flat 10% per tier instead of ~7%) - used by Blood
// Seeking, Physical Ward, Quick Healing, and Vital Infusion.
function RITUAL_SteepTierGateInfo( next_tier )

        var difficulty, mana, success_pct, rung;

        case( next_tier )
                1: difficulty := 100; mana := 500;  success_pct := 75;
                2: difficulty := 110; mana := 800;  success_pct := 65;
                3: difficulty := 120; mana := 1150; success_pct := 55;
                4: difficulty := 130; mana := 1550; success_pct := 45;
                5: difficulty := 140; mana := 2000; success_pct := 35;
                default: difficulty := 150; mana := 2500; success_pct := 25;
        endcase

        if( next_tier >= 5 )
                rung := 3;
        elseif( next_tier >= 3 )
                rung := 2;
        else
                rung := 1;
        endif

        return array{ difficulty, success_pct, rung, mana };
endfunction

// Advanced Theurgy's own 3-step curve, keyed off the item's current
// Enchanted variant rather than a numeric tier - Magery and mana stay flat
// across all 3 steps, only the risk changes, and unlike every other
// reinforcement ritual there's no safe Fizzle-only step at all.
function RITUAL_TheurgyGateInfo( item )

        case( RITUAL_TheurgyStage( item )) // 2026-12-05: was the raw, capitalised Enchanted value
                "mystical": return array{ 115, 60, 3, 500 }; // -> Swift
                "swift":    return array{ 115, 40, 3, 500 }; // -> Stygian
                default:    return array{ 115, 80, 2, 500 }; // blank -> Mystical
        endcase

endfunction

// 2026-12-05: Advanced Theurgy's stage, read without caring about case: "", "mystical", "swift" or
// "stygian". Items store "Mystical"/"Swift"/"Stygian"; the astral staves store "Mystical Astral"
// etc., so only the first word counts, and a plain "Astral"/"Psychic" staff counts as unimproved.
function RITUAL_TheurgyStage( item )

        var words := SplitWords( Lower( CStr( GetObjProperty( item, "Enchanted" ))));
        case( words[1] )
                "mystical": return "mystical";
                "swift":    return "swift";
                "stygian":  return "stygian";
        endcase

        return "";
endfunction

// 2026-12-05: the itemdesc name of the item's next Advanced Theurgy form, or "" if it has none.
// The forms are named M<Name>/S<Name>/Stygian<Name> (the throwing weapons spell it out:
// mystical<name>/swift<name>/stygian<name>). The ritual used to build "MysticalKatana" and
// "SwiftKatana", which don't exist, so a successful cast always ended "can not be improved".
function RITUAL_TheurgyNextName( item )

        var item_cfg := ReadConfigFile( ":*:itemdesc" ),
            item_name := CStr( item_cfg[item.objtype].Name );
        if( !item_name )
                return "";
        endif

        var lower_name := Lower( item_name ),
            stage := RITUAL_TheurgyStage( item ),
            candidates := array{};

        if( stage == "" )
                candidates := array{ "M"+item_name, "Mystical"+item_name };
        elseif( stage == "mystical" )
                if( SubStr( lower_name, 1, 8 ) == "mystical" )
                        item_name := SubStr( item_name, 9, Len( item_name ) - 8 );
                elseif( SubStr( lower_name, 1, 1 ) == "m" )
                        item_name := SubStr( item_name, 2, Len( item_name ) - 1 );
                else
                        return "";
                endif
                candidates := array{ "S"+item_name, "Swift"+item_name };
        elseif( stage == "swift" )
                if( SubStr( lower_name, 1, 5 ) == "swift" )
                        item_name := SubStr( item_name, 6, Len( item_name ) - 5 );
                elseif( SubStr( lower_name, 1, 1 ) == "s" )
                        item_name := SubStr( item_name, 2, Len( item_name ) - 1 );
                else
                        return "";
                endif
                candidates := array{ "Stygian"+item_name };
        else
                return "";
        endif

        foreach candidate in candidates
                if( item_name && GetObjtypeByName( candidate ))
                        return candidate;
                endif
        endforeach

        return "";
endfunction

// Cursing's difficulty scales with the target's own existing quality, not a
// cast count - it's a one-shot curse, so there's no tier ladder of its own
// to key off. Rare and Legendary both carry Catastrophic risk on a miss;
// only their odds (and cost) differ.
function RITUAL_CursingGateInfo( item )

        var is_legendary := GetObjProperty( item, "isLegendary" ),
            is_rare := GetObjProperty( item, "isRare" ) || GetObjProperty( item, "isRareProt" ),
            is_uncommon := GetObjProperty( item, "isUncommon" ) || GetObjProperty( item, "isUncommonProt" ),
            skilladv := CInt( GetObjProperty( item, "skilladvamount" ));

        if( is_legendary )
                return array{ 150, 2, 3, 2500 };
        elseif( is_rare )
                return array{ 145, 28, 3, 2250 };
        elseif( is_uncommon || skilladv > 1 )
                return array{ 125, 65, 2, 1350 };
        endif

        return array{ 115, 90, 1, 500 };
endfunction
