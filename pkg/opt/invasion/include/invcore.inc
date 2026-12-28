// invcore.inc -- town invasions (2026-12-27): settings, towns, families, what is going on, clearing up.
use uo;
use os;
use basic;
use cfgfile;
use util;

include ":townlife:townlife";

const INVC_WATCH  := ":invasion:militia";
const INVC_MARCH  := ":invasion:ai/march";
const INVC_MARGIN := 30;			// tiles around the box that still count as "in town"
// global properties; the ones with # are gone after a restart
const INVC_NOW    := "#Invasion";		// the struct INV_Begin makes; the director keeps it up to date
const INVC_PID    := "#InvasionPid";		// the director
const INVC_HALT   := "#InvasionStop";		// staff want it to end
const INVC_MOBS   := "#InvasionMobs";		// serials of all it made
const INVC_TIMER  := "InvasionTimer";		// 1 = the weekly timer is on
const INVC_NEXT   := "InvasionNext";		// game clock of the next one
const INVC_LAST   := "InvasionLast";		// the town of the last one
const INVC_SHUT   := "InvasionShut";		// see invshops.inc
const INVC_DAMAGE := "#InvD_";			// + serial of a player: damage on invaders (damages.inc)
const INVC_HEALED := "#InvH_";			// + serial of a player: healing of others (invheal.inc)

function INV_Setting( inv_name, inv_fallback )

	var inv_elem := FindConfigElem( ReadConfigFile( ":invasion:settings" ), "Settings" );
	var inv_value := GetConfigInt( inv_elem, inv_name );
	if( inv_value == error )
		return inv_fallback;
	endif
	return CInt( inv_value );

endfunction

function INV_TownList()

	return GetConfigStringKeys( ReadConfigFile( ":invasion:towns" ) );

endfunction

function INV_FamilyList()

	return GetConfigStringKeys( ReadConfigFile( ":invasion:families" ) );

endfunction

function INV_ReadPoint( inv_text )

	var inv_bits := SplitWords( Trim( inv_text ) );
	return struct{ x := CInt( inv_bits[1] ), y := CInt( inv_bits[2] ), z := CInt( inv_bits[3] ) };

endfunction

// A town, 0 when there is none. entries: array of struct{ name, points }, posts: array of points.
function INV_LoadTown( inv_id )

	var inv_elem := FindConfigElem( ReadConfigFile( ":invasion:towns" ), inv_id );
	if( !inv_elem )
		return 0;
	endif
	var inv_box := SplitWords( Trim( GetConfigString( inv_elem, "Box" ) ) );
	var inv_entries := array{};
	var inv_lines := GetConfigStringArray( inv_elem, "Entry" );
	foreach inv_line in inv_lines
		var inv_parts := SplitWords( inv_line, "|" );
		var inv_points := array{};
		var inv_i;
		for( inv_i := 2; inv_i <= inv_parts.size(); inv_i := inv_i + 1 )
			inv_points.append( INV_ReadPoint( inv_parts[inv_i] ) );
		endfor
		inv_entries.append( struct{ name := Trim( inv_parts[1] ), points := inv_points } );
	endforeach
	var inv_posts := array{};
	inv_lines := GetConfigStringArray( inv_elem, "Post" );
	foreach inv_line in inv_lines
		inv_posts.append( INV_ReadPoint( inv_line ) );
	endforeach
	if( !inv_entries.size() or !inv_posts.size() )
		return 0;
	endif
	return struct{
		id := inv_id,
		name := GetConfigString( inv_elem, "Name" ),
		realm := GetConfigString( inv_elem, "Realm" ),
		x1 := CInt( inv_box[1] ),
		y1 := CInt( inv_box[2] ),
		x2 := CInt( inv_box[3] ),
		y2 := CInt( inv_box[4] ),
		square := INV_ReadPoint( GetConfigString( inv_elem, "Square" ) ),
		people := GetConfigString( inv_elem, "Townlife" ),
		entries := inv_entries,
		posts := inv_posts
	};

endfunction

// Who comes at this strength, 0 when a line is missing.
function INV_LoadFamily( inv_id, inv_strength_v )

	var inv_elem := FindConfigElem( ReadConfigFile( ":invasion:families" ), inv_id );
	if( !inv_elem )
		return 0;
	endif
	var inv_scouts := GetConfigString( inv_elem, "Scouts" + inv_strength_v );
	var inv_force := GetConfigString( inv_elem, "Force" + inv_strength_v );
	var inv_boss := GetConfigString( inv_elem, "Leader" + inv_strength_v );
	if( !inv_scouts or !inv_force or !inv_boss )
		return 0;
	endif
	var inv_cries := GetConfigStringArray( inv_elem, "Cry" );
	if( TypeOf( inv_cries ) != "Array" )
		inv_cries := array{};
	endif
	var inv_name_v := GetConfigString( inv_elem, "Name" );
	var inv_kind := GetConfigString( inv_elem, "SlayType" );	// 2026-12-28: what .invasion lists
	if( !inv_kind )
		inv_kind := inv_name_v;
	endif
	return struct{
		id := inv_id,
		name := inv_name_v,
		kind := inv_kind,
		scouts := SplitWords( Trim( inv_scouts ) ),
		troops := SplitWords( Trim( inv_force ) ),
		boss := Trim( inv_boss ),
		cries := inv_cries
	};

endfunction

function INV_Pick( inv_list )

	if( !inv_list.size() )
		return "";
	endif
	return inv_list[RandomInt( inv_list.size() ) + 1];

endfunction

// The players in or near a town, without staff and the dead.
function INV_PlayersIn( byref inv_town_v )

	var inv_found := array{};
	var inv_online := EnumerateOnlineCharacters();
	foreach inv_who in inv_online
		if( !inv_who.cmdlevel and !inv_who.dead and inv_who.realm == inv_town_v.realm )
			if( inv_who.x >= inv_town_v.x1 - INVC_MARGIN and inv_who.x <= inv_town_v.x2 + INVC_MARGIN and inv_who.y >= inv_town_v.y1 - INVC_MARGIN and inv_who.y <= inv_town_v.y2 + INVC_MARGIN )
				inv_found.append( inv_who );
			endif
		endif
	endforeach
	return inv_found;

endfunction

function INV_PlayersOnline()

	var inv_count := 0;
	var inv_online := EnumerateOnlineCharacters();
	foreach inv_who in inv_online
		if( !inv_who.cmdlevel )
			inv_count := inv_count + 1;
		endif
	endforeach
	return inv_count;

endfunction

// The invasion that is going on, 0 when there is none. When its script broke down this clears up behind it.
function INV_Running()

	var inv_now := GetGlobalProperty( INVC_NOW );
	if( !inv_now )
		return 0;
	endif
	var inv_pid_v := CInt( GetGlobalProperty( INVC_PID ) );
	if( inv_pid_v )
		if( GetProcess( inv_pid_v ) )
			return inv_now;
		endif
	endif
	SysLog( "invasion: the script of the invasion of " + inv_now.name + " is gone, clearing up" );
	INV_ClearUp( inv_now.town );
	return 0;

endfunction

// Invaders and town watch leave, the people come out again, and nothing is going on any more.
function INV_ClearUp( inv_id )

	var inv_serials := GetGlobalProperty( INVC_MOBS );
	if( TypeOf( inv_serials ) == "Array" )
		foreach inv_serial in inv_serials
			INV_TakeAway( SystemFindObjectBySerial( inv_serial ) );
		endforeach
	endif
	var inv_town_v := INV_LoadTown( inv_id );
	if( inv_town_v )
		TL_SetInside( inv_town_v.people, 0 );
	endif

	var inv_names := GetGlobalPropertyNames();
	foreach inv_name in inv_names
		if( SubStr( inv_name, 1, 6 ) == INVC_DAMAGE or SubStr( inv_name, 1, 6 ) == INVC_HEALED )
			EraseGlobalProperty( inv_name );
		endif
	endforeach
	EraseGlobalProperty( INVC_MOBS );
	EraseGlobalProperty( INVC_HALT );
	EraseGlobalProperty( INVC_PID );
	EraseGlobalProperty( INVC_NOW );
	return 1;

endfunction

function INV_TakeAway( inv_mob )

	if( !inv_mob )
		return 0;
	endif
	if( inv_mob.dead or !inv_mob.IsA( POLCLASS_NPC ) )
		return 0;
	endif
	if( !GetObjProperty( inv_mob, "#Invader" ) and inv_mob.npctemplate != INVC_WATCH )
		return 0;	// the serial belongs to something else by now
	endif
	PlayStationaryEffect( inv_mob.x, inv_mob.y, inv_mob.z, 0x3728, 10, 10, 0, inv_mob.realm );
	SetObjProperty( inv_mob, "guardkill", 1 );	// no corpse and no reward
	return inv_mob.kill();

endfunction

// The shops of a town close, or open again when inv_minutes is 0.
function INV_ShutShops( byref inv_town_v, inv_minutes )

	var inv_shut := GetGlobalProperty( INVC_SHUT );
	if( TypeOf( inv_shut ) != "Dictionary" )
		inv_shut := dictionary;
	endif
	if( inv_minutes )
		inv_shut[inv_town_v.id] := struct{ ends := ReadGameClock() + inv_minutes * 60, name := inv_town_v.name, realm := inv_town_v.realm,
			x1 := inv_town_v.x1, y1 := inv_town_v.y1, x2 := inv_town_v.x2, y2 := inv_town_v.y2 };
	else
		inv_shut.erase( inv_town_v.id );
	endif
	return SetGlobalProperty( INVC_SHUT, inv_shut );

endfunction

// When the timer goes off next.
function INV_SetNext()

	var inv_vary := INV_Setting( "TimerVary", 24 ) * 3600;
	var inv_wait := INV_Setting( "TimerHours", 168 ) * 3600 - inv_vary + RandomInt( inv_vary * 2 + 1 );
	if( inv_wait < 3600 )
		inv_wait := 3600;
	endif
	return SetGlobalProperty( INVC_NEXT, ReadGameClock() + inv_wait );

endfunction
