// 2026-12-13: house sign gumps no longer block item use. Each sign script
// calls HouseSign_TakeOverGump(who) once it knows who is using it: the script
// detaches (an attached script makes the engine refuse every other
// double-click with "I am already doing something else"), and a sign gump the
// player already has open, from any house, is closed and its script stopped,
// so two copies of the sign or House Management gump never run at once.
use uo;
use os;

function HouseSign_TakeOverGump(who, sign := 0)
	Detach();
	var prev := GetObjProperty(who, "#HouseSignGump");
	if (prev)
		var prev_proc := GetProcess(CInt(prev[1]));
		if (prev_proc)
			// The name check guards against a reused process id.
			if ((prev_proc.pid != GetPid()) && (prev_proc.name == prev[2]))
				CloseGump(who, prev_proc.pid);
				prev_proc.kill();
			endif
		endif
	endif
	SetObjProperty(who, "#HouseSignGump", array{GetPid(), GetProcess(GetPid()).name, CInt(sign.serial)});
endfunction

// 2026-12-21 (review): asked again after every window, target cursor or question: the house may have been
// transferred, or the player taken off a list, while it was open. Without perm_key: owner, co-owner or staff.
function HouseSign_StillAllowed(sign, who, perm_key := "")
	var allowed := 0;
	if (perm_key == "")
		allowed := sign.IsFullHouseManager(who);
	else
		allowed := sign.HasHousePermission(who, perm_key);
	endif
	if (allowed)
		return 1;
	endif
	SendSysMessage(who, "You can no longer do that in this house.", color := 33);
	return 0;
endfunction

// 2026-12-22: a guild rank with Manager or Lockdown ticked was shown the sign's buttons and then refused. Both may open
// House Management; each of its lines asks for its own permission (lockdown, secure, teleporter).
function HouseSign_CanUseTools(sign, who)
	if (sign.HasHousePermission(who, "house_manager"))
		return 1;
	endif
	return sign.HasHousePermission(who, "lockdown");
endfunction

// The sign's choices for somebody who is not an owner, co-owner or staff. 1 = go on, 0 = refused (and told so).
function HouseSign_RankMayPick(sign, who, choice)
	var allowed := 0;
	if (choice == 15)
		allowed := HouseSign_CanUseTools(sign, who);
	elseif (choice in ({1, 8, 9, 10, 11, 12}))
		allowed := sign.HasHousePermission(who, "house_manager");
	endif
	if (!allowed)
		SendSysMessage(who, "You do not have permission to do that in this house.", color := 33);
	endif
	return allowed;
endfunction

// 2026-12-23: somebody on the ban list could be made a friend or co-owner, and NPCs a friend. 1 = go on, 0 = refused (and told so).
function HouseSign_MayBeListed(sign, who, targetchr)
	if (targetchr.isA(POLCLASS_NPC))
		SendSysMessage(who, "Only players can be added to the list.", color := 33);
		return 0;
	endif
	if (sign.IsBanned(targetchr))
		SendSysMessage(who, "That person is on the ban list.", color := 33);
		return 0;
	endif
	return 1;
endfunction

// 2026-12-23: a co-owner who picked an owner's line on the sign got no answer at all.
function HouseSign_OwnerOnly(sign, who)
	if (sign.IsOwner(who))
		SendSysMessage(who, "Only the character that owns this house can do that.", color := 33);
	else
		SendSysMessage(who, "Only the owner can do that.", color := 33);
	endif
endfunction

// 2026-12-14: closes this house's sign gump for everybody else online, for when
// the design tool opens. 2026-12-15 (review): also when a static house goes back on sale ("why" is the message):
// a window left open from before could still change the locks of the next owner's house.
function HouseSign_CloseOthers(sign, who, why := "This house is being customized, so its sign was closed.")
	foreach viewer in (EnumerateOnlineCharacters())
		if (viewer.serial != who.serial)
			var opened := GetObjProperty(viewer, "#HouseSignGump");
			if (opened)
				if (CInt(opened[3]) == sign.serial)
					var viewer_proc := GetProcess(CInt(opened[1]));
					if (viewer_proc)
						if (viewer_proc.name == opened[2])
							CloseGump(viewer, viewer_proc.pid);
							viewer_proc.kill();
							SendSysMessage(viewer, why, color := 33);
						endif
					endif
				endif
			endif
		endif
	endforeach
endfunction
