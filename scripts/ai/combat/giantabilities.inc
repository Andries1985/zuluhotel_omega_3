// giantabilities.inc -- the giant tribes' own abilities (2026-12-19, Giantkin designer). Words of CProp Tricks like the orc and troll
// ones, numbers behind colons; ai/combat/orcabilities.inc calls them. The rest of the giants' abilities are orc and troll words.
//
//   twominds sec secs           every sec seconds the heads argue: it turns on another player within 8 tiles, or stands still secs seconds
//   oneeye                      blinded (CProp OneEye i1, include/oneeye.inc: Darkness, a blinding weapon, armour or cloak): for 5 seconds
//                               it swings at whoever is nearest
//   rockfall sec lo hi          three spots near the players are marked; 2 seconds later rocks fall on them (:broodkin:cavein)
//   tideline sec len lo hi push a wave len tiles ahead: water damage, and whoever it hits is pushed push tiles with it
//   stormcrown sec r lo hi      lightning on the player furthest away within r; a shadow shows where first (:orcs:blast "lightning")
//   tidesrise r lo hi           at 75, 50 and 25% health the sea rises within r for 10 s: water damage every 2 s, swings slowed, and
//                               she heals in it (:orcs:giantflood)
//   healingword r pct           at 75, 50 and 25% health every tribe mate within r, and itself, heals pct% of its health
//   eyeofstorm r lo hi          at 75, 50 and 25% health, for 10 s lightning every 2 s on every player from 2 to r tiles away
//                               (:orcs:giantstorm)
//   burningground r lo hi       at 75, 50 and 25% health the ground under every player within r burns 2 seconds later (:orcs:strip)
//
// Stone skin is not a word: CProp StoneSkin i1, read by include/orcdamage.inc.

// ------------------------------------------------------------------------------------------------ every turn
// Blinded: it goes for whoever is nearest. Costs no turn.
function GiantOneEye()

	var ga_until := CInt( GetObjProperty( me, "#OneEyeUntil" ) );
	if( ReadGameClock() > ga_until )
		return 0;
	endif
	var ga_near := 0, ga_dist := 99;
	foreach ga_mob in BroodPlayers( 8 )
		if( Distance( me, ga_mob ) < ga_dist )
			ga_dist := Distance( me, ga_mob );
			ga_near := ga_mob;
		endif
	endforeach
	if( !ga_near )
		return 0;
	endif
	if( CInt( GetObjProperty( me, "#OneEyeSaid" ) ) != ga_until )
		SetObjProperty( me, "#OneEyeSaid", ga_until );
		BroodSay( "rubs its one eye and swings at whatever is nearest" );
	endif
	OrcGoFor( ga_near );
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ timed
function GiantTwoMinds( ga_opp )

	var ga_others := array{};
	foreach ga_mob in BroodPlayers( 8 )
		if( ga_mob.serial != ga_opp.serial )
			ga_others.append( ga_mob );
		endif
	endforeach
	if( ga_others.size() and RandomInt( 2 ) )
		var ga_who := ga_others[RandomInt( ga_others.size() ) + 1];
		BroodSay( "argues with itself, and one head wins: it turns on " + ga_who.name );
		return OrcGoFor( ga_who );
	endif
	BroodSay( "argues with itself and stands still" );
	return OrcStandStill( ga_opp, OrcArg( "twominds", 2, 4 ) );

endfunction

function GiantRockfall()

	var ga_near := BroodPlayers( 10 );
	if( !ga_near.size() )
		return 0;
	endif
	var ga_spots := array{};
	var ga_n;
	for( ga_n := 1; ga_n <= 3; ga_n := ga_n + 1 )
		var ga_who := ga_near[RandomInt( ga_near.size() ) + 1];
		ga_spots.append( array{ ga_who.x + RandomInt( 3 ) - 1, ga_who.y + RandomInt( 3 ) - 1, ga_who.z } );
	endfor
	BroodSay( OrcWords( "Rocks", "stamps, and the rocks above shake loose" ) );	// 2026-12-22: its own words, here and below
	Start_Script( ":broodkin:cavein", array{ me, ga_spots, me.realm, OrcArg( "rockfall", 2, 30 ), OrcArg( "rockfall", 3, 45 ), "rocks creak above", 0x1363, 0 } );
	return 1;

endfunction

function GiantTideLine( ga_opp )

	BroodSay( OrcWords( "Wave", "sweeps an arm, and a wave runs out" ) );
	TurnToward( ga_opp );
	var ga_tiles := OrcTilesAhead( ga_opp, OrcArg( "tideline", 2, 6 ) );
	// 2026-12-19 (review): strip.src pushes whoever the wave hit, right after the damage and once each. The push here
	// ran before strip's damage (players pushed out took none) and again on every wave tile a player was pushed onto.
	Start_Script( ":orcs:strip", array{ me, ga_tiles, me.realm, 1500, OrcArg( "tideline", 3 ), OrcArg( "tideline", 4 ), "Water", 0x59, OrcArg( "tideline", 5, 2 ) } );
	return 1;

endfunction

function GiantStormCrown()

	var ga_who := OrcFurthest( 1, OrcArg( "stormcrown", 2, 12 ) );
	if( !ga_who )
		return 0;
	endif
	BroodSay( OrcWords( "Crown", "raises the storm crown" ) );
	Start_Script( ":orcs:blast", array{ me, ga_who.x, ga_who.y, ga_who.z, me.realm, OrcArg( "stormcrown", 3 ), OrcArg( "stormcrown", 4 ), 1, 1, "lightning" } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ at 75, 50 and 25% health
function GiantTidesRise()

	BroodSay( OrcWords( "Tide", "calls, and the sea rises around her" ) );
	Start_Script( ":orcs:giantflood", array{ me, OrcArg( "tidesrise", 1, 8 ), OrcArg( "tidesrise", 2, 40 ), OrcArg( "tidesrise", 3, 60 ) } );
	return 1;

endfunction

function GiantHealingWord()

	BroodSay( OrcWords( "Word", "speaks the word of Stratos" ) );
	var ga_pct := OrcArg( "healingword", 2, 15 );
	var ga_all := OrcMates( OrcArg( "healingword", 1, 12 ) );
	ga_all.append( me );
	PlaySoundEffect( me, 0x01F2 );
	foreach ga_mob in ga_all
		if( GetHp( ga_mob ) < GetMaxHp( ga_mob ) )
			HealDamage( ga_mob, CInt( GetMaxHp( ga_mob ) * ga_pct / 100 ) );
			PlayObjectCenteredEffect( ga_mob, 0x376A, 9, 32 );
		endif
	endforeach
	return 1;

endfunction

function GiantEyeOfStorm()

	BroodSay( OrcWords( "Storm", "calls the storm in. Get close!" ) );
	Start_Script( ":orcs:giantstorm", array{ me, OrcArg( "eyeofstorm", 1, 10 ), OrcArg( "eyeofstorm", 2, 60 ), OrcArg( "eyeofstorm", 3, 90 ) } );
	return 1;

endfunction

function GiantBurningGround()

	var ga_tiles := array{};
	foreach ga_mob in BroodPlayers( OrcArg( "burningground", 1, 10 ) )
		ga_tiles.append( array{ ga_mob.x, ga_mob.y, ga_mob.z } );
	endforeach
	if( !ga_tiles.size() )
		return 0;
	endif
	BroodSay( OrcWords( "Burn", "stamps, and the ground catches fire. Step off!" ) );
	Start_Script( ":orcs:strip", array{ me, ga_tiles, me.realm, 2000, OrcArg( "burningground", 2 ), OrcArg( "burningground", 3 ), "Fire", 1161 } );
	return 1;

endfunction
