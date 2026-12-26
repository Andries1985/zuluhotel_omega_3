// 2026-12-24: what a house looks like at one tile (floors, walls, roof), read from the house itself and tiles.cfg.
// Used by the decorator (how high an item may go) and for the height of a house's area ("footage").
// Works for deed, custom and static houses.
use uo;
use os;
use cfgfile;

include "include/housing";

const HH_PIECE_OTHER := 0;
const HH_PIECE_FLOOR := 1;
const HH_PIECE_WALL  := 2;
const HH_PIECE_ROOF  := 3;

const HH_FLAG_WALL     := 0x00000010;
const HH_FLAG_PLATFORM := 0x00000200;
const HH_FLAG_ROOF     := 0x10000000;

// How far an item may go above the floor under it, and the least room an area has above its highest floor.
const HH_ROOM := 20;
// A floor at least this far above the one an item stands over is the next storey, not a step or a low platform.
const HH_STOREY := 10;

// "stone roof" and the like are flat decks to walk on: no roof flag, so they count as floors.
function HouseHeight_Piece(objtype)
	var elem := FindConfigElem(ReadConfigFile("::tiles"), CInt(objtype));
	if(!elem)
		return struct{ "kind" := HH_PIECE_OTHER, "height" := 0 };
	endif
	var flags := CInt(GetConfigInt(elem, "UoFlags"));
	var height := CInt(GetConfigInt(elem, "Height"));
	var kind := HH_PIECE_OTHER;
	if(flags & HH_FLAG_ROOF)
		kind := HH_PIECE_ROOF;
	elseif(flags & HH_FLAG_WALL)
		kind := HH_PIECE_WALL;
	elseif((flags & HH_FLAG_PLATFORM) && height <= 2)
		kind := HH_PIECE_FLOOR;
	endif
	return struct{ "kind" := kind, "height" := height };
endfunction

// Why an item of this height can't stand or hang at x, y, z, or "" when it can:
//  - there must be a floor, a wall or the ground at most 20 below it, so nothing floats outside the walls;
//  - where a roof covers that floor, the top of the item stays under the roof.
function HouseHeight_WhyNot(x, y, z, item_height, realm)
	var support := -1000;
	var ground := GetMapInfo(x, y, realm);
	if(ground)
		if(CInt(ground.z) <= z)
			support := CInt(ground.z);
		endif
	endif

	var roofs := {};
	foreach piece in ( ListStaticsAtLocation(x, y, LIST_IGNORE_Z, 0, realm) )
		var piece_z := CInt(piece.z);
		var info := HouseHeight_Piece(piece.objtype);
		case(info.kind)
			HH_PIECE_ROOF:
				roofs.append(piece_z);
			HH_PIECE_FLOOR:
				if(piece_z + info.height <= z && piece_z + info.height > support)
					support := piece_z + info.height;
				endif
			HH_PIECE_WALL:
				if(piece_z <= z && piece_z > support)
					support := piece_z;
				endif
		endcase
	endforeach

	if(z > support + HH_ROOM)
		return "There is no floor or wall there to put that on.";
	endif

	// On the floor itself an item is never too tall.
	if(z > support)
		foreach roof_z in roofs
			if(roof_z >= support && z + item_height > roof_z)
				return "The roof is in the way.";
			endif
		endforeach
	endif
	return "";
endfunction

// The height of the next storey's floor above an item at x, y, z, or 1000 when there is none.
function HouseHeight_NextStorey(x, y, z, realm)
	var tops := {};
	var support := -1000;
	foreach piece in ( ListStaticsAtLocation(x, y, LIST_IGNORE_Z, 0, realm) )
		var info := HouseHeight_Piece(piece.objtype);
		if(info.kind == HH_PIECE_FLOOR)
			var floor_top := CInt(piece.z) + info.height;
			tops.append(floor_top);
			if(floor_top <= z && floor_top > support)
				support := floor_top;
			endif
		endif
	endforeach

	var next_storey := 1000;
	foreach floor_top in tops
		if(floor_top > z && floor_top >= support + HH_STOREY && floor_top < next_storey)
			next_storey := floor_top;
		endif
	endforeach
	return next_storey;
endfunction

// The house area with every box raised to 20 above the highest floor in it, a flat roof you can stand on included.
// Boxes are never lowered.
function HouseHeight_RaiseBoxes(house, boxes)
	if(!house || !boxes)
		return boxes;
	endif
	var known := dictionary;
	var raised := {};
	foreach box in boxes
		var floor_top := -1000;
		foreach piece in ( ListStaticsInBox(box[1], box[2], house.z - 8, box[4], box[5], house.z + 120, ITEMS_IGNORE_STATICS, house.realm) )
			var graphic := CInt(piece.objtype);
			if(!known.exists(graphic))
				known[graphic] := HouseHeight_Piece(graphic);
			endif
			var info := known[graphic];
			if(info.kind == HH_PIECE_FLOOR && CInt(piece.z) + info.height > floor_top)
				floor_top := CInt(piece.z) + info.height;
			endif
		endforeach
		if(floor_top + HH_ROOM > CInt(box[6]))
			box[6] := floor_top + HH_ROOM;
		endif
		raised.append(box);
	endforeach
	return raised;
endfunction

// Once per house: a house that was built before the areas were raised.
function HouseHeight_UpdateHouse(sign, house)
	if(GetObjProperty(sign, "AreaRaised"))
		return 0;
	endif
	var boxes := GetObjProperty(sign, "footage");
	if(!boxes)
		return 0;
	endif
	boxes := HouseHeight_RaiseBoxes(house, boxes);
	SetObjProperty(sign, "footage", boxes);
	SetObjProperty(house, "footage", boxes);
	SetObjProperty(sign, "AreaRaised", 1);
	return 1;
endfunction
