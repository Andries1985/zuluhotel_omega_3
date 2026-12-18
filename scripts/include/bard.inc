use uo;
use os;
use basic;
use cfgfile;
use math;	// 2026-12-06: Pow for NpcSongPower

include "include/client";
include "include/skillpoints";


function play(character, succeed_sound, fail_sound, theskill)

	var thepoints := get_default_points(SKILLID_MUSICIANSHIP);

	if (CheckSkill(character, SKILLID_MUSICIANSHIP, theskill, thepoints))
		PlaySoundEffect( character, succeed_sound );
		return 1;
	else
		PlaySoundEffect( character, fail_sound);
		return 0;
	endif
endfunction

function music(character, instrument, diff)

	var inst_id := instrument.graphic;
	var ret := 0;
 
	if (inst_id == UOBJ_HARP)
		ret := play(character,SFX_HARP_SUCC,SFX_HARP_FAIL, diff);
	elseif (inst_id == UOBJ_LUTE)
		ret := play(character,SFX_LUTE_SUCC,SFX_LUTE_FAIL, diff);
	elseif (inst_id == UOBJ_DRUM)
		ret := play(character,SFX_DRUM_SUCC,SFX_DRUM_FAIL, diff);
	elseif (inst_id == UOBJ_TAMB)
		ret := play(character,SFX_TAMB_SUCC,SFX_TAMB_FAIL, diff);
	else
		PrintTextAbovePrivate( character, "That's not something you can play", character );
	endif

	return ret;
endfunction


function findinstrument(character)
	var instruments := {UOBJ_HARP, UOBJ_LUTE, UOBJ_DRUM, UOBJ_TAMB};

	foreach item in enumerateitemsincontainer(character.backpack)
		if (item.graphic in instruments)
				return item;
		endif
	endforeach
endfunction

function can_sing( me, circle)

	var cfg := readconfigfile(":combat:itemdesc");
	var item;

	foreach item in ListEquippedItems(me)
		if ((cfg[item.objtype].blockcircle) && (cfg[item.objtype].blockcircle <= circle)) 
			SendSysmessage(me, "Your equipment prevents you from using this instrument!");
			return 0;
		endif
	endforeach

	return 1;

endfunction

// 2026-10-25: song scripts get the singer from a songbook, or {"#MOB", caster, target} when an NPC casts (npccast.inc) (ZH2.5 1.1.5 port)
function IsNpcSong(parms)
	if (parms[1] == "#MOB")
		return 1;
	endif
	return 0;
endfunction

function GetSongSinger(parms)
	if (parms[1] == "#MOB")
		return parms[2];
	endif
	return parms;
endfunction

// 2026-10-25: NPCs sing without carrying an instrument; a harp only picks the sounds (ZH2.5 1.1.5 port)
function GetSongInstrument(singer, npc_cast)
	var instrument := 0;
	// An NPC may have no backpack, and findinstrument() would run enumerate on an error
	if (!npc_cast || singer.backpack)
		instrument := findinstrument(singer);
	endif
	if (!instrument && npc_cast)
		instrument := struct;
		instrument.+graphic := UOBJ_HARP;
		// 2026-12-17: CProp Instrument on the template: drum, lute, tambourine or flute
		case (CStr(GetObjProperty(singer, "Instrument")))
			"drum":		instrument.graphic := UOBJ_DRUM;
			"lute":		instrument.graphic := UOBJ_LUTE;
			"tambourine":	instrument.graphic := UOBJ_TAMB;
			"flute":	instrument.graphic := UOBJ_FLUTE;
		endcase
	endif
	return instrument;
endfunction

// 2026-12-06: an NPC's bard level from its Musicianship (capped at 200), with NO minimum (it used to be
// 0 = can't sing below 75): 1 + Musicianship / MusicianshipPerLevel (35), max 6, so 0-34 = 1 ... 175-200 = 6.
// For NPCs the level sets reach (SongReach) and the Fright / Cloaking times; power comes from NpcSongPower().
// Settings: pkg/opt/songbook/config/npcsongs.cfg.
function GetNpcBardLevel(musicianship)
	var level := 1 + CInt(CDbl(NpcSongSkill(musicianship)) / CDbl(NpcSongSetting("MusicianshipPerLevel", 35)));
	if (level > 6)
		level := 6;
	endif
	return level;
endfunction

// 2026-12-06: one value from npcsongs.cfg, or the default if the file or key is missing.
function NpcSongSetting(song_key, song_default)
	var song_elem := FindConfigElem(ReadConfigFile(":songbook:npcsongs"), "NpcSongs");
	if (!song_elem)
		return song_default;
	endif
	var song_value := GetConfigReal(song_elem, song_key);
	if (song_value == error)
		return song_default;
	endif
	return song_value;
endfunction

// 2026-12-06: an NPC singer's base power for a song effect, before the song adds its skill term:
// Max<kind> x (Musicianship / 200) ^ Exponent, Musicianship capped at 200. Max<kind> is the power at 200.
// kind = "Damage", "Heal", "Buff" or "Armor".
function NpcSongPower(musicianship, song_kind)
	var song_max := CDbl(NpcSongSetting("Max" + song_kind, 0));
	var song_exp := CDbl(NpcSongSetting("Exponent", 2.5));
	var song_frac := CDbl(NpcSongSkill(musicianship)) / 200.0;
	if (song_frac <= 0.0)
		return 0.0;
	endif
	return song_max * Pow(song_frac, song_exp);
endfunction

// 2026-12-06: an NPC skill as the songs use it: Musicianship, Peacemaking and Provocation stop at SkillCap (200).
function NpcSongSkill(song_skill)
	var song_cap := CDbl(NpcSongSetting("SkillCap", 200));
	var song_value := CDbl(song_skill);
	if (song_value > song_cap)
		return CInt(song_cap);
	elseif (song_value < 0.0)
		return 0;
	endif
	return CInt(song_value);
endfunction

// 2026-12-06: how far a song reaches. Players keep (level + 1) x 2 tiles; NPC singers get 2 x level + 3
// (5 at level 1, 15 at level 6), never above MaxReach (15).
function SongReach(song_level, song_npc)
	if (!song_npc)
		return CInt((song_level + 1) * 2);
	endif
	var song_reach := CInt(2 * song_level + 3);
	var song_max := CInt(NpcSongSetting("MaxReach", 15));
	if (song_reach > song_max)
		song_reach := song_max;
	endif
	return song_reach;
endfunction

// 2026-12-06: stamina an NPC bard pays for a song, flat by the song's circle in songbook/spells.cfg
// (25 light, 26 middle, 27 heavy).
function NpcSongStamina(song_circle)
	case (CInt(song_circle))
		25: return CInt(NpcSongSetting("StaminaLight", 10));
		26: return CInt(NpcSongSetting("StaminaMiddle", 15));
	endcase
	return CInt(NpcSongSetting("StaminaHeavy", 20));
endfunction

function ValidSongBoost(player, cast_near)
	// 2026-10-25: every song runs SmartBoost() first, which already narrowed an NPC singer's list to its own side
	// (NpcSmartBoost in spelldata.inc), so there is nothing left to check here (ZH2.5 1.1.5 port)
	if (player.isa(POLCLASS_NPC))
		return 1;
	endif
	// 2026-09-22: a character with no party gets an error value for .party and two
	// error values compare equal, so two party-less strangers counted as a party:
	// a solo bard boosted (and Life Balance drained) everyone in sight.
	if (cast_near.serial == player.serial)
		return 1;
	elseif ((cast_near.isa(POLCLASS_NPC)) && (cast_near.master == player))
		return 1;
	elseif ((!cast_near.isa(POLCLASS_NPC)) && player.party && (cast_near.party == player.party))
		return 1;
	endif
	return 0;
endfunction

function ValidSongTarget(player, cast_near)
	if ((cast_near.isa(POLCLASS_NPC)) && (cast_near.master == player))
		return 0;
	elseif ((!cast_near.isa(POLCLASS_NPC)) && player.party && (cast_near.party == player.party))
		return 0;
	endif
	return 1;
endfunction
