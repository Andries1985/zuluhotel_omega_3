// 2026-12-23: the parts the key ring window (keyRing/use) and the .showkeyring window have in common.
use uo;
use os;

include ":mdgumps:requestGump";
include ":itemutils:itemUtil";

function RenameKeyRing( byref mobile, byref keyring )
	var new_name := RequestGump( mobile, "Enter a name for this keyring", "Maximum length is 20 characters.", keyring.desc, CANCEL_BTN_ON );
	var name_len := Len( new_name );

	if( !new_name )
		SendSysMessage( mobile, "Canceled.", 0x3, 0x32 );
		return 0;
	elseif( name_len > 20 )
		SendSysMessage( mobile, "That name is too long.", 0x3, 0x22 );
		return 0;
	elseif( name_len < 1 )
		SendSysMessage( mobile, "That name is too short.", 0x3, 0x22 );
		return 0;
	elseif( new_name )
		SetName( keyring, new_name );
		return 1;
	endif
endfunction

function RemoveKey( byref mobile, byref keyring, byref key )
	if( key.container == keyring )
		MoveItemToContainer( key, mobile.backpack );
		keyring.UpdateGraphicID();
		return 1;
	else
		SendSysMessage( mobile, "That key does not appear to be on the keyring.", 0x3, 0x22 );
		return 0;
	endif
endfunction
