// Generic "an NPC that mattered to a quest just died" hook. Called directly
// from scripts/misc/death.src's npcdeath program, the same way
// pkg/opt/champspawns/include/death.inc's ProcessChampionCorpse is already
// wired in there -- a boss/mob only needs the two tag CProps set at spawn
// time (TagNpcForQuest), never a bespoke per-NPC death script.
use uo;
use os;

include ":quests:queststate";

const QUESTPKG_TAG_QUESTID := "QuestId";
const QUESTPKG_TAG_OBJIDX := "QuestObjIndex";

function TagNpcForQuest(npc, questid, obj_index)

	SetObjProperty(npc, QUESTPKG_TAG_QUESTID, CInt(questid));
	SetObjProperty(npc, QUESTPKG_TAG_OBJIDX, CInt(obj_index));

	return 1;
endfunction

function ProcessQuestKill(corpse)

	var questid := CInt(GetObjProperty(corpse, QUESTPKG_TAG_QUESTID));
	if(!questid)
		return 0;
	endif

	//QP_Debug("[QuestPkg] ProcessQuestKill: corpse "+CStr(corpse.serial)+" tagged for quest "+CStr(questid));

	var obj_index := CInt(GetObjProperty(corpse, QUESTPKG_TAG_OBJIDX));
	if(!obj_index)
		//QP_Debug("[QuestPkg] ProcessQuestKill: no QuestObjIndex tag on corpse, aborting");
		return 0;
	endif

	// 2026-12-21 (review): an altar boss belongs to the player who summoned it, whoever or whatever killed it.
	var killer_serial := CInt(GetObjProperty(corpse, "QuestOwner"));
	if(!killer_serial)
		killer_serial := GetObjProperty(corpse, "KilledBySerial");
	endif
	if(!killer_serial)
		//QP_Debug("[QuestPkg] ProcessQuestKill: no KilledBySerial on corpse, aborting");
		return 0;
	endif

	var killer := SystemFindObjectBySerial(killer_serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
	if(!killer)
		//QP_Debug("[QuestPkg] ProcessQuestKill: killer serial "+CStr(killer_serial)+" not found, aborting");
		return 0;
	endif

	//QP_Debug("[QuestPkg] ProcessQuestKill: advancing quest "+CStr(questid)+" objective "+CStr(obj_index)+" for "+killer.name);
	QP_AdvanceObjective(killer, questid, obj_index);

	return 1;
endfunction
