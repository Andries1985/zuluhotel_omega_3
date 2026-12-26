// killpcsloopcore.inc -- 2026-12-24: the main loop of the monsters, from killpcsloop.inc and chaoskillpcsloop.inc (two copies that
// had drifted apart). Include one of those two, never this file: they set LOOP_CALM_IN_SAFE_AREA.

include "include/paragonread";	// 2026-12-11: ParagonAggroRange -- a paragon notices players from further away
include "ai/main/npcinfo";
include "include/client";
include "include/areas";
include "include/attributes";
include "include/npcboosts";
include "ai/main/feud";	// 2026-12-15: CProp Feud, rival sides fight on sight
include "ai/combat/npcabilities";	// 2026-12-11: NpcAbilityIdleTick (devour corpses, swallow items, lesser copies)

function main_AI_loop()
	var ev;
	var wanders := 60;


	EnableMainEvents();
    

    	look_around();

	var mydestx := 0;
	var mydesty := 0;
	var steps := 0;

	while (1)

		var hiders := ListMobilesNearLocationEx( me.x , me.y , me.z , ParagonAggroRange( me, HALT_THRESHOLD ) , LISTEX_FLAG_HIDDEN, me.realm );
		if( LOOP_CALM_IN_SAFE_AREA )
			if( IsInSafeArea(me) )
				hiders := {};
			endif
		endif
		if(Len(hiders))
			foreach mobile in hiders
				if( CInt( GetObjProperty( mobile, "ResProtection" ) ) >= ReadGameClock() )
					continue;	// 2026-12-21 (review): just resurrected, as in SYSEVENT_ENTEREDAREA below
				endif
				var hiding := GetEffectiveSkill( mobile , SKILLID_HIDING );
				if( !mobile.npctemplate or mobile.script == "tamed" || GetObjProperty(mobile, "NPCAttack"))
					if( CheckSkill( me , SKILLID_DETECTINGHIDDEN , CInt(hiding) , CInt(hiding*20) ) )
						mobile.hidden := 0;
						PrintTextAbovePrivate( mobile , "You have been discovered!" , mobile );
						Fight( mobile );
						break;
					endif
				endif
			endforeach
		endif

		if(!GetObjProperty(me, "lbc") || GetObjProperty(me, "lbc") < ReadGameClock())
			SetObjProperty(me, "lbc", ReadGameClock()+5);
			checkmymod(me);
		endif

		NpcAbilityIdleTick();	// 2026-12-11: abilities a template switches on with a CProp (npcabilities.inc)

		if (mydestx != 0)
			WalkTowardLocation(mydestx, mydesty);
			if ( (me.x == mydestx and me.y == mydesty) or ( steps > 10 ) )
				mydestx := 0;
			endif
		else
			wander();
			wanders := wanders + 1;
		endif

		if (wanders > 60)
			wanders :=0;
			ev := sleepmode();
		else
			ev := os::wait_for_event( 2 );
		endif

		if (ev)
			repeat
				if( LOOP_CALM_IN_SAFE_AREA )
					if( ev.type == SYSEVENT_ENTEREDAREA )
						if( IsInSafeArea(me) )
							ev.type := 0;	// nobody it needs to look at
						endif
					endif
				endif
				case (ev.type)
					SYSEVENT_ENTEREDAREA:
							if ((!ev.source.npctemplate) or (ev.source.script == "tamed") || GetObjProperty(ev.source, "NPCAttack"))
								var resProt := GetObjProperty(ev.source, "ResProtection");
								if(resProt)
									if(resProt < readgameclock())
										Fight( ev.source );
									endif
								else
										Fight( ev.source );
								endif
							elseif( FeudMayAttack( ev.source, HALT_THRESHOLD ) )	// 2026-12-15: a rival came close
								Fight( ev.source );
						    endif
					EVID_ALL_ATTACK_CMD:
						    Fight( ev.source );
					SYSEVENT_ENGAGED:
					SYSEVENT_DAMAGED:
						if( LOOP_CALM_IN_SAFE_AREA )
							if (ev.source)
								get_help( ev.source );
								fight(ev.source);
							endif
						else
							if(!IsInSafeArea(me))
								if (ev.source)
									get_help( ev.source );
									fight(ev.source);
								endif
							endif
						endif
					EVID_ALL_FOLLOW_CMD:
						mydestx := ev.x;
						mydesty := ev.y;
						steps := 0;
						drop_anchor(me);
						WalkTowardLocation(mydestx, mydesty);
				endcase
			until (!(ev := os::wait_for_event(2)));
		endif

	endwhile

endfunction

function look_around()
	foreach critter in ListMobilesInLineOfSight( me, ParagonAggroRange( me, HALT_THRESHOLD ) )
		if( CInt( GetObjProperty( critter, "ResProtection" ) ) >= ReadGameClock() )
			continue;	// 2026-12-21 (review): just resurrected, left alone for now; only SYSEVENT_ENTEREDAREA looked at this
		endif
		if (!critter.npctemplate or critter.script == "tamed"|| GetObjProperty(critter, "NPCAttack"))
			Fight( critter );
		elseif( FeudMayAttack( critter, HALT_THRESHOLD ) )	// 2026-12-15
			Fight( critter );
		endif
	endforeach

	var hiders := ListMobilesNearLocationEx( me.x , me.y , me.z , ParagonAggroRange( me, HALT_THRESHOLD ) , LISTEX_FLAG_HIDDEN, me.realm );
	if( len(hiders) )
		foreach mobile in hiders
			if( CInt( GetObjProperty( mobile, "ResProtection" ) ) >= ReadGameClock() )
				continue;	// 2026-12-21 (review): just resurrected
			endif
			var hiding := GetEffectiveSkill( mobile , SKILLID_HIDING );
			if( !mobile.npctemplate or mobile.script == "tamed"|| GetObjProperty(mobile, "NPCAttack"))
				if( CheckSkill( me , SKILLID_DETECTINGHIDDEN , CInt(hiding) , Cint(hiding*20) ) )
					mobile.hidden := 0;
					PrintTextAbovePrivate( mobile , "You have been discovered!" , mobile );
					Fight( mobile );
					break;
				endif
			endif
		endforeach
	endif

endfunction

function EnableMainEvents()

	DisableEvents( SYSEVENT_SPEECH + SYSEVENT_LEFTAREA + SYSEVENT_DISENGAGED + SYSEVENT_OPPONENT_MOVED );
	EnableEvents( SYSEVENT_ENGAGED + SYSEVENT_DAMAGED + SYSEVENT_ENTEREDAREA, ParagonAggroRange( me, HALT_THRESHOLD ) );

endfunction

function DisableMainEvents()

	DisableEvents( SYSEVENT_ENGAGED + SYSEVENT_DAMAGED + SYSEVENT_ENTEREDAREA);

endfunction

function get_help( opponent )

	var inev;
	var ev Array;
	ev.+type := EVID_ALL_ATTACK_CMD;
	ev.+source := opponent;

	foreach critter in ListMobilesNearLocation( me.x, me.y, me.z, 4, me.realm )
		if ( (critter.npctemplate) and (critter.script != "tamed" && !GetObjProperty(critter, "NPCAttack")) and (!critter.warmode) and
		     (critter.serial != me.serial) )
			if( FeudWillHelp( critter, opponent ) )	// 2026-12-15: rivals are not called, nor bystanders into a feud
				SendEvent(critter, ev);
			endif
		endif
		inev := wait_for_event(0);
		if (inev.type == EVID_ALL_ATTACK_CMD)
			return;
		endif
	endforeach

endfunction
