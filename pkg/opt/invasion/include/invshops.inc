// invshops.inc -- the shops of a town that fell stay closed for a while (2026-12-27). "InvasionShut": town -> struct{ ends, name,
// realm, x1, y1, x2, y2 }, saved.
use uo;
use basic;

// How many minutes the shop of this merchant stays closed, 0 = open.
function INV_ShutMinutes( inv_merchant )

	var inv_shut := GetGlobalProperty( "InvasionShut" );
	if( TypeOf( inv_shut ) != "Dictionary" )
		return 0;
	endif
	foreach inv_one in inv_shut
		if( inv_one.ends > ReadGameClock() and inv_one.realm == inv_merchant.realm )
			if( inv_merchant.x >= inv_one.x1 and inv_merchant.x <= inv_one.x2 and inv_merchant.y >= inv_one.y1 and inv_merchant.y <= inv_one.y2 )
				return CInt( ( inv_one.ends - ReadGameClock() ) / 60 ) + 1;
			endif
		endif
	endforeach
	return 0;

endfunction

function INV_ShutText( inv_merchant )

	var inv_minutes := INV_ShutMinutes( inv_merchant );
	return "They took everything. The shops open again in " + inv_minutes + ( ( inv_minutes == 1 ) ? " minute." : " minutes." );

endfunction

// Is this something to do with the shop? Small letters.
function INV_IsBusiness( inv_text )

	foreach inv_word in array{ "buy", "sell", "job", "bulk order", "train", "teach", "identify" }
		if( Find( inv_text, inv_word, 1 ) )
			return 1;
		endif
	endforeach
	return 0;

endfunction
