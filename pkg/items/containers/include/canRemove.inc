use uo;

include ":security:itemReport";

// 2026-12-14: was 1 item per second, which refused normal sorting inside your own
// backpack. Now 3 per second, the same rate as corpses (:loot:antiloot).
const FAST_LOOT_MAX_PER_SECOND := 3;

function Anti_Fast_Loot( mobile )

	if( GetObjProperty( mobile, "#FastLooting" ) )
		return 1;
	endif

	// { clock second, items taken in that second }
	var now := ReadGameClock();
	var looting := GetObjProperty( mobile, "#Looting" );

	if( looting[1] == now )
		if( looting[2] >= FAST_LOOT_MAX_PER_SECOND )
			return 0;
		endif
		SetObjProperty( mobile, "#Looting", { now, looting[2] + 1 } );
		return 1;
	endif

	SetObjProperty( mobile, "#Looting", { now, 1 } );
	return 1;

endfunction

function AddLooter( mobile, corpse, item )

 	var serial	 := mobile.serial,
	    time	 := ReadGameClock(),
	    itemdesc     := item.desc,
            itemserial   := item.serial,
            corpseserial := corpse.serial;

        var last_loot := { serial, time, itemdesc, itemserial, corpseserial };
	SetObjProperty( corpse, "LastLoot", last_loot );
 
        ITEM_ReportText( mobile, last_loot, ITEM_REPORT_SYSLOG );

	return last_loot;
endfunction
