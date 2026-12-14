// 2026-12-13: house sign gumps no longer block item use. Each sign script
// calls HouseSign_TakeOverGump(who) once it knows who is using it: the script
// detaches (an attached script makes the engine refuse every other
// double-click with "I am already doing something else"), and a sign gump the
// player already has open, from any house, is closed and its script stopped,
// so two copies of the sign or House Management gump never run at once.
use uo;
use os;

function HouseSign_TakeOverGump(who)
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
	SetObjProperty(who, "#HouseSignGump", array{GetPid(), GetProcess(GetPid()).name});
endfunction
