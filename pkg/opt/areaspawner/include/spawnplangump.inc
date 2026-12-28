/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
//	The .spawnplans windows, 2026-12-18, made over 2026-12-27: every area of a plan has its own on/off tick.
//
//	SP_ShowPlanList	the plans
//	SP_ShowPlan	one plan: a row per area and gate
//	SP_ShowArea	one area: what the file puts there
//
//	Included by areaspawnerwindow, which has the drawing (ASW_New, ASW_Plate, ASW_Tick, ...). What the buttons do is in spawnplans.inc.
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

use os;
use uo;
use cfgfile;
use basic;

include ":areaspawner:spawnplans";

const SPG_PLAN_ROWS		:= 10;		// plans per page
const SPG_ROWS			:= 14;		// areas per page
const SPG_LINES			:= 24;		// monster lines per page

const SPG_BTN_RELOAD		:= 71;
const SPG_BTN_ALL_ON		:= 72;
const SPG_BTN_ALL_OFF		:= 73;
const SPG_BTN_REBUILD		:= 74;
const SPG_BTN_SWITCH		:= 75;
const SPG_BTN_SPAWNER		:= 76;
const SPG_BTN_GO		:= 77;
const SPG_BTN_ROW_ON		:= 100;		// + row: the tick, or All on in the list of plans
const SPG_BTN_ROW_OPEN		:= 200;
const SPG_BTN_ROW_GO		:= 300;		// Go, or All off in the list of plans


function SPG_Report( who, problems, done_text )
	if( !problems.size() )
		SendSysMessage( who, done_text, 3, COLOR_GREEN );
		return;
	endif
	foreach problem in problems
		SendSysMessage( who, problem, 3, COLOR_RED );
	endforeach
endfunction


function SPG_Count( count, word )
	return CStr( count )+" "+word+( count == 1 ? "" : "s" );
endfunction


function SPG_Reload( who )
	SP_ReloadCfg();
	SendSysMessage( who, "Plan file read again.", 3, COLOR_GREEN );
endfunction


// What there is to say about a plan besides its numbers, "" for nothing.
function SPG_Remarks( byref view )
	if( view.problems )
		return struct{ text := SPG_Count( view.problems, "problem" )+" in the file", color := ASW_RED };
	elseif( view.differs )
		return struct{ text := CStr( view.differs )+" not as in the file", color := ASW_YELLOW };
	elseif( view.leftovers )
		return struct{ text := CStr( view.leftovers )+" no longer in the file", color := ASW_YELLOW };
	endif
	return struct{ text := "", color := ASW_DIM };
endfunction


// ------------------------------------------------------------------------------------------------ all on, all off, rebuild

function SPG_AllOn( who, plan, byref view )
	var off := view.areas - view.areas_on + view.gates - view.gates_on;
	var title := SP_PlanTitle( plan );
	if( !off )
		SendSysMessage( who, title+" is all on already.", 3, COLOR_YELLOW );
		return 0;
	endif
	if( !ASW_Confirm( who, "Turn on everything in "+title+" that is off now ("+CStr( off )+")?", "Yes, all on" ) )
		return 0;
	endif
	SPG_Report( who, SP_BuildPlan( who, plan ), title+": all on, filling up now." );
	return 1;
endfunction


function SPG_AllOff( who, plan )
	var title := SP_PlanTitle( plan );
	if( !ASW_Confirm( who, "Turn off everything in "+title+"? Its monsters and gates go at once.", "Yes, all off" ) )
		return 0;
	endif
	var removed := SP_RemovePlan( plan );
	SendSysMessage( who, title+": "+SPG_Count( removed.spawners, "area" )+" and "+SPG_Count( removed.gates, "gate" )+" turned off.", 3, COLOR_YELLOW );
	return 1;
endfunction


function SPG_Rebuild( who, plan )
	var title := SP_PlanTitle( plan );
	if( !ASW_Confirm( who, "Make everything in "+title+" that is on again from the file? Its monsters go and come back. What is off stays off.", "Yes, rebuild" ) )
		return 0;
	endif
	var result := SP_RebuildPlan( who, plan );
	SPG_Report( who, result.problems, title+": "+CStr( result.done )+" made again, filling up now." );
	return 1;
endfunction


// ------------------------------------------------------------------------------------------------ one area or gate

// On when it was off in the window, off when it was on.
function SPG_Switch( who, plan, byref row )
	var part := row.part;
	var why := "";
	if( row.on )
		if( row.kind == "gate" )
			SP_RemoveGate( plan, row.key );
		else
			if( row.differs )
				if( !ASW_Confirm( who, row.title+" is not as in the file. Turned off and on again it is as in the file. Turn it off?", "Yes, turn off" ) )
					return 0;
				endif
			endif
			SP_RemoveArea( plan, part );
		endif
		SendSysMessage( who, row.title+" is off.", 3, COLOR_YELLOW );
		return 1;
	endif

	if( row.kind == "gate" )
		why := SP_BuildGate( plan, part );
	else
		why := SP_BuildArea( who, plan, part );
	endif
	if( why != "" )
		SendSysMessage( who, why, 3, COLOR_RED );
		return 0;
	endif
	SendSysMessage( who, row.title+" is on"+( row.kind == "gate" ? "." : ", filling up now." ), 3, COLOR_GREEN );
	return 1;
endfunction


function SPG_Go( who, byref row )
	var part := row.part;
	if( row.kind == "gate" )
		if( part.spot )
			// next to the gate, not on it: stepping onto it would send you on
			MoveObjectToLocation( who, part.spot.x + 1, part.spot.y, part.spot.z, part.spot.realm, MOVEOBJECT_FORCELOCATION );
		endif
		return 1;
	endif
	var spot := SP_FindStandingSpot( part.realm, part.minx, part.maxx, part.miny, part.maxy );
	if( !spot )
		SendSysMessage( who, "No spot to stand on near the middle of it.", 3, COLOR_RED );
		return 0;
	endif
	MoveObjectToLocation( who, spot.x, spot.y, spot.z, part.realm, MOVEOBJECT_FORCELOCATION );
	return 1;
endfunction


function SPG_RowState( byref row )
	var problems := row.part.problems;
	if( problems.size() )
		return struct{ text := "Problem in the file", color := ASW_RED };	// its own window says which
	elseif( row.differs )
		return struct{ text := "Not as in the file", color := ASW_YELLOW };
	elseif( row.kind == "gate" )
		return struct{ text := row.on ? "Stands there" : "Off", color := row.on ? ASW_GREEN : ASW_DIM };
	elseif( !row.record )
		return struct{ text := "Off", color := ASW_DIM };
	endif
	return ASW_State( row.record );
endfunction


// ------------------------------------------------------------------------------------------------ the plans

function SP_ShowPlanList( who )
	set_script_option( SCRIPTOPT_NO_RUNAWAY, 1 );
	var page := 1;
	while( who )
		var keys := SP_PlanKeys();
		var pages := ASW_PageCount( keys.size(), SPG_PLAN_ROWS );
		if( page > pages )
			page := pages;
		endif

		var g := ASW_New( 482, "Spawn plans", "Open a plan to turn its areas on and off one by one." );
		ASW_Panel( g, 16, 70, 768, 340 );
		ASW_Label( g, 62, 78, 200, "Plan", ASW_DIM );
		ASW_Label( g, 344, 78, 80, "Areas on", ASW_DIM );
		ASW_Label( g, 432, 78, 100, "Up now", ASW_DIM );
		if( !keys.size() )
			ASW_Label( g, 62, 110, 660, "The plan file has no SpawnPlan blocks, or could not be read.", ASW_RED );
		endif

		var shown := array{};
		var i;
		for( i := ( page - 1 ) * SPG_PLAN_ROWS + 1; i <= keys.size() && shown.size() < SPG_PLAN_ROWS; i := i + 1 )
			var plan := keys[i];
			var view := SP_PlanView( plan );
			view.rows := array{};	// only the sums are needed here
			shown.append( struct{ plan := plan, view := view } );
			var slot := shown.size();
			var y := 100 + ( slot - 1 ) * 30;
			var remarks := SPG_Remarks( view );
			ASW_Art( g, 26, y - 1, SPG_BTN_ROW_OPEN + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
			ASW_Label( g, 62, y + 1, 278, SP_PlanTitle( plan ) );
			ASW_Label( g, 344, y + 1, 84, CStr( view.areas_on )+" of "+CStr( view.areas ), view.areas_on ? ASW_GREEN : ASW_DIM );
			ASW_Label( g, 432, y + 1, 96, view.wanted ? CStr( view.up )+" of "+CStr( view.wanted ) : "" );
			ASW_Label( g, 530, y + 1, 108, remarks.text, remarks.color );
			ASW_Plate( g, 642, y - 1, SPG_BTN_ROW_ON + slot, "All on", 0, 1 );
			ASW_Plate( g, 710, y - 1, SPG_BTN_ROW_GO + slot, "All off", 0, 1 );
		endfor

		ASW_Pages( g, 600, 416, page, pages );
		ASW_Plate( g, 18, 442, SPG_BTN_RELOAD, "Reload file" );
		ASW_Label( g, 160, 444, 600, "After editing config/spawnplans.cfg of the areaspawner package.", ASW_DIM );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		case( pressed )
			0:
				return "close";
			SPG_BTN_RELOAD:
				SPG_Reload( who );
				continue;
			ASW_BTN_PREV:
				page := page - 1;
				continue;
			ASW_BTN_NEXT:
				page := page + 1;
				continue;
		endcase

		var idx := pressed % 100;
		if( idx < 1 || idx > shown.size() )
			continue;
		endif
		var chosen := shown[idx];
		case( pressed - idx )
			SPG_BTN_ROW_OPEN:
				if( SP_ShowPlan( who, chosen.plan ) == "close" )
					return "close";
				endif
			SPG_BTN_ROW_ON:
				SPG_AllOn( who, chosen.plan, chosen.view );
			SPG_BTN_ROW_GO:
				SPG_AllOff( who, chosen.plan );
		endcase
	endwhile
	return "close";
endfunction


// ------------------------------------------------------------------------------------------------ one plan

// Returns "close" when the window was closed, "" for Back.
function SP_ShowPlan( who, plan )
	var page := 1;
	var wanted := "";
	while( who )
		var view := SP_PlanView( plan );
		var rows := array{};
		var all_rows := view.rows;
		foreach one in all_rows
			if( wanted == "" || Find( Lower( one.title ), Lower( wanted ), 1 ) )
				rows.append( one );
			endif
		endforeach
		var pages := ASW_PageCount( rows.size(), SPG_ROWS );
		if( page > pages )
			page := pages;
		endif

		var sub := CStr( view.areas_on )+" of "+SPG_Count( view.areas, "area" )+" on, "+CStr( view.up )+" of "+SPG_Count( view.wanted, "monster" )+" up";
		if( view.gates )
			sub := sub+", "+CStr( view.gates_on )+" of "+SPG_Count( view.gates, "gate" );
		endif
		if( view.built_at != "" )
			sub := sub+". Last change "+view.built_at+" by "+view.built_by;
		endif
		var g := ASW_New( 610, SP_PlanTitle( plan ), sub+"." );

		ASW_Label( g, 24, 70, 40, "Find" );
		ASW_Field( g, 62, 68, 200, ASW_TXT_FIND, wanted );
		ASW_Plate( g, 268, 68, ASW_BTN_FIND, "Find", 0, 1 );
		if( wanted != "" )
			ASW_Plate( g, 336, 68, ASW_BTN_SHOWALL, "Clear", 0, 1 );
		endif
		var remarks := SPG_Remarks( view );
		ASW_Label( g, 420, 70, 360, "<div align=right>"+remarks.text+"</div>", remarks.color );

		ASW_Panel( g, 16, 98, 768, 426 );
		ASW_Label( g, 30, 106, 30, "On", ASW_DIM );
		ASW_Label( g, 100, 106, 200, "Area", ASW_DIM );
		ASW_Label( g, 414, 106, 80, "Up now", ASW_DIM );
		ASW_Label( g, 494, 106, 200, "How it is doing", ASW_DIM );
		if( !rows.size() )
			ASW_Label( g, 100, 140, 600, wanted != "" ? "Nothing matches." : "The plan file has nothing for this plan.", ASW_YELLOW );
		endif

		var shown := array{};
		var i;
		for( i := ( page - 1 ) * SPG_ROWS + 1; i <= rows.size() && shown.size() < SPG_ROWS; i := i + 1 )
			var row := rows[i];
			shown.append( row );
			var slot := shown.size();
			var y := 130 + ( slot - 1 ) * 28;
			var state := SPG_RowState( row );
			ASW_Tick( g, 28, y, SPG_BTN_ROW_ON + slot, row.on );
			if( row.kind == "area" )
				ASW_Art( g, 58, y - 1, SPG_BTN_ROW_OPEN + slot, ASW_GFX_OPEN_0, ASW_GFX_OPEN_1 );
			endif
			ASW_Label( g, 100, y + 1, 310, row.title, row.on ? ASW_WHITE : ASW_DIM );
			ASW_Label( g, 414, y + 1, 78, row.record ? CStr( row.up )+" of "+CStr( row.wanted ) : "" );
			ASW_Label( g, 494, y + 1, 208, state.text, state.color );
			ASW_Plate( g, 708, y - 1, SPG_BTN_ROW_GO + slot, "Go", 0, 1 );
		endfor

		ASW_Pages( g, 600, 532, page, pages );
		ASW_Label( g, 24, 534, 560, "The tick turns an area on or off at once. It stays that way. The arrow opens it.", ASW_DIM );
		ASW_Plate( g, 18, 566, SPG_BTN_ALL_ON, "All on" );
		ASW_Plate( g, 146, 566, SPG_BTN_ALL_OFF, "All off" );
		ASW_Plate( g, 274, 566, SPG_BTN_REBUILD, "Rebuild" );
		ASW_Plate( g, 402, 566, SPG_BTN_RELOAD, "Reload file" );
		ASW_Plate( g, 657, 566, ASW_BTN_BACK, "Back" );

		var answer := ASW_Send( who, g );
		var pressed := CInt( answer[0] );
		if( !pressed )
			return "close";
		endif
		var typed_find := ASW_Typed( answer, ASW_TXT_FIND );
		if( typed_find != wanted )
			wanted := typed_find;
			page := 1;
		endif

		case( pressed )
			ASW_BTN_BACK:
				return "";
			ASW_BTN_FIND:
				continue;
			ASW_BTN_SHOWALL:
				wanted := "";
				page := 1;
				continue;
			ASW_BTN_PREV:
				page := page > 1 ? page - 1 : 1;
				continue;
			ASW_BTN_NEXT:
				page := page + 1;
				continue;
			SPG_BTN_RELOAD:
				SPG_Reload( who );
				continue;
			SPG_BTN_ALL_ON:
				SPG_AllOn( who, plan, view );
				continue;
			SPG_BTN_ALL_OFF:
				SPG_AllOff( who, plan );
				continue;
			SPG_BTN_REBUILD:
				SPG_Rebuild( who, plan );
				continue;
		endcase

		var idx := pressed % 100;
		if( idx < 1 || idx > shown.size() )
			continue;
		endif
		var chosen := shown[idx];
		case( pressed - idx )
			SPG_BTN_ROW_ON:
				SPG_Switch( who, plan, chosen );
			SPG_BTN_ROW_OPEN:
				if( chosen.kind == "area" )
					if( SP_ShowArea( who, plan, chosen.key ) == "close" )
						return "close";
					endif
				endif
			SPG_BTN_ROW_GO:
				SPG_Go( who, chosen );
		endcase
	endwhile
	return "close";
endfunction


// ------------------------------------------------------------------------------------------------ one area

function SPG_FindRow( plan, key )
	var view := SP_PlanView( plan );
	var rows := view.rows;
	foreach row in rows
		if( row.key == key && row.kind == "area" )
			return row;
		endif
	endforeach
	return 0;
endfunction


// What the file puts there. Returns "close" when the window was closed, "" for Back.
function SP_ShowArea( who, plan, key )
	var page := 1;
	while( who )
		var row := SPG_FindRow( plan, key );
		if( !row )
			SendSysMessage( who, "That area is no longer in the plan file.", 3, COLOR_RED );
			return "";
		endif
		var area := row.part;
		var lines := area.lines;
		var problems := area.problems;
		var state := SPG_RowState( row );
		var pages := ASW_PageCount( lines.size(), SPG_LINES );
		if( page > pages )
			page := pages;
		endif
		var on_page := lines.size() - ( page - 1 ) * SPG_LINES;
		if( on_page > SPG_LINES )
			on_page := SPG_LINES;
		endif
		var table := 40 + ( on_page + problems.size() ) * 20;

		var where := ASW_RealmName( area.realm )+", x "+CStr( area.minx )+" to "+CStr( area.maxx )+", y "+CStr( area.miny )+" to "+CStr( area.maxy );
		if( area.kind == "individual" )
			where := ASW_RealmName( area.realm )+", one spot at "+CStr( area.minx )+" "+CStr( area.miny );
		elseif( area.skips.size() )
			where := where+", without "+SPG_Count( area.skips.size(), "part" )+" of it";
		endif
		var g := ASW_New( 170 + table, area.title, where+"." );
		ASW_Tick( g, 28, 68, SPG_BTN_SWITCH, row.on );
		ASW_Label( g, 56, 70, 500, row.on ? "On, "+CStr( row.up )+" of "+SPG_Count( row.wanted, "monster" )+" up. "+state.text+"." : state.text+". Tick the box to turn it on.", state.color );

		ASW_Panel( g, 16, 98, 768, table );
		ASW_Label( g, 30, 106, 300, "What the file puts there", ASW_DIM );
		ASW_Label( g, 500, 106, 100, "How many", ASW_DIM );
		ASW_Label( g, 600, 106, 170, "Coming back", ASW_DIM );
		var y := 128;
		var i;
		for( i := ( page - 1 ) * SPG_LINES + 1; i <= lines.size() && i <= page * SPG_LINES; i := i + 1 )
			var line := lines[i];
			line.+overrides := 0;	// ASW_EntryTitle looks for it
			ASW_Label( g, 30, y, 460, ASW_EntryTitle( line, "areaspawner" ) );
			ASW_Label( g, 500, y, 96, line.min == line.max ? CStr( line.min ) : CStr( line.min )+" to "+CStr( line.max ) );
			ASW_Label( g, 600, y, 170, CStr( line.per )+" every "+CStr( line.minutes )+" min" );
			y := y + 20;
		endfor
		foreach problem in problems
			ASW_Label( g, 30, y, 740, problem, ASW_RED );
			y := y + 20;
		endforeach

		var below := 98 + table + 10;
		ASW_Pages( g, 600, below - 2, page, pages );
		below := below + 26;
		ASW_Plate( g, 18, below, SPG_BTN_GO, "Go there" );
		if( row.record )
			ASW_Plate( g, 146, below, SPG_BTN_REBUILD, "Rebuild" );
			ASW_Plate( g, 274, below, SPG_BTN_SPAWNER, "Its spawner" );
		endif
		ASW_Plate( g, 657, below, ASW_BTN_BACK, "Back" );

		var answer := ASW_Send( who, g );
		case( CInt( answer[0] ) )
			0:
				return "close";
			ASW_BTN_BACK:
				return "";
			ASW_BTN_PREV:
				page := page > 1 ? page - 1 : 1;
			ASW_BTN_NEXT:
				page := page + 1;
			SPG_BTN_SWITCH:
				SPG_Switch( who, plan, row );
			SPG_BTN_GO:
				SPG_Go( who, row );
			SPG_BTN_REBUILD:
				if( problems.size() )
					SendSysMessage( who, problems[1], 3, COLOR_RED );
				elseif( ASW_Confirm( who, "Make "+row.title+" again from the file? Its monsters go and come back.", "Yes, rebuild" ) )
					SP_RemoveArea( plan, area );
					var why := SP_BuildArea( who, plan, area );
					if( why != "" )
						SendSysMessage( who, why, 3, COLOR_RED );
					endif
				endif
			SPG_BTN_SPAWNER:
				if( ASW_Spawner( who, area.realm, SP_SpawnerName( key ), AreaSpawnerKindPrefix( area.kind, 0 ) ) == "close" )
					return "close";
				endif
		endcase
	endwhile
	return "close";
endfunction
