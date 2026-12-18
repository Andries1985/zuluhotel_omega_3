include "include/random";

function process_combat_event(ev)

	ThrowPotion(ev.source);

        if (ev.type == SYSEVENT_DAMAGED)
		if ((GetHP(me) * 100/GetMaxHP(me)) < flee_point)
			EraseObjProperty(me,"#flees");
			flee(ev.source);
		endif
        endif

endfunction

function in_combat_event_loop(opponent)

	ThrowPotion(opponent);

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

// 2026-12-17 (orc clans): CProp PotDamage sLOW-HIGH = its own damage to everyone within 2 tiles (:orcs:blast) instead of a potion, and
// CProp PotCloud i1 = a cloud of spores (:orcs:cloud). A player a scout of its clan has marked within 12 tiles comes first, every time.
function ThrowPotion(you)

	if (!GetObjProperty(me,"#lastbreath"))
		SetObjProperty(me,"#lastbreath",ReadGameClock() + 5);
	endif

	if (GetObjProperty(me,"#lastbreath") > ReadGameClock() )
		return;
	endif

	SetObjProperty(me,"#lastbreath",ReadGameClock() + 5);

	var marked := MarkedPrey();
	var goes := Random(2);
	if (marked)
		you := marked;
		goes := 1;
	endif

	if ( (distance(me,you)>2) and goes )

		var potdamage := GetObjProperty(me,"PotDamage");
		var potcloud := GetObjProperty(me,"PotCloud");
		if (potdamage or potcloud)
			if (!CheckLineOfSight(me, you))
				return;
			endif
		endif
		if (potdamage)
			var potrange := SplitWords(CStr(potdamage), "-");
			PlayMovingEffectXYZ( me.x, me.y, me.z+15, you.x, you.y, you.z, 0x0f0d, 8, 0, 0, you.realm );
			start_script( ":orcs:blast", array{ me, you.x, you.y, you.z, you.realm, CInt(potrange[1]), CInt(potrange[2]), 2, 3, "" } );
			return;
		elseif (potcloud)
			PlayMovingEffectXYZ( me.x, me.y, me.z+15, you.x, you.y, you.z, 0x0f0e, 8, 0, 0, you.realm );
			start_script( ":orcs:cloud", array{ me, you.x, you.y, you.z, you.realm, 20, 30 } );
			return;
		endif

		var potiontype := GetObjProperty(me,"ExplosionPotionType");
		if (!potiontype)
			potiontype := 0xdc09; // ExplosionPotion (Strength 3) -- default tier
		endif

		var potion := CreateItemInInventory(me.backpack, potiontype, 1);
		if (!potion)
			return;
		endif

		var where := array;
		where.+x;
		where.+y;
		where.+z;
		where.+realm;
		where.x := you.x;
		where.y := you.y;
		where.z := you.z;
		where.realm := you.realm;

		PlayMovingEffectXYZ( me.x, me.y, me.z+15, where.x, where.y, where.z, 0x0f0d, 8, 0, 0, where.realm );

		var parms := {};
		parms[1] := me;
		parms[2] := potion;
		parms[3] := where;

		start_script( ":alchemy:exploder", parms );

	endif

endfunction

// 2026-12-17: a player marked by a scout of my clan (:combat:markhit), in sight within 12 tiles, or 0
function MarkedPrey()

	var myclan := GetObjProperty(me,"Clan");
	if (!myclan)
		return 0;
	endif
	foreach prey in ListMobilesInLineOfSight(me, 12)
		if (!prey.npctemplate and !prey.dead)
			var mark := GetObjProperty(prey,"#OrcMark");
			if (TypeOf(mark) == "Array")
				if (mark[1] == myclan and ReadGameClock() <= CInt(mark[2]))
					return prey;
				endif
			endif
		endif
	endforeach
	return 0;

endfunction
