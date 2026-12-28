// goldsplit.inc -- notices coins that somebody lifts out of a corpse or a chest and drops into their pack (2026-12-27).
//   GS_Lifted( who, item )          the player picks something up (pkg/packethooks/pickupitem)
//   GS_Dropped( who, item, amount ) it lands in one of their containers (containers/container/onInsert)
// The lift is remembered in "#GSHeld" { coin type, until }; anything else that is lifted clears it, so a player's own coins are never shared.
use uo;
use os;

const GS_PROP_ON   := "GoldSplit";		// saved with the character
const GS_PROP_HELD := "#GSHeld";
const GS_HOLD_TIME := 60;				// seconds: longer than anybody carries coins on the cursor

function GS_IsCoin( gs_objtype )

	return gs_objtype in array{ 0x0EED, 0x0EF0, 0x0EEA };

endfunction

// 1 when coins from here are shared: a monster's corpse, or a chest that stands in the wild. Never a player's corpse, a house, a bank box or a player's bag.
function GS_IsBooty( gs_item )

	var gs_top := gs_item.container, gs_steps := 0;
	if( !gs_top )
		return 0;
	endif
	while( gs_top.container and gs_steps < 20 )
		gs_top := gs_top.container;
		gs_steps := gs_steps + 1;
	endwhile
	if( gs_top.isa( POLCLASS_MOBILE ) )
		return 0;
	endif
	if( gs_top.isa( POLCLASS_CORPSE ) )
		var gs_template := GetObjProperty( gs_top, "npctemplate" );
		if( !gs_template or gs_template == "warriorforhire" or GetObjProperty( gs_top, "master" ) )
			return 0;
		endif
		return 1;
	endif
	// 2026-12-27: a bank box and a vendor's stock stand nowhere in the world, there .multi is an error and not 0
	var gs_multi := gs_top.multi;
	if( gs_multi == error or !gs_top.x )
		return 0;
	endif
	if( gs_top.movable or gs_multi )
		return 0;
	endif
	return 1;

endfunction

function GS_Lifted( who, gs_item )

	if( !GetObjProperty( who, GS_PROP_ON ) )
		return 0;
	endif
	if( gs_item )
		if( GS_IsCoin( gs_item.objtype ) )
			if( GS_IsBooty( gs_item ) )
				SetObjProperty( who, GS_PROP_HELD, array{ gs_item.objtype, ReadGameClock() + GS_HOLD_TIME } );
				return 1;
			endif
		endif
	endif
	EraseObjProperty( who, GS_PROP_HELD );
	return 0;

endfunction

function GS_Dropped( who, gs_container, gs_item, gs_amount )

	var gs_held := GetObjProperty( who, GS_PROP_HELD );
	if( !gs_held )
		return 0;
	endif
	if( gs_item.objtype != gs_held[1] or ReadGameClock() > gs_held[2] )
		return 0;
	endif
	EraseObjProperty( who, GS_PROP_HELD );

	// only a drop into their own pack counts, not one into a chest
	var gs_top := gs_container, gs_steps := 0;
	while( gs_top.serial != who.backpack.serial and gs_top.container and gs_steps < 20 )
		gs_top := gs_top.container;
		gs_steps := gs_steps + 1;
	endwhile
	if( gs_top.serial != who.backpack.serial )
		return 0;
	endif
	// the coins are not in the pack yet while this runs, so the sharing is a script of its own
	Start_Script( ":goldsplit:share", array{ who, gs_held[1], CInt( gs_amount ) } );
	return 1;

endfunction
