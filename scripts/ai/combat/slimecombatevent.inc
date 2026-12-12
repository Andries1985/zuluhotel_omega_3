include "include/itemutil";
include "include/random";
include "include/attributes";

function process_combat_event(ev)

	//do_damage(ev.source);

        case (ev.type)
                SYSEVENT_DAMAGED: 
			// 2026-12-11 (Slimes rework): a slime that took fire damage in the last 10 seconds cannot split
			// (damages.inc stamps "#FireHit"); the copy has half this slime's max HP and drops no loot. It still
			// cannot split again (killme) and still dies off when left alone.
			if (Random(10) == 1)
			    if ( (!cint(getobjproperty(me, "guardkill"))) and
			       (!cint(GetObjProperty(me,"killme"))) )
			      if ( ReadGameClock() - CInt(GetObjProperty(me, "#FireHit")) > 10 )
				var it := createnpcfromtemplate(me.npctemplate, me.x , me.y -1, me.z, 0, me.realm);
        			if (!it.errortext)
                			printtextabove(me, me.name + " splits when struck!");
					SetObjProperty(it,"killme",1);
					SetObjProperty(it,"noloot",1);
					// 2026-12-12: a paragon splits off half its BASE hp (ParagonPoisonHp gives
					// the pre-paragon max), not half its boosted max
					var split_hp := CInt(ParagonPoisonHp(me, GetMaxHP(me)) / 2);
					if (split_hp < 1)
						split_hp := 1;
					endif
					SetNpcVitalOverride(it, "HITS", split_hp);
					SetHP(it, split_hp);
        			endif
			      endif
        		    endif
			endif
                        if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
				EraseObjProperty(me,"#flees");
                                flee(ev.source);
                        endif
        endcase

endfunction

function in_combat_event_loop(unused opponent)

	//do_damage(opponent);
	SlimeMerge();	// 2026-12-11
        
endfunction

// 2026-12-11 (Slimes rework): two slimes of the same kind, both under half HP and standing next to each other,
// become one slime with their HP added together. Checked every 4 seconds. A real slime always absorbs a
// no-loot copy (a split or a shed slime), so the merged slime keeps its loot; between two of the same kind the
// lower serial absorbs, so two slimes never absorb each other. Paragons and pets stay out of it. The absorbed
// slime leaves no corpse.
function SlimeMerge()

	var merge_clock := ReadGameClock();
	if( merge_clock < CInt(GetObjProperty(me, "#NextMerge")) )
		return 0;
	endif
	SetObjProperty(me, "#NextMerge", merge_clock + 4);
	if( GetHP(me) * 2 >= GetMaxHP(me) )
		return 0;
	endif
	if( ParagonInfo(me) )
		return 0;
	endif

	// 2026-12-11 (review): a no-loot copy with the lower serial used to absorb a real slime, whose loot was lost
	var merge_me_copy := 0;
	if( GetObjProperty(me, "noloot") )
		merge_me_copy := 1;
	endif

	var merge_near := ListMobilesNearLocation( me.x, me.y, me.z, 1, me.realm );
	foreach merge_other in merge_near
		var merge_mine := 0;	// 1 = this slime is the one that absorbs merge_other
		if( merge_other.serial != me.serial and merge_other.npctemplate == me.npctemplate )
			var merge_other_copy := 0;
			if( GetObjProperty(merge_other, "noloot") )
				merge_other_copy := 1;
			endif
			if( merge_me_copy != merge_other_copy )
				if( !merge_me_copy )
					merge_mine := 1;
				endif
			elseif( me.serial < merge_other.serial )
				merge_mine := 1;
			endif
		endif
		if( merge_mine )
			if( merge_other.script == me.script and !merge_other.dead )
				if( GetHP(merge_other) * 2 < GetMaxHP(merge_other) )
					if( !ParagonInfo(merge_other) )
						var merge_total := CInt(GetHP(me)) + CInt(GetHP(merge_other));
						SetObjProperty(merge_other, "guardkill", 1);
						merge_other.kill(); // 2026-12-12: was ApplyRawDamage(hp+n), a no-op above 65535 hp
						SetHP(me, merge_total);
						PrintTextAbove(me, "*the slimes flow together*");
						return 1;
					endif
				endif
			endif
		endif
	endforeach
	return 0;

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

function do_damage(evsource)
/*
	if ( (distance(me, evsource) < 3 ) and (Random(40) == 1) )
	  PrintTextAbovePrivate(me , me.name + " spits acid at you!", evsource);
	  if (!HasShield(evsource))
		var dmg := Random(5) + 1;
		var things := ListEquippedItems( evsource );

		var thing := things[ cint(Random(len(things))+1) ];

		if ( CanEat(evsource, thing) )
		  PrintTextAbovePrivate(thing, "Acid damages "+ thing.desc, evsource);
		  if (dmg > thing.hp)
			dmg := thing.hp;
		  endif
		  thing.hp := thing.hp - dmg;
		  if ( (GetHP(thing) <= 0) or (GetHP(thing)>  GetMaxHP(thing)) )
			PrintTextAbovePrivate(evsource, thing.desc + " is destroyed!", evsource);
			DestroyTheItem( evsource , thing );
		  endif
		endif
	  endif
	endif
*/
endfunction

function CanEat(character, item)

	if ( ( item.objtype >= 0x2030 ) and (item.objtype <= 0x2060) )
		return 0;
	endif
	if ( (item.objtype == 0x0E75) or (item.objtype == 0x1F021 ) )
		return 0;
	endif

	if (!item.maxhp)
		return 0;
	endif

	return 1;

endfunction

function HasShield(you)

	var shield := GetEquipmentByLayer( you, LAYER_HAND2 );
	if ( (shield.objtype == 0x1bc3) or (shield.objtype == 0x1bc4) or (shield.objtype == 0x86ef) or (shield.objtype == 0x86df))
		PrintTextAbovePrivate(shield,"Your shield blocks the acid!",you);
		return 1;
	endif

	return 0;

endfunction
