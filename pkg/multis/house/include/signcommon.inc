// 2026-12-23: the parts of the house sign that are the same for deed houses (:house:multiSign/use),
// custom houses (:customhousing:sign) and static houses (:statichousing:sign/use). They used to be pasted
// into each of the three. What really differs (texts, permissions, money) stays in the sign's own script.
use uo;
use os;
use cliloc;
use guilds;

include "include/housesigngump";
include "include/omegacache_utils";
include ":mdgumps:gumps";
include ":mdgumps:gumps_ex";

function GetHouseDecayDisplay(sign)
	var decaytime := GetObjProperty(sign, "decay");
	if(!decaytime || decaytime.errortext)
		return "Unknown";
	endif
	var remaining := CInt(decaytime) - ReadGameClock();
	if(remaining <= 0)
		return "0mo 0d 0h 0m";
	endif

	var months := 0;
	while(remaining >= 2592000)
		months := months + 1;
		remaining := remaining - 2592000;
	endwhile

	var days := 0;
	while(remaining >= 86400)
		days := days + 1;
		remaining := remaining - 86400;
	endwhile

	var hours := 0;
	while(remaining >= 3600)
		hours := hours + 1;
		remaining := remaining - 3600;
	endwhile

	var mins := 0;
	while(remaining >= 60)
		mins := mins + 1;
		remaining := remaining - 60;
	endwhile

	return CStr(months) + "mo " + CStr(days) + "d " + CStr(hours) + "h " + CStr(mins) + "m";
endfunction

// "numomegacache" on the sign tracks *remaining* slots (see
// pkg/opt/omegacache), so the used count shown to players is max-remaining.
function GetOmegaCacheCountDisplay(sign)
	var maxslots := CInt(GetObjProperty(sign, "maxnumomegacache"));
	var remaining := CInt(GetObjProperty(sign, "numomegacache"));
	var used := maxslots - remaining;
	if(used < 0)
		used := 0;
	endif
	return CStr(used) + " / " + CStr(maxslots);
endfunction

function ShowPagedNameListGump(who, title, names)
	var gump := GFCreateGump(0, 0, 400, 300);
	GFDisposable(gump, 0);
	GFResizePic( gump, 100, 100, 40288, 400, 300);
	GFResizePic( gump, 147, 359, 5100, 310, 25);
	GFTextLine( gump, 185, 118, 995, title);
	GFAddButton( gump, 270,360,247,248, GF_CLOSE_BTN,1);

	if(names.size() > 10)
		GFAddButton( gump, 425,363,5224,5224, GF_PAGE_BTN,2);
	endif

	GFPage(gump, 1);
	var i := 1;
	for(i := 1; i <= 10; i := i + 1)
		if(names[i])
			var y := 120 + (i * 20);
			GFTextLine( gump, 180, y, 0, names[i]);
		endif
	endfor

	GFPage(gump, 2);
	for(i := 11; i <= 20; i := i + 1)
		if(names[i])
			var y2 := 120 + ((i - 10) * 20);
			GFTextLine( gump, 180, y2, 0, names[i]);
		endif
	endfor
	GFAddButton( gump, 160,363,5223,5223, GF_PAGE_BTN,1);

	var send_res := GFSendGump(who, gump);
	return send_res;
endfunction

function ShowPagedNameSelectionGump(who, title, action_label, names, action_x := 165, action_y := 335)
	var gump := GFCreateGump(0, 0, 400, 300);
	GFDisposable(gump, 0);
	GFResizePic( gump, 100, 100, 40288, 400, 300);
	GFResizePic( gump, 147, 359, 5100, 310, 25);
	GFTextLine( gump, 185, 118, 995, title);
	GFAddButton( gump, 270,360,247,248, GF_CLOSE_BTN,1);
	GFTextLine( gump, action_x, action_y, 995, action_label);

	if(names.size() > 10)
		GFAddButton( gump, 425,363,5224,5224, GF_PAGE_BTN,2);
	endif

	GFPage(gump, 1);
	var i := 1;
	for(i := 1; i <= 10; i := i + 1)
		if(names[i])
			var y := 120 + (i * 20);
			GFTextLine( gump, 180, y, 0, names[i]);
			GFAddButton( gump, 150,y,210,211, GF_CLOSE_BTN,i + 2);
		endif
	endfor

	GFPage(gump, 2);
	for(i := 11; i <= 20; i := i + 1)
		if(names[i])
			var y2 := 120 + ((i - 10) * 20);
			GFTextLine( gump, 180, y2, 0, names[i]);
			GFAddButton( gump, 150,y2,210,211, GF_CLOSE_BTN,i + 2);
		endif
	endfor
	GFAddButton( gump, 160,363,5223,5223, GF_PAGE_BTN,1);

	var send_res := GFSendGump(who, gump);
	return send_res;
endfunction

function ListBan(hsign, who)
	var z := 0;
	var fillname;
	var names := {};
	var banlist := hsign.GetBanList();
	if(!banlist)
		banlist := {};
	endif
	var newlist := {};
	foreach thing in banlist
		fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	hsign.SetBanList(newlist);
	var retval := ShowPagedNameListGump(who, "Enemies of the house", names);
	return retval;
endfunction

function DeleteBan(hsign, who, perm_key := "house_manager")
	var z := 0;
	var fillname;
	var retval1 := 0;
	var names := {};
	var banlist := hsign.GetBanList();
	var newlist := {};
	foreach thing in banlist
		fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	hsign.SetBanList(newlist);
	retval1 := ShowPagedNameSelectionGump(who, "Lift a Ban", "Remove", names, 170, 340);
	var bancheck, returncheck;
	if(retval1[0] > 2 && retval1[0] <= 22)
		returncheck := retval1[0] - 2;
		bancheck := newlist[returncheck];
		// 2026-12-21 (review): asked again, and an offline player was not found, so the ban stayed.
		if(!HouseSign_StillAllowed(hsign, who, perm_key))
			return;
		endif
		var unbanned := SystemFindObjectBySerial(bancheck, SYSFIND_SEARCH_OFFLINE_MOBILES);
		var result := hsign.RemoveBan( unbanned );
		if(result > 0)
			SendSysMessage(who, "The banned person has been removed from the banned list.", color := 66);
		elseif(!result)
			SendSysMessage(who, "The ban list is empty.", color := 33);
		elseif(result == -1)
			SendSysMessage(who, "There is no person in that slot.", color := 33);
		endif
	endif
endfunction

function ListFriend(hsign, who)
	var z := 0;
	var fillname;
	var names := {};
	var friendlist := hsign.GetFriendList();
	var newlist := {};
	foreach thing in friendlist
		fillname := SystemFindObjectBySerial(thing);
		if(!fillname)
			fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		endif
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	hsign.SetFriendList(newlist);
	var retval := ShowPagedNameListGump(who, "Friends of the house", names);
	return retval;
endfunction

function ListCoowner(sign, who)
	var z := 0;
	var fillname;
	var names := {};
	var coownlist := sign.GetCoOwnerList();
	var newlist := {};
	foreach thing in coownlist
		fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	sign.SetCoOwnerList(newlist);
	var retval := ShowPagedNameListGump(who, "Co-owners of the house", names);
	return retval;
endfunction

function DeleteFriend(hsign,who)
	var z := 0;
	var fillname;
	var retval1 := 0;
	var names := {};
	var friendlist := hsign.GetFriendList();
	var newlist := {};
	foreach thing in friendlist
		fillname := SystemFindObjectBySerial(thing);
		if(!fillname)
			fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		endif
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	hsign.SetFriendList(newlist);
	retval1 := ShowPagedNameSelectionGump(who, "Remove a friend", "Remove", names, 165, 335);
	var friendcheck, returncheck;
	if(retval1[0] > 2 && retval1[0] <= 22)
		returncheck := retval1[0] - 2;
		friendcheck := newlist[returncheck];
		// 2026-12-21 (review): asked again, and an offline player was not found.
		if(!HouseSign_StillAllowed(hsign, who))
			return;
		endif
		var unfriended := SystemFindObjectBySerial(friendcheck, SYSFIND_SEARCH_OFFLINE_MOBILES);
		var result := hsign.RemoveFriend( unfriended );
		if(result > 0)
			SendSysMessageCL(who, 501298, color := 66); // Friend removed from list.
		elseif(!result)
			SendSysMessage(who, "The friend list is empty.", color := 33);
		elseif(result == -1)
			SendSysMessage(who, "There is no person in that slot.", color := 33);
		endif
	endif
endfunction

function DeleteCoowner(hsign,who)
	var z := 0;
	var fillname;
	var retvalue := 0;
	var names := {};
	var coownlist := hsign.GetCoOwnerList();
	var newlist := {};
	foreach thing in coownlist
		fillname := SystemFindObjectBySerial(thing, SYSFIND_SEARCH_OFFLINE_MOBILES);
		if(fillname)
			newlist.append(thing);
			names[z+1] := fillname.name;
			z := z + 1;
		endif
	endforeach
	hsign.SetCoOwnerList(newlist);
	retvalue := ShowPagedNameSelectionGump(who, "Remove a Co-owner", "Remove", names, 165, 335);
	if(!retvalue[0])
		SendSysMessageCL(who, 1042023, color := 33); // Cancelled.
		return 0;
	endif
	var cocheck, returncheck;
	if(retvalue[0] > 2 && retvalue[0] <= 22)
		returncheck := retvalue[0] - 2;
		cocheck := newlist[returncheck];
		// 2026-12-21 (review): asked again, and an offline player was not found.
		if(!HouseSign_StillAllowed(hsign, who))
			return 0;
		endif
		var uncoowner := SystemFindObjectBySerial(cocheck, SYSFIND_SEARCH_OFFLINE_MOBILES);
		var result := hsign.RemoveCoOwner( uncoowner );
		if(result > 0)
			SendSysMessage(who, "The person has been removed from the co-owner list.", color := 66);
		elseif(!result)
			SendSysMessage(who, "The co-owner list is empty.", color := 33);
		elseif(result == -1)
			SendSysMessage(who, "There is no person in that slot.", color := 33);
		endif
	endif
	SendSysMessageCL(who, 501299, color := 66); // Co-owner removed from list.
endfunction

function GetGuildHouseName(house)
	if(!house)
		return "";
	endif

	var guild_house_id := GetObjProperty(house, "GuildHouse");
	if(!guild_house_id || guild_house_id.errortext)
		return "";
	endif

	foreach guild in ListGuilds()
		if(CInt(guild.guildid) == CInt(guild_house_id) && CInt(guild.getprop("GuildHouse")) == CInt(house.serial))
			var guild_name := guild.getprop("GuildName");
			if(guild_name && !guild_name.errortext)
				return guild_name;
			endif
			return "Unknown Guild";
		endif
	endforeach

	return "";
endfunction

// Removes a character from one or both lists.
function checklists(hsign, who, list1, list2)
	var junk := 0;
	var lista := GetObjProperty(hsign, list1);
	var listb := GetObjProperty(hsign, list2);
	junk := who.serial in lista;
	if(junk)
		lista.erase(junk);
	endif
	junk := who.serial in listb;
	if(junk)
		listb.erase(junk);
	endif
		SetObjProperty(hsign, list1, lista);
		SetObjProperty(hsign, list2, listb);
endfunction

function BuildHouseFriendRows(sign)
	var rows := {};
	var seen := {};
	var allserials := {};
	foreach serial in (sign.GetFriendList())
		allserials.append(serial);
	endforeach
	foreach serial in (sign.GetCoOwnerList())
		if(!(serial in allserials))
			allserials.append(serial);
		endif
	endforeach
	foreach serial in allserials
		if(serial in seen)
			continue;
		endif
		seen.append(serial);
		var mob := SystemFindObjectBySerial(serial);
		if(!mob)
			mob := SystemFindObjectBySerial(serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
		endif
		if(!mob)
			continue;
		endif
		var p := sign.GetFriendPermissionProfile(mob);
		// 2026-12-24: six real permissions; it was one for the secures and one for recall and gate
		var ticks := sign.GetFriendTicks(mob);
		rows.append(array(serial, ticks[1], ticks[2], ticks[3], ticks[4], ticks[5], ticks[6], p[1]));
	endforeach
	return rows;
endfunction

function SaveHouseFriendData(sign, byref keys, byref rows, full)
	var i := 1;
	foreach person in rows
		var serial := person[1];
		var mob := SystemFindObjectBySerial(serial);
		if(!mob)
			mob := SystemFindObjectBySerial(serial, SYSFIND_SEARCH_OFFLINE_MOBILES);
		endif
		if(!mob)
			i := i + 1;
			continue;
		endif
		// 2026-12-22: a guild rank with Manager ticked leaves co-owners as they are and makes no new ones
		if(!full)
			if(sign.IsACoOwner(mob))
				i := i + 1;
				continue;
			endif
		endif
		var base := i * 100;
		var coowner := 0;
		if(full)
			coowner := ((base + 8) in keys);
		endif
		if(sign.IsBanned(mob)) // 2026-12-23: banned while this window was open
			coowner := 0;
		endif
		if(coowner)
			if(!sign.IsAFriend(mob))
				sign.AddFriend(mob);
			endif
			if(!sign.IsACoOwner(mob))
				sign.AddCoOwner(mob);
			endif
			sign.SetFriendPermission(mob, "lockdown", 1);
			sign.SetFriendPermission(mob, "secure", 1);
			sign.SetFriendPermission(mob, "eject", 1);
			sign.SetFriendPermission(mob, "ban", 1);
			sign.SetFriendPermission(mob, "teleporter", 1);
		else
			if(sign.IsACoOwner(mob))
				sign.RemoveCoOwner(mob);
			endif
			// 2026-12-24
			sign.SetFriendTicks(mob, "secure", (base + 2) in keys, (base + 3) in keys, (base + 4) in keys);
			sign.SetFriendTicks(mob, "teleporter", (base + 5) in keys, (base + 6) in keys, (base + 7) in keys);
		endif
		i := i + 1;
	endforeach
endfunction

function NewFriendsControl(who, sign, pagenum := 0)
	// 2026-12-22: a guild rank with Manager ticked too, but only owners and co-owners touch co-owners
	if(!sign.HasHousePermission(who, "house_manager"))
		SendSysMessage(who, "You do not have permission to manage house friends.", color := 33);
		return 0;
	endif
	var full := sign.IsFullHouseManager(who);
	var rows := BuildHouseFriendRows(sign);
	var start := (pagenum * 11) + 1;
	var shown := {};
	var stop := start + 10;
	var i := 0;
	for(i := start; i <= stop; i := i + 1)
		if(rows[i])
			shown.append(rows[i]);
		endif
	endfor

	var gump := GFCreateGump(0, 0, 750, 530);
	GFClosable(gump, 0);
	GFDisposable(gump, 0);
	GFResizePic( gump, 10, 10, 40288, 750, 530);
	GFResizePic( gump, 60, 25, 5100, 650, 25);
	GFTextLine( gump, 272, 28, 60, "MANAGE HOUSE FRIENDS");
	GFResizePic( gump, 40, 80, 2620, 690, 410);
	GFTextLine( gump, 60, 110, 2302, "Friend Name");
	GFTextLine( gump, 293, 90, 2302, "Secures");
	GFTextLine( gump, 250, 110, 2302, "View |");
	GFTextLine( gump, 303, 110, 2302, "Add |");
	GFTextLine( gump, 342, 110, 2302, "Remove |");
	GFTextLine( gump, 460, 90, 2302, "Recall/Gate");
	GFTextLine( gump, 406, 110, 2302, "Recall |");
	GFTextLine( gump, 464, 110, 2302, "Gate To |");
	GFTextLine( gump, 538, 110, 2302, "Gate From");
	GFTextLine( gump, 650, 110, 2302, "Co-owner");
	GFAddButton( gump, 220,500,2714,2715, GF_CLOSE_BTN,100000);
	GFTextLine( gump, 250, 498, 60, "Remove Friend");
	GFAddButton( gump, 60,500,2714,2715, GF_CLOSE_BTN,200000);
	GFTextLine( gump, 90, 498, 60, "Add Friend");
	GFAddButton( gump, 650,497,0x850,0x851, GF_CLOSE_BTN,300000);

	if(pagenum > 0)
		GFTextLine( gump, 367, 60, 99, "Page - " + CStr(pagenum + 1));
		GFAddButton( gump, 730,80,2704,2705, GF_CLOSE_BTN,500000);
	elseif(rows.size() > 11)
		GFTextLine( gump, 367, 60, 99, "Page - 1");
	endif

	GFPage(gump, 1);
	var y := 145;
	var idx := 1;
	foreach person in shown
		var mob := SystemFindObjectBySerial(person[1]);
		if(!mob)
			mob := SystemFindObjectBySerial(person[1], SYSFIND_SEARCH_OFFLINE_MOBILES);
		endif
		if(!mob)
			continue;
		endif
		var namecolour := 44;
		if(person[8])
			namecolour := 53;
		endif
		var ch := idx * 100;
		GFRadioButton( gump, 47, y, 210, 211, 0, idx);
		GFTextCrop( gump, 70, y, 180, 20, namecolour, mob.name);
		if(full)
			GFCheckBox( gump, 667, y, 210, 211, person[8], ch + 8);
		endif
		if(!person[8])
			GFCheckBox( gump, 257, y, 210, 211, person[2], ch + 2);
			GFCheckBox( gump, 302, y, 210, 211, person[3], ch + 3);
			GFCheckBox( gump, 347, y, 210, 211, person[4], ch + 4);
			GFCheckBox( gump, 416, y, 210, 211, person[5], ch + 5);
			GFCheckBox( gump, 486, y, 210, 211, person[6], ch + 6);
			GFCheckBox( gump, 556, y, 210, 211, person[7], ch + 7);
		else
			GFTextLine( gump, 260, y, 2302, "Co-owners have the same authority as owners.");
		endif
		y := y + 30;
		idx := idx + 1;
	endforeach

	if((start + 11) <= rows.size())
		GFAddButton( gump, 730,471,2706,2707, GF_CLOSE_BTN,400000);
	endif

	var res := GFSendGump(who, gump);
	// 2026-12-21 (review): a removed co-owner could write themselves back from a window they had left open.
	if(res[0])
		if(!HouseSign_StillAllowed(sign, who, "house_manager"))
			return 0;
		endif
		full := sign.IsFullHouseManager(who);
	endif
	case(res[0])
		100000:
			SaveHouseFriendData(sign, res.keys, shown, full);
			var selected := 0;
			var i2 := 0;
			for(i2 := 1; i2 <= shown.size(); i2 := i2 + 1)
				if(i2 in res.keys)
					selected := i2;
					break;
				endif
			endfor
			if(!selected)
				SendSysMessage(who, "Select a friend first.", color := 33);
			else
				var rmob := SystemFindObjectBySerial(shown[selected][1]);
				if(!rmob)
					rmob := SystemFindObjectBySerial(shown[selected][1], SYSFIND_SEARCH_OFFLINE_MOBILES);
				endif
				if(!full && sign.IsACoOwner(rmob))
					SendSysMessage(who, "Only owners and co-owners can remove a co-owner.", color := 33);
				elseif(rmob)
					sign.RemoveCoOwner(rmob);
					sign.RemoveFriend(rmob);
					SendSysMessage(who, rmob.name + " removed from house friends.", color := 66);
				endif
			endif
			return NewFriendsControl(who, sign, pagenum);
		200000:
			SaveHouseFriendData(sign, res.keys, shown, full);
			AddFriend(sign, who);
			return NewFriendsControl(who, sign, pagenum);
		300000:
			SaveHouseFriendData(sign, res.keys, shown, full);
			SendSysMessage(who, "Permissions updated.", color := 66);
			return 1;
		400000:
			SaveHouseFriendData(sign, res.keys, shown, full);
			return NewFriendsControl(who, sign, pagenum + 1);
		500000:
			SaveHouseFriendData(sign, res.keys, shown, full);
			if(pagenum > 0)
				return NewFriendsControl(who, sign, pagenum - 1);
			endif
			return NewFriendsControl(who, sign, 0);
	endcase
	return 0;
endfunction

// 2026-12-24: the picture of the sign, for all three kinds of house. Every hanging sign in the client's art, as
// { faces like 0xBCF, faces like 0xBD0 }. A sign keeps its facing: the new picture is taken from the same column.
function GetSignPictures()
	var pictures := {};
	pictures.append({0x0BCF, 0x0BD0});
	pictures.append({0x0BD1, 0x0BD2});
	pictures.append({0x0B95, 0x0B96});
	var first;
	for(first := 0x0BA3; first <= 0x0BCD; first := first + 2)
		pictures.append({first, first + 1});
	endfor
	for(first := 0x0BD3; first <= 0x0C0D; first := first + 2)
		pictures.append({first, first + 1});
	endfor
	pictures.append({0x0C43, 0x0C44});
	pictures.append({0x1F29, 0x1F28});
	pictures.append({0x4B21, 0x4B20});
	for(first := 0x9A10; first <= 0x9A13; first := first + 1)
		pictures.append({first, first - 4});
	endfor
	pictures.append({0xB2C1, 0xB2C2});
	pictures.append({0xD024, 0xD023});
	return pictures;
endfunction

const SIGNPIC_PER_ROW  := 8;
const SIGNPIC_PER_PAGE := 32;
const SIGNPIC_BTN_BASE := 100;

function ChangeSignPicture(sign, who)
	if(!HouseSign_StillAllowed(sign, who))
		return 0;
	endif

	var pictures := GetSignPictures();
	var facing := 0;
	var current := 0;
	foreach pair in pictures
		if(sign.graphic in pair)
			facing := sign.graphic in pair;
			current := _pair_iter;
			break;
		endif
	endforeach
	if(!facing)
		// Some other picture: the kind of sign tells the facing.
		facing := 2;
		if(sign.objtype in ({0x0BCF, 0x0BD1, 0x20BCF, 0x20BD1}))
			facing := 1;
		endif
	endif

	var gump := GFCreateGump(0, 0, 620, 420);
	GFDisposable(gump, 0);
	GFResizePic(gump, 50, 40, 40288, 620, 420);
	GFTextLine(gump, 290, 55, 995, "Change the sign");
	var pages := CInt((pictures.size() + SIGNPIC_PER_PAGE - 1) / SIGNPIC_PER_PAGE);
	var page;
	for(page := 1; page <= pages; page := page + 1)
		GFPage(gump, page);
		var i;
		for(i := 1; i <= SIGNPIC_PER_PAGE; i := i + 1)
			var number := (page - 1) * SIGNPIC_PER_PAGE + i;
			if(number <= pictures.size())
				var x := 80 + ((i - 1) % SIGNPIC_PER_ROW) * 70;
				var y := 80 + CInt((i - 1) / SIGNPIC_PER_ROW) * 82;
				GFTilePic(gump, x, y, pictures[number][facing]);
				// The picture it has now is marked.
				var button_art := 210;
				if(number == current)
					button_art := 211;
				endif
				GFAddButton(gump, x + 12, y + 54, button_art, 211, GF_CLOSE_BTN, SIGNPIC_BTN_BASE + number);
			endif
		endfor
		if(page > 1)
			GFAddButton(gump, 80, 420, 5603, 5607, GF_PAGE_BTN, page - 1);
			GFTextLine(gump, 105, 420, 995, "Previous page");
		endif
		if(page < pages)
			GFAddButton(gump, 620, 420, 5601, 5605, GF_PAGE_BTN, page + 1);
			GFTextLine(gump, 545, 420, 995, "Next page");
		endif
	endfor

	var answer := GFSendGump(who, gump);
	var picked := CInt(answer[0]) - SIGNPIC_BTN_BASE;
	if(picked < 1 || picked > pictures.size())
		return 0;
	endif
	if(!HouseSign_StillAllowed(sign, who))
		return 0;
	endif
	// A static house gets its own picture back when it goes up for sale again (housereset.inc).
	if(!GetObjProperty(sign, "FirstPicture"))
		SetObjProperty(sign, "FirstPicture", sign.graphic);
	endif
	sign.graphic := pictures[picked][facing];
	SendSysMessage(who, "The sign has a new picture.", color := 66);
	return 1;
endfunction
