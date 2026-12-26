// 2026-12-23: shared by the realm, mage and newbie gate (moongate/walkOnmoon, mwalkOnmoon, nwalkOnmoon).
use uo;
use polsys;

function JustTeleported( mobile )

	var tele_time := CInt( GetObjProperty( mobile, "#Teleported" ));
	if( tele_time > ReadMillisecondClock()-800 )
		// Mobile just teleported. Too soon to teleport again.
		return 1;
	else
		// Safe to teleport the mobile
		return 0;
	endif
endfunction
