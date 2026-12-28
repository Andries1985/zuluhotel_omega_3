// predatorabilities.inc -- the predator super bosses' own fights (2026-12-21, Animals: Predators designer). Words of CProp Tricks like
// the orc, troll, giant, plant and undead ones, numbers behind colons; ai/combat/orcabilities.inc calls them.
//
//   eggsacs sec n secs        every sec seconds n egg sacs fall near the players (the Worldtree's seed item, :orcs:thing "seed"); one
//                             left alone secs seconds hatches CProp EggTemplate (default tinyspider) (the Brood Mother)
//   cocoon n hp secs          at 75, 50 and 25% health the n players nearest it are wrapped in a cocoon of hp health for secs seconds
//                             and poisoned (:orcs:cocoon) (the Weaver Queen)
//   dreadvenom doses secs     in melee every 3 seconds a dose of venom on its target; at doses doses they are held secs seconds and the
//                             doses clear; doses wear off after 30 seconds without a bite (the Dread Matriarch)
//   hibernate secs pct cut    at 75, 50 and 25% health it curls up for secs seconds and heals pct% a second; cut damage in one second
//                             wakes it (:orcs:hibernate) (the Great Ursa)
//   unseen sec secs lo hi     every sec seconds it fades out for secs seconds, then strikes the player with the least health for lo-hi
//                             (:orcs:unseen) (the Nightstalker)
//   toadcurse r secs          at 75, 50 and 25% health every player within r is a toad for secs seconds, held where they stand (persisted
//                             graphic mod, so it ends even over a restart) (the Wizard Bullfrog)
//   swallow sec secs lo hi cut  every sec seconds it swallows the player in front of it: held and hidden secs seconds, lo-hi acid a second,
//                             let out early when it takes cut damage (:orcs:swallow) (the Remorhaz)
//   chaosswap sec r           every sec seconds it swaps places with a random player within r (the Blue Slaad; its weak element is the
//                             Broodkin word turning)
//   bloodinwater sec r lo hi  every sec seconds it bursts up beside the player with the least health below half within r and bites for
//                             lo-hi (the Great White)

// ------------------------------------------------------------------------------------------------ timed
function PredEggSacs()

	var pr_near := BroodPlayers( 10 );
	if( !pr_near.size() )
		return 0;
	endif
	var pr_tpl := GetObjProperty( me, "EggTemplate" );
	if( !pr_tpl )
		pr_tpl := "tinyspider";
	endif
	// 2026-12-21 (review): no new sacs while six hatchlings are about; there was no end to them
	if( BroodHelpers( CStr( pr_tpl ) ).size() >= 6 )
		return 0;
	endif
	var pr_made := 0;
	var pr_n;
	for( pr_n := 1; pr_n <= OrcArg( "eggsacs", 2, 3 ); pr_n := pr_n + 1 )
		var pr_who := pr_near[RandomInt( pr_near.size() ) + 1];
		var pr_sac := OrcThing( "seed", 0x4000F9, pr_who.x + RandomInt( 5 ) - 2, pr_who.y + RandomInt( 5 ) - 2, OrcArg( "eggsacs", 3, 8 ), array{ array{ "ThingGrows", pr_tpl } } );
		if( pr_sac )
			SetName( pr_sac, "an egg sac" );
			pr_made := pr_made + 1;
		endif
	endfor
	if( !pr_made )
		return 0;
	endif
	BroodSay( "lays her eggs. Break the sacs before they hatch!" );
	PlaySoundEffect( me, 0x0059 );
	return 1;

endfunction

function PredDreadVenom( pr_opp )

	if( !pr_opp )
		return 0;
	endif
	if( Distance( me, pr_opp ) > 1 or !pr_opp.acctname )
		return 0;
	endif
	if( !OrcEvery( "dreadvenom", 3 ) )
		return 0;
	endif
	var pr_dose := GetObjProperty( pr_opp, "#DreadDose" );
	if( TypeOf( pr_dose ) != "Array" )
		pr_dose := array{ 0, 0 };
	endif
	if( ReadGameClock() > CInt( pr_dose[2] ) + 30 )
		pr_dose[1] := 0;
	endif
	pr_dose[1] := CInt( pr_dose[1] ) + 1;
	pr_dose[2] := ReadGameClock();
	if( pr_dose[1] >= OrcArg( "dreadvenom", 1, 5 ) )
		EraseObjProperty( pr_opp, "#DreadDose" );
		TrollSleep( pr_opp, OrcArg( "dreadvenom", 2, 3 ), 0, "freezes as the dread venom takes hold" );
		return 1;
	endif
	SetObjProperty( pr_opp, "#DreadDose", pr_dose );
	PrintTextAbovePrivate( pr_opp, "Dread venom: " + CStr( pr_dose[1] ) + " of " + CStr( OrcArg( "dreadvenom", 1, 5 ) ) + " doses", pr_opp );
	return 0;

endfunction

function PredUnseen()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "fades into the dark" );
	Start_Script( ":orcs:unseen", array{ me, OrcArg( "unseen", 2, 4 ), OrcArg( "unseen", 3, 110 ), OrcArg( "unseen", 4, 150 ) } );
	return 1;

endfunction

function PredSwallow( pr_opp )

	if( !pr_opp )
		return 0;
	endif
	if( Distance( me, pr_opp ) > 2 or !pr_opp.acctname or pr_opp.dead )
		return 0;
	endif
	BroodSay( "opens its jaws and swallows " + pr_opp.name + " whole!" );
	Start_Script( ":orcs:swallow", array{ me, pr_opp, OrcArg( "swallow", 2, 6 ), OrcArg( "swallow", 3, 30 ), OrcArg( "swallow", 4, 45 ), OrcArg( "swallow", 5, 1000 ) } );
	return 1;

endfunction

function PredChaosSwap()

	var pr_near := BroodPlayers( OrcArg( "chaosswap", 2, 10 ) );
	if( !pr_near.size() )
		return 0;
	endif
	var pr_who := pr_near[RandomInt( pr_near.size() ) + 1];
	var pr_x := me.x, pr_y := me.y, pr_z := me.z;
	PlayStationaryEffect( me.x, me.y, me.z, 0x3728, 10, 10, 0, me.realm );
	PlayStationaryEffect( pr_who.x, pr_who.y, pr_who.z, 0x3728, 10, 10, 0, pr_who.realm );
	MoveObjectToLocation( me, pr_who.x, pr_who.y, pr_who.z, me.realm, MOVEOBJECT_FORCELOCATION );
	MoveObjectToLocation( pr_who, pr_x, pr_y, pr_z, me.realm, MOVEOBJECT_FORCELOCATION );
	BroodSay( OrcWords( "Swap", "twists, and trades places with " + pr_who.name ) );	// 2026-12-22: its own words
	return 1;

endfunction

function PredBloodInWater()

	var pr_best := 0;
	foreach pr_mob in BroodPlayers( OrcArg( "bloodinwater", 2, 12 ) )
		if( GetHp( pr_mob ) * 2 < GetMaxHp( pr_mob ) )
			if( !pr_best )
				pr_best := pr_mob;
			elseif( GetHp( pr_mob ) < GetHp( pr_best ) )
				pr_best := pr_mob;
			endif
		endif
	endforeach
	if( !pr_best )
		return 0;
	endif
	PlayStationaryEffect( me.x, me.y, me.z, 0x352D, 10, 20, 0, me.realm );
	// 2026-12-21 (review): beside them only where it can go, else on their own tile; never inside a wall
	if( !MoveObjectToLocation( me, pr_best.x + 1, pr_best.y, pr_best.z, pr_best.realm ) )
		MoveObjectToLocation( me, pr_best.x, pr_best.y, pr_best.z, pr_best.realm, MOVEOBJECT_FORCELOCATION );
	endif
	PlayStationaryEffect( me.x, me.y, me.z, 0x352D, 10, 20, 0, me.realm );
	BroodSay( "smells blood in the water and bursts up beside " + pr_best.name );
	OrcHurt( pr_best, me, OrcArg( "bloodinwater", 3, 110 ), OrcArg( "bloodinwater", 4, 150 ), "" );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ at 75, 50 and 25% health
function PredCocoon()

	var pr_near := BroodPlayers( 10 );
	if( !pr_near.size() )
		return 0;
	endif
	var pr_take := array{};
	var pr_n;
	for( pr_n := 1; pr_n <= OrcArg( "cocoon", 1, 2 ); pr_n := pr_n + 1 )
		var pr_close := 0;
		foreach pr_mob in pr_near
			if( !( pr_mob in pr_take ) )
				if( !pr_close )
					pr_close := pr_mob;
				elseif( Distance( me, pr_mob ) < Distance( me, pr_close ) )
					pr_close := pr_mob;
				endif
			endif
		endforeach
		if( pr_close )
			pr_take.append( pr_close );
		endif
	endfor
	BroodSay( "spins silk round " + CStr( pr_take.size() ) + " of you. Cut them out!" );
	Start_Script( ":orcs:cocoon", array{ me, pr_take, OrcArg( "cocoon", 2, 300 ), OrcArg( "cocoon", 3, 8 ) } );
	return 1;

endfunction

function PredHibernate( pr_opp )

	BroodSay( "curls up to sleep off its wounds. Wake it!" );
	SetObjProperty( me, "#Dazed", ReadGameClock() + OrcArg( "hibernate", 1, 8 ) + 2 );	// 2026-12-22: the script erases it when it wakes
	Start_Script( ":orcs:hibernate", array{ me, OrcArg( "hibernate", 1, 8 ), OrcArg( "hibernate", 2, 2 ), OrcArg( "hibernate", 3, 500 ) } );
	return OrcDazed( pr_opp );

endfunction

function PredToadCurse()

	var pr_secs := OrcArg( "toadcurse", 2, 6 );
	var pr_hit := 0;
	foreach pr_mob in BroodPlayers( OrcArg( "toadcurse", 1, 8 ) )
		if( CanMod( pr_mob, "graphic", 1 ) )
			PlayObjectCenteredEffect( pr_mob, 0x3728, 10, 20 );
			DoPersistedMod( pr_mob, "graphic", 0x50, pr_mob.graphic, pr_secs );
			TrollSleep( pr_mob, pr_secs, 0, "croaks" );
			pr_hit := pr_hit + 1;
		endif
	endforeach
	if( pr_hit )
		BroodSay( "croaks a spell, and its enemies are toads" );
		PlaySoundEffect( me, 0x0267 );
	endif
	return pr_hit;

endfunction
