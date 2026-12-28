// townlife.inc -- the towns with adventurers in them (2026-12-24): reading config/towns.cfg, the way from stop to stop, placing and
// removing adventurers. Used by the adventurers themselves, the keeper and the .townlife command.

use uo;
use os;
use basic;
use math;
use util;
use cfgfile;

const TLC_TEMPLATE := ":townlife:townadventurer";	// npcdesc.cfg of this package
const TLC_GUARD_TEMPLATE := ":townlife:townlifeguard";
// events of the engine
const TLC_EV_SPEECH := 0x00000001;
const TLC_EV_ENGAGED := 0x00000002;
const TLC_EV_DAMAGED := 0x00000008;
const TLC_TOWN_PROP := "TownLifeTown";	// on the adventurer: the id of its town
const TLC_ON_PROP := "TownLifeOn";	// global property: the ids of the towns that are on. Saved
const TLC_INSIDE_PROP := "#TownLifeInside";	// global property: the ids of the towns whose people stay inside (2026-12-27)
const TLC_BORN_PROP := "TownLifeBorn";	// on an adventurer or guard: its own serial, written when this package made it
const TLC_SIZE_PROP := "TownLifeSize";	// global property: town -> how many (.townlife size). Saved; a town that is not in it goes by towns.cfg
const TLC_MOST := 40;			// more than this and they stand in each other's way
const TLC_PATH_FLAGS := 0x03;		// FP_IGNORE_MOBILES + FP_IGNORE_DOORS

function TL_TownIds()

	return GetConfigStringKeys( ReadConfigFile( ":townlife:towns" ) );

endfunction

function TL_TownsOn()

	var tl_on := GetGlobalProperty( TLC_ON_PROP );
	if( TypeOf( tl_on ) != "Array" )
		return array{};
	endif
	return tl_on;

endfunction

function TL_IsOn( tl_id )

	var tl_on := TL_TownsOn();
	return ( tl_id in tl_on );

endfunction

function TL_SetOn( tl_id, tl_wanted )

	var tl_new := array{};
	var tl_old := TL_TownsOn();
	foreach tl_one in tl_old
		if( tl_one != tl_id )
			tl_new.append( tl_one );
		endif
	endforeach
	if( tl_wanted )
		tl_new.append( tl_id );
	endif
	return SetGlobalProperty( TLC_ON_PROP, tl_new );

endfunction

// 2026-12-27: while a town is attacked (the invasion package) its people stay inside: the keeper takes them away and makes new ones when
// it is over. Not saved.
function TL_IsInside( tl_id )

	var tl_list := GetGlobalProperty( TLC_INSIDE_PROP );
	if( TypeOf( tl_list ) != "Array" )
		return 0;
	endif
	return ( tl_id in tl_list );

endfunction

function TL_SetInside( tl_id, tl_wanted )

	var tl_new := array{};
	var tl_old := GetGlobalProperty( TLC_INSIDE_PROP );
	if( TypeOf( tl_old ) == "Array" )
		foreach tl_one in tl_old
			if( tl_one != tl_id )
				tl_new.append( tl_one );
			endif
		endforeach
	endif
	if( tl_wanted )
		tl_new.append( tl_id );
	endif
	return SetGlobalProperty( TLC_INSIDE_PROP, tl_new );

endfunction

// The number set with .townlife size, 0 when none is set.
function TL_SizeSet( tl_id )

	var tl_saved := GetGlobalProperty( TLC_SIZE_PROP );
	if( TypeOf( tl_saved ) != "Dictionary" )
		return 0;
	endif
	return CInt( tl_saved[Lower( tl_id )] );

endfunction

// tl_number 0: back to the Size in towns.cfg.
function TL_SetSize( tl_id, tl_number )

	var tl_saved := GetGlobalProperty( TLC_SIZE_PROP );
	if( TypeOf( tl_saved ) != "Dictionary" )
		tl_saved := dictionary;
	endif
	if( tl_number )
		tl_saved[Lower( tl_id )] := tl_number;
	else
		tl_saved.erase( Lower( tl_id ) );
	endif
	return SetGlobalProperty( TLC_SIZE_PROP, tl_saved );

endfunction

// Everything about a town in one struct, 0 when there is no such town.
//   nodes: id -> struct{ x, y, z }, links: id -> array of ids, stops: array of struct{ node, weight, place, kind, words }
function TL_LoadTown( tl_id )

	var tl_elem := FindConfigElem( ReadConfigFile( ":townlife:towns" ), tl_id );
	if( !tl_elem )
		return 0;
	endif

	var tl_box := SplitWords( Trim( GetConfigString( tl_elem, "Box" ) ) );
	var tl_town := struct{
		id := tl_id,
		name := GetConfigString( tl_elem, "Name" ),
		realm := GetConfigString( tl_elem, "Realm" ),
		x1 := CInt( tl_box[1] ),
		y1 := CInt( tl_box[2] ),
		x2 := CInt( tl_box[3] ),
		y2 := CInt( tl_box[4] ),
		people := CInt( GetConfigInt( tl_elem, "Size" ) ),
		race := GetConfigString( tl_elem, "Race" ),
		visitors := CInt( GetConfigInt( tl_elem, "VisitorPercent" ) ),
		home := GetConfigString( tl_elem, "Home" ),
		respawn := CInt( GetConfigInt( tl_elem, "RespawnMinutes" ) ) * 60,
		guarded := CInt( GetConfigInt( tl_elem, "Guarded" ) ),
		guardmax := CInt( GetConfigInt( tl_elem, "GuardMaxHits" ) )
	};

	if( TL_SizeSet( tl_id ) )
		tl_town.people := TL_SizeSet( tl_id );
	endif

	var tl_nodes := dictionary;
	var tl_links := dictionary;
	var tl_lines := GetConfigStringArray( tl_elem, "Node" );
	foreach tl_line in tl_lines
		var tl_bits := SplitWords( Trim( tl_line ) );
		tl_nodes[tl_bits[1]] := struct{ x := CInt( tl_bits[2] ), y := CInt( tl_bits[3] ), z := CInt( tl_bits[4] ) };
		tl_links[tl_bits[1]] := array{};
	endforeach

	tl_lines := GetConfigStringArray( tl_elem, "Link" );
	foreach tl_line in tl_lines
		var tl_ends := SplitWords( Trim( tl_line ) );
		var tl_from := tl_links[tl_ends[1]];
		tl_from.append( tl_ends[2] );
		tl_links[tl_ends[1]] := tl_from;
		tl_from := tl_links[tl_ends[2]];
		tl_from.append( tl_ends[1] );
		tl_links[tl_ends[2]] := tl_from;
	endforeach

	var tl_stops := array{};
	tl_lines := GetConfigStringArray( tl_elem, "Stop" );
	foreach tl_line in tl_lines
		var tl_parts := SplitWords( tl_line, "|" );
		tl_stops.append( struct{ node := Trim( tl_parts[1] ), weight := CInt( tl_parts[2] ), place := tl_parts[3], kind := tl_parts[4], words := SplitWords( tl_parts[5] ) } );
	endforeach

	tl_town.+nodes := tl_nodes;
	tl_town.+links := tl_links;
	tl_town.+stops := tl_stops;
	return tl_town;

endfunction

// The stop at a node, 0 when the node is only a point on the way.
function TL_StopAt( byref tl_town, tl_node_id )

	var tl_stops := tl_town.stops;
	foreach tl_stop in tl_stops
		if( tl_stop.node == tl_node_id )
			return tl_stop;
		endif
	endforeach
	return 0;

endfunction

// The node of a random stop, never tl_not. The weights in towns.cfg say how much a stop is liked.
function TL_PickStop( byref tl_town, tl_not )

	var tl_hat := array{};
	var tl_stops := tl_town.stops;
	foreach tl_stop in tl_stops
		if( tl_stop.node != tl_not )
			var tl_i;
			for( tl_i := 1; tl_i <= tl_stop.weight; tl_i := tl_i + 1 )
				tl_hat.append( tl_stop.node );
			endfor
		endif
	endforeach
	return tl_hat[RandomInt( tl_hat.size() ) + 1];

endfunction

// The id of the node nearest to a spot, as the crow flies. 2026-12-25: one on the same floor goes before one above or below.
function TL_NearestNode( byref tl_town, tl_x, tl_y, tl_z )

	var tl_best := "";
	var tl_best_far := 9999;
	var tl_nodes := tl_town.nodes;
	var tl_ids := tl_nodes.keys();
	foreach tl_id in tl_ids
		var tl_node := tl_nodes[tl_id];
		var tl_far := CoordinateDistance( tl_x, tl_y, tl_node.x, tl_node.y );
		if( Abs( tl_z - tl_node.z ) >= 10 )
			tl_far := tl_far + 30;
		endif
		if( tl_far < tl_best_far )
			tl_best_far := tl_far;
			tl_best := tl_id;
		endif
	endforeach
	return tl_best;

endfunction

// The ids of the nodes to walk over from one node to another, without the first one; 0 when there is no way.
function TL_FindRoute( byref tl_town, tl_from, tl_goal )

	var tl_links := tl_town.links;
	var tl_came := dictionary;
	tl_came[tl_from] := tl_from;
	var tl_line := array{ tl_from };
	var tl_at := 1;
	while( tl_at <= tl_line.size() )
		var tl_id := tl_line[tl_at];
		if( tl_id == tl_goal )
			break;
		endif
		var tl_next := tl_links[tl_id];
		foreach tl_other in tl_next
			if( !tl_came.exists( tl_other ) )
				tl_came[tl_other] := tl_id;
				tl_line.append( tl_other );
			endif
		endforeach
		tl_at := tl_at + 1;
	endwhile
	if( !tl_came.exists( tl_goal ) )
		return 0;
	endif

	var tl_back := array{};
	var tl_step := tl_goal;
	while( tl_step != tl_from )
		tl_back.append( tl_step );
		tl_step := tl_came[tl_step];
	endwhile
	var tl_route := array{};
	var tl_i;
	for( tl_i := tl_back.size(); tl_i >= 1; tl_i := tl_i - 1 )
		tl_route.append( tl_back[tl_i] );
	endfor
	return tl_route;

endfunction

// A free tile within two steps of a node that can be reached from it, so they don't all stand on the same spot.
function TL_SpotNear( byref tl_town, tl_node_id )

	var tl_nodes := tl_town.nodes;
	var tl_node := tl_nodes[tl_node_id];
	var tl_try;
	for( tl_try := 1; tl_try <= 8; tl_try := tl_try + 1 )
		var tl_x := tl_node.x + RandomInt( 5 ) - 2;
		var tl_y := tl_node.y + RandomInt( 5 ) - 2;
		var tl_stand := GetStandingHeight( tl_x, tl_y, tl_node.z - 1, tl_town.realm );
		if( TypeOf( tl_stand ) == "Struct" )
			if( Abs( tl_stand.z - tl_node.z ) <= 2 )
				var tl_there := ListMobilesNearLocation( tl_x, tl_y, tl_stand.z, 0, tl_town.realm );
				if( !tl_there.size() )
					var tl_path := FindPath( tl_node.x, tl_node.y, tl_node.z, tl_x, tl_y, tl_stand.z, tl_town.realm, TLC_PATH_FLAGS, 2 );
					if( TypeOf( tl_path ) == "Array" )
						if( tl_path.size() <= 4 )
							return struct{ x := tl_x, y := tl_y, z := tl_stand.z };
						endif
					endif
				endif
			endif
		endif
	endfor
	return tl_node;

endfunction

// The adventurers of a town. They never leave its box.
function TL_Adventurers( byref tl_town )

	var tl_found := array{};
	var tl_mobs := ListMobilesInBox( tl_town.x1, tl_town.y1, -128, tl_town.x2, tl_town.y2, 127, tl_town.realm );
	foreach tl_mob in tl_mobs
		if( tl_mob.npctemplate == TLC_TEMPLATE )
			tl_found.append( tl_mob );
		endif
	endforeach
	return tl_found;

endfunction

function TL_Spawn( byref tl_town, tl_node_id )

	var tl_spot := TL_SpotNear( tl_town, tl_node_id );
	var tl_npc := CreateNpcFromTemplate( TLC_TEMPLATE, tl_spot.x, tl_spot.y, tl_spot.z, 0, tl_town.realm, 1 );
	if( !tl_npc )
		SysLog( "townlife: no adventurer at " + tl_node_id + " in " + tl_town.name + ": " + tl_npc.errortext );
		return 0;
	endif
	tl_npc.saveonexit := 0;		// the keeper makes new ones after a restart
	SetObjProperty( tl_npc, TLC_TOWN_PROP, tl_town.id );
	SetObjProperty( tl_npc, TLC_BORN_PROP, tl_npc.serial );
	return tl_npc;

endfunction

function TL_Remove( tl_npc )

	SetObjProperty( tl_npc, "guardkill", 1 );
	return tl_npc.kill();

endfunction

// Takes some adventurers away, the ones that no player sees first. Returns how many.
function TL_RemoveSome( byref tl_town, tl_number )

	var tl_unseen := array{};
	var tl_seen := array{};
	var tl_people := TL_Adventurers( tl_town );
	foreach tl_npc in tl_people
		var tl_watchers := ListMobilesNearLocationEx( tl_npc.x, tl_npc.y, tl_npc.z, 22, LISTEX_FLAG_NORMAL + LISTEX_FLAG_PLAYERS_ONLY, tl_npc.realm );
		if( tl_watchers.size() )
			tl_seen.append( tl_npc );
		else
			tl_unseen.append( tl_npc );
		endif
	endforeach
	tl_unseen := tl_unseen + tl_seen;
	var tl_gone := 0;
	foreach tl_npc in tl_unseen
		if( tl_gone < tl_number )
			TL_Remove( tl_npc );
			tl_gone := tl_gone + 1;
		endif
	endforeach
	return tl_gone;

endfunction

// 1 when this package made it. A copy (custom spawnpoint) carries the serial of somebody else, any other one none at all.
function TL_IsOurs( tl_npc )

	return ( CInt( GetObjProperty( tl_npc, TLC_BORN_PROP ) ) == tl_npc.serial );

endfunction

// Takes all adventurers of a town away. Returns how many.
function TL_RemoveAll( byref tl_town )

	var tl_people := TL_Adventurers( tl_town );
	foreach tl_npc in tl_people
		TL_Remove( tl_npc );
	endforeach
	return tl_people.size();

endfunction

// The lines of one block of config/talk.cfg ("Line" what they say, "Word" what they listen for); an empty array when it is missing.
function TL_TalkLines( tl_block, tl_key := "Line" )

	var tl_elem := FindConfigElem( ReadConfigFile( ":townlife:talk" ), tl_block );
	if( !tl_elem )
		return array{};
	endif
	var tl_lines := GetConfigStringArray( tl_elem, tl_key );
	if( TypeOf( tl_lines ) != "Array" )
		return array{};
	endif
	return tl_lines;

endfunction
