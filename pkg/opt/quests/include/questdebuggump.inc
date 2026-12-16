// GM/test tool: view a character's status on every quest in quests.cfg, and
// reset any of them, so testers can retry quest content (e.g. Quest 2's
// altar/turn-in flow, which is otherwise non-repeatable) without needing a
// fresh character each time. See pkg/opt/quests/textcmd/test/queststate.src.
// 2026-12-15: five quests a page, the standing in the Broodkin wars, and ".queststate 200" opens at quest 200.
use uo;
use os;
use cfgfile;

include ":mdgumps:gumps_ex";
include ":quests:queststate";
include ":quests:questpkg_gumpstyle";
include ":staff:include/staff";

const QD_BTN_CLOSE := 0;
const QD_BTN_PREV := 2;
const QD_BTN_NEXT := 3;
const QD_RESET_OFFSET := 1000;
const QD_PER_PAGE := 5;

function ShowQuestDebugGump(gm, subject, first_id := 0)

	var page := 1;
	if(CInt(first_id))
		var found := 0;
		var all_ids := GetConfigIntKeys(QP_GetQuestsCfg());
		all_ids.sort();
		foreach questid in all_ids
			found := found + 1;
			if(CInt(questid) >= CInt(first_id))
				page := CInt((found - 1) / QD_PER_PAGE) + 1;
				break;
			endif
		endforeach
	endif

	while(1)
		var cfg := QP_GetQuestsCfg();
		var ids := GetConfigIntKeys(cfg);
		ids.sort();	// 2026-12-15: the pages need them in order

		var gump := GFCreateGump();
		GFPage(gump, 0);
		QuestPkg_DrawOsiFrame(gump);
		var pages := CInt((ids.size() + QD_PER_PAGE - 1) / QD_PER_PAGE);
		if(pages < 1)
			pages := 1;
		endif
		if(page > pages)
			page := pages;
		endif
		GFTextLine(gump, 130, 48, 1152, "Quest State: "+subject.name+"  "+CStr(page)+"/"+CStr(pages));

		// the standing in the Broodkin wars, in the order red hive, black hive, Terathans, Ophidians
		var standing_text := "Standing:";
		foreach side in (FeudSides())
			standing_text := standing_text+"  "+side+" "+CStr(FeudStandingOf(subject, side));
		endforeach
		GFTextLine(gump, 98, 72, 88, standing_text);

		var y := 95;
		var resettable := dictionary;

		var shown := 0;
		foreach questid in ids
			shown := shown + 1;
			if(shown <= (page - 1) * QD_PER_PAGE || shown > page * QD_PER_PAGE)
				continue;
			endif
			var elem := QP_GetQuestElem(questid, cfg);
			if(elem.errortext)
				continue;
			endif

			var status := "Not started";
			if(QP_IsQuestCompleted(subject, questid))
				status := "Completed";
			elseif(QP_IsQuestReadyToTurnIn(subject, questid))
				status := "Ready to turn in";
			elseif(QP_IsQuestActive(subject, questid))
				status := "In progress";
			endif

			GFTextLine(gump, 98, y, 999, CStr(questid)+": "+GetConfigString(elem, "Name")+" ("+status+")");
			y := y + 20;

			var has_state := QP_IsQuestActive(subject, questid) || QP_IsQuestCompleted(subject, questid);
			if(has_state)
				var state := QP_GetState(subject);
				var qstate := state[CInt(questid)];
				var objectives := qstate["Objectives"];

				var i := 1;
				while(GetConfigString(elem, "ObjText"+i))
					var need := CInt(GetConfigString(elem, "ObjCount"+i));
					var current := CInt(objectives[i]);
					GFTextLine(gump, 115, y, 88, GetConfigString(elem, "ObjText"+i)+" ("+CStr(current)+"/"+CStr(need)+")");
					y := y + 18;
					i := i + 1;
				endwhile

				var retval := QD_RESET_OFFSET + CInt(questid);
				GFAddButton(gump, 115, y, 4005, 4007, GF_CLOSE_BTN, retval);
				GFTextLine(gump, 150, y+2, 33, "Reset");
				resettable[retval] := CInt(questid);
				y := y + 22;
			endif

			y := y + 10;
		endforeach

		if(page > 1)
			GFAddButton(gump, 95, 457, 4014, 4016, GF_CLOSE_BTN, QD_BTN_PREV);
			GFTextLine(gump, 130, 459, 999, "Previous");
		endif
		if(page < pages)
			GFAddButton(gump, 230, 457, 4005, 4007, GF_CLOSE_BTN, QD_BTN_NEXT);
			GFTextLine(gump, 265, 459, 999, "Next");
		endif
		GFAddButton(gump, 330, 455, 12012, 12014, GF_CLOSE_BTN, QD_BTN_CLOSE);

		var data := GFSendGump(gm, gump);
		if(!data || data[0] == QD_BTN_CLOSE)
			return 0;
		endif

		if(data[0] == QD_BTN_PREV)
			page := page - 1;
			continue;
		elseif(data[0] == QD_BTN_NEXT)
			page := page + 1;
			continue;
		endif

		var reset_questid := resettable[data[0]];
		if(reset_questid)
			QP_ResetQuest(subject, reset_questid);
			LogCommand(gm, GetProcess(GetPid()).name, subject.name + "/" + subject.serial, "Quest reset: " + reset_questid); // 2026-12-10: was not logged
		endif
	endwhile

endfunction
