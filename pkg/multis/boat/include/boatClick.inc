// boatClick.inc -- clicks on a gangplank or rope that the server drops (2026-12-27).
// It looks for a clicked item only in the 64 x 64 map blocks within 8 tiles of the player. With a block border
// between them, anything further away gives no answer at all. Used by the double-click packet hook.

use uo;
use os;

const UOBJ_PORT_PLANK      := 0x1F011;
const UOBJ_STARBOARD_PLANK := 0x1F012;
const UOBJ_BOAT_ROPE       := 0x1F014;

const BOATCLICK_SERVER_REACH := 8;

// 1 when the click was dealt with here, 0 when the server can handle it.
function BoatClickOutOfReach( who, item )

	var use_script := "";
	case( item.objtype )
		UOBJ_PORT_PLANK:
		UOBJ_STARBOARD_PLANK:	use_script := ":boat:plank/use"; break;
		UOBJ_BOAT_ROPE:			use_script := ":boat:rope/use"; break;
		default:				return 0;
	endcase

	if( item.realm != who.realm )
		return 0;
	elseif( BoatClickSameBlocks( who.x, item.x ) && BoatClickSameBlocks( who.y, item.y ) )
		return 0;
	endif

	if( Distance( who, item ) > item.doubleclickrange )
		PrintTextAbovePrivate( item, "That is too far away.", who );
	elseif( who.dead )
		PrintTextAbovePrivate( who, "I am dead and cannot do that.", who );
	elseif( who.frozen )
		PrintTextAbovePrivate( who, "I am frozen and cannot do that.", who );
	elseif( who.paralyzed )
		PrintTextAbovePrivate( who, "I am paralyzed and cannot do that.", who );
	else
		Start_Script( use_script, array{ who, item } );
	endif

	return 1;
endfunction

// Is the item's block one of those the server searches, on this axis?
function BoatClickSameBlocks( who_pos, item_pos )

	var block := CInt( item_pos / 64 );

	return ( block >= CInt( ( who_pos - BOATCLICK_SERVER_REACH ) / 64 ) && block <= CInt( ( who_pos + BOATCLICK_SERVER_REACH ) / 64 ) );
endfunction
