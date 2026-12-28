include "include/spelldata";
include "include/random";
include "include/attributes";
include "include/dragonbreath";

function process_combat_event(ev)

	spellattack(ev.source);
        if (ev.type == SYSEVENT_DAMAGED)
		if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
			EraseObjProperty(me,"#flees");
			flee(ev.source);
		endif
        endif

endfunction

function spellattack(unused opponent);

        cast_meteor(me);

endfunction

function in_combat_event_loop(opponent)

	spellattack(opponent);
         
endfunction

function prepare_for_fight(unused opponent)

	DisableMainEvents();
	EnableCombatEvents();

endfunction

function post_combat()

	DisableCombatEvents();
	EnableMainEvents();

	SetWarMode( 0 );
	SetOpponent( 0 );

	sleep(1);
	look_around();

endfunction


function cast_meteor( caster )

	var nextbreath := GetObjProperty(me,"#lastbreath");

	if ( (nextbreath) and (nextbreath > ReadGameClock() ) )
		return;
	endif

	SetObjProperty(me,"#lastbreath",ReadGameClock() + cint(Random(10)+10) );

	var targets := ListMobilesNearLocation(me.x, me.y, me.z, 4, me.realm);
	PerformAction(me, 0x0c);

	// 2026-12-11 (paragons): breath follows current HP, so a paragon's bigger HP pool would multiply it. It breathes
	// as its normal self would at the same share of health, times the layer's damage number (paragonread, via damages.inc).
	var dmg := BreathDamage( me, ParagonBreathHp( me, GetHP(me) ), 30 ) + RandomDiceStr("1d15");
	var breath := BreathElement( me );	// 2026-12-22: each brood breathes its own element
	dmg := CInt( dmg * ParagonDamageTotal( me ) );
		
	foreach mobile in targets
		if ( (mobile) and (!mobile.npctemplate or mobile.script == "tamed" || GetObjProperty(mobile, "NPCAttack")) and (!mobile.cmdlevel))
			if(CheckLineOfSight( mobile, caster ))
				PlayMovingEffectEx( caster, mobile, MOVING_EFFECT_FIREBALL, 10, 1, breath[2], 0, 0, 1 );
				ApplyElementalDamage( caster, mobile, 6, dmg, breath[1] );
			endif
		endif
	endforeach

endfunction
