// racial.inc -- 2026-12-17: the three race abilities a player uses: War Cry (Orc), Hex (Dark Elf) and Rally (Human).
// The .racial command and the race book both come here. The other four work by themselves; see include/racepowers.inc.

use uo;
use os;

include "include/racepowers";
include "include/spelldata";		// IsMonsterSide
include "include/areas";		// IsInSafeArea
include "include/holdmonster";
include ":quests:queststanding";	// FeudStandingOf

const WARCRY_RANGE        := 8;
const WARCRY_HOLD         := 15;	// seconds a monster stays on the orc
const WARCRY_HOLD_BOSS    := 8;
const WARCRY_SOUND        := 0x1B1;

const HEX_RANGE           := 10;
const HEX_SECONDS         := 30;
const HEX_PCT             := 15;	// % less damage
const HEX_PCT_BOSS        := 5;

const RALLY_RANGE         := 10;
const RALLY_SECONDS       := 15;

function UseRacial( who )

	var racial_race := RaceOf( who );
	if( !racial_race )
		SendSysMessage( who, "You have no race yet. Type .race to go to the race plaza and choose one.", 3, 33 );
		return 0;
	endif
	if( !( racial_race in array{ "Orc", "Dark Elf", "Human" } ) )
		SendSysMessage( who, "Your race's ability works by itself. Double-click the virtue symbol on your paperdoll to read about it.", 3, 88 );
		return 0;
	endif
	if( !RacialMay( who ) )
		return 0;
	endif

	var racial_done := 0;
	case( racial_race )
		"Orc":		racial_done := WarCry( who );
		"Dark Elf":	racial_done := Hex_Cast( who );
		"Human":	racial_done := Rally( who );
	endcase
	if( racial_done )
		RaceSpend( who );
	endif
	return racial_done;

endfunction

function RacialMay( who )

	if( who.dead )
		SendSysMessage( who, "You can't do that while you are dead.", 3, 33 );
		return 0;
	endif
	if( !RaceReady( who ) )
		SendSysMessage( who, "You can't use that again for " + RacialTimeLeft( who ) + ".", 3, 33 );
		return 0;
	endif
	if( IsInSafeArea( who ) )
		SendSysMessage( who, "You can't do that in a safe area.", 3, 33 );
		return 0;
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ War Cry
// Every monster within range and in sight turns on the orc. Returns 0 when there is none, and costs nothing then.
function WarCry( who )

	var cry_monsters := array{};
	foreach cry_mob in ( ListMobilesInLineOfSight( who, WARCRY_RANGE ) )
		if( RacialReaches( who, cry_mob ) )
			cry_monsters.append( cry_mob );
		endif
	endforeach
	if( !cry_monsters.size() )
		SendSysMessage( who, "There is no monster close enough to hear you.", 3, 33 );
		return 0;
	endif

	who.hidden := 0;	// nobody turns on somebody they can't see
	PlaySoundEffect( who, WARCRY_SOUND );
	PrintTextAbove( who, "*lets out a war cry*" );

	var cry_held := 0;
	foreach cry_mob in cry_monsters
		if( HoldMonster( cry_mob, who, WARCRY_HOLD, WARCRY_HOLD_BOSS ) )
			cry_held += 1;
		else
			PrintTextAbovePrivate( cry_mob, "*ignores the war cry*", who );
		endif
	endforeach
	if( cry_held == 1 )
		SendSysMessage( who, "1 monster turns on you.", 3, 67 );
	else
		SendSysMessage( who, cry_held + " monsters turn on you.", 3, 67 );
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ Hex
// One monster does less damage to everybody. Whoever casts it, a monster can be hexed once every RACE_WAIT seconds.
function Hex_Cast( who )

	SendSysMessage( who, "Which monster do you want to hex?", 3, 88 );
	var hex_mob := Target( who, TGTOPT_CHECK_LOS );
	if( !hex_mob )
		return 0;
	endif
	if( !RacialMay( who ) )		// a lot can happen while the cursor is open
		return 0;
	endif
	if( !hex_mob.isA( POLCLASS_NPC ) )
		SendSysMessage( who, "You can only hex a monster.", 3, 33 );
		return 0;
	endif
	if( !RacialReaches( who, hex_mob ) )
		SendSysMessage( who, "You can only hex a monster.", 3, 33 );
		return 0;
	endif
	if( hex_mob.realm != who.realm or Distance( who, hex_mob ) > HEX_RANGE )
		SendSysMessage( who, "That is too far away.", 3, 33 );
		return 0;
	endif
	if( ReadGameClock() < CInt( GetObjProperty( hex_mob, "#HexedNext" ) ) )
		SendSysMessage( who, "It was hexed not long ago. Pick another one.", 3, 33 );
		return 0;
	endif

	var hex_pct := HEX_PCT;
	if( GetObjProperty( hex_mob, "Boss" ) or GetObjProperty( hex_mob, "SuperBoss" ) or GetObjProperty( hex_mob, "Champion" ) )
		hex_pct := HEX_PCT_BOSS;
	endif
	SetObjProperty( hex_mob, "#Hexed", array{ ReadGameClock() + HEX_SECONDS, hex_pct } );
	SetObjProperty( hex_mob, "#HexedNext", ReadGameClock() + RACE_WAIT );
	PlayObjectCenteredEffect( hex_mob, 0x374A, 10, 15 );
	PlaySoundEffect( hex_mob, 0x1FB );
	PrintTextAbove( hex_mob, "*a hex settles on it*" );
	SendSysMessage( who, "It does " + hex_pct + "% less damage for " + HEX_SECONDS + " seconds.", 3, 67 );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ Rally
// The human and their party members nearby. Whoever calls, a player can be rallied once every RACE_WAIT seconds.
function Rally( who )

	var rally_list := array{ who };
	var rally_party := who.party;
	if( rally_party )
		var rally_members := rally_party.members;
		foreach rally_one in rally_members
			if( rally_one )
				if( rally_one.serial != who.serial and rally_one.connected and !rally_one.dead and rally_one.realm == who.realm )
					if( Distance( who, rally_one ) <= RALLY_RANGE )
						rally_list.append( rally_one );
					endif
				endif
			endif
		endforeach
	endif

	var rally_count := 0;
	foreach rally_one in rally_list
		if( ReadGameClock() >= CInt( GetObjProperty( rally_one, "#RallyNext" ) ) )
			SetObjProperty( rally_one, "#Rally", ReadGameClock() + RALLY_SECONDS );
			SetObjProperty( rally_one, "#RallyNext", ReadGameClock() + RACE_WAIT );
			PlayObjectCenteredEffect( rally_one, 0x373A, 10, 15 );
			SendSysMessage( rally_one, "You do " + RACE_RALLY + "% more damage to monsters for " + RALLY_SECONDS + " seconds.", 3, 67 );
			rally_count += 1;
		elseif( rally_one.serial != who.serial )
			SendSysMessage( who, rally_one.name + " was rallied not long ago.", 3, 88 );
		endif
	endforeach
	if( !rally_count )
		SendSysMessage( who, "You were rallied not long ago.", 3, 33 );
		return 0;
	endif
	PlaySoundEffect( who, 0x1E9 );
	PrintTextAbove( who, "*rallies the party*" );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------
// Monsters only: no players, pets, hirelings, summons of a player, town NPCs or peaceful animals.
function RacialReaches( who, mob )

	if( !RaceIsMonster( mob ) )
		return 0;
	endif
	if( mob.dead or !IsMonsterSide( mob ) )
		return 0;
	endif
	var racial_side := GetObjProperty( mob, "Feud" );		// a Friend of its side (Broodkin) leaves it alone
	if( racial_side )
		if( FeudStandingOf( who, racial_side ) >= FEUD_STANDING_FRIEND )
			return 0;
		endif
	endif
	if( mob.script in array{ "tamed", "animal", "wolf", "barker", "meek", "sheep", "chicken", "cat" } )
		return ( mob.script != "tamed" and mob.warmode );	// left in peace unless it is fighting already
	endif
	return 1;

endfunction

function RacialTimeLeft( who )

	var left_seconds := CInt( GetObjProperty( who, "RacialNext" ) ) - ReadGameClock();
	if( left_seconds < 60 )
		return left_seconds + " seconds";
	endif
	var left_minutes := CInt( left_seconds / 60 );
	return left_minutes + " min " + ( left_seconds - left_minutes * 60 ) + " s";

endfunction
