// 2026-12-09: the self-heal / shape-change triggers use GetMaxHP, not GetStrength (STR no longer mirrors HP)


include "include/random";
include "ai/main/feud";	// 2026-12-15

function process_combat_event(ev)

	spellattack(ev.source);

	case (ev.type)
		SYSEVENT_DAMAGED:
			if ( (GetHP(me) < (GetMaxHP(me)/2)) and !(GetObjProperty( me , "Type" ) == "Undead" ) )
				if( MayHealItself( me ) )	// 2026-12-17 (npcboosts.inc)
					CastSpell(me,me,"gheal");
					if( me.poisoned )
						CastSpell(me,me,"cure");
					endif
				endif
			endif
                        if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
				EraseObjProperty(me,"#flees");
                                flee(ev.source);
                        endif
	endcase

endfunction

function spellattack(opponent)

	if (!GetObjProperty(me,"#lastbreath"))
		SetObjProperty(me,"#lastbreath",ReadGameClock() + 5);
	endif

	if (GetObjProperty(me,"#lastbreath") > ReadGameClock() )
		return;
	endif

	if (Random(2)==1)
		sleep(1);
		cast_offensive_spell(me,opponent);
	endif

	SetObjProperty(me,"#lastbreath",ReadGameClock() + 5);

	foreach myfriend in listmobilesnearlocation(me.x, me.y, me.z, HALT_THRESHOLD, me.realm)
		if (myfriend.npctemplate and myfriend.script != "tamed" && !GetObjProperty(myfriend, "NPCAttack") )
			if( !IsFeudRival( myfriend ) )	// 2026-12-15: no healing for the other side
				healerstuff(myfriend);
			endif
		endif
	endforeach

endfunction

function in_combat_event_loop(opponent)

	spellattack(opponent);

endfunction       

function prepare_for_fight(unused opponent)

	if( !GetObjProperty( me , "mr" ) )
		if( "reflect" in NpcSpellList( me ) )	// 2026-12-06: only casters that list it
			CastSpell( me , me , "reflect" );
		endif
	endif

	DisableMainEvents();
	EnableCombatEvents();

endfunction

function post_combat()

	DisableCombatEvents();
	EnableMainEvents();

	SetWarMode( 0 );
	SetOpponent( 0 );

	num_casts := 2;

	sleep(1);
	look_around();

endfunction


function HealerStuff(mobile)

if (!mobile.npctemplate or mobile.npctemplate["guard"] or mobile.script == "tamed")
        return;
endif
   
	if( (mobile.poisoned) and (CheckLineOfSight(me,mobile)) )
		TurnToward(mobile);
		CastSpell(me,mobile,"cure");
	elseif( (GetHP(mobile) < (GetMaxHP(mobile)/2)) and (CheckLineOfSight(me,mobile))  )
		// 2026-12-18: the healer is in its own friend list; healing itself here skipped the 10 s self-heal limit (healed every 5 s)
		if( mobile.serial == me.serial )
			if( !MayHealItself( me ) )
				return;
			endif
		endif
		TurnToward(mobile);
		CastSpell(me,mobile,"gheal");
	endif
    
endfunction
