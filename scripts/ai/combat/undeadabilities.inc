// undeadabilities.inc -- the undead super bosses' and the Undead champion's own fights (2026-12-21, Undead designer). Words of CProp
// Tricks like the orc, troll, giant and plant ones, numbers behind colons; ai/combat/orcabilities.inc calls them. The rest of the undead's
// abilities are orc and Broodkin words.
//
//   wellofsouls sec r pct     every sec seconds the Well of Souls opens 3 tiles away for 4 seconds (:orcs:wellofsouls): unless it is struck
//                             stands on it, every player within r loses pct% of their health and it heals by all it took (Horance)
//   contagion sec delay r     every sec seconds a player is marked with rot; delay seconds later it jumps to every player within r of them.
//                             A carrier is hurt by healing instead of mended for 20 seconds (CProp #Contagion) (the Plague Father)
//   cowardice sec r secs      every sec seconds every player within r with nobody else within 2 tiles is driven 4 tiles back and held
//                             secs seconds in terror (Nosfentor)
//   lethe sec secs            every sec seconds the player who hurt it most stands dazed for secs seconds (Lord Umbria)
//   weighing sec pct own      every sec seconds the heart of the player who hurt it most is weighed: karma below 0 costs them pct% of their
//                             health, otherwise it loses own% of its own (the Tomb King)
//   bloodmist sec secs pct    below half health, every sec seconds: mist for secs seconds, nothing reaches it, then it forms beside the
//                             player with the most health and drinks pct% of it (:orcs:bloodmist) (the Eldest)
//   broadsides sec lo hi      every sec seconds three rounds of cannonballs at marked spots around every player (:orcs:broadside) (the Hook)
//   gravebreath sec len secs  every sec seconds a cone of grave-air len tiles: everyone in it is hurt by healing for secs seconds
//                             (CProp #GraveBreath) (the Great Bone Wyrm)
//   harvest n                 at 75, 50 and 25% health up to n corpses of the champion spawn (CProp iChampSpawn) within 12 tiles rise as
//                             its helpers, template CProp HarvestTemplate (default ghost) (the Black Harbinger)

var undead_hp := dictionary;	// healing turned to harm: player serial -> health at the last look

// ------------------------------------------------------------------------------------------------ every turn
// A carrier of ud_prop (a time in a "#" CProp) near it who gained more than regeneration since the last look is hurt by twice the gain.
function UndeadHealHurts( ud_prop )

	var ud_now := ReadGameClock();
	foreach ud_mob in BroodPlayers( 15 )
		if( CInt( GetObjProperty( ud_mob, ud_prop ) ) > ud_now )
			var ud_hp := GetHp( ud_mob );
			if( undead_hp.exists( ud_mob.serial ) )
				var ud_gain := ud_hp - CInt( undead_hp[ud_mob.serial] );
				if( ud_gain > 5 )
					ud_hp := ud_hp - ud_gain * 2;
					if( ud_hp < 1 )
						ud_hp := 1;
					endif
					SetHp( ud_mob, ud_hp );
					PrintTextAbovePrivate( ud_mob, "The rot turns your healing to harm!", ud_mob );
				endif
			endif
			undead_hp[ud_mob.serial] := ud_hp;
		elseif( undead_hp.exists( ud_mob.serial ) )
			undead_hp.erase( ud_mob.serial );
		endif
	endforeach

endfunction

// ------------------------------------------------------------------------------------------------ timed
function UndeadWell()

	if( !BroodPlayers( OrcArg( "wellofsouls", 2, 10 ) ).size() )
		return 0;
	endif
	BroodSay( "opens the Well of Souls. Two blows close it!" );
	Start_Script( ":orcs:wellofsouls", array{ me, me.x, me.y, me.z, me.realm, OrcArg( "wellofsouls", 2, 10 ), OrcArg( "wellofsouls", 3, 10 ) } );
	return 1;

endfunction

function UndeadContagion()

	var ud_near := BroodPlayers( 10 );
	if( !ud_near.size() )
		return 0;
	endif
	var ud_who := ud_near[RandomInt( ud_near.size() ) + 1];
	SetObjProperty( ud_who, "#Contagion", ReadGameClock() + 20 );
	BroodSay( "marks " + ud_who.name + " with rot. Spread out!" );
	Start_Script( ":orcs:contagion", array{ ud_who, OrcArg( "contagion", 2, 6 ), OrcArg( "contagion", 3, 3 ) } );
	return 1;

endfunction

function UndeadCowardice()

	var ud_range := OrcArg( "cowardice", 2, 8 );
	var ud_near := BroodPlayers( ud_range );
	var ud_fled := 0;
	foreach ud_mob in ud_near
		var ud_alone := 1;
		foreach ud_other in ud_near
			if( ud_other != ud_mob )
				if( Distance( ud_mob, ud_other ) <= 2 )
					ud_alone := 0;
				endif
			endif
		endforeach
		if( ud_alone )
			OrcPush( ud_mob, me.x, me.y, 4 );
			TrollSleep( ud_mob, OrcArg( "cowardice", 3, 3 ), 0, "flees in terror" );
			ud_fled := ud_fled + 1;
		endif
	endforeach
	if( ud_fled )
		BroodSay( "looms, and courage fails whoever stands alone. Stand together!" );
		PlaySoundEffect( me, 0x0382 );
	endif
	return ud_fled;

endfunction

// The player who hurt it most since the last weighing (the Broodkin tally, include/brooddamage.inc), else one near it.
function UndeadWorstFoe()

	var ud_top := BroodTopOfTally();
	EraseObjProperty( me, "#BroodTally" );
	if( ud_top )
		var ud_who := SystemFindObjectBySerial( ud_top.serial );
		if( ud_who )
			if( !ud_who.dead and Distance( me, ud_who ) <= 15 )
				return ud_who;
			endif
		endif
	endif
	var ud_near := BroodPlayers( 12 );
	if( ud_near.size() )
		return ud_near[RandomInt( ud_near.size() ) + 1];
	endif
	return 0;

endfunction

function UndeadLethe()

	var ud_who := UndeadWorstFoe();
	if( !ud_who )
		return 0;
	endif
	BroodSay( "whispers of Lethe, and " + ud_who.name + " forgets how to fight" );
	PlayObjectCenteredEffect( ud_who, 0x374A, 10, 30 );
	TrollSleep( ud_who, OrcArg( "lethe", 2, 4 ), 0, "stands dazed, remembering nothing" );
	return 1;

endfunction

function UndeadWeighing()

	var ud_who := UndeadWorstFoe();
	if( !ud_who )
		return 0;
	endif
	PlayObjectCenteredEffect( ud_who, 0x375A, 10, 30 );
	if( CInt( GetObjProperty( ud_who, "Karma" ) ) < 0 )
		BroodSay( "weighs the heart of " + ud_who.name + ", and finds it wanting" );
		ApplyRawDamage( ud_who, CInt( GetMaxHp( ud_who ) * OrcArg( "weighing", 2, 25 ) / 100 ) );
	else
		BroodSay( "weighs the heart of " + ud_who.name + ", and finds it light. The king falters" );
		ApplyRawDamage( me, CInt( GetMaxHp( me ) * OrcArg( "weighing", 3, 2 ) / 100 ) );
	endif
	return 1;

endfunction

function UndeadBloodMist()

	if( BroodPercent() >= 50 )
		return 0;
	endif
	var ud_best := 0;
	foreach ud_mob in BroodPlayers( 12 )
		if( !ud_best )
			ud_best := ud_mob;
		elseif( GetHp( ud_mob ) > GetHp( ud_best ) )
			ud_best := ud_mob;
		endif
	endforeach
	if( !ud_best )
		return 0;
	endif
	BroodSay( OrcWords( "Mist", "turns to mist" ) );
	Start_Script( ":orcs:bloodmist", array{ me, ud_best, OrcArg( "bloodmist", 2, 4 ), OrcArg( "bloodmist", 3, 10 ) } );
	return 1;

endfunction

function UndeadBroadsides()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "roars: Run out the guns! Broadside!" );
	Start_Script( ":orcs:broadside", array{ me, OrcArg( "broadsides", 2, 110 ), OrcArg( "broadsides", 3, 150 ) } );
	return 1;

endfunction

function UndeadGraveBreath( ud_opp )

	TurnToward( ud_opp );
	var ud_until := ReadGameClock() + OrcArg( "gravebreath", 3, 8 );
	var ud_hit := 0;
	foreach ud_mob in OrcReached( me.x, me.y, me.z, OrcArg( "gravebreath", 2, 4 ), me.realm )
		if( OrcInFront( ud_mob ) )
			PlayMovingEffect( me, ud_mob, 0x3728, 7, 0, 1 );
			SetObjProperty( ud_mob, "#GraveBreath", ud_until );
			PrintTextAbovePrivate( ud_mob, "Grave-air fills your lungs: healing will hurt you!", ud_mob );
			ud_hit := ud_hit + 1;
		endif
	endforeach
	if( !ud_hit )
		return 0;
	endif
	BroodSay( OrcWords( "Grave", "breathes the air of the grave" ) );	// 2026-12-22: its own words
	PlaySoundEffect( me, 0x0230 );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ at 75, 50 and 25% health
function UndeadHarvest()

	var ud_tpl := GetObjProperty( me, "HarvestTemplate" );
	if( !ud_tpl )
		ud_tpl := "ghost";
	endif
	var ud_raised := 0;
	var ud_most := OrcArg( "harvest", 1, 5 );
	foreach ud_item in ListItemsNearLocation( me.x, me.y, me.z, 12, me.realm )
		if( ud_raised < ud_most and ud_item.isA( POLCLASS_CORPSE ) )
			if( GetObjProperty( ud_item, "iChampSpawn" ) and !GetObjProperty( ud_item, "#BroodRaised" ) )
				SetObjProperty( ud_item, "#BroodRaised", 1 );
				if( BroodHelper( ud_tpl, ud_item.x, ud_item.y, ud_item.z ) )
					ud_raised := ud_raised + 1;
				endif
			endif
		endif
	endforeach
	if( ud_raised )
		BroodSay( "spreads its black wings, and the fallen of the spawn rise again" );
		PlaySoundEffect( me, 0x0221 );
	endif
	return ud_raised;

endfunction
