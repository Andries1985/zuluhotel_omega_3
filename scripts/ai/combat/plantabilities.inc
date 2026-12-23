// plantabilities.inc -- the plant super bosses' own fights (2026-12-20, Plant designer). Words of CProp Tricks like the orc, troll and
// giant ones, numbers behind colons; ai/combat/orcabilities.inc calls them. The rest of the plants' abilities are orc, troll and giant words.
//
//   seedfall sec n secs   every sec seconds n seeds fall near the players (Item 0x4000F9, :orcs:thing "seed"). One swing crushes a
//                         seed; one left alone secs seconds grows into a Young Treant that fights for it and drops nothing
//   heartrot n            at 75, 50 and 25% health n blight roots (Item 0x4000FA, :orcs:thing "root") grow around it; while one stands it
//                         takes no damage (CProp #HeartRoots, read by include/orcdamage.inc)
//   sporebloom r lo hi    at 75, 50 and 25% health every player within r gets a spore that bursts 5 seconds later: lo-hi damage nothing
//                         resists and poison to everyone within 3 tiles of that player (:orcs:sporebloom). Spread out.

// ------------------------------------------------------------------------------------------------ timed
function PlantSeedfall()

	var pa_near := BroodPlayers( 10 );
	if( !pa_near.size() )
		return 0;
	endif
	// 2026-12-21 (review): no new seeds while six young treants are about; there was no end to them
	if( BroodHelpers( "treant1" ).size() >= 6 )
		return 0;
	endif
	var pa_made := 0;
	var pa_n;
	for( pa_n := 1; pa_n <= OrcArg( "seedfall", 2, 3 ); pa_n := pa_n + 1 )
		var pa_who := pa_near[RandomInt( pa_near.size() ) + 1];
		var pa_x := pa_who.x + RandomInt( 5 ) - 2;
		var pa_y := pa_who.y + RandomInt( 5 ) - 2;
		if( OrcThing( "seed", 0x4000F9, pa_x, pa_y, OrcArg( "seedfall", 3, 8 ), array{ array{ "ThingGrows", "treant1" } } ) )
			pa_made := pa_made + 1;
		endif
	endfor
	if( !pa_made )
		return 0;
	endif
	BroodSay( "shakes its crown, and seeds fall. Crush them before they grow!" );
	PlaySoundEffect( me, 0x0059 );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ at 75, 50 and 25% health
function PlantHeartRot()

	var pa_roots := array{};
	var pa_many := OrcArg( "heartrot", 1, 3 );
	var pa_n;
	for( pa_n := 0; pa_n < pa_many; pa_n := pa_n + 1 )
		// round it, 3 tiles out
		var pa_x := me.x + CInt( 3 * Cos( pa_n * 6.2832 / pa_many ) );
		var pa_y := me.y + CInt( 3 * Sin( pa_n * 6.2832 / pa_many ) );
		var pa_root := OrcThing( "root", 0x4000FA, pa_x, pa_y, 90 );
		if( !pa_root )
			pa_root := OrcThing( "root", 0x4000FA, me.x, me.y, 90 );
		endif
		if( pa_root )
			pa_roots.append( pa_root.serial );
		endif
	endfor
	if( !pa_roots.size() )
		return 0;
	endif
	SetObjProperty( me, "#HeartRoots", pa_roots );
	BroodSay( "sinks its roots, and the blight closes round its heart. Break the roots!" );
	PlaySoundEffect( me, 0x0222 );
	PlayObjectCenteredEffect( me, 0x376A, 9, 32 );
	return 1;

endfunction

function PlantSporeBloom()

	var pa_near := BroodPlayers( OrcArg( "sporebloom", 1, 10 ) );
	if( !pa_near.size() )
		return 0;
	endif
	BroodSay( "blooms, and spores settle on everyone near. Spread out!" );
	Start_Script( ":orcs:sporebloom", array{ me, pa_near, OrcArg( "sporebloom", 2, 110 ), OrcArg( "sporebloom", 3, 150 ) } );
	return 1;

endfunction
