// hwcarve.inc -- a picked pumpkin and a blade make a carved pumpkin light (2026-12-27). No skill needed.
use uo;
use os;
use util;
use basic;
use cfgfile;

include "include/itemutil";
include ":halloween:include/hwcore";

// 1 when this is a weapon that uses the blade script.
function HW_IsBlade( hw_cfg, hw_thing )

	if( !hw_thing )
		return 0;
	endif
	var hw_elem := FindConfigElem( hw_cfg, hw_thing.objtype );
	if( !hw_elem )
		return 0;
	endif
	var hw_script := GetConfigString( hw_elem, "script" );
	if( hw_script == error )
		return 0;
	endif
	return ( Lower( CStr( hw_script ) ) == "::bladed" ) ? 1 : 0;

endfunction

function HW_HasBlade( hw_who )

	var hw_cfg := ReadConfigFile( ":combat:itemdesc" );
	for hw_layer := 1 to 2
		if( HW_IsBlade( hw_cfg, GetEquipmentByLayer( hw_who, hw_layer ) ) )
			return 1;
		endif
	endfor
	var hw_packed := EnumerateItemsInContainer( hw_who.backpack );
	foreach hw_thing in hw_packed
		if( HW_IsBlade( hw_cfg, hw_thing ) )
			return 1;
		endif
	endforeach
	return 0;

endfunction

function HW_Carve( hw_who, hw_item )

	if( !hw_item or hw_item.objtype != HW_PUMPKIN )
		return 0;
	endif
	if( !IsInContainer( hw_who.backpack, hw_item ) )
		SendSysMessage( hw_who, "The pumpkin has to be in your backpack." );
		return 0;
	endif
	if( !ReserveItem( hw_item ) )
		return 0;
	endif
	var hw_lights := array{ 0xA139, 0xA13D, 0xA141, 0xA145, 0xA149, 0xA14D, 0xA151, 0xA155, 0xA159, 0xA161, 0xA396, 0xA39A, 0xA39E };
	// make the light first, so a full pack keeps the pumpkin
	var hw_light := CreateItemInBackpack( hw_who, hw_lights[RandomInt( hw_lights.size() ) + 1], 1 );
	if( !hw_light )
		SendSysMessage( hw_who, "Your pack is full." );
		return 0;
	endif
	if( !SubtractAmount( hw_item, 1 ) )
		DestroyItem( hw_light );
		return 0;
	endif
	hw_light.movable := 1;	// the client data makes these pictures fixed
	PlaySoundEffect( hw_who, 0x3D );
	SendSysMessage( hw_who, "You carve a pumpkin light." );
	return 1;

endfunction
