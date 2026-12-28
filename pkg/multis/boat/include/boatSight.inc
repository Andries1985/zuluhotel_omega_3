// boatSight.inc -- "does a wall stand between these two spots?" for boarding and leaving a ship (2026-12-27).
// Not the server's own line of sight: that also counts hulls, dock planks and cliff edges.

use uo;
use cfgfile;

// how far above the feet a wall has to reach to stop anyone; a low fence does not
const BOATSIGHT_CHEST := 8;

// 1 when a wall, window or closed door of the map or of a house stands between the two spots.
function BoatWayBlocked( x1, y1, z1, x2, y2, z2, realm )

	var way := GetCoordsInLine( x1, y1, x2, y2 );
	var steps := len( way );
	var i;

	// the first and last tile are where somebody stands or where the rope hangs
	for( i := 2; i < steps; i += 1 )
		var line_z := z1 + CInt( ( z2 - z1 ) * ( i - 1 ) / ( steps - 1 ) );
		if( BoatWallAt( way[i].x, way[i].y, line_z, realm ) )
			return 1;
		endif
	endfor

	return 0;
endfunction

function BoatWallAt( x, y, z, realm )

	var here := 0, beside := 0;
	var pieces := ListStaticsNearLocationWithFlag( x, y, z, 1, TILEDATA_FLAG_WALL + TILEDATA_FLAG_WINDOW + TILEDATA_FLAG_DOOR, realm );
	foreach piece in pieces
		if( BoatPieceInTheWay( piece, z ) )
			if( piece.x == x && piece.y == y )
				here := 1;
			else
				beside := 1;
			endif
		endif
	endforeach

	// dock lamps and posts are marked as walls too: a real wall has more wall beside it
	if( here && beside )
		return 1;
	endif

	var things := ListItemsNearLocation( x, y, z, 0, realm );
	foreach thing in things
		if( thing.isa( POLCLASS_DOOR ) )
			if( !thing.IsOpen() )
				return 1;
			endif
		endif
	endforeach

	return 0;
endfunction

function BoatPieceInTheWay( piece, z )

	var tile := FindConfigElem( ReadConfigFile( "::tiles" ), CInt( piece.objtype ) );
	var top := piece.z + CInt( GetConfigInt( tile, "Height" ) );

	return ( piece.z <= z + BOATSIGHT_CHEST && top > z + BOATSIGHT_CHEST );
endfunction
