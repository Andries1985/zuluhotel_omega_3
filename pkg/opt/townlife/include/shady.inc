// shady.inc -- the Shady Vendor (2026-12-24): one in the whole world, MapHours on one map and never long at one place. This is where he
// is, where he goes next, his shop and his clothes. Used by himself (ai/shadyvendor), the keeper and the .townlife window. Settings and places: config/shady.cfg.

use uo;
use os;
use basic;
use util;
use cfgfile;
use storage;

include ":townlife:townlife";
include ":townlife:looks";

const TLS_TEMPLATE := ":townlife:shadyvendor";	// npcdesc.cfg of this package
const TLS_PROP := "TownLifeShady";	// global property: see TLS_State. Saved, so a restart changes neither his place nor his time
const TLS_AREA := "Town Life";		// storage area with his two boxes
const TLS_BOX := 0x0E75;
const TLS_CITY_MARGIN := 8;		// he stays this many tiles away from a city
const TLS_SMOKE_FX := 0x3728;

// What is known about him:
//   active 1 or 0, serial of the NPC, first (name), gender
//   land, realm, x, y, z, place   the middle of the place he is at; land is the block of config/shady.cfg (2026-12-28: several lands share the Malas map)
//   move_at, map_end        when he goes to another place, and to another map
//   stock_at                when the shop is filled up again
function TLS_State()

	var tls_info := GetGlobalProperty( TLS_PROP );
	if( TypeOf( tls_info ) != "Struct" )
		return struct{ active := 0, serial := 0, first := "", gender := 0, land := "", realm := "", x := 0, y := 0, z := 0, place := "", move_at := 0, map_end := 0, stock_at := 0 };
	endif
	if( !tls_info.exists( "land" ) )	// 2026-12-28: saved before Tokuno and Ter Mur moved: he picks a new place
		return struct{ active := tls_info.active, serial := tls_info.serial, first := tls_info.first, gender := tls_info.gender, land := "", realm := "", x := 0, y := 0, z := 0, place := "", move_at := 0, map_end := 0, stock_at := tls_info.stock_at };
	endif
	return tls_info;

endfunction

function TLS_Save( tls_info )

	return SetGlobalProperty( TLS_PROP, tls_info );

endfunction

function TLS_Elem( tls_block )

	return FindConfigElem( ReadConfigFile( ":townlife:shady" ), tls_block );

endfunction

// A number out of the settings, never under tls_least.
function TLS_Setting( tls_key, tls_least )

	var tls_number := CInt( GetConfigInt( TLS_Elem( "settings" ), tls_key ) );
	if( tls_number < tls_least )
		return tls_least;
	endif
	return tls_number;

endfunction

// The lands in config/shady.cfg.
function TLS_Lands()

	var tls_all := array{};
	var tls_blocks := GetConfigStringKeys( ReadConfigFile( ":townlife:shady" ) );
	foreach tls_block in tls_blocks
		if( Lower( tls_block ) != "settings" )
			tls_all.append( Lower( tls_block ) );
		endif
	endforeach
	return tls_all;

endfunction

function TLS_LandName( tls_land )

	return CStr( GetConfigString( TLS_Elem( tls_land ), "Name" ) );

endfunction

// The realm a land is on: its Realm line, or the land's own name.
function TLS_LandRealm( tls_land )

	var tls_realm := GetConfigString( TLS_Elem( tls_land ), "Realm" );
	if( !tls_realm )
		return tls_land;
	endif
	return CStr( tls_realm );

endfunction

// The NPC, 0 when there is none. After a restart its serial may belong to another one.
function TLS_Find( tls_info )

	var tls_npc := SystemFindObjectBySerial( CInt( tls_info.serial ) );
	if( !tls_npc )
		return 0;
	endif
	if( tls_npc.npctemplate != TLS_TEMPLATE )
		return 0;
	endif
	return tls_npc;

endfunction


// ---- where ----------------------------------------------------------------------------------------------------------------------

// 1 in a region of Type City, and mines are of that type too. The regions of the shard are the one thing this package looks up outside its folder.
function TLS_IsCity( tls_x, tls_y, tls_realm )

	var tls_region := GetRegionNameAtLocation( tls_x, tls_y, tls_realm );
	if( !tls_region )
		return 0;
	endif
	var tls_found := FindConfigElem( ReadConfigFile( "::regions/regions" ), tls_region );
	if( !tls_found )
		return 0;
	endif
	return ( Lower( CStr( tls_found.Type ) ) == "city" );

endfunction

// The same for the spot and all around it, so he turns back before he stands in a gate.
function TLS_NearCity( tls_x, tls_y, tls_realm )

	var tls_dx;
	var tls_dy;
	for( tls_dx := 0 - TLS_CITY_MARGIN; tls_dx <= TLS_CITY_MARGIN; tls_dx := tls_dx + TLS_CITY_MARGIN )
		for( tls_dy := 0 - TLS_CITY_MARGIN; tls_dy <= TLS_CITY_MARGIN; tls_dy := tls_dy + TLS_CITY_MARGIN )
			if( TLS_IsCity( tls_x + tls_dx, tls_y + tls_dy, tls_realm ) )
				return 1;
			endif
		endfor
	endfor
	return 0;

endfunction

// A place of a land that is not tls_not: struct{ x, y, z, name }, 0 when none will do. Not in a city, and no house on it.
function TLS_PickPlace( tls_land, tls_not )

	var tls_realm := TLS_LandRealm( tls_land );
	var tls_lines := GetConfigStringArray( TLS_Elem( tls_land ), "Place" );
	if( TypeOf( tls_lines ) != "Array" )
		return 0;
	endif
	var tls_try;
	for( tls_try := 1; tls_try <= 20; tls_try := tls_try + 1 )
		var tls_parts := SplitWords( TL_AnyOf( tls_lines ), "|" );
		var tls_spot := SplitWords( tls_parts[1] );
		var tls_x := CInt( tls_spot[1] );
		var tls_y := CInt( tls_spot[2] );
		if( tls_parts[2] == tls_not or TLS_NearCity( tls_x, tls_y, tls_realm ) )
			continue;
		endif
		var tls_houses := ListMultisInBox( tls_x - 12, tls_y - 12, -128, tls_x + 12, tls_y + 12, 127, tls_realm );
		if( tls_houses.size() )
			continue;
		endif
		return struct{ x := tls_x, y := tls_y, z := CInt( tls_spot[3] ), name := tls_parts[2] };
	endfor
	return 0;

endfunction

// Writes the next place into tls_info: on the same map, or on another one when his time there is over or tls_new_map is 1. Returns 0 when there is none.
function TLS_NextPlace( byref tls_info, tls_new_map )

	var tls_now := ReadGameClock();
	var tls_land := tls_info.land;
	if( tls_new_map or tls_land == "" or tls_now >= tls_info.map_end )
		var tls_others := array{};
		var tls_all := TLS_Lands();
		foreach tls_one in tls_all
			if( tls_one != tls_info.land )
				tls_others.append( tls_one );
			endif
		endforeach
		if( !tls_others.size() )
			return 0;
		endif
		tls_land := TL_AnyOf( tls_others );
	endif

	var tls_place := TLS_PickPlace( tls_land, tls_info.place );
	if( !tls_place )
		SysLog( "townlife: no place for the Shady Vendor in " + tls_land );
		return 0;
	endif
	if( tls_land != tls_info.land )
		tls_info.map_end := tls_now + TLS_Setting( "MapHours", 1 ) * 3600;
	endif
	tls_info.land := tls_land;
	tls_info.realm := TLS_LandRealm( tls_land );
	tls_info.x := tls_place.x;
	tls_info.y := tls_place.y;
	tls_info.z := tls_place.z;
	tls_info.place := tls_place.name;

	var tls_minutes := SplitWords( CStr( GetConfigString( TLS_Elem( "settings" ), "PlaceMinutes" ) ) );
	var tls_least := CInt( tls_minutes[1] ) * 60;
	var tls_most := CInt( tls_minutes[2] ) * 60;
	if( tls_least < 60 )
		tls_least := 60;
	endif
	if( tls_most < tls_least )
		tls_most := tls_least;
	endif
	tls_info.move_at := tls_now + tls_least + RandomInt( tls_most - tls_least + 1 );
	if( tls_info.map_end - tls_info.move_at < 600 )
		tls_info.move_at := tls_info.map_end;	// not worth another place for less than ten minutes
	endif
	return 1;

endfunction

function TLS_Smoke( tls_npc )

	PlayStationaryEffect( tls_npc.x, tls_npc.y, tls_npc.z, TLS_SMOKE_FX, 10, 10, 0, tls_npc.realm );

endfunction

// Takes him to his next place in a puff of smoke. Returns 1 when he went.
function TLS_Move( tls_npc, tls_new_map := 0 )

	var tls_info := TLS_State();
	var tls_try;
	for( tls_try := 1; tls_try <= 5; tls_try := tls_try + 1 )
		if( !TLS_NextPlace( tls_info, tls_new_map ) )
			return 0;
		endif
		TLS_Smoke( tls_npc );
		if( MoveObjectToLocation( tls_npc, tls_info.x, tls_info.y, tls_info.z, tls_info.realm, MOVEOBJECT_NORMAL ) )
			tls_npc.hidden := 0;
			TLS_Save( tls_info );
			return 1;
		endif
		SysLog( "townlife: the Shady Vendor can't stand at " + tls_info.x + " " + tls_info.y + " " + tls_info.z + " " + tls_info.realm );
		tls_new_map := 0;	// already written down
	endfor
	return 0;

endfunction


// ---- making and removing him ----------------------------------------------------------------------------------------------------

// Makes him at the place he was at, or at the next one. Returns the NPC or 0.
function TLS_Spawn()

	var tls_info := TLS_State();
	var tls_try;
	for( tls_try := 1; tls_try <= 5; tls_try := tls_try + 1 )
		if( tls_try > 1 or tls_info.realm == "" or ReadGameClock() >= tls_info.move_at )
			if( !TLS_NextPlace( tls_info, 0 ) )
				return 0;
			endif
		endif
		var tls_npc := CreateNpcFromTemplate( TLS_TEMPLATE, tls_info.x, tls_info.y, tls_info.z, 0, tls_info.realm );
		if( tls_npc )
			tls_npc.saveonexit := 0;	// the keeper makes him again after a restart
			SetObjProperty( tls_npc, TLC_BORN_PROP, tls_npc.serial );
			tls_info.serial := tls_npc.serial;
			TLS_Save( tls_info );
			return tls_npc;
		endif
		SysLog( "townlife: no Shady Vendor at " + tls_info.x + " " + tls_info.y + " " + tls_info.z + " " + tls_info.realm + ": " + tls_npc.errortext );
	endfor
	return 0;

endfunction

function TLS_Remove( tls_npc )

	TLS_Smoke( tls_npc );
	RevokePrivilege( tls_npc, "invul" );
	return TL_Remove( tls_npc );

endfunction

// Clothes and name. He keeps his name and gender for good.
function TLS_Become( byref tls_npc )

	var tls_info := TLS_State();
	if( tls_info.first == "" )
		tls_info.gender := RandomInt( 2 );
	endif
	TL_Become( tls_npc, "Human", tls_info.gender, "Shady Vendor", array{} );
	if( tls_info.first == "" )
		var tls_names := SplitWords( tls_npc.name );
		tls_info.first := tls_names[1];
		TLS_Save( tls_info );
	endif
	tls_npc.name := tls_info.first + " the Shady Vendor";
	var tls_lines := GetConfigStringArray( TLS_Elem( "settings" ), "Wears" );
	foreach tls_line in tls_lines
		var tls_parts := SplitWords( tls_line );
		TL_Wear( tls_npc, CInt( tls_parts[1] ), CInt( tls_parts[2] ) );
	endforeach

endfunction

// The keeper's look at him, every round: there is one while he is on, none while he is off, and one that hangs is made again.
function TLS_Look()

	var tls_info := TLS_State();
	var tls_npc := TLS_Find( tls_info );
	if( !tls_info.active )
		if( tls_npc )
			TLS_Remove( tls_npc );
		endif
		return 0;
	endif
	if( !tls_npc )
		TLS_Spawn();
	elseif( ReadGameClock() > tls_info.move_at + 900 )
		SysLog( "townlife: the Shady Vendor stopped at " + tls_npc.x + " " + tls_npc.y + " " + tls_npc.realm + ", made again" );
		TLS_Remove( tls_npc );
	endif
	return 1;

endfunction


// ---- the shop -------------------------------------------------------------------------------------------------------------------

// One of his two boxes: "for sale", or "bought", which stays empty (the shop window wants one).
function TLS_ShopBox( tls_name )

	var tls_area := FindStorageArea( TLS_AREA );
	if( !tls_area )
		CreateStorageArea( TLS_AREA );
		tls_area := FindStorageArea( TLS_AREA );
	endif
	var tls_box := FindRootItemInStorageArea( tls_area, "Shady Vendor " + tls_name );
	if( !tls_box )
		tls_box := CreateRootItemInStorageArea( tls_area, "Shady Vendor " + tls_name, TLS_BOX );
	endif
	return tls_box;

endfunction

// Fills the shop up when it is time. What is still there stays.
function TLS_Restock()

	var tls_info := TLS_State();
	if( ReadGameClock() < tls_info.stock_at )
		return 0;
	endif
	tls_info.stock_at := ReadGameClock() + TLS_Setting( "RestockMinutes", 1 ) * 60;
	TLS_Save( tls_info );

	var tls_box := TLS_ShopBox( "for sale" );
	var tls_wanted := dictionary;
	var tls_lines := GetConfigStringArray( TLS_Elem( "settings" ), "Sells" );
	foreach tls_line in tls_lines
		var tls_parts := SplitWords( tls_line );
		tls_wanted[CInt( tls_parts[1] )] := CInt( tls_parts[2] );
	endforeach
	var tls_goods := EnumerateItemsInContainer( tls_box );
	foreach tls_thing in tls_goods
		if( tls_wanted.exists( tls_thing.objtype ) )
			tls_wanted[tls_thing.objtype] := tls_wanted[tls_thing.objtype] - tls_thing.amount;
		else
			DestroyItem( tls_thing );	// no longer in shady.cfg
		endif
	endforeach
	var tls_types := tls_wanted.keys();
	foreach tls_type in tls_types
		if( tls_wanted[tls_type] > 0 )
			var tls_new := CreateItemInInventory( tls_box, tls_type, tls_wanted[tls_type] );
			if( !tls_new )
				SysLog( "townlife: the Shady Vendor can't stock " + Hex( tls_type ) + ": " + tls_new.errortext );
			endif
		endif
	endforeach
	return 1;

endfunction
