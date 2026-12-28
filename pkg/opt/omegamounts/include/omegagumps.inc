/////////////////////////////////////////////////////////////////////////////
//  Omega Mounts gumps (2026-12-03): the whistle menu and the hue gallery.
//  Needs :omegamounts:include/omegamounts included first.
/////////////////////////////////////////////////////////////////////////////

include ":mdgumps:include/gumps";
include ":mdgumps:include/yesNo";

const OM_BTN_RIDE     := 1000;
const OM_BTN_DEFAULT  := 2000;
const OM_BTN_HUE      := 3000;
const OM_BTN_RETIRE   := 4000;	// 2026-12-03: Retire = remove a mount for good (replaces Dismiss)
const OM_BTN_SWATCH   := 5000;
const OM_BTN_APPLY    := 10;
const OM_BTN_BACK     := 11;
const OM_BTN_CLOSE    := 12;
const OM_BTN_PREV     := 15;	// hue gallery page arrows (server-side paging)
const OM_BTN_NEXT     := 16;
const OM_BTN_MISSING  := 17;	// hue gallery -> Missing Dyes

// 2026-12-03: the mount list has no pictures (user's call - the figures
// differ too much in size to line up); only the hue gallery preview uses one.
const OM_ROWS_PER_PAGE   := 10;
const OM_ROW_TOP         := 116;
const OM_ROW_H           := 31;
// 2026-12-03: hue gallery swatches are gump 9394 (a 57x42 near-solid light
// grey square) drawn with GumpPicHued, so each shows its hue as a solid
// colour block. The old dye-bottle tile 0x0FA9 is PartialHue in tiledata and
// never changed colour.
// 2026-12-03 (later): 10 x 10 = 100 a page, 3 px apart (user's pick: keep
// the existing 57x42 art rather than ship new 50x40 art in a client patch).
const OM_SWATCH_COLS     := 10;
const OM_SWATCH_ROWS     := 10;
const OM_SWATCH_GUMP     := 9394;
const OM_SWATCH_W        := 57;
const OM_SWATCH_H        := 42;
const OM_SWATCH_PITCH_X  := 60;
const OM_SWATCH_PITCH_Y  := 45;
const OM_SWATCH_LEFT     := 30;
const OM_SWATCH_TOP      := 60;
const OM_SWATCH_PICK_HUE := 53;		// yellow frame round the picked swatch
const OM_SWATCH_BTN_UP   := 1209;	// 14x14 gem button in the swatch corner
const OM_SWATCH_BTN_DOWN := 1210;
const OM_HUE_GUMP_W      := 860;
const OM_HUE_GUMP_H      := 570;
const OM_HUE_PANEL_X     := 650;	// side panel left edge

// 2026-12-03: styled like the house sign's House Management gump
// (multiSign/use.src): background 40288, title hue 20, 2714/2715 buttons,
// text hue 2302, OK button 243/241.
const OM_GUMP_BG      := 40288;
const OM_BTN_UP       := 2714;
const OM_BTN_DOWN     := 2715;
const OM_TXT_TITLE    := 20;
const OM_TXT_NORMAL   := 2302;
const OM_TXT_DEFAULT  := 53;
const OM_TXT_OUT      := 68;
const OM_TXT_DEAD     := 33;
const OM_TXT_DIM      := 2302;

// Draws a mount type's icon centred on (centre_x, centre_y).
// byref: a by-value gump is a copy, and the picture would be lost (2026-12-03).
function OM_DrawIcon( byref gump, kind, hue, centre_x, centre_y )
	var size := OM_KindIconSize( kind );
	GFTilePic( gump, centre_x - CInt(size[1] / 2), centre_y - CInt(size[2] / 2), OM_KindIcon(kind), hue );
endfunction

// A gump picture hue is one off from an item hue in the client: gump hue N
// draws what an item shows as hue N+1, in every form (GumpPicHued, "hue=",
// PHued - .omhueprobe, 2026-12-03). So a swatch for item hue H is sent as
// H-1. Gump hues 0 and 1 both draw unhued, so item hues 1 and 2 have no
// direct form: they are drawn with the hue whose ramp gives the same colour
// at the swatch art's grey level (21 of 31) in the client's hues.mul -
// 1279 for hue 1 (near-black) and 2582 for hue 2 (deep blue).
function OM_GumpHueFor( item_hue )
	item_hue := CInt( item_hue );
	case( item_hue )
		1:	return 1279 - 1;
		2:	return 2582 - 1;
	endcase
	if( item_hue > 2 )
		return item_hue - 1;
	endif
	return 0;
endfunction

// Pages helper: how many pages of per_page items.
function OM_PageCount( total, per_page )
	if( total < 1 )
		return 1;
	endif
	return CInt( (total + per_page - 1) / per_page );
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Whistle menu
/////////////////////////////////////////////////////////////////////////////

function OM_WhistleMenu( who, whistle )
	while( who )
		var rec := OM_ValidateWhistle( who, whistle );
		if( !rec )
			return 0;
		endif
		var mounts := rec.Mounts;
		var total := mounts.size();
		var live := OM_GetLiveMount( who );
		var live_id := 0;
		var live_label := "";
		if( live )
			live_id := CInt( GetObjProperty(live, "OmegaMountId") );
		endif
		var near_station := OM_StationNear( who );
		if( OM_ApplyLost(who, rec) )
			OM_SaveRecord( who, rec );
		endif

		var gump := GFCreateGump( 40, 40, 520, 480 );
		GFResizePic( gump, 0, 0, OM_GUMP_BG, 520, 480 );
		GFTextLine( gump, 190, 15, OM_TXT_TITLE, "Omega Mount Whistle" );
		GFTextLine( gump, 35, 40, OM_TXT_NORMAL, total + " of " + OM_MAX_MOUNTS + " mounts      " + CInt(rec.Charges) + " of " + OM_MAX_CHARGES + " rebirth charges" );

		// Status line: which mount is out (Ride on its row puts it away).
		if( live_id )
			var live_idx := OM_EntryIndex( rec, live_id );
			if( live_idx )
				live_label := OM_EntryLabel( mounts[live_idx] );
			else
				live_label := "your mount";
			endif
			GFTextLine( gump, 35, 64, OM_TXT_OUT, "Out: " + live_label );
		else
			GFTextLine( gump, 35, 64, OM_TXT_DIM, "No mount is out." );
		endif

		GFTextLine( gump, 35, 92, OM_TXT_TITLE, "#" );
		GFTextLine( gump, 65, 92, OM_TXT_TITLE, "Mount" );
		GFTextLine( gump, 295, 92, OM_TXT_TITLE, "Ride" );
		GFTextLine( gump, 340, 92, OM_TXT_TITLE, "Default" );
		GFTextLine( gump, 408, 92, OM_TXT_TITLE, "Hue" );
		GFTextLine( gump, 450, 92, OM_TXT_TITLE, "Retire" );

		if( !total )
			GFTextLine( gump, 35, 130, OM_TXT_NORMAL, "Your whistle holds no mounts yet." );
			GFTextLine( gump, 35, 152, OM_TXT_NORMAL, "Buy a mount certificate in the vanity shop," );
			GFTextLine( gump, 35, 174, OM_TXT_NORMAL, "double-click it and target this whistle." );
		endif

		var pages := OM_PageCount( total, OM_ROWS_PER_PAGE );
		var page_num;
		for( page_num := 1; page_num <= pages; page_num := page_num + 1 )
			GFPage( gump, page_num );
			var first := (page_num - 1) * OM_ROWS_PER_PAGE + 1;
			var last := Min( total, first + OM_ROWS_PER_PAGE - 1 );
			var idx;
			for( idx := first; idx <= last; idx := idx + 1 )
				var entry := mounts[idx];
				var y := OM_ROW_TOP + (idx - first) * OM_ROW_H;
				var label := OM_EntryLabel( entry );
				var colour := OM_TXT_NORMAL;
				if( CInt(entry.Id) == CInt(rec.DefMount) )
					label := label + "  (default)";
					colour := OM_TXT_DEFAULT;
				endif
				if( entry.Dead )
					label := label + "  - dead";
					colour := OM_TXT_DEAD;
				endif
				if( live_id and CInt(entry.Id) == live_id )
					label := label + "  - out";
					colour := OM_TXT_OUT;
				endif
				GFTextLine( gump, 35, y + 4, OM_TXT_NORMAL, CStr(idx) );
				GFTextCrop( gump, 65, y + 4, 225, 20, colour, label );
				GFAddButton( gump, 300, y + 4, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_RIDE + idx );
				GFAddButton( gump, 355, y + 4, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_DEFAULT + idx );
				if( near_station )
					GFAddButton( gump, 411, y + 4, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_HUE + idx );
				else
					GFTextLine( gump, 415, y + 4, OM_TXT_DIM, "-" );
				endif
				GFAddButton( gump, 460, y + 4, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_RETIRE + idx );
			endfor
			if( page_num > 1 )
				GFAddButton( gump, 35, 432, 4014, 4016, GF_PAGE_BTN, page_num - 1 );
			endif
			if( page_num < pages )
				GFAddButton( gump, 455, 432, 4005, 4007, GF_PAGE_BTN, page_num + 1 );
			endif
			if( pages > 1 )
				GFTextLine( gump, 75, 434, OM_TXT_DIM, "Page " + page_num + " / " + pages );
			endif
		endfor

		GFPage( gump, 0 );
		if( near_station )
			GFTextLine( gump, 35, 412, OM_TXT_DIM, "Hue: change a mount's colour (" + OM_HUE_COST + " gold each)." );
		else
			GFTextLine( gump, 35, 412, OM_TXT_DIM, "Stand near a Mount Dye Station to change colours." );
		endif
		GFAddButton( gump, 225, 440, 243, 241, GF_CLOSE_BTN, OM_BTN_CLOSE );

		var res := GFSendGump( who, gump );
		var btn := CInt( res[0] );
		if( !btn or btn == OM_BTN_CLOSE )
			return 0;
		endif
		if( whistle.container != who.backpack )
			SendSysMessage( who, "Your Omega Mount Whistle must be in the top level of your backpack.", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif

		// Re-read: the record may have changed while the gump was open.
		rec := OM_LoadRecord( who );
		if( !rec )
			return 0;
		endif
		mounts := rec.Mounts;

		if( btn > OM_BTN_RIDE and btn < OM_BTN_DEFAULT )
			var ride_idx := btn - OM_BTN_RIDE;
			if( ride_idx <= mounts.size() )
				OM_ToggleMount( who, rec, mounts[ride_idx].Id );
			endif
			return 1;
		elseif( btn > OM_BTN_DEFAULT and btn < OM_BTN_HUE )
			var def_idx := btn - OM_BTN_DEFAULT;
			if( def_idx <= mounts.size() )
				set_critical( 1 );
				rec := OM_LoadRecord( who );
				var def_mounts := rec.Mounts;
				if( def_idx <= def_mounts.size() )
					rec.DefMount := def_mounts[def_idx].Id;
					OM_SaveRecord( who, rec );
					SendSysMessage( who, OM_EntryLabel(def_mounts[def_idx]) + " is now your default mount.", FONT_NORMAL, OM_MSG_COLOR );
				endif
				set_critical( 0 );
			endif
		elseif( btn > OM_BTN_HUE and btn < OM_BTN_RETIRE )
			var hue_idx := btn - OM_BTN_HUE;
			if( hue_idx <= mounts.size() )
				OM_HueGallery( who, whistle, mounts[hue_idx].Id );
			endif
		elseif( btn > OM_BTN_RETIRE and btn < OM_BTN_SWATCH )
			var ret_idx := btn - OM_BTN_RETIRE;
			if( ret_idx <= mounts.size() )
				OM_RetireMount( who, whistle, mounts[ret_idx].Id );
			endif
		else
			return 0;
		endif
	endwhile
	return 0;
endfunction

// 2026-12-03: Retire = remove a mount from the whistle for good (asks first).
// Works by Id, not row number: the list may change while the prompt is open.
// A retired mount that is out is put away first; no certificate comes back.
function OM_RetireMount( who, whistle, id )
	var rec := OM_LoadRecord( who );
	if( !rec )
		return 0;
	endif
	var idx := OM_EntryIndex( rec, id );
	if( !idx )
		return 0;
	endif
	var mounts := rec.Mounts;
	var label := OM_EntryLabel( mounts[idx] );
	if( !YesNo(who, "Retire " + label + " for good? It is removed from your whistle and cannot be brought back.", "Retire it", "Keep it") )
		return 0;
	endif
	if( whistle.container != who.backpack )
		SendSysMessage( who, "Your Omega Mount Whistle must be in the top level of your backpack.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	set_critical( 1 );
	rec := OM_LoadRecord( who );
	if( !rec or !OM_EntryIndex(rec, id) )
		set_critical( 0 );
		return 0;
	endif
	var live := OM_GetLiveMount( who );
	if( live )
		if( CInt(GetObjProperty(live, "OmegaMountId")) == CInt(id) )
			if( !OM_Dismiss(who, rec) )
				set_critical( 0 );
				SendSysMessage( who, "That mount could not be put away, so it was not retired.", FONT_NORMAL, OM_ERR_COLOR );
				return 0;
			endif
		endif
	endif
	OM_RemoveEntry( rec, id );
	if( !OM_SaveRecord(who, rec) )
		set_critical( 0 );
		SendSysMessage( who, "The mount could not be retired. Please tell a staff member.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	set_critical( 0 );
	SendSysMessage( who, label + " has been retired.", FONT_NORMAL, OM_MSG_COLOR );
	return 1;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Swatch grid shared by the hue gallery and Missing Dyes
/////////////////////////////////////////////////////////////////////////////

// Draws options[first..last] as hued swatches, each with a gem button
// (OM_BTN_SWATCH + its index in options). The selected one gets a yellow
// frame (four hued copies 2 px out, inside the 3 px gap).
function OM_DrawSwatchGrid( byref gump, byref options, first, last, selected )
	var opt_idx;
	for( opt_idx := first; opt_idx <= last; opt_idx := opt_idx + 1 )
		var slot := opt_idx - first;
		var x := OM_SWATCH_LEFT + (slot % OM_SWATCH_COLS) * OM_SWATCH_PITCH_X;
		var y := OM_SWATCH_TOP + CInt(slot / OM_SWATCH_COLS) * OM_SWATCH_PITCH_Y;
		var hue := options[opt_idx];
		if( hue == selected )
			var frame_hue := OM_GumpHueFor( OM_SWATCH_PICK_HUE );
			GFGumpPic( gump, x - 2, y - 2, OM_SWATCH_GUMP, frame_hue );
			GFGumpPic( gump, x + 2, y - 2, OM_SWATCH_GUMP, frame_hue );
			GFGumpPic( gump, x - 2, y + 2, OM_SWATCH_GUMP, frame_hue );
			GFGumpPic( gump, x + 2, y + 2, OM_SWATCH_GUMP, frame_hue );
		endif
		GFGumpPic( gump, x, y, OM_SWATCH_GUMP, OM_GumpHueFor(hue) );
		if( !hue )
			GFTextLine( gump, x + 6, y + 3, OM_TXT_TITLE, "None" );
		endif
		GFAddButton( gump, x + OM_SWATCH_W - 16, y + OM_SWATCH_H - 16, OM_SWATCH_BTN_UP, OM_SWATCH_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_SWATCH + opt_idx );
	endfor
endfunction

// The page that holds value in options (1 if it isn't there).
function OM_PageFor( byref options, value, per_page )
	foreach opt in options
		if( opt == value )
			return CInt( (_opt_iter - 1) / per_page ) + 1;
		endif
	endforeach
	return 1;
endfunction

// Page arrows and "Page n / m" under the grid (arrows reply to the server).
function OM_DrawPageBar( byref gump, page_num, pages )
	var bar_y := OM_SWATCH_TOP + OM_SWATCH_ROWS * OM_SWATCH_PITCH_Y + 12;
	if( page_num > 1 )
		GFAddButton( gump, OM_SWATCH_LEFT, bar_y, 4014, 4016, GF_CLOSE_BTN, OM_BTN_PREV );
	endif
	if( page_num < pages )
		GFAddButton( gump, OM_SWATCH_LEFT + OM_SWATCH_COLS * OM_SWATCH_PITCH_X - 35, bar_y, 4005, 4007, GF_CLOSE_BTN, OM_BTN_NEXT );
	endif
	GFTextLine( gump, OM_SWATCH_LEFT + CInt(OM_SWATCH_COLS * OM_SWATCH_PITCH_X / 2) - 35, bar_y + 2, OM_TXT_DIM, "Page " + page_num + " / " + pages );
endfunction

// Side panel top: the mount picture in hue, its label, and the hue's number
// and colour name (hue 0 = "Natural colour"). Returns the next free y.
function OM_DrawHuePreview( byref gump, kind, label, hue )
	var preview_hue := hue;
	if( !preview_hue )
		preview_hue := OM_KindIconHue( kind );
	endif
	OM_DrawIcon( gump, kind, preview_hue, OM_HUE_PANEL_X + 95, 105 );
	GFTextCrop( gump, OM_HUE_PANEL_X, 160, 190, 20, OM_TXT_NORMAL, label );
	if( hue )
		GFTextLine( gump, OM_HUE_PANEL_X, 184, OM_TXT_DEFAULT, "Hue " + hue );
		var colour_name := OM_HueName( hue );
		if( colour_name )
			GFTextCrop( gump, OM_HUE_PANEL_X, 204, 190, 20, OM_TXT_DEFAULT, colour_name );
		endif
	else
		GFTextLine( gump, OM_HUE_PANEL_X, 184, OM_TXT_DEFAULT, "Natural colour" );
	endif
	return 230;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Hue gallery: only hues the account has unlocked, plus the natural colour.
//  2026-12-03: one page at a time - the arrows reply to the server, which
//  builds only the page asked for (an account can unlock ~1,000 hues).
/////////////////////////////////////////////////////////////////////////////

function OM_HueGallery( who, whistle, id )
	var selected := -1;
	var page_num := 0;	// 0 = open on the page holding the current hue
	while( who )
		if( !OM_StationNear(who) )
			SendSysMessage( who, "You need to stand near a Mount Dye Station.", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif
		var rec := OM_LoadRecord( who );
		if( !rec )
			return 0;
		endif
		var idx := OM_EntryIndex( rec, id );
		if( !idx )
			return 0;
		endif
		var mounts := rec.Mounts;
		var entry := mounts[idx];
		if( selected < 0 )
			selected := CInt( entry.Hue );
		endif

		// "None" (natural colour) first, then the unlocked hues by number,
		// which roughly groups similar colours.
		var unlocked := OM_LoadHues( who.acctname );
		var sorted_hues := array{};
		foreach h in unlocked
			sorted_hues.append( CInt(h) );
		endforeach
		sorted_hues.sort();
		var options := array{ 0 };
		foreach h in sorted_hues
			options.append( h );
		endforeach

		var per_page := OM_SWATCH_COLS * OM_SWATCH_ROWS;
		var pages := OM_PageCount( options.size(), per_page );
		if( page_num < 1 )
			page_num := OM_PageFor( options, selected, per_page );
		endif
		if( page_num > pages )
			page_num := pages;
		endif

		var gump := GFCreateGump( 30, 30, OM_HUE_GUMP_W, OM_HUE_GUMP_H );
		GFResizePic( gump, 0, 0, OM_GUMP_BG, OM_HUE_GUMP_W, OM_HUE_GUMP_H );
		GFTextLine( gump, 385, 15, OM_TXT_TITLE, "Mount Dyes" );
		GFTextLine( gump, 35, 36, OM_TXT_NORMAL, unlocked.size() + " colours unlocked on your account" );

		var py := OM_DrawHuePreview( gump, entry.Kind, OM_EntryLabel(entry), selected );
		var current_text := "Current: natural";
		if( CInt(entry.Hue) )
			current_text := "Current: " + CInt(entry.Hue);
		endif
		GFTextLine( gump, OM_HUE_PANEL_X, py, OM_TXT_DIM, current_text );
		GFAddButton( gump, OM_HUE_PANEL_X, py + 32, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_APPLY );
		GFTextLine( gump, OM_HUE_PANEL_X + 35, py + 34, OM_TXT_NORMAL, "Apply" );
		GFTextLine( gump, OM_HUE_PANEL_X, py + 56, OM_TXT_DIM, OM_HUE_COST + " gold" );
		GFAddButton( gump, OM_HUE_PANEL_X, py + 92, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_MISSING );
		GFTextLine( gump, OM_HUE_PANEL_X + 35, py + 94, OM_TXT_NORMAL, "Missing Dyes" );
		GFAddButton( gump, OM_HUE_PANEL_X, py + 127, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_BACK );
		GFTextLine( gump, OM_HUE_PANEL_X + 35, py + 129, OM_TXT_NORMAL, "Back" );

		var first := (page_num - 1) * per_page + 1;
		var last := Min( options.size(), first + per_page - 1 );
		OM_DrawSwatchGrid( gump, options, first, last, selected );
		OM_DrawPageBar( gump, page_num, pages );

		var res := GFSendGump( who, gump );
		var btn := CInt( res[0] );
		if( !btn or btn == OM_BTN_BACK )
			return 0;
		endif
		if( btn == OM_BTN_PREV )
			page_num := page_num - 1;
			continue;
		elseif( btn == OM_BTN_NEXT )
			page_num := page_num + 1;
			continue;
		elseif( btn == OM_BTN_MISSING )
			OM_MissingDyes( who, id );
			continue;
		endif

		if( btn > OM_BTN_SWATCH )
			var pick := btn - OM_BTN_SWATCH;
			if( pick <= options.size() )
				selected := options[pick];
			endif
			continue;
		endif

		if( btn == OM_BTN_APPLY )
			if( selected == CInt(entry.Hue) )
				SendSysMessage( who, "Your mount already has that colour.", FONT_NORMAL, OM_MSG_COLOR );
				continue;
			endif
			if( whistle.container != who.backpack )
				SendSysMessage( who, "Your Omega Mount Whistle must be in the top level of your backpack.", FONT_NORMAL, OM_ERR_COLOR );
				return 0;
			endif
			if( !OM_StationNear(who) )
				SendSysMessage( who, "You need to stand near a Mount Dye Station.", FONT_NORMAL, OM_ERR_COLOR );
				return 0;
			endif
			OM_ApplyHue( who, id, selected );
			return 1;
		endif
		return 0;
	endwhile
	return 0;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Missing Dyes (2026-12-03): every hue a Mount Dye can have (2026-12-22, was
//  every hue, black ones too) that the account hasn't
//  unlocked, previewed on the mount the gallery was opened for. Browse only;
//  a hue is unlocked by using a Mount Dye of that colour at a station.
/////////////////////////////////////////////////////////////////////////////

function OM_MissingDyes( who, id )
	var selected := 0;
	var page_num := 0;
	while( who )
		var rec := OM_LoadRecord( who );
		if( !rec )
			return 0;
		endif
		var idx := OM_EntryIndex( rec, id );
		if( !idx )
			return 0;
		endif
		var mounts := rec.Mounts;
		var entry := mounts[idx];

		var have := dictionary{};
		var unlocked := OM_LoadHues( who.acctname );
		foreach h in unlocked
			have[CInt(h)] := 1;
		endforeach
		var options := array{};
		var droppable := OM_ConfiguredTiers();
		var hue_num;
		for( hue_num := 1; hue_num <= OM_MAX_HUE; hue_num := hue_num + 1 )
			if( droppable.Exists(hue_num) and !have.Exists(hue_num) )
				options.append( hue_num );
			endif
		endfor
		if( !options.size() )
			SendSysMessage( who, "Your account has unlocked every colour.", FONT_NORMAL, OM_MSG_COLOR );
			return 0;
		endif
		if( !selected or !(selected in options) )
			selected := options[1];
		endif

		var per_page := OM_SWATCH_COLS * OM_SWATCH_ROWS;
		var pages := OM_PageCount( options.size(), per_page );
		if( page_num < 1 )
			page_num := OM_PageFor( options, selected, per_page );
		endif
		if( page_num > pages )
			page_num := pages;
		endif

		var gump := GFCreateGump( 30, 30, OM_HUE_GUMP_W, OM_HUE_GUMP_H );
		GFResizePic( gump, 0, 0, OM_GUMP_BG, OM_HUE_GUMP_W, OM_HUE_GUMP_H );
		GFTextLine( gump, 380, 15, OM_TXT_TITLE, "Missing Dyes" );
		GFTextLine( gump, 35, 36, OM_TXT_NORMAL, options.size() + " colours you haven't unlocked yet" );

		var py := OM_DrawHuePreview( gump, entry.Kind, OM_EntryLabel(entry), selected );
		var rarity := OM_HueRarity( selected );
		if( rarity )
			GFTextLine( gump, OM_HUE_PANEL_X, py, OM_TXT_NORMAL, "Mount Dye: " + OM_RarityName(rarity) );
		else
			GFTextLine( gump, OM_HUE_PANEL_X, py, OM_TXT_DIM, "No Mount Dye has this colour" );
		endif
		GFTextLine( gump, OM_HUE_PANEL_X, py + 30, OM_TXT_DIM, "Unlock a colour by using a" );
		GFTextLine( gump, OM_HUE_PANEL_X, py + 50, OM_TXT_DIM, "Mount Dye of it at a station." );
		GFAddButton( gump, OM_HUE_PANEL_X, py + 127, OM_BTN_UP, OM_BTN_DOWN, GF_CLOSE_BTN, OM_BTN_BACK );
		GFTextLine( gump, OM_HUE_PANEL_X + 35, py + 129, OM_TXT_NORMAL, "Back" );

		var first := (page_num - 1) * per_page + 1;
		var last := Min( options.size(), first + per_page - 1 );
		OM_DrawSwatchGrid( gump, options, first, last, selected );
		OM_DrawPageBar( gump, page_num, pages );

		var res := GFSendGump( who, gump );
		var btn := CInt( res[0] );
		if( !btn or btn == OM_BTN_BACK )
			return 0;
		endif
		if( btn == OM_BTN_PREV )
			page_num := page_num - 1;
		elseif( btn == OM_BTN_NEXT )
			page_num := page_num + 1;
		elseif( btn > OM_BTN_SWATCH )
			var pick := btn - OM_BTN_SWATCH;
			if( pick <= options.size() )
				selected := options[pick];
			endif
		else
			return 0;
		endif
	endwhile
	return 0;
endfunction

// Charges the gold and stores the hue. A mount that is out changes colour now.
function OM_ApplyHue( who, id, hue )
	hue := CInt( hue );
	if( hue )
		var unlocked := OM_LoadHues( who.acctname );
		if( !(hue in unlocked) )
			SendSysMessage( who, "Your account has not unlocked that hue.", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif
	endif

	set_critical( 1 );
	var rec := OM_LoadRecord( who );
	var idx := 0;
	if( rec )
		idx := OM_EntryIndex( rec, id );
	endif
	if( !idx )
		set_critical( 0 );
		return 0;
	endif
	if( !who.spendgold(OM_HUE_COST) )
		set_critical( 0 );
		SendSysMessage( who, "You need " + OM_HUE_COST + " gold in your backpack.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	var mounts := rec.Mounts;
	var entry := mounts[idx];
	entry.Hue := hue;
	mounts[idx] := entry;
	rec.Mounts := mounts;
	OM_SaveRecord( who, rec );

	var live := OM_GetLiveMount( who );
	if( live and CInt(GetObjProperty(live, "OmegaMountId")) == CInt(id) )
		// 2026-12-17: "None" goes back to the type's own colour (the white Polar Bear turned plain until resummoned)
		var shown_hue := OM_EffectiveHue( entry );
		live.color := shown_hue;
		if( !live.isa(POLCLASS_ITEM) )
			SetObjProperty( live, "color", shown_hue );
		endif
	endif
	set_critical( 0 );

	PlayObjectCenteredEffectEX( who, 0x376A, 0xa, 0x1e, hue, 0 );
	SendSysMessage( who, OM_EntryLabel(entry) + " has a new colour.", FONT_NORMAL, OM_MSG_COLOR );
	return 1;
endfunction
