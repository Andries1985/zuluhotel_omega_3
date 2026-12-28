// townlifemenu.inc -- the .townlife window (2026-12-24): one row per town of config/towns.cfg, with its number, on and off, Refresh and Go.
// 2026-12-27: two tabs, Townsfolk (that) and War Bands (include/bandsmenu). All on, All off and Refresh all go for the tab that is open.
// The TLM_Do functions do the work for the window and for the typed commands alike; each returns the line to show.
// The window draws itself with the plain commands of the engine: this package uses nothing from outside its folder.

use uo;
use os;
use basic;
use cfgfile;

include ":townlife:townlife";
include ":townlife:shady";
include ":townlife:bandsmenu";

const TLM_WIDTH     := 700;
const TLM_PER_PAGE  := 15;		// towns on one page
const TLM_ROW       := 26;
const TLM_HUE_TEXT  := 1152;
const TLM_HUE_NOTE  := 2101;
const TLM_HUE_LIVE  := 68;
const TLM_HUE_GOLD  := 53;

// buttons. Never 1: with typing fields in the window the engine reports a right-click close as button 1
const TLM_BTN_CLOSED   := 1;
const TLM_BTN_LOOK     := 2;
const TLM_BTN_ALL_ON   := 3;
const TLM_BTN_ALL_OFF  := 4;
const TLM_BTN_ALL_NEW  := 5;
const TLM_BTN_FILES    := 6;
const TLM_BTN_BACK     := 7;
const TLM_BTN_NEXT     := 8;
const TLM_BTN_SHADY_ON    := 9;		// the row of the Shady Vendor
const TLM_BTN_SHADY_OFF   := 10;
const TLM_BTN_SHADY_PLACE := 11;
const TLM_BTN_SHADY_MAP   := 12;
const TLM_BTN_SHADY_GO    := 13;
const TLM_BTN_FOLK        := 14;	// the two tabs
const TLM_BTN_BANDS       := 15;
const TLM_BTN_SET      := 1000;		// + the number of the town in the list
const TLM_BTN_DEFAULT  := 2000;
const TLM_BTN_ON       := 3000;
const TLM_BTN_OFF      := 4000;
const TLM_BTN_REFRESH  := 5000;
const TLM_BTN_GO       := 6000;
const TLM_FIELD        := 10000;	// the typing fields. The buttons of the War Bands tab start at 21000


// ---- what the buttons and the typed commands do ---------------------------------------------------------------------------------

function TLM_DoOn( tlm_id )

	var tlm_town := TL_LoadTown( tlm_id );
	TL_SetOn( tlm_id, 1 );
	return tlm_town.name + " is on. Its " + tlm_town.people + " adventurers arrive within half a minute.";

endfunction

function TLM_DoOff( tlm_id )

	var tlm_town := TL_LoadTown( tlm_id );
	TL_SetOn( tlm_id, 0 );
	return tlm_town.name + " is off. " + TL_RemoveAll( tlm_town ) + " adventurers left.";

endfunction

function TLM_DoRefresh( tlm_id )

	var tlm_town := TL_LoadTown( tlm_id );
	var tlm_text := TL_RemoveAll( tlm_town ) + " adventurers left " + tlm_town.name + ". ";
	if( TL_IsOn( tlm_id ) )
		return tlm_text + "New ones arrive within half a minute.";
	endif
	return tlm_text + "It is off, so nobody new comes.";

endfunction

function TLM_DoGo( who, tlm_id )

	var tlm_town := TL_LoadTown( tlm_id );
	var tlm_spot := TL_SpotNear( tlm_town, tlm_town.home );
	if( !MoveObjectToLocation( who, tlm_spot.x, tlm_spot.y, tlm_spot.z, tlm_town.realm, MOVEOBJECT_FORCELOCATION ) )
		return "Can't take you to " + tlm_town.name + ".";
	endif
	return "You are in " + tlm_town.name + ".";

endfunction

// 1 when the text is a number a town can have.
function TLM_GoodNumber( tlm_text )

	var tlm_number := CInt( tlm_text );
	return ( tlm_number >= 1 and tlm_number <= TLC_MOST and CStr( tlm_number ) == tlm_text );

endfunction

// tlm_text: a number, or "default" for the one in towns.cfg.
function TLM_DoSize( tlm_id, tlm_text )

	var tlm_wanted := 0;
	if( tlm_text != "default" )
		if( !TLM_GoodNumber( tlm_text ) )
			return "A whole number from 1 to " + TLC_MOST + ", please. To have none, turn the town off.";
		endif
		tlm_wanted := CInt( tlm_text );
	endif
	TL_SetSize( tlm_id, tlm_wanted );
	var tlm_town := TL_LoadTown( tlm_id );
	if( TL_IsOn( tlm_id ) )
		return tlm_town.name + " now has " + tlm_town.people + " adventurers. They come or leave within half a minute.";
	endif
	return tlm_town.name + " now has " + tlm_town.people + " adventurers when it is on. It is off now.";

endfunction

// ---- the Shady Vendor

function TLM_DoShadyOn()

	var tlm_state := TLS_State();
	if( tlm_state.active )
		return "The Shady Vendor is on already.";
	endif
	tlm_state.active := 1;
	TLS_Save( tlm_state );
	return "The Shady Vendor is on. He turns up within half a minute.";

endfunction

function TLM_DoShadyOff()

	var tlm_state := TLS_State();
	var tlm_npc := TLS_Find( tlm_state );
	tlm_state.active := 0;
	tlm_state.serial := 0;
	TLS_Save( tlm_state );
	if( tlm_npc )
		TLS_Remove( tlm_npc );
	endif
	return "The Shady Vendor is off.";

endfunction

function TLM_DoShadyMove( tlm_new_map )

	var tlm_npc := TLS_Find( TLS_State() );
	if( !tlm_npc )
		return "The Shady Vendor is not in the world.";
	endif
	if( !TLS_Move( tlm_npc, tlm_new_map ) )
		return "The Shady Vendor found no other place.";
	endif
	return "The Shady Vendor moved. " + TLM_ShadyWhere();

endfunction

function TLM_DoShadyGo( who )

	var tlm_npc := TLS_Find( TLS_State() );
	if( !tlm_npc )
		return "The Shady Vendor is not in the world.";
	endif
	if( !MoveObjectToLocation( who, tlm_npc.x, tlm_npc.y, tlm_npc.z, tlm_npc.realm, MOVEOBJECT_FORCELOCATION ) )
		return "Can't take you to the Shady Vendor.";
	endif
	return TLM_ShadyWhere();

endfunction

function TLM_ShadyWhere()

	var tlm_state := TLS_State();
	var tlm_npc := TLS_Find( tlm_state );
	if( !tlm_state.active )
		return "The Shady Vendor is off.";
	endif
	if( !tlm_npc )
		return "The Shady Vendor turns up within half a minute.";
	endif
	return TLS_LandName( tlm_state.land ) + ", " + tlm_state.place + ". Next place in " + TLM_Time( tlm_state.move_at ) + ", next map in " + TLM_Time( tlm_state.map_end ) + ".";

endfunction

// "3 h 12 min" until then
function TLM_Time( tlm_then )

	var tlm_minutes := CInt( ( tlm_then - ReadGameClock() + 59 ) / 60 );
	if( tlm_minutes < 1 )
		return "a moment";
	endif
	if( tlm_minutes < 60 )
		return tlm_minutes + " min";
	endif
	return CInt( tlm_minutes / 60 ) + " h " + ( tlm_minutes % 60 ) + " min";

endfunction

// After an edit of the config files: the server keeps what it read until it is told to forget it.
function TLM_DoFiles()

	foreach tlm_file in array{ "towns", "talk", "scenes", "races", "outfits", "shady", "bands", "bandplaces" }
		UnloadConfigFile( ":townlife:" + tlm_file );
	endforeach
	return "The config files are read again. Refresh a town or a band for its people to go by them.";

endfunction


// ---- the window -----------------------------------------------------------------------------------------------------------------

function TLM_Open( who )

	var tlm_page := 1;
	var tlm_note := "";
	var tlm_bands := 0;		// 2026-12-27: 1 = the War Bands tab is open
	while( who )
		var tlm_ids := TL_TownIds();
		if( TypeOf( tlm_ids ) != "Array" )
			tlm_ids := array{};
			tlm_note := "config/towns.cfg can't be read.";
		endif
		var tlm_answer;
		if( tlm_bands )
			tlm_answer := TLM_ShowBands( who, tlm_note );
		else
			tlm_answer := TLM_Show( who, tlm_ids, tlm_page, tlm_note );
		endif
		tlm_note := "";
		var tlm_button := CInt( tlm_answer[0] );
		if( tlm_button <= TLM_BTN_CLOSED )
			return 1;
		endif
		if( tlm_bands )
			if( tlm_button in array{ TLM_BTN_ALL_ON, TLM_BTN_ALL_OFF, TLM_BTN_ALL_NEW } )
				tlm_note := TLM_AllBands( tlm_button );
				continue;
			elseif( tlm_button >= TLN_BTN_ON )
				tlm_note := TLN_RowButton( who, tlm_button );
				continue;
			endif
		endif

		case( tlm_button )
			TLM_BTN_FOLK:
				tlm_bands := 0;
			TLM_BTN_BANDS:
				tlm_bands := 1;
			TLM_BTN_LOOK:
				tlm_note := "";		// draws it again with the numbers of now
			TLM_BTN_BACK:
				tlm_page := tlm_page - 1;
			TLM_BTN_NEXT:
				tlm_page := tlm_page + 1;
			TLM_BTN_FILES:
				tlm_note := TLM_DoFiles();
			TLM_BTN_SHADY_ON:
				tlm_note := TLM_DoShadyOn();
			TLM_BTN_SHADY_OFF:
				tlm_note := TLM_DoShadyOff();
			TLM_BTN_SHADY_PLACE:
				tlm_note := TLM_DoShadyMove( 0 );
			TLM_BTN_SHADY_MAP:
				tlm_note := TLM_DoShadyMove( 1 );
			TLM_BTN_SHADY_GO:
				tlm_note := TLM_DoShadyGo( who );
			TLM_BTN_ALL_ON:
				foreach tlm_id in tlm_ids
					TLM_DoOn( tlm_id );
				endforeach
				tlm_note := "Every town is on. The adventurers arrive within half a minute.";
			TLM_BTN_ALL_OFF:
				foreach tlm_id in tlm_ids
					TLM_DoOff( tlm_id );
				endforeach
				tlm_note := "Every town is off.";
			TLM_BTN_ALL_NEW:
				foreach tlm_id in tlm_ids
					TLM_DoRefresh( tlm_id );
				endforeach
				tlm_note := "All adventurers left. New ones arrive within half a minute in the towns that are on.";
			default:
				tlm_note := TLM_RowButton( who, tlm_ids, tlm_button, tlm_answer );
		endcase
	endwhile
	return 0;

endfunction

// All on, All off and Refresh all of the War Bands tab.
function TLM_AllBands( tlm_button )

	var tlm_ids := TLB_Ids();
	foreach tlm_id in tlm_ids
		case( tlm_button )
			TLM_BTN_ALL_ON:		TLN_DoOn( tlm_id );
			TLM_BTN_ALL_OFF:	TLN_DoOff( tlm_id );
			TLM_BTN_ALL_NEW:	TLN_DoRefresh( tlm_id );
		endcase
	endforeach
	case( tlm_button )
		TLM_BTN_ALL_ON:		return "Every band is on.";
		TLM_BTN_ALL_OFF:	return "Every band is off.";
	endcase
	return "Every band that is on starts again at home with new members.";

endfunction

// A button in the row of a town. Returns the line for the window.
function TLM_RowButton( who, tlm_ids, tlm_button, byref tlm_answer )

	var tlm_no := tlm_button % 1000;
	var tlm_kind := tlm_button - tlm_no;
	if( tlm_no < 1 or tlm_no > tlm_ids.size() )
		return "";
	endif
	var tlm_id := tlm_ids[tlm_no];
	var tlm_town := TL_LoadTown( tlm_id );
	if( !tlm_town )
		return "That town is no longer in towns.cfg.";
	endif

	// a number that was typed counts for Turn on and Refresh too, so nobody has to press Set first
	if( tlm_kind == TLM_BTN_ON or tlm_kind == TLM_BTN_REFRESH )
		var tlm_text := TLM_Typed( tlm_answer, tlm_no );
		if( tlm_text != "" and tlm_text != CStr( tlm_town.people ) )
			if( !TLM_GoodNumber( tlm_text ) )
				return TLM_DoSize( tlm_id, tlm_text );		// says what is wrong with it
			endif
			TLM_DoSize( tlm_id, tlm_text );
		endif
	endif

	case( tlm_kind )
		TLM_BTN_SET:		return TLM_DoSize( tlm_id, TLM_Typed( tlm_answer, tlm_no ) );
		TLM_BTN_DEFAULT:	return TLM_DoSize( tlm_id, "default" );
		TLM_BTN_ON:		return TLM_DoOn( tlm_id );
		TLM_BTN_OFF:		return TLM_DoOff( tlm_id );
		TLM_BTN_REFRESH:	return TLM_DoRefresh( tlm_id );
		TLM_BTN_GO:		return TLM_DoGo( who, tlm_id );
	endcase
	return "";

endfunction

// What stands in the typing field of a row. The engine puts the number of the field in front: "10001: 20".
function TLM_Typed( byref tlm_answer, tlm_no )

	var tlm_text := tlm_answer[TLM_FIELD + tlm_no];
	if( TypeOf( tlm_text ) != "String" )
		return "";
	endif
	var tlm_front := Len( CStr( TLM_FIELD + tlm_no ) + ": " );
	if( Len( tlm_text ) <= tlm_front )
		return "";
	endif
	return Trim( SubStr( tlm_text, tlm_front + 1, Len( tlm_text ) - tlm_front ) );

endfunction

function TLM_Show( who, tlm_ids, byref tlm_page, tlm_note )

	var tlm_pages := CInt( ( tlm_ids.size() + TLM_PER_PAGE - 1 ) / TLM_PER_PAGE );
	if( tlm_pages < 1 )
		tlm_pages := 1;
	endif
	if( tlm_page > tlm_pages )
		tlm_page := tlm_pages;
	elseif( tlm_page < 1 )
		tlm_page := 1;
	endif
	var tlm_first := ( tlm_page - 1 ) * TLM_PER_PAGE + 1;
	var tlm_last := tlm_page * TLM_PER_PAGE;
	if( tlm_last > tlm_ids.size() )
		tlm_last := tlm_ids.size();
	endif

	var tlm_height := 250 + ( tlm_last - tlm_first + 1 ) * TLM_ROW;
	var tlm_gump := struct{ layout := array{}, data := array{} };
	TLM_Frame( tlm_gump, tlm_height, 0, tlm_note );

	TLM_Write( tlm_gump, 24, 98, 140, TLM_HUE_NOTE, "Town" );
	TLM_Write( tlm_gump, 172, 98, 40, TLM_HUE_NOTE, "State" );
	TLM_Write( tlm_gump, 222, 98, 70, TLM_HUE_NOTE, "In town" );
	TLM_Write( tlm_gump, 300, 98, 150, TLM_HUE_NOTE, "Number (1 to " + TLC_MOST + ")" );

	var tlm_y := 124;
	var tlm_no;
	for( tlm_no := tlm_first; tlm_no <= tlm_last; tlm_no := tlm_no + 1 )
		TLM_ShowTown( tlm_gump, tlm_y, tlm_no, tlm_ids[tlm_no] );
		tlm_y := tlm_y + TLM_ROW;
	endfor

	TLM_ShowShady( tlm_gump, tlm_y + 8 );

	var tlm_foot := tlm_height - 36;
	if( tlm_pages > 1 )
		TLM_Write( tlm_gump, CInt( TLM_WIDTH / 2 ) - 40, tlm_foot, 120, TLM_HUE_TEXT, "Page " + tlm_page + " of " + tlm_pages );
		if( tlm_page > 1 )
			TLM_Press( tlm_gump, 24, tlm_foot, TLM_BTN_BACK, "Back" );
		endif
		if( tlm_page < tlm_pages )
			TLM_Press( tlm_gump, TLM_WIDTH - 80, tlm_foot, TLM_BTN_NEXT, "Next" );
		endif
	endif
	return SendDialogGump( who, tlm_gump.layout, tlm_gump.data, 60, 60 );

endfunction

// 2026-12-27: what both tabs have: the background, the tabs, the buttons for all of them and the note.
function TLM_Frame( byref tlm_gump, tlm_height, tlm_bands, tlm_note )

	tlm_gump.layout.append( "page 0" );
	tlm_gump.layout.append( "resizepic 0 0 9270 " + TLM_WIDTH + " " + tlm_height );
	TLM_Write( tlm_gump, 24, 16, 120, TLM_HUE_LIVE, "Town life" );
	TLM_Tab( tlm_gump, 172, TLM_BTN_FOLK, "Townsfolk", !tlm_bands );
	TLM_Tab( tlm_gump, 292, TLM_BTN_BANDS, "War Bands", tlm_bands );
	TLM_Press( tlm_gump, 24, 44, TLM_BTN_LOOK, "Look again" );
	TLM_Press( tlm_gump, 134, 44, TLM_BTN_ALL_ON, "All on" );
	TLM_Press( tlm_gump, 214, 44, TLM_BTN_ALL_OFF, "All off" );
	TLM_Press( tlm_gump, 294, 44, TLM_BTN_ALL_NEW, "Refresh all" );
	TLM_Press( tlm_gump, 404, 44, TLM_BTN_FILES, "Read the config files again" );
	if( tlm_note != "" )
		TLM_Write( tlm_gump, 24, 70, TLM_WIDTH - 48, TLM_HUE_GOLD, tlm_note );
	endif

endfunction

// The open tab is only its name, in gold.
function TLM_Tab( byref tlm_gump, tlm_x, tlm_button, tlm_label, tlm_shown )

	if( tlm_shown )
		TLM_Write( tlm_gump, tlm_x + 18, 16, 100, TLM_HUE_GOLD, tlm_label );
	else
		TLM_Press( tlm_gump, tlm_x, 16, tlm_button, tlm_label );
	endif

endfunction

function TLM_ShowBands( who, tlm_note )

	var tlm_ids := TLB_Ids();
	var tlm_gump := struct{ layout := array{}, data := array{} };
	TLM_Frame( tlm_gump, 190 + tlm_ids.size() * TLN_ROW, 1, tlm_note );
	TLM_Write( tlm_gump, 24, 98, 140, TLM_HUE_NOTE, "Band" );
	TLM_Write( tlm_gump, 172, 98, 40, TLM_HUE_NOTE, "State" );
	var tlm_y := TLN_ShowRows( tlm_gump, 124 );
	TLM_Write( tlm_gump, 24, tlm_y + 4, TLM_WIDTH - 48, TLM_HUE_NOTE, "They march to a camp, fight there and come home. Look again shows how far they are." );
	return SendDialogGump( who, tlm_gump.layout, tlm_gump.data, 60, 60 );

endfunction

// The Shady Vendor belongs to no town: his own row under them.
function TLM_ShowShady( byref tlm_gump, tlm_y )

	var tlm_state := TLS_State();
	TLM_Write( tlm_gump, 24, tlm_y, 140, TLM_HUE_GOLD, "Shady Vendor" );
	if( tlm_state.active )
		TLM_Write( tlm_gump, 172, tlm_y, 40, TLM_HUE_LIVE, "on" );
		TLM_Press( tlm_gump, 222, tlm_y, TLM_BTN_SHADY_PLACE, "Next place" );
		TLM_Press( tlm_gump, 322, tlm_y, TLM_BTN_SHADY_MAP, "Next map" );
		TLM_Press( tlm_gump, 482, tlm_y, TLM_BTN_SHADY_OFF, "Turn off" );
		TLM_Press( tlm_gump, 640, tlm_y, TLM_BTN_SHADY_GO, "Go" );
		TLM_Write( tlm_gump, 24, tlm_y + 22, TLM_WIDTH - 48, TLM_HUE_NOTE, TLM_ShadyWhere() );
	else
		TLM_Write( tlm_gump, 172, tlm_y, 40, TLM_HUE_NOTE, "off" );
		TLM_Press( tlm_gump, 482, tlm_y, TLM_BTN_SHADY_ON, "Turn on" );
		TLM_Write( tlm_gump, 24, tlm_y + 22, TLM_WIDTH - 48, TLM_HUE_NOTE, "One in the whole world, in dark places far from any city." );
	endif

endfunction

function TLM_ShowTown( byref tlm_gump, tlm_y, tlm_no, tlm_id )

	var tlm_town := TL_LoadTown( tlm_id );
	var tlm_people := TL_Adventurers( tlm_town );
	var tlm_state := "off";
	var tlm_hue := TLM_HUE_NOTE;
	if( TL_IsOn( tlm_id ) )
		tlm_state := "on";
		tlm_hue := TLM_HUE_LIVE;
	endif
	TLM_Write( tlm_gump, 24, tlm_y, 140, TLM_HUE_GOLD, tlm_town.name );
	TLM_Write( tlm_gump, 172, tlm_y, 40, tlm_hue, tlm_state );
	TLM_Write( tlm_gump, 222, tlm_y, 70, tlm_hue, tlm_people.size() + " of " + tlm_town.people );

	tlm_gump.layout.append( "resizepic 300 " + ( tlm_y - 2 ) + " 9350 40 24" );
	tlm_gump.data.append( CStr( tlm_town.people ) );
	tlm_gump.layout.append( "textentrylimited 306 " + tlm_y + " 30 20 0 " + ( TLM_FIELD + tlm_no ) + " " + ( tlm_gump.data.size() - 1 ) + " 3" );
	TLM_Press( tlm_gump, 350, tlm_y, TLM_BTN_SET + tlm_no, "Set" );
	TLM_Press( tlm_gump, 402, tlm_y, TLM_BTN_DEFAULT + tlm_no, "Default" );
	if( tlm_state == "on" )
		TLM_Press( tlm_gump, 482, tlm_y, TLM_BTN_OFF + tlm_no, "Turn off" );
	else
		TLM_Press( tlm_gump, 482, tlm_y, TLM_BTN_ON + tlm_no, "Turn on" );
	endif
	TLM_Press( tlm_gump, 564, tlm_y, TLM_BTN_REFRESH + tlm_no, "Refresh" );
	TLM_Press( tlm_gump, 640, tlm_y, TLM_BTN_GO + tlm_no, "Go" );

endfunction

function TLM_Write( byref tlm_gump, tlm_x, tlm_y, tlm_wide, tlm_hue, tlm_text )

	tlm_gump.data.append( CStr( tlm_text ) );
	tlm_gump.layout.append( "croppedtext " + tlm_x + " " + tlm_y + " " + tlm_wide + " 20 " + tlm_hue + " " + ( tlm_gump.data.size() - 1 ) );

endfunction

function TLM_Press( byref tlm_gump, tlm_x, tlm_y, tlm_button, tlm_label )

	tlm_gump.layout.append( "button " + tlm_x + " " + ( tlm_y + 3 ) + " 2117 2118 1 0 " + tlm_button );
	TLM_Write( tlm_gump, tlm_x + 18, tlm_y, 200, TLM_HUE_TEXT, tlm_label );

endfunction
