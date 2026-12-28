// hzwindow.inc -- the small window of one hazard spot (2026-12-27). It has typing fields, so a right click may
// answer as button 1: button 1 is never used.
use uo;
use os;
use basic;

include ":mdgumps:gumps";
include ":mdgumps:gumps_ex";
include ":hazards:include/hzcore";

const HZB_SAVE   := 10;
const HZB_REMOVE := 12;
const HZB_TEST   := 13;
const HZB_WAKE   := 14;
const HZB_KIND   := 20;	// + the number of the kind

const HZF_PERCENT := 101;
const HZF_RANGE   := 102;
const HZF_SECONDS := 103;

// What was typed in a field, "" when the answer has none.
function HZ_Typed( byref hz_answer, hz_field_v )

	var hz_text := hz_answer[hz_field_v];
	if( TypeOf( hz_text ) != "String" )
		return "";
	endif
	var hz_front := Len( CStr( hz_field_v ) + ": " );
	if( Len( hz_text ) <= hz_front )
		return "";
	endif
	return Trim( SubStr( hz_text, hz_front + 1, Len( hz_text ) - hz_front ) );

endfunction

function HZ_Field( byref hz_gump, hz_y, hz_label, hz_field_v, hz_value )

	GFTextLine( hz_gump, 24, hz_y, 1152, hz_label );
	GFResizePic( hz_gump, 196, hz_y - 2, 9350, 70, 24 );
	GFTextEntry( hz_gump, 200, hz_y, 60, 20, 0, CStr( hz_value ), hz_field_v );

endfunction

function HZ_Button( byref hz_gump, hz_x, hz_y, hz_value, hz_label, hz_hue )

	GFAddButton( hz_gump, hz_x, hz_y + 3, 2117, 2118, GF_CLOSE_BTN, hz_value );
	GFTextLine( hz_gump, hz_x + 18, hz_y, hz_hue, hz_label );

endfunction

function HZ_Window( who, hz_item )

	while( who and hz_item )
		var hz_gump := GFCreateGump( 80, 60, 320, 360 );
		GFPage( hz_gump, 0 );
		GFResizePic( hz_gump, 0, 0, 9270, 320, 360 );
		GFTextLine( hz_gump, 24, 18, 53, "Hazard spot " + hz_item.x + " " + hz_item.y + " " + hz_item.z );

		var hz_kind_v := HZ_Kind( hz_item );
		var hz_kinds_v := HZ_Kinds();
		var hz_y := 48;
		foreach hz_name in hz_kinds_v
			HZ_Button( hz_gump, 24, hz_y, HZB_KIND + _hz_name_iter, hz_name, ( hz_name == hz_kind_v ) ? 68 : 1152 );
			hz_y := hz_y + 22;
		endforeach

		HZ_Field( hz_gump, 170, "Percent of health", HZF_PERCENT, HZ_Percent( hz_item ) );
		HZ_Field( hz_gump, 198, "Range in tiles (1-4)", HZF_RANGE, HZ_Range( hz_item ) );
		HZ_Field( hz_gump, 226, "Seconds between", HZF_SECONDS, HZ_Seconds( hz_item ) );

		HZ_Button( hz_gump, 24, 262, HZB_SAVE, "Save", 1152 );
		HZ_Button( hz_gump, 170, 262, HZB_TEST, "Go off now", 1152 );
		HZ_Button( hz_gump, 24, 288, HZB_REMOVE, "Remove", 33 );
		if( HZ_IsOff( hz_item ) )
			HZ_Button( hz_gump, 170, 288, HZB_WAKE, "Switched off: wake", 33 );
		endif
		if( !HZ_SystemOn() )
			GFTextLine( hz_gump, 24, 320, 33, "All hazards are off (.hazards)." );
		endif

		var hz_answer := GFSendGump( who, hz_gump );
		var hz_button_v := CInt( hz_answer[0] );
		if( hz_button_v < HZB_SAVE or !hz_item )
			return 0;
		endif

		if( hz_button_v == HZB_REMOVE )
			DestroyItem( hz_item );
			SendSysMessage( who, "The hazard spot is gone." );
			return 1;
		endif

		// every other button keeps what was typed
		var hz_typed_v := HZ_Typed( hz_answer, HZF_PERCENT );
		if( hz_typed_v != "" )
			SetObjProperty( hz_item, "HZ_Percent", HZ_Clamp( CInt( hz_typed_v ), 1, HZ_Setting( "MaxPercent", 30 ) ) );
		endif
		hz_typed_v := HZ_Typed( hz_answer, HZF_RANGE );
		if( hz_typed_v != "" )
			SetObjProperty( hz_item, "HZ_Range", HZ_Clamp( CInt( hz_typed_v ), 1, 4 ) );
		endif
		hz_typed_v := HZ_Typed( hz_answer, HZF_SECONDS );
		if( hz_typed_v != "" )
			SetObjProperty( hz_item, "HZ_Seconds", HZ_Clamp( CInt( hz_typed_v ), 5, 3600 ) );
		endif

		if( hz_button_v > HZB_KIND and hz_button_v <= HZB_KIND + hz_kinds_v.size() )
			hz_kind_v := hz_kinds_v[hz_button_v - HZB_KIND];
			SetObjProperty( hz_item, "HZ_Kind", hz_kind_v );
			hz_item.name := "hazard spot: " + hz_kind_v;
		elseif( hz_button_v == HZB_WAKE )
			EraseObjProperty( hz_item, "HZ_OffUntil" );
		elseif( hz_button_v == HZB_TEST )
			Start_Script( ":hazards:setoff", hz_item );
		endif
	endwhile
	return 1;

endfunction
