// feud.inc -- 2026-12-15: rival sides fight on sight (Broodkin rework).
//
// CProp Feud on an npcdesc template names its side: "redsolen" and "blacksolen" are rivals, so are "terathan" and "ophidian".
// A monster attacks a rival that comes into range (killpcsloop.inc, dumbkillpcsloop.inc) unless it can see a player: players
// come first. Healers do not heal rivals, and nobody joins a fight on the wrong side. A monster killed by rivals alone drops
// nothing (scripts/misc/death.src). Sleeping monsters only wake for players and pets (sleepmode.inc), so there are no wars in
// empty dungeons.

use uo;
use os;

include ":quests:queststanding";	// FeudStandingOf

const FEUD_GRUDGE := 120;	// seconds a side stays angry with a friend who struck one of them

function FeudRivalOf( feud_side )

	case( CStr( feud_side ) )
		"redsolen":	return "blacksolen";
		"blacksolen":	return "redsolen";
		"terathan":	return "ophidian";
		"ophidian":	return "terathan";
	endcase
	return "";

endfunction

// A player who is a Friend (standing 700) of my side, and has not struck any of us in the last two minutes. The hit list is kept
// by include/damages.inc: { serial, factor, game clock }.
function FeudFriend( feud_who )

	var feud_mine := GetObjProperty( me, "Feud" );
	if( !feud_mine )
		return 0;
	endif
	if( !feud_who )
		return 0;
	endif
	if( feud_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( FeudStandingOf( feud_who, feud_mine ) < FEUD_STANDING_FRIEND )
		return 0;
	endif
	var feud_now := ReadGameClock();
	var feud_hits := GetObjProperty( me, "Hitlist" );
	if( TypeOf( feud_hits ) == "Array" )
		foreach feud_hit in feud_hits
			if( CInt( feud_hit[1] ) == feud_who.serial )
				if( feud_now - CInt( feud_hit[3] ) < FEUD_GRUDGE )
					SetObjProperty( feud_who, "#FeudGrudge" + feud_mine, CInt( feud_hit[3] ) + FEUD_GRUDGE );	// the whole side knows
				endif
			endif
		endforeach
	endif
	if( feud_now < CInt( GetObjProperty( feud_who, "#FeudGrudge" + feud_mine ) ) )
		return 0;
	endif
	return 1;

endfunction

// Is this mobile on the side I am at war with? Never for players, tamed pets or a monster without a side.
function IsFeudRival( feud_mob )

	var feud_mine := GetObjProperty( me, "Feud" );
	if( !feud_mine )
		return 0;
	endif
	if( !feud_mob.npctemplate )
		return 0;
	endif
	var feud_theirs := GetObjProperty( feud_mob, "Feud" );
	if( !feud_theirs )
		return 0;
	endif
	if( CStr( feud_theirs ) == FeudRivalOf( feud_mine ) )
		return 1;
	endif
	return 0;

endfunction

// May I attack this rival now? Not while a living, visible player (or a pet) is in sight.
function FeudMayAttack( feud_mob, feud_range )

	if( !IsFeudRival( feud_mob ) )
		return 0;
	endif
	foreach feud_seen in ListMobilesInLineOfSight( me, feud_range )
		if( !feud_seen.dead and !feud_seen.cmdlevel )
			if( !feud_seen.npctemplate or feud_seen.script == "tamed" )
				return 0;
			endif
		endif
	endforeach
	return 1;

endfunction

// get_help: may this neighbour be called into my fight? A rival never. Against a rival only my own side answers.
function FeudWillHelp( feud_helper, feud_enemy )

	if( IsFeudRival( feud_helper ) )
		return 0;
	endif
	if( IsFeudRival( feud_enemy ) )
		if( CStr( GetObjProperty( feud_helper, "Feud" ) ) != CStr( GetObjProperty( me, "Feud" ) ) )
			return 0;
		endif
	endif
	return 1;

endfunction
