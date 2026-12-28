// bandsmenu.inc -- the War Bands tab of the .townlife window (2026-12-27), and what its buttons and .townlife band do.
// Included by include/townlifemenu, which draws the frame and has TLM_Write, TLM_Press and TLM_Time.
// The buttons only write down what is wanted: bandkeeper.src does it within a second or two.

use uo;
use os;
use basic;

include ":townlife:townlife";
include ":townlife:bands";

const TLN_ROW          := 48;		// 2026-12-27: was 58, nine bands have to fit on a screen
const TLN_BTN_ON       := 21000;	// + the number of the band in the list
const TLN_BTN_OFF      := 22000;
const TLN_BTN_SEND     := 23000;
const TLN_BTN_HOME     := 24000;
const TLN_BTN_REFRESH  := 25000;
const TLN_BTN_GO       := 26000;


function TLN_DoOn( tln_id )

	var tln_band := TLB_Load( tln_id );
	if( TLB_IsOn( tln_id ) )
		return "The " + tln_band.name + " is on already.";
	endif
	TLB_SetOn( tln_id, 1 );
	return "The " + tln_band.name + " is on. Its five members arrive in " + tln_band.town + " in a moment.";

endfunction

function TLN_DoOff( tln_id )

	var tln_band := TLB_Load( tln_id );
	TLB_SetOn( tln_id, 0 );
	return "The " + tln_band.name + " is off. Its members leave at once.";

endfunction

function TLN_DoRefresh( tln_id )

	var tln_band := TLB_Load( tln_id );
	if( !TLB_IsOn( tln_id ) )
		return "The " + tln_band.name + " is off.";
	endif
	TLB_Order( tln_id, "refresh" );
	return "The " + tln_band.name + " starts again in " + tln_band.town + " with five new members.";

endfunction

function TLN_DoSend( tln_id )

	var tln_band := TLB_Load( tln_id );
	if( !TLB_IsOn( tln_id ) )
		return "The " + tln_band.name + " is off.";
	endif
	var tln_info := TLB_State( tln_id );
	if( tln_info.phase != "home" and tln_info.phase != "off" )
		return "The " + tln_band.name + " is under way already.";
	endif
	TLB_Order( tln_id, "send" );
	return "The " + tln_band.name + " leaves in about 20 seconds.";

endfunction

function TLN_DoHome( tln_id )

	var tln_band := TLB_Load( tln_id );
	var tln_info := TLB_State( tln_id );
	if( !( tln_info.phase in array{ "call", "out", "fight" } ) )
		return "The " + tln_band.name + " is not under way.";
	endif
	TLB_Order( tln_id, "home" );
	return "The " + tln_band.name + " is called home.";

endfunction

// To the leader, or to where the band stands when it is at home.
function TLN_DoGo( who, tln_id )

	var tln_band := TLB_Load( tln_id );
	var tln_info := TLB_State( tln_id );
	var tln_living := TLB_Living( tln_id, tln_info );
	var tln_x := tln_band.x;
	var tln_y := tln_band.y;
	var tln_z := tln_band.z;
	if( tln_living.size() )
		tln_x := tln_living[1].x;
		tln_y := tln_living[1].y;
		tln_z := tln_living[1].z;
	endif
	if( !MoveObjectToLocation( who, tln_x, tln_y, tln_z, tln_band.realm, MOVEOBJECT_FORCELOCATION ) )
		return "Can't take you to the " + tln_band.name + ".";
	endif
	return "The " + tln_band.name + ": " + TLN_Where( tln_id );

endfunction

function TLN_Where( tln_id )

	var tln_band := TLB_Load( tln_id );
	if( !TLB_IsOn( tln_id ) )
		return "Off. When it is on it stands in " + tln_band.town + " and goes out every " + CInt( tln_band.span / 3600 ) + " hours.";
	endif
	var tln_info := TLB_State( tln_id );
	var tln_living := TLB_Living( tln_id, tln_info );
	var tln_text := tln_living.size() + " of " + TLB_MOST + ", ";
	var tln_place := TLB_PlaceName( tln_info.place );
	case( tln_info.phase )
		"home":
			if( tln_info.stayed )
				return tln_text + "in " + tln_band.town + ". No monsters at any of its camps the last time. Next try in " + TLM_Time( tln_info.next_at ) + ".";
			endif
			return tln_text + "in " + tln_band.town + ". Next trip in " + TLM_Time( tln_info.next_at ) + ".";
		"call":		return tln_text + "about to leave " + tln_band.town + " for the " + tln_place + ".";
		"out":		return tln_text + "on the way to the " + tln_place + ".";
		"fight":	return tln_text + "fighting at the " + tln_place + ".";
		"back":		return tln_text + "on the way home from the " + tln_place + ".";
	endcase
	return "Arrives in a moment.";

endfunction

// A button in the row of a band. Returns the line for the window.
function TLN_RowButton( who, tln_button )

	var tln_ids := TLB_Ids();
	var tln_no := tln_button % 1000;
	if( tln_no < 1 or tln_no > tln_ids.size() )
		return "";
	endif
	var tln_id := tln_ids[tln_no];
	case( tln_button - tln_no )
		TLN_BTN_ON:		return TLN_DoOn( tln_id );
		TLN_BTN_OFF:		return TLN_DoOff( tln_id );
		TLN_BTN_SEND:		return TLN_DoSend( tln_id );
		TLN_BTN_HOME:		return TLN_DoHome( tln_id );
		TLN_BTN_REFRESH:	return TLN_DoRefresh( tln_id );
		TLN_BTN_GO:		return TLN_DoGo( who, tln_id );
	endcase
	return "";

endfunction

function TLN_ShowRows( byref tln_gump, tln_y )

	var tln_ids := TLB_Ids();
	var tln_no;
	for( tln_no := 1; tln_no <= tln_ids.size(); tln_no := tln_no + 1 )
		var tln_id := tln_ids[tln_no];
		var tln_band := TLB_Load( tln_id );
		TLM_Write( tln_gump, 24, tln_y, 140, TLM_HUE_GOLD, tln_band.name );
		if( TLB_IsOn( tln_id ) )
			TLM_Write( tln_gump, 172, tln_y, 40, TLM_HUE_LIVE, "on" );
			TLM_Press( tln_gump, 222, tln_y, TLN_BTN_OFF + tln_no, "Turn off" );
			TLM_Press( tln_gump, 322, tln_y, TLN_BTN_SEND + tln_no, "Send now" );
			TLM_Press( tln_gump, 432, tln_y, TLN_BTN_HOME + tln_no, "Call home" );
			TLM_Press( tln_gump, 542, tln_y, TLN_BTN_REFRESH + tln_no, "Refresh" );
			TLM_Press( tln_gump, 640, tln_y, TLN_BTN_GO + tln_no, "Go" );
		else
			TLM_Write( tln_gump, 172, tln_y, 40, TLM_HUE_NOTE, "off" );
			TLM_Press( tln_gump, 222, tln_y, TLN_BTN_ON + tln_no, "Turn on" );
			TLM_Press( tln_gump, 640, tln_y, TLN_BTN_GO + tln_no, "Go" );
		endif
		TLM_Write( tln_gump, 24, tln_y + 22, 652, TLM_HUE_NOTE, TLN_Where( tln_id ) );
		tln_y := tln_y + TLN_ROW;
	endfor
	return tln_y;

endfunction
