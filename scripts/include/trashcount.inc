// trashcount.inc -- how much a character has thrown away (2026-12-27): CProp TrashedAmt, shown by .trashlb and .records. Both read it, but
// nothing counted it.
use uo;
use os;

// tc_item: the thing that is about to be destroyed; a bag counts together with what is in it. Left out: one thing.
function CountTrashed( tc_serial, tc_item := 0 )

	tc_serial := CInt( tc_serial );
	if( !tc_serial )
		return 0;	// put in by a script, or before a restart
	endif
	var tc_who := SystemFindObjectBySerial( tc_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	if( !tc_who )
		return 0;
	endif
	if( tc_who.IsA( POLCLASS_NPC ) )
		return 0;
	endif
	var tc_count := 1;
	if( tc_item )
		if( tc_item.IsA( POLCLASS_CONTAINER ) )
			var tc_inside := EnumerateItemsInContainer( tc_item );
			tc_count := tc_count + CInt( tc_inside.size() );
		endif
	endif
	SetObjProperty( tc_who, "TrashedAmt", CInt( GetObjProperty( tc_who, "TrashedAmt" ) ) + tc_count );
	return tc_count;

endfunction
