// 2026-12-09: the self-heal / shape-change triggers use GetMaxHP, not GetStrength (STR no longer mirrors HP)

include "include/random";

function process_combat_event(ev)

	spellattack(ev.source);

	case (ev.type)
        	SYSEVENT_DAMAGED:
			// 2026-12-15: "#NoCasting" = the clock until which a Broodkin ability keeps it from casting (broodabilities.inc)
			if ( ( GetHP(me) < (GetMaxHP(me)/2)) and !(GetObjProperty( me , "Type" ) == "Undead" ) and ReadGameClock() >= CInt( GetObjProperty( me , "#NoCasting" ) ) )
				if( MayHealItself( me ) )	// 2026-12-17 (npcboosts.inc)
					CastSpell(me,me,"gheal");
					Sleepms(500);
					if( me.poisoned )
						CastSpell(me,me,"cure");
						Sleepms(500);
						CastSpell(me,ev.source,"poison");
					endif
				endif
			endif
                        if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
				EraseObjProperty(me,"#flees");
                                flee(ev.source);
                        endif
			break;
        	default: break;
	endcase

endfunction

function spellattack(opponent)

	if (!GetObjProperty(me,"#lastbreath"))
		SetObjProperty(me,"#lastbreath",ReadGameClock() + 2);
	endif

	if (GetObjProperty(me,"#lastbreath") > ReadGameClock() )
		return;
	endif

	// 2026-12-05: one check every 2 s, no 1 s wind-up. cast_pct (template, default 50 = the old rate) is the chance the
	// spell goes off (was a fixed 2-in-3); num_casts caps spells per fight, reset in post_combat(); unset = unlimited.
	SetObjProperty(me,"#lastbreath",ReadGameClock() + 2);

	var casts_so_far := CInt(GetObjProperty(me, "#CastsThisFight"));
	if (CInt(num_casts) > 0)
		if (casts_so_far >= CInt(num_casts))
			return;
		endif
	endif

	if (RandomInt(100) < CInt(cast_pct))
		if (cast_offensive_spell(me,opponent))	// 2026-12-06: only a spell that started counts
			SetObjProperty(me, "#CastsThisFight", casts_so_far + 1);
		endif
	endif

endfunction

function in_combat_event_loop(opponent)

	spellattack(opponent);

endfunction

function prepare_for_fight(unused opponent)

	// 2026-12-06: a new fight starts with a fresh cast count (post_combat is skipped when a fight ends in a flee)
	EraseObjProperty(me, "#CastsThisFight");

	// 2026-12-06: Magic Reflection only for casters that list it (it was cast by every spell AI at every fight
	// start, whatever its spells: a circle 1-4 caster spent 14 mana on a circle 5 spell)
	if( !GetObjProperty( me , "mr") )
		if( "reflect" in NpcSpellList( me ) )
			CastSpell( me , me , "reflect" );
		endif
	endif

	DisableMainEvents();
	EnableCombatEvents();

endfunction

function post_combat()

	if( GetHP(me) < (GetMaxHP(me)/2) and !(GetObjProperty( me , "Type" ) == "Undead" ) )
		CastSpell(me,me,"gheal");
		Sleepms(500);
	endif

	DisableCombatEvents();
	EnableMainEvents();

	EraseObjProperty(me, "#CastsThisFight");	// 2026-12-05: num_casts counts per fight

	SetWarMode( 0 );
	SetOpponent( 0 );

	summons := 1;

	sleep(1);
	look_around();
  
endfunction

// 2026-12-06: a caster keeps its distance only while it can still cast: mana above a third and casts left
// under num_casts. Out of either it closes in and fights (it used to back off forever once capped).
function CasterKeepsDistance()

	if (GetMana(me) <= (GetMaxMana(me)/3))
		return 0;
	endif
	if (CInt(num_casts) > 0)
		if (CInt(GetObjProperty(me, "#CastsThisFight")) >= CInt(num_casts))
			return 0;
		endif
	endif
	return 1;

endfunction
