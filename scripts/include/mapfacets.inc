use polsys;

include "include/lands";	// 2026-12-28: LandAt, LandName

// 2026-12-23: which picture the client draws a map item with (map.facetid). Without it every map shows the old Britannia.

function MapFacetId( realm )
	case( realm )
		"britannia":		return 0;
		"britannia_alt":	return 1;
		"ilshenar":			return 2;
		"malas":			return 3;
		"tokuno":			return 4;
		"termur":			return 5;
	endcase
	return 1;
endfunction

// 2026-12-28: by spot, because Tokuno, Ter Mur and the new land are all on the Malas map
function MapFacetName( realm, x, y )
	return LandName( LandAt( realm, x, y ) );
endfunction

// What a map item shows, kept on it as the MapArea property:
// { facet, west, north, east, south, picture width, picture height, name }
// It is on the descriptor before the item exists: two maps only join one pile when they show the same place.
function MapDescriptor( objtype, area )
	var map_desc := GetItemDescriptor( objtype );
	map_desc.CProps.Insert( "MapArea", area );
	return map_desc;
endfunction

function SetMapArea( map, area )
	map.facetid := area[1];
	map.xwest := area[2];
	map.ynorth := area[3];
	map.xeast := area[4];
	map.ysouth := area[5];
	map.gumpwidth := area[6];
	map.gumpheight := area[7];
endfunction

// The whole land around somebody. 2026-12-28: Ter Mur is a city land, a jungle and dungeons in boxes of their own on the Malas map.
function WorldMapArea( realm, x, y )
	var name := MapFacetName( realm, x, y );
	case( LandAt( realm, x, y ) )
		"ilshenar":	return array{ 2, 0, 0, 2303, 1599, 500, 347, name };
		"malas":	return array{ 3, 0, 0, 2559, 2047, 500, 400, name };
		"tokuno":	return array{ 3, 2600, 0, 4047, 1447, 400, 400, name };
		"termur":
			if( x < 5056 )
				if( y < 1344 )
					return array{ 3, 4088, 88, 5015, 1343, 296, 400, name };
				endif
				return array{ 3, 4088, 1384, 5055, 2047, 500, 343, name };
			elseif( y < 1032 )
				return array{ 3, 5056, 88, 6047, 1031, 420, 400, name };
			endif
			return array{ 3, 5056, 1032, 6047, 2047, 390, 400, name };
		"newland":
			if( y < 2048 )
				return array{ 3, 6048, 0, 7167, 2047, 219, 400, name };
			endif
			return array{ 3, 0, 2048, 7167, 4095, 500, 143, name };
	endcase
	return array{ MapFacetId( realm ), 0, 0, 5119, 4095, 500, 400, name };
endfunction
