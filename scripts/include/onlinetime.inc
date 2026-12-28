/////////////////////////////////////////////////////////////////////////////
//
//  onlinetime.inc: how long a character has played, in seconds (CProp onlinetimer)
//
//  #onlinesince holds the game clock up to which the time has been counted.
//  playermanager.src starts it at login, misc/logoff.src counts the time and
//  ends it. pkg/opt/timer would count every 5 minutes as well, but that
//  package is switched off (Enabled 0).
//
/////////////////////////////////////////////////////////////////////////////

use uo;
use os;

function StartOnlineTime( who )

	// 2026-12-23: the old counters added the whole game clock at every logout and overflowed. Those totals can't
	// be repaired, so every character starts again from 0, once.
	if( !GetObjProperty( who, "OnlineTimerReset" ) )
		SetObjProperty( who, "onlinetimer", 0 );
		EraseObjProperty( who, "decaylongcountat" );
		SetObjProperty( who, "OnlineTimerReset", 1 );
	endif

	SetObjProperty( who, "#onlinesince", ReadGameClock() );

endfunction

// adds the time since the last count, never the same time twice
function CountOnlineTime( who )

	var since := CInt( GetObjProperty( who, "#onlinesince" ) );
	if( !since )
		return 0;
	endif

	var clock := ReadGameClock();
	SetObjProperty( who, "onlinetimer", CInt( GetObjProperty( who, "onlinetimer" ) ) + clock - since );
	SetObjProperty( who, "#onlinesince", clock );
	return 1;

endfunction
