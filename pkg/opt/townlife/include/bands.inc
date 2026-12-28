// bands.inc -- the war bands (2026-12-27): reading config/bands.cfg and config/bandplaces.cfg, what a band is doing, and making its members.
// Used by bandkeeper.src, which runs the bands, by the members (ai/bandmember) and by the .townlife window.

use uo;
use os;
use basic;
use math;
use util;
use cfgfile;

include ":townlife:townlife";

const TLB_FIGHTER := ":townlife:bandfighter";	// npcdesc.cfg of this package
const TLB_RANGED := ":townlife:bandranged";
const TLB_HEALER := ":townlife:bandhealer";
const TLB_ON_PROP := "TownLifeBandsOn";		// global property: the ids of the bands that are on. Saved
const TLB_LAST_PROP := "TownLifeBandsLast";	// global property: band -> the place it went to last. Saved
const TLB_BAND_PROP := "TownLifeBand";		// on a member: the id of its band
const TLB_CLASS_PROP := "TownLifeBandClass";	// on a member: warrior, paladin, bladesinger, ranger, mystic, thief, mage or bard
const TLB_MOST := 5;				// 1 and 2 are fighters, 3 and 4 ranged, 5 is the healer
const TLB_CALL := 120;				// seconds between the call in town and leaving
const TLB_WATCH_RANGE := 22;
// events to a member
const TLB_EV_SAY := 0x00009211;			// block, place: say a line of config/talk.cfg
const TLB_EV_BUFF := 0x00009212;		// kind, seconds: from the healer
const TLB_EV_HELP := 0x00009213;		// foe: somebody of the band is under attack

function TLB_Ids()

	var tlb_all := GetConfigStringKeys( ReadConfigFile( ":townlife:bands" ) );
	if( TypeOf( tlb_all ) != "Array" )
		return array{};
	endif
	return tlb_all;

endfunction

// One band in one struct, 0 when there is no such band.
function TLB_Load( tlb_id )

	var tlb_elem := FindConfigElem( ReadConfigFile( ":townlife:bands" ), tlb_id );
	if( !tlb_elem )
		return 0;
	endif
	var tlb_home := SplitWords( Trim( GetConfigString( tlb_elem, "Home" ) ) );
	var tlb_hours := CInt( GetConfigInt( tlb_elem, "Hours" ) );
	if( tlb_hours < 1 )
		tlb_hours := 1;
	endif
	return struct{
		id := tlb_id,
		name := GetConfigString( tlb_elem, "Name" ),
		town := GetConfigString( tlb_elem, "Town" ),
		realm := GetConfigString( tlb_elem, "Realm" ),
		x := CInt( tlb_home[1] ),
		y := CInt( tlb_home[2] ),
		z := CInt( tlb_home[3] ),
		span := tlb_hours * 3600,
		offset := ( CInt( GetConfigInt( tlb_elem, "Offset" ) ) % tlb_hours ) * 3600,
		fight := CInt( GetConfigInt( tlb_elem, "FightMinutes" ) ) * 60,
		respawn := CInt( GetConfigInt( tlb_elem, "RespawnMinutes" ) ) * 60,
		places := GetConfigStringArray( tlb_elem, "Place" )
	};

endfunction

// One place with the road to it, 0 when there is no such place. x, y, z: the end of the road.
function TLB_LoadPlace( tlb_id )

	var tlb_elem := FindConfigElem( ReadConfigFile( ":townlife:bandplaces" ), tlb_id );
	if( !tlb_elem )
		return 0;
	endif
	var tlb_road := array{};
	var tlb_lines := GetConfigStringArray( tlb_elem, "Road" );
	foreach tlb_line in tlb_lines
		var tlb_bits := SplitWords( Trim( tlb_line ) );
		var tlb_jump := 0;
		if( tlb_bits.size() > 3 )
			tlb_jump := ( Lower( tlb_bits[4] ) == "jump" );
		endif
		tlb_road.append( struct{ x := CInt( tlb_bits[1] ), y := CInt( tlb_bits[2] ), z := CInt( tlb_bits[3] ), jump := tlb_jump } );
	endforeach
	if( tlb_road.size() < 2 )
		return 0;
	endif
	var tlb_avoid := GetConfigStringArray( tlb_elem, "Avoid" );
	if( TypeOf( tlb_avoid ) != "Array" )
		tlb_avoid := array{};
	endif
	var tlb_clans := array{};	// 2026-12-27: more than one kind of monster may live there
	var tlb_names := GetConfigStringArray( tlb_elem, "Clan" );
	foreach tlb_one in tlb_names
		tlb_clans.append( Lower( Trim( tlb_one ) ) );
	endforeach
	var tlb_end := tlb_road[tlb_road.size()];
	return struct{
		id := tlb_id,
		name := GetConfigString( tlb_elem, "Name" ),
		reach := CInt( GetConfigInt( tlb_elem, "Reach" ) ),
		clans := tlb_clans,
		avoid := tlb_avoid,
		x := tlb_end.x,
		y := tlb_end.y,
		z := tlb_end.z,
		road := tlb_road
	};

endfunction

function TLB_PlaceName( tlb_id )

	var tlb_elem := FindConfigElem( ReadConfigFile( ":townlife:bandplaces" ), tlb_id );
	if( !tlb_elem )
		return "";
	endif
	return CStr( GetConfigString( tlb_elem, "Name" ) );

endfunction


// ---- on and off -----------------------------------------------------------------------------------------------------------------

function TLB_IsOn( tlb_id )

	var tlb_on := GetGlobalProperty( TLB_ON_PROP );
	if( TypeOf( tlb_on ) != "Array" )
		return 0;
	endif
	return ( tlb_id in tlb_on );

endfunction

function TLB_SetOn( tlb_id, tlb_wanted )

	var tlb_new := array{};
	var tlb_old := GetGlobalProperty( TLB_ON_PROP );
	if( TypeOf( tlb_old ) == "Array" )
		foreach tlb_one in tlb_old
			if( tlb_one != tlb_id )
				tlb_new.append( tlb_one );
			endif
		endforeach
	endif
	if( tlb_wanted )
		tlb_new.append( tlb_id );
	endif
	return SetGlobalProperty( TLB_ON_PROP, tlb_new );

endfunction

// "send", "home" or "refresh": the keeper does it within a second or two. Not saved.
function TLB_Order( tlb_id, tlb_what )

	return SetGlobalProperty( "#TLBandOrder_" + tlb_id, tlb_what );

endfunction

function TLB_TakeOrder( tlb_id )

	var tlb_what := GetGlobalProperty( "#TLBandOrder_" + tlb_id );
	if( TypeOf( tlb_what ) != "String" )
		return "";
	endif
	EraseGlobalProperty( "#TLBandOrder_" + tlb_id );
	return tlb_what;

endfunction


// ---- what a band is doing -------------------------------------------------------------------------------------------------------

// Only bandkeeper.src writes it, once a second. Not saved: after a restart a band starts at home with new members.
//   phase      off, home, call (in town, about to leave), out, fight or back
//   place      where it goes, leg the number of the road point it walks to, leg_at since when
//   watched    1 while a player is near: only then they walk step by step
//   next_at    when it leaves the next time
//   ends_at    when it gives up at the camp, clear_at when it goes home because nobody is left there
//   due        when somebody who died in town is replaced, filling 1: replace everybody at once, retry: not before then
//   calm       until then they don't let monsters stop them, halt: since when a fight on the road holds them up
//   members    five serials, 0 for nobody
//   stayed     1 when it stayed at home the last time, because it found no monsters at any of its camps
function TLB_NewState()

	return struct{ phase := "off", place := "", leg := 1, leg_at := 0, watched := 0, next_at := 0, ends_at := 0, clear_at := 0, due := 0,
		filling := 1, retry := 0, calm := 0, halt := 0, members := array{ 0, 0, 0, 0, 0 }, stayed := 0 };

endfunction

function TLB_State( tlb_id )

	var tlb_info := GetGlobalProperty( "#TLBand_" + tlb_id );
	if( TypeOf( tlb_info ) != "Struct" )
		return TLB_NewState();
	endif
	return tlb_info;

endfunction

function TLB_SaveState( tlb_id, tlb_info )

	return SetGlobalProperty( "#TLBand_" + tlb_id, tlb_info );

endfunction

// Every band.span seconds of the game clock, moved by its offset. So the bands keep their distance, and a restart changes nothing.
function TLB_NextTrip( byref tlb_band )

	var tlb_soon := ReadGameClock() + TLB_CALL + 30;
	return tlb_soon + tlb_band.span - ( ( tlb_soon + tlb_band.span - tlb_band.offset ) % tlb_band.span );

endfunction

// A place for the next trip, not the one of the last trip when there is another. "" when there is nobody to fight at any of them:
// their spawn area may be switched off, or somebody was there just now (2026-12-27).
function TLB_PickPlace( byref tlb_band )

	var tlb_last := GetGlobalProperty( TLB_LAST_PROP );
	if( TypeOf( tlb_last ) != "Dictionary" )
		tlb_last := dictionary;
	endif
	var tlb_all := tlb_band.places;
	if( TypeOf( tlb_all ) != "Array" )
		return "";
	endif
	var tlb_hat := array{};
	var tlb_again := "";
	foreach tlb_one in tlb_all
		var tlb_place := TLB_LoadPlace( tlb_one );
		if( !tlb_place )
			continue;
		endif
		var tlb_there := TLB_Foes( tlb_place, tlb_band.realm );
		if( !tlb_there.size() )
			continue;
		endif
		if( tlb_one == CStr( tlb_last[tlb_band.id] ) )
			tlb_again := tlb_one;
		else
			tlb_hat.append( tlb_one );
		endif
	endforeach
	var tlb_pick := tlb_again;
	if( tlb_hat.size() )
		tlb_pick := tlb_hat[RandomInt( tlb_hat.size() ) + 1];
	endif
	if( tlb_pick == "" )
		return "";
	endif
	tlb_last[tlb_band.id] := tlb_pick;
	SetGlobalProperty( TLB_LAST_PROP, tlb_last );
	return tlb_pick;

endfunction


// ---- the members ----------------------------------------------------------------------------------------------------------------

function TLB_IsMember( tlb_mob )

	return ( tlb_mob.npctemplate in array{ TLB_FIGHTER, TLB_RANGED, TLB_HEALER } );

endfunction

// The member with this serial, 0 when it is gone.
function TLB_Member( tlb_id, tlb_serial )

	if( !tlb_serial )
		return 0;
	endif
	var tlb_mob := SystemFindObjectBySerial( tlb_serial );
	if( !tlb_mob )
		return 0;
	endif
	if( tlb_mob.dead or GetObjProperty( tlb_mob, TLB_BAND_PROP ) != tlb_id )
		return 0;
	endif
	return tlb_mob;

endfunction

// The first one leads and does the talking.
function TLB_Living( tlb_id, byref tlb_info )

	var tlb_found := array{};
	var tlb_serials := tlb_info.members;
	foreach tlb_serial in tlb_serials
		var tlb_mob := TLB_Member( tlb_id, tlb_serial );
		if( tlb_mob )
			tlb_found.append( tlb_mob );
		endif
	endforeach
	return tlb_found;

endfunction

// Never the class of the other one of the pair.
function TLB_PickClass( tlb_id, byref tlb_info, tlb_slot )

	if( tlb_slot == 5 )
		var tlb_healers := array{ "mage", "bard" };
		return tlb_healers[RandomInt( 2 ) + 1];
	endif
	var tlb_kinds := array{ "warrior", "paladin", "bladesinger" };
	if( tlb_slot > 2 )
		tlb_kinds := array{ "ranger", "mystic", "thief" };
	endif
	var tlb_pair := tlb_slot + 1;
	if( tlb_slot % 2 == 0 )
		tlb_pair := tlb_slot - 1;
	endif
	var tlb_taken := "";
	var tlb_serials := tlb_info.members;
	var tlb_mate := TLB_Member( tlb_id, tlb_serials[tlb_pair] );
	if( tlb_mate )
		tlb_taken := GetObjProperty( tlb_mate, TLB_CLASS_PROP );
	endif
	var tlb_hat := array{};
	foreach tlb_kind in tlb_kinds
		if( tlb_kind != tlb_taken )
			tlb_hat.append( tlb_kind );
		endif
	endforeach
	return tlb_hat[RandomInt( tlb_hat.size() ) + 1];

endfunction

// A free spot within two steps of a point. TL_SpotNear wants a town, so it gets one with a single node.
function TLB_SpotNear( tlb_x, tlb_y, tlb_z, tlb_realm )

	var tlb_nodes := dictionary;
	tlb_nodes["here"] := struct{ x := tlb_x, y := tlb_y, z := tlb_z };
	var tlb_town := struct{ nodes := tlb_nodes, realm := tlb_realm };
	return TL_SpotNear( tlb_town, "here" );

endfunction

// A new member at home for one of the five slots. Returns its serial, 0 when it did not work.
function TLB_Spawn( byref tlb_band, byref tlb_info, tlb_slot )

	var tlb_template := TLB_FIGHTER;
	if( tlb_slot == 5 )
		tlb_template := TLB_HEALER;
	elseif( tlb_slot > 2 )
		tlb_template := TLB_RANGED;
	endif
	var tlb_class := TLB_PickClass( tlb_band.id, tlb_info, tlb_slot );
	var tlb_spot := TLB_SpotNear( tlb_band.x, tlb_band.y, tlb_band.z, tlb_band.realm );
	var tlb_npc := CreateNpcFromTemplate( tlb_template, tlb_spot.x, tlb_spot.y, tlb_spot.z, 0, tlb_band.realm, 1 );
	if( !tlb_npc )
		SysLog( "townlife: nobody new for the " + tlb_band.name + ": " + tlb_npc.errortext );
		return 0;
	endif
	tlb_npc.saveonexit := 0;
	SetObjProperty( tlb_npc, TLC_BORN_PROP, tlb_npc.serial );
	SetObjProperty( tlb_npc, TLB_BAND_PROP, tlb_band.id );
	SetObjProperty( tlb_npc, TLB_CLASS_PROP, tlb_class );
	return tlb_npc.serial;

endfunction


// ---- looking around -------------------------------------------------------------------------------------------------------------

// Hidden staff and ghosts count too: somebody is watching. So does anybody higher or lower, on a slope or a wall.
function TLB_Watched( tlb_x, tlb_y, tlb_realm )

	var tlb_seen := ListMobilesNearLocationEx( tlb_x, tlb_y, LIST_IGNORE_Z, TLB_WATCH_RANGE,
		LISTEX_FLAG_NORMAL + LISTEX_FLAG_HIDDEN + LISTEX_FLAG_GHOST + LISTEX_FLAG_CONCEALED + LISTEX_FLAG_PLAYERS_ONLY, tlb_realm );
	return ( tlb_seen.size() > 0 );

endfunction

// Whom the band goes for at a place: monsters of its clans that belong to nobody.
function TLB_Foes( byref tlb_place, tlb_realm )

	var tlb_found := array{};
	var tlb_avoid := tlb_place.avoid;
	var tlb_clans := tlb_place.clans;
	var tlb_mobs := ListMobilesNearLocationEx( tlb_place.x, tlb_place.y, tlb_place.z, tlb_place.reach, LISTEX_FLAG_NORMAL + LISTEX_FLAG_NPC_ONLY, tlb_realm );
	foreach tlb_mob in tlb_mobs
		if( Lower( CStr( GetObjProperty( tlb_mob, "Clan" ) ) ) in tlb_clans )
			if( !tlb_mob.dead and !tlb_mob.master and !GetObjProperty( tlb_mob, "master" ) and !( tlb_mob.npctemplate in tlb_avoid ) )
				tlb_found.append( tlb_mob );
			endif
		endif
	endforeach
	return tlb_found;

endfunction
