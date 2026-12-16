// housefinder.inc -- finds a whole static house from one click (2026-12-15).
// Used by .staticdeed (set a house up) and .housefinder (only look).
//
// How it works:
//  - From the clicked floor it spreads to every floor tile it can reach without
//    crossing a wall. That is a room. On the ground floor a room only counts when
//    it is roofed over, so a street, a yard or an arcade is turned down.
//  - A gap of one or two tiles in a wall line, or a door item, is a doorway. The
//    room behind it joins when it counts too.
//  - The next level is the height most floor tiles above the house share, 14 to 32
//    up. A room up there joins when at least a third of it lies over the level
//    below, or through a doorway. So overhangs come along and the street under
//    them does not.
//  - Upstairs tiles over somebody else's closed ground floor room are left out.
// The rules were tried out on every town of britannia_alt first (about 780 finds).
//
// A tile is one number, x * 8192 + y, so a room is a dictionary with those as keys.
// A house is an array of levels: struct{ z, tiles, ways, ring } (rooms, doorways
// and the walls around them), lowest level first.
use uo;
use os;
use cfgfile;
use math;

include ":mdgumps:gumps";

const HF_RANGE        := 45;	// tiles read around the click, each way
const HF_MAX_ROOM     := 1500;	// a bigger "room" is the outside
const HF_MIN_ROOM     := 9;
const HF_STOREY_MIN   := 14;
const HF_STOREY_MAX   := 32;
const HF_MAX_LEVELS   := 8;
const HF_WAY_DEPTH    := 3;	// doorway tiles in a row (thick walls, gatehouses)
const HF_ROW          := 8192;
const HF_NO_FLOOR     := -999;
const HF_TOP_HEIGHT   := 19;	// how far the top level reaches up

const HF_MARK_OBJTYPE := 0x260FE;
const HF_MAX_MARKS    := 2500;
const HF_WAY_HUE      := 53;

// What housetiles.cfg says about each tile graphic: id -> height.
var hf_wall_ids := 0;
var hf_floor_ids := 0;
var hf_roof_ids := 0;

// The map around the click: tile -> array.
var hf_walls := 0;	// {bottom, top}
var hf_floors := 0;	// walking height
var hf_roofs := 0;	// height
var hf_doors := 0;	// height of a door item
var hf_realm := "";
var hf_x1 := 0, hf_y1 := 0, hf_x2 := 0, hf_y2 := 0;

// Answers already worked out for one height; thrown away when it changes.
var hf_seen_z := HF_NO_FLOOR;
var hf_seen_wall := 0;
var hf_seen_floor := 0;
var hf_seen_way := 0;

var hf_marks := {};

///////////////////
// Reading the map
///////////////////

// Also called on its own when a command starts: it takes a moment the first time.
function HF_LoadTileKinds()
	if (hf_wall_ids)
		return 1;
	endif
	var tile_cfg := ReadConfigFile(":statichousing:housetiles");
	if (!tile_cfg)
		return 0;
	endif
	hf_wall_ids := HF_ReadTileKind(tile_cfg, "Wall");
	hf_floor_ids := HF_ReadTileKind(tile_cfg, "Floor");
	hf_roof_ids := HF_ReadTileKind(tile_cfg, "Roof");
	return 1;
endfunction

function HF_ReadTileKind(tile_cfg, kind)
	var ids := dictionary;
	var kind_elem := FindConfigElem(tile_cfg, kind);
	var lines := GetConfigStringArray(kind_elem, "Range");
	foreach line in lines
		var words := SplitWords(line);
		var tile_id;
		var last_id := CInt(words[2]);
		var tile_height := CInt(words[3]);
		for (tile_id := CInt(words[1]); tile_id <= last_id; tile_id := tile_id + 1)
			ids[tile_id] := tile_height;
		endfor
		if (_line_iter % 50 == 0)
			SleepMS(1);
		endif
	endforeach
	return ids;
endfunction

function HF_AddTo(byref list_by_tile, tile, entry)
	if (list_by_tile.Exists(tile))
		var entries := list_by_tile[tile];
		entries.append(entry);
		list_by_tile[tile] := entries;
	else
		list_by_tile[tile] := array{entry};
	endif
endfunction

function HF_ReadMap(x, y, realm)
	hf_walls := dictionary;
	hf_floors := dictionary;
	hf_roofs := dictionary;
	hf_doors := dictionary;
	hf_realm := realm;
	hf_x1 := x - HF_RANGE;
	hf_y1 := y - HF_RANGE;
	if (hf_x1 < 0)
		hf_x1 := 0;
	endif
	if (hf_y1 < 0)
		hf_y1 := 0;
	endif
	hf_x2 := x + HF_RANGE;
	hf_y2 := y + HF_RANGE;
	HF_UseHeight(HF_NO_FLOOR);

	var statics := ListStaticsInBox(hf_x1, hf_y1, -128, hf_x2, hf_y2, 127, 0, realm);
	foreach piece in statics
		if (_piece_iter % 500 == 0)
			SleepMS(1); // let other scripts run
		endif
		var piece_id := piece.objtype;
		var tile := piece.x * HF_ROW + piece.y;
		if (hf_wall_ids.Exists(piece_id))
			HF_AddTo(hf_walls, tile, array{piece.z, piece.z + hf_wall_ids[piece_id]});
		elseif (hf_floor_ids.Exists(piece_id))
			HF_AddTo(hf_floors, tile, piece.z + hf_floor_ids[piece_id]);
		elseif (hf_roof_ids.Exists(piece_id))
			HF_AddTo(hf_roofs, tile, piece.z);
		endif
	endforeach

	var doors := ListObjectsInBoxOfClass(POLCLASS_DOOR, hf_x1, hf_y1, -128, hf_x2, hf_y2, 127, realm);
	foreach door in doors
		var door_x := door.x;
		var door_y := door.y;
		if (door.isopen)
			// An open door stands beside its doorway.
			var swing := door.Offset();
			door_x := door_x - CInt(swing.XMod);
			door_y := door_y - CInt(swing.YMod);
		endif
		HF_AddTo(hf_doors, door_x * HF_ROW + door_y, door.z);
	endforeach
endfunction

function HF_UseHeight(z)
	if (hf_seen_z == z && hf_seen_wall)
		return;
	endif
	hf_seen_z := z;
	hf_seen_wall := dictionary;
	hf_seen_floor := dictionary;
	hf_seen_way := dictionary;
endfunction

///////////////////
// One tile, at the height set by HF_UseHeight
///////////////////

function HF_IsWall(tile)
	if (hf_seen_wall.Exists(tile))
		return hf_seen_wall[tile];
	endif
	var result := 0;
	if (hf_walls.Exists(tile))
		var pieces := hf_walls[tile];
		foreach piece in pieces
			// Covers chest height; a fence or a low wall doesn't.
			if (piece[1] <= hf_seen_z + 10 && piece[2] >= hf_seen_z + 9)
				result := 1;
				break;
			endif
		endforeach
	endif
	hf_seen_wall[tile] := result;
	return result;
endfunction

function HF_HasStaticFloor(tile)
	if (hf_floors.Exists(tile))
		var heights := hf_floors[tile];
		foreach height in heights
			if (Abs(height - hf_seen_z) <= 3)
				return 1;
			endif
		endforeach
	endif
	return 0;
endfunction

function HF_IsFloor(tile)
	if (hf_seen_floor.Exists(tile))
		return hf_seen_floor[tile];
	endif
	var result := HF_HasStaticFloor(tile);
	if (!result)
		// Some houses stand on the bare ground.
		var ground := GetMapInfo(CInt(tile / HF_ROW), tile % HF_ROW, hf_realm);
		if (ground)
			if (Abs(ground.z - hf_seen_z) <= 2 && !(ground.landtile in array{0x2, 0x1DB}))
				result := 1;
			endif
		endif
	endif
	hf_seen_floor[tile] := result;
	return result;
endfunction

function HF_IsCovered(tile)
	if (hf_floors.Exists(tile))
		var heights := hf_floors[tile];
		foreach height in heights
			if (height >= hf_seen_z + HF_STOREY_MIN && height <= hf_seen_z + 60)
				return 1;
			endif
		endforeach
	endif
	if (hf_roofs.Exists(tile))
		var tops := hf_roofs[tile];
		foreach top in tops
			if (top >= hf_seen_z + HF_STOREY_MIN && top <= hf_seen_z + 60)
				return 1;
			endif
		endforeach
	endif
	return 0;
endfunction

function HF_IsDoorway(tile)
	if (hf_seen_way.Exists(tile))
		return hf_seen_way[tile];
	endif
	var result := 0;
	if (!HF_IsWall(tile))
		if (hf_doors.Exists(tile))
			var heights := hf_doors[tile];
			foreach height in heights
				if (Abs(height - hf_seen_z) <= 4)
					result := 1;
				endif
			endforeach
		endif
		if (!result)
			result := HF_IsWallGap(tile, HF_ROW, 1);
		endif
		if (!result)
			result := HF_IsWallGap(tile, 1, HF_ROW);
		endif
	endif
	hf_seen_way[tile] := result;
	return result;
endfunction

// Walls on both sides along "stride", at most two open tiles between them. When
// both of those walls run on across it, this is a corridor, not a doorway.
function HF_IsWallGap(tile, stride, across)
	var before := 0;
	var after := 0;
	if (HF_IsWall(tile - stride))
		before := 1;
	elseif (HF_IsWall(tile - 2 * stride))
		before := 2;
	endif
	if (HF_IsWall(tile + stride))
		after := 1;
	elseif (HF_IsWall(tile + 2 * stride))
		after := 2;
	endif
	if (!before || !after || before + after > 3)
		return 0;
	endif
	var wall_a := tile - before * stride;
	var wall_b := tile + after * stride;
	if (HF_IsWall(wall_a + across) && HF_IsWall(wall_a - across) && HF_IsWall(wall_b + across) && HF_IsWall(wall_b - across))
		return 0;
	endif
	return 1;
endfunction

function HF_InsideMap(tile)
	var x := CInt(tile / HF_ROW);
	var y := tile % HF_ROW;
	return (x > hf_x1 + 2 && x < hf_x2 - 2 && y > hf_y1 + 2 && y < hf_y2 - 2);
endfunction

function HF_Around4(tile)
	return array{tile + HF_ROW, tile - HF_ROW, tile + 1, tile - 1};
endfunction

function HF_Around8(tile)
	return array{tile + HF_ROW, tile - HF_ROW, tile + 1, tile - 1, tile + HF_ROW + 1, tile + HF_ROW - 1, tile - HF_ROW + 1, tile - HF_ROW - 1};
endfunction

///////////////////
// Rooms and levels
///////////////////

// Everything reachable from this tile without crossing a wall or a doorway.
// "closed" is 0 when it runs outside, gets too big or is mostly not roofed over.
function HF_Room(start_tile)
	var tiles := dictionary;
	var ways := dictionary;
	var closed := 1;
	tiles[start_tile] := 1;
	var todo := array{start_tile};
	while (todo.size())
		var tile := todo[todo.size()];
		todo.erase(todo.size());
		var around := HF_Around4(tile);
		foreach next_tile in around
			if (tiles.Exists(next_tile) || ways.Exists(next_tile))
				continue;
			endif
			if (!HF_InsideMap(next_tile))
				closed := 0;
				continue;
			endif
			if (HF_IsWall(next_tile))
				continue;
			endif
			if (!HF_IsFloor(next_tile))
				continue;
			endif
			if (HF_IsDoorway(next_tile))
				ways[next_tile] := 1;
				continue;
			endif
			tiles[next_tile] := 1;
			todo.append(next_tile);
		endforeach
		if (tiles.size() % 100 == 0)
			SleepMS(1);
		endif
		if (tiles.size() > HF_MAX_ROOM)
			return struct{"tiles" := tiles, "ways" := ways, "closed" := 0};
		endif
	endwhile

	if (closed)
		var open_tiles := 0;
		var room_tiles := tiles.keys();
		foreach tile in room_tiles
			if (!HF_IsCovered(tile))
				open_tiles := open_tiles + 1;
			endif
		endforeach
		if (open_tiles > 2 && open_tiles * 10 > tiles.size())
			closed := 0;
		endif
	endif
	return struct{"tiles" := tiles, "ways" := ways, "closed" := closed};
endfunction

// The rooms of one level, starting from the given tiles. "below" is the level
// underneath as one dictionary, or 0 on the ground floor.
function HF_GrowLevel(start_tiles, below)
	var tiles := dictionary;
	var ways := dictionary;
	var tried := dictionary;
	var todo := {};
	foreach start_tile in start_tiles
		todo.append(array{start_tile, 0, 0});
	endforeach

	var first := !below;
	while (todo.size())
		var entry := todo[todo.size()];
		todo.erase(todo.size());
		var tile := entry[1];
		var through_way := entry[2];
		var depth := entry[3];
		if (tiles.Exists(tile))
			continue;
		endif
		if (!HF_InsideMap(tile))
			continue;
		endif
		if (HF_IsWall(tile))
			continue;
		endif
		if (!HF_IsFloor(tile))
			continue;
		endif
		if (HF_IsDoorway(tile))
			if (first)
				return struct{"why" := "That is a doorway. Click the floor inside a room."};
			endif
			if (through_way && depth < HF_WAY_DEPTH && !ways.Exists(tile))
				ways[tile] := 1;
				var beyond := HF_Around4(tile);
				foreach next_tile in beyond
					todo.append(array{next_tile, 1, depth + 1});
				endforeach
			endif
			continue;
		endif
		if (tried.Exists(tile))
			continue;
		endif

		var room := HF_Room(tile);
		var room_tiles := (room.tiles).keys();
		foreach room_tile in room_tiles
			tried[room_tile] := 1;
		endforeach

		var joins := 0;
		if (!below)
			joins := room.closed;
		elseif (room_tiles.size() <= HF_MAX_ROOM)
			var over := 0;
			var floored := 0;
			foreach room_tile in room_tiles
				if (below.Exists(room_tile))
					over := over + 1;
				endif
				if (HF_HasStaticFloor(room_tile))
					floored := floored + 1;
				endif
			endforeach
			if (through_way || over * 100 >= room_tiles.size() * 35)
				if (floored * 10 >= room_tiles.size() * 9)
					joins := 1;
				endif
			endif
		endif
		if (first && !joins)
			return struct{"why" := "That spot is open to the outside, or the opening is too wide for a doorway. Draw a box instead."};
		endif
		first := 0;
		if (!joins)
			continue;
		endif

		foreach room_tile in room_tiles
			tiles[room_tile] := 1;
		endforeach
		var room_ways := (room.ways).keys();
		foreach way_tile in room_ways
			ways[way_tile] := 1;
			var beside := HF_Around4(way_tile);
			foreach next_tile in beside
				if (!tiles.Exists(next_tile))
					todo.append(array{next_tile, 1, 1});
				endif
			endforeach
		endforeach
		SleepMS(1);
	endwhile
	return struct{"z" := hf_seen_z, "tiles" := tiles, "ways" := ways, "ring" := dictionary};
endfunction

// Drops doorways that no longer touch a room and works out the walls around it.
function HF_FinishLevel(byref level)
	HF_UseHeight(level.z);
	var ways := dictionary;
	var ring := dictionary;
	var old_ways := (level.ways).keys();
	foreach way_tile in old_ways
		var around := HF_Around8(way_tile);
		foreach next_tile in around
			if ((level.tiles).Exists(next_tile))
				ways[way_tile] := 1;
				break;
			endif
		endforeach
	endforeach
	var inner := (level.tiles).keys() + ways.keys();
	foreach tile in inner
		var around := HF_Around8(tile);
		foreach next_tile in around
			if (!ring.Exists(next_tile))
				if (HF_IsWall(next_tile))
					ring[next_tile] := 1;
				endif
			endif
		endforeach
	endforeach
	level.ways := ways;
	level.ring := ring;
endfunction

// Rooms, doorways and walls of a level in one dictionary.
function HF_AllTiles(level)
	var everything := dictionary;
	var parts := array{level.tiles, level.ways, level.ring};
	foreach part in parts
		var part_tiles := part.keys();
		foreach tile in part_tiles
			everything[tile] := 1;
		endforeach
	endforeach
	return everything;
endfunction

// The height most floor tiles above this level share, or HF_NO_FLOOR.
function HF_NextFloor(level_tiles, z)
	var counts := dictionary;
	var tiles := level_tiles.keys();
	foreach tile in tiles
		if (hf_floors.Exists(tile))
			var heights := hf_floors[tile];
			foreach height in heights
				if (height >= z + HF_STOREY_MIN && height <= z + HF_STOREY_MAX)
					counts[height] := CInt(counts[height]) + 1;
				endif
			endforeach
		endif
	endforeach
	var best := HF_NO_FLOOR;
	var best_count := 5;
	var found := counts.keys();
	foreach height in found
		if (counts[height] > best_count)
			best := height;
			best_count := counts[height];
		endif
	endforeach
	return best;
endfunction

// Finds the house around a clicked spot.
// Returns struct{ levels, cut } or struct{ why } when there is none.
// "cut" is how many upstairs tiles were left out over a neighbour's room.
function HF_FindHouse(x, y, z, realm)
	if (!HF_LoadTileKinds())
		return struct{"why" := "config/housetiles.cfg is missing."};
	endif
	HF_ReadMap(x, y, realm);

	var start_tile := x * HF_ROW + y;
	var ground_z := HF_NO_FLOOR;
	if (hf_floors.Exists(start_tile))
		var heights := hf_floors[start_tile];
		foreach height in heights
			if (Abs(height - z) <= 3)
				if (ground_z == HF_NO_FLOOR || Abs(height - z) < Abs(ground_z - z))
					ground_z := height;
				endif
			endif
		endforeach
	endif
	if (ground_z == HF_NO_FLOOR)
		ground_z := z;
		// Bare ground, perhaps clicked through a marker that lies one higher.
		var land := GetMapInfo(x, y, realm);
		if (land)
			if (Abs(land.z - z) <= 3)
				ground_z := land.z;
			endif
		endif
	endif

	HF_UseHeight(ground_z);
	if (HF_IsWall(start_tile))
		return struct{"why" := "That is a wall. Click the floor inside a room."};
	endif
	if (!HF_IsFloor(start_tile))
		return struct{"why" := "There is no floor there. Click the floor inside a room."};
	endif
	var level := HF_GrowLevel(array{start_tile}, 0);
	if (level.why)
		return struct{"why" := level.why};
	endif
	HF_FinishLevel(level);

	var levels := array{level};
	var ground := HF_AllTiles(level);
	var below := ground;
	var neighbour_rooms := dictionary;
	var cut := 0;
	while (levels.size() < HF_MAX_LEVELS)
		var next_z := HF_NextFloor(below, levels[levels.size()].z);
		if (next_z == HF_NO_FLOOR)
			break;
		endif
		HF_UseHeight(next_z);
		level := HF_GrowLevel(below.keys(), below);
		cut := cut + HF_CutNeighbours(level, ground, ground_z, neighbour_rooms);
		if (!(level.tiles).size())
			break;
		endif
		HF_FinishLevel(level);
		levels.append(level);
		below := HF_AllTiles(level);
		SleepMS(1);
	endwhile
	return struct{"levels" := levels, "cut" := cut};
endfunction

// Takes out upstairs tiles that lie over a closed ground floor room which isn't
// part of this house. "rooms" remembers each ground tile already judged.
function HF_CutNeighbours(byref level, ground, ground_z, byref rooms)
	HF_UseHeight(ground_z);
	var cut := 0;
	var kept := dictionary;
	var tiles := (level.tiles).keys();
	foreach tile in tiles
		var theirs := 0;
		if (!ground.Exists(tile))
			if (!rooms.Exists(tile))
				rooms[tile] := 0;
				if (HF_IsFloor(tile) && !HF_IsWall(tile) && !HF_IsDoorway(tile) && HF_IsCovered(tile))
					var room := HF_Room(tile);
					var is_room := 0;
					if (room.closed && (room.tiles).size() >= HF_MIN_ROOM)
						is_room := 1;
					endif
					var room_tiles := (room.tiles).keys();
					foreach room_tile in room_tiles
						rooms[room_tile] := is_room;
					endforeach
				endif
			endif
			theirs := rooms[tile];
		endif
		if (theirs)
			cut := cut + 1;
		else
			kept[tile] := 1;
		endif
	endforeach
	level.tiles := kept;
	return cut;
endfunction

///////////////////
// Putting houses together
///////////////////

// Adds the levels of one house to another. Levels within 4 of each other are one.
function HF_Merge(byref levels, extra_levels)
	foreach extra in extra_levels
		var target_index := 0;
		foreach level in levels
			if (Abs(level.z - extra.z) <= 4)
				target_index := _level_iter;
				break;
			endif
		endforeach
		if (target_index)
			var merged := levels[target_index];
			HF_CopyTiles(merged.tiles, extra.tiles);
			HF_CopyTiles(merged.ways, extra.ways);
			HF_CopyTiles(merged.ring, extra.ring);
			levels[target_index] := merged;
		else
			var ordered := {};
			var placed := 0;
			foreach level in levels
				if (!placed && extra.z < level.z)
					ordered.append(extra);
					placed := 1;
				endif
				ordered.append(level);
			endforeach
			if (!placed)
				ordered.append(extra);
			endif
			levels := ordered;
		endif
	endforeach
endfunction

function HF_CopyTiles(byref into_tiles, from_tiles)
	var tiles := from_tiles.keys();
	foreach tile in tiles
		into_tiles[tile] := 1;
	endforeach
endfunction

// Removes the room at a clicked spot. Returns how many tiles went.
function HF_RemoveRoom(byref levels, x, y, z)
	var start_tile := x * HF_ROW + y;
	foreach level in levels
		if (Abs(level.z - z) <= 5 && (level.tiles).Exists(start_tile))
			var tiles := level.tiles;
			var removed := 0;
			var todo := array{start_tile};
			tiles.erase(start_tile);
			while (todo.size())
				var tile := todo[todo.size()];
				todo.erase(todo.size());
				removed := removed + 1;
				var around := HF_Around4(tile);
				foreach next_tile in around
					if (tiles.Exists(next_tile))
						tiles.erase(next_tile);
						todo.append(next_tile);
					endif
				endforeach
			endwhile
			level.tiles := tiles;
			HF_DropLooseEdges(level);
			levels[_level_iter] := level;
			if (!tiles.size())
				levels.erase(_level_iter);
			endif
			return removed;
		endif
	endforeach
	return 0;
endfunction

// Doorways and walls that no longer touch a room. Works without the map, because
// the house may be put together from several clicks.
function HF_DropLooseEdges(byref level)
	var edges := array{"ways", "ring"};
	foreach edge_name in edges
		var old_tiles := level[edge_name];
		var kept := dictionary;
		var edge_tiles := old_tiles.keys();
		foreach tile in edge_tiles
			var around := HF_Around8(tile);
			foreach next_tile in around
				if ((level.tiles).Exists(next_tile))
					kept[tile] := 1;
					break;
				endif
			endforeach
		endforeach
		level[edge_name] := kept;
	endforeach
endfunction

// A drawn box as levels, so it can be merged with a found house. The corners may
// be clicked in any order.
function HF_BoxLevels(corner_a, corner_b, stories)
	var x1 := corner_a.x, x2 := corner_b.x;
	var y1 := corner_a.y, y2 := corner_b.y;
	var base_z := corner_a.z;
	if (x1 > x2)
		x1 := corner_b.x;
		x2 := corner_a.x;
	endif
	if (y1 > y2)
		y1 := corner_b.y;
		y2 := corner_a.y;
	endif
	if (corner_b.z < base_z)
		base_z := corner_b.z;
	endif

	var levels := {};
	var storey;
	for (storey := 0; storey < stories; storey := storey + 1)
		var tiles := dictionary;
		var x, y;
		for (x := x1; x <= x2; x := x + 1)
			for (y := y1; y <= y2; y := y + 1)
				tiles[x * HF_ROW + y] := 1;
			endfor
		endfor
		levels.append(struct{"z" := base_z + storey * 20, "tiles" := tiles, "ways" := dictionary, "ring" := dictionary});
	endfor
	return levels;
endfunction

// Takes out every tile that already belongs to another static house.
// Returns how many tiles went.
function HF_RemoveOverlap(byref levels, realm)
	if (!levels.size())
		return 0;
	endif
	var some_tiles := HF_AllTiles(levels[1]).keys();
	var middle := some_tiles[CInt((some_tiles.size() + 1) / 2)];
	var mx := CInt(middle / HF_ROW);
	var my := middle % HF_ROW;
	var their_boxes := {};
	var nearby := ListObjectsInBox(mx - 100, my - 100, -128, mx + 100, my + 100, 127, realm);
	foreach thing in nearby
		if (thing.objtype in array{0x20BD1, 0x20BD2, 0x20BCF, 0x20BD0, 0x260FA})
			var footage_boxes := GetObjProperty(thing, "footage");
			if (footage_boxes)
				foreach box in footage_boxes
					their_boxes.append(box);
				endforeach
			endif
		endif
	endforeach
	if (!their_boxes.size())
		return 0;
	endif

	var removed := 0;
	var cleaned := {};
	foreach level in levels
		var parts := array{"tiles", "ways", "ring"};
		foreach part_name in parts
			var kept := dictionary;
			var part_dict := level[part_name];
			var tiles := part_dict.keys();
			foreach tile in tiles
				var x := CInt(tile / HF_ROW);
				var y := tile % HF_ROW;
				var taken := 0;
				foreach box in their_boxes
					if (x >= box[1] && x <= box[4] && y >= box[2] && y <= box[5] && level.z + 5 >= box[3] && level.z <= box[6])
						taken := 1;
						break;
					endif
				endforeach
				if (taken)
					// A shared wall is expected; only count rooms.
					if (part_name == "tiles")
						removed := removed + 1;
					endif
				else
					kept[tile] := 1;
				endif
			endforeach
			level[part_name] := kept;
		endforeach
		if ((level.tiles).size())
			cleaned.append(level);
		endif
	endforeach
	levels := cleaned;
	return removed;
endfunction

///////////////////
// Results
///////////////////

function HF_CountTiles(levels)
	var total := 0;
	foreach level in levels
		total := total + HF_AllTiles(level).size();
	endforeach
	return total;
endfunction

// The house as "footage": boxes of {x1, y1, z1, x2, y2, z2}. Each level reaches up
// to just under the next one.
function HF_Boxes(levels)
	var boxes := {};
	foreach level in levels
		var top_z := level.z + HF_TOP_HEIGHT;
		if (_level_iter < levels.size())
			var next_z := levels[_level_iter + 1].z - 1;
			if (next_z > level.z)
				top_z := next_z;
			endif
		endif

		var left_tiles := HF_AllTiles(level);
		var ordered := left_tiles.keys();
		ordered.sort();
		foreach tile in ordered
			if (!left_tiles.Exists(tile))
				continue;
			endif
			// As far south as it goes, then as many whole columns east.
			var last := tile;
			while (left_tiles.Exists(last + 1))
				last := last + 1;
			endwhile
			var columns := 1;
			var whole := 1;
			var one;
			while (whole)
				for (one := tile; one <= last; one := one + 1)
					if (!left_tiles.Exists(one + columns * HF_ROW))
						whole := 0;
						break;
					endif
				endfor
				if (whole)
					columns := columns + 1;
				endif
			endwhile
			var column;
			for (column := 0; column < columns; column := column + 1)
				for (one := tile; one <= last; one := one + 1)
					left_tiles.erase(one + column * HF_ROW);
				endfor
			endfor
			var x := CInt(tile / HF_ROW);
			boxes.append(array{x, tile % HF_ROW, level.z, x + columns - 1, last % HF_ROW, top_z});
		endforeach
		SleepMS(1);
	endforeach
	return boxes;
endfunction

///////////////////
// Showing it in game: coloured tiles that are never saved
///////////////////

function HF_ClearMarks()
	foreach mark in hf_marks
		if (mark)
			DestroyItem(mark);
		endif
	endforeach
	hf_marks := {};
endfunction

// Rooms in the given colour, doorways in yellow. Returns 0 when the level was too
// big to show completely.
function HF_ShowLevel(level, hue, realm)
	var way_tiles := (level.ways).keys();
	foreach tile in way_tiles
		if (!HF_PlaceMark(tile, level.z, HF_WAY_HUE, realm))
			return 0;
		endif
	endforeach
	var room_tiles := (level.tiles).keys();
	foreach tile in room_tiles
		if (!HF_PlaceMark(tile, level.z, hue, realm))
			return 0;
		endif
	endforeach
	return 1;
endfunction

function HF_PlaceMark(tile, z, hue, realm)
	if (hf_marks.size() >= HF_MAX_MARKS)
		return 0;
	endif
	var mark := CreateItemAtLocation(CInt(tile / HF_ROW), tile % HF_ROW, z + 1, HF_MARK_OBJTYPE, 1, realm);
	if (mark)
		mark.color := hue;
		mark.decayat := ReadGameClock() + 3600; // if this script ever dies with them out
		hf_marks.append(mark);
	endif
	return 1;
endfunction
