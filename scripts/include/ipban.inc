// ipban.inc -- the IP ban list check used at login (scripts/misc/logon.src, reconnect.src) and
// by .ipban (pkg/opt/ipban/textcmd/admin/ipban.src).
//
// 2026-10-04: rewritten. The command saves bans in the datafile "bannedips" but the login
// scripts read ":ipban:bannedips", a different file, so no ban was ever found. The old check
// also only recognised a range (an address with a 255 octet): a ban on one exact address
// never matched. A banned character was also announced as arrived before it was kicked.
//
// A ban is four octets. An octet of 255 and everything after it matches any address
// ("65.5.255.255" bans 65.5.*.*, "255.255.255.255" bans everyone, as .ipban always said).
// Any other octet has to match exactly.

use uo;
use os;
use datafile;

// 2026-12-21 (review): a datafile name without a package belongs to the package of the running script, so .ipban,
// the admin panel and the login scripts each had their own list. Named in full it is the same file for all of them.
const IPBAN_DATAFILE := ":ipban:bannedips";

// 2026-12-21 (review): the one way to the ban list. Makes it when it is missing and takes over the bans that were
// saved in the other two files. Returns the "BannedIPS" element, or 0; the caller unloads IPBAN_DATAFILE after.
function IPBan_GetList()

	var ipdfile := OpenDataFile( IPBAN_DATAFILE );
	if( !ipdfile )
		CreateDataFile( IPBAN_DATAFILE );
		ipdfile := OpenDataFile( IPBAN_DATAFILE );
	endif
	if( !ipdfile )
		return 0;
	endif

	var bannedele := ipdfile.FindElement( "BannedIPS" );
	if( !bannedele )
		bannedele := ipdfile.CreateElement( "BannedIPS" );
	endif
	if( !bannedele )
		UnloadDataFile( IPBAN_DATAFILE );
		return 0;
	endif

	IPBan_TakeOver( bannedele, ":adminpanel:bannedips" );
	IPBan_TakeOver( bannedele, "::bannedips" );

	return bannedele;

endfunction

// 2026-12-21 (review): moves the bans of an old file into the list. They leave the old file, so a ban that is
// lifted later does not come back from it.
function IPBan_TakeOver( bannedele, oldfile )

	var olddata := OpenDataFile( oldfile );
	if( !olddata )
		return 0;
	endif

	var oldele := olddata.FindElement( "BannedIPS" );
	if( oldele )
		var oldbans := oldele.PropNames();
		foreach ban in oldbans
			if( !bannedele.GetProp( ban ) )
				bannedele.SetProp( ban, oldele.GetProp( ban ) );
			endif
			oldele.EraseProp( ban );
		endforeach
	endif

	UnloadDataFile( oldfile );
	return 1;

endfunction

function IPBan_Matches( ban, address )

	var ban_octets := SplitWords( CStr( ban ), "." );
	var ip_octets := SplitWords( CStr( address ), "." );
	if( ip_octets.size() < 4 || ban_octets.size() < 1 )
		return 0;
	endif

	var pos := 1;
	while( pos <= ban_octets.size() && pos <= 4 )
		if( CInt( ban_octets[pos] ) == 255 )
			return 1;
		endif
		if( CInt( ban_octets[pos] ) != CInt( ip_octets[pos] ) )
			return 0;
		endif
		pos := pos + 1;
	endwhile

	// every octet that was given matched; a full four-octet ban is an exact match
	return ( ban_octets.size() >= 4 );

endfunction

function IPBan_IsBanned( address )

	// 2026-12-21 (review): through IPBan_GetList, so old bans count from the first login on
	var bannedele := IPBan_GetList();
	if( !bannedele )
		return 0;
	endif

	var iplist := bannedele.PropNames();
	UnloadDataFile( IPBAN_DATAFILE );

	foreach ban in iplist
		if( IPBan_Matches( ban, address ) )
			return 1;
		endif
	endforeach

	return 0;

endfunction

// Returns 1 when the character may come in. A banned address tells the online staff and
// disconnects the client, and returns 0: the caller stops before anything is announced.
function IPBan_AdmitCharacter( who )

	if( !IPBan_IsBanned( who.ip ) )
		return 1;
	endif

	foreach person in EnumerateOnlineCharacters()
		if( person.cmdlevel > 1 )
			SendSysMessage( person, "Account: " + who.acctname, 3, 53 );
			SendSysMessage( person, "Character: " + who.name, 3, 53 );
			SendSysMessage( person, "Tried logging in but is IP banned. Consider account ban?", 3, 43 );
		endif
	endforeach

	DisconnectClient( who );
	return 0;

endfunction
