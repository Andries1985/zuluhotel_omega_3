use uo;
use os;
use basic;
use cfgfile;

//include "include/multiutil";
include ":areas:include/areapolicy";
include "include/constants/cfgfiles";
include "include/constants/propids";

function GetAreaPolicyMaskForWho(byref who)
	var mask := ResolvePolicyAtLocation(who.x, who.y, who.realm);
	if (mask == error)
		return 0;
	endif

	return CInt(mask);
endfunction

function GetAreaPolicyMaskAtLocation(byref x, byref y, byref realm)
	var mask := ResolvePolicyAtLocation(x, y, realm);
	if (mask == error)
		return 0;
	endif

	return CInt(mask);
endfunction


function IsForbiddenAreaFor( who, x, y )

	if( who.cmdlevel )
		return 0;
	endif

	return HasPolicy(GetAreaPolicyMaskAtLocation(x, y, who.realm), AREA_POLICY_FORBIDDEN);

endfunction


function IsForbiddenAreaToGateFrom( byref who )

	return IsForbiddenAreaToRecallFrom( who );

endfunction


function IsForbiddenAreaToGateTo( byref who, byref x, byref y, byref realm )

	return IsForbiddenAreaToRecallTo( who, x, y, realm );

endfunction


function IsForbiddenAreaToRecallFrom( byref who )

	// 2026-12-17: near the Threadcutter nobody travels out (ai/combat/orcabilities.inc, OrcNoTravel)
	if( ReadGameClock() < CInt( GetObjProperty( who, "#NoTravelUntil" ) ) )
		return 1;
	endif
	// 2026-12-27: nobody recalls, gates or portals away with the stolen goods of a thief job (:quests:thiefjobs). The thief not even without
	// them, or the goods would go through a bank box: QJobCarry is on them from the theft until the job is over
	if( GetObjProperty( who, "QJobCarry" ) )
		SendSysMessage( who, "Not before you have sold the stolen goods. Giving up the job sets you free too." );
		return 1;
	endif
	if( FindObjtypeInContainer( who.backpack, 0x305C2 ) )
		SendSysMessage( who, "Not with stolen goods in your pack." );
		return 1;
	endif
	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_NO_RECALL_FROM);
	
endfunction


function IsForbiddenAreaToRecallTo( byref who, byref x, byref y, byref realm )
		
	if( who.cmdlevel )
		return 0;
	endif

	var old_prio := set_priority(100);

	var mask := GetAreaPolicyMaskAtLocation(x, y, realm);
	if (HasPolicy(mask, AREA_POLICY_NO_RECALL_TO) || HasPolicy(mask, AREA_POLICY_FORBIDDEN))
		set_priority(old_prio);
		return 1;
	endif

	set_priority(old_prio);
	return 0;

endfunction


// 2026-12-22: any region of type City (regions/regions.cfg). It was a list of old Britannia boxes, tested on every map.
// The old britannia map has no towns left, only the test bed, whose squares are of type City too.
function IsInACity( byref what )

	if( what.realm == "britannia" )
		return 0;
	endif
	return ( RegionTypeOf( what ) == "city" );

endfunction


// 2026-12-23: any region of type Dungeon (regions/regions.cfg)
function IsInDungeon( byref what )

	return ( RegionTypeOf( what ) == "dungeon" );

endfunction


// The Type line of the region something stands in, in lower case; "" outside every region
function RegionTypeOf( byref what )

	var region_name := GetRegionNameAtLocation( what.x, what.y, what.realm );
	if( !region_name )
		return "";
	endif
	var region_elem := FindConfigElem( ReadConfigFile( "::regions/regions" ), region_name );
	if( !region_elem )
		return "";
	endif
	return Lower( CStr( region_elem.Type ) );

endfunction


function IsInAntiLootingArea( byref who )

	if( who.cmdlevel )
		return 0;
	endif

	var old_prio	:= set_priority(100);
	var looting_mask := GetAreaPolicyMaskForWho(who);
	set_priority(old_prio);
	return HasPolicy(looting_mask, AREA_POLICY_NO_LOOTING);

endfunction


function IsInAntiMagicArea( byref who )

	if( who.cmdlevel )
		return 0;
	endif

	var old_prio	:= set_priority(100);
	var antimagic_mask := GetAreaPolicyMaskForWho(who);
	set_priority(old_prio);
	return HasPolicy(antimagic_mask, AREA_POLICY_ANTI_MAGIC);

endfunction


// 2026-12-22: a city with guards: the Guarded tick in .areas. It was the same old list of boxes.
function IsInAProtectedCity( byref what )

	if( !IsInGuardedArea( what ) )
		return 0;
	endif
	return IsInACity( what );

endfunction


function IsInBox( byref object, byref x1, byref x2, byref y1, byref y2 )

	if( object.x >= x1 )
		if( object.x <= x2 )
			if( object.y >= y1 )
				if( object.y <= y2 )
					return 1;
				endif
			endif
		endif
	endif
	
	return 0;

endfunction


function IsInForbiddenArea( who )

	if( who.cmdlevel )
		return 0;
	endif


	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_FORBIDDEN);

endfunction


function IsInGuardedArea( byref who )

	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_GUARDED);

endfunction

function IsForbiddenAreaToMark( byref who )

	if( who.cmdlevel > 2 )
		return 0;
	endif


	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_NO_MARKING);

endfunction

function IsInSafeArea(who)

	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_SAFE_AREA);
endfunction

function IsInNOPKArea(who)

	return HasPolicy(GetAreaPolicyMaskForWho(who), AREA_POLICY_NO_PK);
endfunction
