// NPC facts shared by .npcpanel and .npcedit (2026-12-10).
//
// Reading only, plus NP_Record (the staff command log and, for an NPC that belongs to a player, an
// automatic note on the owner's account). Nothing here changes an NPC.
//   templates   NP_BareTemplate, NP_TemplateElem, NP_SlayType, NP_TemplateCProps, NP_TemplateNames
//   ownership   NP_OwnerSerial (npcowner.inc), NP_OwnerOf
//   weapon      NP_WeaponOf (live NPC) / NP_TemplateWeapon, NP_DiceAverage, NP_DiceRange
//   damage      NP_SwingSeconds, NP_HitChance, NP_MeleeLine  (formulas: omegaattack.inc / hitscriptinc.inc)
//   world       NP_FindLive, NP_KillCount, NP_SpawnGroupsWith
use uo;
use os;
use basic;
use cfgfile;
use util;
use polsys;
use datafile;

include ":staff:include/staff";
include ":adminpanel:include/adminpanel";
include ":adminpanel:include/panelpick";
include ":npcpanel:include/npcowner";
include "include/attributes";
include "include/constants/propids";

const NP_NO_TYPE := "Missing Type";

///////////////////////////////////////////////////////////////////////////
// Templates
///////////////////////////////////////////////////////////////////////////

// "orc1" for "orc1" and for ":pkg:orc1".
function NP_BareTemplate(npctemplate)
	var name := CStr(npctemplate);
	if(name[1] == ":")
		var parts := SplitWords(name, ":");
		name := parts[parts.size()];
	endif
	return name;
endfunction

// The npcdesc.cfg element of a template name, or 0.
function NP_TemplateElem(npctemplate)
	var cfg := ReadConfigFile("::npcdesc");
	if(!cfg)
		return 0;
	endif
	var elem := FindConfigElem(cfg, NP_BareTemplate(npctemplate));
	if(!elem)
		return 0;
	endif
	return elem;
endfunction

// A template line as text; "" (or `fallback`) when the template has no such line. Always use this
// when the value goes into text: GetConfigString gives an error for a missing line, and CStr() of
// an error is the text "error{ errortext = ... }", never a blank (2026-12-10 review).
function NP_Field(elem, field, fallback := "")
	if(!elem)
		return fallback;
	endif
	var raw := GetConfigString(elem, field);
	if(!raw)
		return fallback;
	endif
	return CStr(raw);
endfunction

// A template line as a whole number; 0 when the template has no such line.
function NP_FieldInt(elem, field)
	if(!elem)
		return 0;
	endif
	var value := GetConfigInt(elem, field);
	if(TypeOf(value) != "Integer")
		return 0;
	endif
	return value;
endfunction

// 1 if `text` is a whole number in digits only ("120"; "-10" when `allow_negative`). "1,000", "12.5",
// "abc" and "" are not.
function NP_IsWholeNumber(text, allow_negative := 0)
	text := CStr(text);
	var from := 1;
	if(allow_negative && text[1] == "-")
		from := 2;
	endif
	if(Len(text) < from)
		return 0;
	endif
	var c;
	for(c := from; c <= Len(text); c := c + 1)
		var code := CAsc(text[c]);
		if(code < 48 || code > 57)
			return 0;
		endif
	endfor
	return 1;
endfunction

// Every template name, as written in npcdesc.cfg.
function NP_TemplateNames()
	var cfg := ReadConfigFile("::npcdesc");
	if(!cfg)
		return array;
	endif
	return GetConfigStringKeys(cfg);
endfunction

// The template's CProp lines as a dictionary: name -> value ("CProp Boss i1" gives Boss -> 1,
// "CProp FireProtection s1d21+99" gives FireProtection -> "1d21+99").
function NP_TemplateCProps(elem)
	var props := dictionary;
	if(!elem)
		return props;
	endif
	foreach cprop in (GetConfigStringArray(elem, "CProp"))
		var text := Trim(StrReplace(CStr(cprop), CChr(9), " "));
		var gap := Find(text, " ", 1);
		if(gap > 1)
			var pname := text[1, gap - 1];
			var packed := Trim(text[gap + 1, Len(text) - gap]);
			if(packed)
				props[pname] := Unpack(packed);
			endif
		endif
	endforeach
	return props;
endfunction

// The slayer type from "CProp Type s<Name>", capitalised ("Undead"); NP_NO_TYPE when there is none.
// Reads the lines itself (no unpacking): the template list calls this for every template.
function NP_SlayType(elem)
	if(!elem)
		return NP_NO_TYPE;
	endif
	foreach cprop in (GetConfigStringArray(elem, "CProp"))
		var words := SplitWords(StrReplace(CStr(cprop), CChr(9), " "));
		if(Lower(words[1]) == "type" && Len(words[2]) > 1)
			var value := words[2];
			value := value[2, Len(value) - 1]; // strip the packed type prefix
			return Upper(value[1]) + Lower(value[2, Len(value) - 1]);
		endif
	endforeach
	return NP_NO_TYPE;
endfunction

// The template's loot groups joined with "/" ("0" for none).
function NP_TemplateLootGroups(elem)
	var joined := "";
	foreach group in (GetConfigStringArray(elem, "lootgroup"))
		if(joined)
			joined := joined + "/";
		endif
		joined := joined + CStr(group);
	endforeach
	if(!joined)
		return "0";
	endif
	return joined;
endfunction

///////////////////////////////////////////////////////////////////////////
// Ownership and records
///////////////////////////////////////////////////////////////////////////

// The player an NPC belongs to (online or offline), or 0.
function NP_OwnerOf(npc)
	var serial := NP_OwnerSerial(npc);
	if(!serial)
		return 0;
	endif
	var owner := SystemFindObjectBySerial(serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
	if(!owner)
		return 0;
	endif
	return owner;
endfunction

// Command log; and when the NPC belongs to a player, a note on the owner's account
// ("Bob's a horse: Killed by Alryc: stuck in a wall"). `summary` is past tense without the staff name.
function NP_Record(staff, npc, summary, reason := "")
	var line := summary + " by " + staff.name;
	if(reason)
		line := line + ": " + reason;
	endif
	LogCommand(staff, AP_RunningScriptName(), npc.name + "/" + npc.serial + "/" + NP_BareTemplate(npc.npctemplate), line);
	var owner := NP_OwnerOf(npc);
	if(owner)
		var account := FindAccount(owner.acctname);
		if(account)
			if(!account.errortext)
				RecordAccountNote(account, owner.name + "'s " + npc.name + ": " + line, ADMINPANEL_INITIATOR_STAFF);
			endif
		endif
	endif
endfunction

// View only: the command log, never a note.
function NP_LogView(staff, npc, what)
	LogCommand(staff, AP_RunningScriptName(), npc.name + "/" + npc.serial + "/" + NP_BareTemplate(npc.npctemplate), what);
endfunction

// The karma and fame a kill of this one NPC gives. `values` { karma, fame } (magnitudes) sets its own
// reward in CProp KillKarmaFame (karmafame.inc NpcKillKarmaFame reads it at the kill); 0 puts it back
// on its template. Either way the Karma / Fame CProps other checks read are set to match now, the
// way the AI start does (the karma sign follows the template's alignment).
function NP_SetKillKarmaFame(npc, values)
	var elem := NP_TemplateElem(npc.npctemplate);
	var karma := 0;
	var fame := 0;
	if(elem)
		karma := NP_FieldInt(elem, "Karma");
		fame := NP_FieldInt(elem, "Fame");
	endif
	if(TypeOf(values) == "Array")
		karma := CInt(values[1]);
		fame := CInt(values[2]);
		if(karma < 0)
			karma := 0 - karma;
		endif
		if(fame < 0)
			fame := 0;
		endif
		SetObjProperty(npc, "KillKarmaFame", array{ karma, fame });
	else
		EraseObjProperty(npc, "KillKarmaFame");
	endif
	if(karma < 0)
		karma := 0 - karma;
	endif
	var alignment := "";
	if(elem)
		alignment := Lower(NP_Field(elem, "alignment"));
	endif
	if(alignment == "evil")
		karma := 0 - karma;
	elseif(alignment != "good")
		karma := 0;
	endif
	SetObjProperty(npc, "Karma", karma);
	SetObjProperty(npc, "Fame", fame);
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Dice, weapon and damage
///////////////////////////////////////////////////////////////////////////

// {count, sides, bonus} of "3d6+2" / "2d8-1" / "d6"; a plain number is {0, 0, number}.
function NP_DiceParts(dice)
	if(!dice)
		return array{ 0, 0, 0 }; // no such line (an error) or blank
	endif
	var text := Lower(Trim(CStr(dice)));
	var c;
	for(c := 1; c <= Len(text); c := c + 1)
		if(!Find("0123456789d+-", text[c], 1))
			return array{ 0, 0, CInt(text) }; // not dice: "2.5", a word
		endif
	endfor
	var dpos := Find(text, "d", 1);
	if(!dpos)
		return array{ 0, 0, CInt(text) };
	endif
	var count := 1;
	if(dpos > 1)
		count := CInt(text[1, dpos - 1]);
		if(count < 1)
			count := 1;
		endif
	endif
	var rest := text[dpos + 1, Len(text) - dpos];
	var plus := Find(rest, "+", 1);
	var minus := Find(rest, "-", 1);
	var sides := CInt(rest);
	var bonus := 0;
	if(plus)
		sides := CInt(rest[1, plus - 1]);
		bonus := CInt(rest[plus + 1, Len(rest) - plus]);
	elseif(minus)
		sides := CInt(rest[1, minus - 1]);
		bonus := 0 - CInt(rest[minus + 1, Len(rest) - minus]);
	endif
	return array{ count, sides, bonus };
endfunction

function NP_DiceAverage(dice)
	var parts := NP_DiceParts(dice);
	return CDbl(parts[1]) * (parts[2] + 1) / 2.0 + parts[3];
endfunction

// "101-121" for "1d21+100"; "300" for "300".
function NP_DiceRange(dice)
	var parts := NP_DiceParts(dice);
	if(!parts[1])
		return CStr(parts[3]);
	endif
	return CStr(parts[1] + parts[3]) + "-" + CStr(parts[1] * parts[2] + parts[3]);
endfunction

// A template field rolled: a dice string is rolled, a plain number returned.
function NP_RollField(raw)
	var text := Trim(CStr(raw));
	if(Find(Lower(text), "d", 1))
		var rolled := RandomDiceRoll(Lower(text));
		if(rolled == error)
			return CInt(NP_DiceAverage(text));
		endif
		return CInt(rolled);
	endif
	return CInt(text);
endfunction

// A number with one decimal ("2.4").
function NP_OneDecimal(value)
	var tenths := CInt(CDbl(value) * 10 + 0.5);
	return CStr(CInt(tenths / 10)) + "." + CStr(tenths % 10);
endfunction

function NP_WeaponInfo(name, dice, speed, attribute, builtin)
	var info := struct;
	info.+name := CStr(name);
	info.+dice := CStr(dice);
	info.+speed := CInt(speed);
	info.+attribute := CStr(attribute);
	info.+builtin := builtin;
	return info;
endfunction

// The weapon a template swings: its built-in one (AttackDamage / AttackSpeed / AttackAttribute), or
// the Weapon line of its equipment set. 0 when neither is found.
function NP_TemplateWeapon(elem)
	if(!elem)
		return 0;
	endif
	var builtin := GetConfigString(elem, "AttackDamage");
	if(builtin)
		return NP_WeaponInfo("built-in", builtin, NP_FieldInt(elem, "AttackSpeed"), NP_Field(elem, "AttackAttribute"), 1);
	endif
	var equipname := GetConfigString(elem, "Equip");
	if(!equipname)
		return 0;
	endif
	var equipcfg := ReadConfigFile("::equip");
	if(!equipcfg)
		return 0;
	endif
	var equipelem := FindConfigElem(equipcfg, equipname);
	if(!equipelem)
		return 0;
	endif
	foreach weaponline in (GetConfigStringArray(equipelem, "Weapon"))
		var words := SplitWords(StrReplace(CStr(weaponline), CChr(9), " "));
		var objtype := GetObjtypeByName(words[1]);
		if(!objtype)
			objtype := CInt(words[1]);
		endif
		var found := NP_ItemWeapon(objtype, words[1]);
		if(found)
			return found;
		endif
	endforeach
	return 0;
endfunction

// Weapon facts of an item type from itemdesc (Damage, Speed, Attribute), or 0 if it is not a weapon.
function NP_ItemWeapon(objtype, name)
	if(!objtype)
		return 0;
	endif
	var itemcfg := ReadConfigFile(":*:itemdesc");
	if(!itemcfg)
		return 0;
	endif
	var itemelem := FindConfigElem(itemcfg, objtype);
	if(!itemelem)
		return 0;
	endif
	var dice := GetConfigString(itemelem, "Damage");
	if(!dice)
		return 0;
	endif
	return NP_WeaponInfo(name, dice, NP_FieldInt(itemelem, "Speed"), NP_Field(itemelem, "Attribute"), 0);
endfunction

// The weapon a live NPC swings now: what it holds, else its template's.
function NP_WeaponOf(npc)
	var held := npc.weapon;
	if(held)
		if(held.isa(POLCLASS_ITEM))
			var found := NP_ItemWeapon(held.objtype, held.desc);
			if(found)
				return found;
			endif
		endif
	endif
	return NP_TemplateWeapon(NP_TemplateElem(npc.npctemplate));
endfunction

// The attribute a weapon's itemdesc "Attribute" names: Mace and Swords are aliases (attributes.cfg),
// and a template's skill lines use the full names.
function NP_SkillName(attribute)
	case(Lower(CStr(attribute)))
		"mace":   return "MaceFighting";
		"swords": return "Swordsmanship";
	endcase
	return CStr(attribute);
endfunction

// Seconds between swings: the engine's 15000 / ((DEX + 100) * Speed).
function NP_SwingSeconds(dex, speed)
	if(CInt(speed) < 1)
		return 0.0;
	endif
	return 15000.0 / ((CInt(dex) + 100) * CInt(speed));
endfunction

// Chance to hit: weapon skill / 214.29, at least 10% (omegaattack.inc); the defender never matters.
function NP_HitChance(skill)
	var chance := CDbl(skill) / 214.29;
	if(chance < 0.10)
		chance := 0.10;
	elseif(chance > 1.0)
		chance := 1.0;
	endif
	return chance;
endfunction

// "9d8+73 Mace, swing 1.4 s, hit 79%, avg 159, about 90 damage a second before armour".
// `statdamage` 1 = the NPC has CProp StatDamage. As hitscriptinc.inc CalcPhysicalDamage for an NPC:
// melee x(1 + Tactics * 0.00025), then with StatDamage x(1 + STR * StrMelee) x(1 + DEX * DexMelee);
// a bow or thrown weapon gets no Tactics bonus and with StatDamage x(1 + DEX * DexRanged). The
// per-point values are read from :combat:settings Elem NpcStatDamage, as damages.inc does.
function NP_MeleeLine(weapon, str, dex, skill, tactics, statdamage)
	if(!weapon)
		return "no weapon found";
	endif
	var kind := Lower(NP_SkillName(weapon.attribute));
	var ranged := (kind == "archery" || kind == "throwing");
	var avg := NP_DiceAverage(weapon.dice);
	if(!ranged)
		avg := avg * (1.0 + CDbl(tactics) * 0.00025);
	endif
	if(statdamage)
		var settings := FindConfigElem(ReadConfigFile(":combat:settings"), "NpcStatDamage");
		if(settings)
			if(ranged)
				avg := avg * (1.0 + CDbl(dex) * CDbl(GetConfigReal(settings, "DexRanged")));
			else
				avg := avg * (1.0 + CDbl(str) * CDbl(GetConfigReal(settings, "StrMelee"))) * (1.0 + CDbl(dex) * CDbl(GetConfigReal(settings, "DexMelee")));
			endif
		endif
	endif
	var swing := NP_SwingSeconds(dex, weapon.speed);
	var hit := NP_HitChance(skill);
	var line := weapon.dice + " " + weapon.attribute + " (" + weapon.name + ")";
	if(swing <= 0.0)
		return line + ", no speed";
	endif
	return line + ", swing " + NP_OneDecimal(swing) + " s, hit " + CInt(hit * 100 + 0.5) + "%, avg " + CInt(avg + 0.5) + ", about " + NP_OneDecimal(hit * avg / swing) + " damage a second before armour";
endfunction

///////////////////////////////////////////////////////////////////////////
// World lookups
///////////////////////////////////////////////////////////////////////////

// Live NPCs over every realm (or one). `template` (lower case, bare) matches the template exactly;
// `name_part` (lower case) matches part of the name; give either or both. Stops at `limit`.
function NP_FindLive(template, name_part := "", limit := 400, only_realm := "")
	var found := array;
	var realmtable := Realms();
	var scanned := 0;
	foreach realmname in (realmtable.keys())
		if(only_realm && realmname != only_realm)
			continue;
		endif
		var rinfo := realmtable[realmname];
		foreach mobile in ListMobilesInBox(0, 0, -128, rinfo.width, rinfo.height, 127, realmname)
			scanned := scanned + 1;
			if(scanned % 200 == 0)
				SleepMS(2);
			endif
			if(!mobile.isa(POLCLASS_NPC))
				continue;
			endif
			if(template)
				if(Lower(NP_BareTemplate(mobile.npctemplate)) != template)
					continue;
				endif
			endif
			if(name_part)
				if(!Find(Lower(mobile.name), name_part, 1))
					continue;
				endif
			endif
			found.append(mobile);
			if(found.size() >= limit)
				return found;
			endif
		endforeach
	endforeach
	return found;
endfunction

// How many of a template players have killed (the tally death.src keeps in datafile KilledNPCS).
function NP_KillCount(template)
	var df := OpenDataFile("::KilledNPCS");
	if(!df)
		return 0;
	endif
	var count := 0;
	var elem := df.FindElement("NPCDeaths");
	if(elem)
		count := CInt(elem.GetProp(NP_BareTemplate(template)));
	endif
	UnloadDataFile("::KilledNPCS");
	return count;
endfunction

// Every tally as rows { template, kills }, most killed first.
function NP_KillCounts()
	var rows := array;
	var df := OpenDataFile("::KilledNPCS");
	if(!df)
		return rows;
	endif
	var elem := df.FindElement("NPCDeaths");
	if(elem)
		var keyed := array;
		foreach pname in (elem.PropNames())
			// sortable: ten digits of (two billion minus the count), then the name
			keyed.append(CStr(2000000000 - CInt(elem.GetProp(pname))) + "|" + pname);
		endforeach
		keyed.sort();
		foreach entry in keyed
			rows.append(array{ entry[12, Len(entry) - 11], 2000000000 - CInt(entry[1, 10]) });
		endforeach
	endif
	UnloadDataFile("::KilledNPCS");
	return rows;
endfunction

// The group numbers of a "group N { spawn template ... }" config (":spawnpoint:groups" or
// ":areaspawner:areagroups") that list the template, joined with ", " ("" for none).
function NP_SpawnGroupsWith(cfgname, template)
	var cfg := ReadConfigFile(cfgname);
	if(!cfg)
		return "";
	endif
	var wanted := Lower(NP_BareTemplate(template));
	var joined := "";
	foreach key in (GetConfigIntKeys(cfg))
		var group := FindConfigElem(cfg, key);
		if(!group)
			continue;
		endif
		foreach spawned in (GetConfigStringArray(group, "spawn"))
			if(Lower(spawned) == wanted)
				if(joined)
					joined := joined + ", ";
				endif
				joined := joined + CStr(key);
				break;
			endif
		endforeach
	endforeach
	return joined;
endfunction
