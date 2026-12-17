use uo;
use os;

include "include/spelldata";
include "include/attributes";
include "include/dotempmods";
include "include/classes";
include "include/client";

// 2026-12-17: a caster that is hit while under half health heals itself, at most once every 10 seconds (every hit used to count,
// so a few quick hits left it no time for anything else). Stamps the clock, so call it only when it is about to heal.
function MayHealItself( healer )

	if( CInt( GetObjProperty( healer, "#NextSelfHeal" ) ) > ReadGameClock() )
		return 0;
	endif
	SetObjProperty( healer, "#NextSelfHeal", ReadGameClock() + 10 );
	return 1;

endfunction

function checkmymod(player)
	if(player.warmode && IsInSafeArea(player))
		SetObjProperty(player, "guardkill", 1);
		player.kill();
	endif

	var allmods := GetObjProperty( player , "#mods" );
	if(allmods)
		var newmods := {};
		var i;
		for( i := 1 ; i <= len(allmods) ; i := i + 1 )
			if( ReadGameClock() >= allmods[i][3] )
				if(allmods[i][4])
					UndoTheMod( player , allmods[i][1] , allmods[i][2], allmods[i][4] );
				else
					UndoTheMod( player , allmods[i][1] , allmods[i][2] );
				endif
			else	
				newmods.append( allmods[i] );
			endif
		endfor
						
		if( len(newmods) )
			SetObjProperty( player , "#mods" , newmods );
		else
			EraseObjProperty( player , "#mods" );
		endif
	endif
    return;
endfunction