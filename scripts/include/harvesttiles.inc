use uo;

include "include/itemutil";

// 2026-12-24: the gathering checks use the real map tile. These functions read what the server has at a spot.
//
//   RealTilePictures( use_on )	every real picture at the spot, for one of our lists (IsTree(), IsMinable(), ...)
//   IsRealTree( use_on )		a tree to chop or to carve
//   RealCaveFloor( use_on )	the cave floor there, for IsMinable( landtile, floor )
//   IsRealWater( use_on )		sea, river, lake or a piece of water on the map
//   IsWaterHolder( use_on )	a trough, tub or barrel
//   IsRealDirt( use_on )		loose dirt laid on the ground

// A targeted item counts only where it stands: not inside a container, and at the spot that came with it.
function TargetedItemIsHere( use_on )

	var it := use_on.item;
	if( !it )
		return 0;
	elseif( it.container )
		return 0;
	elseif( it.x != use_on.x or it.y != use_on.y or it.realm != use_on.realm )
		return 0;
	endif

	return 1;

endfunction

// An item target gives that item's own picture, a mobile target gives none. Anything else gives the map's statics
// there, whatever their height, with the parts of houses and boats.
function RealTilePictures( use_on )

	var found := array{};

	if( !use_on or use_on.mobile )
		return found;
	elseif( use_on.item )
		if( TargetedItemIsHere( use_on ) )
			found.append( use_on.item.graphic );
		endif
		return found;
	endif

	var pieces := ListStaticsAtLocation( use_on.x, use_on.y, LIST_IGNORE_Z, 0, use_on.realm );
	if( pieces )
		foreach piece in pieces
			found.append( piece.objtype );
		endforeach
	endif

	return found;

endfunction

function IsRealTree( use_on )

	var found := RealTilePictures( use_on );
	foreach pic in found
		if( IsTree( pic ) )
			return 1;
		endif
	endforeach

	return 0;

endfunction

function RealCaveFloor( use_on )

	var found := RealTilePictures( use_on );
	foreach pic in found
		if( IsMinable( 0, pic ) )
			return pic;
		endif
	endforeach

	return 0;

endfunction

function IsRealWater( use_on )

	var found := RealTilePictures( use_on );
	foreach pic in found
		if( ((pic >= 0x346E) and (pic <= 0x3485)) or
		    ((pic >= 0x3494) and (pic <= 0x34AB)) or
		    ((pic >= 0x34B8) and (pic <= 0x34CA)) or
		    ((pic >= 0x1796) and (pic <= 0x17B2)) )
			return 1;
		endif
	endforeach

	return IsWater( use_on );

endfunction

function IsWaterHolder( use_on )

	var kind := use_on.item.objtype;
	if( kind >= 0xb41 and kind <= 0xb44 )	// troughs
		return 1;
	elseif( kind == 0x0e7b or kind == 0x154d )	// tub and barrel
		return 1;
	endif

	return 0;

endfunction

function IsRealDirt( use_on )

	var found := RealTilePictures( use_on );
	foreach pic in found
		if( pic >= 0x31F4 and pic <= 0x31FB )
			return 1;
		endif
	endforeach

	return 0;

endfunction
