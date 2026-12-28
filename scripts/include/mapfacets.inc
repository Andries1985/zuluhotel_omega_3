use polsys;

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

function MapFacetName( realm )
	case( realm )
		"britannia":		return "Britannia";
		"ilshenar":			return "Ilshenar";
		"malas":			return "Malas";
		"tokuno":			return "Tokuno";
		"termur":			return "Ter Mur";
	endcase
	return "Sosaria";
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

// The whole land around somebody. Ter Mur is three lands one below the other.
function WorldMapArea( realm, y )
	var name := MapFacetName( realm );
	case( realm )
		"ilshenar":	return array{ 2, 0, 0, 2303, 1599, 500, 347, name };
		"malas":	return array{ 3, 0, 0, 2559, 2047, 500, 400, name };
		"tokuno":	return array{ 4, 0, 0, 1447, 1447, 400, 400, name };
		"termur":
			if( y < 1340 )
				return array{ 5, 0, 0, 1279, 1339, 382, 400, name };
			elseif( y < 2740 )
				return array{ 5, 0, 1340, 1279, 2739, 366, 400, name };
			endif
			return array{ 5, 256, 2740, 1279, 4095, 302, 400, name };
	endcase
	return array{ MapFacetId( realm ), 0, 0, 5119, 4095, 500, 400, name };
endfunction
