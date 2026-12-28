use uo;
use polsys;

// 2026-12-24: TazUO only forgets a mount that is removed while it is still on the rider. Death moves it to the corpse
// first, so a resurrected player kept the riding pose and speed. This shows a mount on the player again and removes it,
// on that player's own client only; no real item is touched. Without a mount item a serial no item uses stands in.
// Used by chrdeath.src and .clearmount. Never call it on somebody who is really riding.
function ClientForgetMount( who, mount := 0 )

	var mount_serial := 0x7FFFFFF0, mount_graphic := 0x3E9F, mount_color := 0;
	if( mount )
		mount_serial := mount.serial;
		mount_graphic := mount.graphic;
		mount_color := mount.color;
	endif

	var wear := CreatePacket( 0x2E, 15 );
	wear.SetInt32( 1, mount_serial );
	wear.SetInt16( 5, mount_graphic );
	wear.SetInt8( 7, 0 );
	wear.SetInt8( 8, 0x19 );	// the mount layer
	wear.SetInt32( 9, who.serial );
	wear.SetInt16( 13, mount_color );
	wear.SendPacket( who );

	var gone := CreatePacket( 0x1D, 5 );
	gone.SetInt32( 1, mount_serial );
	gone.SendPacket( who );

endfunction
