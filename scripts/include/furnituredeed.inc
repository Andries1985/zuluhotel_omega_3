// furnituredeed.inc -- turns furniture that was placed from a deed back into that deed (2026-12-15, patch review).
// Used by .redeed and by "release" on the classic, custom and static house signs. Each of them had its own copy, which
// destroyed whatever was stored inside and forgot the maker, quality, name and picture.

use uo;
use os;

// who gets the deed. fd_empty 1: what is stored inside goes into their backpack (.redeed, owners only); 0: refused while
// something is stored inside. Returns the deed, or 0 after telling them why; then nothing has been destroyed.
// The caller gives the lockdown back.
function FurnitureToDeed( who, fd_item, fd_empty )

	var fd_deed_objtype := CInt( GetObjProperty( fd_item, "DeedObjType" ) );
	if( !fd_deed_objtype )
		SendSysMessage( who, "There is no deed for that!", color := 33 );
		return 0;
	endif

	var fd_parts := array{};
	var fd_seen := array{};
	var fd_serials := GetObjProperty( fd_item, "OtherItems" );
	if( TypeOf( fd_serials ) == "Array" )
		foreach fd_serial in fd_serials
			var fd_found := SystemFindObjectBySerial( CInt( fd_serial ) );
			if( fd_found and !( CInt( fd_serial ) in fd_seen ) )
				fd_seen.append( CInt( fd_serial ) );
				fd_parts.append( fd_found );
			endif
		endforeach
	endif
	if( !( fd_item.serial in fd_seen ) )
		fd_parts.append( fd_item );
	endif

	// Somebody else is using a part: it could not be removed, and the deed would be a second copy of it.
	var fd_held := array{};
	foreach fd_part in fd_parts
		if( !ReserveItem( fd_part ) )
			SendSysMessage( who, "Somebody is using that right now.", color := 33 );
			FurnitureLetGo( fd_held );
			return 0;
		endif
		fd_held.append( fd_part );
	endforeach

	foreach fd_part in fd_parts
		if( fd_part.isA( POLCLASS_CONTAINER ) )
			if( !FurnitureEmpty( who, fd_part, fd_empty ) )
				FurnitureLetGo( fd_held );
				return 0;
			endif
		endif
	endforeach

	// From the deed to the last part in one go: a script stopped halfway would leave both.
	set_critical( 1 );
	var fd_deed := CreateItemInBackpack( who, fd_deed_objtype );
	if( !fd_deed )
		set_critical( 0 );
		SendSysMessage( who, "There is not enough room in your backpack for the deed.", color := 33 );
		FurnitureLetGo( fd_held );
		return 0;
	endif

	var fd_color := GetObjProperty( fd_item, "DeedColor" );
	if( fd_color != error )
		fd_deed.color := CInt( fd_color );
	elseif( fd_item.IsCarpet() )
		fd_deed.color := fd_item.color;	// a carpet only shows the colour of its deed
	endif
	foreach fd_prop in ( array{ "BaseName", "DeedName", "CraftedBy", "CraftedWith", "IsExceptional", "IDed" } )
		var fd_value := GetObjProperty( fd_item, fd_prop );
		if( fd_value )
			SetObjProperty( fd_deed, fd_prop, fd_value );
		endif
	endforeach
	if( GetObjProperty( fd_deed, "DeedName" ) )
		SetName( fd_deed, CStr( GetObjProperty( fd_deed, "DeedName" ) ) );
	endif
	// An Anniversary Painting keeps its picture as the south graphic; east is one higher.
	if( fd_item.objtype == 0xAED9 )
		SetObjProperty( fd_deed, "PaintingPicture", fd_item.graphic );
	elseif( fd_item.objtype == 0xAEDA )
		SetObjProperty( fd_deed, "PaintingPicture", fd_item.graphic - 1 );
	endif

	foreach fd_part in fd_parts
		fd_part.movable := 1;
		DestroyItem( fd_part );
	endforeach
	set_critical( 0 );
	return fd_deed;

endfunction

// 1 when nothing is left inside but keys to the thing itself, which go with it.
function FurnitureEmpty( who, fd_box, fd_empty )

	var fd_lock := GetObjProperty( fd_box, "LockID" );
	var fd_contents := EnumerateItemsInContainer( fd_box, ENUMERATE_ROOT_ONLY + ENUMERATE_IGNORE_LOCKED );
	var fd_moved := 0;
	foreach fd_thing in fd_contents
		var fd_own_key := 0;
		if( fd_lock and fd_thing.IsKey() )
			if( GetObjProperty( fd_thing, "LockID" ) == fd_lock )
				fd_own_key := 1;
			endif
		endif
		if( !fd_own_key )
			if( !fd_empty )
				SendSysMessage( who, "There is something inside. Empty it first.", color := 33 );
				return 0;
			endif
			fd_thing.movable := 1;
			if( !MoveItemToContainer( fd_thing, who.backpack, -1, -1, 2 ) )
				SendSysMessage( who, "Your backpack can't hold everything that is inside. Empty it first.", color := 33 );
				return 0;
			endif
			fd_moved := 1;
		endif
	endforeach
	if( fd_moved )
		SendSysMessage( who, "Everything that was inside is now in your backpack.", color := 66 );
	endif
	return 1;

endfunction

function FurnitureLetGo( fd_held )

	foreach fd_part in fd_held
		ReleaseItem( fd_part );
	endforeach

endfunction
