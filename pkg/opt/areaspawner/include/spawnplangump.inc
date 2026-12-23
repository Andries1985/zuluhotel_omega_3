/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	.spawnplans windows, 2026-12-18: the plan list and one plan's areas and gates (see spawnplans.inc).
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

use os;
use uo;
use cfgfile;
use basic;

include "include/constants/gumpids";
include "include/client";
include ":mdgumps:yesNo";
include ":areaspawner:spawnplans";

const SPG_WIDTH			:= 660;
const SPG_GFX_ROW_0		:= 0x647;	// the area spawner gumps' row button
const SPG_GFX_ROW_1		:= 0x648;
const SPG_GFX_PAGE_NEXT		:= 0x15E1;
const SPG_GFX_PAGE_PREV		:= 0x15E3;
const SPG_TOP			:= 30;		// gump art 350 eats into the top border (AS_GUMP_Y_SHIFT)
const SPG_AREAS_PER_WINDOW	:= 25;		// 2026-12-23: a client window holds 64 KB; 85 areas at once did not open at all
const SPG_PAGE_BOTTOM		:= 600;		// content below this starts a new page

// plan list buttons
const SPG_BTN_RELOAD		:= 9010;
const SPG_BTN_OPEN		:= 100;		// + row
const SPG_BTN_BUILD		:= 200;
const SPG_BTN_REMOVE		:= 300;
const SPG_BTN_REBUILD		:= 400;
// plan window buttons
const SPG_BTN_ALL_BUILD		:= 1;
const SPG_BTN_ALL_REMOVE	:= 2;
const SPG_BTN_ALL_REBUILD	:= 3;
const SPG_BTN_BACK		:= 4;
const SPG_BTN_PART_PREV		:= 5;
const SPG_BTN_PART_NEXT		:= 6;
const SPG_BTN_AREA_BUILD	:= 1000;	// + area index
const SPG_BTN_AREA_REMOVE	:= 2000;
const SPG_BTN_AREA_GO		:= 3000;
const SPG_BTN_GATE_GO		:= 4000;	// + gate index


// A small window builder: rows go on client-side pages, so a long plan never runs off the screen.
function SPG_New( title, height )
	var g := struct{ layout := array{ "page 0", GUMPID_SETTING_NO_DISPOSE, "resizepic 0 0 "+CStr( GUMPID_BKGND_AREASPAWNER )+" "+CStr( SPG_WIDTH )+" "+CStr( height ) },
		data := array{}, page := 0, y := 0, height := height };
	SPG_Text( g, 30, SPG_TOP + 15, COLOR_YELLOW, title );
	return g;
endfunction


function SPG_Text( byref g, x, y, hue, text )
	g.layout.append( "text "+CStr( x )+" "+CStr( y )+" "+CStr( CInt( hue ) )+" "+CStr( g.data.size() ) );
	g.data.append( CStr( text ) );
endfunction


// A row button with a word after it.
function SPG_Button( byref g, x, y, id, label )
	g.layout.append( "button "+CStr( x )+" "+CStr( y - 2 )+" "+CStr( SPG_GFX_ROW_0 )+" "+CStr( SPG_GFX_ROW_1 )+" 1 0 "+CStr( id ) );
	if( label != "" )
		SPG_Text( g, x + 25, y, COLOR_BLUE_LIGHT, label );
	endif
endfunction


// Starts the content pages at y; SPG_Room makes sure the next rows fit, or turns the page.
function SPG_StartPages( byref g, y )
	g.page := 1;
	g.y := y;
	g.layout.append( "page 1" );
endfunction


function SPG_Room( byref g, rows_height, first_y )
	if( g.y + rows_height <= SPG_PAGE_BOTTOM )
		return;
	endif
	g.layout.append( "button "+CStr( SPG_WIDTH - 60 )+" "+CStr( SPG_PAGE_BOTTOM + 10 )+" "+CStr( SPG_GFX_PAGE_NEXT )+" "+CStr( SPG_GFX_PAGE_NEXT + 1 )+" 0 "+CStr( g.page + 1 ) );
	g.page := g.page + 1;
	g.layout.append( "page "+CStr( g.page ) );
	g.layout.append( "button "+CStr( SPG_WIDTH - 90 )+" "+CStr( SPG_PAGE_BOTTOM + 10 )+" "+CStr( SPG_GFX_PAGE_PREV )+" "+CStr( SPG_GFX_PAGE_PREV + 1 )+" 0 "+CStr( g.page - 1 ) );
	g.y := first_y;
endfunction


function SPG_StateText( state )
	if( !state.areas_built && !state.gates_built )
		return "Not built";
	endif
	return "Built "+CStr( state.areas_built )+"/"+CStr( state.areas )+" areas, "+CStr( state.alive )+"/"+CStr( state.target )
		+" monsters up, "+CStr( state.gates_built )+"/"+CStr( state.gates )+" gates";
endfunction


function SPG_Report( who, problems, done_text )
	if( !problems.size() )
		SendSysMessage( who, done_text, 3, COLOR_GREEN );
		return;
	endif
	foreach problem in problems
		SendSysMessage( who, problem, 3, COLOR_RED );
	endforeach
endfunction


function SPG_Rebuild( who, plan )
	var removed := SP_RemovePlan( plan );
	SendSysMessage( who, "Removed "+CStr( removed.spawners )+" spawners and "+CStr( removed.gates )+" gates.", 3, COLOR_YELLOW );
	SPG_Report( who, SP_BuildPlan( who, plan ), SP_PlanTitle( plan )+" built again: the spawners are filling now." );
endfunction


// ------------------------------------------------------------------------------------------------ plan list

function SP_ShowPlanList( who )
	while( 1 )
		var keys := SP_PlanKeys();
		var g := SPG_New( "Spawn Plans (pkg/opt/areaspawner/config/spawnplans.cfg)", SPG_PAGE_BOTTOM + 50 );
		SPG_Button( g, 30, SPG_TOP + 45, SPG_BTN_RELOAD, "Reload the file (after editing it outside the game)" );
		if( !keys.size() )
			SPG_Text( g, 30, SPG_TOP + 85, COLOR_RED, "The plan file has no SpawnPlan blocks, or could not be read." );
		endif

		SPG_StartPages( g, SPG_TOP + 85 );
		var row := 0;
		foreach plan in keys
			row := row + 1;
			SPG_Room( g, 70, SPG_TOP + 85 );
			var state := SP_PlanState( plan );
			SPG_Button( g, 30, g.y, SPG_BTN_OPEN + row, "" );
			SPG_Text( g, 55, g.y, COLOR_YELLOW, SP_PlanTitle( plan )+"  ("+plan+")" );
			var status_hue := COLOR_BLUE_LIGHT;
			var status := SPG_StateText( state );
			if( state.changed )
				status := status+"  -  the file changed since it was built: Rebuild";
				status_hue := COLOR_ORANGE;
			endif
			if( state.problems )
				status := status+"  -  "+CStr( state.problems )+" problem(s), open it";
				status_hue := COLOR_RED;
			endif
			SPG_Text( g, 55, g.y + 20, status_hue, status );
			SPG_Button( g, 55, g.y + 42, SPG_BTN_BUILD + row, "Build" );
			SPG_Button( g, 175, g.y + 42, SPG_BTN_REMOVE + row, "Remove" );
			SPG_Button( g, 295, g.y + 42, SPG_BTN_REBUILD + row, "Rebuild" );
			if( state.built_at != "" )
				SPG_Text( g, 415, g.y + 42, COLOR_BLUE_LIGHT, state.built_at+" by "+state.built_by );
			endif
			g.y := g.y + 75;
		endforeach

		var keyret := SendDialogGump( who, g.layout, g.data );
		if( !keyret || !keyret[0] )
			return;
		endif
		var pressed := keyret[0];
		if( pressed == SPG_BTN_RELOAD )
			SP_ReloadCfg();
			SendSysMessage( who, "Plan file read again.", 3, COLOR_GREEN );
			continue;
		endif

		var idx := pressed % 100;
		if( idx < 1 || idx > keys.size() )
			continue;
		endif
		var plan := keys[idx];
		var title := SP_PlanTitle( plan );
		case( pressed - idx )
			SPG_BTN_OPEN:
				if( SP_ShowPlan( who, plan ) == "close" )
					return;
				endif
			SPG_BTN_BUILD:
				SPG_Report( who, SP_BuildPlan( who, plan ), title+" built: the spawners are filling now." );
			SPG_BTN_REMOVE:
				if( YesNo( who, "Remove "+title+"? Its spawners, their monsters and its gates go." ) )
					var removed := SP_RemovePlan( plan );
					SendSysMessage( who, "Removed "+CStr( removed.spawners )+" spawners and "+CStr( removed.gates )+" gates.", 3, COLOR_YELLOW );
				endif
			SPG_BTN_REBUILD:
				if( YesNo( who, "Rebuild "+title+"? Every monster of it goes and comes back fresh." ) )
					SPG_Rebuild( who, plan );
				endif
		endcase
	endwhile
endfunction


// ------------------------------------------------------------------------------------------------ one plan

function SPG_GroupLabel( ref )
	var cfg := ReadConfigFile( AREASPAWNER_CFG );
	var elem := cfg[CInt( ref )];
	if( !elem )
		return "?";
	endif
	var label := GetConfigString( elem, "label" );
	if( label == error )
		return "";
	endif
	return label;
endfunction


function SPG_LineText( line )
	var what := "";
	if( line.source == "group" )
		what := "group "+CStr( line.ref )+" "+SPG_GroupLabel( line.ref );
	else
		what := line.ref;
	endif
	var count := CStr( line.min );
	if( line.max != line.min )
		count := count+"-"+CStr( line.max );
	endif
	return what+": "+count+", one per "+CStr( line.minutes )+" min"+( line.per > 1 ? ", "+CStr( line.per )+" at once" : "" );
endfunction


function SPG_SpotText( spot )
	return spot.realm+" "+CStr( spot.x )+" "+CStr( spot.y )+" "+CStr( spot.z );
endfunction


// Returns "close" when the window was closed, "" for Back.
function SP_ShowPlan( who, plan )
	var first_area := 1;
	while( 1 )
		var title := SP_PlanTitle( plan );
		var areas := SP_PlanAreas( plan );
		if( first_area > areas.size() )
			first_area := 1;	// the file was read again and is shorter now
		endif
		var last_area := first_area + SPG_AREAS_PER_WINDOW - 1;
		if( last_area > areas.size() )
			last_area := areas.size();
		endif
		var gates := SP_PlanGates( plan );
		var built := SP_LoadBuilt( plan );
		var state := SP_PlanState( plan );

		var g := SPG_New( title+"  ("+plan+")", SPG_PAGE_BOTTOM + 50 );
		SPG_Text( g, 30, SPG_TOP + 38, state.changed ? COLOR_ORANGE : COLOR_BLUE_LIGHT,
			SPG_StateText( state )+( state.changed ? "  -  the file changed since it was built" : "" ) );
		SPG_Button( g, 30, SPG_TOP + 65, SPG_BTN_ALL_BUILD, "Build all" );
		SPG_Button( g, 150, SPG_TOP + 65, SPG_BTN_ALL_REMOVE, "Remove all" );
		SPG_Button( g, 270, SPG_TOP + 65, SPG_BTN_ALL_REBUILD, "Rebuild all" );
		SPG_Button( g, 390, SPG_TOP + 65, SPG_BTN_RELOAD, "Reload the file" );
		SPG_Button( g, 550, SPG_TOP + 65, SPG_BTN_BACK, "Back" );
		if( areas.size() > SPG_AREAS_PER_WINDOW )
			if( first_area > 1 )
				SPG_Button( g, 30, SPG_PAGE_BOTTOM + 12, SPG_BTN_PART_PREV, "Areas before" );
			endif
			SPG_Text( g, 170, SPG_PAGE_BOTTOM + 12, COLOR_BLUE_LIGHT, "Areas "+CStr( first_area )+" to "+CStr( last_area )+" of "+CStr( areas.size() ) );
			if( last_area < areas.size() )
				SPG_Button( g, 340, SPG_PAGE_BOTTOM + 12, SPG_BTN_PART_NEXT, "More areas" );
			endif
		endif

		var first_y := SPG_TOP + 100;
		SPG_StartPages( g, first_y );
		var i := 0;
		foreach area in areas
			i := i + 1;
			if( i < first_area || i > last_area )
				continue;
			endif
			var lines := area.lines;
			var problems := area.problems;
			SPG_Room( g, 46 + 18 * ( lines.size() + problems.size() ), first_y );
			var record := SP_AreaRecord( area );
			var status := "not built";
			var status_hue := COLOR_BLUE_LIGHT;
			if( record )
				var alive := 0;
				var wanted := 0;
				var entries := record.entries;
				foreach entry in entries
					alive := alive + LiveAreaSpawnerSerials( entry.serials ).size();
					wanted := wanted + CInt( entry.target );
				endforeach
				status := "built, "+CStr( alive )+"/"+CStr( wanted )+" up"+( record.enabled ? "" : ", OFF: "+CStr( record.disabled_reason ) );
				status_hue := record.enabled ? COLOR_GREEN : COLOR_RED;
			endif
			SPG_Text( g, 30, g.y, COLOR_YELLOW, area.title );
			SPG_Text( g, 330, g.y, status_hue, status );
			var where := area.realm+" x "+CStr( area.minx )+"-"+CStr( area.maxx )+", y "+CStr( area.miny )+"-"+CStr( area.maxy );
			if( area.skips.size() )
				where := where+", skips "+CStr( area.skips.size() )+" box"+( area.skips.size() > 1 ? "es" : "" );
			endif
			if( area.kind == "individual" )
				where := area.realm+" "+CStr( area.minx )+" "+CStr( area.miny )+" (one spot)";
			endif
			SPG_Text( g, 45, g.y + 20, COLOR_BLUE_LIGHT, where );
			SPG_Button( g, 330, g.y + 20, SPG_BTN_AREA_BUILD + i, "Build" );
			SPG_Button( g, 430, g.y + 20, SPG_BTN_AREA_REMOVE + i, "Remove" );
			SPG_Button( g, 540, g.y + 20, SPG_BTN_AREA_GO + i, "Go" );
			g.y := g.y + 42;
			foreach line in lines
				SPG_Text( g, 45, g.y, COLOR_BLUE_LIGHT, SPG_LineText( line ) );
				g.y := g.y + 18;
			endforeach
			foreach problem in problems
				SPG_Text( g, 45, g.y, COLOR_RED, problem );
				g.y := g.y + 18;
			endforeach
			g.y := g.y + 8;
		endforeach

		i := 0;
		foreach gate in gates
			i := i + 1;
			var gate_problems := gate.problems;
			SPG_Room( g, 24 + 18 * gate_problems.size(), first_y );
			var placed := SP_GateItem( built, gate.key );
			SPG_Button( g, 30, g.y, SPG_BTN_GATE_GO + i, "" );
			var gate_text := "Gate "+gate.name;
			if( !gate_problems.size() )
				gate_text := gate_text+": "+SPG_SpotText( gate.spot )+"  to  "+SPG_SpotText( gate.dest );
			endif
			SPG_Text( g, 55, g.y, placed ? COLOR_GREEN : COLOR_BLUE_LIGHT, gate_text+( placed ? "" : "  (not placed)" ) );
			g.y := g.y + 22;
			foreach problem in gate_problems
				SPG_Text( g, 70, g.y, COLOR_RED, problem );
				g.y := g.y + 18;
			endforeach
		endforeach

		var keyret := SendDialogGump( who, g.layout, g.data );
		if( !keyret || !keyret[0] )
			return "close";
		endif
		var pressed := keyret[0];
		case( pressed )
			SPG_BTN_BACK:
				return "";
			SPG_BTN_PART_PREV:
				first_area := first_area - SPG_AREAS_PER_WINDOW;
				if( first_area < 1 )
					first_area := 1;
				endif
			SPG_BTN_PART_NEXT:
				first_area := last_area + 1;
			SPG_BTN_RELOAD:
				SP_ReloadCfg();
				SendSysMessage( who, "Plan file read again.", 3, COLOR_GREEN );
			SPG_BTN_ALL_BUILD:
				SPG_Report( who, SP_BuildPlan( who, plan ), title+" built: the spawners are filling now." );
			SPG_BTN_ALL_REMOVE:
				if( YesNo( who, "Remove "+title+"? Its spawners, their monsters and its gates go." ) )
					var removed := SP_RemovePlan( plan );
					SendSysMessage( who, "Removed "+CStr( removed.spawners )+" spawners and "+CStr( removed.gates )+" gates.", 3, COLOR_YELLOW );
				endif
			SPG_BTN_ALL_REBUILD:
				if( YesNo( who, "Rebuild "+title+"? Every monster of it goes and comes back fresh." ) )
					SPG_Rebuild( who, plan );
				endif
			default:
				SPG_AreaOrGateButton( who, plan, areas, gates, pressed );
		endcase
	endwhile
endfunction


function SPG_AreaOrGateButton( who, plan, areas, gates, pressed )
	var base := pressed - ( pressed % 1000 );
	var idx := pressed % 1000;
	if( base == SPG_BTN_GATE_GO )
		if( idx >= 1 && idx <= gates.size() )
			var gate := gates[idx];
			if( !gate.spot )
				return;
			endif
			// next to the gate, not on it: stepping onto it would send you on
			MoveObjectToLocation( who, gate.spot.x + 1, gate.spot.y, gate.spot.z, gate.spot.realm, MOVEOBJECT_FORCELOCATION );
		endif
		return;
	endif
	if( idx < 1 || idx > areas.size() )
		return;
	endif
	var area := areas[idx];
	case( base )
		SPG_BTN_AREA_BUILD:
			var why := SP_BuildArea( who, plan, area );
			if( why == "" )
				SendSysMessage( who, area.title+": built (or already there), filling now.", 3, COLOR_GREEN );
			else
				SendSysMessage( who, why, 3, COLOR_RED );
			endif
		SPG_BTN_AREA_REMOVE:
			if( YesNo( who, "Remove "+area.title+" and its monsters?" ) )
				SP_RemoveArea( plan, area );
				SendSysMessage( who, area.title+": removed.", 3, COLOR_YELLOW );
			endif
		SPG_BTN_AREA_GO:
			var spot := SP_FindStandingSpot( area.realm, area.minx, area.maxx, area.miny, area.maxy );
			if( !spot )
				SendSysMessage( who, "No spot to stand on near the middle of that box.", 3, COLOR_RED );
			else
				MoveObjectToLocation( who, spot.x, spot.y, spot.z, area.realm, MOVEOBJECT_FORCELOCATION );
			endif
	endcase
endfunction
