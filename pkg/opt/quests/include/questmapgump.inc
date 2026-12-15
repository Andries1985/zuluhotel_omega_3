// GM tool: list every quest in quests.cfg with its approximate world
// location and a Go button that teleports the GM straight there -- for
// quickly finding/returning to where a quest's content (altars, givers)
// needs to be set up.
//
// Locations are found LIVE every time this gump opens, not read from a
// hand-maintained config field -- an altar already knows which quest it
// belongs to via its own RitualAltarQuestId CProp, and a quest-giver NPC
// already knows via its own QuestGiverTag CProp (see
// pkg/opt/quests/include/questspawncheck.inc for both lookups). So if an
// altar gets destroyed, it just drops off this list on the next open; place
// a fresh one anywhere and it shows back up -- nothing to edit here or in
// quests.cfg either way.
//
// 2026-12-15: six quests a page (48 quests ran far off the screen), ".questmap 200" opens at quest 200, a giver who isn't placed
// shows the command that places them, and a quest with PlaceObjtype (quests.cfg, e.g. the Terathan nests) has a second button.
//
// See pkg/opt/quests/textcmd/gm/questmap.src.
use uo;
use os;
use cfgfile;
use polsys;

include ":mdgumps:gumps_ex";
include ":quests:queststate";
include ":quests:questpkg_gumpstyle";
include ":quests:questspawncheck";

const QM_BTN_CLOSE := 0;
const QM_BTN_REFRESH := 1;
const QM_BTN_PREV := 2;
const QM_BTN_NEXT := 3;
const QM_GO_OFFSET := 1000;
const QM_PLACE_OFFSET := 5000;	// the second button: an object of the quest (PlaceObjtype)
const QM_PER_PAGE := 6;

// Realms() returns each realm as a struct keyed by mapid, not name -- same
// hand-rolled mapid->name table already duplicated in
// pkg/opt/alryc/textcmd/test/testadminpanel.src and gotomulti.src, since
// there's no direct .name field to read instead.
function QM_RealmNameFromMapId(mapid)

	case(CInt(mapid))
		0: return "britannia";
		1: return "britannia_alt";
		2: return "ilshenar";
		3: return "malas";
		4: return "tokuno";
		5: return "termur";
		default: return 0;
	endcase

endfunction

// First live item of any of `objtypes` found in any realm, or 0.
function QM_FindLiveAltarLocation(objtypes)

	foreach objtype in objtypes
		foreach realm in Realms()
			var realm_name := QM_RealmNameFromMapId(realm.mapid);
			if(!realm_name)
				continue;
			endif

			var found := ListItemsInBoxOfObjType(CInt(objtype), 0, 0, -128, CInt(realm.width)-1, CInt(realm.height)-1, 127, realm_name);
			if(found && found.size())
				var item := found[1];
				var loc := struct;
				loc.+x := item.x;
				loc.+y := item.y;
				loc.+z := item.z;
				loc.+realm := realm_name;
				return loc;
			endif

			SleepMS(1);
		endforeach
	endforeach

	return 0;
endfunction

// Every live mobile anywhere carrying a QuestGiverTag CProp, keyed by that
// tag -- one pass across every realm rather than one scan per quest.
function QM_ScanLiveGivers()

	var result := dictionary;

	foreach realm in Realms()
		var realm_name := QM_RealmNameFromMapId(realm.mapid);
		if(!realm_name)
			continue;
		endif

		var mobiles := ListMobilesInBox(0, 0, -127, CInt(realm.width)-1, CInt(realm.height)-1, 128, realm_name);
		foreach mobile in mobiles
			var tag := GetObjProperty(mobile, "QuestGiverTag");
			if(!tag || result[tag])
				continue;
			endif

			var loc := struct;
			loc.+x := mobile.x;
			loc.+y := mobile.y;
			loc.+z := mobile.z;
			loc.+realm := realm_name;
			result[tag] := loc;
		endforeach

		SleepMS(1);
	endforeach

	return result;
endfunction

function ShowQuestMapGump(gm, first_id := 0)

	var page := 1;
	if(CInt(first_id))
		var found := 0;
		var all_ids := GetConfigIntKeys(QP_GetQuestsCfg());
		all_ids.sort();
		foreach questid in all_ids
			found := found + 1;
			if(CInt(questid) >= CInt(first_id))
				page := CInt((found - 1) / QM_PER_PAGE) + 1;
				break;
			endif
		endforeach
	endif

	var rescan := 1, altar_objtypes, giver_locations;
	while(1)
		if(rescan)
			rescan := 0;
			SendSysMessage(gm, "Scanning the world for quest content...", 3, 73);
			altar_objtypes := DiscoverQuestAltarObjtypes();
			giver_locations := QM_ScanLiveGivers();
		endif

		var cfg := QP_GetQuestsCfg();
		var ids := GetConfigIntKeys(cfg);
		ids.sort();	// 2026-12-15: the pages need them in order

		var gump := GFCreateGump();
		GFPage(gump, 0);
		QuestPkg_DrawOsiFrame(gump);
		var pages := CInt((ids.size() + QM_PER_PAGE - 1) / QM_PER_PAGE);
		if(pages < 1)
			pages := 1;
		endif
		if(page > pages)
			page := pages;
		endif
		GFTextLine(gump, 130, 48, 1152, "Quest Locations  "+CStr(page)+"/"+CStr(pages));

		var y := 90;
		var goable := dictionary;
		var loc_cache := dictionary;

		var shown := 0;
		foreach questid in ids
			shown := shown + 1;
			if(shown <= (page - 1) * QM_PER_PAGE || shown > page * QM_PER_PAGE)
				continue;
			endif
			var elem := QP_GetQuestElem(questid, cfg);
			if(elem.errortext)
				continue;
			endif

			GFTextLine(gump, 98, y, 999, CStr(questid)+": "+GetConfigString(elem, "Name")+" ("+GetConfigString(elem, "GiverName")+")");
			y := y + 18;

			var loc_text := GetConfigString(elem, "ObjText1");
			if(!loc_text && CInt(GetConfigString(elem, "BringItem")))
				loc_text := "Bring "+CStr(CInt(GetConfigString(elem, "BringAmount")))+" "+GetConfigString(elem, "BringText");
			endif
			if(!loc_text)
				loc_text := "(no location hint)";
			endif
			if(GetConfigString(elem, "StandingSide"))
				loc_text := loc_text+"  [standing "+CStr(CInt(GetConfigString(elem, "MinStanding")))+"]";
			endif
			GFTextLine(gump, 115, y, 88, loc_text);
			y := y + 18;

			// Prefer a live altar (the concrete summon site); fall back to
			// the giver NPC's own position if no altar is up yet.
			var loc := 0;
			var altar_types := altar_objtypes[CInt(questid)];
			if(altar_types)
				loc := QM_FindLiveAltarLocation(altar_types);
			endif
			if(!loc)
				var giver_tag := GetConfigString(elem, "Giver");
				if(giver_tag)
					loc := giver_locations[giver_tag];
				endif
			endif

			if(loc)
				var retval := QM_GO_OFFSET + CInt(questid);
				GFAddButton(gump, 115, y, 4005, 4007, GF_CLOSE_BTN, retval);
				GFTextLine(gump, 150, y+2, 33, "Go");
				goable[retval] := CInt(questid);
				loc_cache[retval] := loc;
			else
				var place_hint := "(not placed yet)";
				var giver_template := GetConfigString(elem, "Giver");
				if(giver_template)
					if(QuestGiverTagForTemplate(giver_template))
						place_hint := "(not placed yet: .createnpc "+giver_template+")";
					endif
				endif
				GFTextLine(gump, 115, y, 33, place_hint);
			endif

			// an object of the quest itself, e.g. the Terathan nests: to the first one, or how to place it
			var place_objtype := CInt(GetConfigString(elem, "PlaceObjtype"));
			if(place_objtype)
				var place_name := CStr(GetItemDescriptor(place_objtype).Name);
				var place_loc := QM_FindLiveAltarLocation(array{place_objtype});
				if(place_loc)
					var place_retval := QM_PLACE_OFFSET + CInt(questid);
					GFAddButton(gump, 215, y, 4005, 4007, GF_CLOSE_BTN, place_retval);
					GFTextLine(gump, 250, y+2, 33, place_name);
					goable[place_retval] := CInt(questid);
					loc_cache[place_retval] := place_loc;
				else
					var place_y := y + 14;	// under the giver's own hint
					if(loc)
						place_y := y + 2;
					endif
					GFTextLine(gump, 215, place_y, 33, "none yet: .create "+place_name);
				endif
			endif

			y := y + 25;
		endforeach

		if(page > 1)
			GFAddButton(gump, 95, 457, 4014, 4016, GF_CLOSE_BTN, QM_BTN_PREV);
			GFTextLine(gump, 130, 459, 999, "Previous");
		endif
		if(page < pages)
			GFAddButton(gump, 310, 457, 4005, 4007, GF_CLOSE_BTN, QM_BTN_NEXT);
			GFTextLine(gump, 345, 459, 999, "Next");
		endif
		GFAddButton(gump, 200, 70, 4005, 4007, GF_CLOSE_BTN, QM_BTN_REFRESH);
		GFTextLine(gump, 225, 72, 999, "Refresh");
		GFAddButton(gump, 310, 70, 12012, 12014, GF_CLOSE_BTN, QM_BTN_CLOSE);

		var data := GFSendGump(gm, gump);
		if(!data || data[0] == QM_BTN_CLOSE)
			return 0;
		endif

		if(data[0] == QM_BTN_REFRESH)
			rescan := 1;
			continue;
		elseif(data[0] == QM_BTN_PREV)
			page := page - 1;
			continue;
		elseif(data[0] == QM_BTN_NEXT)
			page := page + 1;
			continue;
		endif

		var go_questid := goable[data[0]];
		if(go_questid)
			var loc := loc_cache[data[0]];
			var elem := QP_GetQuestElem(go_questid, cfg);
			MoveObjectToLocation(gm, CInt(loc.x), CInt(loc.y), CInt(loc.z), loc.realm, MOVEOBJECT_FORCELOCATION);
			SendSysMessage(gm, "Teleported to: "+GetConfigString(elem, "Name"), 3, 73);
		endif
	endwhile

endfunction
