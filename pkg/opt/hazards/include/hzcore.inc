// hzcore.inc -- the hazard spots (2026-12-27): settings, the list of all spots, placing and finding them.
// Each spot is one item with the CProps HZ_Kind, HZ_Percent, HZ_Range, HZ_Seconds, HZ_Name, HZ_OffUntil.
use uo;
use os;
use basic;
use cfgfile;

const HZ_OBJ        := 0x30510;
const HZ_PROP_LIST  := "HZ_Spots";		// global: the serials of all spots
const HZ_PROP_OFF   := "HZ_Off";		// global: the whole system is off

function HZ_Kinds()

	return array{ "rocks", "steam", "gas", "fire", "lightning" };

endfunction

function HZ_Setting( hz_name, hz_fallback )

	var hz_elem := FindConfigElem( ReadConfigFile( ":hazards:settings" ), "Settings" );
	var hz_value := GetConfigInt( hz_elem, hz_name );
	if( hz_value == error )
		return hz_fallback;
	endif
	return CInt( hz_value );

endfunction

function HZ_Clamp( hz_value, hz_low, hz_high )

	if( hz_value < hz_low )
		return hz_low;
	elseif( hz_value > hz_high )
		return hz_high;
	endif
	return hz_value;

endfunction

// A number of a spot, or the standard one.
function HZ_Number( hz_item, hz_prop, hz_setting_v, hz_fallback, hz_low, hz_high )

	var hz_value := GetObjProperty( hz_item, hz_prop );
	if( hz_value == error )
		hz_value := HZ_Setting( hz_setting_v, hz_fallback );
	endif
	return HZ_Clamp( CInt( hz_value ), hz_low, hz_high );

endfunction

function HZ_Percent( hz_item )

	return HZ_Number( hz_item, "HZ_Percent", "Percent", 12, 1, HZ_Setting( "MaxPercent", 30 ) );

endfunction

function HZ_Range( hz_item )

	return HZ_Number( hz_item, "HZ_Range", "Range", 1, 1, 4 );

endfunction

function HZ_Seconds( hz_item )

	return HZ_Number( hz_item, "HZ_Seconds", "Seconds", 20, 5, 3600 );

endfunction

function HZ_Kind( hz_item )

	var hz_kind_v := GetObjProperty( hz_item, "HZ_Kind" );
	if( hz_kind_v == error )
		return "rocks";
	endif
	return CStr( hz_kind_v );

endfunction

function HZ_SystemOn()

	return GetGlobalProperty( HZ_PROP_OFF ) ? 0 : 1;

endfunction

function HZ_IsOff( hz_item )

	var hz_until := GetObjProperty( hz_item, "HZ_OffUntil" );
	if( hz_until == error )
		return 0;
	endif
	return ( ReadGameClock() < CInt( hz_until ) ) ? 1 : 0;

endfunction

function HZ_Register( hz_item )

	set_critical( 1 );
	var hz_list := GetGlobalProperty( HZ_PROP_LIST );
	if( !hz_list )
		hz_list := array{};
	endif
	var hz_known := 0;
	foreach hz_serial in hz_list
		if( hz_serial == hz_item.serial )
			hz_known := 1;
		endif
	endforeach
	if( !hz_known )
		hz_list.append( hz_item.serial );
		SetGlobalProperty( HZ_PROP_LIST, hz_list );
	endif
	set_critical( 0 );
	return 1;

endfunction

// All spots that still exist. Destroyed ones drop out of the list here.
function HZ_All()

	set_critical( 1 );
	var hz_list := GetGlobalProperty( HZ_PROP_LIST );
	var hz_items := array{}, hz_alive := array{};
	if( hz_list )
		foreach hz_serial in hz_list
			var hz_item := SystemFindObjectBySerial( hz_serial );
			if( hz_item )
				hz_items.append( hz_item );
				hz_alive.append( hz_serial );
			endif
		endforeach
		if( hz_alive.size() != hz_list.size() )
			SetGlobalProperty( HZ_PROP_LIST, hz_alive );
		endif
	endif
	set_critical( 0 );
	return hz_items;

endfunction

function HZ_Place( hz_x, hz_y, hz_z, hz_realm, hz_kind_v, hz_percent_v, hz_range_v, hz_seconds_v, hz_name )

	var hz_item := CreateItemAtLocation( hz_x, hz_y, hz_z, HZ_OBJ, 1, hz_realm );
	if( !hz_item )
		return 0;
	endif
	hz_item.movable := 0;
	hz_item.invisible := 1;
	hz_item.decayat := 0;
	hz_item.name := "hazard spot: " + hz_kind_v;
	SetObjProperty( hz_item, "HZ_Kind", hz_kind_v );
	SetObjProperty( hz_item, "HZ_Percent", hz_percent_v );
	SetObjProperty( hz_item, "HZ_Range", hz_range_v );
	SetObjProperty( hz_item, "HZ_Seconds", hz_seconds_v );
	if( hz_name != "" )
		SetObjProperty( hz_item, "HZ_Name", hz_name );
	endif
	HZ_Register( hz_item );
	return hz_item;

endfunction

// The closest spot within hz_reach tiles, or 0.
function HZ_Nearest( hz_x, hz_y, hz_realm, hz_reach )

	var hz_best := 0, hz_far := hz_reach + 1;
	var hz_near := ListItemsNearLocationOfType( hz_x, hz_y, LIST_IGNORE_Z, hz_reach, HZ_OBJ, hz_realm );
	foreach hz_item in hz_near
		var hz_gap := CoordinateDistance( hz_x, hz_y, hz_item.x, hz_item.y );
		if( hz_gap < hz_far )
			hz_best := hz_item;
			hz_far := hz_gap;
		endif
	endforeach
	return hz_best;

endfunction
