// trollabilities.inc -- the troll tribes' own abilities (2026-12-18, Trolls designer). Words of CProp Tricks like the orc ones, numbers
// behind colons; ai/combat/orcabilities.inc calls them. Every troll also has the orc word "moss" (troll blood: 1% every 2 s, fire stops it).
// A helper it calls (CProp CallTemplate) carries CProp noloot and LeaderSerial: it drops nothing and leaves when its caller is gone.
//
//   rime lo hi                  every 2 s cold (Water) on everyone within 1 tile, half within 2; a lit campfire within 3 tiles stops it
//   freezebreath sec len lo hi hold   a cone of cold (Water) len long in front; hold seconds held (Free Action prevents the hold)
//   remembersfire sec           turns on whoever burned it most in the last 10 s (CProp RemembersFire i1, include/orcdamage.inc)
//   children n                  at 75, 50 and 25% health n of CallTemplate climb out beside it
//   oath sec n most             below half health n of CallTemplate every sec seconds, most alive at once
//   bellow n                    the first time it fights, n of CallTemplate come to it
//   hoardcarrier r              hit it: every tribe mate within r turns on the player and does 25% more for 20 s (needs CProp HitHook)
//   hoardfever sec lo hi pct    below pct% health rubies at up to three players: red fire within 2 tiles after 2 s (its extra rubies are in its loot group)
//   everythingred sec r         points at the player within r who wears the most red: every tribe mate within r turns on them
//   rubies r                    at 75, 50 and 25% health: 5% health and 5% armour for every Hoardkeeper within r
//   stew r pct                  while it lives every tribe mate within r, and itself, heals pct% every 2 seconds
//   earthshaker sec r lo hi push stun   crouches 1.5 s, then everyone within r is hurt, thrown push tiles back and stunned stun seconds
//   twoatonce sec               two players within 2 tiles: both take its weapon hit and are stunned for 2 seconds
//   dream sec r secs            the player furthest away within r sleeps secs seconds; any damage wakes them, Free Action does not help
//   longsleep r                 at 75, 50 and 25% health: asleep 10 s and takes no damage; one player within r falls asleep every second for 3 s
//   oldmagic sec len lo hi      lines of lightning len long in the four directions
//   theywere r                  tribe mates within r take a quarter less damage while it lives
//   broadside lo hi             at 75, 50 and 25% health: three rounds of cannonballs in 6 seconds around every player within 12
//   rally r                     at a quarter of its health tribe mates within r come, and take a quarter less damage while it lives
//   toll r                      the first time it fights it shouts "Pay the toll!": tribe mates within r come. It never takes anything.
//   game                        turns on whoever a marker of its tribe made "it" (the Stonecasters, :combat:markhit)

// ------------------------------------------------------------------------------------------------ helpers
// Calls ta_count of CProp CallTemplate beside it. They drop nothing, are never saved and leave with their caller. Returns their serials.
function TrollCall( ta_count, ta_text, ta_opp )

	var ta_made := array{};
	if( !GetObjProperty( me, "CallTemplate" ) )
		return ta_made;
	endif
	var ta_template := CStr( GetObjProperty( me, "CallTemplate" ) );
	BroodSay( ta_text );
	var ta_n;
	for( ta_n := 1; ta_n <= ta_count; ta_n := ta_n + 1 )
		var ta_mob := CreateNpcFromTemplate( ta_template, me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z, 0, me.realm );
		if( !ta_mob )
			ta_mob := CreateNpcFromTemplate( ta_template, me.x, me.y, me.z, 0, me.realm );	// a slope or a wall beside it: on its own tile
		endif
		if( ta_mob )
			ta_mob.saveonexit := 0;
			SetObjProperty( ta_mob, "noloot", 1 );
			SetObjProperty( ta_mob, "LeaderSerial", me.serial );
			RestartScript( ta_mob );	// its AI reads LeaderSerial at start
			if( ta_opp )
				OrcSendAt( ta_mob, ta_opp );
			endif
			ta_made.append( ta_mob.serial );
		endif
	endfor
	return ta_made;

endfunction

// Held, slept or stunned for a while; see pkg/opt/orcs/trollsleep.src. ta_wake 1: any damage ends it.
function TrollSleep( ta_who, ta_secs, ta_wake, ta_text )

	if( !ta_who )
		return 0;
	endif
	return Start_Script( ":orcs:trollsleep", array{ ta_who, ta_secs, ta_wake, ta_text } );

endfunction

function TrollHold( ta_who, ta_secs )

	if( ta_secs < 1 or !ta_who )
		return 0;
	endif
	if( ta_who.dead )
		return 0;
	endif
	if( GetObjProperty( ta_who, "FreeAction" ) )
		PrintTextAbove( ta_who, "*" + ta_who.name + " shakes off the frost*" );
		return 0;
	endif
	if( !CanMod( ta_who, "p" ) )
		return 0;
	endif
	DoTempMod( ta_who, "p", 1, ta_secs );
	return 1;

endfunction

// The red hues of the client's hue file (hues.mul: strong red, neither dark nor pale), as from-to pairs of item colours.
function TrollRedHues()

	return array{ 32, 35, 37, 40, 132, 134, 137, 139, 232, 234, 237, 239, 332, 333, 337, 338, 432, 433, 437, 438, 1157, 1157, 1172, 1172,
		1179, 1179, 1194, 1194, 1197, 1200, 1207, 1209, 1295, 1295, 1395, 1395, 1462, 1462, 1496, 1496, 1567, 1567, 1570, 1570,
		1615, 1615, 1617, 1618, 1626, 1627, 1633, 1636, 1643, 1645, 1652, 1654, 1670, 1670, 1683, 1683, 1694, 1694, 1770, 1771,
		1774, 1779, 1909, 1909, 1913, 1913, 1945, 1945, 1948, 1948, 1955, 1955, 1972, 1972, 1989, 1989, 1995, 1995, 2027, 2027,
		2029, 2029, 2046, 2046, 2058, 2058, 2075, 2075, 2097, 2100, 2117, 2118, 2166, 2166, 2188, 2188, 2252, 2252, 2268, 2268,
		2278, 2278, 2289, 2289, 2320, 2320, 2323, 2324, 2327, 2327, 2335, 2335, 2341, 2341, 2362, 2362, 2365, 2365, 2383, 2383,
		2396, 2396, 2437, 2437, 2456, 2456, 2465, 2465, 2493, 2493, 2504, 2504, 2512, 2512, 2517, 2517, 2531, 2531, 2533, 2533,
		2535, 2535, 2550, 2550, 2563, 2563, 2567, 2567, 2571, 2572, 2574, 2575, 2579, 2579, 2587, 2587, 2627, 2627, 2629, 2629,
		2646, 2646, 2649, 2650, 2662, 2662, 2666, 2666, 2673, 2673, 2683, 2683, 2689, 2689, 2710, 2710, 2720, 2720, 2757, 2757,
		2790, 2790, 2793, 2793, 2814, 2814, 2817, 2817, 2823, 2823, 2826, 2826, 2833, 2833, 2836, 2836, 2913, 2913, 2922, 2922,
		2940, 2940 };

endfunction

function TrollIsRed( ta_colour )

	ta_colour := CInt( ta_colour ) & 0x3FFF;
	if( !ta_colour )
		return 0;
	endif
	var ta_pairs := TrollRedHues();
	var ta_i;
	for( ta_i := 1; ta_i < ta_pairs.size(); ta_i := ta_i + 2 )
		if( ta_colour >= ta_pairs[ta_i] and ta_colour <= ta_pairs[ta_i + 1] )
			return 1;
		endif
	endfor
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ always on, in a fight
function TrollRime()

	if( !OrcEvery( "rime", 2 ) )
		return 0;
	endif
	var ta_lo := OrcArg( "rime", 1, 10 ), ta_hi := OrcArg( "rime", 2, 15 );
	var ta_hit := 0;
	foreach ta_mob in OrcReached( me.x, me.y, me.z, 2, me.realm )
		if( OrcCampfire( ta_mob ) )
			continue;
		endif
		if( Distance( me, ta_mob ) <= 1 )
			OrcHurt( ta_mob, me, ta_lo, ta_hi, "Water" );
		else
			OrcHurt( ta_mob, me, CInt( ta_lo / 2 ), CInt( ta_hi / 2 ), "Water" );
		endif
		ta_hit := ta_hit + 1;
	endforeach
	if( ta_hit )
		PlayObjectCenteredEffect( me, 0x376A, 10, 10 );
	endif
	return 0;	// never holds the AI

endfunction

function TrollBellow( ta_opp )

	if( !ta_opp or me.hidden )
		return 0;
	endif
	if( GetObjProperty( me, "Bellowed" ) )
		return 0;
	endif
	SetObjProperty( me, "Bellowed", 1 );	// a plain CProp: an AI restart never calls a second pair
	TrollCall( OrcArg( "bellow", 1, 2 ), OrcWords( "Bellow", "bellows for help" ), ta_opp );
	return 0;

endfunction

function TrollRubies()

	var ta_keepers := 0;
	foreach ta_mob in OrcMates( OrcArg( "rubies", 1, 12 ) )
		if( ta_mob.npctemplate == "redhoardkeeper" )
			ta_keepers := ta_keepers + 1;
		endif
	endforeach
	if( !ta_keepers )
		BroodSay( "reaches for the hoard, but no keeper brings it" );
		return 0;
	endif
	BroodSay( "pulls rubies from the hoard and grows" );
	HealDamage( me, CInt( GetMaxHp( me ) * 5 * ta_keepers / 100 ) );
	var ta_base := me.ar - me.ar_mod;
	me.ar_mod := me.ar_mod + CInt( ta_base * 5 * ta_keepers / 100 );
	return 1;

endfunction

function TrollLongSleep( ta_opp )

	BroodSay( OrcWords( "Sleep", "falls asleep, and the dream spreads" ) );
	SetObjProperty( me, "#SleepUntil", ReadGameClock() + 10 );	// include/orcdamage.inc: nothing reaches it
	Start_Script( ":orcs:dreamspread", array{ me, OrcArg( "longsleep", 1, 12 ), 10, 3 } );
	return OrcStandStill( ta_opp, 10 );

endfunction

function TrollBroadside()

	BroodSay( OrcWords( "Broadside", "roars: Broadside!" ) );
	Start_Script( ":orcs:broadside", array{ me, OrcArg( "broadside", 1, 90 ), OrcArg( "broadside", 2, 120 ) } );
	return 1;

endfunction

function TrollRally( ta_opp )

	if( BroodStage( "RallyStage", array{ 25 } ) )
		BroodSay( OrcWords( "Rally", "roars for the tribe" ) );
		if( ta_opp )
			foreach ta_mob in OrcMates( OrcArg( "rally", 1, 12 ) )
				OrcSendAt( ta_mob, ta_opp );
			endforeach
		endif
	endif
	if( GetObjProperty( me, "RallyStage" ) )
		if( OrcEvery( "rally", 5 ) )
			foreach ta_mob in OrcMates( OrcArg( "rally", 1, 12 ) )
				OrcTakes( ta_mob, 75, 6 );
			endforeach
		endif
	endif
	return 0;

endfunction

// The Bridgewardens: a shout that calls the others. Nothing is ever taken (NPC rule: no monster takes a player's things).
function TrollToll( ta_opp )

	if( !ta_opp or orc_flags.exists( "tolled" ) )
		return 0;
	endif
	orc_flags["tolled"] := 1;
	PrintTextAbove( me, "Pay the toll!" );
	foreach ta_mob in OrcMates( OrcArg( "toll", 1, 10 ) )
		OrcSendAt( ta_mob, ta_opp );
	endforeach
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ idle and in a fight
function TrollStew()

	if( !OrcEvery( "stew", 2 ) )
		return 0;
	endif
	var ta_pct := OrcArg( "stew", 2, 2 );
	foreach ta_mob in OrcMates( OrcArg( "stew", 1, 8 ) )
		if( GetHp( ta_mob ) < GetMaxHp( ta_mob ) )
			HealDamage( ta_mob, CInt( GetMaxHp( ta_mob ) * ta_pct / 100 ) );
		endif
	endforeach
	if( GetHp( me ) < GetMaxHp( me ) )
		HealDamage( me, CInt( GetMaxHp( me ) * ta_pct / 100 ) );
	endif
	return 0;

endfunction

function TrollTheyWere()

	if( !OrcEvery( "theywere", 5 ) )
		return 0;
	endif
	foreach ta_mob in OrcMates( OrcArg( "theywere", 1, 12 ) )
		OrcTakes( ta_mob, 75, 6 );
	endforeach
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ timed
function TrollBreath( ta_opp )

	var ta_len := OrcArg( "freezebreath", 2, 3 ), ta_hold := OrcArg( "freezebreath", 5, 2 );
	TurnToward( ta_opp );
	BroodSay( OrcWords( "Breath", "breathes freezing air" ) );
	PlaySoundEffect( me, 0x0231 );
	foreach ta_mob in OrcReached( me.x, me.y, me.z, ta_len, me.realm )
		if( OrcInFront( ta_mob ) )
			PlayObjectCenteredEffect( ta_mob, 0x376A, 10, 20 );
			if( OrcHurt( ta_mob, me, OrcArg( "freezebreath", 3 ), OrcArg( "freezebreath", 4 ), "Water" ) )
				TrollHold( ta_mob, ta_hold );
			endif
		endif
	endforeach
	return 1;

endfunction

function TrollRemembersFire( ta_opp )

	var ta_list := GetObjProperty( me, "#FireBy" );
	if( TypeOf( ta_list ) != "Array" )
		return 0;
	endif
	var ta_now := ReadGameClock();
	var ta_sum := dictionary;
	foreach ta_hit in ta_list
		if( ta_now - CInt( ta_hit[3] ) <= 10 )
			ta_sum[CInt( ta_hit[1] )] := CInt( ta_sum[CInt( ta_hit[1] )] ) + CInt( ta_hit[2] );
		endif
	endforeach
	var ta_best := 0, ta_most := 0;
	foreach ta_key in ( ta_sum.keys() )
		if( ta_sum[ta_key] > ta_most )
			ta_most := ta_sum[ta_key];
			ta_best := ta_key;
		endif
	endforeach
	if( !ta_best )
		return 0;
	endif
	var ta_who := SystemFindObjectBySerial( ta_best );
	if( !BroodValidPlayer( ta_who ) )
		return 0;
	endif
	if( ta_opp )
		if( ta_opp.serial == ta_who.serial )
			return 0;
		endif
	endif
	BroodSay( "remembers the fire, and turns on " + ta_who.name );
	return OrcGoFor( ta_who );

endfunction

function TrollOath( ta_opp )

	var ta_alive := array{};
	var ta_old := GetObjProperty( me, "#Called" );
	if( TypeOf( ta_old ) == "Array" )
		foreach ta_serial in ta_old
			var ta_mob := SystemFindObjectBySerial( CInt( ta_serial ) );
			if( ta_mob )
				if( !ta_mob.dead )
					ta_alive.append( CInt( ta_serial ) );
				endif
			endif
		endforeach
	endif
	var ta_room := OrcArg( "oath", 3, 4 ) - ta_alive.size();
	if( ta_room > 0 )
		var ta_new := TrollCall( Min( OrcArg( "oath", 2, 2 ), ta_room ), OrcWords( "Oath", "calls the Gnawer Beasts" ), ta_opp );
		foreach ta_serial in ta_new
			ta_alive.append( ta_serial );
		endforeach
	endif
	SetObjProperty( me, "#Called", ta_alive );
	return 1;

endfunction

// A hit on a Hoardkeeper (orcabilities.inc OrcHitsTaken, CProp HitHook).
function TrollHoardHit( ta_by )

	var ta_who := OrcPlayerOf( ta_by );
	if( !BroodValidPlayer( ta_who ) )
		return 0;
	endif
	if( !OrcEvery( "hoardcarrier", 3 ) )
		return 0;
	endif
	BroodSay( OrcWords( "Hoard", "guards the hoard!" ) );
	foreach ta_mob in OrcMates( OrcArg( "hoardcarrier", 1, 12 ) )
		OrcBoost( ta_mob, 125, 20 );
		OrcSendAt( ta_mob, ta_who );
	endforeach
	OrcBoost( me, 125, 20 );
	return 1;

endfunction

function TrollHoardFever()

	var ta_near := BroodPlayers( 10 );
	if( !ta_near.size() )
		return 0;
	endif
	BroodSay( OrcWords( "Fever", "throws a fistful of rubies" ) );
	var ta_thrown := 0;
	foreach ta_mob in ta_near
		if( ta_thrown < 3 )
			if( CheckLineOfSight( me, ta_mob ) )
				ta_thrown := ta_thrown + 1;
				PlayMovingEffectXYZ( me.x, me.y, me.z + 15, ta_mob.x, ta_mob.y, ta_mob.z, 0x0F13, 8, 0, 0, me.realm );
				Start_Script( ":orcs:blast", array{ me, ta_mob.x, ta_mob.y, ta_mob.z, me.realm, OrcArg( "hoardfever", 2 ), OrcArg( "hoardfever", 3 ), 2, 2, "" } );
			endif
		endif
	endforeach
	return 1;

endfunction

function TrollEverythingRed()

	var ta_reach := OrcArg( "everythingred", 2, 12 );
	var ta_near := BroodPlayers( ta_reach );
	if( !ta_near.size() )
		return 0;
	endif
	var ta_best := 0, ta_most := 0;
	foreach ta_mob in ta_near
		var ta_reds := 0;
		foreach ta_item in ListEquippedItems( ta_mob )
			if( ta_item.layer != 11 and ta_item.layer != 16 and ta_item.layer != 21 )	// hair, beard and backpack do not count
				if( TrollIsRed( ta_item.color ) )
					ta_reds := ta_reds + 1;
				endif
			endif
		endforeach
		if( ta_reds > ta_most )
			ta_most := ta_reds;
			ta_best := ta_mob;
		endif
	endforeach
	if( !ta_best )
		ta_best := ta_near[RandomInt( ta_near.size() ) + 1];
	endif
	BroodSay( "points at " + ta_best.name + ": all that red is mine!" );
	PrintTextAbovePrivate( ta_best, "*every Redhoard is coming for you!*", ta_best );
	foreach ta_mob in OrcMates( ta_reach )
		OrcSendAt( ta_mob, ta_best );
	endforeach
	return OrcGoFor( ta_best );

endfunction

function TrollEarthshaker()

	BroodSay( OrcWords( "Shake", "crouches low. Get away!" ) );
	Sleepms( 1500 );
	if( me.dead )
		return 1;
	endif
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	PlayObjectCenteredEffect( me, 0x3728, 10, 15 );
	foreach ta_mob in OrcReached( me.x, me.y, me.z, OrcArg( "earthshaker", 2, 4 ), me.realm )
		OrcHurt( ta_mob, me, OrcArg( "earthshaker", 3, 100 ), OrcArg( "earthshaker", 4, 140 ) );
		if( ta_mob )
			if( !ta_mob.dead )
				OrcPush( ta_mob, me.x, me.y, OrcArg( "earthshaker", 5, 3 ) );
				TrollSleep( ta_mob, OrcArg( "earthshaker", 6, 1 ), 0, "is stunned" );
			endif
		endif
	endforeach
	return 1;

endfunction

function TrollTwoAtOnce()

	if( BroodWaits( "twoatonce" ) )	// 2026-12-21 (review): no search for players while the wait still runs
		return 0;
	endif
	var ta_close := array{};
	foreach ta_mob in OrcReached( me.x, me.y, me.z, 2, me.realm )
		if( !ta_mob.isA( POLCLASS_NPC ) )
			ta_close.append( ta_mob );
		endif
	endforeach
	if( ta_close.size() < 2 )
		return 0;
	endif
	if( !BroodReady( "twoatonce", OrcArg( "twoatonce", 1, 25 ) ) )
		return 0;
	endif
	var ta_one := ta_close[1], ta_two := ta_close[2];
	BroodSay( "grabs " + ta_one.name + " and " + ta_two.name + " and knocks their heads together" );
	PlaySoundEffect( ta_one, 0x0133 );
	OrcWeaponHit( ta_one, 100 );
	OrcWeaponHit( ta_two, 100 );
	TrollSleep( ta_one, 2, 0, "is stunned" );
	TrollSleep( ta_two, 2, 0, "is stunned" );
	return 1;

endfunction

function TrollOldMagic()

	BroodSay( OrcWords( "OldMagic", "raises the old magic" ) );	// 2026-12-22: its own words
	var ta_len := OrcArg( "oldmagic", 2, 6 );
	var ta_ways := array{ array{ 0, -1 }, array{ 1, 0 }, array{ 0, 1 }, array{ -1, 0 } };
	foreach ta_way in ta_ways
		var ta_tiles := array{};
		var ta_step;
		for( ta_step := 1; ta_step <= ta_len; ta_step := ta_step + 1 )
			ta_tiles.append( array{ me.x + ta_way[1] * ta_step, me.y + ta_way[2] * ta_step, me.z } );
		endfor
		Start_Script( ":orcs:strip", array{ me, ta_tiles, me.realm, 1500, OrcArg( "oldmagic", 3 ), OrcArg( "oldmagic", 4 ), "", 0 } );
	endforeach
	Sleepms( 1500 );
	return 1;

endfunction

// A player its tribe's marker made "it" (:combat:markhit, #OrcMark), in sight within 12 tiles, or 0.
function TrollMarked()

	var ta_clan := GetObjProperty( me, "Clan" );
	foreach ta_mob in BroodPlayers( 12 )
		var ta_mark := GetObjProperty( ta_mob, "#OrcMark" );
		if( TypeOf( ta_mark ) == "Array" )
			if( ta_mark[1] == ta_clan and ReadGameClock() <= CInt( ta_mark[2] ) )
				if( CheckLineOfSight( me, ta_mob ) )
					return ta_mob;
				endif
			endif
		endif
	endforeach
	return 0;

endfunction

function TrollGame( ta_opp )

	if( !OrcEvery( "game", 3 ) )
		return 0;
	endif
	var ta_it := TrollMarked();
	if( !ta_it )
		return 0;
	endif
	if( ta_opp )
		if( ta_opp.serial == ta_it.serial )
			return 0;
		endif
	endif
	return OrcGoFor( ta_it );

endfunction
