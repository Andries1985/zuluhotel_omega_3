// gargoyleabilities.inc -- the gargoyles' own abilities (2026-12-22, Gargoyle designer): the super bosses' fights, the casters' and healers'
// tricks no other family has, and their short flights. Words of CProp Tricks like the orc, troll, giant, plant, undead, predator and
// daemon ones, numbers behind colons; ai/combat/orcabilities.inc calls them.
//
//  super bosses
//   champion sec secs lo hi       every sec seconds he names a champion for secs seconds: while they stand within 5 tiles of him everyone
//                                 else within 8 loses lo-hi a second; alone, the champion does (:orcs:gargchampion) (the False King)
//   foretell sec wait lo hi       every sec seconds the ground under every player within 12 tiles is marked and struck wait seconds later
//                                 (:orcs:strip) (the Blind Seer)
//   heartfire sec secs lo hi      every sec seconds, for secs seconds: players within 3 tiles of each other burn, lo-hi a second
//                                 (:orcs:heartfire) (the Voice of Passion)
//   manacle sec secs lo hi        every sec seconds a player is tied to an iron peg for secs seconds: 2 tiles at most, lo-hi a second. Three
//                                 swings break the peg (:orcs:manacle, item 0x4000FC) (the First Unchained)
//   countdown sec secs pct lo hi  every sec seconds it counts down from secs: lightning on everyone within 12 tiles, unless it lost pct% of its
//                                 health in that time (:orcs:countdown) (the Third Statue)
//   ordanord sec secs lo hi       every sec seconds the call "Ord" or "Anord": for secs seconds no weapon, or no spell, hurts him, and whoever
//                                 tries burns for lo-hi (:orcs:ordanord, include/orcdamage.inc, #Law) (the Buried King)
//   breakapart lo hi              at 80, 60, 40 and 20% health one worn piece of armour shatters: lo-hi within 3 tiles, and 10% more
//                                 damage each time (the Mountain's Heart)
//   forgeheat sec                 every sec seconds of fighting his plate is one step hotter, four at most: melee hits burn whoever strikes
//                                 (include/orcdamage.inc, #ForgeStep). 600 cold damage puts it out (Zhelkas)
//   duststorm sec secs pct lo hi  every sec seconds a sandstorm for secs seconds, 12 tiles, lo-hi a second, until she has lost pct% of her health
//                                 (:orcs:duststorm) (the Dust Queen)
//   longwinter sec secs lo hi     every sec seconds, for secs seconds: whoever has nobody within 2 tiles loses lo-hi a second. She is warm
//                                 herself (:orcs:longwinter) (the Long Winter)
//   holdgate sec secs need lo hi  every sec seconds a gate opens 5 tiles away: unless it takes need blows in the next secs seconds it
//                                 bursts, lo-hi within 10 tiles (:orcs:holdgate) (the Warden of the Gate)
//   silence sec secs              the player furthest away cannot cast for secs seconds (#Silenced, include/spelldata.inc TryToCast)
//   kindle sec secs lo hi         one player burns for secs seconds, and so does whoever comes within a tile of them (:orcs:kindle)
//   shackle sec secs              chains itself to a player: they feel a third of what is done to it, 50 a hit at most (#Shackle,
//                                 include/orcdamage.inc)
//   leech sec r pct kin           draws pct% of the health of a player within r tiles; kin 0: the healthiest one, for itself; kin 1: anyone,
//                                 for the most hurt of its clan
//   cleanse sec r                 takes poison and curses off itself and its clan within r tiles
//   litany sec r pct              prays for 3 seconds, then heals its clan within r tiles; one hit of 100 breaks it
//   mendsdead sec r               a fallen clan mate within r tiles rises once with a third of its health and drops nothing more; a carved
//                                 body cannot
//
//  Flying (CProp Flies i1, called by ai/combat/fight.inc): scripts cannot switch a monster's MoveMode, so it takes off for a moment and is
//  carried to its target, over gaps, water and low walls it can see across, and lands there.

const GARG_FLY_WAIT  := 8;	// seconds between two flights
const GARG_FLY_SPEED := 90;	// ms a tile

var garg_flies := -1;		// CProp Flies, read once
var garg_flynext := 0;
var garg_flydist := 0;
var garg_flystuck := 0;

// ------------------------------------------------------------------------------------------------ flying
// Tells the players around that it is in the air (1) or not (0): the 0x77 packet with the flying flag, and the take-off or landing move.
function GargShowFlight( gg_up )

	if( me.graphic != 0x029A and me.graphic != 0x029B )
		return 0;
	endif
	var gg_action := "000A", gg_flags := "00";
	if( gg_up )
		gg_action := "0009";
		gg_flags := "04";
	endif
	var gg_z := CInt( me.z );
	if( gg_z < 0 )
		gg_z := gg_z + 256;
	endif
	var gg_serial := GargHex( me.serial, 8 );
	var gg_move := "77" + gg_serial + GargHex( me.graphic, 4 ) + GargHex( me.x, 4 ) + GargHex( me.y, 4 ) + GargHex( gg_z, 2 ) + GargHex( me.facing, 2 ) + GargHex( me.color, 4 ) + gg_flags + "06";
	var gg_act := "E2" + gg_serial + gg_action + "0000" + "00";
	foreach gg_mob in ListMobilesNearLocation( me.x, me.y, me.z, 18, me.realm )
		if( !gg_mob.isA( POLCLASS_NPC ) )
			SendPacket( gg_mob, gg_move );
			if( gg_up != 2 )
				SendPacket( gg_mob, gg_act );
			endif
		endif
	endforeach
	return 1;

endfunction

function GargHex( gg_number, gg_digits )

	var gg_text := CStr( Hex( CInt( gg_number ) ) );
	gg_text := gg_text[3, len( gg_text ) - 2];
	while( len( gg_text ) < gg_digits )
		gg_text := "0" + gg_text;
	endwhile
	return gg_text;

endfunction

// Where to land: beside the target for a fighter, 5 or 6 tiles off for whoever shoots or casts. The spot nearest to it, or 0.
function GargLanding( gg_opp )

	var gg_low := 1, gg_high := 1;
	if( me.script != "killpcs" )
		gg_low := 5;
		gg_high := 6;
	endif
	var gg_best := 0, gg_near := 99, gg_dx, gg_dy;
	for( gg_dx := 0 - gg_high; gg_dx <= gg_high; gg_dx := gg_dx + 1 )
		for( gg_dy := 0 - gg_high; gg_dy <= gg_high; gg_dy := gg_dy + 1 )
			if( Max( Abs( gg_dx ), Abs( gg_dy ) ) >= gg_low )
				var gg_x := gg_opp.x + gg_dx, gg_y := gg_opp.y + gg_dy;
				var gg_far := CoordinateDistance( me.x, me.y, gg_x, gg_y );
				if( gg_far < gg_near )
					var gg_info := GetStandingHeight( gg_x, gg_y, gg_opp.z, me.realm );
					if( gg_info )
						if( Abs( CInt( gg_info.z ) - CInt( gg_opp.z ) ) <= 10 and !ListMobilesNearLocation( gg_x, gg_y, gg_info.z, 0, me.realm ).size() )
							if( CheckLosBetween( gg_opp.x, gg_opp.y, gg_opp.z, gg_x, gg_y, gg_info.z, me.realm ) )
								gg_near := gg_far;
								gg_best := array{ gg_x, gg_y, CInt( gg_info.z ) };
							endif
						endif
					endif
				endif
			endif
		endfor
	endfor
	return gg_best;

endfunction

// Called when it has to move (fight.inc). Takes wing when its target is more than 4 tiles away, or when it gets no closer on foot.
function GargFlight( gg_opp )

	if( garg_flies < 0 )
		garg_flies := CInt( GetObjProperty( me, "Flies" ) );
	endif
	if( !garg_flies or !gg_opp )
		return 0;
	endif
	var gg_dist := Distance( me, gg_opp );
	if( gg_dist >= garg_flydist )
		garg_flystuck := garg_flystuck + 1;
	else
		garg_flystuck := 0;
	endif
	garg_flydist := gg_dist;
	if( ReadGameClock() < garg_flynext or gg_dist < 2 or gg_dist > 14 )
		return 0;
	endif
	if( gg_dist <= 4 and garg_flystuck < 3 )
		return 0;
	endif
	if( OrcStuck() or me.dead )
		return 0;
	endif
	garg_flynext := ReadGameClock() + 2;	// no search every step when there is no way
	if( !CheckLineOfSight( me, gg_opp ) )
		return 0;
	endif
	var gg_spot := GargLanding( gg_opp );
	if( !gg_spot )
		return 0;
	endif
	var gg_x := CInt( me.x ), gg_y := CInt( me.y ), gg_z := CInt( me.z );
	var gg_steps := CoordinateDistance( gg_x, gg_y, gg_spot[1], gg_spot[2] );
	if( gg_steps < 2 )
		return 0;
	endif
	garg_flynext := ReadGameClock() + GARG_FLY_WAIT;
	garg_flystuck := 0;
	TurnToward( gg_opp );
	PlaySoundEffect( me, 0x02D2 );
	GargShowFlight( 1 );
	Sleepms( 250 );
	var gg_n;
	for( gg_n := 1; gg_n < gg_steps; gg_n := gg_n + 1 )
		if( me.dead )
			return 0;
		endif
		var gg_tox := gg_x + CInt( ( gg_spot[1] - gg_x ) * gg_n / gg_steps );
		var gg_toy := gg_y + CInt( ( gg_spot[2] - gg_y ) * gg_n / gg_steps );
		var gg_info := GetStandingHeight( gg_tox, gg_toy, me.z, me.realm );
		if( gg_info )
			gg_z := CInt( gg_info.z );
		endif
		MoveObjectToLocation( me, gg_tox, gg_toy, gg_z, me.realm, MOVEOBJECT_FORCELOCATION );
		GargShowFlight( 2 );
		Sleepms( GARG_FLY_SPEED );
	endfor
	MoveObjectToLocation( me, gg_spot[1], gg_spot[2], gg_spot[3], me.realm, MOVEOBJECT_FORCELOCATION );
	GargShowFlight( 0 );
	if( gg_opp )
		TurnToward( gg_opp );
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the words
// Stages and changes: called every turn. Returns 1 when it held the AI for a moment.
function GargAlways( gg_word )

	case( gg_word )
		"breakapart":	if( BroodStage( "BreakStage", array{ 80, 60, 40, 20 } ) )
					return GargBreaksApart();
				endif
				if( CInt( GetObjProperty( me, "BreakStage" ) ) and OrcEvery( "breakboost", 10 ) )
					OrcBoost( me, 100 + 10 * CInt( GetObjProperty( me, "BreakStage" ) ), 15 );
				endif
		"forgeheat":	GargForgeHeat();
	endcase
	return 0;

endfunction

// The timed ones, one a turn at most. Their wait is up when this is called.
function GargTimed( gg_word )

	case( gg_word )
		"champion":	return GargChampion();
		"foretell":	return GargForetell();
		"heartfire":	return GargHeartFire();
		"manacle":	return GargManacle();
		"countdown":	return GargCountdown();
		"ordanord":	return GargOrdAnord();
		"duststorm":	return GargDustStorm();
		"longwinter":	return GargLongWinter();
		"holdgate":	return GargHoldGate();
		"silence":	return GargSilence();
		"kindle":	return GargKindle();
		"shackle":	return GargShackle();
		"leech":	return GargLeech();
		"cleanse":	return GargCleanse();
		"litany":	return GargLitany();
		"mendsdead":	return GargMendsDead();
	endcase
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ super bosses
function GargChampion()

	var gg_who := BroodRandomPlayer( 8 );
	if( !gg_who )
		return 0;
	endif
	BroodSay( "names " + gg_who.name + " his champion. Champion, run!" );
	PrintTextAbovePrivate( gg_who, "*get away from him, or the others pay for it!*", gg_who );
	PlaySoundEffect( me, 0x0664 );
	Start_Script( ":orcs:gargchampion", array{ me, gg_who, OrcArg( "champion", 2, 8 ), OrcArg( "champion", 3, 25 ), OrcArg( "champion", 4, 35 ) } );
	return 1;

endfunction

function GargForetell()

	var gg_tiles := array{};
	foreach gg_mob in BroodPlayers( 12 )
		gg_tiles.append( array{ gg_mob.x, gg_mob.y, gg_mob.z } );
	endforeach
	if( !gg_tiles.size() )
		return 0;
	endif
	BroodSay( "sees where you will die. Do not be there!" );
	PlaySoundEffect( me, 0x01EC );
	Start_Script( ":orcs:strip", array{ me, gg_tiles, me.realm, OrcArg( "foretell", 2, 5 ) * 1000, OrcArg( "foretell", 3, 110 ), OrcArg( "foretell", 4, 150 ), "", 1153 } );
	return 1;

endfunction

function GargHeartFire()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "sets every heart alight. Spread out!" );
	PlaySoundEffect( me, 0x0208 );
	Start_Script( ":orcs:heartfire", array{ me, OrcArg( "heartfire", 2, 8 ), OrcArg( "heartfire", 3, 25 ), OrcArg( "heartfire", 4, 35 ) } );
	return 1;

endfunction

function GargManacle()

	var gg_who := BroodRandomPlayer( 8 );
	if( !gg_who )
		return 0;
	endif
	if( !CheckLineOfSight( me, gg_who ) )
		return 0;
	endif
	var gg_secs := OrcArg( "manacle", 2, 12 );
	var gg_peg := OrcThing( "peg", 0x4000FC, gg_who.x, gg_who.y, gg_secs );
	if( !gg_peg )
		return 0;
	endif
	BroodSay( "chains " + gg_who.name + " to the ground. Break the peg!" );
	PlaySoundEffect( gg_who, 0x0234 );
	PlayMovingEffect( me, gg_who, 0x1A07, 8, 0, 0 );
	SetObjProperty( gg_who, "#NoTravelUntil", ReadGameClock() + gg_secs );
	Start_Script( ":orcs:manacle", array{ me, gg_who, gg_peg, gg_secs, OrcArg( "manacle", 3, 25 ), OrcArg( "manacle", 4, 35 ) } );
	return 1;

endfunction

function GargCountdown()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "begins to count. Hit it hard, make it lose count!" );
	Start_Script( ":orcs:countdown", array{ me, OrcArg( "countdown", 2, 8 ), OrcArg( "countdown", 3, 3 ), OrcArg( "countdown", 4, 110 ), OrcArg( "countdown", 5, 150 ) } );
	return 1;

endfunction

function GargOrdAnord()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	var gg_law := RandomInt( 2 ) + 1;
	if( gg_law == 1 )
		BroodSay( "calls: ORD! Put your weapons down!" );
	else
		BroodSay( "calls: ANORD! Not one spell!" );
	endif
	PlaySoundEffect( me, 0x0300 );
	Start_Script( ":orcs:ordanord", array{ me, gg_law, OrcArg( "ordanord", 2, 8 ), OrcArg( "ordanord", 3, 110 ), OrcArg( "ordanord", 4, 150 ) } );
	return 1;

endfunction

function GargBreaksApart()

	foreach gg_item in ListEquippedItems( me )
		if( gg_item.isA( POLCLASS_ARMOR ) )
			DestroyItem( gg_item );
			break;
		endif
	endforeach
	BroodSay( "breaks apart: a piece of its armour shatters!" );
	PlaySoundEffect( me, 0x0307 );
	PlayObjectCenteredEffect( me, 0x36BD, 10, 20 );
	foreach gg_mob in OrcReached( me.x, me.y, me.z, 3, me.realm )
		PlayMovingEffect( me, gg_mob, 0x1363, 7, 0, 0 );
		OrcHurt( gg_mob, me, OrcArg( "breakapart", 1, 110 ), OrcArg( "breakapart", 2, 150 ), "Earth" );
	endforeach
	OrcBoost( me, 100 + 10 * CInt( GetObjProperty( me, "BreakStage" ) ), 15 );
	return 1;

endfunction

// Recolours what he wears: 0 puts his own iron back.
function GargHeatColour( gg_step )

	foreach gg_item in ListEquippedItems( me )
		if( gg_item.isA( POLCLASS_ARMOR ) )
			if( GetObjProperty( gg_item, "ColdColour" ) == error )
				SetObjProperty( gg_item, "ColdColour", CInt( gg_item.color ) );
			endif
			case( gg_step )
				0:	gg_item.color := CInt( GetObjProperty( gg_item, "ColdColour" ) );
				1:	gg_item.color := 1157;
				2:	gg_item.color := 1358;
				3:	gg_item.color := 1161;
				default: gg_item.color := 1260;
			endcase
		endif
	endforeach
	return 1;

endfunction

function GargForgeHeat()

	var gg_step := CInt( GetObjProperty( me, "#ForgeStep" ) );
	if( gg_step )
		if( CInt( GetObjProperty( me, "#BroodCold" ) ) >= 600 )
			EraseObjProperty( me, "#BroodCold" );
			EraseObjProperty( me, "#ForgeStep" );
			EraseObjProperty( me, "#RedHotUntil" );
			brood_next["forgeheat"] := ReadGameClock() + OrcArg( "forgeheat", 1, 20 );
			PlayObjectCenteredEffect( me, 0x3728, 10, 20 );
			PlaySoundEffect( me, 0x0231 );
			BroodSay( "goes black in a cloud of steam" );
			return GargHeatColour( 0 );
		endif
		SetObjProperty( me, "#RedHotUntil", ReadGameClock() + 10 );	// include/orcdamage.inc: as hot as the step says
	endif
	if( gg_step >= 4 )
		return 0;
	endif
	if( !BroodReady( "forgeheat", OrcArg( "forgeheat", 1, 20 ) ) )
		return 0;
	endif
	gg_step := gg_step + 1;
	SetObjProperty( me, "#ForgeStep", gg_step );
	SetObjProperty( me, "#RedHotUntil", ReadGameClock() + 10 );
	EraseObjProperty( me, "#BroodCold" );	// the cold counts from the last step
	case( gg_step )
		1:	BroodSay( "grows warm" );
		2:	BroodSay( "glows red: striking him burns" );
		3:	BroodSay( "glows orange: striking him burns badly" );
		4:	BroodSay( "is white hot. Quench him with cold!" );
	endcase
	PlaySoundEffect( me, 0x0208 );
	return GargHeatColour( gg_step );

endfunction

function GargDustStorm()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "calls the sand down. Hit her until it stops!" );
	PlaySoundEffect( me, 0x0015 );
	Start_Script( ":orcs:duststorm", array{ me, OrcArg( "duststorm", 2, 15 ), OrcArg( "duststorm", 3, 4 ), OrcArg( "duststorm", 4, 25 ), OrcArg( "duststorm", 5, 35 ) } );
	return 1;

endfunction

function GargLongWinter()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "brings the cold down. Stand together!" );
	PlaySoundEffect( me, 0x0015 );
	Start_Script( ":orcs:longwinter", array{ me, OrcArg( "longwinter", 2, 8 ), OrcArg( "longwinter", 3, 40 ), OrcArg( "longwinter", 4, 60 ) } );
	return 1;

endfunction

function GargHoldGate()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	var gg_spot := DaemonSpot( me.x, me.y, me.z, 4, 5 );
	if( !gg_spot )
		return 0;
	endif
	BroodSay( "lets a gate open. Strike it shut!" );
	PlaySoundEffect( me, 0x020E );
	Start_Script( ":orcs:holdgate", array{ me, gg_spot, me.realm, OrcArg( "holdgate", 2, 10 ), OrcArg( "holdgate", 3, 5 ), OrcArg( "holdgate", 4, 110 ), OrcArg( "holdgate", 5, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ casters and healers
function GargSilence()

	var gg_who := OrcFurthest( 1, 10 );
	if( !gg_who )
		return 0;
	endif
	BroodSay( OrcWords( "Silence", "calls for silence in court" ) );
	SetObjProperty( gg_who, "#Silenced", ReadGameClock() + OrcArg( "silence", 2, 4 ) );	// include/spelldata.inc TryToCast
	PrintTextAbove( gg_who, "*" + gg_who.name + " is silenced*" );
	PlaySoundEffect( gg_who, 0x01E1 );
	return 1;

endfunction

function GargKindle()

	var gg_who := BroodRandomPlayer( 10 );
	if( !gg_who )
		return 0;
	endif
	BroodSay( OrcWords( "Kindle", "sets " + gg_who.name + " on fire. Keep away from them!" ) );
	Start_Script( ":orcs:kindle", array{ me, gg_who, OrcArg( "kindle", 2, 6 ), OrcArg( "kindle", 3, 15 ), OrcArg( "kindle", 4, 25 ) } );
	return 1;

endfunction

function GargShackle()

	var gg_who := BroodRandomPlayer( 8 );
	if( !gg_who )
		return 0;
	endif
	BroodSay( OrcWords( "Shackle", "shares its shackle with " + gg_who.name + ". Hold your fire!" ) );
	SetObjProperty( me, "#Shackle", array{ CInt( gg_who.serial ), ReadGameClock() + OrcArg( "shackle", 2, 8 ) } );	// include/orcdamage.inc
	PlayMovingEffect( me, gg_who, 0x1A07, 8, 0, 0 );
	PlaySoundEffect( gg_who, 0x0234 );
	PrintTextAbovePrivate( gg_who, "*what they do to it, you feel too*", gg_who );
	return 1;

endfunction

function GargLeech()

	var gg_who := 0, gg_to := me, gg_kin := OrcArg( "leech", 4 );
	if( gg_kin )
		foreach gg_mob in OrcMates( 10 )
			if( GetHp( gg_mob ) * 100 / GetMaxHp( gg_mob ) < GetHp( gg_to ) * 100 / GetMaxHp( gg_to ) )
				gg_to := gg_mob;
			endif
		endforeach
	endif
	if( GetHp( gg_to ) >= GetMaxHp( gg_to ) )
		return 0;
	endif
	foreach gg_mob in BroodPlayers( OrcArg( "leech", 2, 8 ) )
		if( CheckLineOfSight( me, gg_mob ) )
			if( !gg_who )
				gg_who := gg_mob;
			elseif( GetHp( gg_mob ) > GetHp( gg_who ) )
				gg_who := gg_mob;
			endif
		endif
	endforeach
	if( !gg_who )
		return 0;
	endif
	var gg_drawn := CInt( GetMaxHp( gg_who ) * OrcArg( "leech", 3, 5 ) / 100 );
	if( gg_drawn >= GetHp( gg_who ) )
		gg_drawn := CInt( GetHp( gg_who ) ) - 1;	// it never kills
	endif
	if( gg_drawn < 1 )
		return 0;
	endif
	if( gg_kin )
		BroodSay( OrcWords( "Leech", "draws blood from " + gg_who.name + " for its own" ) );
	else
		BroodSay( OrcWords( "Leech", "drinks from " + gg_who.name + " from afar" ) );
	endif
	ApplyRawDamage( gg_who, gg_drawn );
	HealDamage( gg_to, gg_drawn );
	PlayMovingEffect( gg_who, gg_to, 0x122A, 6, 0, 0 );
	PlaySoundEffect( gg_who, 0x01F9 );
	PlayObjectCenteredEffect( gg_to, 0x376A, 9, 32 );
	return 1;

endfunction

function GargCleanse()

	var gg_all := OrcMates( OrcArg( "cleanse", 2, 6 ) ), gg_done := 0;
	gg_all.append( me );
	foreach gg_mob in gg_all
		var gg_did := 0;
		if( GetObjProperty( gg_mob, "poison" ) or gg_mob.poisoned )
			CurePoison( gg_mob );
			gg_did := 1;
		endif
		Set_Critical( 1 );
		var gg_mods := GetObjProperty( gg_mob, "#mods" );
		if( TypeOf( gg_mods ) == "Array" )
			var gg_keep := array{}, gg_ended := 0;
			foreach gg_mod in gg_mods
				if( CInt( gg_mod[2] ) < 0 and ( CStr( gg_mod[1] ) in array{ "str", "dex", "int", "all", "ar" } ) )
					UndoTheMod( gg_mob, gg_mod[1], gg_mod[2] );
					gg_ended := 1;
				else
					gg_keep.append( gg_mod );
				endif
			endforeach
			if( gg_ended )
				gg_did := 1;
				if( gg_keep.size() )
					SetObjProperty( gg_mob, "#mods", gg_keep );
				else
					EraseObjProperty( gg_mob, "#mods" );
				endif
			endif
		endif
		Set_Critical( 0 );
		if( gg_did )
			gg_done := gg_done + 1;
			PlayObjectCenteredEffect( gg_mob, 0x373A, 10, 15 );
		endif
	endforeach
	if( !gg_done )
		return 0;
	endif
	BroodSay( OrcWords( "Cleanse", "passes the smelling salts round" ) );
	PlaySoundEffect( me, 0x01E0 );
	return 1;

endfunction

function GargLitany()

	var gg_all := OrcMates( OrcArg( "litany", 2, 6 ) ), gg_hurt := 0;
	gg_all.append( me );
	foreach gg_mob in gg_all
		if( GetHp( gg_mob ) < GetMaxHp( gg_mob ) )
			gg_hurt := 1;
		endif
	endforeach
	if( !gg_hurt )
		return 0;
	endif
	SetObjProperty( me, "#BroodMaxHit", 0 );	// include/brooddamage.inc
	BroodSay( OrcWords( "Litany", "begins to pray out loud. Break it with one hard blow!" ) );
	PlaySoundEffect( me, 0x024A );
	var gg_n;
	for( gg_n := 1; gg_n <= 6; gg_n := gg_n + 1 )
		Sleepms( 500 );
		if( me.dead )
			return 1;
		endif
		if( CInt( GetObjProperty( me, "#BroodMaxHit" ) ) >= 100 )
			EraseObjProperty( me, "#BroodMaxHit" );
			BroodSay( "loses its place in the prayer" );
			return 1;
		endif
	endfor
	EraseObjProperty( me, "#BroodMaxHit" );
	foreach gg_mob in gg_all
		if( gg_mob and !gg_mob.dead )
			HealDamage( gg_mob, CInt( GetMaxHp( gg_mob ) * OrcArg( "litany", 3, 8 ) / 100 ) );
			PlayObjectCenteredEffect( gg_mob, 0x376A, 9, 32 );
		endif
	endforeach
	PlaySoundEffect( me, 0x01F2 );
	return 1;

endfunction

// Not a boss, and nobody who got up once already.
function GargMendsDead()

	var gg_clan := GetObjProperty( me, "Clan" );
	if( !gg_clan )
		return 0;
	endif
	foreach gg_item in ListItemsNearLocation( me.x, me.y, me.z, OrcArg( "mendsdead", 2, 8 ), me.realm )
		if( gg_item.isA( POLCLASS_CORPSE ) )
			if( GetObjProperty( gg_item, "Clan" ) == gg_clan and !GetObjProperty( gg_item, "cut" ) and !GetObjProperty( gg_item, "#BroodRaised" ) )
				var gg_name := CStr( GetObjProperty( gg_item, "npctemplate" ) );
				if( !GetObjProperty( gg_item, "LeaderSerial" ) and !GetObjProperty( gg_item, "Boss" ) and !GetObjProperty( gg_item, "SuperBoss" ) and !GetObjProperty( gg_item, "LesserBoss" ) )
					SetObjProperty( gg_item, "#BroodRaised", 1 );	// the corpse and its loot stay
					var gg_npc := BroodHelper( gg_name, gg_item.x, gg_item.y, gg_item.z );
					if( gg_npc )
						gg_npc.saveonexit := 0;
						SetHp( gg_npc, CInt( GetMaxHp( gg_npc ) / 3 ) );
						PrintTextAbove( gg_npc, "*gets up again*" );	// no name: an orc has not picked its own yet
						PlayObjectCenteredEffect( gg_npc, 0x376A, 10, 30 );
						BroodSay( OrcWords( "Mends", "stitches the dead back together" ) );
						PlaySoundEffect( me, 0x01FB );
						return 1;
					endif
				endif
			endif
		endif
	endforeach
	brood_next["mendsdead"] := ReadGameClock() + 5;	// nobody to raise: it looks again soon
	return 0;

endfunction
