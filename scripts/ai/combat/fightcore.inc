// fightcore.inc -- 2026-12-24: the fight every monster uses, from fight.inc and chaosfight.inc (two copies that had drifted apart).
// Include one of those two, never this file: they set FIGHT_LOOKS_AGAIN.


include "include/random";
include "include/npcboosts";
include "ai/main/npcinfo";
include "include/attributes";
include "ai/main/feud";	// 2026-12-15: FeudFriend
include "ai/combat/heldtarget";	// 2026-12-17: HeldTarget
include "ai/combat/npcabilities";	// 2026-12-11: CProp-driven abilities (acid spit, pools, devour ...), see the file

function Fight( opponent )

	// 2026-12-17: held by a taunt: whatever started this fight, it goes for that player (heldtarget.inc)
	var hit_by;
	var held := HeldTarget();
	if (held)
		if (FeudFriend( held ))
			held := 0;
		endif
	endif
	if (held)
		opponent := held;
	endif

	if ((opponent.cmdlevel > 0) or (opponent.serial == me.serial))
        	setwarmode(0);
        	opponent := 0;
		return;
	endif

	// 2026-10-29: nothing to fight: return before post_combat(). Otherwise look_around() picks the same ghost
	// again a second later, one call deeper each time, until the core kills the AI script. Leave war mode as
	// post_combat() would; the events are only switched by prepare_for_fight() below (ZH2.5 1.1.5 port)
	if (opponent.dead or opponent.hidden or opponent.concealed)
		SetWarMode(0);
		SetOpponent(0);
		return;
	endif

	if (opponent.npctemplate == "humuc")
        	setwarmode(0);
        	opponent := 0;
		return;
	endif

	// 2026-12-15: a friend of my side in the Broodkin wars is left alone (feud.inc). Like the returns above: no post_combat()
	if (FeudFriend( opponent ))
		SetWarMode(0);
		SetOpponent(0);
		return;
	endif

	// 2026-12-24: every new target nests three calls deeper (Fight, post_combat, look_around) and the engine ends a script at 100:
	// the monster then stood there without a mind until a restart. Start afresh in time, as flee() does
	if (GetProcess().call_depth > 60)
		SetObjProperty( me, "#QuickStart", ReadGameClock() );
		RestartScript( me );
		return;
	endif

	var oldprio := set_priority(50);

	SetOpponent( opponent );
    	prepare_for_fight( opponent );
	turntoward( opponent );
	PlayAngerSound( me );	// 2026-12-06: template AngerSound, if set (npcinfo.inc)

	if ( GetObjProperty( me, "keywordbattlecry") )
		Say ( GetObjProperty( me, "keywordbattlecry") );
	endif

	var loops := 0;
	var steps := 0;
    	var ev;
	var waittime := 0;
	var randomruns := 0;
	var oldx := opponent.x;
	var oldy := opponent.y;
	var oldd := distance(me,opponent);
	var cd;

	var wasmoving:=1;
	var newtarget;	// 2026-12-17
    while ( (opponent) and not 
	    (opponent.dead or opponent.hidden or opponent.concealed) and 
	    (distance(me,opponent) < 20) ) 

		if(!GetObjProperty(me, "lbc") || GetObjProperty(me, "lbc") < ReadGameClock())
			SetObjProperty(me, "lbc", ReadGameClock()+5);
			checkmymod(me);
		endif

		// 2026-12-24: the only thing chaosfight.inc did differently
		if (FIGHT_LOOKS_AGAIN)
			if (Random(50) == 1 and !HeldTarget())	// 2026-12-17: not under a taunt
				PeaceMade();
				look_around();
				return;
			endif
		endif

	cd := CloseDistance( opponent );
	if( !opponent )
		break;		// 2026-12-22: it was gone after the step (killed, logged out): the loop ends as it did, without a console error
	endif
	if( cd == 0 )
		if( GargFlight( opponent ) )	// 2026-12-22: CProp Flies: it takes wing when its target is far off or out of reach (gargoyleabilities.inc)
			loops := 0;
			steps := 0;
			randomruns := 0;
		endif
		if( !opponent )
			break;
		endif
	endif
	case (cd)
	0:
		//Closedistance returned 0, which means the mob needs to move
		wasmoving := 1;
		loops := loops + 1;
		steps := steps + 1;
		waittime := 0;
		if ( ( oldx >= (opponent.x-1) and (oldx <= opponent.x+1)) and 
		     ( oldy >= (opponent.y-1) and (oldy <= opponent.y+1)) and (oldd > 1) )
			//our opponent hasn't moved much but we did, so:
			if ( (steps > 4) and (oldd <= distance(me,opponent)) )
				//after 4 steps we're not closing in, so lets do something else:
				randomruns := randomruns + 1;
				if ( runrandom(opponent, randomruns) )
					PeaceMade();
					return;
				endif
				oldd := distance(me,opponent);
				steps := 0;
				if ( randomruns > 5 )
					//screw it, we can't get to him
					flee(opponent);
				endif
			else
				//if we're closing in, lets reset the distance and steps
				if ( distance(me,opponent) < oldd )
					steps := 0;
					oldd := distance(me, opponent);
				endif
			endif
		else
			//we moved, but so did our opponent, so lets chase him longer:
			oldx := opponent.x;
			oldy := opponent.y;
			steps := 0;
			if ( loops > 50 )
				//screw it, we can't catch him
				flee(opponent);
			endif
		endif
	1:
		//Closedistance returned 1, which means the mob doesn't need to move
		//unless he can't see his opponent
		if (wasmoving) TurnToward(opponent); endif
		wasmoving := 0;

		steps := 0;
		randomruns := 0;
		if ( CheckLineOfSight(me,opponent) )
			loops := 0;
			waittime := 1;
			EraseObjProperty(me,"#flees");
		else
			loops := loops +1;
			waittime := 1;
			RunTowardLocation(me.x+(Random(3)-1), me.y+(Random(3)-1));
		endif			
	2:
		//closedistance returned 2, which means the mob was peacemade:
		PeaceMade();
		return;
	3:
		//closedistance returned 3, which means the mob is running away
		loops := 0;//closedistance maintains its own runaway counter
		steps := 0;
		randomruns := 0;
		waittime := 0;
		wasmoving := 1;
	endcase

	// 2026-12-17: a taunt holds it to one player (heldtarget.inc)
	held := HeldTarget();
	if (held)
		if (FeudFriend( held ))
			held := 0;
		endif
	endif
	if (held)
		if (held.serial != opponent.serial)
			opponent := held;
			SetOpponent(opponent);
			turntoward(opponent);
			oldx := opponent.x;
			oldy := opponent.y;
			oldd := distance(me,opponent);
			loops := 0;
			steps := 0;
			wasmoving := 1;
		endif
	endif

	in_combat_event_loop(opponent);
	NpcAbilityCombatTick(opponent);	// 2026-12-11: abilities a template switches on with a CProp (npcabilities.inc)
	if (!opponent)
		break;	// 2026-12-17: it logged out while an ability was running
	endif
	if (!me.opponent)
		SetOpponent(opponent);	// 2026-12-22 (review): an ability took its target (a charge broken off by a paralyse): it goes on hitting
	endif
	newtarget := NpcAbilNewTarget(opponent);	// 2026-12-17: an ability or an order picked somebody else (orcabilities.inc)
	if (newtarget and !held)
		opponent := newtarget;
		SetOpponent(opponent);
		turntoward(opponent);
		oldx := opponent.x;
		oldy := opponent.y;
		oldd := distance(me,opponent);
		loops := 0;
		steps := 0;
		wasmoving := 1;
	endif

	ev := wait_for_event( waittime );
	case (ev.type)
		SYSEVENT_DAMAGED:
		SYSEVENT_ENGAGED:
			if (ev.source)
			  hit_by := ev.source;	// 2026-12-17: under a taunt its answer to a hit (a spell) goes to the taunter
			  if (held)
				ev.source := held;
			  endif
			  process_combat_event(ev);
			  ev.source := hit_by;
			  if (ev.type == SYSEVENT_DAMAGED)
				NpcAbilityDamaged(ev);	// 2026-12-11: abilities that answer a hit (npcabilities.inc)
			  endif
			  if (Random(6)==1 and !NpcAbilHoldsTarget() and !held)	// 2026-12-17: not in the middle of a duel or under a taunt
				if ((!ev.source.npctemplate) or ev.source.script == "tamed" || GetObjProperty(ev.source, "NPCAttack") )
					opponent := ev.source;
			  		SetOpponent( opponent );
					turntoward( opponent );
				endif
			  endif
			endif
                EVID_PEACEMADE:
			EraseObjProperty(me, "#HeldBy");	// 2026-12-17
			PeaceMade();
			return;
	endcase

    endwhile

    post_combat();
      
endfunction

function EnableCombatEvents()

    // 2026-12-17: EVID_PEACEMADE was added in here; its bits (0x206) overlap the other two, so the sum switched SYSEVENT_DAMAGED
    // off and no monster noticed being hit while it fought. Our own EVID_ events arrive without being switched on
    EnableEvents( SYSEVENT_ENGAGED + SYSEVENT_DAMAGED );

endfunction

function DisableCombatEvents()

    DisableEvents( SYSEVENT_ENGAGED + SYSEVENT_DAMAGED );

endfunction

function flee(opponent)

	// 2026-12-17: at low health it runs away once, then fights to the end (flee_point stays 0, ParagonFleePoint). Also no longer
	// erases "killme" here: a split slime that ran off could split again and never died off
	if ( (GetHP(me) * 100/GetMaxHP(me)) < flee_point )
		if ( !me.frozen and !me.paralyzed )
			SetObjProperty(me,"#HasFled",1);
			flee_point := 0;
		endif
	endif

	if ( (me.script == "immobile") or (me.script == "immobilespell") or (me.frozen) or (me.paralyzed) )
		sleep(1);
		return;
	endif

	var numflees := getobjproperty(me,"#flees");

	if (numflees)
		if ( numflees > 10 )
			// MoveCharacterToLocation(me,5288,1176,0,MOVECHAR_FORCELOCATION);
			//RevokePrivilege( me, "invul" );
			//SetObjProperty(me,"guardkill",1);
			//damage( me, me.maxhp + 3 );
			numflees := 0;	// 2026-12-06: reset; the old EraseObjProperty here was undone by the SetObjProperty below
		else
			numflees := numflees + 1;
		endif
	else
		numflees := 1;
	endif

	setobjproperty(me,"#flees",numflees);

	var runs := 0;
	var ev, sleepdelay;

	while ( (distance(me, opponent) < 10) and (runs < 25) )

		if(!GetObjProperty(me, "lbc") || GetObjProperty(me, "lbc") < ReadGameClock())
			SetObjProperty(me, "lbc", ReadGameClock()+5);
			checkmymod(me);
		endif

	var sleepdelay := GetNpcMoveDelay(me);	// 2026-09-30: MoveSpeed template field / instance override / Dex default (attributes.inc)
		WalkAwayFrom(opponent);
		Sleepms(sleepdelay);

		in_combat_event_loop(opponent);
		runs := runs +1;
		ev := wait_for_event(0);
		if (ev.type == SYSEVENT_DAMAGED)
			process_combat_event(ev);
		endif
	endwhile

	SetObjProperty( me, "#QuickStart", ReadGameClock() );	// 2026-12-21 (review): the setup is done already, a short start will do (ai/setup/modsetup.inc)
	RestartScript( me );

endfunction

function runrandom(opponent, numruns := 2)

	if ( (me.script == "immobile") or (me.script == "immobilespell") )
		sleep(1);
		return 0;
	endif

	if ( !opponent )
		return 0;	// 2026-12-23: the opponent died or left, there is nobody to run around
	endif

	var stepstotake := (numruns)+4;

	var tox := me.x;
	var toy := me.y;

	var highx := tox - opponent.x;
	if ( highx < 0 ) highx := 0 - highx; endif
	var highy := toy - opponent.y;
	if ( highy < 0 ) highy := 0 - highy; endif

	case ( highy > highx )
	0:	//run along the x access
		case ( Random(2) )
		0:	//to the right
			toy := (me.y - stepstotake);
			if (Random(2)) tox := opponent.x; endif //to his x
		1:	//to the left
			toy := (me.y + stepstotake);
			if (Random(2)) tox := opponent.x; endif //to his x
		endcase
	1:
		//run along the y access
		case( Random(2) )
		0:	//to the right
			tox := (me.x - stepstotake);
			if (Random(2)) toy := opponent.y; endif //to his y
		1:	//to the left
			tox := (me.x + stepstotake);
			if (Random(2)) toy := opponent.y; endif //to his y
		endcase
	endcase

	var runs := 0;
	var ev;
	while ( (distance(me, opponent) > 1) and (runs <= stepstotake) )

		if(!GetObjProperty(me, "lbc") || GetObjProperty(me, "lbc") < ReadGameClock())
			SetObjProperty(me, "lbc", ReadGameClock()+5);
			checkmymod(me);
		endif
		WalkTowardLocation( tox, toy );
		in_combat_event_loop(opponent);
		runs := runs +1;
		ev := wait_for_event(0);
		if (ev)
			case (ev.type)
			EVID_PEACEMADE:
				EraseObjProperty(me, "#HeldBy");	// 2026-12-17
				return 1;
			SYSEVENT_DAMAGED:
				process_combat_event(ev);
				if (ev.source.serial == opponent.serial)
					flee(opponent);
				endif
			endcase
		endif
		if ( (me.x == tox) and (me.y == toy) )
			return 0;
		endif
	endwhile

	return 0;

endfunction

function PeaceMade()

	SetWarMode( 0 );
	SetOpponent( 0 );
	sleep(1);
	DisableCombatEvents();
	EnableMainEvents();
	// EraseObjProperty(me,"#fighttime");

endfunction