// quiver.inc -- what a quiver holds, and the ammunition in a worn one (2026-12-27).
use uo;

const QV_FIRST := 0x30590;
const QV_LAST  := 0x30591;
const QV_LAYER := 0x14;		// the cloak's place

// Arrows, bolts, fire arrows, ice arrows, thunder bolts.
function QV_IsAmmo( qv_objtype )

	return qv_objtype in array{ 0x0F3F, 0x1BFB, 0x6051, 0xB200, 0x824E };

endfunction

// The quiver somebody wears, or 0.
function QV_Worn( who )

	var qv_back := GetEquipmentByLayer( who, QV_LAYER );
	if( !qv_back )
		return 0;
	endif
	if( qv_back.objtype < QV_FIRST or qv_back.objtype > QV_LAST )
		return 0;
	endif
	return qv_back;

endfunction

// A stack of this ammunition in the worn quiver, or 0.
function QV_FindAmmo( who, qv_objtype )

	if( !QV_IsAmmo( qv_objtype ) )
		return 0;
	endif
	var qv_worn_now := QV_Worn( who );
	if( !qv_worn_now )
		return 0;
	endif
	var qv_stack := FindObjtypeInContainer( qv_worn_now, qv_objtype );
	if( !qv_stack )
		return 0;
	endif
	return qv_stack;

endfunction
