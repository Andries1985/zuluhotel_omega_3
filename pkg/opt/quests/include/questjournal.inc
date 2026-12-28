// The paperdoll quest journal -- one place every quest's progress is
// tracked, opened from scripts/misc/questbutton.src. Reads purely from
// QuestState via queststate.inc, so it needs no per-quest code.
use uo;
use os;
use cfgfile;

include ":mdgumps:gumps_ex";
include ":quests:queststate";
include ":quests:questpkg_gumpstyle";
include ":quests:jobboardgump";	// 2026-12-27: the jobs of the town boards and the Shady Vendor

const QJ_BTN_CLOSE := 0;
const QJ_BTN_STOPTRACK := 1;
const QJ_BTN_PREV := 2;
const QJ_BTN_NEXT := 3;
// 2026-12-15: pages. The active quests come first, then the finished ones on pages of their own.
const QJ_ACTIVE_PER_PAGE := 3;
const QJ_DONE_PER_PAGE := 17;
const QJ_TRACK_OFFSET := 1000;
const QJ_ABANDON_OFFSET := 2000;
const QJ_JOB_OFFSET := 500;	// 2026-12-27: giving up a town job; quest ids never use 501 to 999

function ShowQuestJournal(who)

	//QP_Debug("[QuestPkg] ShowQuestJournal: opening for "+who.name);

	var page := 1;
	while(1)
		var active_ids := QP_GetActiveQuestIds(who);
		var completed_ids := QP_GetCompletedQuestIds(who);

		var active_pages := CInt((active_ids.size() + QJ_ACTIVE_PER_PAGE - 1) / QJ_ACTIVE_PER_PAGE);
		var pages := active_pages + CInt((completed_ids.size() + QJ_DONE_PER_PAGE - 1) / QJ_DONE_PER_PAGE);
		// 2026-12-27: the town jobs come last, on a page of their own
		var job_person := QJB_Load(who);
		var job_page := 0;
		if(job_person.jobs.size())
			pages := pages + 1;
			job_page := pages;
		endif
		if(pages < 1)
			pages := 1;
		endif
		if(page > pages)
			page := pages;	// the last quest of a page was abandoned
		endif

		var gump := GFCreateGump();
		GFPage(gump, 0);
		QuestPkg_DrawOsiFrame(gump);
		if(pages > 1)
			GFTextLine(gump, 130, 48, 1152, "Quest Journal  "+CStr(page)+"/"+CStr(pages));
		else
			GFTextLine(gump, 130, 48, 1152, "Quest Journal");
		endif

		var y := 90;

		if(!active_ids.size() && !completed_ids.size() && !job_person.jobs.size())
			GFTextLine(gump, 95, y, 999, "You have no active quests.");
			y := y + 25;
		endif

		var trackable := dictionary;
		var abandonable := dictionary;

		var shown := 0;
		foreach questid in active_ids
			shown := shown + 1;
			if(shown <= (page - 1) * QJ_ACTIVE_PER_PAGE || shown > page * QJ_ACTIVE_PER_PAGE)
				continue;
			endif
			var elem := QP_GetQuestElem(questid);
			if(elem.errortext)
				continue;
			endif

			var quest_label := GetConfigString(elem, "Name");
			if(QP_IsQuestReadyToTurnIn(who, questid))
				quest_label := quest_label + " (ready to turn in)";
			endif
			GFTextLine(gump, 95, y, 1152, quest_label);
			y := y + 20;

			var state := QP_GetState(who);
			var qstate := state[CInt(questid)];
			var objectives := qstate["Objectives"];

			var i := 1;
			while(GetConfigString(elem, "ObjText"+i))
				var need := CInt(GetConfigString(elem, "ObjCount"+i));
				var current := CInt(objectives[i]);
				GFTextLine(gump, 115, y, 999, GetConfigString(elem, "ObjText"+i)+" ("+CStr(current)+"/"+CStr(need)+")");
				y := y + 20;
				i := i + 1;
			endwhile

			if(CInt(GetConfigString(elem, "BringItem")))	// 2026-12-15: plain items to bring along
				GFTextLine(gump, 115, y, 999, "Bring "+CStr(CInt(GetConfigString(elem, "BringAmount")))+" "+GetConfigString(elem, "BringText")+" to "+GetConfigString(elem, "GiverName"));
				y := y + 20;
			endif

			if(QP_IsQuestReadyToTurnIn(who, questid))
				GFTextLine(gump, 115, y, 88, "Return to the quest giver to turn this in.");
				y := y + 20;
			endif

			if(GetConfigString(elem, "TrackX"))
				var retval := QJ_TRACK_OFFSET + CInt(questid);
				GFAddButton(gump, 115, y, 4005, 4007, GF_CLOSE_BTN, retval);
				GFTextLine(gump, 150, y+2, 999, "Track");
				trackable[retval] := CInt(questid);
				y := y + 25;
			endif

			var abandon_retval := QJ_ABANDON_OFFSET + CInt(questid);
			GFAddButton(gump, 115, y, 4005, 4007, GF_CLOSE_BTN, abandon_retval);
			GFTextLine(gump, 150, y+2, 33, "Abandon");
			abandonable[abandon_retval] := CInt(questid);
			y := y + 25;

			y := y + 10;
		endforeach

		var done_page := page - active_pages;	// 0 or less while the active quests are shown
		shown := 0;
		foreach questid in completed_ids
			shown := shown + 1;
			if(shown <= (done_page - 1) * QJ_DONE_PER_PAGE || shown > done_page * QJ_DONE_PER_PAGE)
				continue;
			endif
			var elem := QP_GetQuestElem(questid);
			if(elem.errortext)
				continue;
			endif
			GFTextLine(gump, 95, y, 88, GetConfigString(elem, "Name")+" (completed)");
			y := y + 20;
		endforeach

		if(page == job_page)
			var job_nr;
			for(job_nr := 1; job_nr <= job_person.jobs.size(); job_nr := job_nr + 1)
				var town_job := job_person.jobs[job_nr];
				GFTextLine(gump, 95, y, 1152, town_job.title);
				GFTextLine(gump, 115, y + 20, 999, QJB_StateText(town_job));
				GFAddButton(gump, 115, y + 42, 4005, 4007, GF_CLOSE_BTN, QJ_JOB_OFFSET + job_nr);
				GFTextLine(gump, 150, y + 44, 33, "Give up");
				y := y + 80;
			endfor
			GFTextLine(gump, 95, 425, 999, "Hand jobs in at the job board of any town.");
		endif

		if(page > 1)
			GFAddButton(gump, 95, 457, 4014, 4016, GF_CLOSE_BTN, QJ_BTN_PREV);
			GFTextLine(gump, 130, 459, 999, "Previous");
		endif
		GFAddButton(gump, 200, 457, 4005, 4007, GF_CLOSE_BTN, QJ_BTN_STOPTRACK);
		GFTextLine(gump, 235, 459, 999, "Stop Tracking");
		if(page < pages)
			GFAddButton(gump, 340, 457, 4005, 4007, GF_CLOSE_BTN, QJ_BTN_NEXT);
			GFTextLine(gump, 375, 459, 999, "Next");
		endif

		GFAddButton(gump, 310, 70, 12012, 12014, GF_CLOSE_BTN, QJ_BTN_CLOSE);

		var data := GFSendGump(who, gump);
		if(!data || data[0] == QJ_BTN_CLOSE)
			return 0;
		endif

		if(data[0] == QJ_BTN_STOPTRACK)
			SendQuestArrow(who, -1, -1);
			continue;
		elseif(data[0] == QJ_BTN_PREV)
			page := page - 1;
			continue;
		elseif(data[0] == QJ_BTN_NEXT)
			page := page + 1;
			continue;
		endif

		if(data[0] > QJ_JOB_OFFSET && data[0] < QJ_TRACK_OFFSET)	// 2026-12-27
			var given_up := job_person.jobs[data[0] - QJ_JOB_OFFSET];
			if(given_up)
				QJB_GiveUp(who, given_up.id);
				QJB_Tell(who, "You gave up: " + given_up.title + ".");
			endif
			continue;
		endif

		var abandon_questid := abandonable[data[0]];
		if(abandon_questid)
			QP_AbandonQuest(who, abandon_questid);
			continue;
		endif

		var tracked_questid := trackable[data[0]];
		if(tracked_questid)
			var elem := QP_GetQuestElem(tracked_questid);
			SendQuestArrow(who, CInt(GetConfigString(elem, "TrackX")), CInt(GetConfigString(elem, "TrackY")));
		endif
	endwhile

endfunction
