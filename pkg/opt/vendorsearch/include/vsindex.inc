// vsindex.inc -- 2026-12-27: the list behind the vendor search board. One datafile element per player vendor with what
// it sells, so a search never has to read the vendors. playermerchant.src calls VS_VendorChanged after its stock changes
// and VS_VendorGone when it closes; board.src asks again when it shows a result.
use uo;
use os;
use basic;
use datafile;
use storage;
use polsys;

include "include/housevendors";
include "include/myutil";	// ListRootItemsInContainer

const VS_DF           := ":vendorsearch:goods";
const VS_STOCK_AREA   := "Merchant Storage";	// the player vendors' stock (playermerchant.src)
const VS_BAN_SIGN     := 0x1E5E;				// a vendor this close to one does not sell (CanSellAtThisLocation)
const VS_PROP_HIDDEN  := "VS_hidden";			// on the vendor: the owner keeps it out of the search

function VS_OpenFile()

	var vs_file := OpenDataFile( VS_DF );
	if( !vs_file )
		CreateDataFile( VS_DF, DF_KEYTYPE_STRING );
		vs_file := OpenDataFile( VS_DF );
	endif
	return vs_file;

endfunction

function VS_VendorGone( vs_serial )

	var vs_file := VS_OpenFile();
	if( !vs_file )
		return 0;
	endif
	var vs_key := CStr( CInt( vs_serial ) );
	if( vs_file.FindElement( vs_key ) )
		vs_file.DeleteElement( vs_key );
	endif
	UnloadDataFile( VS_DF );
	return 1;

endfunction

// The stock box of a vendor, or 0. Looked up each time: the vendor swaps it when a price changes.
function VS_StockBox( vs_vendor )

	var vs_area := FindStorageArea( VS_STOCK_AREA );
	if( !vs_area )
		return 0;
	endif
	var vs_box := FindRootItemInStorageArea( vs_area, vs_vendor.serial + " FS" );
	if( !vs_box )
		return 0;
	endif
	return vs_box;

endfunction

// The item's own kind name, without the plural marks, so "ingot" finds a stack with another name on it.
function VS_PlainName( vs_objtype )

	var vs_desc := GetItemDescriptor( vs_objtype );
	if( !vs_desc )
		return "";
	endif
	var vs_text := "";
	if( vs_desc.Desc )
		vs_text := CStr( FormatItemDescription( CStr( vs_desc.Desc ), 1 ) );
	endif
	if( vs_desc.Name )
		vs_text := vs_text + " " + CStr( vs_desc.Name );
	endif
	return vs_text;

endfunction

// Reads the vendor's stock again and writes its element. A vendor with nothing to sell has no element.
function VS_VendorChanged( vs_vendor )

	if( !vs_vendor )
		return 0;
	endif
	var vs_owner := CInt( GetObjProperty( vs_vendor, "master" ) );
	var vs_box := VS_StockBox( vs_vendor );
	var vs_goods := array{};
	var vs_blob := "";
	if( vs_owner and vs_box )
		foreach vs_thing in ( ListRootItemsInContainer( vs_box ) )
			var vs_price := CInt( vs_thing.sellprice );
			if( vs_price > 0 )
				var vs_shown := CStr( vs_thing.desc );
				var vs_plain := VS_PlainName( vs_thing.objtype );
				vs_goods.append( array{ vs_thing.serial, vs_shown, vs_plain, vs_thing.objtype, vs_thing.color, CInt( vs_thing.amount ), vs_price } );
				vs_blob := vs_blob + Lower( vs_shown + " " + vs_plain ) + "|";
			endif
		endforeach
	endif
	if( !vs_goods.size() )
		return VS_VendorGone( vs_vendor.serial );
	endif

	var vs_file := VS_OpenFile();
	if( !vs_file )
		return 0;
	endif
	var vs_key := CStr( vs_vendor.serial );
	var vs_elem := vs_file.FindElement( vs_key );
	if( !vs_elem )
		vs_elem := vs_file.CreateElement( vs_key );
	endif
	if( vs_elem )
		var vs_signs := ListItemsNearLocationOfType( vs_vendor.x, vs_vendor.y, vs_vendor.z, 20, VS_BAN_SIGN, vs_vendor.realm );
		var vs_closed := 0;
		if( vs_signs.size() )
			vs_closed := 1;
		endif
		vs_elem.SetProp( "name", CStr( vs_vendor.name ) );
		vs_elem.SetProp( "owner", vs_owner );
		vs_elem.SetProp( "ownername", CStr( GetObjProperty( vs_vendor, "mn" ) ) );
		vs_elem.SetProp( "realm", vs_vendor.realm );
		vs_elem.SetProp( "x", vs_vendor.x );
		vs_elem.SetProp( "y", vs_vendor.y );
		vs_elem.SetProp( "z", vs_vendor.z );
		vs_elem.SetProp( "hidden", CInt( GetObjProperty( vs_vendor, VS_PROP_HIDDEN ) ) );
		vs_elem.SetProp( "closed", vs_closed );
		vs_elem.SetProp( "stamp", CInt( POLCORE().systime ) );
		vs_elem.SetProp( "goods", vs_goods );
		vs_elem.SetProp( "blob", vs_blob );
	endif
	UnloadDataFile( VS_DF );
	return 1;

endfunction

// The vendor of a serial, or 0 when it is gone or closing.
function VS_FindVendor( vs_serial )

	var vs_vendor := SystemFindObjectBySerial( CInt( vs_serial ) );
	if( !vs_vendor )
		return 0;
	endif
	if( !IsPlayerVendorNpc( vs_vendor ) )
		return 0;
	endif
	if( vs_vendor.dead or GetObjProperty( vs_vendor, "guardkill" ) )
		return 0;
	endif
	return vs_vendor;

endfunction

// Looks again at one listed vendor: read it anew, or drop it from the list.
function VS_Recheck( vs_serial )

	var vs_vendor := VS_FindVendor( vs_serial );
	if( !vs_vendor )
		return VS_VendorGone( vs_serial );
	endif
	return VS_VendorChanged( vs_vendor );

endfunction
