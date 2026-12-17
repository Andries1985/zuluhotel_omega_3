// The guides of the race plaza (config/guides.cfg), and the gate that only one player can see. 2026-12-16.
//
// How the hidden gate works: a real gate stands beside every guide, but it is invisible. The engine runs the
// walk-on script of an invisible item all the same. When a guide opens the gate, the player gets a "#PlazaGate"
// property, and showgate.src sends the picture of the gate to that player alone. walkgate.src only lets
// somebody through who has the property.

use uo;
use os;
use cfgfile;
use polsys;

include ":raceplaza:raceplaza";

const PLAZA_GATE_OBJTYPE := 0x4000E0;
const PLAZA_RPGATE_OBJTYPE := 0x4000E1;
const PLAZA_GATE_GRAPHIC := 0x0F6C;
const PLAZA_GATE_SECONDS := 120;	// how long an opened gate stays
const PLAZA_HOME_REALM := "britannia_alt";
const PLAZA_PKT_SHOW_ITEM := 0xF3;	// packet that draws an item in the world, 26 bytes
const PLAZA_PKT_REMOVE := 0x1D;		// packet that takes it away again, 5 bytes

function PLAZA_GuideIds()

	return array{ "nagash", "vexnik", "hrokk", "ilarion", "sethriel", "morlub", "halvra", "rowan" };

endfunction

function PLAZA_GuideElem( guide_id )

	return FindConfigElem( ReadConfigFile( ":raceplaza:guides" ), guide_id );

endfunction

// "137 3757 0" from the config as numbers.
function PLAZA_Place( guide_elem, field )

	var place_words := SplitWords( GetConfigString( guide_elem, field ) );
	return struct{ "x" := CInt( place_words[1] ), "y" := CInt( place_words[2] ), "z" := CInt( place_words[3] ) };

endfunction

// The gate this player may use right now, or 0.
function PLAZA_GateState( who )

	var gate_state := GetObjProperty( who, "#PlazaGate" );
	if( !gate_state )
		return 0;
	endif
	if( CInt( gate_state.ends ) < ReadGameClock() )
		return 0;
	endif
	return gate_state;

endfunction

function PLAZA_OpenGate( who, guide_id )

	var gate_ends := ReadGameClock() + PLAZA_GATE_SECONDS;
	SetObjProperty( who, "#PlazaGate", struct{ "guide" := guide_id, "ends" := gate_ends } );
	Start_Script( ":raceplaza:showgate", array{ who, guide_id, gate_ends } );

endfunction

function PLAZA_CloseGate( who )

	EraseObjProperty( who, "#PlazaGate" );

endfunction

function PLAZA_FindGate( guide_elem, guide_id )

	var gate_place := PLAZA_Place( guide_elem, "Gate" );
	var gate_list := ListItemsNearLocationOfType( gate_place.x, gate_place.y, gate_place.z, 1, PLAZA_GATE_OBJTYPE, PLAZA_REALM );
	foreach gate_item in gate_list
		if( GetObjProperty( gate_item, "PlazaGuide" ) == guide_id )
			return gate_item;
		endif
	endforeach
	return 0;

endfunction

function PLAZA_DrawGate( who, gate_item )

	var show_pkt := CreatePacket( PLAZA_PKT_SHOW_ITEM, 26 );
	show_pkt.SetInt16( 1, 1 );
	show_pkt.SetInt8( 3, 0 );			// an item
	show_pkt.SetInt32( 4, gate_item.serial );
	show_pkt.SetInt16( 8, PLAZA_GATE_GRAPHIC );
	show_pkt.SetInt8( 10, 0 );
	show_pkt.SetInt16( 11, 1 );			// amount, twice
	show_pkt.SetInt16( 13, 1 );
	show_pkt.SetInt16( 15, gate_item.x );
	show_pkt.SetInt16( 17, gate_item.y );
	show_pkt.SetInt8( 19, gate_item.z );
	show_pkt.SetInt8( 20, 0 );
	show_pkt.SetInt16( 21, gate_item.color );
	show_pkt.SetInt8( 23, 0 );			// flags: visible, cannot be moved
	show_pkt.SetInt16( 24, 0 );
	show_pkt.SendPacket( who );

endfunction

function PLAZA_HideGate( who, gate_item )

	var hide_pkt := CreatePacket( PLAZA_PKT_REMOVE, 5 );
	hide_pkt.SetInt32( 1, gate_item.serial );
	hide_pkt.SendPacket( who );

endfunction

// The arrow Nagash gives out. The client wants the same number to switch it off again, so it is remembered.
function PLAZA_ArrowTo( who, guide_id )

	PLAZA_ArrowOff( who );
	var arrow_elem := PLAZA_GuideElem( guide_id );
	if( !arrow_elem )
		return 0;
	endif
	var arrow_place := PLAZA_Place( arrow_elem, "Spot" );
	var arrow_id := GetPid();
	SendQuestArrow( who, arrow_place.x, arrow_place.y, arrow_id );
	SetObjProperty( who, "#PlazaArrow", arrow_id );
	SendSysMessage( who, "Follow the arrow to " + GetConfigString( arrow_elem, "Name" ) + ".", 3, 67 );
	return 1;

endfunction

function PLAZA_ArrowOff( who )

	var arrow_old := CInt( GetObjProperty( who, "#PlazaArrow" ) );
	if( arrow_old )
		SendQuestArrow( who, -1, -1, arrow_old );
		EraseObjProperty( who, "#PlazaArrow" );
	endif

endfunction
