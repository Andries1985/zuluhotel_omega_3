// hwcore.inc -- the shared parts of Halloween (2026-12-27): settings, the fields, decorations.
use uo;
use os;
use util;
use math;
use basic;
use cfgfile;

include "include/season";

const HW_FIELD_PUMPKIN := 0x30520;
const HW_PUMPKIN       := 0x30521;
const HW_SWEET_FIRST   := 0x30522;
const HW_SWEET_KINDS   := 6;
const HW_DECO_FIRST    := 0x30528;
const HW_DECO_KINDS    := 6;
const HW_BOMB          := 0x3052E;
const HW_ORANGE        := 1259;
const HW_HUE_PROP      := "HW_Hue";

function HW_IsOn()

	return SN_IsOn( "halloween" );

endfunction

function HW_Setting( hw_name, hw_fallback )

	var hw_elem := FindConfigElem( ReadConfigFile( ":halloween:halloween" ), "Settings" );
	var hw_value := GetConfigInt( hw_elem, hw_name );
	if( hw_value == error )
		return hw_fallback;
	endif
	return CInt( hw_value );

endfunction

function HW_Text( hw_name, hw_fallback )

	var hw_elem := FindConfigElem( ReadConfigFile( ":halloween:halloween" ), "Settings" );
	var hw_value := GetConfigString( hw_elem, hw_name );
	if( hw_value == error )
		return hw_fallback;
	endif
	return CStr( hw_value );

endfunction

// The fields, each as { x1, y1, x2, y2 }.
function HW_Fields()

	var hw_list := array{};
	var hw_elem := FindConfigElem( ReadConfigFile( ":halloween:halloween" ), "Fields" );
	var hw_lines := GetConfigStringArray( hw_elem, "Field" );
	foreach hw_line in hw_lines
		var hw_words := SplitWords( CStr( hw_line ) );
		if( hw_words.size() >= 4 )
			hw_list.append( array{ CInt( hw_words[1] ), CInt( hw_words[2] ), CInt( hw_words[3] ), CInt( hw_words[4] ) } );
		endif
	endforeach
	return hw_list;

endfunction

// A random free spot in one of the fields, or 0. struct{ x, y, z }
function HW_FreeSpot( hw_fields_v, hw_realm )

	if( !hw_fields_v.size() )
		return 0;
	endif
	for hw_try := 1 to 40
		var hw_box := hw_fields_v[RandomInt( hw_fields_v.size() ) + 1];
		var hw_x := hw_box[1] + RandomInt( hw_box[3] - hw_box[1] + 1 );
		var hw_y := hw_box[2] + RandomInt( hw_box[4] - hw_box[2] + 1 );
		var hw_floor := GetStandingHeight( hw_x, hw_y, 1, hw_realm );
		if( hw_floor )
			if( !hw_floor.multi and Abs( hw_floor.z ) <= 2 )
				var hw_here := ListItemsAtLocation( hw_x, hw_y, hw_floor.z, hw_realm );
				if( !hw_here.size() )
					return struct{ x := hw_x, y := hw_y, z := hw_floor.z };
				endif
			endif
		endif
	endfor
	return 0;

endfunction

// One decoration, into the pack or, when that is full, at the player's feet.
function HW_GiveDecoration( hw_who )

	var hw_objtype := HW_DECO_FIRST + RandomInt( HW_DECO_KINDS );
	if( !CreateItemInBackpack( hw_who, hw_objtype, 1 ) )
		CreateItemAtLocation( hw_who.x, hw_who.y, hw_who.z, hw_objtype, 1, hw_who.realm );
		SendSysMessage( hw_who, "Your pack is full. A Halloween decoration lies at your feet." );
		return 1;
	endif
	SendSysMessage( hw_who, "You get a Halloween decoration!" );
	return 1;

endfunction

// Hair a trick turned orange gets its own colour back.
function HW_RestoreHair( hw_who )

	var hw_hair := GetEquipmentByLayer( hw_who, 0x0B );
	if( !hw_hair )
		return 0;
	endif
	var hw_old := GetObjProperty( hw_hair, HW_HUE_PROP );
	if( hw_old == error )
		return 0;
	endif
	hw_hair.color := CInt( hw_old );
	EraseObjProperty( hw_hair, HW_HUE_PROP );
	return 1;

endfunction
