// Shared player actions for .adminpanel and the old dot-commands that do the same thing
// (.warning, .jail, .release, .freeze, .thaw, .unparalyze, .chattimeout, .chatban, .kick, .kill,
// .res, .refresh, .gbs, .rperon/.rperoff, .changename, .changesex, .changecolor, .changegraphic).
// 2026-12-10: one copy of each rule, so the panel and the commands cannot drift apart again.
//
// Every AP_Do* function does the action, tells both sides, writes the staff command log and an
// automatic account note ("Jailed 3 days by Alryc: spamming"), and returns 1 (done) or 0.
// Callers check levels, staff rank, online state and confirmations BEFORE calling.
use uo;
use os;
use basic;
use polsys;
use util;

include ":staff:include/staff";
include ":adminpanel:include/adminpanel";
include ":adminpanel:include/panelpick";
include ":zuluitems:raceset";	// 2026-12-17: RemoveRace
include "include/attributes";
include "include/constants/locations";
include "include/constants/propids";
include "include/NameChecker";	// 2026-12-24: CheckName for AP_DoRename

const AP_RELEASE_X := 1433;
const AP_RELEASE_Y := 1861;
const AP_RELEASE_Z := 36;
const AP_RELEASE_R := "britannia_alt";


// Cage bars: each bar carries AP_CAGE_BAR_PROP = the caged player's serial, and the player carries
// AP_CAGE_PROP = the bar serials. Bars are immovable, so the engine never decays them (can_decay()
// needs movable): they stay until Remove cage, Unparalyze or .uncage, or a restart (saveonexit 0).
const AP_CAGE_PROP := "#AdminPanelCage";
const AP_CAGE_BAR_PROP := "AdminPanelCageOf";
// Serials of the same-IP characters a chat ban also banned (on the character the ban was given to).
const AP_CHATBAN_ALSO_PROP := "ChatBanAlso";

///////////////////////////////////////////////////////////////////////////
// Record keeping
///////////////////////////////////////////////////////////////////////////

// 1 if `staff` may use a protected action on `mob`: anyone below your own level, or anyone at all
// for level 5. Players are cmdlevel 0, so this only ever stops staff-on-staff.
function AP_RankAllows(staff, mob)
	if(CInt(staff.cmdlevel) >= 5)
		return 1;
	endif
	if(CInt(mob.cmdlevel) >= CInt(staff.cmdlevel))
		return 0;
	endif
	return 1;
endfunction

// 2026-12-21 (review): the highest staff level on an account, its default level and all 7 characters counted, for
// actions that hit the whole account: a level 0 character of a staff member is no way round the rank rule.
function AP_AccountLevel(account)
	if(!account)
		return 0;
	endif
	var highest := CInt(account.defaultcmdlevel);
	var slot;
	for(slot := 1; slot <= 7; slot := slot + 1)
		var char_level := CInt(account.GetCharacter(slot).cmdlevel);
		if(char_level > highest)
			highest := char_level;
		endif
	endfor
	return highest;
endfunction

// The account of a character, online or offline. 0 for NPCs.
function AP_AccountOf(mob)
	if(!mob or mob.npctemplate)
		return 0;
	endif
	var acctname := mob.acctname;
	if(!acctname)
		return 0;
	endif
	var account := FindAccount(acctname);
	if(!account or account.errortext)
		return 0;
	endif
	return account;
endfunction

// Command log + automatic account note. `summary` reads as a past-tense line without the staff
// name ("Jailed 3 days"); `reason` is appended when given.
// `log_only` (2026-12-10 review): detail for the command log alone. Account notes are readable from
// level 1 (the character screen's Notes button), so IPs, account names, Discord IDs and household
// ids go here and never in `summary`.
function AP_Record(staff, mob, summary, reason := "", log_only := "")
	var line := summary + " by " + staff.name;
	if(reason)
		line := line + ": " + reason;
	endif
	var logline := line;
	if(log_only)
		logline := line + " [" + log_only + "]";
	endif
	LogCommand(staff, AP_RunningScriptName(), mob.name + "/" + mob.serial, logline);
	var account := AP_AccountOf(mob);
	if(account)
		RecordAccountNote(account, mob.name + ": " + line, ADMINPANEL_INITIATOR_STAFF);
	endif
endfunction

// Same, for an action on an account rather than a character (unban, password reset).
function AP_RecordAccount(staff, account, summary, reason := "", log_only := "")
	var line := summary + " by " + staff.name;
	if(reason)
		line := line + ": " + reason;
	endif
	var logline := line;
	if(log_only)
		logline := line + " [" + log_only + "]";
	endif
	LogCommand(staff, AP_RunningScriptName(), "account " + account.name, logline);
	RecordAccountNote(account, line, ADMINPANEL_INITIATOR_STAFF);
endfunction

function AP_InJailBox(mob)
	if(mob.realm != DEFAULT_LOCATION_JAIL_R)
		return 0;
	endif
	if(mob.x < DEFAULT_JAIL_AREA_X1 || mob.x > DEFAULT_JAIL_AREA_X2 || mob.y < DEFAULT_JAIL_AREA_Y1 || mob.y > DEFAULT_JAIL_AREA_Y2)
		return 0;
	endif
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Moderation
///////////////////////////////////////////////////////////////////////////

function AP_DoWarn(staff, mob, reason := "")
	PlayLightningBoltEffect(mob);
	PlaySoundEffect(mob, 0x0207);
	var text := "You have been warned by " + staff.name + ".";
	if(reason)
		text := text + " Reason: " + reason;
	endif
	SendSysMessage(mob, text, 3, 33);
	SendSysMessage(staff, mob.name + " has been warned.");
	AP_Record(staff, mob, "Warned", reason);
	Sleep(2);
	PlayLightningBoltEffect(mob);
	PlaySoundEffect(mob, 0x0029);
	return 1;
endfunction

function AP_DoMessage(staff, mob, text)
	if(!text)
		return 0;
	endif
	SendSysMessage(mob, "Message from staff: " + text, 3, 53);
	SendSysMessage(staff, "Message sent to " + mob.name + ".");
	AP_Record(staff, mob, "Sent a staff message (\"" + text + "\")");
	return 1;
endfunction

// 1 to 14 days. Works offline: the character is moved into the jail and the login check keeps it there.
function AP_DoJail(staff, mob, days, reason := "")
	days := CInt(days);
	if(days < 1 || days > 14)
		SendSysMessage(staff, "Jail time must be 1 to 14 days.");
		return 0;
	endif
	var account := AP_AccountOf(mob);
	if(!account)
		SendSysMessage(staff, "That character has no account.");
		return 0;
	endif
	account.SetProp(PROPID_ACCOUNT_RELEASE_TIME, ReadGameClock() + days * 86400);
	MoveObjectToLocation(mob, DEFAULT_LOCATION_JAIL_X, DEFAULT_LOCATION_JAIL_Y, DEFAULT_LOCATION_JAIL_Z, DEFAULT_LOCATION_JAIL_R, MOVEOBJECT_FORCELOCATION);
	var days_text := days + " day";
	if(days > 1)
		days_text := days_text + "s";
	endif
	SendSysMessage(mob, "You have been jailed for " + days_text + ".", 3, 33);
	SendSysMessage(staff, mob.name + " has been jailed for " + days_text + ".");
	AP_Record(staff, mob, "Jailed " + days_text, reason);
	return 1;
endfunction

// Clears the jail time; moves the character out only if it is actually in the jail, and unfreezes it
// (the login release does the same).
function AP_DoRelease(staff, mob, reason := "")
	var account := AP_AccountOf(mob);
	if(!account)
		SendSysMessage(staff, "That character has no account.");
		return 0;
	endif
	if(!CInt(account.GetProp(PROPID_ACCOUNT_RELEASE_TIME)) && !AP_InJailBox(mob))
		SendSysMessage(staff, mob.name + " isn't jailed.");
		return 0;
	endif
	account.SetProp(PROPID_ACCOUNT_RELEASE_TIME, 0);
	if(AP_InJailBox(mob))
		MoveObjectToLocation(mob, AP_RELEASE_X, AP_RELEASE_Y, AP_RELEASE_Z, AP_RELEASE_R, MOVEOBJECT_FORCELOCATION);
	endif
	mob.frozen := 0;
	SendSysMessage(mob, "You have been freed.", 3, 67);
	SendSysMessage(staff, mob.name + " has been freed.");
	AP_Record(staff, mob, "Released from jail", reason);
	return 1;
endfunction

function AP_DoFreeze(staff, mob)
	mob.frozen := 1;
	SetObjProperty(mob, "frozen", 1);
	IncRevision(mob);
	PrintTextAbovePrivate(mob, mob.name + " is now frozen", staff);
	AP_Record(staff, mob, "Frozen");
	return 1;
endfunction

// .thaw: frozen and paralysis both off.
function AP_DoUnfreeze(staff, mob)
	mob.frozen := 0;
	mob.paralyzed := 0;
	EraseObjProperty(mob, "frozen"); // the AI scripts re-freeze on start while this cprop is set
	IncRevision(mob);
	PrintTextAbovePrivate(mob, mob.name + " has been thawed", staff);
	AP_Record(staff, mob, "Unfrozen");
	return 1;
endfunction

// Also takes away a panel cage around them.
function AP_DoUnparalyze(staff, mob)
	mob.frozen := 0;
	mob.paralyzed := 0;
	EraseObjProperty(mob, "frozen");
	var bars := AP_RemoveCageBars(mob);
	PrintTextAbovePrivate(mob, mob.name + " is now movable again", staff);
	if(bars)
		AP_Record(staff, mob, "Unparalyzed (cage removed)");
	else
		AP_Record(staff, mob, "Unparalyzed");
	endif
	return 1;
endfunction

// Brings the player next to you inside a ring of 8 iron bars, paralysed, until staff use Remove
// cage (the same panel button), Unparalyze or .uncage. (2026-12-10: the old .admin cage placed one
// bar twice, left the north-west corner open and had no way to let the player out.)
function AP_DoCage(staff, mob)
	AP_RemoveCageBars(mob); // an older cage, if any
	MoveObjectToLocation(mob, staff.x + 2, staff.y, staff.z, staff.realm, MOVEOBJECT_FORCELOCATION);
	var ring := array{ array{-1, -1, 0x821}, array{-1, 0, 0x821}, array{-1, 1, 0x821},
			   array{1, -1, 0x821}, array{1, 0, 0x821}, array{1, 1, 0x821},
			   array{0, -1, 0x823}, array{0, 1, 0x823} };
	var serials := array;
	foreach spot in ring
		var bar := CreateItemAtLocation(mob.x + spot[1], mob.y + spot[2], mob.z, spot[3], 1, mob.realm);
		if(bar)
			bar.movable := 0;
			bar.saveonexit := 0; // never outlives a restart
			SetObjProperty(bar, AP_CAGE_BAR_PROP, mob.serial);
			serials.append(bar.serial);
		endif
	endforeach
	SetObjProperty(mob, AP_CAGE_PROP, serials);
	mob.paralyzed := 1;
	SendSysMessage(mob, "You have been caged by staff.", 3, 33);
	AP_Record(staff, mob, "Summoned in a cage");
	return 1;
endfunction

// 1 if the player is in a panel cage now.
function AP_IsCaged(mob)
	if(GetObjProperty(mob, AP_CAGE_PROP))
		return 1;
	endif
	return 0;
endfunction

// Destroys the bars of the player's cage (the recorded ones, plus any bar marked for them within
// 3 tiles). Returns how many went.
function AP_RemoveCageBars(mob)
	var count := 0;
	var serials := GetObjProperty(mob, AP_CAGE_PROP);
	if(TypeOf(serials) == "Array")
		foreach serial in serials
			var bar := SystemFindObjectBySerial(CInt(serial));
			if(bar && CInt(GetObjProperty(bar, AP_CAGE_BAR_PROP)) == CInt(mob.serial))
				if(DestroyItem(bar))
					count := count + 1;
				endif
			endif
		endforeach
	endif
	EraseObjProperty(mob, AP_CAGE_PROP);
	foreach item in ListItemsNearLocation(mob.x, mob.y, mob.z, 3, mob.realm)
		if(CInt(GetObjProperty(item, AP_CAGE_BAR_PROP)) == CInt(mob.serial))
			if(DestroyItem(item))
				count := count + 1;
			endif
		endif
	endforeach
	return count;
endfunction

function AP_DoUncage(staff, mob)
	var count := AP_RemoveCageBars(mob);
	mob.paralyzed := 0;
	SendSysMessage(staff, mob.name + ": cage removed (" + count + " bars).");
	if(mob.connected)
		SendSysMessage(mob, "You have been let out of the cage.", 3, 67);
	endif
	AP_Record(staff, mob, "Cage removed");
	return 1;
endfunction

// Mutes global chat for every player character online from the same IP, plus the character itself
// (2026-12-10: the old .chattimeout multiplied by 60 twice, so 60 "minutes" was 60 hours).
// Never staff (as the old .chattimeout/.chatban, which only touched cmdlevel 0 characters).
function AP_DoChatMute(staff, mob, minutes, reason := "")
	if(mob.cmdlevel > 0)
		SendSysMessage(staff, "Staff can't be chat-muted.");
		return 0;
	endif
	minutes := CInt(minutes);
	if(minutes < 1)
		SendSysMessage(staff, "Give the number of minutes.");
		return 0;
	endif
	var mute_until := ReadGameClock() + minutes * 60;
	SetObjProperty(mob, "#nextchatmsg", mute_until);
	if(mob.ip)
		foreach player in EnumerateOnlineCharacters()
			if(player.ip == mob.ip && !player.cmdlevel)
				SetObjProperty(player, "#nextchatmsg", mute_until);
			endif
		endforeach
	endif
	SendSysMessage(staff, mob.name + " (and anyone on the same IP) can't use chat for " + minutes + " minutes.");
	AP_Record(staff, mob, "Chat muted for " + minutes + " minutes", reason);
	return 1;
endfunction

function AP_DoChatBan(staff, mob, reason := "")
	if(mob.cmdlevel > 0)
		SendSysMessage(staff, "Staff can't be chat-banned.");
		return 0;
	endif
	SetObjProperty(mob, "chatbanned", 1);
	// 2026-12-10 review: the same-IP characters banned along with this one are remembered on it and
	// noted on their own accounts, so lifting the ban frees them too.
	var also := array;
	if(mob.ip)
		foreach player in EnumerateOnlineCharacters()
			if(player.ip == mob.ip && !player.cmdlevel && player.serial != mob.serial)
				SetObjProperty(player, "chatbanned", 1);
				also.append(player.serial);
				AP_Record(staff, player, "Banned from chat (online from the same IP as " + mob.name + ")", reason);
			endif
		endforeach
	endif
	if(also.size())
		SetObjProperty(mob, AP_CHATBAN_ALSO_PROP, also);
	else
		EraseObjProperty(mob, AP_CHATBAN_ALSO_PROP);
	endif
	SendSysMessage(staff, mob.name + " (and " + also.size() + " other character(s) online on the same IP) is banned from chat.");
	AP_Record(staff, mob, "Banned from chat", reason);
	return 1;
endfunction

function AP_DoChatUnban(staff, mob)
	EraseObjProperty(mob, "chatbanned");
	var also := GetObjProperty(mob, AP_CHATBAN_ALSO_PROP);
	EraseObjProperty(mob, AP_CHATBAN_ALSO_PROP);
	var freed := 0;
	if(TypeOf(also) == "Array")
		foreach serial in also
			var other := SystemFindObjectBySerial(CInt(serial), SYSFIND_SEARCH_OFFLINE_MOBILES);
			if(other)
				if(GetObjProperty(other, "chatbanned"))
					EraseObjProperty(other, "chatbanned");
					AP_Record(staff, other, "Chat ban lifted (with " + mob.name + "'s)");
					freed := freed + 1;
				endif
			endif
		endforeach
	endif
	if(freed)
		SendSysMessage(staff, mob.name + " and " + freed + " character(s) banned with them may use chat again.");
	else
		SendSysMessage(staff, mob.name + " may use chat again.");
	endif
	AP_Record(staff, mob, "Chat ban lifted");
	return 1;
endfunction

function AP_DoKick(staff, mob, reason := "")
	AP_Record(staff, mob, "Kicked", reason);
	DisconnectClient(mob);
	SendSysMessage(staff, mob.name + " has been kicked.");
	return 1;
endfunction

// 2026-12-10: `leave_corpse` 1 = a real death for an NPC (corpse, loot, champion and quest steps).
// Without it death.src destroys an NPC's corpse at once ("guardkill"): no corpse, no loot. Players
// are unchanged.
function AP_DoKill(staff, mob, leave_corpse := 0)
	if(mob.dead)
		SendSysMessage(staff, mob.name + " is dead already.");
		return 0;
	endif
	RevokePrivilege(mob, "invul");
	if(leave_corpse && mob.npctemplate)
		AP_Record(staff, mob, "Killed (corpse left)");
		EraseObjProperty(mob, "guardkill");
	else
		AP_Record(staff, mob, "Killed");
		SetObjProperty(mob, "guardkill", 1);
	endif
	// 2026-12-12: the staff member is the killer, so death code (paragon kill counts and
	// announcements) sees a staff kill instead of the last player who hit the NPC
	if(mob.npctemplate)
		SetObjProperty(mob, "KilledBy", staff.name);
		SetObjProperty(mob, "KilledBySerial", staff.serial);
	endif
	mob.kill(); // NPC callers (.kill) warn the spawn manager first
	return 1;
endfunction

// account.Ban() also disconnects every character of the account that is online.
// 2026-12-27: `days` 0 = for good; otherwise :accounts:acctWatcher lifts the ban when the days are over.
function AP_DoBan(staff, mob, reason := "", days := 0)
	var account := AP_AccountOf(mob);
	if(!account)
		SendSysMessage(staff, "That character has no account.");
		return 0;
	endif
	var how_long := "";
	if(days > 0)
		how_long := " for " + days + " day";
		if(days > 1)
			how_long := how_long + "s";
		endif
		account.SetProp(PROPID_ACCOUNT_BAN_RELEASE_TIME, POLCore().systime + days * 86400);
	else
		account.EraseProp(PROPID_ACCOUNT_BAN_RELEASE_TIME);
	endif
	AP_Record(staff, mob, "Account banned" + how_long, reason, "account " + account.name);
	account.Ban();
	SendSysMessage(staff, "Account " + account.name + " is banned" + how_long + ".");
	return 1;
endfunction

function AP_DoUnban(staff, account, reason := "")
	var res := account.Unban();
	if(!res)
		SendSysMessage(staff, "Could not unban " + account.name + ": " + res.errortext);
		return 0;
	endif
	account.EraseProp(PROPID_ACCOUNT_BAN_RELEASE_TIME);
	AP_RecordAccount(staff, account, "Account unbanned", reason);
	SendSysMessage(staff, "Account " + account.name + " is unbanned.");
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Travel
///////////////////////////////////////////////////////////////////////////

// Offline: their logout spot.
function AP_DoGoto(staff, mob)
	MoveObjectToLocation(staff, mob.x, mob.y, mob.z, mob.realm, MOVEOBJECT_FORCELOCATION);
	LogCommand(staff, AP_RunningScriptName(), mob.name + "/" + mob.serial, "Went to " + mob.x + "," + mob.y + "," + mob.z + " " + mob.realm);
	return 1;
endfunction

// Works offline too: the character logs in where you stood.
function AP_DoSummon(staff, mob)
	MoveObjectToLocation(mob, staff.x, staff.y, staff.z, staff.realm, MOVEOBJECT_FORCELOCATION);
	AP_Record(staff, mob, "Summoned to " + staff.x + "," + staff.y + "," + staff.z + " " + staff.realm);
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Fixes
///////////////////////////////////////////////////////////////////////////

function AP_DoResurrect(staff, mob)
	if(!mob.dead)
		SendSysMessage(staff, mob.name + " is not dead.");
		return 0;
	endif
	Resurrect(mob);
	mob.color := mob.truecolor;
	AP_Record(staff, mob, "Resurrected");
	return 1;
endfunction

// Full HP, mana and stamina, and no hunger.
function AP_DoRefresh(staff, mob)
	SetHP(mob, GetMaxHP(mob));
	SetMana(mob, GetMaxMana(mob));
	SetStamina(mob, GetMaxStamina(mob));
	SetObjProperty(mob, "hunger", 0);
	AP_Record(staff, mob, "Refreshed (HP, mana, stamina, hunger)");
	return 1;
endfunction

// .gbs: drop any STR/DEX/INT/AR mod not explained by worn items; clear a stuck liche form; give a
// player back their true body and colour.
function AP_DoClearMods(staff, mob)
	var ts := 0, td := 0, ti := 0, ta := 0;
	foreach it in ListEquippedItems(mob)
		ts := ts - CInt(GetObjProperty(it, "str"));
		td := td - CInt(GetObjProperty(it, "dex"));
		if(!GetObjProperty(it, "MageNoDex"))	// 2026-12-29: a Mage loses no dexterity from what they wear
			td := td - CInt(GetObjProperty(it, "DefaultDex"));
		endif
		ti := ti - CInt(GetObjProperty(it, "int"));
		ta := ta - CInt(GetObjProperty(it, "ArBonus"));
	endforeach
	var amt := GetStrengthMod(mob);
	if(amt)
		SetStrengthMod(mob, GetStrengthMod(mob) - (amt + ts));
	endif
	amt := GetDexterityMod(mob);
	if(amt)
		SetDexterityMod(mob, GetDexterityMod(mob) - (amt + td));
	endif
	amt := GetIntelligenceMod(mob);
	if(amt)
		SetIntelligenceMod(mob, GetIntelligenceMod(mob) - (amt + ti));
	endif
	amt := mob.ar_mod + ta;
	if(amt)
		mob.ar_mod := mob.ar_mod - amt;
	endif
	if(GetObjProperty(mob, "IsLiche"))
		EraseObjProperty(mob, "IsLiche");
		if(GetObjProperty(mob, "Type") == "Undead")
			EraseObjProperty(mob, "Type");
		endif
	endif
	if(mob.cmdlevel < 1)
		if(mob.graphic != mob.trueobjtype)
			mob.graphic := mob.trueobjtype;
		endif
		if(mob.color != mob.truecolor)
			mob.color := mob.truecolor;
		endif
	endif
	SendSysMessage(staff, "Bugged stat mods cleared on " + mob.name + ".");
	AP_Record(staff, mob, "Cleared bugged stat mods");
	return 1;
endfunction

function AP_DoRemoveRace(staff, mob)
	if(!RemoveRace(mob))	// 2026-12-17: also gives the skin back; truecolor held the race's colour, so they kept it
		SendSysMessage(staff, mob.name + " has no race.");
		return 0;
	endif
	SendSysMessage(staff, "Race removed from " + mob.name + ".");
	SendSysMessage(mob, "Your race has been removed.");
	AP_Record(staff, mob, "Race removed");
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Account and edits
///////////////////////////////////////////////////////////////////////////

// on = 1 restores [RPer] status (only for someone who has been an RPer), 0 removes it.
function AP_DoRPer(staff, mob, on)
	if(on)
		if(!GetObjProperty(mob, "WasRPer"))
			SendSysMessage(staff, mob.name + " isn't part of the [RPer] faction.");
			return 0;
		endif
		SetObjProperty(mob, "IsRPer", 1);
		SendSysMessage(mob, "RPer status restored.", 3, 67);
		AP_Record(staff, mob, "RPer status restored");
	else
		if(!GetObjProperty(mob, "IsRPer"))
			SendSysMessage(staff, mob.name + " isn't an [RPer] right now.");
			return 0;
		endif
		EraseObjProperty(mob, "IsRPer");
		SetObjProperty(mob, "WasRPer", 1);
		SendSysMessage(mob, "RPer status removed.", 3, 33);
		AP_Record(staff, mob, "RPer status removed");
	endif
	SendSysMessage(staff, "Done.");
	return 1;
endfunction

// Returns the new password, or 0.
function AP_DoResetPassword(staff, account)
	var newpw := "temp" + RandomInt(1000);
	var res := account.SetPassword(newpw);
	if(res == error)
		SendSysMessage(staff, "Could not reset the password: " + res.errortext);
		return 0;
	endif
	AP_RecordAccount(staff, account, "Password reset");
	SendSysMessage(staff, "Account " + account.name + ": password reset to " + newpw, 3, 53);
	return newpw;
endfunction

function AP_DoRename(staff, mob, newname)
	newname := CStr(newname);
	if(!newname)
		return 0;
	endif
	// 2026-12-24: a player's new name passes the same check as at login
	if(mob.acct)
		var verdict := CheckName(newname, mob);
		if(verdict != 1)
			SendSysMessage(staff, "The name you chose is either in use, or invalid (" + verdict[2] + ").");
			return 0;
		endif
	endif
	var oldname := mob.name;
	SetObjProperty(mob, "OldName", oldname);
	RecordCharacterNameChange(mob, newname, ADMINPANEL_INITIATOR_STAFF);
	mob.name := newname;
	if(mob.connected)
		PrintTextAbove(mob, "I was known as " + oldname + " and now I'm known as " + newname);
	endif
	AP_Record(staff, mob, "Renamed from " + oldname);
	return 1;
endfunction

function AP_DoChangeSex(staff, mob)
	// 2026-12-19: keeps the body family (an elf stays an elf); any other body becomes human as before
	var sex_family := RB_FamilyOfBody(mob.trueobjtype);
	if(sex_family == "")
		sex_family := "human";
	endif
	if(mob.gender == 1)
		mob.gender := 0;
	else
		mob.gender := 1;
	endif
	RB_SetBody(mob, RB_BodyFor(sex_family, mob.gender));
	SendSysMessage(staff, mob.name + "'s sex has been changed.");
	AP_Record(staff, mob, "Sex changed");
	return 1;
endfunction

function AP_DoSkinColour(staff, mob, colour)
	colour := CInt(colour);
	mob.truecolor := colour;
	mob.color := colour;
	SendSysMessage(staff, mob.name + "'s skin colour is now " + colour + ".");
	AP_Record(staff, mob, "Skin colour set to " + colour);
	return 1;
endfunction

function AP_DoBodyGraphic(staff, mob, body)
	body := CInt(body);
	if(!body)
		return 0;
	endif
	if(RB_FamilyOfBody(body) != "")	// 2026-12-19: a human, elf or gargoyle body also sets .race (and a ghost gets its ghost)
		RB_SetBody(mob, body);
	else
		mob.trueobjtype := body;
		mob.graphic := body;
	endif
	SendSysMessage(staff, mob.name + "'s body is now " + Hex(body) + ".");
	AP_Record(staff, mob, "Body graphic set to " + Hex(body));
	return 1;
endfunction
