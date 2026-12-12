/////////////////////////////////////////////////////////////////////////////
//
// powerhour.inc - shared constants and helpers for the powerhour package.
// 2026-10-08: ported from ZH2.5 Patch 1.1.4 (personal helpers adapted to ZH3.0's resume model).
//
// Server-wide ("global") powerhour state lives in global properties so it
// survives a restart. The scheduler (powerhour.src) owns every state
// transition; .phadmin only writes requests/settings and nudges it.
//
//   PHP / PHC / PHS      - the active type flag (read by the paragon spawn roll / crafting / skill code)
//                          2026-12-11: PHP (Paragon Hour) replaced PHH (Hunting): paragon spawn rates are
//                          multiplied for the hour (paragon.cfg PowerHourRate); the loot doubling is gone.
//   PH_EndTime           - systime at which the active powerhour ends
//   PH_Source            - what started it: "scheduled", "bonus" or "admin"
//   PH_Pending           - type currently in its 2-minute warning
//   PH_PendingSource     - PH_Source of that pending powerhour (so a restart keeps it)
//   PH_Request           - type an admin asked to start (consumed by the scheduler)
//   PH_SecondChance      - 1 when a bonus powerhour has been granted and is waiting to start
//   PH_StartTime         - weekly schedule anchor (absent = the original Sunday 19:00 GMT)
//   PH_LastSlot          - the most recent weekly slot already run or written off
//   PH_SchedulerPID      - pid of the running scheduler script
//
// Personal powerhour state lives on the character: #PPHC/#PPHS (the
// active type), pph_use_time and pph_use_weekday (the weekly lock, saved),
// pph_active_type (durable copy of the active type, so logon.src can resume
// the hour through resumeph.src), #PPHPid (the sleeping timer script) and
// #SettingPH (gump open). setph.src, resumeph.src and logon.src own those.
//
/////////////////////////////////////////////////////////////////////////////

use uo;
use os;
use basic;

include "include/client";

const PH_MINUTE := 60;
const PH_HOUR   := 3600;
const PH_DAY    := 86400;
const PH_WEEK   := 604800;

// 2018/11/25 19:00 GMT (a Sunday) - the original hard-coded weekly anchor.
const PH_DEFAULT_START_TIME := 1543172400;
// 2018/11/25 00:00 GMT - Sunday midnight, used to rebuild an anchor from weekday/hour/minute.
const PH_REFERENCE_SUNDAY := 1543104000;

const PH_DURATION        := 3600; // seconds a powerhour lasts
const PH_WARNING_SECONDS := 120;  // broadcast lead time before a powerhour starts
const PH_TICK_SECONDS    := 60;   // scheduler poll interval
// 2026-10-08: a weekly slot skipped because another powerhour was running (or the server was down)
// still runs if the scheduler is free within this long after it; later than that it is written off.
const PH_CATCHUP_SECONDS := 21600;
// 2026-10-08: an active powerhour whose end passed more than this long before a boot is cleared quietly.
const PH_STALE_END_SECONDS := 1800;

const PH_TYPE_NONE  := 0;
const PH_TYPE_PARAGON := 1;	// 2026-12-11: was PH_TYPE_HUNT; same number, so the weekly Random(3)+1 roll is unchanged
const PH_TYPE_RES   := 2;
const PH_TYPE_SKILL := 3;

const PH_GPROP_PARAGON    := "PHP";	// 2026-12-11: the Paragon Hour (pkg/systems/paragon reads it as PARAGON_GPROP_HOUR)
const PH_GPROP_OLD_HUNT   := "PHH";	// the retired Hunting hour: only ever erased now
const PH_GPROP_RES        := "PHC";
const PH_GPROP_SKILL      := "PHS";
const PH_GPROP_END_TIME   := "PH_EndTime";
const PH_GPROP_SOURCE     := "PH_Source";
const PH_GPROP_PENDING    := "PH_Pending";
const PH_GPROP_PENDING_SOURCE := "PH_PendingSource";
const PH_GPROP_REQUEST    := "PH_Request";
const PH_GPROP_SECOND     := "PH_SecondChance";
const PH_GPROP_START_TIME := "PH_StartTime";
const PH_GPROP_SCHEDULER  := "PH_SchedulerPID";
const PH_GPROP_LAST_SLOT  := "PH_LastSlot";

const PH_SOURCE_SCHEDULED := "scheduled";
const PH_SOURCE_BONUS     := "bonus";
const PH_SOURCE_ADMIN     := "admin";

const PH_SCHEDULER_SCRIPT := ":powerhour:powerhour";
const PH_WAKE_EVENT       := "ph_wake";

const PPH_PROP_OLD_HUNT := "#PPHH";	// 2026-12-11: the retired personal Hunting hour: only ever erased now
const PPH_PROP_RES      := "#PPHC";
const PPH_PROP_SKILL    := "#PPHS";
const PPH_PROP_USE_TIME := "pph_use_time";
const PPH_PROP_WEEKDAY  := "pph_use_weekday";
const PPH_PROP_SETTING  := "#SettingPH";
const PPH_PROP_PID      := "#PPHPid";
const PPH_PROP_ACTIVE   := "pph_active_type";

const PH_BROADCAST_COLOR := 1176;
const PH_MSG_COLOR_GOOD  := 2601;
const PH_MSG_COLOR_BAD   := 2595;

///////////////////////////////////////////////////////////////////////////
// Types
///////////////////////////////////////////////////////////////////////////

function PH_TypeName(ph_type)
	case(CInt(ph_type))
		PH_TYPE_PARAGON: return "Paragon";
		PH_TYPE_RES:   return "Half-resources";
		PH_TYPE_SKILL: return "Double skillgain";
	endcase
	return "Unknown";
endfunction

// Global property that flags this type as the active server-wide powerhour.
function PH_GlobalProp(ph_type)
	case(CInt(ph_type))
		PH_TYPE_PARAGON: return PH_GPROP_PARAGON;
		PH_TYPE_RES:   return PH_GPROP_RES;
		PH_TYPE_SKILL: return PH_GPROP_SKILL;
	endcase
	return "";
endfunction

function PH_IsValidType(ph_type)
	ph_type := CInt(ph_type);
	return (ph_type >= PH_TYPE_PARAGON && ph_type <= PH_TYPE_SKILL);
endfunction

// 2026-12-11: a personal powerhour can only be Half-resources or Double skillgain. The Paragon Hour is
// server-wide by nature (it changes what spawns), and the personal Hunting hour went with the Hunting hour.
function PPH_IsValidType(ph_type)
	ph_type := CInt(ph_type);
	return (ph_type == PH_TYPE_RES || ph_type == PH_TYPE_SKILL);
endfunction

///////////////////////////////////////////////////////////////////////////
// Server-wide powerhour state
///////////////////////////////////////////////////////////////////////////

function PH_ActiveType()
	if(GetGlobalProperty(PH_GPROP_PARAGON))
		return PH_TYPE_PARAGON;
	elseif(GetGlobalProperty(PH_GPROP_RES))
		return PH_TYPE_RES;
	elseif(GetGlobalProperty(PH_GPROP_SKILL))
		return PH_TYPE_SKILL;
	endif
	return PH_TYPE_NONE;
endfunction

function PH_EndTime()
	return CInt(GetGlobalProperty(PH_GPROP_END_TIME));
endfunction

function PH_SecondsRemaining(time_now)
	var end_time := PH_EndTime();
	if(!end_time)
		return 0;
	endif
	var left := end_time - CInt(time_now);
	if(left < 0)
		left := 0;
	endif
	return left;
endfunction

function PH_PendingType()
	return CInt(GetGlobalProperty(PH_GPROP_PENDING));
endfunction

function PH_RequestedType()
	return CInt(GetGlobalProperty(PH_GPROP_REQUEST));
endfunction

function PH_BonusPending()
	return CInt(GetGlobalProperty(PH_GPROP_SECOND));
endfunction

// Clears everything that describes the active server-wide powerhour.
function PH_ClearActive()
	EraseGlobalProperty(PH_GPROP_PARAGON);
	EraseGlobalProperty(PH_GPROP_OLD_HUNT);
	EraseGlobalProperty(PH_GPROP_RES);
	EraseGlobalProperty(PH_GPROP_SKILL);
	EraseGlobalProperty(PH_GPROP_END_TIME);
	EraseGlobalProperty(PH_GPROP_SOURCE);
endfunction

///////////////////////////////////////////////////////////////////////////
// Weekly schedule
///////////////////////////////////////////////////////////////////////////

function PH_GetStartTime()
	var start_time := CInt(GetGlobalProperty(PH_GPROP_START_TIME));
	if(start_time <= 0)
		start_time := PH_DEFAULT_START_TIME;
	endif
	return start_time;
endfunction

// 0 = Sunday ... 6 = Saturday, in GMT. Epoch day 0 (1970-01-01) was a Thursday.
function PH_WeekdayOf(secs)
	return (CInt(CInt(secs) / PH_DAY) + 4) % 7;
endfunction

function PH_WeekdayName(weekday)
	var names := {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
	weekday := CInt(weekday);
	if(weekday < 0 || weekday > 6)
		return "?";
	endif
	return names[weekday + 1];
endfunction

// Breaks the schedule anchor into weekday (0-6), hour (0-23) and minute (0-59), all GMT.
function PH_GetSchedule(byref ph_weekday, byref ph_hour, byref ph_minute)
	var offset := (PH_GetStartTime() - PH_REFERENCE_SUNDAY) % PH_WEEK;
	if(offset < 0)
		offset := offset + PH_WEEK;
	endif
	ph_weekday := offset / PH_DAY;
	ph_hour    := (offset % PH_DAY) / PH_HOUR;
	ph_minute  := (offset % PH_HOUR) / PH_MINUTE;
	return 1;
endfunction

// Stores a new weekly schedule. Returns the new anchor, or 0 if the values are out of range.
function PH_SetSchedule(ph_weekday, ph_hour, ph_minute)
	ph_weekday := CInt(ph_weekday);
	ph_hour    := CInt(ph_hour);
	ph_minute  := CInt(ph_minute);
	if(ph_weekday < 0 || ph_weekday > 6 || ph_hour < 0 || ph_hour > 23 || ph_minute < 0 || ph_minute > 59)
		return 0;
	endif
	var anchor := PH_REFERENCE_SUNDAY + (ph_weekday * PH_DAY) + (ph_hour * PH_HOUR) + (ph_minute * PH_MINUTE);
	SetGlobalProperty(PH_GPROP_START_TIME, anchor);
	// 2026-10-08: a moved schedule must not "catch up" a slot that only exists under the new time.
	// Only ever moved forward: saving during the 2-minute warning must not un-mark the slot now starting.
	var previous := PH_PreviousSlot(POLCore().systime);
	if(previous > PH_LastSlot())
		SetGlobalProperty(PH_GPROP_LAST_SLOT, previous);
	endif
	return anchor;
endfunction

// e.g. "Sunday 19:00 GMT"
function PH_ScheduleString()
	var ph_weekday, ph_hour, ph_minute;
	PH_GetSchedule(ph_weekday, ph_hour, ph_minute);
	return PH_WeekdayName(ph_weekday) + " " + PH_TwoDigits(ph_hour) + ":" + PH_TwoDigits(ph_minute) + " GMT";
endfunction

function PH_TwoDigits(number)
	number := CInt(number);
	if(number < 10)
		return "0" + number;
	endif
	return CStr(number);
endfunction

// Seconds until the next scheduled powerhour moment (1 .. PH_WEEK).
function PH_SecondsUntilScheduled(time_now)
	var elapsed := (CInt(time_now) - PH_GetStartTime()) % PH_WEEK;
	if(elapsed < 0)
		elapsed := elapsed + PH_WEEK;
	endif
	return PH_WEEK - elapsed;
endfunction

// 2026-10-08: the upcoming weekly slot (systime), and the one before it.
function PH_NextSlot(time_now)
	return CInt(time_now) + PH_SecondsUntilScheduled(time_now);
endfunction

function PH_PreviousSlot(time_now)
	return PH_NextSlot(time_now) - PH_WEEK;
endfunction

function PH_LastSlot()
	return CInt(GetGlobalProperty(PH_GPROP_LAST_SLOT));
endfunction

// True while we are inside the warning window just before the scheduled moment.
function PH_InWarningWindow(time_now)
	return (PH_SecondsUntilScheduled(time_now) <= PH_WARNING_SECONDS);
endfunction

// "2 days, 3 hours and 4 minutes" / "5 minutes" / "less than a minute"
function PH_FormatDuration(secs, show_seconds := 0)
	secs := CInt(secs);
	if(secs < 0)
		secs := 0;
	endif
	var days    := secs / PH_DAY;
	var hours   := (secs % PH_DAY) / PH_HOUR;
	var minutes := (secs % PH_HOUR) / PH_MINUTE;
	var seconds := secs % PH_MINUTE;

	var parts := {};
	if(days)
		parts.append(CStr(days) + PH_Plural(days, " day"));
	endif
	if(hours)
		parts.append(CStr(hours) + PH_Plural(hours, " hour"));
	endif
	if(minutes)
		parts.append(CStr(minutes) + PH_Plural(minutes, " minute"));
	endif
	if(show_seconds && seconds)
		parts.append(CStr(seconds) + PH_Plural(seconds, " second"));
	endif

	if(!parts.size())
		if(show_seconds)
			return "0 seconds";
		endif
		return "less than a minute";
	endif

	var text := "";
	var i;
	for(i := 1; i <= parts.size(); i := i + 1)
		if(i > 1)
			if(i == parts.size())
				text := text + " and ";
			else
				text := text + ", ";
			endif
		endif
		text := text + parts[i];
	endfor
	return text;
endfunction

function PH_Plural(count, word)
	if(CInt(count) == 1)
		return word;
	endif
	return word + "s";
endfunction

///////////////////////////////////////////////////////////////////////////
// Scheduler process
///////////////////////////////////////////////////////////////////////////

// The running scheduler process, or 0.
function PH_FindScheduler()
	var pid := CInt(GetGlobalProperty(PH_GPROP_SCHEDULER));
	if(!pid)
		return 0;
	endif
	var process := GetProcess(pid);
	if(!process)
		return 0;
	endif
	// Guard against pid reuse by an unrelated script after a restart.
	var name := CStr(process.name);
	if(!Find(name, "powerhour/powerhour", 1) && !Find(name, "powerhour\\powerhour", 1))
		return 0;
	endif
	return process;
endfunction

// The running scheduler, starting it if it is not running. Returns the process ref or 0.
function PH_EnsureScheduler()
	var process := PH_FindScheduler();
	if(process)
		return process;
	endif
	process := Start_Script(PH_SCHEDULER_SCRIPT);
	if(!process)
		return 0;
	endif
	return process;
endfunction

// Wakes the scheduler so it acts on a request/setting change now instead of on its next tick.
function PH_NudgeScheduler()
	var process := PH_EnsureScheduler();
	if(!process)
		return 0;
	endif
	var ev := struct;
	ev.+type := PH_WAKE_EVENT;
	process.sendevent(ev);
	return 1;
endfunction

///////////////////////////////////////////////////////////////////////////
// Personal powerhour
///////////////////////////////////////////////////////////////////////////

function PPH_ActiveType(who)
	if(GetObjProperty(who, PPH_PROP_RES))
		return PH_TYPE_RES;
	elseif(GetObjProperty(who, PPH_PROP_SKILL))
		return PH_TYPE_SKILL;
	endif
	return PH_TYPE_NONE;
endfunction

function PPH_UseTime(who)
	return CInt(GetObjProperty(who, PPH_PROP_USE_TIME));
endfunction

function PPH_UseWeekday(who)
	return CInt(GetObjProperty(who, PPH_PROP_WEEKDAY));
endfunction

// Seconds left on the character's active personal powerhour (0 if none).
function PPH_SecondsRemaining(who, time_now)
	if(!PPH_ActiveType(who))
		return 0;
	endif
	var left := PPH_UseTime(who) + PH_DURATION - CInt(time_now);
	if(left < 0)
		left := 0;
	endif
	return left;
endfunction

// The weekly lock lifts on the first Sunday 00:00 GMT after the last use, or a full
// week after it if it was used on a Sunday. .setph and .ph both use this one copy (2026-10-08).
// 2026-10-19: one reset time for the rule and the countdown. The old rule mixed a weekday test
// with a 7-day test, so a week later, on the use weekday, the lock came back until the use hour
// while .ph said "less than a minute". The weekday is now taken from the use time itself.
function PPH_ResetTime(who)
	var use_time := PPH_UseTime(who);
	if(!use_time)
		return 0;
	endif
	var use_weekday := PH_WeekdayOf(use_time);
	if(use_weekday == 0)
		return use_time + PH_WEEK + 1;
	endif
	return (CInt(use_time / PH_DAY) + (7 - use_weekday)) * PH_DAY;
endfunction

function PPH_IsEligible(who, time_now)
	return (CInt(time_now) >= PPH_ResetTime(who));
endfunction

// Seconds until PPH_IsEligible() becomes true (0 if it already is).
function PPH_SecondsUntilEligible(who, time_now)
	var left := PPH_ResetTime(who) - CInt(time_now);
	if(left < 0)
		left := 0;
	endif
	return left;
endfunction

// 2026-10-08: the three type flags, cleared together everywhere a personal powerhour stops.
function PPH_ClearFlags(who)
	EraseObjProperty(who, PPH_PROP_OLD_HUNT);
	EraseObjProperty(who, PPH_PROP_RES);
	EraseObjProperty(who, PPH_PROP_SKILL);
	return 1;
endfunction

// 2026-10-08: the end of a personal powerhour (activateph and resumeph used to each carry a copy):
// the "has ended" message if one is still active, then every runtime flag of it. The weekly lock
// (pph_use_time / pph_use_weekday) stays.
function PPH_Finish(who)
	var active := PPH_ActiveType(who);
	if(active)
		SendSysMessage(who, "Your " + PH_TypeName(active) + " Powerhour has ended!", FONT_BOLD, PH_MSG_COLOR_BAD);
	endif
	PPH_ClearFlags(who);
	EraseObjProperty(who, PPH_PROP_SETTING);
	EraseObjProperty(who, PPH_PROP_PID);
	EraseObjProperty(who, PPH_PROP_ACTIVE);
	return 1;
endfunction
