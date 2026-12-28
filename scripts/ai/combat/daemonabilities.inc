// daemonabilities.inc -- the daemon super bosses' own fights (2026-12-21, Daemon designer). Words of CProp Tricks like the orc, troll,
// giant, plant, undead and predator ones, numbers behind colons; ai/combat/orcabilities.inc calls them. The rest of the daemons'
// abilities are orc, troll and Broodkin words.
//
//   rifts sec secs lo hi        every sec seconds three burning rifts (one for a lone player) open near the players for secs seconds
//                               (:orcs:rifts). Two blows close one; each one left open does lo-hi within 10 tiles of him (the Abyssal Infernal)
//   virtuebane sec secs lo hi   every sec seconds he turns one Virtue against the players for secs seconds (:orcs:virtuebane).
//                               Compassion: healing turns to harm. Valor: standing still hurts lo-hi. Humility: half of every blow on him
//                               comes back (Virtuebane)
//   doomchain sec secs lo hi    every sec seconds the two players nearest him are chained together for secs seconds; more than 3 tiles
//                               apart both lose lo-hi a second. One player alone is chained to him (:orcs:doomchain) (the Dark Father)
//   veiltear sec secs lo hi     every sec seconds a tear opens 5 tiles away: it drags everyone within 8 tiles a step closer each second and
//                               shuts after secs seconds on whoever is within 2 tiles, lo-hi (:orcs:veiltear) (the Slasher of Veils)
//   standstill sec secs lo hi   every sec seconds "Stand still!": whoever moves in the next secs seconds is struck for lo-hi
//                               (:orcs:judgement) (the Fallen Angel)
//   naughty sec secs            every sec seconds one player is on the list for secs seconds: their blows do nothing to him and half comes
//                               back on them (CProp #Naughty, read by include/orcdamage.inc) (Krampus)
//   stampede sec lo hi          every sec seconds she charges three players one after the other, the furthest first (Dread Horn)
//   airbubble sec secs pct      every sec seconds the sea closes over everyone within 12 tiles: unless the bubble of air is burst with two
//                               blows within secs seconds they lose pct% of their health (:orcs:airbubble) (Osiredon)
//   brambles sec secs lo hi     every sec seconds a ring of thorns 5 tiles round her for secs seconds tears whoever stands in it, lo-hi
//                               every 2 seconds (:orcs:brambles) (Lady Melisande)

// A walkable spot between dm_low and dm_high tiles from a place, in sight of it. array{ x, y, z } or 0.
function DaemonSpot( dm_x, dm_y, dm_z, dm_low, dm_high )

	var dm_n;
	for( dm_n := 1; dm_n <= 20; dm_n := dm_n + 1 )
		var dm_dx := RandomInt( dm_high * 2 + 1 ) - dm_high, dm_dy := RandomInt( dm_high * 2 + 1 ) - dm_high;
		if( Max( Abs( dm_dx ), Abs( dm_dy ) ) >= dm_low )
			var dm_info := GetStandingHeight( dm_x + dm_dx, dm_y + dm_dy, dm_z, me.realm );
			if( dm_info )
				if( CheckLosBetween( dm_x, dm_y, dm_z, dm_x + dm_dx, dm_y + dm_dy, dm_info.z, me.realm ) )
					return array{ dm_x + dm_dx, dm_y + dm_dy, dm_info.z };
				endif
			endif
		endif
	endfor
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ timed
function DaemonRifts()

	var dm_near := BroodPlayers( 10 );
	if( !dm_near.size() )
		return 0;
	endif
	var dm_spots := array{}, dm_n, dm_many := 3;
	if( dm_near.size() == 1 )
		dm_many := 1;
	endif
	for( dm_n := 1; dm_n <= dm_many; dm_n := dm_n + 1 )
		var dm_who := dm_near[RandomInt( dm_near.size() ) + 1];
		var dm_spot := DaemonSpot( dm_who.x, dm_who.y, dm_who.z, 2, 4 );
		if( dm_spot )
			dm_spots.append( dm_spot );
		endif
	endfor
	if( !dm_spots.size() )
		return 0;
	endif
	BroodSay( "tears the ground open. Strike the rifts shut!" );
	PlaySoundEffect( me, 0x0208 );
	Start_Script( ":orcs:rifts", array{ me, dm_spots, me.realm, OrcArg( "rifts", 2, 6 ), OrcArg( "rifts", 3, 60 ), OrcArg( "rifts", 4, 90 ) } );
	return 1;

endfunction

function DaemonVirtueBane()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	var dm_secs := OrcArg( "virtuebane", 2, 8 );
	var dm_which := RandomInt( 3 ) + 1;
	case( dm_which )
		1:	BroodSay( "spits on Compassion: healing will hurt you!" );
		2:	BroodSay( "mocks your Valor: stand still and burn!" );
		3:	BroodSay( "laughs at Humility: strike him and be struck!" );
			SetObjProperty( me, "#GuardUntil", ReadGameClock() + dm_secs );	// include/orcdamage.inc
	endcase
	PlaySoundEffect( me, 0x0300 );
	PlayObjectCenteredEffect( me, 0x375A, 10, 30 );
	if( dm_which < 3 )
		Start_Script( ":orcs:virtuebane", array{ me, dm_which, dm_secs, OrcArg( "virtuebane", 3, 40 ), OrcArg( "virtuebane", 4, 60 ) } );
	endif
	return 1;

endfunction

function DaemonDoomChain()

	var dm_first := 0, dm_second := 0;
	foreach dm_mob in BroodPlayers( 10 )
		if( !dm_first )
			dm_first := dm_mob;
		elseif( Distance( me, dm_mob ) < Distance( me, dm_first ) )
			dm_second := dm_first;
			dm_first := dm_mob;
		elseif( !dm_second )
			dm_second := dm_mob;
		elseif( Distance( me, dm_mob ) < Distance( me, dm_second ) )
			dm_second := dm_mob;
		endif
	endforeach
	if( !dm_first )
		return 0;
	endif
	if( dm_second )
		BroodSay( "chains " + dm_first.name + " to " + dm_second.name + ". Stay together!" );
	else
		dm_second := me;
		BroodSay( "chains " + dm_first.name + " to his own hand. There is no running!" );
	endif
	PlaySoundEffect( dm_first, 0x0234 );
	Start_Script( ":orcs:doomchain", array{ me, dm_first, dm_second, OrcArg( "doomchain", 2, 10 ), OrcArg( "doomchain", 3, 25 ), OrcArg( "doomchain", 4, 35 ) } );
	return 1;

endfunction

function DaemonVeilTear()

	if( !BroodPlayers( 10 ).size() )
		return 0;
	endif
	var dm_spot := DaemonSpot( me.x, me.y, me.z, 4, 5 );
	if( !dm_spot )
		return 0;
	endif
	BroodSay( "slashes the Veil. Get away from the tear!" );
	PlaySoundEffect( me, 0x0634 );
	Start_Script( ":orcs:veiltear", array{ me, dm_spot, me.realm, OrcArg( "veiltear", 2, 5 ), OrcArg( "veiltear", 3, 110 ), OrcArg( "veiltear", 4, 150 ) } );
	return 1;

endfunction

function DaemonJudgement()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "raises his hand: STAND STILL!" );
	PlaySoundEffect( me, 0x01FB );
	Start_Script( ":orcs:judgement", array{ me, OrcArg( "standstill", 2, 3 ), OrcArg( "standstill", 3, 110 ), OrcArg( "standstill", 4, 150 ) } );
	return 1;

endfunction

function DaemonNaughty()

	var dm_near := BroodPlayers( 12 );
	if( !dm_near.size() )
		return 0;
	endif
	var dm_who := dm_near[RandomInt( dm_near.size() ) + 1], dm_secs := OrcArg( "naughty", 2, 10 );
	SetObjProperty( me, "#Naughty", array{ CInt( dm_who.serial ), ReadGameClock() + dm_secs } );
	BroodSay( "reads his list: " + dm_who.name + " has been naughty" );
	PrintTextAbovePrivate( dm_who, "*you are on the list: do not hit him!*", dm_who );
	PlayObjectCenteredEffect( dm_who, 0x376A, 10, 40 );
	return 1;

endfunction

function DaemonStampede()

	if( OrcStuck() )
		return 0;
	endif
	var dm_left := array{};
	foreach dm_mob in BroodPlayers( 10 )
		if( Distance( me, dm_mob ) >= 2 and CheckLineOfSight( me, dm_mob ) )
			dm_left.append( dm_mob );
		endif
	endforeach
	if( !dm_left.size() )
		return 0;
	endif
	BroodSay( "paws the ground. Out of her way!" );
	var dm_way := struct{ "ms" := 1200, "lo" := OrcArg( "stampede", 2, 110 ), "hi" := OrcArg( "stampede", 3, 150 ), "reach" := 10, "hold" := 0, "drain" := 0 };
	var dm_run;
	for( dm_run := 1; dm_run <= 3; dm_run := dm_run + 1 )
		var dm_far := 0, dm_at := 0, dm_n;
		for( dm_n := 1; dm_n <= dm_left.size(); dm_n := dm_n + 1 )
			var dm_who := dm_left[dm_n];
			if( dm_who and !dm_who.dead )
				if( Distance( me, dm_who ) <= 12 )
					if( !dm_far )
						dm_far := dm_who;
						dm_at := dm_n;
					elseif( Distance( me, dm_who ) > Distance( me, dm_far ) )
						dm_far := dm_who;
						dm_at := dm_n;
					endif
				endif
			endif
		endfor
		if( !dm_far )
			break;
		endif
		dm_left.erase( dm_at );
		OrcCharge( dm_far, dm_way );
		if( me.dead or OrcStuck() )
			break;
		endif
	endfor
	return 1;

endfunction

function DaemonAirBubble()

	var dm_near := BroodPlayers( 12 );
	if( !dm_near.size() )
		return 0;
	endif
	var dm_who := dm_near[RandomInt( dm_near.size() ) + 1];
	var dm_spot := DaemonSpot( dm_who.x, dm_who.y, dm_who.z, 2, 4 );
	if( !dm_spot )
		dm_spot := array{ dm_who.x, dm_who.y, dm_who.z };
	endif
	BroodSay( "drags the sea over you. Burst the bubble of air!" );
	PlaySoundEffect( me, 0x0026 );
	Start_Script( ":orcs:airbubble", array{ me, dm_spot, me.realm, OrcArg( "airbubble", 2, 6 ), OrcArg( "airbubble", 3, 25 ) } );
	return 1;

endfunction

function DaemonBrambles()

	if( !BroodPlayers( 10 ).size() )
		return 0;
	endif
	BroodSay( "calls up a ring of thorns. Choose your side!" );
	PlaySoundEffect( me, 0x0222 );
	Start_Script( ":orcs:brambles", array{ me, me.x, me.y, me.z, me.realm, OrcArg( "brambles", 2, 10 ), OrcArg( "brambles", 3, 60 ), OrcArg( "brambles", 4, 85 ) } );
	return 1;

endfunction
