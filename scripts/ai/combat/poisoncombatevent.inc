include "include/dotempmods";
include "include/random";
include "include/attributes";

function process_combat_event(ev)

	DoPoison(ev.source);

        if (ev.type == SYSEVENT_DAMAGED)
		if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
			EraseObjProperty(me,"#flees");
			flee(ev.source);
		endif
        endif

endfunction

function in_combat_event_loop(opponent)

	DoPoison(opponent);

endfunction

function post_combat()

	DisableCombatEvents();
	EnableMainEvents();

	SetWarMode( 0 );
	SetOpponent( 0 );

	sleep(1);
	look_around();

endfunction

function prepare_for_fight(unused opponent)

	DisableMainEvents();
	EnableCombatEvents();

endfunction

function DoPoison(you)

	if (!GetObjProperty(me,"#lastbreath"))
		SetObjProperty(me,"#lastbreath",ReadGameClock() + 10);
	endif

	if (GetObjProperty(me,"#lastbreath") > ReadGameClock() )
		return;
	endif

	SetObjProperty(me,"#lastbreath",ReadGameClock() + 10);

	if ( (distance(me,you)<2) and (Random(4)==1) )

		// 2026-12-11 (paragons): sized by the HP it had before its paragon bonus, plus the layer's poison level (paragonread, via dotempmods)
		var plvl := Random(ParagonPoisonHp(me, GetMAXhp(me))/40)+1 + ParagonPoisonBonus(me);
		// 2026-12-11 (Slimes): CProp PoisonCloud iN fixes the cloud's level; the max HP / 40 formula is far too strong
		// on reworked HP pools (Bulbous Putrification 4, Mound of Maggots 6)
		var cloud_level := CInt(GetObjProperty(me, "PoisonCloud"));
		if (cloud_level > 0)
			plvl := cloud_level + ParagonPoisonBonus(me);
		endif
		SetPoison(you,plvl,"You have been poisoned by " + me.name);

	endif

endfunction
