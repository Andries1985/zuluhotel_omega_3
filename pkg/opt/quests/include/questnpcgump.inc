// Per-NPC quest-giver interaction. Any quest-giver NPC's AI script just
// needs to call HandleQuestGiverSpeech(me, event) from its SYSEVENT_SPEECH
// case and set a "QuestGiverTag" CProp matching a quest's Giver field in
// quests.cfg -- the gump/offer/accept flow itself is fully generic.
use uo;
use os;
use cfgfile;

include ":mdgumps:gumps_ex";
include ":quests:queststate";
include ":quests:questpkg_gumpstyle";

const QNPC_BTN_CLOSE := 0;
const QNPC_BTN_ACCEPT := 1;
const QNPC_BTN_DECLINE := 2;
const QNPC_SELECT_OFFSET := 1000;

function HandleQuestGiverSpeech(me, event)

	if(event.text["quest"] || event.text["Quest"] || event.text["QUEST"])
		//QP_Debug("[QuestPkg] HandleQuestGiverSpeech: "+event.source.name+" said 'quest' to "+me.name);
		TurnToward(event.source);
		OpenQuestGiverWindow(me, event.source);
	endif

	return 1;
endfunction

// 2026-12-21 (review): the window runs in its own script (:quests:giverwindow), one per player and giver.
// It used to run in the giver's own AI, which then answered nobody else until that player closed it.
function OpenQuestGiverWindow(npc, who)

	var prop_name := "#QuestWindow"+CStr(npc.serial);
	var running := CInt(GetObjProperty(who, prop_name));
	if(running)
		if(GetProcess(running))
			SendSysMessage(who, "You are already talking to "+npc.name+".", 3, 73);
			return 0;
		endif
	endif

	var proc := Start_Script(":quests:giverwindow", array{npc, who});
	SetObjProperty(who, prop_name, proc.pid);

	return 1;
endfunction

function ShowQuestGiverGump(npc, who)

	var giver_tag := GetObjProperty(npc, "QuestGiverTag");
	if(!giver_tag)
		//QP_Debug("[QuestPkg] ShowQuestGiverGump: "+npc.name+" has no QuestGiverTag CProp, nothing to offer");
		return 0;
	endif

	var cfg := QP_GetQuestsCfg();
	var ids := GetConfigIntKeys(cfg);

	while(1)
		var gump := GFCreateGump();
		GFPage(gump, 0);
		QuestPkg_DrawOsiFrame(gump);
		GFTextLine(gump, 130, 48, 1152, npc.name);

		var y := 90;
		var offered := 0;
		var selectable := dictionary;
		var known_state := QP_GetState(who);

		foreach questid in ids
			var elem := QP_GetQuestElem(questid, cfg);
			if(elem.errortext || GetConfigString(elem, "Giver") != giver_tag)
				continue;
			endif

			offered := 1;

			// 2026-12-21 (review): each asked once, out of the one record loaded above (ready implies active)
			var is_active := QP_IsQuestActive(who, questid, known_state);
			var is_completed := QP_IsQuestCompleted(who, questid, known_state);
			var cooldown_left := QP_CooldownRemaining(who, questid, known_state);

			if(is_completed && !CInt(GetConfigString(elem, "Repeatable")))
				GFTextLine(gump, 95, y, 999, GetConfigString(elem, "Name")+" (completed)");
			elseif(!is_active && !QP_MeetsStandingGate(who, elem))	// 2026-12-15
				GFTextLine(gump, 95, y, 999, GetConfigString(elem, "Name")+" (requires "+CStr(CInt(GetConfigString(elem, "MinStanding")))+" standing)");
			elseif(!is_active && !QP_MeetsSkillGate(who, elem))
				GFTextLine(gump, 95, y, 999, GetConfigString(elem, "Name")+" (requires "+CStr(CInt(GetConfigString(elem, "MinSkill")))+" skill)");
			elseif(!is_active && cooldown_left > 0)
				GFTextLine(gump, 95, y, 999, GetConfigString(elem, "Name")+" (ready again in "+QP_FormatCooldown(cooldown_left)+")");
			else
				var retval := QNPC_SELECT_OFFSET + CInt(questid);
				GFAddButton(gump, 95, y, 4005, 4007, GF_CLOSE_BTN, retval);
				selectable[retval] := CInt(questid);

				var label := GetConfigString(elem, "Name");
				if(QP_IsQuestReadyToTurnIn(who, questid, known_state))
					label := label + " (ready to turn in)";
				elseif(is_active)
					label := label + " (in progress)";
				elseif(is_completed)
					label := label + " (completed - repeatable)";
				endif
				GFTextLine(gump, 130, y+2, 1152, label);
			endif

			y := y + 30;
		endforeach

		if(!offered)
			GFTextLine(gump, 95, y, 999, "I have nothing for you right now.");
		endif

		GFAddButton(gump, 310, 70, 4017, 4019, GF_CLOSE_BTN, QNPC_BTN_CLOSE);

		var data := GFSendGump(who, gump);
		if(!data || data[0] == QNPC_BTN_CLOSE)
			return 0;
		endif

		var picked_questid := selectable[data[0]];
		if(!picked_questid)
			return 0;
		endif

		known_state := QP_GetState(who);	// 2026-12-21 (review): fresh, the window may have been open for a while
		if(QP_IsQuestReadyToTurnIn(who, picked_questid, known_state))
			ShowQuestTurnInGump(who, picked_questid, cfg);
		elseif(QP_IsQuestActive(who, picked_questid, known_state))
			ShowQuestProgressGump(who, picked_questid, cfg);
		else
			ShowQuestOfferGump(who, picked_questid, cfg);
		endif
	endwhile

endfunction

function ShowQuestOfferGump(who, questid, byref cfg_file := 0)

	var elem := QP_GetQuestElem(questid, cfg_file);
	if(elem.errortext)
		return 0;
	endif

	var gump := GFCreateGump();
	GFPage(gump, 0);
	QuestPkg_DrawOsiFrame(gump);
	GFTextLine(gump, 130, 48, 1152, GetConfigString(elem, "Name"));

	var y := 90;
	GFDrawWrappedText(gump, 95, y, GFWordWrap(GetConfigString(elem, "Description"), 300), 999);

	y := y + 15;
	GFAddButton(gump, 95, y, 12000, 12002, GF_CLOSE_BTN, QNPC_BTN_ACCEPT);
	GFAddButton(gump, 313, y, 12018, 12020, GF_CLOSE_BTN, QNPC_BTN_DECLINE);

	var data := GFSendGump(who, gump);
	if(data && data[0] == QNPC_BTN_ACCEPT)
		//QP_Debug("[QuestPkg] ShowQuestOfferGump: "+who.name+" accepted quest "+CStr(questid));
		// 2026-12-21 (review): in one go, now that a player can have the windows of two givers open
		Set_Critical(1);
		QP_StartQuest(who, questid);
		Set_Critical(0);
	//else
		//QP_Debug("[QuestPkg] ShowQuestOfferGump: "+who.name+" declined/closed quest "+CStr(questid)+" offer");
	endif

	return 1;
endfunction

function ShowQuestTurnInGump(who, questid, byref cfg_file := 0)

	var elem := QP_GetQuestElem(questid, cfg_file);
	if(elem.errortext)
		return 0;
	endif

	var gump := GFCreateGump();
	GFPage(gump, 0);
	QuestPkg_DrawOsiFrame(gump);
	GFTextLine(gump, 130, 48, 1152, GetConfigString(elem, "Name")+" (ready to turn in)");

	var y := 90;
	GFDrawWrappedText(gump, 95, y, GFWordWrap("You've completed every objective. Turn it in?", 300), 999);

	y := y + 15;
	GFAddButton(gump, 95, y, 12000, 12002, GF_CLOSE_BTN, QNPC_BTN_ACCEPT);
	GFAddButton(gump, 313, y, 12018, 12020, GF_CLOSE_BTN, QNPC_BTN_DECLINE);

	var data := GFSendGump(who, gump);
	if(data && data[0] == QNPC_BTN_ACCEPT)
		//QP_Debug("[QuestPkg] ShowQuestTurnInGump: "+who.name+" turned in quest "+CStr(questid));
		// 2026-12-21 (review): looked at again and finished in one go: the quest may have been handed in through a
		// second giver's window, or abandoned in the journal, while this one was open.
		var still_ready := 0;
		Set_Critical(1);
		still_ready := QP_IsQuestReadyToTurnIn(who, questid);
		if(still_ready)
			QP_CompleteQuest(who, questid, elem);
		endif
		Set_Critical(0);
		if(!still_ready)
			SendSysMessage(who, "You can't turn that in any more.", 3, 73);
		endif
	endif

	return 1;
endfunction

function ShowQuestProgressGump(who, questid, byref cfg_file := 0)

	var elem := QP_GetQuestElem(questid, cfg_file);
	if(elem.errortext)
		return 0;
	endif

	var state := QP_GetState(who);
	var qstate := state[CInt(questid)];
	var objectives := qstate["Objectives"];

	var gump := GFCreateGump();
	GFPage(gump, 0);
	QuestPkg_DrawOsiFrame(gump);
	GFTextLine(gump, 130, 48, 1152, GetConfigString(elem, "Name")+" (in progress)");

	var y := 90;
	var i := 1;
	while(GetConfigString(elem, "ObjText"+i))
		var need := CInt(GetConfigString(elem, "ObjCount"+i));
		var current := CInt(objectives[i]);
		GFTextLine(gump, 95, y, 999, GetConfigString(elem, "ObjText"+i)+" ("+CStr(current)+"/"+CStr(need)+")");
		y := y + 25;
		i := i + 1;
	endwhile
	// 2026-12-15: plain items to bring along
	if(CInt(GetConfigString(elem, "BringItem")))
		GFTextLine(gump, 95, y, 999, "Bring "+CStr(CInt(GetConfigString(elem, "BringAmount")))+" "+GetConfigString(elem, "BringText"));
	endif

	GFAddButton(gump, 310, 70, 4017, 4019, GF_CLOSE_BTN, QNPC_BTN_CLOSE);

	GFSendGump(who, gump);

	return 1;
endfunction
