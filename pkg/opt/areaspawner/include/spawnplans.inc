/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	Spawn plans, 2026-12-18: whole places of area spawners and gates, built from config/spawnplans.cfg by .spawnplans.
//
//	A plan's spawners are ordinary area spawners named "plan_<block name>" (the .areaspawner gump shows and edits them),
//	with two extra record fields, plan and plan_area. Its gates are blue moongates (0x7010, the staff gate in the Zento
//	plaza) with the CProps scripts/items/moongate.src reads, plus SpawnPlan / SpawnPlanGate. What a plan built is kept
//	in the datafile :areaspawner:spawnplans (one element per plan: spawners, gates, built_at, built_by), so All off
//	takes away exactly that, even after the plan file changed.
//
//	2026-12-27: every area and gate is switched by itself. On = its spawner exists, off = it does not. Nothing else has to
//	remember it: a restart changes nothing, and Rebuild only makes the ones again that are on.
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

var sp_area_boxes := 0;		// SP_AreaBox fills it the first time it is asked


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
	sp_area_boxes := 0;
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


// 2026-12-27: the box of an areas.cfg area, 0 for none. LookupAreaCfgBox reads the whole list of the realm for every area, which made the
// window of a big plan take two seconds; here every realm is read once.
function SP_AreaBox( realm, area_id )
	if( !sp_area_boxes )
		sp_area_boxes := dictionary;
	endif
	if( !sp_area_boxes.Exists( realm ) )
		var boxes := dictionary;
		var lines := GetRealmAreaLines( realm );
		if( lines != error )
			foreach line in lines
				var info := ParseAreaLine( line );
				if( info != error )
					var id := Lower( info.area_id );
					if( !boxes.Exists( id ) )
						boxes[id] := struct{ minx := info.min_x, maxx := info.max_x, miny := info.min_y, maxy := info.max_y, label := info.name };
					endif
				endif
			endforeach
		endif
		sp_area_boxes[realm] := boxes;
	endif
	var wanted := Lower( area_id );
	if( !sp_area_boxes[realm].Exists( wanted ) )
		return 0;
	endif
	return sp_area_boxes[realm][wanted];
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
		var found := SP_AreaBox( area.realm, area_id );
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
	// a dictionary keeps its keys sorted
	var blocks := dictionary;
	foreach elem in cfg
		if( SP_Str( elem, "Plan" ) == plan )
			if( SP_Str( elem, "At" ) == "" )
				blocks[CStr( 100000 + CInt( SP_Str( elem, "Order" ) ) )+" "+_elem_iter] := elem;
			endif
		endif
	endforeach
	var names := blocks.keys();
	foreach name in names
		found.append( SP_ReadArea( blocks[name], SubStr( name, 8, Len( name ) - 7 ) ) );
	endforeach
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


// ------------------------------------------------------------------------------------------------ what was built

function SP_OpenDF( create )
	return DFOpenDataFile( SPAWNPLANS_DF, create );
endfunction


// struct{ spawners := array of struct{realm, name, prefix}, gates := dictionary gate key -> serial, built_at, built_by }
function SP_LoadBuilt( plan )
	var built := struct{ spawners := array{}, gates := dictionary{}, built_at := "", built_by := "" };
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


function SP_Stamp( byref built, who )
	built.built_at := StrFormatTime( "%Y-%m-%d %H:%M" );
	built.built_by := who.name;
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
	var there := LoadAreaSpawner( area.realm, name, prefix );
	if( there )
		if( !there.enabled )	// 2026-12-27: stopped by itself or in .areaspawner; it keeps what staff changed on it
			set_critical( 1 );
			there := LoadAreaSpawner( area.realm, name, prefix );
			there.enabled := 1;
			there.disabled_reason := "";
			SaveAreaSpawner( area.realm, name, there, who, prefix );
			set_critical( 0 );
			Start_Script( ":areaspawner:areaspawnerfullrespawn", array{ area.realm, name, prefix } );
		endif
		return "";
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
	SP_Stamp( built, who );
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


// Switches everything of the plan on that is off. Nothing at all when any part has a problem. Returns the list of problems.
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
	SP_Stamp( built, who );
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


// 2026-12-27: one gate, whether it still stands there or not.
function SP_RemoveGate( plan, gate_key )
	var built := SP_LoadBuilt( plan );
	var item := SP_GateItem( built, gate_key );
	if( item )
		if( GetObjProperty( item, "SpawnPlan" ) == plan )
			if( !DestroyItem( item ) )
				return 0;
			endif
		endif
	endif
	set_critical( 1 );
	built := SP_LoadBuilt( plan );
	built.gates.Erase( gate_key );
	SP_SaveBuilt( plan, built );
	set_critical( 0 );
	return 1;
endfunction


// 2026-12-27: makes everything that is on again, as the file says now. What is off stays off, also a spawner that staff switched
// off in .areaspawner. Returns struct{ done, problems }.
function SP_RebuildPlan( who, plan )
	var result := struct{ done := 0, problems := array{} };
	var areas := SP_PlanAreas( plan );
	var gates := SP_PlanGates( plan );
	var built := SP_LoadBuilt( plan );
	var made := dictionary;		// the names of the spawners it built, also one that is an area in the file now and was one spot before
	var spawners := built.spawners;
	foreach spawner in spawners
		// 2026-12-27: only one that still stands and is on; the list also holds what staff deleted by hand in .areaspawner
		var standing := LoadAreaSpawner( spawner.realm, spawner.name, spawner.prefix );
		if( standing )
			if( standing.enabled || standing.disabled_reason )
				made[spawner.name] := 1;
			endif
		endif
	endforeach

	foreach area in areas
		var record := SP_AreaRecord( area );
		if( record )
			if( !record.enabled && !record.disabled_reason )
				continue;
			endif
		elseif( !made.Exists( SP_SpawnerName( area.key ) ) )
			continue;
		endif
		if( area.problems.size() )
			result.problems.append( area.title+": "+area.problems[1] );
			continue;	// better the old one than none
		endif
		SP_RemoveArea( plan, area );
		var why := SP_BuildArea( who, plan, area );
		if( why == "" )
			result.done := result.done + 1;
		else
			result.problems.append( why );
		endif
	endforeach

	SP_RemoveLeftovers( plan, areas );

	foreach gate in gates
		if( !SP_GateItem( built, gate.key ) )
			continue;
		endif
		if( gate.problems.size() )
			result.problems.append( "gate "+gate.name+": "+gate.problems[1] );
			continue;
		endif
		SP_RemoveGate( plan, gate.key );
		var why := SP_BuildGate( plan, gate );
		if( why == "" )
			result.done := result.done + 1;
		else
			result.problems.append( why );
		endif
	endforeach
	return result;
endfunction


// Spawners the plan built whose block is gone from the file, or has become another kind or another map since.
function SP_Leftovers( byref built, byref areas )
	var known := dictionary;
	foreach area in areas
		known[area.realm+" "+SP_SpawnerName( area.key )+" "+AreaSpawnerKindPrefix( area.kind, 0 )] := 1;
	endforeach
	var found := array{};
	var spawners := built.spawners;
	foreach spawner in spawners
		if( !known.Exists( spawner.realm+" "+spawner.name+" "+spawner.prefix ) )
			found.append( spawner );
		endif
	endforeach
	return found;
endfunction


function SP_RemoveLeftovers( plan, byref areas )
	set_critical( 1 );
	var built := SP_LoadBuilt( plan );
	var old := SP_Leftovers( built, areas );
	foreach spawner in old
		DeleteAreaSpawner( spawner.realm, spawner.name, spawner.prefix );
	endforeach
	if( old.size() )
		var kept := array{};
		var spawners := built.spawners;
		foreach spawner in spawners
			if( LoadAreaSpawner( spawner.realm, spawner.name, spawner.prefix ) )
				kept.append( spawner );
			endif
		endforeach
		built.spawners := kept;
		SP_SaveBuilt( plan, built );
	endif
	set_critical( 0 );
	return old.size();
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
	SP_SaveBuilt( plan, struct{ spawners := array{}, gates := dictionary{}, built_at := "", built_by := "" } );
	set_critical( 0 );
	return removed;
endfunction


// ------------------------------------------------------------------------------------------------ state

// 2026-12-27: is the spawner something else than what the file says now? Either the file was edited since, or staff changed the spawner.
function SP_AreaDiffers( byref area, byref record )
	if( record.minx != area.minx || record.maxx != area.maxx || record.miny != area.miny || record.maxy != area.maxy )
		return 1;
	endif

	var skips := record.skip;
	if( TypeOf( skips ) != "Array" )
		skips := array{};
	endif
	var wanted_skips := area.skips;
	if( skips.size() != wanted_skips.size() )
		return 1;
	endif
	var i;
	var j;
	for( i := 1; i <= skips.size(); i := i + 1 )
		for( j := 1; j <= 4; j := j + 1 )
			if( CInt( skips[i][j] ) != CInt( wanted_skips[i][j] ) )
				return 1;
			endif
		endfor
	endfor

	var entries := record.entries;
	var lines := area.lines;
	if( entries.size() != lines.size() )
		return 1;
	endif
	for( i := 1; i <= lines.size(); i := i + 1 )
		var entry := entries[i];
		var line := lines[i];
		if( entry.source != line.source || CStr( entry.ref ) != CStr( line.ref ) )
			return 1;
		elseif( entry.min != ClampEntryCount( line.min ) || entry.max != ClampEntryCount( line.max ) )
			return 1;
		elseif( entry.frequency != line.minutes * 60 || ClampEntryBatch( entry.per_spawn ) != ClampEntryBatch( line.per ) )
			return 1;
		endif
	endfor
	return 0;
endfunction


function SP_GateDiffers( byref gate, item )
	if( !gate.spot || !gate.dest )
		return 1;
	elseif( item.x != gate.spot.x || item.y != gate.spot.y || item.z != gate.spot.z || item.realm != gate.spot.realm )
		return 1;
	elseif( GetObjProperty( item, "GateDestX" ) != gate.dest.x || GetObjProperty( item, "GateDestY" ) != gate.dest.y )
		return 1;
	elseif( GetObjProperty( item, "GateDestZ" ) != gate.dest.z || GetObjProperty( item, "GateDestRealm" ) != gate.dest.realm )
		return 1;
	endif
	return 0;
endfunction


// 2026-12-27: the plan as the windows show it, everything read once.
//   rows    one struct per area, then one per gate: kind (area or gate), key, title, part (the area or gate), record (the spawner, 0 for none),
//           on, up, wanted, differs (from the file)
//   and the sums: areas, areas_on, gates, gates_on, up, wanted, differs, problems, leftovers, built_at, built_by
function SP_PlanView( plan )
	var view := struct{ rows := array{}, areas := 0, areas_on := 0, gates := 0, gates_on := 0, up := 0, wanted := 0, differs := 0,
		problems := 0, leftovers := 0, built_at := "", built_by := "" };
	var built := SP_LoadBuilt( plan );
	view.built_at := built.built_at;
	view.built_by := built.built_by;

	var areas := SP_PlanAreas( plan );
	foreach area in areas
		var row := struct{ kind := "area", key := area.key, title := area.title, part := area, record := 0, on := 0, up := 0, wanted := 0, differs := 0 };
		var record := SP_AreaRecord( area );
		if( record )
			row.record := record;
			row.on := record.enabled;
			row.differs := SP_AreaDiffers( area, record );
			var entries := record.entries;
			foreach entry in entries
				row.up := row.up + LiveAreaSpawnerSerials( entry.serials ).size();
				row.wanted := row.wanted + CInt( entry.target );
			endforeach
		endif
		view.areas := view.areas + 1;
		view.areas_on := view.areas_on + ( row.on ? 1 : 0 );
		view.up := view.up + row.up;
		view.wanted := view.wanted + ( row.on ? row.wanted : 0 );
		view.differs := view.differs + row.differs;
		view.problems := view.problems + area.problems.size();
		view.rows.append( row );
	endforeach

	var gates := SP_PlanGates( plan );
	foreach gate in gates
		var row := struct{ kind := "gate", key := gate.key, title := "Gate: "+gate.name, part := gate, record := 0, on := 0, up := 0, wanted := 0, differs := 0 };
		var item := SP_GateItem( built, gate.key );
		if( item )
			row.on := 1;
			row.differs := SP_GateDiffers( gate, item );
		endif
		view.gates := view.gates + 1;
		view.gates_on := view.gates_on + row.on;
		view.differs := view.differs + row.differs;
		view.problems := view.problems + gate.problems.size();
		view.rows.append( row );
	endforeach
	view.leftovers := SP_Leftovers( built, areas ).size();
	return view;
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
