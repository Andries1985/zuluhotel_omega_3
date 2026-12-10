// Panel preselect: lets .adminpanel start an existing staff command with the player already
// chosen, instead of that command's target cursor (2026-12-10).
//
// The panel calls AP_SetPanelPick(who, player, "silence", text, reason) and then
// Start_Script()s the command. The command replaces its `Target(who)` with
// `AP_TargetOrPick(who)` (or TargetCoordinates with AP_TargetCoordsOrPick), and reads
// AP_PanelText(who, text) before that if it takes an argument. A pick is only taken by the
// script it was made for, only within AP_PICK_SECONDS, and only once, so typing the command
// by hand afterwards still gives the normal cursor; the first read takes the pick. Typed commands behave exactly as before.
//
// Light on purpose (uo/os/basic only): many commands include it.
use uo;
use os;
use basic;

const AP_PICK_PROP := "#AdminPanelPick";
const AP_PICK_SECONDS := 15;

// The pick, once this script has taken it (2026-12-10 review: the first read now removes it from
// the staff member, so a command that reads the text and then stops can't leave it for the next
// typed command). Literals only: these run at the start of every including script.
var ap_panel_pick_taken := 0;
var ap_panel_pick := 0;

// Leave a pick for the command named `script_name` (its file name without path or extension,
// e.g. "silence"). `text` stands in for the command's typed argument; `reason` is the reason the
// panel already asked for, if any.
function AP_SetPanelPick(who, mob, script_name, text := "", reason := "")
	var pick := struct;
	pick.+serial := 0; // `mob` 0: a command that takes only words (.akill 10), no target
	if(mob)
		pick.serial := CInt(mob.serial);
	endif
	pick.+script := Lower(CStr(script_name));
	pick.+text := CStr(text);
	pick.+reason := CStr(reason);
	pick.+expires := ReadGameClock() + AP_PICK_SECONDS;
	SetObjProperty(who, AP_PICK_PROP, pick);
endfunction

// The running script's file name, lower case, without folders or ".ecl".
function AP_RunningScriptName()
	var parts := SplitWords(Lower(CStr(GetProcess(GetPid()).name)), "/");
	var base := parts[parts.size()];
	if(!base)
		return "";
	endif
	if(Len(base) > 4 && base[Len(base) - 3, 4] == ".ecl")
		base := base[1, Len(base) - 4];
	endif
	return base;
endfunction

// The pick left for THIS script, or 0. The first call takes it off the staff member; later calls in
// the same run see the same pick.
function AP_PeekPanelPick(who)
	if(ap_panel_pick_taken)
		return ap_panel_pick;
	endif
	ap_panel_pick_taken := 1;
	var pick := GetObjProperty(who, AP_PICK_PROP);
	if(!pick)
		return 0;
	endif
	if(ReadGameClock() > CInt(pick.expires))
		EraseObjProperty(who, AP_PICK_PROP);
		return 0;
	endif
	if(pick.script != AP_RunningScriptName())
		return 0;
	endif
	EraseObjProperty(who, AP_PICK_PROP);
	ap_panel_pick := pick;
	return pick;
endfunction

// 1 if this run was started by the panel with a player picked.
function AP_FromPanel(who)
	if(AP_PeekPanelPick(who))
		return 1;
	endif
	return 0;
endfunction

// The panel's stand-in for the typed argument, or `text` as typed.
function AP_PanelText(who, text)
	var pick := AP_PeekPanelPick(who);
	if(pick)
		return pick.text;
	endif
	return text;
endfunction

// The reason the panel asked for, or "".
function AP_PanelReason(who)
	var pick := AP_PeekPanelPick(who);
	if(pick)
		return pick.reason;
	endif
	return "";
endfunction

// The picked player (online or offline), or the normal target cursor. The picked player is used
// once; a second target in the same command gets the cursor.
function AP_TargetOrPick(who, options := TGTOPT_CHECK_LOS + TGTOPT_NEUTRAL)
	var pick := AP_PeekPanelPick(who);
	if(pick && pick.serial)
		ap_panel_pick.serial := 0;
		var mob := SystemFindObjectBySerial(pick.serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(mob)
			return mob;
		endif
		// 2026-12-10 review: the panel chose someone who is gone now (an NPC that died, a deleted
		// character). Never fall back to the cursor: the next thing clicked would get the action.
		SendSysMessage(who, "The one the panel picked no longer exists. Cancelled.");
		return 0;
	endif
	return Target(who, options);
endfunction

// TargetCoordinates() stand-in: a struct with .mobile/.x/.y/.z/.realm for the picked player,
// or the normal coordinates cursor.
function AP_TargetCoordsOrPick(who)
	var pick := AP_PeekPanelPick(who);
	if(pick && pick.serial)
		ap_panel_pick.serial := 0;
		var mob := SystemFindObjectBySerial(pick.serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(mob)
			var tgt := struct;
			tgt.+mobile := mob;
			tgt.+item := 0;
			tgt.+x := mob.x;
			tgt.+y := mob.y;
			tgt.+z := mob.z;
			tgt.+realm := mob.realm;
			return tgt;
		endif
		SendSysMessage(who, "The one the panel picked no longer exists. Cancelled."); // as AP_TargetOrPick
		return 0;
	endif
	return TargetCoordinates(who);
endfunction
