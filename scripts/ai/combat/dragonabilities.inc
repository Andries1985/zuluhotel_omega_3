// dragonabilities.inc -- the dragon super bosses' own fights (2026-12-22, Dragonkin designer). Words of CProp Tricks like the orc, troll, giant,
// plant, undead, predator, daemon, gargoyle, elemental and human ones, numbers behind colons; ai/combat/orcabilities.inc calls them. All
// other dragonkin use words that were there before. What can be struck is item 0x400102 (:orcs:include/strikes).
//
//   clutch sec secs               every sec seconds six eggs within 8 tiles, three blows each. She chases whoever breaks one for 8 seconds; after
//                                 secs seconds the whole ones hatch into drgclutchling, a single last one does not (:orcs:clutch) (Talornia)
//   firerun sec lo hi             every sec seconds he takes off and comes down a lane 3 tiles wide, three times (the Sire of Thirty)
//   frozensolid sec secs lo hi    every sec seconds a player is held in a block of ice (drgiceblock); not broken within secs seconds: lo-hi. A lone
//                                 player breaks it with five hits (:orcs:frozensolid) (the First Cold)
//   echo sec lo hi                a ghost (drgechoghost) stands opposite her; every sec seconds both breathe: lo-hi (:orcs:echo) (the Singing Widow)
//   wingbeats sec secs lo hi      every sec seconds, for secs seconds, a ring of black fire 10 tiles out, lo-hi a second; three beats throw everyone
//                                 4 tiles back (:orcs:wingbeats) (the Midnight Wyrm)
//   baddreams sec secs            every sec seconds a nightmare (drgnightmare) for each of four players at most, for secs seconds; the dreamer cannot
//                                 hurt it unless alone (include/orcdamage.inc, #DreamOf) (:orcs:baddreams) (Nightmother)
//   loosebones secs pct           at 75, 50 and 25% health a limb (drgloosebone) crawls back to him within secs seconds; there, he heals pct%
//                                 (:orcs:loosebones) (the Dracolich Lord)
//   samegrave sec lo hi           every sec seconds everyone within 12 tiles gets the same share of health; 2 seconds later lo-hi on all
//                                 (:orcs:samegrave) (Sepulchra)
//   crimsonmeteor sec secs lo hi  every sec seconds a shadow follows a player for secs seconds and stops; a second later lo-hi within 3 tiles
//                                 (:orcs:crimsonmeteor) (the Stygian Dragon)
//   orbroll sec secs lo hi        every sec seconds an orb for secs seconds: struck, it rolls 4 tiles; into him: stunned 5 seconds; left: lo-hi
//                                 within 12 tiles (:orcs:orbroll) (the Orb Tyrant)
//   burnnests secs lo hi          at 75, 50 and 25% health three nests, each heals her 1% every 2 seconds. A player is set alight for secs seconds,
//                                 lo-hi a second: whoever burns can burn a nest (:orcs:burnnests) (the Umbra Matriarch)
//   tworifts sec lo hi            every sec seconds he breathes into one rift, and out of the other 2 seconds later (:orcs:tworifts) (the Rift Sire)
//   thegong sec secs lo hi        every sec seconds a gong: whoever is still in war mode secs seconds later is struck, lo-hi (:orcs:thegong) (Serado)
//   twoends sec                   his tail (drgcoiltail) fights too and shares his health; one end takes a tenth, they change every sec seconds
//                                 (include/orcdamage.inc, #HardEnd) (the Endless Coil)
//   threeanswers sec secs lo hi   every sec seconds a riddle and three heads of mud: the right one struck within secs seconds stuns him for 5
//                                 seconds, a wrong one bursts within 3 tiles (:orcs:threeanswers) (Draxinar)
//   riderandmount secs            at half health the mount (drgdragoonmount) parts from him; one falls, the other must within secs seconds
//                                 (the Dragoon General)
//   spinningshell sec secs lo hi  every sec seconds he spins at three players in turn, then lies on his back for secs seconds: double damage
//                                 (the Island That Swims)
//   whirlpool sec secs lo hi      every sec seconds, for secs seconds, everyone within 8 tiles is carried round her; four rocks do lo-hi
//                                 (:orcs:whirlpool) (the Maelstrom Queen)
//   thehunt sec secs pct          every sec seconds he chases one player for secs seconds; pct% of his health from the others ends it, 3% from a lone
//                                 player (:orcs:thehunt) (Iss'leek)
//   thehush sec secs lo hi        every sec seconds, for secs seconds, a spell within 12 tiles brings her to whoever cast it: lo-hi (:orcs:thehush,
//                                 include/spelldata.inc, #Hush) (Ishtass)
//   mirrorhide sec secs           every sec seconds, for secs seconds, half of what is done to him from the front comes back; the front turns an
//                                 eighth a second (include/orcdamage.inc, #MirrorHide) (:orcs:mirrorhide) (the Platinum Emperor)
//   tookind r lo hi               she heals every player within r tiles 2% every 2 seconds; at full health for more than 3 seconds they burst, lo-hi
//                                 within 2 tiles (:orcs:tookind) (the First Dawn)
//   fiveholes sec lo hi           every sec seconds he digs in and bites out of one of five holes, three times. Struck while his head is out: stunned
//                                 for 4 seconds (the Mountain That Breathes)
//   thepull sec lo hi             every sec seconds metal armour is pulled 3 tiles to him and the rest thrown 3 away, 10 seconds later the other way
//                                 round; whoever ends beside him is bitten, lo-hi (:orcs:thepull) (the Lodestone Wyrm)

// Stages and changes: called every turn. Returns 1 when it held the AI for a moment.
function DragonAlways( dr_word, dr_opp )

	case( dr_word )
		"echo":		return HumanKeepsUp( "echo", "#EchoOn", "#EchoBeat", array{ me, OrcArg( "echo", 1, 15 ), OrcArg( "echo", 2, 110 ), OrcArg( "echo", 3, 150 ) }, "begins to sing, and somebody joins in" );
		"tookind":	return HumanKeepsUp( "tookind", "#KindOn", "#KindBeat", array{ me, OrcArg( "tookind", 1, 10 ), OrcArg( "tookind", 2, 60 ), OrcArg( "tookind", 3, 85 ) }, "wishes you well. Too well!" );
		"loosebones":	if( BroodStage( "BoneStage", array{ 75, 50, 25 } ) )
					BroodSay( "loses a piece of himself. Do not let it get back!" );
					PlaySoundEffect( me, 0x0133 );
					Start_Script( ":orcs:loosebones", array{ me, OrcArg( "loosebones", 1, 15 ), OrcArg( "loosebones", 2, 8 ) } );
				endif
		"burnnests":	if( BroodStage( "NestStage", array{ 75, 50, 25 } ) )
					return DragonNests();
				endif
		"twoends":	return DragonTwoEnds( dr_opp );
		"riderandmount": return DragonRider( dr_opp );
		"thehunt":	if( !GetObjProperty( me, "#Hunt" ) and GetObjProperty( me, "MoveSpeed" ) )	// a shard stop in the middle of a hunt
					EraseObjProperty( me, "MoveSpeed" );
				endif
	endcase
	return 0;

endfunction

// The timed ones, one a turn at most. Their wait is up when this is called.
function DragonTimed( dr_word, dr_opp )

	if( OrcStuck() )
		return 0;
	endif
	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	case( dr_word )
		"firerun":	return DragonFireRun( dr_opp );
		"spinningshell": return DragonSpin( dr_opp );
		"fiveholes":	return DragonFiveHoles( dr_opp );
		"frozensolid":	return DragonFrozenSolid();
		"tworifts":	return DragonTwoRifts();
		"clutch":	BroodSay( "guards her eggs. Break them, and run!" );
				Start_Script( ":orcs:clutch", array{ me, DragonSpots( 6, 2, 8 ), OrcArg( "clutch", 2, 20 ) } );
		"wingbeats":	BroodSay( "closes a ring of black fire. Get in close to him!" );
				Start_Script( ":orcs:wingbeats", array{ me, OrcArg( "wingbeats", 2, 10 ), OrcArg( "wingbeats", 3, 60 ), OrcArg( "wingbeats", 4, 85 ) } );
		"baddreams":	BroodSay( "sends each of you a bad dream. Kill each other's!" );
				Start_Script( ":orcs:baddreams", array{ me, BroodPlayers( 12 ), OrcArg( "baddreams", 2, 15 ) } );
		"samegrave":	BroodSay( "makes you all alike" );
				Start_Script( ":orcs:samegrave", array{ me, OrcArg( "samegrave", 2, 110 ), OrcArg( "samegrave", 3, 150 ) } );
		"crimsonmeteor": BroodSay( "calls a meteor. Take its shadow away from the others!" );
				Start_Script( ":orcs:crimsonmeteor", array{ me, BroodRandomPlayer( 12 ), OrcArg( "crimsonmeteor", 2, 5 ), OrcArg( "crimsonmeteor", 3, 110 ), OrcArg( "crimsonmeteor", 4, 150 ) } );
		"orbroll":	BroodSay( "lets an orb fall. Knock it into him!" );
				Start_Script( ":orcs:orbroll", array{ me, DragonSpots( 1, 3, 5 ), OrcArg( "orbroll", 2, 20 ), OrcArg( "orbroll", 3, 110 ), OrcArg( "orbroll", 4, 150 ) } );
		"thegong":	BroodSay( "sounds the gong. Leave war mode!" );
				PlaySoundEffect( me, 0x0103 );
				Start_Script( ":orcs:thegong", array{ me, OrcArg( "thegong", 2, 3 ), OrcArg( "thegong", 3, 110 ), OrcArg( "thegong", 4, 150 ) } );
		"threeanswers":	Start_Script( ":orcs:threeanswers", array{ me, DragonSpots( 3, 2, 5 ), OrcArg( "threeanswers", 2, 12 ), OrcArg( "threeanswers", 3, 110 ), OrcArg( "threeanswers", 4, 150 ) } );
		"whirlpool":	BroodSay( "stirs the water. Swim against it!" );
				Start_Script( ":orcs:whirlpool", array{ me, OrcArg( "whirlpool", 2, 10 ), OrcArg( "whirlpool", 3, 60 ), OrcArg( "whirlpool", 4, 85 ) } );
		"thehunt":	Start_Script( ":orcs:thehunt", array{ me, BroodRandomPlayer( 12 ), OrcArg( "thehunt", 2, 15 ), OrcArg( "thehunt", 3, 5 ) } );
		"thehush":	BroodSay( "listens. Not one spell now!" );
				Start_Script( ":orcs:thehush", array{ me, OrcArg( "thehush", 2, 8 ), OrcArg( "thehush", 3, 110 ), OrcArg( "thehush", 4, 150 ) } );
		"mirrorhide":	BroodSay( "turns to mirrors. Not from the front!" );
				Start_Script( ":orcs:mirrorhide", array{ me, OrcArg( "mirrorhide", 2, 8 ) } );
		"thepull":	Start_Script( ":orcs:thepull", array{ me, OrcArg( "thepull", 2, 110 ), OrcArg( "thepull", 3, 150 ) } );
	endcase
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ helpers
// Up to dr_many spots round him, at least 2 tiles apart.
function DragonSpots( dr_many, dr_low, dr_high )

	var dr_found := array{}, dr_n;
	for( dr_n := 1; dr_n <= dr_many * 4 and dr_found.size() < dr_many; dr_n := dr_n + 1 )
		var dr_spot := DaemonSpot( me.x, me.y, me.z, dr_low, dr_high );
		if( dr_spot )
			var dr_apart := 1;
			foreach dr_old in dr_found
				if( CoordinateDistance( dr_old[1], dr_old[2], dr_spot[1], dr_spot[2] ) < 2 )
					dr_apart := 0;
				endif
			endforeach
			if( dr_apart )
				dr_found.append( dr_spot );
			endif
		endif
	endfor
	return dr_found;

endfunction

// Out of sight and out of reach (1), or back again (0). A shard stop in between: ai/setup/modsetup.inc lets go of CProp AbilityHeld.
function DragonAway( dr_away )

	if( dr_away )
		SetObjProperty( me, "AbilityHeld", 1 );
		SetObjProperty( me, "#SleepUntil", ReadGameClock() + 20 );	// include/orcdamage.inc: nothing reaches him
		me.hidden := 1;
	else
		EraseObjProperty( me, "#SleepUntil" );
		EraseObjProperty( me, "AbilityHeld" );
		me.hidden := 0;
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Sire of Thirty
function DragonFireRun( dr_opp )

	BroodSay( "takes off. Out of the lane!" );
	PlaySoundEffect( me, 0x02D2 );
	SetOpponent( 0 );
	DragonAway( 1 );
	var dr_n, dr_side := RandomInt( 4 ), dr_ways := array{ array{ 1, 0 }, array{ 0, 1 }, array{ -1, 0 }, array{ 0, -1 } };
	for( dr_n := 0; dr_n <= 2; dr_n := dr_n + 1 )
		var dr_who := BroodRandomPlayer( 14 );
		if( !dr_who or me.dead )
			break;
		endif
		var dr_way := dr_ways[( dr_side + dr_n ) % 4 + 1], dr_x := CInt( dr_who.x ), dr_y := CInt( dr_who.y ), dr_i, dr_j, dr_lane := array{};
		for( dr_i := -8; dr_i <= 8; dr_i := dr_i + 1 )
			for( dr_j := -1; dr_j <= 1; dr_j := dr_j + 1 )
				dr_lane.append( array{ dr_x + dr_way[1] * dr_i + dr_way[2] * dr_j, dr_y + dr_way[2] * dr_i + dr_way[1] * dr_j } );
			endfor
		endfor
		HumanShowTiles( dr_lane, 0x376A );
		Sleep( 1 );
		HumanShowTiles( dr_lane, 0x376A );
		PlaySoundEffect( dr_who, 0x016B );
		Sleep( 1 );
		HumanShowTiles( dr_lane, 0x3709 );
		PlaySoundEffectXYZ( dr_x, dr_y, me.z, 0x0208, me.realm );
		foreach dr_mob in OrcReached( dr_x, dr_y, me.z, 9, me.realm, 0, 0 )
			var dr_along := ( dr_mob.x - dr_x ) * dr_way[1] + ( dr_mob.y - dr_y ) * dr_way[2];
			var dr_across := ( dr_mob.x - dr_x ) * dr_way[2] + ( dr_mob.y - dr_y ) * dr_way[1];
			if( Abs( dr_along ) <= 8 and Abs( dr_across ) <= 1 )
				OrcHurt( dr_mob, me, OrcArg( "firerun", 2, 110 ), OrcArg( "firerun", 3, 150 ), "Fire" );
			endif
		endforeach
		Sleepms( 700 );
	endfor
	var dr_last := dr_opp;
	if( dr_last and !me.dead )
		if( !dr_last.dead and Distance( me, dr_last ) <= 18 )
			OrcBeside( dr_last );
		endif
	endif
	DragonAway( 0 );
	BroodSay( "lands" );
	PlaySoundEffect( me, 0x0133 );
	return OrcStandStill( dr_opp, 0 );

endfunction

// ------------------------------------------------------------------------------------------------ the First Cold
function DragonFrozenSolid()

	var dr_who := BroodRandomPlayer( 10 );
	if( !dr_who )
		return 0;
	endif
	BroodSay( "freezes " + dr_who.name + " solid. Break the ice!" );
	PlaySoundEffect( dr_who, 0x0204 );
	Start_Script( ":orcs:frozensolid", array{ me, dr_who, OrcArg( "frozensolid", 2, 6 ), OrcArg( "frozensolid", 3, 110 ), OrcArg( "frozensolid", 4, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Umbra Matriarch
function DragonNests()

	var dr_spots := DragonSpots( 3, 3, 6 );
	if( !dr_spots.size() )
		return 0;
	endif
	BroodSay( "hatches three nests. Only fire hurts them!" );
	PlaySoundEffect( me, 0x0022 );
	Start_Script( ":orcs:burnnests", array{ me, dr_spots, OrcArg( "burnnests", 1, 8 ), OrcArg( "burnnests", 2, 25 ), OrcArg( "burnnests", 3, 35 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Rift Sire
function DragonTwoRifts()

	var dr_who := BroodRandomPlayer( 8 );
	if( !dr_who )
		return 0;
	endif
	var dr_near := DaemonSpot( me.x, me.y, me.z, 1, 2 ), dr_far := DaemonSpot( dr_who.x, dr_who.y, dr_who.z, 2, 5 );
	if( !dr_near or !dr_far )
		return 0;
	endif
	BroodSay( "breathes into a rift. Watch the other one!" );
	Start_Script( ":orcs:tworifts", array{ me, dr_near, dr_far, array{ CInt( dr_who.x ), CInt( dr_who.y ) }, OrcArg( "tworifts", 2, 110 ), OrcArg( "tworifts", 3, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Endless Coil and the Dragoon General
// The one that fights beside him, or 0 when it is dead. 2026-12-22 (review): by its serial, however far away it is; it used to count as dead
// more than 20 tiles away, and he got a second one. One that was led away comes back to him.
function DragonPartner( dr_template, dr_opp )

	var dr_mob := SystemFindObjectBySerial( CInt( GetObjProperty( me, "#Partner" ) ) );
	if( dr_mob )
		if( dr_mob.dead or dr_mob.npctemplate != dr_template )
			dr_mob := 0;
		endif
	endif
	if( !dr_mob )
		var dr_near := BroodHelpers( dr_template );	// after a shard stop the serial is not known
		if( !dr_near.size() )
			return 0;
		endif
		dr_mob := dr_near[1];
		SetObjProperty( me, "#Partner", CInt( dr_mob.serial ) );
	endif
	BroodFetch( dr_mob, dr_opp );
	return dr_mob;

endfunction

function DragonNewMount()

	var dr_new := BroodHelper( "drgdragoonmount", me.x + 1, me.y, me.z );
	if( dr_new )
		SetObjProperty( me, "#Partner", CInt( dr_new.serial ) );
	endif
	return dr_new;

endfunction

// One end hard, one soft: CProp #HardEnd on whichever it is. The tail has CProp EndOf with his serial: what it takes goes to him.
function DragonTwoEnds( dr_opp )

	var dr_tail := DragonPartner( "drgcoiltail", dr_opp );
	if( !dr_tail )
		if( !OrcEvery( "coiltail", 5 ) )
			return 0;
		endif
		var dr_new := BroodHelper( "drgcoiltail", me.x, me.y, me.z );
		if( !dr_new )
			return 0;
		endif
		SetObjProperty( me, "#Partner", CInt( dr_new.serial ) );
		SetObjProperty( dr_new, "EndOf", CInt( me.serial ) );
		SetObjProperty( dr_new, "#HardEnd", 1 );
		EraseObjProperty( me, "#HardEnd" );
		brood_next["twoends"] := ReadGameClock() + OrcArg( "twoends", 1, 10 );
		BroodSay( "has two ends. Strike the soft one, the one that glows!" );
		return DragonTailBehind( dr_new, dr_opp );
	endif
	SetHp( dr_tail, Max( 1, CInt( GetMaxHp( dr_tail ) * BroodPercent() / 100 ) ) );	// one health bar
	if( BroodReady( "twoends", OrcArg( "twoends", 1, 10 ) ) )
		if( GetObjProperty( me, "#HardEnd" ) )
			EraseObjProperty( me, "#HardEnd" );
			SetObjProperty( dr_tail, "#HardEnd", 1 );
		else
			EraseObjProperty( dr_tail, "#HardEnd" );
			SetObjProperty( me, "#HardEnd", 1 );
		endif
		PrintTextAbove( me, "*the ends change*" );
		PlaySoundEffect( me, 0x0157 );
		DragonTailBehind( dr_tail, dr_opp );
	endif
	if( OrcEvery( "softglow", 2 ) )
		if( GetObjProperty( me, "#HardEnd" ) )
			PlayObjectCenteredEffect( dr_tail, 0x376A, 10, 40 );
		else
			PlayObjectCenteredEffect( me, 0x376A, 10, 40 );
		endif
	endif
	return 0;

endfunction

// The tail goes to the other side of whoever the head fights.
function DragonTailBehind( dr_tail, dr_opp )

	if( !dr_opp )
		return 0;
	endif
	var dr_x := dr_opp.x + OrcSign( dr_opp.x - me.x ), dr_y := dr_opp.y + OrcSign( dr_opp.y - me.y );
	MoveObjectToLocation( dr_tail, dr_x, dr_y, dr_opp.z, me.realm );
	SetObjProperty( dr_tail, "#NewTarget", array{ dr_opp.serial, ReadGameClock() + 4 } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Dragoon General
// Neither stays down unless the other falls too: like Yarra and her wolf (#HpFloor and #HpFloorBy, include/orcdamage.inc).
function DragonRider( dr_opp )

	var dr_secs := OrcArg( "riderandmount", 1, 15 );
	if( BroodStage( "MountStage", array{ 50 } ) )
		foreach dr_item in ListEquippedItems( me )
			if( dr_item.layer == 25 )
				DestroyItem( dr_item );
				break;
			endif
		endforeach
		BroodSay( "jumps down, and his dragon fights beside him" );
		DragonNewMount();
		return 1;
	endif
	if( !CInt( GetObjProperty( me, "MountStage" ) ) )
		return 0;
	endif
	var dr_mount := DragonPartner( "drgdragoonmount", dr_opp );
	if( !dr_mount )
		EraseObjProperty( me, "#HpFloor" );
		EraseObjProperty( me, "#HpFloorBy" );
		var dr_fell := CInt( GetObjProperty( me, "#MountFell" ) );
		if( !dr_fell )
			SetObjProperty( me, "#MountFell", ReadGameClock() );
			BroodSay( "stands over his dragon. Now, before it gets up!" );
		elseif( ReadGameClock() >= dr_fell + dr_secs )
			EraseObjProperty( me, "#MountFell" );
			DragonGetsUp( DragonNewMount() );
		endif
		return 0;
	endif
	EraseObjProperty( me, "#MountFell" );
	SetObjProperty( me, "#HpFloor", ReadGameClock() + 4 );
	SetObjProperty( me, "#HpFloorBy", CInt( dr_mount.serial ) );	// 2026-12-23: for as long as this dragon lives; the 4 seconds ran out when they left him
	if( GetHp( me ) > CInt( GetMaxHp( me ) / 100 ) )
		return 0;
	endif

	// he is down while his dragon stands
	BroodSay( "falls. Kill the dragon, or he gets up!" );
	OrcBoost( dr_mount, 125, dr_secs );
	SetOpponent( 0 );
	SetObjProperty( me, "AbilityHeld", 1 );
	me.frozen := 1;
	var dr_n;
	for( dr_n := 1; dr_n <= dr_secs * 2; dr_n := dr_n + 1 )
		SetObjProperty( me, "#SleepUntil", ReadGameClock() + 2 );
		if( dr_n % 4 == 1 )
			PerformAction( me, 0x15 );
		endif
		Sleepms( 500 );
		if( !DragonPartner( "drgdragoonmount", dr_opp ) )
			break;
		endif
	endfor
	me.frozen := 0;
	EraseObjProperty( me, "AbilityHeld" );
	EraseObjProperty( me, "#SleepUntil" );
	if( DragonPartner( "drgdragoonmount", dr_opp ) )
		DragonGetsUp( me );
	else
		EraseObjProperty( me, "#HpFloor" );
		EraseObjProperty( me, "#HpFloorBy" );
		SetObjProperty( me, "#MountFell", ReadGameClock() );
		BroodSay( "sees his dragon fall. One blow more!" );
	endif
	return OrcStandStill( dr_opp, 0 );

endfunction

function DragonGetsUp( dr_who )

	if( !dr_who )
		return 0;
	endif
	SetHp( dr_who, CInt( GetMaxHp( dr_who ) / 4 ) );
	PrintTextAbove( dr_who, "*" + dr_who.name + " gets back up*" );
	PlayObjectCenteredEffect( dr_who, 0x376A, 10, 30 );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Island That Swims
function DragonSpin( dr_opp )

	BroodSay( "pulls in its head and spins. Out of the way!" );
	var dr_n, dr_last := 0;
	for( dr_n := 1; dr_n <= 3; dr_n := dr_n + 1 )
		var dr_near := array{};
		foreach dr_mob in BroodPlayers( 12 )
			if( CInt( dr_mob.serial ) != dr_last )
				dr_near.append( dr_mob );
			endif
		endforeach
		if( !dr_near.size() )
			dr_near := BroodPlayers( 12 );
		endif
		if( !dr_near.size() or me.dead )
			break;
		endif
		var dr_who := dr_near[RandomInt( dr_near.size() ) + 1];
		dr_last := CInt( dr_who.serial );
		HumanShowTiles( OrcLine( dr_who.x, dr_who.y, Max( 5, Distance( me, dr_who ) + 2 ) ), 0x3728 );
		PlaySoundEffect( me, 0x0133 );
		OrcCharge( dr_who, struct{ "ms" := 1500, "lo" := OrcArg( "spinningshell", 3, 110 ), "hi" := OrcArg( "spinningshell", 4, 150 ), "reach" := 12, "hold" := 0, "drain" := 0 } );
	endfor
	if( me.dead )
		return 1;
	endif
	BroodSay( "is dizzy, and rolls onto its back. Strike now!" );
	OrcTakes( me, 200, OrcArg( "spinningshell", 2, 6 ) );
	return OrcStandStill( dr_opp, OrcArg( "spinningshell", 2, 6 ) );

endfunction

// ------------------------------------------------------------------------------------------------ the Mountain That Breathes
function DragonFiveHoles( dr_opp )

	var dr_spots := DragonSpots( 5, 2, 8 );
	if( dr_spots.size() < 2 )
		return 0;
	endif
	BroodSay( "digs in. Watch the holes!" );
	PlaySoundEffect( me, 0x02F3 );
	SetOpponent( 0 );
	var dr_holes := array{}, dr_n, dr_struck := 0;
	foreach dr_spot in dr_spots
		var dr_hole := CreateItemAtLocation( dr_spot[1], dr_spot[2], dr_spot[3], 0x4000FB, 1, me.realm );
		if( dr_hole )
			dr_hole.graphic := 0x1B71;
			SetName( dr_hole, "a hole" );
			dr_holes.append( dr_hole );
		endif
	endforeach
	DragonAway( 1 );
	for( dr_n := 1; dr_n <= 3 and !dr_struck; dr_n := dr_n + 1 )
		Sleepms( 1000 );
		// the hole with a player nearest to it half of the time, else any
		var dr_pick := dr_spots[RandomInt( dr_spots.size() ) + 1], dr_who := BroodRandomPlayer( 12 );
		if( dr_who and RandomInt( 2 ) )
			foreach dr_spot in dr_spots
				if( CoordinateDistance( dr_who.x, dr_who.y, dr_spot[1], dr_spot[2] ) < CoordinateDistance( dr_who.x, dr_who.y, dr_pick[1], dr_pick[2] ) )
					dr_pick := dr_spot;
				endif
			endforeach
		endif
		PlayStationaryEffect( dr_pick[1], dr_pick[2], dr_pick[3], 0x3728, 10, 30, 0, me.realm );
		PlaySoundEffectXYZ( dr_pick[1], dr_pick[2], dr_pick[3], 0x02F3, me.realm );
		Sleepms( 1000 );
		MoveObjectToLocation( me, dr_pick[1], dr_pick[2], dr_pick[3], me.realm, MOVEOBJECT_FORCELOCATION );
		DragonAway( 0 );
		PlaySoundEffect( me, 0x016B );
		foreach dr_mob in OrcReached( me.x, me.y, me.z, 1, me.realm )
			OrcHurt( dr_mob, me, OrcArg( "fiveholes", 2, 110 ), OrcArg( "fiveholes", 3, 150 ) );
		endforeach
		var dr_hp := GetHp( me ), dr_i;
		for( dr_i := 1; dr_i <= 8 and !dr_struck; dr_i := dr_i + 1 )
			Sleepms( 250 );
			if( me.dead )
				break;
			endif
			if( GetHp( me ) < dr_hp )
				dr_struck := 1;
			endif
			dr_hp := GetHp( me );
		endfor
		if( me.dead )
			break;
		endif
		if( !dr_struck and dr_n < 3 )
			DragonAway( 1 );
		endif
	endfor
	foreach dr_hole in dr_holes
		if( dr_hole.serial )
			DestroyItem( dr_hole );
		endif
	endforeach
	if( me.dead )
		return 1;
	endif
	DragonAway( 0 );
	if( dr_struck )
		BroodSay( "is hit on the head, and sees stars" );
		return OrcStandStill( dr_opp, 4 );
	endif
	BroodSay( "climbs out" );
	return OrcStandStill( dr_opp, 0 );

endfunction
