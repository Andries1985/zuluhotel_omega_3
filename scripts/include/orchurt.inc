// orchurt.inc -- shared by the orc clans' abilities (2026-12-17): who an area attack reaches, ability damage, the slowed swing.
// Used by ai/combat/orcabilities.inc, the scripts in pkg/opt/orcs and a few weapon hit scripts.

use uo;
use os;
use util;
use polsys;		// GetItemDescriptor

include "include/client";
include "include/damages";
include "include/random";
include "include/areas";

const ORC_SLOW_THIRD := 25;	// a swing takes a third longer
const ORC_SLOW_LITTLE := 20;	// a quarter longer
const EVID_DAZED := 0x00004D12;	// 2026-12-22: only wakes the monster's script

// 2026-12-22 (review): this monster is stunned for at most os_secs: no blows and no abilities until #Dazed is erased (ai/combat/orcabilities.inc,
// OrcDazed). The event wakes its script at once, or it could land one more blow before it noticed.
function OrcStunMark( os_mob, os_secs )

	SetObjProperty( os_mob, "#Dazed", ReadGameClock() + os_secs );
	return SendEvent( os_mob, struct{ "type" := EVID_DAZED } );

endfunction

// Does an area attack of a monster reach this mobile? Players and their pets, not staff, the dead or anyone in a safe area.
// ok_all = 1: monsters of the Orc type as well (a blast that takes friends along).
function OrcReaches( ok_mob, ok_all := 0 )

	if( !ok_mob )
		return 0;
	endif
	if( ok_mob.dead )
		return 0;
	endif
	if( ok_mob.isA( POLCLASS_NPC ) )
		if( GetObjProperty( ok_mob, "master" ) or ok_mob.script == "tamed" )
			return !IsInSafeArea( ok_mob );
		endif
		if( ok_all )
			return ( GetObjProperty( ok_mob, "Type" ) == "Orc" );
		endif
		return 0;
	endif
	if( ok_mob.cmdlevel or ok_mob.concealed )
		return 0;
	endif
	return !IsInSafeArea( ok_mob );

endfunction

// Everybody an area attack reaches around a spot. ok_sight = 0: through walls too.
function OrcReached( ok_x, ok_y, ok_z, ok_range, ok_realm, ok_all := 0, ok_sight := 1 )

	var ok_found := array{};
	foreach ok_mob in ListMobilesNearLocation( ok_x, ok_y, ok_z, ok_range, ok_realm )
		if( OrcReaches( ok_mob, ok_all ) )
			if( !ok_sight )
				ok_found.append( ok_mob );
			elseif( ok_mob.x == ok_x and ok_mob.y == ok_y )
				ok_found.append( ok_mob );
			elseif( CheckLosBetween( ok_x, ok_y, ok_z, ok_mob.x, ok_mob.y, ok_mob.z, ok_realm ) )
				ok_found.append( ok_mob );
			endif
		endif
	endforeach
	return ok_found;

endfunction

// Ability damage from ok_lo to ok_hi. The target's protection against the element counts, armour does not; "" = nothing resists it.
// The attacker may be dead or gone. Returns the damage sent, 0 when the element does nothing to them.
function OrcHurt( ok_who, ok_by, ok_lo, ok_hi, ok_element := "" )

	var ok_amount := CInt( ok_lo ) + RandomInt( CInt( ok_hi ) - CInt( ok_lo ) + 1 );
	var ok_type := DMGID_NO_RESIST;
	if( ok_element != "" )
		var ok_prot := CInt( GetObjProperty( ok_who, ok_element + "Protection" ) );
		if( ok_prot >= 100 )
			return 0;
		endif
		ok_amount := CInt( ok_amount * ( 100 - ok_prot ) / 100 );
		case( ok_element )
			"Fire":		ok_type := DMGID_FIRE;
			"Air":		ok_type := DMGID_AIR;
			"Earth":	ok_type := DMGID_EARTH;
			"Water":	ok_type := DMGID_WATER;
			"Necro":	ok_type := DMGID_NECRO;
			"Holy":		ok_type := DMGID_HOLY;
		endcase
	endif
	ApplyTheDamage( ok_who, ok_by, ok_amount, ok_type, 0 );
	return ok_amount;

endfunction

// Slows a player's swing by ok_percent for ok_secs. Not twice at the same time; casters notice nothing.
function OrcSlow( ok_who, ok_percent, ok_secs, ok_text )

	if( ok_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( GetObjProperty( ok_who, "#SlowSwing" ) )
		return 0;
	endif
	SendSysMessage( ok_who, ok_text );
	Start_Script( ":orcs:slowswing", array{ ok_who, ok_percent, ok_secs } );
	return 1;

endfunction

// A lit campfire within 3 tiles keeps the cold away.
function OrcCampfire( ok_who )

	var ok_fires := ListItemsNearLocationOfType( ok_who.x, ok_who.y, ok_who.z, 3, 0x0DE3, ok_who.realm );
	return ( ok_fires.size() > 0 );

endfunction

function OrcSign( ok_value )

	if( ok_value > 0 )
		return 1;
	elseif( ok_value < 0 )
		return -1;
	endif
	return 0;

endfunction

// Pushes somebody ok_tiles away from a spot. A wall, a drop or another body stops them. Returns the tiles moved.
function OrcPush( ok_who, ok_from_x, ok_from_y, ok_tiles )

	var ok_dx := OrcSign( ok_who.x - ok_from_x );
	var ok_dy := OrcSign( ok_who.y - ok_from_y );
	if( !ok_dx and !ok_dy )
		ok_dx := 1;
	endif
	var ok_n, ok_moved := 0;
	for( ok_n := 1; ok_n <= ok_tiles; ok_n := ok_n + 1 )
		if( !MoveObjectToLocation( ok_who, ok_who.x + ok_dx, ok_who.y + ok_dy, ok_who.z, ok_who.realm ) )
			break;
		endif
		ok_moved := ok_moved + 1;
	endfor
	return ok_moved;

endfunction

// Puts something on the ground that pool.src looks after. ok_kind: mud, bog, coals, spores, ice, snare, fence, net.
// ok_props: array of { CProp name, value }. One of a kind on a tile. Returns the item or 0.
function OrcPool( ok_kind, ok_by, ok_x, ok_y, ok_z, ok_realm, ok_secs, ok_props := 0 )

	var ok_objtype := 0x4000F0;
	var ok_look := array{ 0x1E01, 0, "mud" };
	case( ok_kind )
		"mud":		ok_look := array{ 0x1E01 + RandomInt( 2 ), 0, "mud" };
		"bog":		ok_look := array{ 0x1E01 + RandomInt( 2 ), 2207, "sinking ground" };
		"coals":	ok_look := array{ 0x0DE9, 0, "burning coals" };
		"spores":	ok_look := array{ 0x113A, 2207, "a cloud of spores" };
		"ice":		ok_look := array{ 0x122A, 1154, "black ice" };
		"snare":	ok_look := array{ 0xB2C5, 0, "a snare" };
		"fence":	ok_objtype := 0x4000F7;
				ok_look := 0;
		"net":		ok_objtype := 0x4000F6;
				ok_look := 0;
	endcase
	foreach ok_item in ListItemsNearLocationOfType( ok_x, ok_y, ok_z, 0, ok_objtype, ok_realm )
		if( GetObjProperty( ok_item, "PoolKind" ) == ok_kind )
			return 0;
		endif
	endforeach
	// its CProps travel on the descriptor: the control script starts the moment it exists
	var ok_desc := GetItemDescriptor( ok_objtype );
	ok_desc.CProps.Insert( "PoolKind", ok_kind );
	ok_desc.CProps.Insert( "PoolOwner", CInt( ok_by.serial ) );
	ok_desc.CProps.Insert( "PoolSecs", ok_secs );
	if( ok_props )
		foreach ok_prop in ok_props
			ok_desc.CProps.Insert( ok_prop[1], ok_prop[2] );
		endforeach
	endif
	var ok_pool := CreateItemAtLocation( ok_x, ok_y, ok_z, ok_desc, 1, ok_realm );
	if( !ok_pool )
		return 0;
	endif
	if( ok_look )
		ok_pool.graphic := ok_look[1];
		ok_pool.color := ok_look[2];
		SetName( ok_pool, ok_look[3] );
	endif
	return ok_pool;

endfunction
