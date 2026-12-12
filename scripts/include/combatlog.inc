// 2026-12-06: combat logger for balance testing. One SysLog line per event (console and log/pol.log),
// only while GProp "#CombatLog" is set (.combatlog on|off) and only for fights where one side is a player.
// Every line starts "CLOG <ms clock>" so the lines can be pulled out of pol.log and timed. Note: "use polsys" here
// reaches every script that includes damages.inc, so none of them may name a variable after a polsys function
// (Realms, Packages, GetItemDescriptor...); areaspawnergump.inc's "realms" was renamed to realm_list for this.
//
//   CLOG <ms> PC     <name> STR DEX INT HP STAM AR weapon(skill) Tactics       (.combatlog on, and each player's first logged event)
//   CLOG <ms> NPC    <template-serial> '<name>' the same stats                  (first time an NPC shows up in a logged fight)
//                    a paragon adds: PARAGON <layer> hp x<n> weapon x<n> spell x<n>   (2026-12-11)
//   CLOG <ms> LOOT   <template> <layer> Paragon (<rank>) tier <n> chance <n>% bump <n>% chest rolls <n> -> <n> magic items, <n> reward items
//                    (a paragon's chest, written by pkg/systems/paragon/include/paragondeath.inc whenever the log is on)
//   CLOG <ms> SWING  <attacker> > <defender> <weapon> chance <n>% HIT|MISS stam <n>/<max> mana <n>/<max>   (the attacker's)
//   CLOG <ms> MELEE  <attacker> > <defender> base <n> shield -<n> ar <n> absorbed -<n> after <n>
//   CLOG <ms> DMG    <by> > <who> <dmg> type <hex> hp <before> -> <after>/<max>
//   CLOG <ms> CAST   <caster> > <target> <spell or song> stam <n>/<max> mana <n>/<max>   (the caster's)
//   CLOG <ms> HEAL   <healer> > <patient> +<n> (slips <n>) hp <before> -> <after>/<max>   (bandages; +0 FAILED = no heal)
//   CLOG <ms> HEAL   <singer> > <patient> +<n> (songoflife) hp <before> -> <after>/<max>   (Song of Life, NPC or player)
//   CLOG <ms> REGEN  <who> +<n> in <ms> hp <now>/<max>   HP gained since that mobile's last logged event
//                    (engine regen has no hook; a potion or heal spell would also show up here)
//   CLOG <ms> EFFECT <caster> > <target> <what>   (status effects, e.g. "paralyze 4s (rolled 5, resist -> 4)", "paralyze IMMUNE")
//   CLOG <ms> DEATH  <who>
use uo;
use os;
use basicio;
use polsys;	// ReadMillisecondClock
use attributes;

include "include/attributes";

function CLogOn()
	return CInt(GetGlobalProperty("#CombatLog"));	// 2026-12-09: "#" = not saved, a restart turns it off
endfunction


function CLogIsPlayer(mob)
	if( !mob )
		return 0;
	endif
	if( !mob.isA(POLCLASS_MOBILE) )
		return 0;
	endif
	if( mob.isA(POLCLASS_NPC) )
		return 0;
	endif
	return 1;
endfunction


// log only while on, and only when at least one side is a player
function CLogWanted(mob_a, mob_b)
	if( !CLogOn() )
		return 0;
	endif
	if( CLogIsPlayer(mob_a) )
		return 1;
	endif
	if( CLogIsPlayer(mob_b) )
		return 1;
	endif
	return 0;
endfunction


function CLogTag(mob)
	if( !mob )
		return "none";
	endif
	if( mob.isA(POLCLASS_NPC) )
		return mob.npctemplate + "-" + CStr(mob.serial % 10000);
	endif
	return mob.name;
endfunction


function CLogPrint(text)
	// SysLog, not Print: Print only reaches the console; SysLog also writes log/pol.log (0 = no script-name prefix)
	SysLog("CLOG " + ReadMillisecondClock() + " " + text, 0);
endfunction


function CLogSnapshot(mob)
	var wpn := mob.weapon;
	var wpn_name := "none";
	var wpn_attr := "Wrestling";
	if( wpn )
		wpn_name := wpn.desc;
		if( wpn.attribute )
			wpn_attr := wpn.attribute;
		endif
	endif
	var kind := "PC";
	var label := CLogTag(mob);
	if( mob.isA(POLCLASS_NPC) )
		kind := "NPC";
		label := label + " '" + mob.name + "'";
	endif
	CLogPrint(kind + " " + label + " STR " + GetStrength(mob) + " DEX " + GetDexterity(mob) + " INT " + GetIntelligence(mob)
		+ " HP " + GetHp(mob) + "/" + GetMaxHp(mob) + " STAM " + GetStamina(mob) + "/" + GetMaxStamina(mob) + " AR " + CInt(mob.ar)
		+ " weapon " + wpn_name + "(" + wpn_attr + " " + GetAttribute(mob, wpn_attr) + ") Tactics " + GetAttribute(mob, "Tactics")
		+ CLogParagon(mob));
endfunction


// 2026-12-11: " PARAGON <layer> hp x<n> weapon x<n> spell x<n>" for the NPC line of a paragon, "" for anything else
function CLogParagon(mob)
	var clog_paragon := GetObjProperty(mob, "Paragon");
	if( TypeOf(clog_paragon) != "Struct" )
		return "";
	endif
	return " PARAGON " + clog_paragon.tag + " hp x" + clog_paragon.hpmult + " weapon x" + clog_paragon.dmg + " spell x" + clog_paragon.spelldmg;
endfunction


// prints a mobile's stats the first time it shows up in a logged fight
function CLogSeen(mob)
	if( !mob )
		return 0;
	endif
	if( !mob.isA(POLCLASS_MOBILE) )
		return 0;
	endif
	if( GetObjProperty(mob, "#CLogSeen") )
		return 0;
	endif
	SetObjProperty(mob, "#CLogSeen", 1);
	CLogSnapshot(mob);
	return 1;
endfunction


function CLogSwing(attacker, defender, hit_chance, landed)
	if( !CLogWanted(attacker, defender) )
		return 0;
	endif
	CLogSeen(attacker);
	CLogSeen(defender);
	CLogRegen(attacker);
	CLogRegen(defender);
	var wpn_name := "wrestling";
	if( attacker.weapon )
		wpn_name := attacker.weapon.desc;
	endif
	var result := "MISS";
	if( landed )
		result := "HIT";
	endif
	CLogPrint("SWING " + CLogTag(attacker) + " > " + CLogTag(defender) + " " + wpn_name + " chance " + CInt(hit_chance * 100) + "% " + result
		+ CLogPools(attacker));
	return 1;
endfunction


// " stam <now>/<max> mana <now>/<max>" for the end of a SWING or CAST line
function CLogPools(mob)
	return " stam " + GetStamina(mob) + "/" + GetMaxStamina(mob) + " mana " + GetMana(mob) + "/" + GetMaxMana(mob);
endfunction


function CLogMelee(attacker, defender, base, shield_block, ar, absorbed, after)
	if( !CLogWanted(attacker, defender) )
		return 0;
	endif
	CLogPrint("MELEE " + CLogTag(attacker) + " > " + CLogTag(defender) + " base " + CInt(base) + " shield -" + CInt(shield_block)
		+ " ar " + CInt(ar) + " absorbed -" + (CInt(absorbed * 10) / 10.0) + " after " + (CInt(after * 10) / 10.0));	// one decimal: AR takes a % (0.6 of a 7 hit)
	return 1;
endfunction


function CLogDamage(by_who, who, dmg, attack_type)
	if( !CLogWanted(by_who, who) )
		return 0;
	endif
	CLogSeen(by_who);
	CLogSeen(who);
	CLogRegen(who);
	var hp_before := GetHp(who);
	var hp_after := hp_before - CInt(dmg);
	if( hp_after < 0 )
		hp_after := 0;
	endif
	CLogPrint("DMG " + CLogTag(by_who) + " > " + CLogTag(who) + " " + CInt(dmg) + " type " + Hex(attack_type)
		+ " hp " + hp_before + " -> " + hp_after + "/" + GetMaxHp(who));
	CLogSetHp(who, hp_after);
	return 1;
endfunction


// remembers a mobile's HP and when, so the next logged event can report the regen in between
function CLogSetHp(mob, hp)
	SetObjProperty(mob, "#CLogHp", CInt(hp));
	SetObjProperty(mob, "#CLogHpT", ReadMillisecondClock());
endfunction


// REGEN line when HP rose since this mobile's last logged event, then remembers the current HP
function CLogRegen(mob)
	if( !mob )
		return 0;
	endif
	if( !mob.isA(POLCLASS_MOBILE) )
		return 0;
	endif
	var hp_now := GetHp(mob);
	var last_hp := GetObjProperty(mob, "#CLogHp");
	if( TypeOf(last_hp) == "Integer" )
		var gain := hp_now - last_hp;
		if( gain > 0 )
			var since := ReadMillisecondClock() - CInt(GetObjProperty(mob, "#CLogHpT"));
			CLogPrint("REGEN " + CLogTag(mob) + " +" + gain + " in " + since + " hp " + hp_now + "/" + GetMaxHp(mob));
		endif
	endif
	CLogSetHp(mob, hp_now);
	return 1;
endfunction


// bandage heal (pkg/std/healing/healing.src): call BEFORE HealDamage; amount 0 = the heal failed
function CLogHeal(healer, patient, amount, count)
	if( !CLogWanted(healer, patient) )
		return 0;
	endif
	CLogSeen(patient);
	CLogRegen(patient);
	var hp_before := GetHp(patient);
	var hp_after := hp_before + CInt(amount);
	if( hp_after > GetMaxHp(patient) )
		hp_after := GetMaxHp(patient);
	endif
	var slips := 10 - CInt(count);
	var what := "+" + CInt(amount);
	if( CInt(amount) <= 0 )
		what := "+0 FAILED";
	endif
	CLogPrint("HEAL " + CLogTag(healer) + " > " + CLogTag(patient) + " " + what + " (slips " + slips + ") hp " + hp_before + " -> "
		+ hp_after + "/" + GetMaxHp(patient));
	CLogSetHp(patient, hp_after);
	return 1;
endfunction


// song heal (pkg/opt/songbook/songoflife.src): call BEFORE HealDamage. Also logs NPC-on-NPC heals (a bard rat healing
// its friends) when either one has already shown up in a logged fight.
function CLogSongHeal(singer, patient, amount, song_name)
	if( !CLogOn() )
		return 0;
	endif
	var wanted := 0;
	if( CLogWanted(singer, patient) )
		wanted := 1;
	elseif( GetObjProperty(singer, "#CLogSeen") )
		wanted := 1;
	elseif( GetObjProperty(patient, "#CLogSeen") )
		wanted := 1;
	endif
	if( !wanted )
		return 0;
	endif
	CLogSeen(patient);
	CLogRegen(patient);
	var hp_before := GetHp(patient);
	var hp_after := hp_before + CInt(amount);
	if( hp_after > GetMaxHp(patient) )
		hp_after := GetMaxHp(patient);
	endif
	CLogPrint("HEAL " + CLogTag(singer) + " > " + CLogTag(patient) + " +" + CInt(amount) + " (" + song_name + ") hp " + hp_before
		+ " -> " + hp_after + "/" + GetMaxHp(patient));
	CLogSetHp(patient, hp_after);
	return 1;
endfunction


function CLogCast(caster, cast_on, spellname)
	if( !CLogWanted(caster, cast_on) )
		return 0;
	endif
	CLogSeen(caster);
	CLogPrint("CAST " + CLogTag(caster) + " > " + CLogTag(cast_on) + " " + spellname + CLogPools(caster));
	return 1;
endfunction


// 2026-12-07: status effects that deal no damage (paralyze so far), so they show up in the fight log
function CLogEffect(caster, cast_on, what)
	if( !CLogWanted(caster, cast_on) )
		return 0;
	endif
	CLogSeen(caster);
	CLogSeen(cast_on);
	CLogPrint("EFFECT " + CLogTag(caster) + " > " + CLogTag(cast_on) + " " + what);
	return 1;
endfunction


// death.src passes the corpse (it carries the NPC's props, #CLogSeen included); chrdeath.src passes the ghost
function CLogDeath(who, label)
	if( !CLogOn() )
		return 0;
	endif
	if( !GetObjProperty(who, "#CLogSeen") && !CLogIsPlayer(who) )
		return 0;
	endif
	CLogPrint("DEATH " + label);
	return 1;
endfunction
