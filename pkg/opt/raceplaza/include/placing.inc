// Placing and removing everything in the race plaza that is not part of the map: doors, guides, gates. 2026-12-16.
// Everything placed here carries the CProp "RacePlaza", so it can be found and removed again.

use uo;
use os;
use cfgfile;

include ":raceplaza:guides";
include ":areas:include/areapolicy";

const PLAZA_AREA_ID := "raceplaza";	// its line in pkg/opt/areas/areas.cfg

// 2026-12-28: where the plaza was before it moved. A save from then still has its things there.
const PLAZA_OLD_REALM := "britannia";
const PLAZA_OLD_X1 := 25;
const PLAZA_OLD_Y1 := 3600;
const PLAZA_OLD_X2 := 250;
const PLAZA_OLD_Y2 := 3825;
const PLAZA_OLD_BUILT_PROP := "RacePlazaBuilt";

// objtype, x, y, z, and for a hidden gate the guide it belongs to
function PLAZA_Items()

	var item_list := array{
		array{ 0x06C5, 209, 1258, 0, "" },	// gate of the Winterwyn keep, left door
		array{ 0x06C7, 210, 1258, 0, "" },	// and right door
		array{ PLAZA_RPGATE_OBJTYPE, 284, 1347, 0, "" }	// the roleplayers' gate by the ivy wall
	};
	var id_list := PLAZA_GuideIds();
	foreach guide_id in id_list
		var guide_elem := PLAZA_GuideElem( guide_id );
		if( GetConfigString( guide_elem, "Race" ) )	// Nagash has none
			var gate_place := PLAZA_Place( guide_elem, "Gate" );
			item_list.append( array{ PLAZA_GATE_OBJTYPE, gate_place.x, gate_place.y, gate_place.z, guide_id } );
		endif
	endforeach
	return item_list;

endfunction

// Removes the items and, if asked, the guides. Returns how many things that were.
function PLAZA_Remove( guides_too := 1 )

	var plaza_gone := PLAZA_RemoveListed( ListObjectsInBox( PLAZA_X1, PLAZA_Y1, -128, PLAZA_X2, PLAZA_Y2, 127, PLAZA_REALM ), guides_too );
	// 2026-12-28: and everything at the old place
	plaza_gone += PLAZA_RemoveListed( ListObjectsInBox( PLAZA_OLD_X1, PLAZA_OLD_Y1, -128, PLAZA_OLD_X2, PLAZA_OLD_Y2, 127, PLAZA_OLD_REALM ), 1 );
	EraseGlobalProperty( PLAZA_OLD_BUILT_PROP );
	if( guides_too )
		EraseGlobalProperty( PLAZA_BUILT_PROP );	// new characters go to the old race room again
	endif
	return plaza_gone;

endfunction

function PLAZA_RemoveListed( plaza_found, guides_too )

	var plaza_gone := 0;
	foreach plaza_thing in plaza_found
		if( GetObjProperty( plaza_thing, "RacePlaza" ) )
			if( plaza_thing.isA( POLCLASS_NPC ) )
				if( guides_too )
					SetObjProperty( plaza_thing, "guardkill", 1 );
					RevokePrivilege( plaza_thing, "invul" );
					plaza_thing.kill();
					plaza_gone += 1;
				endif
			elseif( DestroyItem( plaza_thing ) )
				plaza_gone += 1;
			endif
		endif
	endforeach
	return plaza_gone;

endfunction

// Places the items afresh, and every guide who is missing. Returns how many of both are there now.
function PLAZA_Build()

	PLAZA_Remove( 0 );
	var plaza_done := 0;
	var plaza_missing := 0;		// guides and gates: without one, its race cannot be chosen
	var plaza_list := PLAZA_Items();
	foreach plaza_entry in plaza_list
		var plaza_item := CreateItemAtLocation( plaza_entry[2], plaza_entry[3], plaza_entry[4], plaza_entry[1], 1, PLAZA_REALM );
		if( plaza_item )
			plaza_item.movable := 0;
			plaza_item.decayat := 0;
			SetObjProperty( plaza_item, "RacePlaza", 1 );
			if( plaza_entry[5] != "" )
				plaza_item.invisible := 1;
				SetObjProperty( plaza_item, "PlazaGuide", plaza_entry[5] );
			endif
			plaza_done += 1;
		else
			Print( "raceplaza: could not place " + Hex( plaza_entry[1] ) + " at " + plaza_entry[2] + "," + plaza_entry[3] + ": " + plaza_item.errortext );
			if( plaza_entry[5] != "" )
				plaza_missing += 1;
			endif
		endif
	endforeach

	var guide_list := PLAZA_GuideIds();
	foreach guide_id in guide_list
		if( PLAZA_PlaceGuide( guide_id ) )
			plaza_done += 1;
		else
			plaza_missing += 1;
		endif
	endforeach

	PLAZA_SetAreaRules();
	if( !plaza_missing )
		SetGlobalProperty( PLAZA_BUILT_PROP, 1 );	// from now on new characters start here
	else
		EraseGlobalProperty( PLAZA_BUILT_PROP );	// 2026-12-17: the mark of an earlier, complete build stayed
	endif
	return plaza_done;

endfunction

// Puts one guide back on their spot, or creates them.
function PLAZA_PlaceGuide( guide_id )

	var guide_spot := PLAZA_Place( PLAZA_GuideElem( guide_id ), "Spot" );
	var plaza_npcs := ListMobilesInBox( PLAZA_X1, PLAZA_Y1, -128, PLAZA_X2, PLAZA_Y2, 127, PLAZA_REALM );
	foreach plaza_npc in plaza_npcs
		if( plaza_npc.isA( POLCLASS_NPC ) )
			if( GetObjProperty( plaza_npc, "PlazaGuide" ) == guide_id )
				if( plaza_npc.x != guide_spot.x or plaza_npc.y != guide_spot.y )
					MoveObjectToLocation( plaza_npc, guide_spot.x, guide_spot.y, guide_spot.z, PLAZA_REALM, MOVEOBJECT_FORCELOCATION );
				endif
				return 1;
			endif
		endif
	endforeach

	var new_guide := CreateNpcFromTemplate( "raceplaza_" + guide_id, guide_spot.x, guide_spot.y, guide_spot.z, 0, PLAZA_REALM, 1 );
	if( !new_guide )
		Print( "raceplaza: could not create " + guide_id + ": " + new_guide.errortext );
		return 0;
	endif
	SetObjProperty( new_guide, "RacePlaza", 1 );
	return 1;

endfunction

// Safe, no spells, no recall in or out, no runes. Only when nobody has set rules for the plaza yet (.areas).
function PLAZA_SetAreaRules()

	if( CInt( GetPolicyMask( PLAZA_REALM, PLAZA_AREA_ID ) ) )
		return 0;
	endif
	var plaza_mask := AREA_POLICY_SAFE_AREA + AREA_POLICY_ANTI_MAGIC + AREA_POLICY_NO_RECALL_TO + AREA_POLICY_NO_RECALL_FROM
		+ AREA_POLICY_NO_MARKING + AREA_POLICY_NO_LOOTING;
	return SetPolicyMask( PLAZA_REALM, PLAZA_AREA_ID, plaza_mask, "raceplaza" );

endfunction
