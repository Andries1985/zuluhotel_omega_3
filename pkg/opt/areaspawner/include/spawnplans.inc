/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Spawn plans, 2026-12-18: whole places of area spawners and gates, built from config/spawnplans.cfg by .spawnplans.
//
//	A plan's spawners are ordinary area spawners named "plan_<block name>" (the .areaspawner gump shows and edits them),
//	with two extra record fields, plan and plan_area. Its gates are blue moongates (0x7010, the staff gate in the Zento
//	plaza) with the CProps scripts/items/moongate.src reads, plus SpawnPlan / SpawnPlanGate. What a plan built is kept
//	in the datafile :areaspawner:spawnplans (one element per plan: Spawners, Gates, Sig, BuiltAt, BuiltBy), so Remove
//	takes away exactly that, even after the plan file changed.
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

use os;
use uo;
use cfgfile;
use datafile;
use basic;
use util;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include ":areaspawner:areaspawner";

const SPAWNPLANS_CFG		:= ":areaspawner:spawnplans";
const SPAWNPLANS_DF		:= ":areaspawner:spawnplans";
const SPAWNPLAN_GATE_OBJTYPE	:= 0x7010;	// bluemoongate2 (config/itemdesc.cfg), WalkOnScript moongate
const SPAWNPLAN_NAME_PREFIX	:= "plan_";


// A cfg property as text, "" when the block has none (a missing property is an error, not "").
function SP_Str( elem, prop )
	var value := GetConfigString( elem, prop );
	if( value == error )
		return "";
	endif
	return CStr( value );
endfunction


function SP_Cfg()
	return ReadConfigFile( SPAWNPLANS_CFG );
endfunction


// Throws away the engine's cached copy, so the next read sees the file as it is on disk now.
function SP_ReloadCfg()
	UnloadConfigFile( SPAWNPLANS_CFG );
	return SP_Cfg();
endfunction


// The plan names, from the SpawnPlan blocks (a block with a Title and no Plan line).
function SP_PlanKeys()
	var keys := array{};
	var cfg := SP_Cfg();
	if( !cfg )
		return keys;
	endif
	foreach elem in cfg
		if( SP_Str( elem, "Title" ) != "" )
			if( SP_Str( elem, "Plan" ) == "" )
				keys.append( _elem_iter );
			endif
		endif
	endforeach
	return keys;
endfunction


function SP_PlanTitle( plan )
	var cfg := SP_Cfg();
	if( !cfg )
		return plan;
	endif
	var elem := FindConfigElem( cfg, plan );
	if( !elem )
		return plan;
	endif
	var title := SP_Str( elem, "Title" );
	if( title == "" )
		return plan;
	endif
	return title;
endfunction


function SP_SpawnerName( area_key )
	return SPAWNPLAN_NAME_PREFIX+area_key;
endfunction


// One PlanArea block, checked. problems lists everything that stops it from being built.
function SP_ReadArea( elem, key )
	var area := struct{ key := key, title := SP_Str( elem, "Title" ), order := CInt( SP_Str( elem, "Order" ) ),
		realm := Lower( SP_Str( elem, "Realm" ) ), kind := "area", label := "", minx := 0, maxx := 0, miny := 0, maxy := 0,
		lines := array{}, skips := array{}, problems := array{} };
	if( area.title == "" )
		area.title := key;
	endif

	if( !( area.realm in AreaSpawnerRealms() ) )
		area.problems.append( "unknown realm '"+area.realm+"'" );
	endif

	var area_id := SP_Str( elem, "Area" );
	var box_text := SP_Str( elem, "Box" );
	var point_text := SP_Str( elem, "Point" );
	if( area_id != "" )
		var found := LookupAreaCfgBox( area.realm, area_id );
		if( !found )
			area.problems.append( "areas.cfg has no area id="+area_id+" in "+area.realm );
		else
			area.minx := found.minx;
			area.maxx := found.maxx;
			area.miny := found.miny;
			area.maxy := found.maxy;
			area.label := found.label;
		endif
	elseif( box_text != "" )
		var b := SplitWords( box_text );
		if( b.size() != 4 )
			area.problems.append( "Box needs four numbers: min_x max_x min_y max_y" );
		else
			area.minx := CInt( b[1] );
			area.maxx := CInt( b[2] );
			area.miny := CInt( b[3] );
			area.maxy := CInt( b[4] );
			area.label := area.title;
			if( area.minx >= area.maxx || area.miny >= area.maxy )
				area.problems.append( "Box is empty or the wrong way round (min_x max_x min_y max_y)" );
			endif
		endif
	elseif( point_text != "" )
		var p := SplitWords( point_text );
		if( p.size() != 2 )
			area.problems.append( "Point needs two numbers: x y" );
		else
			area.kind := "individual";
			area.minx := CInt( p[1] );
			area.maxx := area.minx;
			area.miny := CInt( p[2] );
			area.maxy := area.miny;
			area.label := area.title;
		endif
	else
		area.problems.append( "no Area, Box or Point" );
	endif

	// 2026-12-18: Skip <min_x> <max_x> <min_y> <max_y> = a box inside the area where nothing is placed (a sealed pocket)
	var raw_skips := GetConfigStringArray( elem, "Skip" );
	if( raw_skips )
		foreach raw in raw_skips
			var k := SplitWords( raw );
			if( k.size() != 4 )
				area.problems.append( "Skip needs four numbers: min_x max_x min_y max_y" );
			else
				area.skips.append( array{ CInt( k[1] ), CInt( k[2] ), CInt( k[3] ), CInt( k[4] ) } );
			endif
		endforeach
	endif

	var groups_cfg := ReadConfigFile( AREASPAWNER_CFG );
	var raw_lines := GetConfigStringArray( elem, "Line" );
	if( !raw_lines || !raw_lines.size() )
		area.problems.append( "no Line" );
		raw_lines := array{};
	endif
	foreach raw in raw_lines
		var w := SplitWords( raw );
		if( w.size() != 6 )
			area.problems.append( "Line needs six words (group|npc, what, fewest, most, minutes, at once): "+raw );
			continue;
		endif
		var line := struct{ source := Lower( w[1] ), ref := w[2], min := CInt( w[3] ), max := CInt( w[4] ), minutes := CInt( w[5] ), per := CInt( w[6] ) };
		if( line.source == "group" )
			line.ref := CInt( line.ref );
			if( !groups_cfg[line.ref] )
				area.problems.append( "areagroups.cfg has no group "+CStr( line.ref ) );
			endif
		elseif( line.source == "npc" )
			line.ref := Lower( line.ref );
			if( !NpcDescElem( line.ref ) )
				area.problems.append( "npcdesc.cfg has no template "+line.ref );
			elseif( SpawnerBarred( line.ref ) )	// 2026-12-24
				area.problems.append( "no spawner may use the template "+line.ref );
			endif
		else
			area.problems.append( "a Line must start with group or npc: "+raw );
		endif
		if( line.min < 1 || line.max < line.min || line.minutes < 1 || line.per < 1 )
			area.problems.append( "fewest, most, minutes and at once must be 1 or more, and most at least fewest: "+raw );
		endif
		area.lines.append( line );
	endforeach

	return area;
endfunction


// "<realm> <x> <y> <z>" -> struct, or 0.
function SP_ReadSpot( text )
	var w := SplitWords( text );
	if( w.size() != 4 )
		return 0;
	endif
	return struct{ realm := Lower( w[1] ), x := CInt( w[2] ), y := CInt( w[3] ), z := CInt( w[4] ) };
endfunction


function SP_ReadGate( elem, key )
	var gate := struct{ key := key, name := SP_Str( elem, "Name" ), spot := SP_ReadSpot( SP_Str( elem, "At" ) ),
		dest := SP_ReadSpot( SP_Str( elem, "To" ) ), color := CInt( SP_Str( elem, "Color" ) ), problems := array{} };
	if( gate.name == "" )
		gate.name := "a moongate";
	endif
	if( !gate.spot )
		gate.problems.append( "At needs realm x y z" );
	elseif( !( gate.spot.realm in AreaSpawnerRealms() ) )
		gate.problems.append( "At: unknown realm '"+gate.spot.realm+"'" );
	endif
	if( !gate.dest )
		gate.problems.append( "To needs realm x y z" );
	elseif( !( gate.dest.realm in AreaSpawnerRealms() ) )
		gate.problems.append( "To: unknown realm '"+gate.dest.realm+"'" );
	endif
	return gate;
endfunction


// The plan's areas, in Order, then block name.
function SP_PlanAreas( plan )
	var found := array{};
	var cfg := SP_Cfg();
	if( !cfg )
		return found;
	endif
	foreach elem in cfg
		if( SP_Str( elem, "Plan" ) == plan )
			if( SP_Str( elem, "At" ) == "" )
				found.append( SP_ReadArea( elem, _elem_iter ) );
			endif
		endif
	endforeach

	// a short insertion sort: plans hold a handful of areas
	var i;
	var j;
	for( i := 2; i <= found.size(); i := i + 1 )
		var moving := found[i];
		j := i - 1;
		while( j >= 1 )
			var here := found[j];
			if( here.order < moving.order )
				break;
			elseif( here.order == moving.order && here.key <= moving.key )
				break;
			endif
			found[j + 1] := here;
			j := j - 1;
		endwhile
		found[j + 1] := moving;
	endfor
	return found;
endfunction


function SP_PlanGates( plan )
	var found := array{};
	var cfg := SP_Cfg();
	if( !cfg )
		return found;
	endif
	foreach elem in cfg
		if( SP_Str( elem, "Plan" ) == plan )
			if( SP_Str( elem, "At" ) != "" )
				found.append( SP_ReadGate( elem, _elem_iter ) );
			endif
		endif
	endforeach
	return found;
endfunction


// Everything the plan file says about the plan, as one string: a built plan whose file text changed shows "changed".
function SP_PlanSignature( plan )
	var sig := "";
	var cfg := SP_Cfg();
	if( !cfg )
		return sig;
	endif
	var props := array{ "Title", "Order", "Realm", "Area", "Box", "Point", "Name", "At", "To", "Color" };
	foreach elem in cfg
		var key := _elem_iter;
		if( SP_Str( elem, "Plan" ) == plan || key == plan )
			sig := sig+"["+key;
			foreach prop in props
				sig := sig+"|"+SP_Str( elem, prop );
			endforeach
			var raw_lines := GetConfigStringArray( elem, "Line" );
			if( raw_lines )
				foreach raw in raw_lines
					sig := sig+"|"+raw;
				endforeach
			endif
			var raw_skips := GetConfigStringArray( elem, "Skip" );
			if( raw_skips )
				foreach raw in raw_skips
					sig := sig+"|skip "+raw;
				endforeach
			endif
			sig := sig+"]";
		endif
	endforeach
	return sig;
endfunction


// ------------------------------------------------------------------------------------------------ what was built

function SP_OpenDF( create )
	return DFOpenDataFile( SPAWNPLANS_DF, create );
endfunction


// struct{ spawners := array of struct{realm, name, prefix}, gates := dictionary gate key -> serial, sig, built_at, built_by }
function SP_LoadBuilt( plan )
	var built := struct{ spawners := array{}, gates := dictionary{}, sig := "", built_at := "", built_by := "" };
	var df := SP_OpenDF( DF_NO_CREATE );
	if( !df || df == error )
		return built;
	endif
	var elem := DFFindElement( df, plan, DF_NO_CREATE );
	if( elem && elem != error )
		var stored := elem.GetProp( "Data" );
		if( stored && stored != error )
			built := stored;
		endif
	endif
	UnloadDataFile( SPAWNPLANS_DF );
	return built;
endfunction


function SP_SaveBuilt( plan, built )
	var df := SP_OpenDF( DF_CREATE );
	if( !df || df == error )
		return 0;
	endif
	if( !built.spawners.size() && !built.gates.size() )
		df.DeleteElement( plan );
		UnloadDataFile( SPAWNPLANS_DF );
		return 1;
	endif
	var elem := DFFindElement( df, plan, DF_CREATE );
	if( !elem || elem == error )
		UnloadDataFile( SPAWNPLANS_DF );
		return 0;
	endif
	elem.SetProp( "Data", built );
	UnloadDataFile( SPAWNPLANS_DF );
	return 1;
endfunction


function SP_AreaRecord( area )
	return LoadAreaSpawner( area.realm, SP_SpawnerName( area.key ), AreaSpawnerKindPrefix( area.kind, 0 ) );
endfunction


function SP_GateItem( built, gate_key )
	if( !built.gates.Exists( gate_key ) )
		return 0;
	endif
	var item := SystemFindObjectBySerial( CInt( built.gates[gate_key] ) );
	if( !item )
		return 0;
	endif
	return item;
endfunction


// ------------------------------------------------------------------------------------------------ building

// Makes the area's spawner, switched on, and starts the full respawn that fills every line at once.
// Returns "" when done, else why not.
function SP_BuildArea( who, plan, area )
	if( area.problems.size() )
		return area.title+": "+area.problems[1];
	endif
	var name := SP_SpawnerName( area.key );
	var prefix := AreaSpawnerKindPrefix( area.kind, 0 );
	if( LoadAreaSpawner( area.realm, name, prefix ) )
		return "";	// already there
	endif
	if( !CreateAreaSpawner( area.realm, name, who, prefix ) )
		return area.title+": the spawner could not be made";
	endif

	set_critical( 1 );
	var record := LoadAreaSpawner( area.realm, name, prefix );
	record.minx := area.minx;
	record.maxx := area.maxx;
	record.miny := area.miny;
	record.maxy := area.maxy;
	record.area_label := area.label;
	record.+skip := area.skips;
	record.+plan := plan;
	record.+plan_area := area.key;
	var lines := area.lines;
	foreach line in lines
		record := AddAreaSpawnerEntry( record, line.source, line.ref, line.min, line.max, line.minutes * 60, 0, line.per );
	endforeach
	record.enabled := 1;
	SaveAreaSpawner( area.realm, name, record, who, prefix );

	var built := SP_LoadBuilt( plan );
	var spawners := built.spawners;
	var known := 0;
	foreach spawner in spawners
		if( spawner.name == name && spawner.realm == area.realm && spawner.prefix == prefix )
			known := 1;
		endif
	endforeach
	if( !known )
		built.spawners.append( struct{ realm := area.realm, name := name, prefix := prefix } );
	endif
	SP_SaveBuilt( plan, built );
	set_critical( 0 );

	Start_Script( ":areaspawner:areaspawnerfullrespawn", array{ area.realm, name, prefix } );
	return "";
endfunction


function SP_BuildGate( plan, gate )
	if( gate.problems.size() )
		return "gate "+gate.name+": "+gate.problems[1];
	endif
	var built := SP_LoadBuilt( plan );
	if( SP_GateItem( built, gate.key ) )
		return "";	// already there
	endif
	var item := CreateItemAtLocation( gate.spot.x, gate.spot.y, gate.spot.z, SPAWNPLAN_GATE_OBJTYPE, 1, gate.spot.realm );
	if( !item )
		return "gate "+gate.name+": could not be placed at "+CStr( gate.spot.x )+" "+CStr( gate.spot.y )+" "+CStr( gate.spot.z )+" ("+CStr( item.errortext )+")";
	endif
	item.movable := 0;
	item.decayat := 0;
	SetName( item, gate.name );
	if( gate.color )
		item.color := gate.color;
	endif
	SetObjProperty( item, "GateDestX", gate.dest.x );
	SetObjProperty( item, "GateDestY", gate.dest.y );
	SetObjProperty( item, "GateDestZ", gate.dest.z );
	SetObjProperty( item, "GateDestRealm", gate.dest.realm );
	SetObjProperty( item, "IgnoreCheck", 1 );	// a dungeon is "no recall"; the staff gates skip that check the same way
	SetObjProperty( item, "SpawnPlan", plan );
	SetObjProperty( item, "SpawnPlanGate", gate.key );

	set_critical( 1 );
	built := SP_LoadBuilt( plan );
	built.gates[gate.key] := item.serial;
	SP_SaveBuilt( plan, built );
	set_critical( 0 );
	return "";
endfunction


// Builds whatever of the plan is missing. Nothing at all when any part has a problem. Returns the list of problems.
function SP_BuildPlan( who, plan )
	var areas := SP_PlanAreas( plan );
	var gates := SP_PlanGates( plan );
	var problems := array{};
	foreach area in areas
		var area_problems := area.problems;
		foreach problem in area_problems
			problems.append( area.title+": "+problem );
		endforeach
	endforeach
	foreach gate in gates
		var gate_problems := gate.problems;
		foreach problem in gate_problems
			problems.append( "gate "+gate.name+": "+problem );
		endforeach
	endforeach
	if( !areas.size() && !gates.size() )
		problems.append( "the plan file has nothing for "+plan );
	endif
	if( problems.size() )
		return problems;
	endif

	foreach area in areas
		var why := SP_BuildArea( who, plan, area );
		if( why != "" )
			problems.append( why );
		endif
	endforeach
	foreach gate in gates
		var why := SP_BuildGate( plan, gate );
		if( why != "" )
			problems.append( why );
		endif
	endforeach

	set_critical( 1 );
	var built := SP_LoadBuilt( plan );
	built.sig := SP_PlanSignature( plan );
	built.built_at := StrFormatTime( "%Y-%m-%d %H:%M" );
	built.built_by := who.name;
	SP_SaveBuilt( plan, built );
	set_critical( 0 );
	return problems;
endfunction


// ------------------------------------------------------------------------------------------------ removing

function SP_RemoveArea( plan, area )
	var name := SP_SpawnerName( area.key );
	var prefix := AreaSpawnerKindPrefix( area.kind, 0 );
	DeleteAreaSpawner( area.realm, name, prefix );

	set_critical( 1 );
	var built := SP_LoadBuilt( plan );
	var kept := array{};
	var spawners := built.spawners;
	foreach spawner in spawners
		if( spawner.name != name || spawner.realm != area.realm || spawner.prefix != prefix )
			kept.append( spawner );
		endif
	endforeach
	built.spawners := kept;
	SP_SaveBuilt( plan, built );
	set_critical( 0 );
	return 1;
endfunction


// Everything the plan built: its spawners (and their monsters) and its gates, also the ones no longer in the file.
function SP_RemovePlan( plan )
	var built := SP_LoadBuilt( plan );
	var removed := struct{ spawners := 0, gates := 0 };

	var spawners := built.spawners;
	foreach spawner in spawners
		if( DeleteAreaSpawner( spawner.realm, spawner.name, spawner.prefix ) )
			removed.spawners := removed.spawners + 1;
		endif
	endforeach
	// a spawner of the plan the datafile does not know (made before a crash, say)
	var areas := SP_PlanAreas( plan );
	foreach area in areas
		if( SP_AreaRecord( area ) )
			DeleteAreaSpawner( area.realm, SP_SpawnerName( area.key ), AreaSpawnerKindPrefix( area.kind, 0 ) );
			removed.spawners := removed.spawners + 1;
		endif
	endforeach

	var gate_keys := built.gates.keys();
	foreach gate_key in gate_keys
		var item := SP_GateItem( built, gate_key );
		if( item )
			if( GetObjProperty( item, "SpawnPlan" ) == plan )
				if( DestroyItem( item ) )
					removed.gates := removed.gates + 1;
				endif
			endif
		endif
	endforeach

	set_critical( 1 );
	SP_SaveBuilt( plan, struct{ spawners := array{}, gates := dictionary{}, sig := "", built_at := "", built_by := "" } );
	set_critical( 0 );
	return removed;
endfunction


// ------------------------------------------------------------------------------------------------ state

// struct{ areas, areas_built, alive, target, gates, gates_built, problems, changed, built_at, built_by }
function SP_PlanState( plan )
	var state := struct{ areas := 0, areas_built := 0, alive := 0, target := 0, gates := 0, gates_built := 0,
		problems := 0, changed := 0, built_at := "", built_by := "" };
	var built := SP_LoadBuilt( plan );
	var areas := SP_PlanAreas( plan );
	foreach area in areas
		state.areas := state.areas + 1;
		state.problems := state.problems + area.problems.size();
		var record := SP_AreaRecord( area );
		if( record )
			state.areas_built := state.areas_built + 1;
			var entries := record.entries;
			foreach entry in entries
				state.alive := state.alive + LiveAreaSpawnerSerials( entry.serials ).size();
				state.target := state.target + CInt( entry.target );
			endforeach
		endif
	endforeach
	var gates := SP_PlanGates( plan );
	foreach gate in gates
		state.gates := state.gates + 1;
		state.problems := state.problems + gate.problems.size();
		if( SP_GateItem( built, gate.key ) )
			state.gates_built := state.gates_built + 1;
		endif
	endforeach
	if( state.areas_built || state.gates_built )
		if( built.sig != "" && built.sig != SP_PlanSignature( plan ) )
			state.changed := 1;
		endif
	endif
	state.built_at := built.built_at;
	state.built_by := built.built_by;
	return state;
endfunction


// A spot inside the box a character can stand on, nearest the middle; 0 when there is none.
function SP_FindStandingSpot( realm, minx, maxx, miny, maxy )
	var cx := CInt( ( minx + maxx ) / 2 );
	var cy := CInt( ( miny + maxy ) / 2 );
	var r;
	for( r := 0; r <= 12; r := r + 1 )
		var spots := GetStandingCoordinates( cx, cy, r, -128, 127, realm );
		if( spots && spots.size() )
			foreach spot in spots
				if( spot.x >= minx && spot.x <= maxx && spot.y >= miny && spot.y <= maxy )
					return spot;
				endif
			endforeach
		endif
	endfor
	return 0;
endfunction
