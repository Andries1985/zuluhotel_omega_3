// orcabilities.inc -- the abilities of the orc clans (2026-12-17): orcs, goblins, kobolds and minotaurs.
//
// Included by ai/combat/npcabilities.inc, so every AI on the shared fight and idle loops runs it. They are words of the same CProp
// Tricks as the Broodkin abilities (broodabilities.inc), and a word may carry numbers behind colons:
//	CProp	Tricks	sgores:20:3:7:40:60:2,shieldblow
// Below: the word, then its numbers. "sec" is how often; the first time comes after a third of that.
//
//  calling and leading
//   horn r w                    the first time it is hurt: clan mates within r tiles come (w 1: it whistles instead of blowing a horn)
//   warhorn r p s               at half health: clan mates within r come, p% damage for s seconds
//   orders sec r                points at a player: clan mates within r turn on that one
//   runshelp r n                below a third of its health: runs to the nearest mate within r, brings n; 8 seconds at most
//   stepsin r                   takes a third of the damage of a Captain or of Urgath within r tiles
//   standard r                  clan mates within r do 115% while it lives; when it falls 85% for 30 s (orcs:orcdeath)
//   shout sec r p s             clan mates within r do p% for s seconds
//   closeranks sec s r          clan mates within r take a quarter less for s seconds
//   shieldwall                  15% less damage for every other one with this word within 2 tiles, 45% at most
//   pack r                      10% more damage for every other one of its kind within r, 30% at most
//  getting around
//   ambush                      hides until somebody comes within 3 tiles; its first hit does double damage
//   smokestep sec r lo s        appears beside the player furthest away, lo to r tiles (s 0: a jump, 1: in smoke, 2: in smoke and behind them)
//   gores sec lo hi d1 d2 push  runs down a player lo to hi tiles away
//   charge sec lo hi ms d1 d2 hold drain   a straight line at the player furthest away; hold seconds, drain % of the stamina
//   wounded sec r               turns on whoever within r has the least health left
//   retreat sec r               jumps up to r tiles back from somebody beside it
//  hits and blows
//   shieldblow                  once a minute 1 durability off the shield of whoever it fights
//   axe                         below half of THEIR health: raises the axe 1.5 s, then double damage to them if they are still there
//   steam sec d1 d2             hisses 2 s, then burns everyone beside it
//   smash sec push              winds up 1.5 s, then knocks its target back
//   hurl sec tiles d1 d2        throws its target
//   slam sec d1 d2              1.5 s, then everyone within 2 tiles, and a third of their stamina
//   boulder sec r d1 d2         at the player furthest away
//   breath sec len d1 d2        a cone in front, fire
//   voice sec len d1 d2         3 seconds without turning, then everyone in front
//   fireline / shockline sec len d1 d2   a line ahead of it
//   flight sec d1 d2            a strip 3 wide and 12 long burns after 3 s
//   volley sec d1 d2            four marked spots are struck by arrows
//   spitfire d1 d2              a small ball of fire, 2 to 6 tiles
//   pots sec d1 d2 pct          below pct% health: a fire pot at the player furthest away
//  traps and weather
//   mud                         one hit in six: mud under whoever hit it
//   net sec r s                 a net over the player furthest away
//   harpoon sec r               pulls a player up to 4 tiles closer
//   bog sec                     the ground under a player turns to bog
//   ice sec n s                 black ice beside its target, n at most, s seconds each
//   snares sec n                snares beside its target
//   snarering                   at 66 and 33% health: rings of snares around up to six players
//   whiteout sec r s            everyone within r swings slower for s seconds
//   secondmouth sec r s         a curse on everyone within r
//   irongate sec                a low fence behind the player furthest away
//  guards and hides
//   moss                        grows back 1% every 2 seconds; fire stops it for 15
//   plates                      fire takes 25 armour off each time, six times; back after 30 s without fire
//   guardstance sec s           half of all damage comes straight back for s seconds
//   duel sec s                  one player for s seconds
//   redhot sec s                melee hits burn the one who struck; 500 cold damage puts it out
//   heelplug                    double damage from weapons from behind
//   winddown                    every 30 s of fighting: stands still for 4, takes 25% more
//   rage                        10% faster for every quarter of its health it has lost
//  chiefs and bosses
//   banner, knives, trail, kegs, jackbox, raisebones, bonecircle, masks, champions, crown, laststand, wolfchief, fairyring,
//   brats, pockets, upset, copies, secondwarden, walls, thread, bowls, wail, mercy, asterion, scales
//  read by pkg/opt/orcs/orcdeath.src when one dies
//   riseagain, dirge, supper, shortfuse s r d1 d2, wolffights
//
// Other scripts look at a few "#" CProps: #NewTarget (fight.inc), #NoTravelUntil (areas.inc, teleport), #NoHealUntil (the healing
// scripts), #OrcMark (explosioncombatevent.inc). Damage rules are in include/brooddamage.inc.

include "include/orchurt";
include "include/orcclan";
include ":orcs:include/clans";
include "ai/combat/trollabilities";	// 2026-12-18: the troll tribes' own words
include "ai/combat/giantabilities";	// 2026-12-19: the giant tribes' own words
include "ai/combat/plantabilities";	// 2026-12-20: the plant super bosses' own fights
include "ai/combat/undeadabilities";	// 2026-12-21: the undead super bosses' and the Undead champion's own fights
include "ai/combat/daemonabilities";	// 2026-12-21: the daemon super bosses' own fights
include "ai/combat/predatorabilities";	// 2026-12-21: the predator super bosses' own fights
include "ai/combat/gargoyleabilities";	// 2026-12-22: the gargoyles' boss fights, caster and healer tricks, and flying
include "ai/combat/elementalabilities";	// 2026-12-22: the elemental bosses' and super bosses' own fights
include "ai/combat/humanabilities";	// 2026-12-22: the human super bosses' own fights

// 2026-12-22: the dragon super bosses' own fights (ai/combat/dragonabilities.inc). Only killpcs.src loads them and puts its two functions in
// here: with them in every AI, eleven AIs went over the compiler's 64 KB of text and numbers.
// Ask with TypeOf: a function reference counts as false in an if.
var oa_dragon_always := 0;
var oa_dragon_timed := 0;

const ORC_MIRROR := 99;			// CProp mr: turns back a spell of any circle

var orc_flags := dictionary;		// small things to remember until the next AI start

function OrcArg( oa_word, oa_n, oa_default := 0 )

	if( !brood_args.exists( oa_word ) )
		return oa_default;
	endif
	var oa_list := brood_args[oa_word];
	if( oa_n > oa_list.size() )
		return oa_default;
	endif
	return CInt( oa_list[oa_n] );

endfunction

// Its own words for an ability: CProp Say<word>, else the usual ones.
function OrcWords( oa_word, oa_default )

	var oa_text := GetObjProperty( me, "Say" + oa_word );
	if( oa_text )
		return CStr( oa_text );
	endif
	return oa_default;

endfunction

function OrcMates( oa_range )

	var oa_found := array{};
	foreach oa_mob in OrcMatesOf( GetObjProperty( me, "Clan" ), me.x, me.y, me.z, oa_range, me.realm )
		if( oa_mob.serial != me.serial )
			oa_found.append( oa_mob );
		endif
	endforeach
	return oa_found;

endfunction

// The player furthest away that it can see, from oa_low to oa_high tiles, or 0.
function OrcFurthest( oa_low, oa_high )

	var oa_far := 0, oa_dist := oa_low - 1;
	foreach oa_mob in BroodPlayers( oa_high )
		if( Distance( me, oa_mob ) > oa_dist )
			if( CheckLineOfSight( me, oa_mob ) )
				oa_far := oa_mob;
				oa_dist := Distance( me, oa_mob );
			endif
		endif
	endforeach
	return oa_far;

endfunction

function OrcStuck()

	if( me.frozen or me.paralyzed or me.hidden )
		return 1;
	endif
	return 0;

endfunction

// Sends a clan mate at somebody: an idle one gets the attack order, one that is fighting changes its target (fight.inc).
function OrcSendAt( oa_mob, oa_who )

	if( oa_mob.warmode )
		SetObjProperty( oa_mob, "#NewTarget", array{ oa_who.serial, ReadGameClock() + 4 } );
		return 1;
	endif
	var oa_order := struct;
	oa_order.+type := EVID_ALL_ATTACK_CMD;
	oa_order.+source := oa_who;
	return SendEvent( oa_mob, oa_order );

endfunction

// I change my own target: fight.inc reads this right after the abilities.
function OrcGoFor( oa_who )

	SetObjProperty( me, "#NewTarget", array{ oa_who.serial, ReadGameClock() + 4 } );
	return 1;

endfunction

// Read by fight.inc once a turn: the target an ability picked, or 0.
function NpcAbilNewTarget( oa_now )

	var oa_pick := GetObjProperty( me, "#NewTarget" );
	if( TypeOf( oa_pick ) != "Array" )
		return 0;
	endif
	EraseObjProperty( me, "#NewTarget" );
	if( ReadGameClock() > CInt( oa_pick[2] ) or CInt( oa_pick[1] ) == oa_now.serial )
		return 0;
	endif
	var oa_who := SystemFindObjectBySerial( CInt( oa_pick[1] ) );
	if( !oa_who )
		return 0;
	endif
	if( oa_who.dead or oa_who.hidden or oa_who.concealed or oa_who.cmdlevel )
		return 0;
	endif
	if( oa_who.realm != me.realm or Distance( me, oa_who ) > 18 )
		return 0;
	endif
	return oa_who;

endfunction

// 1 while a duel holds it to its target: fight.inc does not turn on whoever hits it then.
function NpcAbilHoldsTarget()

	foreach oa_held in ( array{ "#Duel", "#Hunt" } )	// 2026-12-22: #Hunt, one player and nobody else (dragonabilities.inc, thehunt, baddreams)
		var oa_until := GetObjProperty( me, oa_held );
		if( TypeOf( oa_until ) == "Array" )
			if( ReadGameClock() <= CInt( oa_until[2] ) )
				return 1;
			endif
		endif
	endforeach
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ the hooks
function OrcIdleTick( oa_fighting := 0 )

	foreach oa_word in brood_list
		case( oa_word )
			"ambush":	if( !oa_fighting )
						OrcAmbush();
					endif
			"moss":		OrcMoss();
			"plates":	OrcPlatesBack();
			"standard":	if( OrcEvery( "standard", 5 ) )
						foreach oa_mob in OrcMates( OrcArg( "standard", 1, 8 ) )
							OrcBoost( oa_mob, 115, 10 );
						endforeach
					endif
			"stepsin":	OrcStepsIn();
			"copies":	OrcCopiesCheck();
			"stew":		TrollStew();		// 2026-12-18: troll tribes (trollabilities.inc)
			"theywere":	TrollTheyWere();
		endcase
	endforeach
	return 1;

endfunction

function OrcCombatTick( oa_opp )

	OrcIdleTick( 1 );
	if( me.hidden or me.dead )
		return 0;
	endif
	foreach oa_word in brood_list
		if( OrcAlways( oa_word, oa_opp ) )
			return 1;
		endif
	endforeach
	if( !oa_opp )
		return 1;
	endif
	// timed, one a turn at most: each may hold the AI for a moment
	foreach oa_word in brood_list
		if( OrcTimed( oa_word, oa_opp ) )
			return 1;
		endif
	endforeach
	return 1;

endfunction

// The hits since the last turn (CProp HitHook i1, include/orcdamage.inc OrcNoteHit).
function OrcHitsTaken( na )

	var oa_hits := GetObjProperty( me, "#HitsTaken" );
	if( TypeOf( oa_hits ) != "Array" )
		return 0;
	endif
	EraseObjProperty( me, "#HitsTaken" );
	foreach oa_hit in oa_hits
		var oa_by := SystemFindObjectBySerial( CInt( oa_hit[1] ) );
		if( BroodHas( "hoardcarrier" ) )
			TrollHoardHit( oa_by );	// 2026-12-18: a Hoardkeeper (trollabilities.inc)
		endif
		if( BroodHas( "openheart" ) )
			ElemHeartSpits( oa_by );	// 2026-12-22: the Blightheart (elementalabilities.inc)
		endif
		if( BroodHas( "mud" ) and RandomInt( 6 ) == 0 )
			if( BroodValidPlayer( oa_by ) )
				OrcPool( "mud", me, oa_by.x, oa_by.y, oa_by.z, me.realm, 20 );
			endif
		endif
		if( na.pools == 2 and RandomInt( 6 ) == 0 )	// the Walking Cap leaks
			if( BroodValidPlayer( oa_by ) )
				NpcAbilPool( oa_by );
			endif
		endif
		if( BroodHas( "plates" ) and ( CInt( oa_hit[2] ) & DMGID_FIRE ) )
			OrcPlateFalls();
		endif
	endforeach
	return 1;

endfunction

// Like BroodReady, but ready at once.
function OrcEvery( oa_key, oa_secs )

	var oa_now := ReadGameClock();
	if( brood_next.exists( oa_key ) )
		if( oa_now < brood_next[oa_key] )
			return 0;
		endif
	endif
	brood_next[oa_key] := oa_now + oa_secs;
	return 1;

endfunction

// Stages, auras and changes: they cost no turn, except those that return 1.
function OrcAlways( oa_word, oa_opp )

	case( oa_word )
		"horn":		OrcHorn( oa_opp );
		"warhorn":	if( BroodStage( "WarHorn", array{ 50 } ) )
					OrcWarHorn( oa_opp );
					return 1;
				endif
		"runshelp":	if( BroodStage( "RanForHelp", array{ 33 } ) )
					return OrcRunsForHelp( oa_opp );
				endif
		"shieldwall":	OrcShieldWall();
		"pack":		OrcPack();
		"rage":		OrcRage();
		"heelplug":	if( !GetObjProperty( me, "#HeelPlug" ) )
					SetObjProperty( me, "#HeelPlug", 1 );	// brooddamage.inc
				endif
		"snarering":	if( BroodStage( "SnareStage", array{ 66, 33 } ) )
					return OrcSnareRings();
				endif
		"trail":	if( BroodStage( "TrailStage", array{ 66, 33 } ) )
					return OrcTrail( oa_opp );
				endif
		"bonecircle":	OrcBoneCircle();
		"masks":	OrcMasks();
		"champions":	OrcChampions();
		"laststand":	if( BroodStage( "LastStand", array{ 25 } ) )
					BroodFaster( 25, "will not kneel" );
				endif
				OrcNoRegen();
		"wolfchief":	OrcWolfChief();
		"brats":	OrcBrats();
		"upset":	if( BroodStage( "UpsetStage", array{ 25 } ) )
					OrcUpset();
				endif
		"copies":	if( BroodStage( "CopyStage", array{ 75, 50, 25 } ) )
					return OrcCopies();
				endif
		"secondwarden":	if( !GetObjProperty( me, "LeaderSerial" ) )
					if( BroodStage( "SecondWarden", array{ 50 } ) )
						OrcSecondWarden( oa_opp );
					endif
				endif
		"thread":	OrcNoTravel();
		"bowls":	return OrcBowlsDone();
		"mercy":	return OrcMercy( oa_opp );
		"scales":	if( BroodPercent() < 50 )
					SetGlobalProperty( "#ScaleDrinker", array{ me.serial, ReadGameClock() + 5 } );	// brooddamage.inc
				endif
		// 2026-12-18: the troll tribes (trollabilities.inc)
		"rime":		TrollRime();
		"bellow":	TrollBellow( oa_opp );
		"rally":	TrollRally( oa_opp );
		"toll":		TrollToll( oa_opp );
		"children":	if( BroodStage( "ChildStage", array{ 75, 50, 25 } ) )
					TrollCall( OrcArg( oa_word, 1, 2 ), OrcWords( "Children", "calls, and trolls climb out of the ice" ), oa_opp );
					return 1;
				endif
		"rubies":	if( BroodStage( "RubyStage", array{ 75, 50, 25 } ) )
					TrollRubies();
					return 1;
				endif
		"longsleep":	if( BroodStage( "SleepStage", array{ 75, 50, 25 } ) )
					return TrollLongSleep( oa_opp );
				endif
		"broadside":	if( BroodStage( "BroadStage", array{ 75, 50, 25 } ) )
					return TrollBroadside();
				endif
		// 2026-12-19: the giant tribes (giantabilities.inc)
		"oneeye":	GiantOneEye();
		"tidesrise":	if( BroodStage( "TideStage", array{ 75, 50, 25 } ) )
					return GiantTidesRise();
				endif
		"healingword":	if( BroodStage( "WordStage", array{ 75, 50, 25 } ) )
					return GiantHealingWord();
				endif
		"eyeofstorm":	if( BroodStage( "StormStage", array{ 75, 50, 25 } ) )
					return GiantEyeOfStorm();
				endif
		"burningground":	if( BroodPlayers( OrcArg( "burningground", 1, 10 ) ).size() )	// 2026-12-21 (review): the stage is spent only when a player is in reach; it used to be lost
					if( BroodStage( "BurnStage", array{ 75, 50, 25 } ) )
						return GiantBurningGround();
					endif
				endif
		// 2026-12-21: the predator super bosses (predatorabilities.inc), at 75, 50 and 25% health
		"cocoon":	if( BroodPlayers( 10 ).size() )	// 2026-12-21 (review): the stage is spent only when a player is in reach; it used to be lost
					if( BroodStage( "CocoonStage", array{ 75, 50, 25 } ) )
						return PredCocoon();
					endif
				endif
		"hibernate":	if( BroodStage( "HibernateStage", array{ 75, 50, 25 } ) )
					return PredHibernate( oa_opp );
				endif
		"toadcurse":	if( BroodStage( "ToadStage", array{ 75, 50, 25 } ) )
					return PredToadCurse();
				endif
		// 2026-12-21: the undead (undeadabilities.inc): healing turns to harm for the marked, the champion raises the fallen
		"contagion":	UndeadHealHurts( "#Contagion" );
		"gravebreath":	UndeadHealHurts( "#GraveBreath" );
		"harvest":	if( BroodStage( "HarvestStage", array{ 75, 50, 25 } ) )
					return UndeadHarvest();
				endif
		// 2026-12-22: the gargoyle super bosses (gargoyleabilities.inc)
		"breakapart":
		"forgeheat":	return GargAlways( oa_word );
		// 2026-12-22: the elemental bosses (elementalabilities.inc)
		"molten":
		"pillars":
		"openheart":
		"remembers":	return ElemAlways( oa_word, oa_opp );
		// 2026-12-22: the human super bosses (humanabilities.inc)
		"lamps":
		"faeriefire":
		"totems":
		"twoshapes":	return HumanAlways( oa_word, oa_opp );
		// 2026-12-22: the dragon super bosses (dragonabilities.inc)
		"echo":
		"tookind":
		"loosebones":
		"burnnests":
		"twoends":
		"thehunt":
		"riderandmount":	if( TypeOf( oa_dragon_always ) == "FunctionReference" )
					return oa_dragon_always.call( oa_word, oa_opp );
				endif
		// 2026-12-20: the plant super bosses (plantabilities.inc)
		"heartrot":	if( BroodStage( "HeartStage", array{ 75, 50, 25 } ) )
					return PlantHeartRot();
				endif
		"sporebloom":	if( BroodPlayers( OrcArg( "sporebloom", 1, 10 ) ).size() )	// 2026-12-21 (review): the stage is spent only when a player is in reach; it used to be lost
					if( BroodStage( "BloomStage", array{ 75, 50, 25 } ) )
						return PlantSporeBloom();
					endif
				endif
	endcase
	return 0;

endfunction

function OrcTimed( oa_word, oa_opp )

	var oa_secs := OrcArg( oa_word, 1, 20 );
	var oa_dist := Distance( me, oa_opp );
	var oa_who := 0;
	case( oa_word )
		"orders":	if( BroodReady( oa_word, oa_secs ) )
					return OrcOrders( oa_opp );
				endif
		"shout":	if( BroodReady( oa_word, oa_secs ) )
					BroodSay( OrcWords( "Shout", "shouts: back to work!" ) );	// 2026-12-22: its own words (Say..., here and below)
					foreach oa_mob in OrcMates( OrcArg( oa_word, 2, 10 ) )
						OrcBoost( oa_mob, OrcArg( oa_word, 3, 120 ), OrcArg( oa_word, 4, 10 ) );
					endforeach
					return 1;
				endif
		"closeranks":	if( BroodReady( oa_word, oa_secs ) )
					BroodSay( OrcWords( "Ranks", "shouts: close ranks!" ) );
					foreach oa_mob in OrcMates( OrcArg( oa_word, 3, 10 ) )
						OrcTakes( oa_mob, 75, OrcArg( oa_word, 2, 8 ) );
					endforeach
					OrcTakes( me, 75, OrcArg( oa_word, 2, 8 ) );
					return 1;
				endif
		"smokestep":	if( OrcStuck() or BroodWaits( oa_word ) )	// 2026-12-21 (review): here and below, no search for a player while the wait still runs
					return 0;
				endif
				if( CInt( GetObjProperty( me, "#WallsUntil" ) ) >= ReadGameClock() )
					return 0;	// the Threadcutter stays inside his walls
				endif
				oa_who := OrcFurthest( OrcArg( oa_word, 3, 2 ), OrcArg( oa_word, 2, 8 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcStep( oa_who, OrcArg( oa_word, 4, 1 ) );
					endif
				endif
		"gores":	if( OrcStuck() or BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcGoreTarget( oa_opp );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcGores( oa_who );
					endif
				endif
		"charge":	if( OrcStuck() or BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( OrcArg( oa_word, 2, 2 ), OrcArg( oa_word, 3, 8 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( OrcWords( "Charge", "lowers its head" ) );
						return OrcCharge( oa_who, struct{ "ms" := OrcArg( oa_word, 4, 1500 ), "lo" := OrcArg( oa_word, 5, 40 ), "hi" := OrcArg( oa_word, 6, 60 ), "reach" := OrcArg( oa_word, 3, 8 ), "hold" := OrcArg( oa_word, 7 ), "drain" := OrcArg( oa_word, 8 ) } );
					endif
				endif
		"wounded":	if( BroodReady( oa_word, oa_secs ) )
					return OrcWounded( oa_opp, OrcArg( oa_word, 2, 10 ) );
				endif
		"retreat":	if( oa_dist <= 1 and !OrcStuck() )
					if( OrcEvery( oa_word, oa_secs ) )
						return OrcRetreat( oa_opp, OrcArg( oa_word, 2, 6 ) );
					endif
				endif
		"shieldblow":	if( oa_dist <= 1 )
					return OrcShieldBlow( oa_opp );
				endif
		"axe":		if( oa_dist <= 1 )
					if( GetHp( oa_opp ) * 2 < GetMaxHp( oa_opp ) )
						if( OrcEvery( oa_word, 10 ) )
							return OrcAxe( oa_opp );
						endif
					endif
				endif
		"steam":	if( oa_dist <= 2 )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcSteam();
					endif
				endif
		"smash":	if( oa_dist <= 1 )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcSmash( oa_opp );
					endif
				endif
		"hurl":		if( oa_dist <= 1 )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( OrcWords( "Hurl", "grabs " + oa_opp.name ) );
						OrcPush( oa_opp, me.x, me.y, OrcArg( oa_word, 2, 4 ) );
						PlaySoundEffect( oa_opp, 0x0133 );
						OrcHurt( oa_opp, me, OrcArg( oa_word, 3, 40 ), OrcArg( oa_word, 4, 60 ) );
						return 1;
					endif
				endif
		"slam":		if( oa_dist <= 2 )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcSlam();
					endif
				endif
		"boulder":	if( BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( 1, OrcArg( oa_word, 2, 10 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( "heaves up a boulder" );
						PlayMovingEffectXYZ( me.x, me.y, me.z + 20, oa_who.x, oa_who.y, oa_who.z + 40, 0x1363, 5, 0, 0, me.realm );
						Start_Script( ":orcs:blast", array{ me, oa_who.x, oa_who.y, oa_who.z, me.realm, OrcArg( oa_word, 3 ), OrcArg( oa_word, 4 ), 1, 1, "boulder" } );
						return 1;
					endif
				endif
		"breath":	if( oa_dist <= OrcArg( oa_word, 2, 3 ) )
					if( BroodReady( oa_word, oa_secs ) )
						TurnToward( oa_opp );
						BroodSay( OrcWords( "Breath", "breathes fire" ) );
						return OrcCone( OrcArg( oa_word, 2, 3 ), OrcArg( oa_word, 3 ), OrcArg( oa_word, 4 ) );
					endif
				endif
		"voice":	if( BroodReady( oa_word, oa_secs ) )
					return OrcVoice( oa_opp );
				endif
		"fireline":	if( oa_dist <= 6 )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( OrcWords( "Forge", "brings the forge hammer down" ) );
						TurnToward( oa_opp );
						Start_Script( ":orcs:strip", array{ me, OrcTilesAhead( oa_opp, OrcArg( oa_word, 2, 6 ) ), me.realm, 2000, OrcArg( oa_word, 3 ), OrcArg( oa_word, 4 ), "Fire", 2750 } );
						return 1;
					endif
				endif
		"shockline":	if( oa_dist <= 6 )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( OrcWords( "Shock", "lifts his hammer" ) );
						TurnToward( oa_opp );
						Start_Script( ":orcs:strip", array{ me, OrcTilesAhead( oa_opp, OrcArg( oa_word, 2, 6 ) ), me.realm, 1500, OrcArg( oa_word, 3 ), OrcArg( oa_word, 4 ), "", 0 } );
						Sleepms( 1500 );
						return 1;
					endif
				endif
		"flight":	if( BroodReady( oa_word, oa_secs ) )
					return OrcFlight();
				endif
		"volley":	if( BroodReady( oa_word, oa_secs ) )
					return OrcVolley();
				endif
		"spitfire":	if( oa_dist >= 2 and oa_dist <= 6 )
					if( OrcEvery( oa_word, 8 ) )
						if( CheckLineOfSight( me, oa_opp ) )
							BroodSay( OrcWords( "Spit", "spits fire" ) );	// 2026-12-22: its own words
							PlayMovingEffect( me, oa_opp, 0x36D4, 7, 0, 1 );
							PlaySoundEffect( me, SFX_SPELL_FIREBALL );
							OrcHurt( oa_opp, me, OrcArg( oa_word, 1 ), OrcArg( oa_word, 2 ), "Fire" );
						endif
					endif
				endif
		"pots":		if( BroodPercent() <= OrcArg( oa_word, 4, 50 ) and !BroodWaits( oa_word ) )	// 2026-12-21 (review)
					oa_who := OrcFurthest( 1, 10 );
					if( oa_who )
						if( BroodReady( oa_word, oa_secs ) )
							BroodSay( OrcWords( "Pot", "throws a fire pot" ) );
							return OrcThrowPot( oa_who, OrcArg( oa_word, 2 ), OrcArg( oa_word, 3 ) );
						endif
					endif
				endif
		"net":		if( BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( 1, OrcArg( oa_word, 2, 8 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcNet( oa_who, OrcArg( oa_word, 3, 2 ) );
					endif
				endif
		"harpoon":	if( BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( 3, OrcArg( oa_word, 2, 8 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcHarpoon( oa_who );
					endif
				endif
		"bog":		if( BroodReady( oa_word, oa_secs ) )
					return OrcBog();
				endif
		"ice":		if( oa_dist <= 3 )
					if( BroodReady( oa_word, oa_secs ) )
						if( OrcTrapBeside( oa_opp, "ice", OrcArg( oa_word, 2, 3 ), OrcArg( oa_word, 3, 30 ) ) )
							BroodSay( OrcWords( "Ice", "pours water on the ground, and it freezes" ) );
						endif
						return 1;
					endif
				endif
		"snares":	if( oa_dist <= 3 )
					if( BroodReady( oa_word, oa_secs ) )
						if( OrcTrapBeside( oa_opp, "snare", OrcArg( oa_word, 2, 2 ), 60 ) )
							BroodSay( OrcWords( "Snares", "drops a snare" ) );
						endif
						return 1;
					endif
				endif
		"whiteout":	if( BroodReady( oa_word, oa_secs ) )
					return OrcWhiteout( OrcArg( oa_word, 2, 6 ), OrcArg( oa_word, 3, 6 ) );
				endif
		"secondmouth":	if( BroodReady( oa_word, oa_secs ) )
					return OrcSecondMouth( OrcArg( oa_word, 2, 6 ), OrcArg( oa_word, 3, 20 ) );
				endif
		"irongate":	if( BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( 2, 10 );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcIronGate( oa_who );
					endif
				endif
		"guardstance":	if( BroodReady( oa_word, oa_secs ) )
					BroodSay( OrcWords( "Guard", "lifts its blade: wait!" ) );
					SetObjProperty( me, "#GuardUntil", ReadGameClock() + OrcArg( oa_word, 2, 4 ) );	// brooddamage.inc
					return 1;
				endif
		"duel":		return OrcDuel( oa_opp );
		"redhot":	if( BroodReady( oa_word, oa_secs ) )
					return OrcRedHot( OrcArg( oa_word, 2, 8 ) );
				endif
				OrcCoolsDown();
		"winddown":	if( BroodReady( oa_word, 30 ) )
					BroodSay( "winds itself up again" );
					OrcTakes( me, 125, 4 );
					return OrcStandStill( oa_opp, 4 );
				endif
		"banner":	if( BroodReady( oa_word, 40 ) )
					if( OrcThing( "banner", 0x4000F1, me.x + 1, me.y + 1, 40 ) )
						BroodSay( "plants the red banner" );
					endif
					return 1;
				endif
		"knives":	if( BroodReady( oa_word, oa_secs ) )
					return OrcKnives( OrcArg( oa_word, 2, 4 ) );
				endif
		"kegs":		if( BroodReady( oa_word, oa_secs ) )
					if( OrcThing( "keg", 0x4000F2, me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, 6, array{ array{ "ThingLo", 130 }, array{ "ThingHi", 170 }, array{ "ThingReach", 3 } } ) )
						BroodSay( "rolls out a keg with a lit fuse" );
					endif
					return 1;
				endif
		"jackbox":	if( !OrcStuck() )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcJackBox( oa_opp );
					endif
				endif
		"raisebones":	if( BroodReady( oa_word, oa_secs ) )
					return OrcRaiseBones();
				endif
		"crown":	if( BroodReady( oa_word, oa_secs ) )
					return OrcCrown();
				endif
		"fairyring":	if( BroodReady( oa_word, oa_secs ) )
					BroodSay( "calls up a fairy ring. Run in, not out!" );
					Start_Script( ":orcs:fairyring", array{ me } );
					return 1;
				endif
		"pockets":	if( BroodPercent() > 25 )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcPockets();
					endif
				endif
		"walls":	if( oa_dist <= 1 )
					if( BroodReady( oa_word, oa_secs ) )
						return OrcWalls();
					endif
				endif
		"bowls":	if( BroodReady( oa_word, oa_secs ) )
					return OrcBowls();
				endif
		"wail":		if( BroodReady( oa_word, oa_secs ) )
					return OrcWail();
				endif
		"asterion":	return OrcAsterion( oa_opp );
		// 2026-12-18: the troll tribes (trollabilities.inc)
		"freezebreath":	if( oa_dist <= OrcArg( oa_word, 2, 3 ) )
					if( BroodReady( oa_word, oa_secs ) )
						return TrollBreath( oa_opp );
					endif
				endif
		"remembersfire":	if( BroodReady( oa_word, oa_secs ) )
					return TrollRemembersFire( oa_opp );
				endif
		"oath":		if( BroodPercent() < 50 )
					if( BroodReady( oa_word, oa_secs ) )
						return TrollOath( oa_opp );
					endif
				endif
		"hoardfever":	if( BroodPercent() <= OrcArg( oa_word, 4, 50 ) )
					if( BroodReady( oa_word, oa_secs ) )
						return TrollHoardFever();
					endif
				endif
		"everythingred":	if( BroodReady( oa_word, oa_secs ) )
					return TrollEverythingRed();
				endif
		"earthshaker":	if( oa_dist <= OrcArg( oa_word, 2, 4 ) )
					if( BroodReady( oa_word, oa_secs ) )
						return TrollEarthshaker();
					endif
				endif
		"twoatonce":	return TrollTwoAtOnce();
		"dream":	if( BroodWaits( oa_word ) )	// 2026-12-21 (review)
					return 0;
				endif
				oa_who := OrcFurthest( 1, OrcArg( oa_word, 2, 12 ) );
				if( oa_who )
					if( BroodReady( oa_word, oa_secs ) )
						BroodSay( OrcWords( "Dream", "whispers, and " + oa_who.name + " grows heavy-eyed" ) );
						TrollSleep( oa_who, OrcArg( oa_word, 3, 4 ), 1, "falls asleep" );
						return 1;
					endif
				endif
		"oldmagic":	if( oa_dist <= 8 )
					if( BroodReady( oa_word, oa_secs ) )
						return TrollOldMagic();
					endif
				endif
		"game":		return TrollGame( oa_opp );
		// 2026-12-21: the predator super bosses (predatorabilities.inc)
		"eggsacs":	if( BroodReady( oa_word, oa_secs ) )
					return PredEggSacs();
				endif
		"dreadvenom":	return PredDreadVenom( oa_opp );
		"unseen":	if( BroodReady( oa_word, oa_secs ) )
					return PredUnseen();
				endif
		"swallow":	if( oa_dist <= 2 )
					if( BroodReady( oa_word, oa_secs ) )
						return PredSwallow( oa_opp );
					endif
				endif
		"chaosswap":	if( BroodReady( oa_word, oa_secs ) )
					return PredChaosSwap();
				endif
		"bloodinwater":	if( BroodReady( oa_word, oa_secs ) )
					return PredBloodInWater();
				endif
		// 2026-12-21: the daemon super bosses (daemonabilities.inc)
		"rifts":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonRifts();
				endif
		"virtuebane":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonVirtueBane();
				endif
		"doomchain":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonDoomChain();
				endif
		"veiltear":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonVeilTear();
				endif
		"standstill":	if( BroodReady( oa_word, oa_secs ) )	// 2026-12-21: not "judgement", that one is the Ophidian Justicar's
					return DaemonJudgement();
				endif
		"naughty":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonNaughty();
				endif
		"stampede":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonStampede();
				endif
		"airbubble":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonAirBubble();
				endif
		"brambles":	if( BroodReady( oa_word, oa_secs ) )
					return DaemonBrambles();
				endif
		// 2026-12-21: the undead super bosses (undeadabilities.inc)
		"wellofsouls":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadWell();
				endif
		"contagion":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadContagion();
				endif
		"cowardice":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadCowardice();
				endif
		"lethe":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadLethe();
				endif
		"weighing":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadWeighing();
				endif
		"bloodmist":	if( BroodPercent() < 50 )
					if( BroodReady( oa_word, oa_secs ) )
						return UndeadBloodMist();
					endif
				endif
		"broadsides":	if( BroodReady( oa_word, oa_secs ) )
					return UndeadBroadsides();
				endif
		"gravebreath":	if( oa_dist <= OrcArg( oa_word, 2, 4 ) )
					if( BroodReady( oa_word, oa_secs ) )
						return UndeadGraveBreath( oa_opp );
					endif
				endif
		// 2026-12-22: the gargoyles (gargoyleabilities.inc)
		"champion":
		"foretell":
		"heartfire":
		"manacle":
		"countdown":
		"ordanord":
		"duststorm":
		"longwinter":
		"holdgate":
		"silence":
		"kindle":
		"shackle":
		"leech":
		"cleanse":
		"litany":
		"mendsdead":	if( BroodReady( oa_word, oa_secs ) )
					return GargTimed( oa_word );
				endif
		// 2026-12-22: the elemental bosses (elementalabilities.inc)
		"headwind":
		"charges":
		"coal":
		"thirst":
		"remembers":
		"orbit":
		"openheart":
		"sharerot":	if( BroodReady( oa_word, oa_secs ) )
					return ElemTimed( oa_word, oa_opp );
				endif
		// 2026-12-22: the human super bosses (humanabilities.inc)
		"barrels":
		"powderkegs":
		"joust":
		"ninewords":
		"threerules":
		"latecut":
		"quarantine":
		"thedance":
		"lightbeam":
		"chessmove":
		"thinice":
		"minecarts":
		"heelshadow":	if( BroodReady( oa_word, oa_secs ) )
					return HumanTimed( oa_word, oa_opp );
				endif
		// 2026-12-22: the dragon super bosses (dragonabilities.inc)
		"firerun":
		"spinningshell":
		"fiveholes":
		"frozensolid":
		"tworifts":
		"clutch":
		"wingbeats":
		"baddreams":
		"samegrave":
		"crimsonmeteor":
		"orbroll":
		"thegong":
		"threeanswers":
		"whirlpool":
		"thehunt":
		"thehush":
		"mirrorhide":
		"thepull":	if( TypeOf( oa_dragon_timed ) == "FunctionReference" )
					if( BroodReady( oa_word, oa_secs ) )
						return oa_dragon_timed.call( oa_word, oa_opp );
					endif
				endif
		// 2026-12-20: the plant super bosses (plantabilities.inc)
		"seedfall":	if( BroodReady( oa_word, oa_secs ) )
					return PlantSeedfall();
				endif
		// 2026-12-19: the giant tribes (giantabilities.inc)
		"twominds":	if( BroodReady( oa_word, oa_secs ) )
					return GiantTwoMinds( oa_opp );
				endif
		"rockfall":	if( BroodReady( oa_word, oa_secs ) )
					return GiantRockfall();
				endif
		"tideline":	if( oa_dist <= 6 )
					if( BroodReady( oa_word, oa_secs ) )
						return GiantTideLine( oa_opp );
					endif
				endif
		"stormcrown":	if( BroodReady( oa_word, oa_secs ) )
					return GiantStormCrown();
				endif
	endcase
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ calling and leading
function OrcHorn( oa_opp )

	if( GetObjProperty( me, "HornBlown" ) or !oa_opp )
		return 0;
	endif
	if( GetHp( me ) >= GetMaxHp( me ) )
		return 0;
	endif
	SetObjProperty( me, "HornBlown", 1 );
	if( OrcArg( "horn", 2 ) )
		BroodSay( "whistles on its fingers" );
		PlaySoundEffect( me, 0x0667 );
	else
		BroodSay( OrcWords( "Horn", "blows its horn" ) );
		PlaySoundEffect( me, 0x0664 );
	endif
	foreach oa_mob in OrcMates( OrcArg( "horn", 1, 12 ) )
		OrcSendAt( oa_mob, oa_opp );
	endforeach
	return 1;

endfunction

function OrcWarHorn( oa_opp )

	BroodSay( "blows the great horn" );
	PlaySoundEffect( me, 0x0664 );
	foreach oa_mob in OrcMates( OrcArg( "warhorn", 1, 20 ) )
		OrcBoost( oa_mob, OrcArg( "warhorn", 2, 115 ), OrcArg( "warhorn", 3, 30 ) );
		if( oa_opp and !oa_mob.warmode )
			OrcSendAt( oa_mob, oa_opp );
		endif
	endforeach
	OrcBoost( me, OrcArg( "warhorn", 2, 115 ), OrcArg( "warhorn", 3, 30 ) );
	return 1;

endfunction

function OrcOrders( oa_opp )

	var oa_who := BroodRandomPlayer( 10 );
	if( !oa_who )
		return 0;
	endif
	if( !CheckLineOfSight( me, oa_who ) )
		oa_who := oa_opp;
	endif
	BroodSay( "points at " + oa_who.name );
	if( !oa_who.isA( POLCLASS_NPC ) )
		PrintTextAbovePrivate( oa_who, "*they are all coming for you!*", oa_who );
	endif
	foreach oa_mob in OrcMates( OrcArg( "orders", 2, 8 ) )
		OrcSendAt( oa_mob, oa_who );
	endforeach
	return OrcGoFor( oa_who );

endfunction

function OrcRunsForHelp( oa_opp )

	if( OrcStuck() )
		return 0;
	endif
	var oa_near := 0, oa_dist := OrcArg( "runshelp", 1, 15 ) + 1;
	foreach oa_mob in OrcMates( OrcArg( "runshelp", 1, 15 ) )
		if( !oa_mob.warmode and Distance( me, oa_mob ) < oa_dist )
			oa_near := oa_mob;
			oa_dist := Distance( me, oa_mob );
		endif
	endforeach
	if( !oa_near )
		return 0;	// nobody to run to
	endif
	BroodSay( "runs for help" );
	var oa_until := ReadGameClock() + 8;
	while( ReadGameClock() < oa_until and Distance( me, oa_near ) > 2 )
		if( !RunToward( oa_near ) )
			RunTowardLocation( me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1 );
		endif
		Sleepms( GetNpcMoveDelay( me ) + 50 );
	endwhile
	if( Distance( me, oa_near ) > 3 )
		BroodSay( "turns at bay" );
		return 1;
	endif
	BroodSay( "has found help" );
	var oa_sent := 0;
	foreach oa_mob in OrcMates( 6 )
		if( oa_sent < OrcArg( "runshelp", 2, 3 ) and !oa_mob.warmode )
			OrcSendAt( oa_mob, oa_opp );
			oa_sent := oa_sent + 1;
		endif
	endforeach
	return 1;

endfunction

// The Elite Guard: brooddamage.inc hands it a third of the damage meant for a Captain or Urgath.
function OrcStepsIn()

	if( !OrcEvery( "stepsin", 2 ) )
		return 0;
	endif
	foreach oa_mob in OrcMates( OrcArg( "stepsin", 1, 4 ) )
		// 2026-12-18: a troll bodyguard guards any chief of its tribe; the orc Elite Guard keeps its two. 2026-12-19: a giant one too
		var oa_chief := 0;
		if( GetObjProperty( me, "Type" ) == "Troll" or GetObjProperty( me, "Type" ) == "Giantkin" )
			if( GetObjProperty( oa_mob, "LesserBoss" ) or GetObjProperty( oa_mob, "Boss" ) or GetObjProperty( oa_mob, "SuperBoss" ) )
				oa_chief := 1;
			endif
		endif
		if( oa_mob.npctemplate == "orccaptain" or oa_mob.npctemplate == "orcking" or oa_chief )
			SetObjProperty( oa_mob, "#BroodGuard", array{ me.serial, ReadGameClock() + 4, 33, OrcArg( "stepsin", 1, 4 ) } );
		endif
	endforeach
	return 1;

endfunction

// oa_percent of the damage for oa_secs: under 100 less, over 100 more (brooddamage.inc). Needs CProp BroodHook.
function OrcTakes( oa_mob, oa_percent, oa_secs )

	SetObjProperty( oa_mob, "#OrcTake", array{ oa_percent, ReadGameClock() + oa_secs } );
	return 1;

endfunction

function OrcShieldWall()

	if( !OrcEvery( "shieldwall", 2 ) )
		return 0;
	endif
	var oa_count := 0;
	foreach oa_mob in OrcMates( 2 )
		if( "shieldwall" in SplitWords( CStr( GetObjProperty( oa_mob, "Tricks" ) ), "," ) )
			oa_count := oa_count + 1;
		endif
	endforeach
	if( oa_count > 3 )
		oa_count := 3;
	endif
	if( !oa_count )
		EraseObjProperty( me, "#OrcWall" );
		return 0;
	endif
	if( !GetObjProperty( me, "#OrcWall" ) )
		BroodSay( "locks shields" );
	endif
	SetObjProperty( me, "#OrcWall", array{ 100 - 15 * oa_count, ReadGameClock() + 4 } );
	return 1;

endfunction

// Counts its own kind; the Howlpack wolves count the war wolves too. Kept apart from OrcBoost: it goes down again.
function OrcPack()

	if( !OrcEvery( "pack", 2 ) )
		return 0;
	endif
	var oa_kinds := array{ me.npctemplate };
	if( me.npctemplate == "howlpackdirewolf" or me.npctemplate == "howlpackwolf" )
		oa_kinds := array{ "howlpackdirewolf", "howlpackwolf" };
	endif
	var oa_count := 0;
	foreach oa_mob in OrcMates( OrcArg( "pack", 1, 4 ) )
		if( oa_mob.npctemplate in oa_kinds )
			oa_count := oa_count + 1;
		endif
	endforeach
	if( oa_count > 3 )
		oa_count := 3;
	endif
	SetObjProperty( me, "#BroodHit", 100 + 10 * oa_count );
	SetObjProperty( me, "#BroodHitUntil", ReadGameClock() + 4 );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ getting around
// Hides when nobody is near and waits. Damage, an order or somebody within 3 tiles brings it out; Detect Hidden or Reveal as well.
function OrcAmbush()

	if( me.frozen or me.paralyzed or IsInSafeArea( me ) )
		return 0;
	endif
	foreach oa_mob in ListMobilesNearLocationEx( me.x, me.y, me.z, 6, LISTEX_FLAG_NORMAL + LISTEX_FLAG_HIDDEN, me.realm )
		if( !oa_mob.isA( POLCLASS_NPC ) )
			return 0;
		endif
	endforeach

	DisableMainEvents();
	EnableEvents( SYSEVENT_ENTEREDAREA, 3 );
	EnableEvents( SYSEVENT_ENGAGED + SYSEVENT_DAMAGED );
	SetObjProperty( me, "AbilityHeld", 1 );	// 2026-12-21 (review): a restart in between left it hidden for good; modsetup.inc frees it
	me.hidden := 1;
	var oa_ev, oa_prey := 0;
	while( me.hidden and !oa_prey )
		oa_ev := os::wait_for_event( 10 );
		if( oa_ev )
			if( oa_ev.source )
				if( oa_ev.type != SYSEVENT_ENTEREDAREA )
					oa_prey := oa_ev.source;
				elseif( OrcReaches( oa_ev.source ) )
					oa_prey := oa_ev.source;
				endif
			endif
		endif
	endwhile
	me.hidden := 0;
	EraseObjProperty( me, "AbilityHeld" );
	DisableEvents( SYSEVENT_ENTEREDAREA );
	EnableMainEvents();
	if( !oa_prey )
		return 0;	// revealed: the idle loop sees who is there
	endif
	SetObjProperty( me, "#FirstHit", ReadGameClock() + 10 );	// brooddamage.inc: its first hit counts double
	BroodSay( OrcWords( "Ambush", "bursts out of hiding" ) );
	var oa_order := struct;
	oa_order.+type := EVID_ALL_ATTACK_CMD;
	oa_order.+source := oa_prey;
	SendEvent( me, oa_order );
	return 1;

endfunction

// Onto a free tile beside somebody. oa_behind: behind their back first. Returns 1 when it got there.
function OrcBeside( oa_who, oa_behind := 0 )

	var oa_ways := array{ array{ 0, -1 }, array{ 1, -1 }, array{ 1, 0 }, array{ 1, 1 }, array{ 0, 1 }, array{ -1, 1 }, array{ -1, 0 }, array{ -1, -1 } };	// 0 north, clockwise
	var oa_first := RandomInt( 8 );
	if( oa_behind )
		oa_first := ( CInt( oa_who.facing ) + 4 ) % 8;
	endif
	var oa_turns := array{ 0, 1, 7, 2, 6, 3, 5, 4 };
	foreach oa_turn in oa_turns
		var oa_way := oa_ways[ ( oa_first + oa_turn ) % 8 + 1 ];
		var oa_x := oa_who.x + oa_way[1], oa_y := oa_who.y + oa_way[2];
		if( CheckLosBetween( oa_who.x, oa_who.y, oa_who.z, oa_x, oa_y, oa_who.z, me.realm ) )
			if( MoveObjectToLocation( me, oa_x, oa_y, oa_who.z, me.realm ) )
				return 1;
			endif
		endif
	endforeach
	return 0;

endfunction

// oa_how: 0 a jump, 1 in smoke, 2 in smoke and behind them.
function OrcStep( oa_who, oa_how )

	var oa_x := me.x, oa_y := me.y, oa_z := me.z;
	if( !OrcBeside( oa_who, ( oa_how == 2 ) ) )
		return 0;
	endif
	if( oa_how )
		PlayStationaryEffect( oa_x, oa_y, oa_z, 0x3728, 10, 10, 0, me.realm );
		PlayObjectCenteredEffect( me, 0x3728, 10, 10 );
		PlaySoundEffect( me, 0x0228 );
		BroodSay( OrcWords( "Step", "steps out of the smoke" ) );
	else
		BroodSay( OrcWords( "Step", "springs across" ) );
	endif
	TurnToward( oa_who );
	return OrcGoFor( oa_who );

endfunction

function OrcGoreTarget( oa_opp )

	var oa_low := OrcArg( "gores", 2, 3 ), oa_high := OrcArg( "gores", 3, 7 );
	if( Distance( me, oa_opp ) >= oa_low and Distance( me, oa_opp ) <= oa_high )
		if( CheckLineOfSight( me, oa_opp ) )
			return oa_opp;
		endif
	endif
	return OrcFurthest( oa_low, oa_high );

endfunction

// Runs somebody down, following them, and knocks them back.
function OrcGores( oa_who )

	BroodSay( OrcWords( "Gores", "lowers its head and runs" ) );
	var oa_n;
	for( oa_n := 1; oa_n <= 9; oa_n := oa_n + 1 )
		if( !oa_who or me.dead )
			return 1;
		endif
		if( Distance( me, oa_who ) <= 1 )
			break;
		endif
		if( !MoveObjectToLocation( me, me.x + OrcSign( oa_who.x - me.x ), me.y + OrcSign( oa_who.y - me.y ), me.z, me.realm ) )
			break;
		endif
		TurnToward( oa_who );
		Sleepms( 90 );
	endfor
	if( Distance( me, oa_who ) > 1 )
		return 1;
	endif
	PlaySoundEffect( oa_who, 0x0133 );
	OrcHurt( oa_who, me, OrcArg( "gores", 4, 40 ), OrcArg( "gores", 5, 60 ) );
	OrcPush( oa_who, me.x, me.y, OrcArg( "gores", 6, 2 ) );
	return OrcGoFor( oa_who );

endfunction

// The tiles of a straight line from me over a spot, oa_len tiles long.
function OrcLine( oa_x, oa_y, oa_len )

	var oa_dx := CInt( oa_x ) - me.x, oa_dy := CInt( oa_y ) - me.y;
	var oa_most := Max( Abs( oa_dx ), Abs( oa_dy ) );
	var oa_tiles := array{};
	if( oa_most < 1 )
		return oa_tiles;
	endif
	var oa_n;
	for( oa_n := 1; oa_n <= oa_len; oa_n := oa_n + 1 )
		oa_tiles.append( array{ me.x + OrcRound( CDbl( oa_dx * oa_n ) / oa_most ), me.y + OrcRound( CDbl( oa_dy * oa_n ) / oa_most ) } );
	endfor
	return oa_tiles;

endfunction

function OrcRound( oa_value )

	if( oa_value < 0.0 )
		return 0 - CInt( 0.5 - oa_value );
	endif
	return CInt( oa_value + 0.5 );

endfunction

// Stamps, then runs in a straight line through where the target stood and 2 tiles further, 5 tiles at least. Everyone on the line is hurt once and
// thrown aside. oa_way: struct{ ms, lo, hi, reach, hold, drain }. Returns 2 when it ran into something solid, else 1.
function OrcCharge( oa_who, oa_way )

	TurnToward( oa_who );
	var oa_tiles := OrcLine( oa_who.x, oa_who.y, Max( 5, Min( Distance( me, oa_who ) + 2, oa_way.reach + 2 ) ) );
	SetOpponent( 0 );	// no swings while it gets ready
	Sleepms( oa_way.ms );
	if( me.dead or OrcStuck() )
		return 1;
	endif
	var oa_hit := dictionary, oa_result := 1;
	foreach oa_tile in oa_tiles
		foreach oa_mob in OrcReached( oa_tile[1], oa_tile[2], me.z, 0, me.realm, 0, 0 )
			if( !oa_hit.exists( oa_mob.serial ) )
				oa_hit[oa_mob.serial] := 1;
				OrcTrampled( oa_mob, oa_way, oa_tile );
			endif
		endforeach
		if( !MoveObjectToLocation( me, oa_tile[1], oa_tile[2], me.z, me.realm ) )
			if( !ListMobilesNearLocation( oa_tile[1], oa_tile[2], me.z, 0, me.realm ).size() )
				PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );	// not somebody: a wall, a tree, a drop
				oa_result := 2;
			endif
			break;
		endif
		Sleepms( 70 );
	endforeach
	if( oa_who )
		SetOpponent( oa_who );
		OrcGoFor( oa_who );
	endif
	return oa_result;

endfunction

function OrcTrampled( oa_mob, oa_way, oa_tile )

	PlaySoundEffect( oa_mob, 0x0133 );
	OrcHurt( oa_mob, me, oa_way.lo, oa_way.hi );
	if( !oa_mob )
		return 1;
	endif
	if( oa_mob.dead )
		return 1;
	endif
	if( oa_way.drain )
		SetStamina( oa_mob, CInt( GetStamina( oa_mob ) * ( 100 - oa_way.drain ) / 100 ) );
	endif
	// aside: across the line, whichever side is free
	var oa_dx := OrcSign( oa_tile[2] - me.y ), oa_dy := 0 - OrcSign( oa_tile[1] - me.x );
	if( !oa_dx and !oa_dy )
		oa_dx := 1;
	endif
	if( !MoveObjectToLocation( oa_mob, oa_mob.x + oa_dx, oa_mob.y + oa_dy, oa_mob.z, me.realm ) )
		MoveObjectToLocation( oa_mob, oa_mob.x - oa_dx, oa_mob.y - oa_dy, oa_mob.z, me.realm );
	endif
	if( oa_way.hold )
		if( !GetObjProperty( oa_mob, "FreeAction" ) and CanMod( oa_mob, "p" ) )
			DoTempMod( oa_mob, "p", 1, oa_way.hold );
		endif
	endif
	return 1;

endfunction

function OrcWounded( oa_opp, oa_range )

	var oa_pick := 0, oa_least := 100;
	foreach oa_mob in BroodPlayers( oa_range )
		var oa_percent := CInt( GetHp( oa_mob ) * 100 / Max( 1, GetMaxHp( oa_mob ) ) );
		if( oa_percent < oa_least and CheckLineOfSight( me, oa_mob ) )
			oa_pick := oa_mob;
			oa_least := oa_percent;
		endif
	endforeach
	if( !oa_pick )
		return 0;
	endif
	if( oa_pick.serial == oa_opp.serial )
		return 0;
	endif
	BroodSay( "smells blood" );
	return OrcGoFor( oa_pick );

endfunction

function OrcRetreat( oa_opp, oa_range )

	var oa_dx := OrcSign( me.x - oa_opp.x ), oa_dy := OrcSign( me.y - oa_opp.y );
	if( !oa_dx and !oa_dy )
		oa_dx := 1;
	endif
	var oa_n;
	for( oa_n := oa_range; oa_n >= 3; oa_n := oa_n - 1 )
		var oa_x := me.x + oa_dx * oa_n, oa_y := me.y + oa_dy * oa_n;
		var oa_spots := array{ array{ oa_x, oa_y }, array{ oa_x, oa_y + 2 }, array{ oa_x + 2, oa_y }, array{ oa_x, oa_y - 2 }, array{ oa_x - 2, oa_y } };
		foreach oa_spot in oa_spots
			if( CoordinateDistance( oa_spot[1], oa_spot[2], oa_opp.x, oa_opp.y ) > 2 )
				if( CheckLosBetween( me.x, me.y, me.z, oa_spot[1], oa_spot[2], me.z, me.realm ) )
					if( MoveObjectToLocation( me, oa_spot[1], oa_spot[2], me.z, me.realm ) )
						BroodSay( OrcWords( "Retreat", "jumps back" ) );
						TurnToward( oa_opp );
						return 1;
					endif
				endif
			endif
		endforeach
	endfor
	return 0;

endfunction

// Stunned or asleep by a script of :orcs: (CProp #Dazed: until when, erased when it is over): no blows and no abilities. Frozen alone does not
// stop its blows (combat.cfg AttackWhileFrozen). 2026-12-22 (review)
function OrcDazed( oa_opp )

	if( ReadGameClock() >= CInt( GetObjProperty( me, "#Dazed" ) ) )
		return 0;
	endif
	SetOpponent( 0 );
	while( ReadGameClock() < CInt( GetObjProperty( me, "#Dazed" ) ) and !me.dead )
		Sleepms( 250 );
	endwhile
	return OrcStandStill( oa_opp, 0 );

endfunction

// Out of the fight for a moment: no swings, no steps.
function OrcStandStill( oa_opp, oa_secs )

	SetOpponent( 0 );
	Sleep( oa_secs );
	if( oa_opp and !me.dead )
		if( !oa_opp.dead )
			SetOpponent( oa_opp );
			SetWarMode( 1 );
		endif
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ hits and blows
function OrcShieldBlow( oa_opp )

	if( oa_opp.isA( POLCLASS_NPC ) or ReadGameClock() < CInt( GetObjProperty( me, "#NextShieldBlow" ) ) )
		return 0;
	endif
	var oa_shield := AcidShield( oa_opp );
	if( !oa_shield )
		return 0;
	endif
	SetObjProperty( me, "#NextShieldBlow", ReadGameClock() + 60 );
	BroodSay( OrcWords( "Blow", "strikes at the shield" ) );
	PlaySoundEffect( oa_opp, 0x003F );
	if( CInt( oa_shield.hp ) > 2 )
		oa_shield.hp := CInt( oa_shield.hp ) - 1;
		IncRevision( oa_shield );
		SendSysMessage( oa_opp, "The blow cracks your " + oa_shield.desc + "." );
	endif
	return 1;

endfunction

// One weapon hit of mine, oa_percent of it, through the ordinary damage formula.
function OrcWeaponHit( oa_who, oa_percent )

	var oa_weapon := OrcWeapon();
	if( !oa_weapon )
		return 0;
	endif
	var oa_dice := GetConfigString( FindConfigElem( ReadConfigFile( ":*:itemdesc" ), oa_weapon.objtype ), "Damage" );
	if( !oa_dice )
		return 0;
	endif
	Start_Script( ":combat:mainhit", array{ me, oa_who, oa_weapon, 0, CInt( RandomDiceRoll( oa_dice ) * oa_percent / 100 ), 0 } );
	return 1;

endfunction

// The weapon in hand. Not me.weapon: of somebody unarmed that is the one pair of fists the whole server shares.
function OrcWeapon()

	var oa_weapon := GetEquipmentByLayer( me, 1 );
	if( !oa_weapon )
		oa_weapon := GetEquipmentByLayer( me, 2 );
	endif
	return oa_weapon;

endfunction

function OrcAxe( oa_opp )

	BroodSay( OrcWords( "Axe", "raises its axe. Step back!" ) );
	SetOpponent( 0 );
	Sleepms( 1500 );
	if( !oa_opp or me.dead )
		return 1;
	endif
	if( oa_opp.dead )
		return 1;
	endif
	if( Distance( me, oa_opp ) <= 1 )
		PlaySoundEffect( oa_opp, 0x023B );
		OrcWeaponHit( oa_opp, 200 );
	endif
	SetOpponent( oa_opp );
	return 1;

endfunction

function OrcSmash( oa_opp )

	BroodSay( OrcWords( "Smash", "winds up for a blow" ) );
	Sleepms( 1500 );
	if( !oa_opp or me.dead )
		return 1;
	endif
	if( Distance( me, oa_opp ) <= 1 )
		PlaySoundEffect( oa_opp, 0x0133 );
		OrcPush( oa_opp, me.x, me.y, OrcArg( "smash", 2, 2 ) );
		PrintTextAbove( oa_opp, "*" + oa_opp.name + " is knocked back*" );
	endif
	return 1;

endfunction

function OrcSteam()

	BroodSay( OrcWords( "Steam", "hisses" ) );
	PlaySoundEffect( me, 0x0231 );
	Sleep( 2 );
	if( me.dead )
		return 1;
	endif
	PlayObjectCenteredEffect( me, 0x3728, 10, 15 );
	PlaySoundEffect( me, SFX_SPELL_FLAME_STRIKE );
	foreach oa_mob in OrcReached( me.x, me.y, me.z, 1, me.realm )
		OrcHurt( oa_mob, me, OrcArg( "steam", 2 ), OrcArg( "steam", 3 ), "Fire" );
	endforeach
	return 1;

endfunction

function OrcSlam()

	BroodSay( OrcWords( "Slam", "raises both fists" ) );	// 2026-12-22: its own words for the shared moves (CProps SaySlam SayGuard SayAxe SayBog SayVolley SaySnares SayIce SayNet SayWhiteout)
	Sleepms( 1500 );
	if( me.dead )
		return 1;
	endif
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	PlayObjectCenteredEffect( me, 0x3728, 10, 15 );
	foreach oa_mob in OrcReached( me.x, me.y, me.z, 2, me.realm )
		OrcHurt( oa_mob, me, OrcArg( "slam", 2, 90 ), OrcArg( "slam", 3, 130 ) );
		if( oa_mob )
			SetStamina( oa_mob, CInt( GetStamina( oa_mob ) * 2 / 3 ) );
		endif
	endforeach
	return 1;

endfunction

// Is this mobile in front of me, one step of the compass either way?
function OrcInFront( oa_who )

	var oa_dx := oa_who.x - me.x, oa_dy := oa_who.y - me.y;
	if( !oa_dx and !oa_dy )
		return 1;
	endif
	var oa_off := Abs( CInt( me.facing ) - OrcCompass( oa_dx, oa_dy ) );
	if( oa_off > 4 )
		oa_off := 8 - oa_off;
	endif
	return ( oa_off <= 1 );

endfunction

function OrcCone( oa_len, oa_lo, oa_hi )

	PlaySoundEffect( me, SFX_SPELL_FLAME_STRIKE );
	foreach oa_mob in OrcReached( me.x, me.y, me.z, oa_len, me.realm )
		if( OrcInFront( oa_mob ) )
			PlayMovingEffect( me, oa_mob, 0x36D4, 7, 0, 1 );
			OrcHurt( oa_mob, me, oa_lo, oa_hi, "Fire" );
		endif
	endforeach
	return 1;

endfunction

function OrcVoice( oa_opp )

	TurnToward( oa_opp );
	SetOpponent( 0 );
	BroodSay( "draws breath. Get behind it!" );
	Sleep( 3 );
	if( me.dead )
		return 1;
	endif
	BroodSay( "ROARS" );
	OrcCone( OrcArg( "voice", 2, 8 ), OrcArg( "voice", 3 ), OrcArg( "voice", 4 ) );
	if( oa_opp )
		SetOpponent( oa_opp );
	endif
	return 1;

endfunction

// The tiles ahead of me towards somebody as { x, y, z }.
function OrcTilesAhead( oa_who, oa_len )

	var oa_found := array{};
	foreach oa_tile in OrcLine( oa_who.x, oa_who.y, oa_len )
		oa_found.append( array{ oa_tile[1], oa_tile[2], me.z } );
	endforeach
	return oa_found;

endfunction

// Across a player, from one side to the other, 12 long and 3 wide. The dragon flies over: nothing starts at her.
function OrcFlight()

	var oa_who := BroodRandomPlayer( 12 );
	if( !oa_who )
		return 0;
	endif
	BroodSay( "looks up. A shadow passes over" );
	PlaySoundEffect( me, 0x016A );
	var oa_tiles := array{};
	var oa_n, oa_side, oa_flip := RandomInt( 2 );
	for( oa_n := -6; oa_n <= 5; oa_n := oa_n + 1 )
		for( oa_side := -1; oa_side <= 1; oa_side := oa_side + 1 )
			if( oa_flip )
				oa_tiles.append( array{ oa_who.x + oa_n, oa_who.y + oa_side, oa_who.z } );
			else
				oa_tiles.append( array{ oa_who.x + oa_side, oa_who.y + oa_n, oa_who.z } );
			endif
		endfor
	endfor
	Start_Script( ":orcs:strip", array{ me, oa_tiles, me.realm, 3000, OrcArg( "flight", 2, 130 ), OrcArg( "flight", 3, 170 ), "Fire", 1175 } );
	return 1;

endfunction

function OrcVolley()

	var oa_near := BroodPlayers( BROOD_SIGHT );
	if( !oa_near.size() )
		return 0;
	endif
	var oa_spots := array{};
	var oa_n;
	for( oa_n := 1; oa_n <= 4; oa_n := oa_n + 1 )
		var oa_mob := oa_near[ RandomInt( oa_near.size() ) + 1 ];
		if( oa_n == 1 )
			oa_spots.append( array{ oa_mob.x, oa_mob.y, oa_mob.z } );
		else
			oa_spots.append( array{ oa_mob.x + RandomInt( 5 ) - 2, oa_mob.y + RandomInt( 5 ) - 2, oa_mob.z } );
		endif
	endfor
	BroodSay( OrcWords( "Volley", "raises his hand" ) );
	// 2026-12-22: CProp VolleyArt (and VolleyHue): what comes down, else arrows
	var oa_falls := CInt( GetObjProperty( me, "VolleyArt" ) );
	if( !oa_falls )
		oa_falls := 0x0F42;
	endif
	Start_Script( ":broodkin:cavein", array{ me, oa_spots, me.realm, OrcArg( "volley", 2 ), OrcArg( "volley", 3 ), "look up!", oa_falls, CInt( GetObjProperty( me, "VolleyHue" ) ) } );
	return 1;

endfunction

function OrcThrowPot( oa_who, oa_lo, oa_hi )

	PlayMovingEffectXYZ( me.x, me.y, me.z + 15, oa_who.x, oa_who.y, oa_who.z, 0x0F0D, 8, 0, 0, me.realm );
	Start_Script( ":orcs:blast", array{ me, oa_who.x, oa_who.y, oa_who.z, me.realm, oa_lo, oa_hi, 2, 3, "" } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ traps and weather
function OrcNet( oa_who, oa_secs )

	BroodSay( OrcWords( "Net", "throws a net" ) );
	PlayMovingEffectXYZ( me.x, me.y, me.z + 15, oa_who.x, oa_who.y, oa_who.z, 0x0DCA, 8, 0, 0, me.realm );
	if( GetObjProperty( oa_who, "FreeAction" ) )
		PrintTextAbove( oa_who, "*" + oa_who.name + " slips the net*" );
		return 1;
	endif
	if( !CanMod( oa_who, "p" ) )
		return 1;
	endif
	OrcPool( "net", me, oa_who.x, oa_who.y, oa_who.z, me.realm, oa_secs, array{ array{ "WebVictim", CInt( oa_who.serial ) }, array{ "WebHealth", 1 } } );
	DoTempMod( oa_who, "p", 1, oa_secs );
	return 1;

endfunction

function OrcHarpoon( oa_who )

	// 2026-12-22: CProp SayHarpoon, its own words (a tongue, a vine, a tentacle). Then nothing flies, unless CProp HarpoonArt names a picture.
	BroodSay( OrcWords( "Harpoon", "throws a harpoon on a rope" ) );
	var oa_art := 0x7661;
	if( GetObjProperty( me, "SayHarpoon" ) )
		oa_art := CInt( GetObjProperty( me, "HarpoonArt" ) );
	endif
	if( oa_art )
		PlayMovingEffect( me, oa_who, oa_art, 10, 0, 0 );
	endif
	Sleepms( 400 );
	if( !oa_who )
		return 1;
	endif
	if( oa_who.dead )
		return 1;
	endif
	PrintTextAbove( oa_who, "*" + oa_who.name + " is hauled in*" );
	var oa_n;
	for( oa_n := 1; oa_n <= 4; oa_n := oa_n + 1 )
		if( Distance( me, oa_who ) <= 1 )
			break;
		endif
		if( !MoveObjectToLocation( oa_who, oa_who.x + OrcSign( me.x - oa_who.x ), oa_who.y + OrcSign( me.y - oa_who.y ), oa_who.z, me.realm ) )
			break;
		endif
		Sleepms( 80 );
	endfor
	return 1;

endfunction

// Nine tiles around a player: a warning, and 2 seconds later the bog.
function OrcBog()

	var oa_who := BroodRandomPlayer( 10 );
	if( !oa_who )
		return 0;
	endif
	var oa_x := oa_who.x, oa_y := oa_who.y, oa_z := oa_who.z;
	BroodSay( OrcWords( "Bog", "sings to the ground" ) );
	var oa_mark := CreateItemAtLocation( oa_x, oa_y, oa_z, 0x4000D4, 1, me.realm );
	if( oa_mark )
		oa_mark.color := 2207;
		PrintTextAbove( oa_mark, "*the ground bubbles*" );
	endif
	Sleep( 2 );
	if( oa_mark.serial )
		DestroyItem( oa_mark );
	endif
	var oa_dx, oa_dy;
	for( oa_dx := -1; oa_dx <= 1; oa_dx := oa_dx + 1 )
		for( oa_dy := -1; oa_dy <= 1; oa_dy := oa_dy + 1 )
			OrcPool( "bog", me, oa_x + oa_dx, oa_y + oa_dy, oa_z, me.realm, 10, array{ array{ "PoolPoison", 1 } } );
		endfor
	endfor
	return 1;

endfunction

// One trap on a free tile beside somebody; oa_most of mine at a time.
function OrcTrapBeside( oa_who, oa_kind, oa_most, oa_secs )

	var oa_mine := 0;
	foreach oa_item in ListItemsNearLocationOfType( me.x, me.y, me.z, 18, 0x4000F0, me.realm )
		if( CInt( GetObjProperty( oa_item, "PoolOwner" ) ) == me.serial )
			oa_mine := oa_mine + 1;
		endif
	endforeach
	if( oa_mine >= oa_most )
		return 0;
	endif
	var oa_n;
	for( oa_n := 1; oa_n <= 6; oa_n := oa_n + 1 )
		var oa_x := oa_who.x + RandomInt( 3 ) - 1, oa_y := oa_who.y + RandomInt( 3 ) - 1;
		if( oa_x != oa_who.x or oa_y != oa_who.y )
			if( OrcFloorAt( oa_x, oa_y, oa_who.z ) )
				return OrcPool( oa_kind, me, oa_x, oa_y, oa_who.z, me.realm, oa_secs );
			endif
		endif
	endfor
	return 0;

endfunction

// Can somebody stand there, about as high as oa_z, and is nobody standing there now?
function OrcFloorAt( oa_x, oa_y, oa_z )

	var oa_info := GetStandingHeight( oa_x, oa_y, oa_z, me.realm );
	if( !oa_info )
		return 0;
	endif
	if( Abs( oa_info.z - oa_z ) > 5 )
		return 0;
	endif
	return ( ListMobilesNearLocation( oa_x, oa_y, oa_z, 0, me.realm ).size() == 0 );

endfunction

function OrcSnareRings()

	BroodSay( "pulls a lever: do not move!" );
	PlaySoundEffect( me, 0x0133 );
	var oa_done := 0, oa_dx, oa_dy;
	foreach oa_mob in BroodPlayers( 12 )
		if( oa_done < 6 )
			oa_done := oa_done + 1;
			for( oa_dx := -2; oa_dx <= 2; oa_dx := oa_dx + 1 )
				for( oa_dy := -2; oa_dy <= 2; oa_dy := oa_dy + 1 )
					if( Abs( oa_dx ) == 2 or Abs( oa_dy ) == 2 )
						if( OrcFloorAt( oa_mob.x + oa_dx, oa_mob.y + oa_dy, oa_mob.z ) )
							OrcPool( "snare", me, oa_mob.x + oa_dx, oa_mob.y + oa_dy, oa_mob.z, me.realm, 4 );
						endif
					endif
				endfor
			endfor
		endif
	endforeach
	return 1;

endfunction

function OrcWhiteout( oa_range, oa_secs )

	BroodSay( OrcWords( "Whiteout", "calls the snow down" ) );
	var oa_numb := "The whiteout numbs your arms.";
	if( GetObjProperty( me, "SayWhiteout" ) )
		oa_numb := "Your arms go numb.";
	endif
	PlaySoundEffect( me, 0x0231 );
	PlayObjectCenteredEffect( me, 0x376A, 10, 30 );
	foreach oa_mob in BroodPlayers( oa_range )
		if( OrcCampfire( oa_mob ) )
			SendSysMessage( oa_mob, "The campfire keeps the cold away." );
		else
			PlayObjectCenteredEffect( oa_mob, 0x376A, 10, 20 );
			OrcSlow( oa_mob, ORC_SLOW_THIRD, oa_secs, oa_numb );
		endif
	endforeach
	return 1;

endfunction

function OrcSecondMouth( oa_range, oa_secs )

	var oa_near := BroodPlayers( oa_range );
	if( !oa_near.size() )
		return 0;
	endif
	BroodSay( OrcWords( "Mouth", "howls with its other mouth" ) );
	PlaySoundEffect( me, 0x0482 );
	foreach oa_mob in oa_near
		if( CInt( GetObjProperty( oa_mob, "mr" ) ) >= 4 )
			EraseObjProperty( oa_mob, "mr" );	// Magic Reflection takes it, and is spent
			BuffOff( oa_mob, "magicreflection" );
			PlayObjectCenteredEffect( oa_mob, FX_SPELL_MAGIC_REFLECTION, 10, 10 );
		elseif( CInt( GetObjProperty( oa_mob, "Permmr" ) ) >= 4 )
			PlayObjectCenteredEffect( oa_mob, FX_SPELL_MAGIC_REFLECTION, 10, 10 );
		elseif( CanModNoConflict( oa_mob, "all" ) )
			PlayObjectCenteredEffect( oa_mob, FX_SPELL_CURSE, 10, 10 );
			DoTempMod( oa_mob, "all", -15, oa_secs );
		endif
	endforeach
	return 1;

endfunction

// Three pieces of low fence behind somebody, seen from Kastor.
function OrcIronGate( oa_who )

	var oa_dx := OrcSign( oa_who.x - me.x ), oa_dy := OrcSign( oa_who.y - me.y );
	var oa_across := ( Abs( oa_who.x - me.x ) >= Abs( oa_who.y - me.y ) );
	var oa_n, oa_x, oa_y, oa_fence;
	BroodSay( OrcWords( "Gate", "shuts the gate" ) );
	PlaySoundEffect( oa_who, 0x00EC );
	for( oa_n := -1; oa_n <= 1; oa_n := oa_n + 1 )
		if( oa_across )
			oa_x := oa_who.x + oa_dx * 2;
			oa_y := oa_who.y + oa_n;
		else
			oa_x := oa_who.x + oa_n;
			oa_y := oa_who.y + oa_dy * 2;
		endif
		if( OrcFloorAt( oa_x, oa_y, oa_who.z ) )
			oa_fence := OrcPool( "fence", me, oa_x, oa_y, oa_who.z, me.realm, 10 );
			if( oa_fence and oa_across )
				oa_fence.graphic := 0x085E;	// the piece that runs north to south
			endif
		endif
	endfor
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ guards and hides
function OrcMoss()

	if( GetHp( me ) >= GetMaxHp( me ) )
		return 0;
	endif
	if( !OrcEvery( "moss", 2 ) )
		return 0;
	endif
	var oa_fire := GetObjProperty( me, "#FireHit" );	// damages.inc: the clock when fire last reached it
	if( oa_fire )
		if( ReadGameClock() - CInt( oa_fire ) < 15 )
			if( !orc_flags.exists( "mossburnt" ) )
				orc_flags["mossburnt"] := 1;
				BroodSay( OrcWords( "Moss", "stops growing: the moss burns" ) );
			endif
			return 0;
		endif
	endif
	if( orc_flags.exists( "mossburnt" ) )
		orc_flags.erase( "mossburnt" );
	endif
	HealDamage( me, CInt( GetMaxHp( me ) / 100 ) );
	return 1;

endfunction

// Ice plates: how many have fallen is kept on the NPC, so an AI restart gives none back for free and takes none off twice.
function OrcPlateFalls()

	OrcPlatesBack();	// 2026-12-22: 30 seconds without fire count first; this hit restarted the timer before the check
	SetObjProperty( me, "#PlatesAt", ReadGameClock() );
	var oa_gone := CInt( GetObjProperty( me, "#PlatesGone" ) );
	if( oa_gone >= 6 )
		return 0;
	endif
	SetObjProperty( me, "#PlatesGone", oa_gone + 1 );
	me.ar_mod := CInt( me.ar_mod ) - 25;
	PlaySoundEffect( me, 0x003F );
	BroodSay( OrcWords( "Plate", "loses a plate of ice" ) );
	return 1;

endfunction

function OrcPlatesBack()

	var oa_gone := CInt( GetObjProperty( me, "#PlatesGone" ) );
	if( !oa_gone )
		return 0;
	endif
	if( ReadGameClock() - CInt( GetObjProperty( me, "#PlatesAt" ) ) < 30 )
		return 0;
	endif
	EraseObjProperty( me, "#PlatesGone" );
	me.ar_mod := CInt( me.ar_mod ) + 25 * oa_gone;
	BroodSay( OrcWords( "Plates", "freezes over again" ) );
	return 1;

endfunction

// One player for 20 seconds; the numbers are in brooddamage.inc. It ends when that player dies, leaves or logs out.
function OrcDuel( oa_opp )

	var oa_duel := GetObjProperty( me, "#Duel" );
	if( TypeOf( oa_duel ) == "Array" )
		var oa_foe := SystemFindObjectBySerial( CInt( oa_duel[1] ) );
		var oa_over := 0;
		if( ReadGameClock() > CInt( oa_duel[2] ) or !oa_foe )
			oa_over := 1;
		elseif( oa_foe.dead or oa_foe.hidden or oa_foe.concealed or oa_foe.realm != me.realm )
			oa_over := 1;
		elseif( Distance( me, oa_foe ) > 12 )
			oa_over := 1;
		endif
		if( oa_over )
			EraseObjProperty( me, "#Duel" );
			BroodSay( "ends the duel" );
		elseif( oa_opp.serial != oa_foe.serial )
			OrcGoFor( oa_foe );
		endif
		return 0;
	endif
	if( !BroodReady( "duel", OrcArg( "duel", 1, 45 ) ) )
		return 0;
	endif
	if( !BroodValidPlayer( oa_opp ) )
		return 0;
	endif
	SetObjProperty( me, "#Duel", array{ oa_opp.serial, ReadGameClock() + OrcArg( "duel", 2, 20 ) } );
	BroodSay( "bows to " + oa_opp.name );
	SendSysMessage( oa_opp, "You are challenged to a duel: for " + CStr( OrcArg( "duel", 2, 20 ) ) + " seconds it fights only you, and only you can really hurt it.", FONT_BOLD, 3871 );
	return 1;

endfunction

function OrcRedHot( oa_secs )

	BroodSay( "glows red hot" );
	SetObjProperty( me, "#RedHotUntil", ReadGameClock() + oa_secs );	// brooddamage.inc burns whoever strikes him
	EraseObjProperty( me, "#BroodCold" );
	PlayObjectCenteredEffect( me, FX_SPELL_FLAME_STRIKE, 10, 20 );
	return 1;

endfunction

function OrcCoolsDown()

	if( !GetObjProperty( me, "#RedHotUntil" ) )
		return 0;
	endif
	if( ReadGameClock() > CInt( GetObjProperty( me, "#RedHotUntil" ) ) )
		EraseObjProperty( me, "#RedHotUntil" );
		BroodSay( "cools down" );
	elseif( CInt( GetObjProperty( me, "#BroodCold" ) ) >= 500 )
		EraseObjProperty( me, "#RedHotUntil" );
		EraseObjProperty( me, "#BroodCold" );
		PlayObjectCenteredEffect( me, 0x3728, 10, 20 );
		BroodSay( "goes out in a cloud of steam" );
	endif
	return 0;

endfunction

// Swings 10% faster for every quarter of its health it has lost. The bonus is saved with the weapon, so what was added is kept there too.
function OrcRage()

	if( !OrcEvery( "rage", 2 ) )
		return 0;
	endif
	var oa_weapon := OrcWeapon();
	if( !oa_weapon )
		return 0;
	endif
	var oa_steps := CInt( ( 100 - BroodPercent() ) / 25 );
	if( oa_steps > 3 )
		oa_steps := 3;
	endif
	var oa_base := CInt( GetConfigInt( FindConfigElem( ReadConfigFile( ":*:itemdesc" ), oa_weapon.objtype ), "Speed" ) );
	var oa_want := CInt( oa_base * 10 * oa_steps / 100 );
	var oa_has := CInt( GetObjProperty( oa_weapon, "RageSpeed" ) );
	if( oa_want == oa_has )
		return 0;
	endif
	oa_weapon.speed_mod := CInt( oa_weapon.speed_mod ) - oa_has + oa_want;
	SetObjProperty( oa_weapon, "RageSpeed", oa_want );
	if( oa_want > oa_has )
		BroodSay( "sees red" );
	else
		BroodSay( "calms down a little" );
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ things you can attack
// oa_props: array of { name, value }. Returns the item or 0.
function OrcThing( oa_kind, oa_objtype, oa_x, oa_y, oa_secs, oa_props := 0 )

	var oa_info := GetStandingHeight( oa_x, oa_y, me.z, me.realm );
	var oa_z := me.z;
	if( oa_info )
		oa_z := oa_info.z;
	endif
	var oa_desc := GetItemDescriptor( oa_objtype );
	oa_desc.CProps.Insert( "ThingKind", oa_kind );
	oa_desc.CProps.Insert( "ThingOwner", CInt( me.serial ) );
	oa_desc.CProps.Insert( "ThingSecs", oa_secs );
	if( oa_props )
		foreach oa_prop in oa_props
			oa_desc.CProps.Insert( oa_prop[1], oa_prop[2] );
		endforeach
	endif
	return CreateItemAtLocation( oa_x, oa_y, oa_z, oa_desc, 1, me.realm );

endfunction

// My things of one kind that still stand.
function OrcThings( oa_objtype )

	var oa_found := array{};
	foreach oa_item in ListItemsNearLocationOfType( me.x, me.y, me.z, 18, oa_objtype, me.realm )
		if( CInt( GetObjProperty( oa_item, "ThingOwner" ) ) == me.serial )
			oa_found.append( oa_item );
		endif
	endforeach
	return oa_found;

endfunction

function OrcJackBox( oa_opp )

	if( !OrcThing( "box", 0x4000F5, me.x, me.y, 15, array{ array{ "ThingLo", 70 }, array{ "ThingHi", 100 }, array{ "ThingReach", 2 } } ) )
		return 0;
	endif
	BroodSay( "leaves you a present" );
	return OrcRetreat( oa_opp, 5 );

endfunction

// Stone walls 2 tiles out around him, never where somebody stands.
function OrcWalls()

	BroodSay( "shuts the maze" );
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	SetObjProperty( me, "#WallsUntil", ReadGameClock() + 8 );
	var oa_dx, oa_dy, oa_wall;
	for( oa_dx := -2; oa_dx <= 2; oa_dx := oa_dx + 1 )
		for( oa_dy := -2; oa_dy <= 2; oa_dy := oa_dy + 1 )
			if( Abs( oa_dx ) == 2 or Abs( oa_dy ) == 2 )
				if( OrcFloorAt( me.x + oa_dx, me.y + oa_dy, me.z ) )
					oa_wall := OrcThing( "wall", 0x4000F4, me.x + oa_dx, me.y + oa_dy, 8 );
					if( oa_wall )
						oa_wall.graphic := UOBJ_STONEWALL_NS;
						if( Abs( oa_dy ) == 2 )
							oa_wall.graphic := UOBJ_STONEWALL_EW;
						endif
					endif
				endif
			endif
		endfor
	endfor
	return 1;

endfunction

// Recall, Gate, runebooks and Teleport stop working near him: areas.inc and teleport.src read the clock.
function OrcNoTravel()

	if( !OrcEvery( "thread", 2 ) )
		return 0;
	endif
	foreach oa_mob in ListMobilesNearLocationEx( me.x, me.y, me.z, 12, LISTEX_FLAG_NORMAL + LISTEX_FLAG_HIDDEN, me.realm )
		if( !oa_mob.isA( POLCLASS_NPC ) and !oa_mob.cmdlevel )
			SetObjProperty( oa_mob, "#NoTravelUntil", ReadGameClock() + 5 );
		endif
	endforeach
	return 1;

endfunction

function OrcBowls()

	var oa_near := BroodPlayers( 10 );
	if( !oa_near.size() or GetObjProperty( me, "#BowlsAt" ) )
		return 0;
	endif
	BroodSay( "stokes the fire. Put out the bowls!" );
	var oa_spots := array{ array{ 4, 0 }, array{ -4, 0 }, array{ 0, 4 }, array{ 0, -4 } };
	var oa_count := Min( 4, oa_near.size() + 1 ), oa_made := 0;
	foreach oa_spot in oa_spots
		if( oa_made < oa_count )
			if( OrcFloorAt( me.x + oa_spot[1], me.y + oa_spot[2], me.z ) )
				if( OrcThing( "bowl", 0x4000F3, me.x + oa_spot[1], me.y + oa_spot[2], 14 ) )
					oa_made := oa_made + 1;
				endif
			endif
		endif
	endforeach
	if( oa_made )
		SetObjProperty( me, "#BowlsAt", ReadGameClock() + 12 );
	endif
	return 1;

endfunction

function OrcBowlsDone()

	var oa_when := GetObjProperty( me, "#BowlsAt" );
	if( !oa_when )
		return 0;
	endif
	var oa_left := OrcThings( 0x4000F3 );
	if( !oa_left.size() )
		EraseObjProperty( me, "#BowlsAt" );
		BroodSay( "finds the fire gone out" );
		return 0;
	endif
	if( ReadGameClock() < CInt( oa_when ) )
		return 0;
	endif
	EraseObjProperty( me, "#BowlsAt" );
	BroodSay( "lets the heat go" );
	PlaySoundEffect( me, SFX_SPELL_FLAME_STRIKE );
	PlayObjectCenteredEffect( me, FX_SPELL_FLAME_STRIKE, 10, 30 );
	foreach oa_mob in OrcReached( me.x, me.y, me.z, 10, me.realm )
		PlayObjectCenteredEffect( oa_mob, FX_SPELL_FLAME_STRIKE, 10, 20 );
		OrcHurt( oa_mob, me, 40 * oa_left.size(), 50 * oa_left.size(), "Fire" );
	endforeach
	foreach oa_bowl in oa_left
		DestroyItem( oa_bowl );
	endforeach
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ chiefs and bosses
function OrcKnives( oa_most )

	var oa_have := BroodHelpers( "gutterknifesneak" ).size();
	if( oa_have >= oa_most )
		return 0;
	endif
	BroodSay( "flips a coin into the gutter" );
	BroodHelper( "gutterknifesneak", me.x + 1, me.y, me.z );
	if( oa_have + 1 < oa_most )
		BroodHelper( "gutterknifesneak", me.x, me.y + 1, me.z );
	endif
	return 1;

endfunction

// Runs for 8 seconds and loses 100 of his own gold. death.src takes it off what his corpse pays (CProp GoldDropped).
function OrcTrail( oa_opp )

	if( OrcStuck() )
		return 0;
	endif
	BroodSay( "runs, and his purse has a hole" );
	var oa_until := ReadGameClock() + 8, oa_drops := 0, oa_steps := 0;
	while( ReadGameClock() < oa_until and !me.dead )
		if( oa_opp )
			RunAwayFrom( oa_opp );
		endif
		Sleepms( GetNpcMoveDelay( me ) + 50 );
		oa_steps := oa_steps + 1;
		if( oa_steps % 4 == 0 and oa_drops < 4 )
			if( CreateItemAtLocation( me.x, me.y, me.z, 0x0EED, 25, me.realm ) )
				oa_drops := oa_drops + 1;
				SetObjProperty( me, "GoldDropped", CInt( GetObjProperty( me, "GoldDropped" ) ) + 25 );
			endif
		endif
	endwhile
	return 1;

endfunction

function OrcRaiseBones()

	if( BroodHelpers( "gravechantbones" ).size() >= 6 )
		return 0;
	endif
	var oa_raised := 0;
	foreach oa_item in ListItemsNearLocation( me.x, me.y, me.z, 10, me.realm )
		if( oa_raised < 4 and oa_item.isA( POLCLASS_CORPSE ) )
			if( GetObjProperty( oa_item, "Type" ) == "Orc" and !GetObjProperty( oa_item, "LeaderSerial" ) )
				if( !GetObjProperty( oa_item, "cut" ) and !GetObjProperty( oa_item, "#BroodRaised" ) and !GetObjProperty( oa_item, "#Stirring" ) )
					SetObjProperty( oa_item, "#BroodRaised", 1 );	// the corpse and its loot stay
					if( BroodHelper( "gravechantbones", oa_item.x, oa_item.y, oa_item.z ) )
						oa_raised := oa_raised + 1;
					endif
				endif
			endif
		endif
	endforeach
	while( oa_raised < 2 )	// they climb out of the ground
		if( !BroodHelper( "gravechantbones", me.x + RandomInt( 5 ) - 2, me.y + RandomInt( 5 ) - 2, me.z ) )
			break;
		endif
		oa_raised := oa_raised + 1;
	endwhile
	BroodSay( "calls: the dead still serve!" );
	return oa_raised;

endfunction

// Half damage while two of the bones stand within 8 tiles, and you can see it.
function OrcBoneCircle()

	if( !OrcEvery( "bonecircle", 2 ) )
		return 0;
	endif
	var oa_count := 0;
	foreach oa_mob in OrcMates( 8 )
		if( oa_mob.npctemplate == "gravechantbones" )
			oa_count := oa_count + 1;
		endif
	endforeach
	if( oa_count >= 2 )
		if( !GetObjProperty( me, "#BroodTake" ) )
			BroodSay( "stands in a circle of bones" );
		endif
		SetObjProperty( me, "#BroodTake", 50 );
		PlayObjectCenteredEffect( me, 0x376A, 10, 20 );
	elseif( GetObjProperty( me, "#BroodTake" ) )
		EraseObjProperty( me, "#BroodTake" );
		BroodSay( "stands alone: the circle is broken" );
	endif
	return 1;

endfunction

// Red at 75% (25% harder), white at 50% (weapons do half), black at 25% (turns back a spell, again 5 seconds after).
function OrcMasks()

	if( BroodStage( "MaskStage", array{ 75, 50, 25 } ) )
		EraseObjProperty( me, "#MaskOn" );
	endif
	var oa_stage := CInt( GetObjProperty( me, "MaskStage" ) );
	if( !oa_stage )
		return 0;
	endif
	if( CInt( GetObjProperty( me, "#MaskOn" ) ) != oa_stage )	// a new mask, or the server was restarted
		SetObjProperty( me, "#MaskOn", oa_stage );
		EraseObjProperty( me, "#BroodHit" );
		EraseObjProperty( me, "#WhiteMask" );
		PlaySoundEffect( me, 0x0228 );
		case( oa_stage )
			1:	me.color := 38;
				SetObjProperty( me, "#BroodHit", 125 );
				SetObjProperty( me, "#BroodHitUntil", ReadGameClock() + 86400 );
				BroodSay( "puts on the red mask, and strikes harder" );
			2:	me.color := 1153;
				SetObjProperty( me, "#WhiteMask", 1 );		// brooddamage.inc
				BroodSay( "puts on the white mask, and steel slides off" );
			3:	me.color := 1175;
				SetObjProperty( me, "mr", ORC_MIRROR );
				BroodSay( "puts on the black mask, and your spells look back at you" );
		endcase
	endif
	if( oa_stage == 3 )
		if( GetObjProperty( me, "mr" ) )
			EraseObjProperty( me, "#MaskSpent" );
		elseif( !GetObjProperty( me, "#MaskSpent" ) )
			SetObjProperty( me, "#MaskSpent", ReadGameClock() );
		elseif( ReadGameClock() >= CInt( GetObjProperty( me, "#MaskSpent" ) ) + 5 )
			SetObjProperty( me, "mr", ORC_MIRROR );
			PlayObjectCenteredEffect( me, FX_SPELL_MAGIC_REFLECTION, 10, 10 );
		endif
	endif
	return 1;

endfunction

// Two champions of two clans at 75, 50 and 25%; half damage while one of them lives.
function OrcChampions()

	if( BroodStage( "ChampionStage", array{ 75, 50, 25 } ) )
		var oa_clans := array{ "bloodspike", "mirefang", "whitepelt", "sandjaw", "gravechant", "redmask", "pitforge" };
		var oa_hues := array{ 1538, 2207, 1154, 1801, 1891, 1645, 1109 };
		var oa_first := RandomInt( 7 ) + 1;
		var oa_picks := array{ oa_first, ( oa_first + RandomInt( 6 ) ) % 7 + 1 };
		BroodSay( "calls: the clans answer!" );
		foreach oa_pick in oa_picks
			var oa_npc := BroodHelper( "clanchampion", me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z );
			if( oa_npc )
				oa_npc.color := oa_hues[oa_pick];
				oa_npc.truecolor := oa_hues[oa_pick];
				SetObjProperty( oa_npc, "Clan", oa_clans[oa_pick] );
				var oa_clan := OrcClan( oa_clans[oa_pick] );
				SetName( oa_npc, "Champion of the " + oa_clan.name );
			endif
		endforeach
	endif
	if( !CInt( GetObjProperty( me, "ChampionStage" ) ) )
		return 0;
	endif
	if( BroodKept( "clanchampion" ).size() )	// 2026-12-22 (review)
		SetObjProperty( me, "#BroodTake", 50 );
	elseif( GetObjProperty( me, "#BroodTake" ) )
		EraseObjProperty( me, "#BroodTake" );
		BroodSay( "stands alone" );
	endif
	return 1;

endfunction

// One trick of another clan until the next one: cold hands, red hot, or the glass mirror.
function OrcCrown()

	EraseObjProperty( me, "#ColdHands" );
	EraseObjProperty( me, "#RedHotUntil" );
	EraseObjProperty( me, "mr" );
	case( RandomInt( 3 ) )
		0:	me.color := 1154;
			SetObjProperty( me, "#ColdHands", ReadGameClock() + 45 );	// brooddamage.inc
			BroodSay( "wears the cold of the Whitepelt" );
		1:	me.color := 1161;
			SetObjProperty( me, "#RedHotUntil", ReadGameClock() + 45 );
			BroodSay( "wears the heat of the Pitforge" );
		2:	me.color := 1801;
			SetObjProperty( me, "mr", ORC_MIRROR );
			BroodSay( "wears the mirror of the Sandjaw" );
	endcase
	PlayObjectCenteredEffect( me, 0x376A, 10, 20 );
	return 1;

endfunction

// His wounds no longer close by themselves. Set again now and then: an AI start puts the template's regeneration back.
function OrcNoRegen()

	if( !CInt( GetObjProperty( me, "LastStand" ) ) )
		return 0;
	endif
	if( OrcEvery( "noregen", 15 ) )
		SetVitalRegenRateMod( me, VITALID_LIFE, "template", 0 - CORE_SETTINGS_DEFAULT_REGEN_RATE );
	endif
	return 1;

endfunction

// Yarra and her wolf. At 40% she is thrown; she cannot die while the wolf lives, and has 15 seconds alone after it falls.
function OrcWolfChief()

	if( BroodStage( "WolfStage", array{ 40 } ) )
		me.graphic := 949;
		BroodSay( "is thrown, and the wolf stands beside her" );
		BroodHelper( "yarraswolf", me.x + 1, me.y, me.z );
		return 1;
	endif
	if( !CInt( GetObjProperty( me, "WolfStage" ) ) )
		return 0;
	endif
	var oa_kept := BroodKept( "yarraswolf" );	// 2026-12-22 (review)
	if( oa_kept.size() )
		SetObjProperty( me, "#HpFloor", ReadGameClock() + 4 );	// orcdamage.inc
		SetObjProperty( me, "#HpFloorBy", CInt( oa_kept[1].serial ) );	// 2026-12-23: and for as long as this one lives
		EraseObjProperty( me, "#WolfFell" );
		return 1;
	endif
	EraseObjProperty( me, "#HpFloor" );
	EraseObjProperty( me, "#HpFloorBy" );
	var oa_fell := CInt( GetObjProperty( me, "#WolfFell" ) );
	if( !oa_fell )
		SetObjProperty( me, "#WolfFell", ReadGameClock() );
		BroodSay( "kneels by her wolf. Now!" );
	elseif( ReadGameClock() >= oa_fell + 15 )
		EraseObjProperty( me, "#WolfFell" );
		var oa_wolf := BroodHelper( "yarraswolf", me.x + 1, me.y, me.z );
		if( oa_wolf )
			SetHp( oa_wolf, CInt( GetMaxHp( oa_wolf ) / 2 ) );
			PrintTextAbove( oa_wolf, "*the wolf gets up again*" );
		endif
	endif
	return 1;

endfunction

function OrcBrats()

	if( BroodStage( "BratStage", array{ 80, 60, 40, 20 } ) )
		BroodSay( "calls: help your mother!" );
		var oa_n;
		for( oa_n := 1; oa_n <= 4; oa_n := oa_n + 1 )
			BroodHelper( "goblinbrat", me.x + RandomInt( 5 ) - 2, me.y + RandomInt( 5 ) - 2, me.z );
		endfor
	endif
	if( !OrcEvery( "brats", 2 ) )
		return 0;
	endif
	var oa_count := BroodHelpers( "goblinbrat" ).size();
	if( oa_count > 5 )
		oa_count := 5;
	endif
	SetObjProperty( me, "#BroodHit", 100 + 10 * oa_count );
	SetObjProperty( me, "#BroodHitUntil", ReadGameClock() + 4 );
	return 1;

endfunction

function OrcPockets()

	var oa_who := OrcFurthest( 1, 10 );
	if( !oa_who )
		return 0;
	endif
	case( RandomInt( 3 ) )
		0:	BroodSay( "finds a fire pot in her apron" );
			return OrcThrowPot( oa_who, 110, 140 );
		1:	BroodSay( "finds a flask of spores in her apron" );
			return OrcThrowSpores( oa_who );
		2:	BroodSay( "throws a handful of knives" );
			foreach oa_mob in OrcReached( me.x, me.y, me.z, 5, me.realm )
				PlayMovingEffect( me, oa_mob, 0x7102, 10, 0, 0 );
				OrcHurt( oa_mob, me, 90, 120 );
			endforeach
	endcase
	return 1;

endfunction

function OrcThrowSpores( oa_who )

	PlayMovingEffectXYZ( me.x, me.y, me.z + 15, oa_who.x, oa_who.y, oa_who.z, 0x0F0E, 8, 0, 0, me.realm );
	Start_Script( ":orcs:cloud", array{ me, oa_who.x, oa_who.y, oa_who.z, me.realm, 20, 30 } );
	return 1;

endfunction

function OrcUpset()

	BroodFaster( 25, "is really upset now" );
	var oa_kinds := array{ "gutterknifecutthroat", "sootfingerrunner", "goblin", "rotcappicker" };
	foreach oa_kind in oa_kinds
		BroodHelper( oa_kind, me.x + RandomInt( 5 ) - 2, me.y + RandomInt( 5 ) - 2, me.z );
	endforeach
	return 1;

endfunction

// Three copies with her name and look; one hit breaks one (brooddamage.inc, CProp OneHit).
function OrcCopies()

	BroodSay( "is one of many" );
	var oa_x := me.x, oa_y := me.y, oa_n;
	OrcBeside( me );
	for( oa_n := 1; oa_n <= 3; oa_n := oa_n + 1 )
		var oa_copy := BroodHelper( "voicecopy", oa_x + RandomInt( 5 ) - 2, oa_y + RandomInt( 5 ) - 2, me.z );
		if( oa_copy )
			SetName( oa_copy, me.name );
			if( GetObjProperty( me, "CopyLook" ) )	// 2026-12-21: the Prismatic Horde Daemon: its own body in another colour
				var oa_hues := array{ 33, 1266, 3060, 2006, 3001 };
				oa_copy.graphic := me.graphic;
				oa_copy.color := oa_hues[RandomInt( oa_hues.size() ) + 1];
				SetObjProperty( oa_copy, "Type", GetObjProperty( me, "Type" ) );
			endif
			SetHp( oa_copy, Max( 1, CInt( GetMaxHp( oa_copy ) * BroodPercent() / 100 ) ) );
		endif
	endfor
	SetObjProperty( me, "#BroodTake", 25 );
	SetObjProperty( me, "#CopiesUntil", ReadGameClock() + 20 );
	return 1;

endfunction

function OrcCopiesCheck()

	var oa_until := CInt( GetObjProperty( me, "#CopiesUntil" ) );
	if( !oa_until )
		return 0;
	endif
	var oa_left := BroodKept( "voicecopy" );	// 2026-12-22 (review)
	if( ReadGameClock() >= oa_until )
		foreach oa_copy in oa_left
			SetObjProperty( oa_copy, "guardkill", 1 );
			oa_copy.kill();
		endforeach
		BroodSay( "is alone again" );
	elseif( oa_left.size() )
		return 1;
	else
		BroodSay( OrcWords( "Copied", "chokes on its own voice" ) );
		SetObjProperty( me, "#lastbreath", ReadGameClock() + 5 );	// no spells
		SetObjProperty( me, "#NoCasting", ReadGameClock() + 5 );	// nor healing itself
	endif
	EraseObjProperty( me, "#CopiesUntil" );
	EraseObjProperty( me, "#BroodTake" );
	return 1;

endfunction

function OrcSecondWarden( oa_opp )

	var oa_x := me.x + 1, oa_y := me.y;
	if( oa_opp )
		oa_x := oa_opp.x + OrcSign( oa_opp.x - me.x );
		oa_y := oa_opp.y + OrcSign( oa_opp.y - me.y );
	endif
	var oa_npc := BroodHelper( me.npctemplate, oa_x, oa_y, me.z );
	if( oa_npc )
		PrintTextAbove( oa_npc, "*no way out!*" );
	endif
	return 1;

endfunction

// Two seconds to run; then mana, and for 4 seconds nobody else can heal them (include/nohealing.inc).
function OrcWail()

	BroodSay( "draws breath to howl" );
	Sleep( 2 );
	if( me.dead )
		return 1;
	endif
	PlaySoundEffect( me, 0x0482 );
	BroodSay( "WAILS" );
	foreach oa_mob in BroodPlayers( 8 )
		SetMana( oa_mob, Max( 0, GetMana( oa_mob ) - 30 ) );
		SetObjProperty( oa_mob, "#NoHealUntil", ReadGameClock() + 4 );
		SendSysMessage( oa_mob, "The wail goes through you: for 4 seconds nobody else can heal you." );
	endforeach
	return 1;

endfunction

// A player who stands within 2 tiles for 10 seconds and does not hurt him, nor their pets: he calms for 5 seconds, once a minute.
function OrcMercy( oa_opp )

	if( !OrcEvery( "mercywatch", 1 ) )
		return 0;
	endif
	if( ReadGameClock() < CInt( GetObjProperty( me, "#MercyNext" ) ) )
		return 0;
	endif
	var oa_watch := dictionary;
	if( orc_flags.exists( "mercy" ) )
		oa_watch := orc_flags["mercy"];
	endif
	var oa_tally := GetObjProperty( me, "#BroodTally" );
	var oa_now := dictionary;
	foreach oa_mob in BroodPlayers( 2 )
		var oa_done := 0;
		if( TypeOf( oa_tally ) == "Dictionary" )
			oa_done := CInt( oa_tally[oa_mob.serial] );
		endif
		var oa_since := ReadGameClock();
		if( oa_watch.exists( oa_mob.serial ) )
			var oa_old := oa_watch[oa_mob.serial];
			if( CInt( oa_old[2] ) == oa_done )
				oa_since := oa_old[1];
			endif
		endif
		if( ReadGameClock() - oa_since >= 10 )
			SetObjProperty( me, "#MercyNext", ReadGameClock() + 60 );
			orc_flags["mercy"] := dictionary;
			BroodSay( "looks at " + oa_mob.name + " and weeps" );
			return OrcStandStill( oa_opp, 5 );
		endif
		oa_now[oa_mob.serial] := array{ oa_since, oa_done };
	endforeach
	orc_flags["mercy"] := oa_now;
	return 0;

endfunction

// Asterion: the charge every 20 seconds and the rings every 30. Below a quarter health three charges in a row, and walls no longer
// stop or stun him.
function OrcAsterion( oa_opp )

	if( BroodReady( "asterionrings", 30 ) )
		BroodSay( "rears up" );
		Sleepms( 1500 );
		if( !me.dead )
			BroodSay( "breaks the ground" );
			Start_Script( ":orcs:shockrings", array{ me } );
		endif
		return 1;
	endif
	if( OrcStuck() or BroodWaits( "asterioncharge" ) )	// 2026-12-21 (review)
		return 0;
	endif
	var oa_who := OrcFurthest( 1, 10 );	// somebody alone beside him is the furthest too
	if( !oa_who )
		return 0;
	endif
	if( !BroodReady( "asterioncharge", 20 ) )
		return 0;
	endif
	var oa_way := struct{ "ms" := 1500, "lo" := 140, "hi" := 180, "reach" := 10, "hold" := 0, "drain" := 0 };
	var oa_red := ( BroodPercent() <= 25 );
	var oa_runs := 1, oa_n, oa_had := array{};
	if( oa_red )
		oa_runs := 3;
	endif
	for( oa_n := 1; oa_n <= oa_runs; oa_n := oa_n + 1 )
		if( oa_n > 1 )
			oa_who := OrcNextCharge( oa_had );
		endif
		if( !oa_who or me.dead )
			break;
		endif
		oa_had.append( oa_who.serial );
		BroodSay( "lowers his horns" );
		if( OrcCharge( oa_who, oa_way ) == 2 and !oa_red )
			BroodSay( "is stunned!" );
			OrcTakes( me, 200, 4 );
			OrcStandStill( oa_opp, 4 );
		endif
	endfor
	return 1;

endfunction

// Somebody he has not charged yet; when there is nobody else, whoever is there.
function OrcNextCharge( oa_had )

	var oa_any := 0;
	foreach oa_mob in BroodPlayers( 10 )
		if( CheckLineOfSight( me, oa_mob ) )
			oa_any := oa_mob;
			if( !( oa_mob.serial in oa_had ) )
				return oa_mob;
			endif
		endif
	endforeach
	return oa_any;

endfunction
