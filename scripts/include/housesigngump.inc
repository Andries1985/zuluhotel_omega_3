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
