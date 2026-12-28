// hzthief.inc -- a Thief switches a hazard spot off with Remove Trap (2026-12-27, used by pkg/std/removetrap).
use uo;
use os;

include "include/classes";
include "include/skillpoints";
include "include/attributes";
include ":hazards:include/hzcore";

// 1 when a working spot is close to this character.
function HZ_IsNear( hz_who )

	if( !HZ_SystemOn() )
		return 0;
	endif
	return HZ_Nearest( hz_who.x, hz_who.y, hz_who.realm, 4 ) ? 1 : 0;

endfunction

// 1 when the clicked place is within 2 tiles of a spot and has been dealt with here.
function HZ_ThiefAt( hz_who, hz_clicked, hz_points )

	var hz_item := HZ_Nearest( hz_clicked.x, hz_clicked.y, hz_who.realm, 2 );
	if( !hz_item )
		return 0;
	endif
	if( CoordinateDistance( hz_who.x, hz_who.y, hz_item.x, hz_item.y ) > 4 )
		SendSysMessage( hz_who, "That is too far away." );
		return 1;
	endif
	if( !GetObjProperty( hz_who, CLASSEID_THIEF ) )
		SendSysMessage( hz_who, "Only a Thief could do something about this." );
		return 1;
	endif
	if( HZ_IsOff( hz_item ) )
		SendSysMessage( hz_who, "It is already still." );
		return 1;
	endif
	if( CheckSkill( hz_who, SKILLID_REMOVETRAP, -1, hz_points ) )
		var hz_minutes := HZ_Setting( "OffMinutes", 10 );
		SetObjProperty( hz_item, "HZ_OffUntil", ReadGameClock() + hz_minutes * 60 );
		SendSysMessage( hz_who, "You quiet the danger here for " + hz_minutes + " minutes." );
	else
		SendSysMessage( hz_who, "You slip, and set it off!" );
		Start_Script( ":hazards:setoff", hz_item );
	endif
	return 1;

endfunction
