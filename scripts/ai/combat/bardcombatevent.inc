include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
// 2026-12-06: combat events for the bard AI (scripts/ai/bardkillpcs.src), from the Ratman bards plan.
// A bard sings from its template's "song" lines on its own timer (song_pct, song_delay, num_songs), picking by
// priority from the songs it has: cure, heal, missing buffs, control, damage. Songs cost stamina (npcsongs.cfg)
// and it never sings below the reserve. If it has Provocation it also rallies idle monsters onto its target;
// with Peacemaking it also dazzles players next to it (drops their war mode). Needs include/bard,
// include/dotempmods (CanMod, NpcSmartBoost, NpcSmartAoE) and include/attributes.

function process_combat_event(ev)

	if (ev.type == SYSEVENT_DAMAGED)
		if ((GetHP(me) * 100 / GetMaxHP(me)) < flee_point)
			EraseObjProperty(me, "#flees");
			flee(ev.source);
		endif
	endif

endfunction

function in_combat_event_loop(opponent)

	BardSongCheck(opponent);
	BardRally(opponent);
	BardDazzle();

endfunction

function prepare_for_fight(unused opponent)

	// 2026-12-06: a new fight starts with a fresh song count (post_combat is skipped when a fight ends in a flee)
	EraseObjProperty(me, "#SongsThisFight");
	DisableMainEvents();
	EnableCombatEvents();

endfunction

function post_combat()

	EraseObjProperty(me, "#SongsThisFight");
	DisableCombatEvents();
	EnableMainEvents();
	SetWarMode(0);
	SetOpponent(0);
	sleep(1);
	look_around();

endfunction

// ---------- songs ----------

// Song circle from songbook/spells.cfg: 25 light, 26 middle, 27 heavy (sets the stamina cost).
function BardSongCircle(song_name)

	case (Lower(song_name))
		"songoflight":
		"songofhaste":
		"songofdefense":
		"songofglory":
			return 25;
		"songofsirens":
		"songofearth":
		"songofair":
		"songoffire":
		"songofwater":
			return 27;
	endcase
	return 26;

endfunction

function BardKnowsSong(song_name)

	return (Lower(song_name) in bard_songs);

endfunction

// Can it afford this song right now and still keep its stamina reserve?
function BardCanAfford(song_name)

	var song_cost := NpcSongStamina(BardSongCircle(song_name));
	var song_reserve := CInt(NpcSongSetting("StaminaReserve", 10));
	return (GetStamina(me) - song_cost >= song_reserve);

endfunction

// Used by CloseDistance: it hovers while it still has a song it can pay for and songs left this fight.
function BardCanSing()

	if (!bard_songs.size())
		return 0;
	endif
	if (num_songs > 0)
		if (CInt(GetObjProperty(me, "#SongsThisFight")) >= num_songs)
			return 0;
		endif
	endif
	// 2026-12-06: the last song check found nothing worth singing (every buff still running, nothing to
	// heal...): fight instead of hovering until the next check (was: a buff-only bard hovered forever)
	if (CInt(GetObjProperty(me, "#NoSongWanted")) > ReadGameClock())
		return 0;
	endif
	foreach song_name in bard_songs
		if (BardCanAfford(song_name))
			return 1;
		endif
	endforeach
	return 0;

endfunction

// Does any of these mobiles still have room for this buff (the song itself refuses a second one)?
function BardBuffWanted(song_allies, song_stats)

	foreach song_ally in song_allies
		foreach song_stat in song_stats
			if (CanMod(song_ally, song_stat))
				if (CanModNoConflict(song_ally, song_stat))
					return 1;
				endif
			endif
		endforeach
	endforeach
	return 0;

endfunction

// Glory also needs no Earth Blessing or polymorph on the target (songofglory.src checks all, ebless and poly).
function BardGloryWanted(song_allies)

	foreach song_ally in song_allies
		if (CanMod(song_ally, "all"))
			if (CanMod(song_ally, "ebless"))
				if (CanMod(song_ally, "poly"))
					if (CanModNoConflict(song_ally, "all"))
						return 1;
					endif
				endif
			endif
		endif
	endforeach
	return 0;

endfunction

// Pick the song this check, by priority, from the songs it knows. Returns "" if nothing is worth singing.
function BardPickSong(song_allies, song_enemies)

	var song_picks := array{};

	// 1. cure
	foreach song_ally in song_allies
		if (song_ally.poisoned)
			song_picks.append("songofremedy");
			break;
		endif
	endforeach
	// 2. heal anyone at half HP or less; cloak the bard itself when it is nearly dead
	foreach song_ally in song_allies
		if (GetHP(song_ally) * 2 <= GetMaxHP(song_ally))
			song_picks.append("songoflife");
			break;
		endif
	endforeach
	if (GetHP(me) * 4 <= GetMaxHP(me))
		song_picks.append("songofcloaking");
	endif
	// 3. buffs nobody nearby has yet
	if (BardBuffWanted(song_allies, array{"dex", "str", "int"}))
		song_picks.append("songofhaste");
	endif
	if (BardGloryWanted(song_allies))
		song_picks.append("songofglory");
	endif
	if (BardBuffWanted(song_allies, array{"ar"}))
		song_picks.append("songofdefense");
	endif
	// 4. control
	if (song_enemies.size())
		var song_adjacent := 0;
		var song_buffed := 0;
		var song_pets := 0;
		var song_undead := 0;
		var song_dismiss := CInt(NpcSongSkill(GetAttribute(me, ATTRIBUTEID_PEACEMAKING)) / 25) + CInt(GetNpcBardLevel(GetAttribute(me, ATTRIBUTEID_MUSICIANSHIP)) / 3);
		foreach song_enemy in song_enemies
			var song_dist := Distance(me, song_enemy);
			if (song_dist <= 1)
				song_adjacent := 1;
			endif
			if (song_dist <= song_dismiss)
				if (GetObjProperty(song_enemy, "#mods"))
					song_buffed := 1;
				endif
			endif
			if (song_enemy.isa(POLCLASS_NPC))
				song_pets := 1;
			endif
			if (GetObjProperty(song_enemy, "Type") == "Undead")
				song_undead := 1;
			endif
		endforeach
		if (song_enemies.size() >= 2 || song_adjacent)
			song_picks.append("songofsirens");
		endif
		if (song_buffed)
			song_picks.append("songofdismissal");
		endif
		if (song_pets)
			song_picks.append("songoffright");
		endif
		if (song_undead)
			song_picks.append("songofsalvation");
		endif
		// 5. damage: one of its damage songs at random
		var song_damage := array{};
		var song_damage_all := array{"songoffire", "songofwater", "songofair", "songofearth"};
		foreach song_name in song_damage_all
			if (BardKnowsSong(song_name))
				if (BardCanAfford(song_name))
					song_damage.append(song_name);
				endif
			endif
		endforeach
		if (song_damage.size())
			song_picks.append(song_damage[RandomInt(song_damage.size()) + 1]);
		endif
	endif

	// the first one it knows and can pay for
	foreach song_name in song_picks
		if (BardKnowsSong(song_name))
			if (BardCanAfford(song_name))
				return song_name;
			endif
		endif
	endforeach
	return "";

endfunction

function BardSongCheck(opponent)

	if (!bard_songs.size())
		return;
	endif
	if (CInt(GetObjProperty(me, "#NextSong")) > ReadGameClock())
		return;
	endif
	SetObjProperty(me, "#NextSong", ReadGameClock() + song_delay);

	var songs_sung := CInt(GetObjProperty(me, "#SongsThisFight"));
	if (num_songs > 0)
		if (songs_sung >= num_songs)
			return;
		endif
	endif
	if (GetObjProperty(me, "#Casting"))
		return;	// still singing the last one
	endif
	if (RandomInt(100) >= song_pct)
		return;
	endif

	var song_reach := SongReach(GetNpcBardLevel(GetAttribute(me, ATTRIBUTEID_MUSICIANSHIP)), 1);
	var song_near := ListMobilesInLineOfSight(me, song_reach);
	var song_allies := NpcSmartBoost(me, song_near);
	var song_self := 0;
	foreach song_ally in song_allies
		if (song_ally.serial == me.serial)
			song_self := 1;
		endif
	endforeach
	if (!song_self)
		song_allies.append(me);
	endif
	var song_enemies := NpcSmartAoE(me, song_near);

	var song_name := BardPickSong(song_allies, song_enemies);
	if (!song_name)
		SetObjProperty(me, "#NoSongWanted", ReadGameClock() + song_delay);	// 2026-12-06: BardCanSing lets it fight until the next check
		return;
	endif
	EraseObjProperty(me, "#NoSongWanted");

	SetStamina(me, GetStamina(me) - NpcSongStamina(BardSongCircle(song_name)));
	SetObjProperty(me, "#SongsThisFight", songs_sung + 1);
	var song_parms := array{"#MOB", me, opponent};
	start_script(":songbook:" + Lower(song_name), song_parms);
	CLogCast(me, opponent, Lower(song_name));	// 2026-12-06: .combatlog (CAST line per song)

endfunction

// ---------- rally (Provocation) ----------

// Every 15 s in a fight, one idle monster within song reach is set on the bard's target. Chance =
// Provocation - that monster's template "provoke" difficulty + 50, between 10 and 95. Bosses never answer.
function BardRally(opponent)

	var rally_prov := GetAttribute(me, ATTRIBUTEID_PROVOCATION);
	if (rally_prov <= 0)
		return;
	endif
	if (CInt(GetObjProperty(me, "#NextRally")) > ReadGameClock())
		return;
	endif
	SetObjProperty(me, "#NextRally", ReadGameClock() + 15);

	var rally_reach := SongReach(GetNpcBardLevel(GetAttribute(me, ATTRIBUTEID_MUSICIANSHIP)), 1);
	foreach rally_mob in ListMobilesInLineOfSight(me, rally_reach)
		if (BardRallyCandidate(rally_mob))
			var rally_diff := CInt(NpcDescElem( rally_mob.npctemplate ).provoke);
			if (!rally_diff)
				rally_diff := 100;
			endif
			var rally_chance := rally_prov - rally_diff + 50;
			if (rally_chance < 10)
				rally_chance := 10;
			elseif (rally_chance > 95)
				rally_chance := 95;
			endif
			if (RandomInt(100) < rally_chance)
				PrintTextAbove(me, "*" + me.name + " rallies " + rally_mob.name + "!*");
				var rally_ev := struct;
				rally_ev.+type := EVID_ALL_ATTACK_CMD;
				rally_ev.+source := opponent;
				SendEvent(rally_mob, rally_ev);
			endif
			return;	// one try per rally
		endif
	endforeach

endfunction

function BardRallyCandidate(rally_mob)

	if (!rally_mob.isa(POLCLASS_NPC))
		return 0;
	endif
	if (rally_mob.serial == me.serial || rally_mob.warmode || rally_mob.dead)
		return 0;
	endif
	if (rally_mob.master || rally_mob.script == "tamed")
		return 0;
	endif
	if (GetObjProperty(rally_mob, "Boss") || GetObjProperty(rally_mob, "SuperBoss"))
		return 0;
	endif
	if (IsBystanderNpc(rally_mob))
		return 0;
	endif
	return 1;

endfunction

// ---------- dazzle (Peacemaking) ----------

// Every 5 s, a player next to the bard who is in war mode may be dazzled: their war mode drops, which stops
// their attack until they turn it back on. Chance = Peacemaking / 2 %, at most once per player per 20 s.
function BardDazzle()

	var dazzle_peace := GetAttribute(me, ATTRIBUTEID_PEACEMAKING);
	if (dazzle_peace <= 0)
		return;
	endif
	if (CInt(GetObjProperty(me, "#NextDazzle")) > ReadGameClock())
		return;
	endif
	SetObjProperty(me, "#NextDazzle", ReadGameClock() + 5);

	foreach dazzle_mob in ListMobilesNearLocation(me.x, me.y, me.z, 1, me.realm)
		if (!dazzle_mob.isa(POLCLASS_NPC))
			if (dazzle_mob.warmode && !dazzle_mob.dead && !dazzle_mob.cmdlevel)
				if (CInt(GetObjProperty(dazzle_mob, "#DazzledAt")) + 20 <= ReadGameClock())
					if (RandomInt(100) < CInt(dazzle_peace / 2))
						dazzle_mob.setwarmode(0);
						SetObjProperty(dazzle_mob, "#DazzledAt", ReadGameClock());
						PrintTextAbove(dazzle_mob, "*" + dazzle_mob.name + " is dazzled by the music*");
					endif
				endif
			endif
		endif
	endforeach

endfunction
