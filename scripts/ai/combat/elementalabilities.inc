// elementalabilities.inc -- the elemental bosses' and super bosses' own fights (2026-12-22, Elementals designer). Words of CProp Tricks
// like the orc, troll, giant, plant, undead, predator, daemon and gargoyle ones, numbers behind colons; ai/combat/orcabilities.inc calls them.
//
//   headwind sec secs lo hi       every sec seconds he calls one of the four winds for secs seconds: whoever within 12 tiles does not walk against it
//                                 takes lo-hi a second and is pushed a tile (:orcs:headwind) (the Warden of Old Skies)
//   charges sec secs lo hi d1 d2  every sec seconds every player is charged blue or yellow for secs seconds: the same colour within 2 tiles
//                                 hurts both lo-hi a second, a blue and a yellow side by side cancel out. It takes the colour that is short
//                                 itself. Whoever still has a charge at the end: d1-d2 (:orcs:elcharges) (the First Breath)
//   molten secs r lo hi           the ground melts where he walks for secs seconds; standing still the pool grows a tile every 3 seconds, r at
//                                 most. lo-hi a second (:orcs:moltentrail) (the Magma Lord)
//   coal sec secs lo hi           every sec seconds a player gets a burning coal that bursts after secs seconds, lo-hi within 3 tiles. It passes
//                                 to whoever is touched; carried back to him it costs him 3% of his health and 5 seconds of spells
//                                 (:orcs:elcoal) (Cinderlord)
//   thirst sec r pct gain         every sec seconds, for 5 seconds: everyone within r loses pct% of their mana and stamina a second, and it
//                                 heals gain for every point (the Unquenched)
//   remembers sec lo hi           every sec seconds it shows three sides, one after another; three waves come from them in that order, lo-hi on that
//                                 side of it, 12 tiles. Nobody caught: it stands still for 5 seconds (:orcs:elwaves) (Memory of the Deep)
//   orbit sec secs r lo hi        every sec seconds three boulders circle it r tiles out for secs seconds, lo-hi and 2 tiles back
//                                 (:orcs:elorbit) (the Bedrock)
//   pillars sec lo hi secs        at 75, 50 and 25% health four pillars (item 0x4000FD) rise around it and it takes a quarter of the damage. It
//                                 stamps every sec seconds, lo-hi within 3 tiles; a pillar in reach falls on it: 2% of its health, and it takes
//                                 more again. They crumble after secs seconds (World-Pillar)
//   openheart sec secs poison     every sec seconds, for secs seconds, it takes double damage and poisons whoever hits it from within 2 tiles.
//                                 Needs CProp HitHook i1 (the Blightheart)
//   sharerot sec secs each most   every sec seconds a player swells and bursts secs seconds later: each for every player within 12 tiles, most
//                                 at the most, shared by all within 2 tiles of them (:orcs:elshare) (the Mother of Rot)

const EL_PILLAR := 0x4000FD;

// ------------------------------------------------------------------------------------------------ the words
// Stages and changes: called every turn. Returns 1 when it held the AI for a moment.
function ElemAlways( el_word, el_opp )

	case( el_word )
		"molten":	return ElemMolten();
		"pillars":	return ElemPillarTurn();
		"openheart":	return ElemHeartTurn();
		"remembers":	return ElemLost( el_opp );
	endcase
	return 0;

endfunction

// The timed ones, one a turn at most. Their wait is up when this is called.
function ElemTimed( el_word, el_opp )

	case( el_word )
		"headwind":	return ElemHeadwind();
		"charges":	return ElemCharges();
		"coal":		return ElemCoal();
		"thirst":	return ElemThirst( el_opp );
		"remembers":	return ElemRemembers();
		"orbit":	return ElemOrbit();
		"openheart":	return ElemOpenHeart();
		"sharerot":	return ElemShareRot();
	endcase
	return 0;

endfunction
// ------------------------------------------------------------------------------------------------ air
function ElemHeadwind()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	// the wind's name and the way it blows
	var el_winds := array{ array{ "north", 0, 1 }, array{ "east", -1, 0 }, array{ "south", 0, -1 }, array{ "west", 1, 0 } };
	var el_wind := el_winds[RandomInt( 4 ) + 1];
	BroodSay( "calls the " + el_wind[1] + " wind. Walk " + el_wind[1] + ", against it!" );
	PlaySoundEffect( me, SFX_SPELL_GUST_OF_AIR1 );
	Start_Script( ":orcs:headwind", array{ me, el_wind[2], el_wind[3], OrcArg( "headwind", 2, 10 ), OrcArg( "headwind", 3, 30 ), OrcArg( "headwind", 4, 45 ) } );
	return 1;

endfunction

function ElemCharges()

	var el_near := BroodPlayers( 12 );
	if( !el_near.size() )
		return 0;
	endif
	BroodSay( "charges the air. Blue seeks yellow!" );
	PlaySoundEffect( me, 0x0029 );
	Start_Script( ":orcs:elcharges", array{ me, el_near, OrcArg( "charges", 2, 8 ), OrcArg( "charges", 3, 15 ), OrcArg( "charges", 4, 25 ), OrcArg( "charges", 5, 110 ), OrcArg( "charges", 6, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ fire
// Keeps the trail script alive while he fights: it stops by itself some seconds after the last turn.
function ElemMolten()

	SetObjProperty( me, "#MoltenOn", ReadGameClock() + 6 );
	if( ReadGameClock() > CInt( GetObjProperty( me, "#MoltenBeat" ) ) + 3 )
		SetObjProperty( me, "#MoltenBeat", ReadGameClock() );
		Start_Script( ":orcs:moltentrail", array{ me, OrcArg( "molten", 1, 8 ), OrcArg( "molten", 2, 3 ), OrcArg( "molten", 3, 30 ), OrcArg( "molten", 4, 45 ) } );
	endif
	return 0;

endfunction

function ElemCoal()

	var el_who := OrcFurthest( 2, 10 );
	if( !el_who )
		el_who := BroodRandomPlayer( 10 );
	endif
	if( !el_who )
		return 0;
	endif
	BroodSay( "presses a white-hot coal into the hands of " + el_who.name + "!" );
	PlayMovingEffect( me, el_who, 0x36D4, 7, 0, 0 );
	PlaySoundEffect( el_who, 0x0208 );
	if( Distance( me, el_who ) <= 3 )
		OrcPush( el_who, me.x, me.y, 4 );	// it has to be carried back, so not from where he stands
	endif
	PrintTextAbovePrivate( el_who, "*it burns! Pass it on, or carry it back to him!*", el_who );
	Start_Script( ":orcs:elcoal", array{ me, el_who, OrcArg( "coal", 2, 10 ), OrcArg( "coal", 3, 110 ), OrcArg( "coal", 4, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ water
function ElemThirst( el_opp )

	var el_range := OrcArg( "thirst", 2, 6 );
	if( !BroodPlayers( el_range ).size() )
		return 0;
	endif
	BroodSay( "opens its mouth to drink. Get away from it!" );
	PlaySoundEffect( me, 0x0026 );
	SetOpponent( 0 );
	Sleepms( 1500 );
	var el_n;
	for( el_n := 1; el_n <= 5 and !me.dead; el_n := el_n + 1 )
		var el_drunk := 0;
		foreach el_mob in OrcReached( me.x, me.y, me.z, el_range, me.realm )
			var el_mana := Min( CInt( GetMaxMana( el_mob ) * OrcArg( "thirst", 3, 10 ) / 100 ), CInt( GetMana( el_mob ) ) );
			var el_stam := Min( CInt( GetMaxStamina( el_mob ) * OrcArg( "thirst", 3, 10 ) / 100 ), CInt( GetStamina( el_mob ) ) );
			if( el_mana > 0 )
				SetMana( el_mob, CInt( GetMana( el_mob ) ) - el_mana );
			endif
			if( el_stam > 0 )
				SetStamina( el_mob, CInt( GetStamina( el_mob ) ) - el_stam );
			endif
			el_drunk := el_drunk + el_mana + el_stam;
			PlayMovingEffect( el_mob, me, 0x37BE, 6, 0, 0 );
		endforeach
		if( el_drunk > 0 )
			HealDamage( me, el_drunk * OrcArg( "thirst", 4, 2 ) );
			PlayObjectCenteredEffect( me, 0x376A, 10, 15 );
		endif
		Sleep( 1 );
	endfor
	if( el_opp and !me.dead )
		if( !el_opp.dead )
			SetOpponent( el_opp );
			SetWarMode( 1 );
		endif
	endif
	return 1;

endfunction

function ElemRemembers()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "remembers three waves. Watch where they came from!" );
	PlaySoundEffect( me, 0x0026 );
	Start_Script( ":orcs:elwaves", array{ me, OrcArg( "remembers", 2, 110 ), OrcArg( "remembers", 3, 150 ) } );
	return 1;

endfunction

// The pools were stepped in right (:orcs:elpools): it stands lost in the memory.
function ElemLost( el_opp )

	var el_left := CInt( GetObjProperty( me, "#ElemLost" ) ) - ReadGameClock();
	if( el_left <= 0 )
		return 0;
	endif
	EraseObjProperty( me, "#ElemLost" );
	return OrcStandStill( el_opp, el_left );

endfunction

// ------------------------------------------------------------------------------------------------ earth
function ElemOrbit()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	BroodSay( "sets great boulders rolling around it. Stay close or stay away!" );
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	Start_Script( ":orcs:elorbit", array{ me, OrcArg( "orbit", 2, 12 ), OrcArg( "orbit", 3, 3 ), OrcArg( "orbit", 4, 80 ), OrcArg( "orbit", 5, 110 ) } );
	return 1;

endfunction

function ElemPillarTurn()

	if( BroodStage( "PillarStage", array{ 75, 50, 25 } ) )
		return ElemPillars();
	endif
	var el_all := CInt( GetObjProperty( me, "#PillarsUp" ) );
	if( !el_all )
		return 0;
	endif
	var el_left := OrcThings( EL_PILLAR ).size();
	if( !el_left )
		EraseObjProperty( me, "#PillarsUp" );
		EraseObjProperty( me, "#OrcTake" );
		return 0;
	endif
	OrcTakes( me, ElemPillarShare( el_left, el_all ), 8 );
	if( OrcEvery( "stamp", OrcArg( "pillars", 1, 8 ) ) )
		return ElemStamp( el_all );
	endif
	return 0;

endfunction

// What it takes, in percent: a quarter with all of them up, everything with none.
function ElemPillarShare( el_left, el_all )

	return 100 - CInt( 75 * Min( el_left, el_all ) / el_all );

endfunction

function ElemPillars()

	foreach el_old in OrcThings( EL_PILLAR )
		DestroyItem( el_old );
	endforeach
	var el_up := 0;
	foreach el_way in ( array{ array{ 0, -1 }, array{ 1, 0 }, array{ 0, 1 }, array{ -1, 0 } } )
		var el_far, el_done := 0;
		for( el_far := 6; el_far >= 4 and !el_done; el_far := el_far - 1 )
			var el_x := me.x + el_way[1] * el_far, el_y := me.y + el_way[2] * el_far;
			var el_info := GetStandingHeight( el_x, el_y, me.z, me.realm );
			if( el_info )
				if( Abs( CInt( el_info.z ) - CInt( me.z ) ) <= 10 and !ListMobilesNearLocation( el_x, el_y, el_info.z, 0, me.realm ).size() )
					if( CheckLosBetween( me.x, me.y, me.z, el_x, el_y, el_info.z, me.realm ) )
						if( OrcThing( "pillar", EL_PILLAR, el_x, el_y, OrcArg( "pillars", 4, 60 ) ) )
							PlayStationaryEffect( el_x, el_y, el_info.z, 0x3728, 10, 20, 0, me.realm );
							el_done := 1;
							el_up := el_up + 1;
						endif
					endif
				endif
			endif
		endfor
	endforeach
	if( !el_up )
		return 0;
	endif
	SetObjProperty( me, "#PillarsUp", el_up );
	OrcTakes( me, 25, 8 );
	brood_next["stamp"] := ReadGameClock() + OrcArg( "pillars", 1, 8 );
	BroodSay( "raises the pillars of the world. Only its own weight can break them!" );
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	return 1;

endfunction

function ElemStamp( el_all )

	BroodSay( "lifts its whole weight. Get clear!" );
	Sleep( 2 );
	if( me.dead )
		return 1;
	endif
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	PlayObjectCenteredEffect( me, 0x3728, 10, 20 );
	foreach el_mob in OrcReached( me.x, me.y, me.z, 3, me.realm )
		OrcHurt( el_mob, me, OrcArg( "pillars", 2, 110 ), OrcArg( "pillars", 3, 150 ), "Earth" );
	endforeach
	var el_fell := 0;
	foreach el_pillar in OrcThings( EL_PILLAR )
		if( Distance( me, el_pillar ) <= 3 )
			PlayMovingEffect( el_pillar, me, 0x1363, 7, 0, 0 );
			PlaySoundEffect( el_pillar, 0x0307 );
			DestroyItem( el_pillar );
			el_fell := el_fell + 1;
		endif
	endforeach
	if( !el_fell )
		return 1;
	endif
	SetHp( me, Max( 1, CInt( GetHp( me ) ) - CInt( GetMaxHp( me ) * 2 * el_fell / 100 ) ) );
	var el_left := OrcThings( EL_PILLAR ).size();
	OrcTakes( me, ElemPillarShare( el_left, el_all ), 8 );
	if( el_left )
		BroodSay( "is struck by a falling pillar, and cracks" );
	else
		BroodSay( "is struck by the last pillar, and stands bare" );
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ poison
function ElemOpenHeart()

	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	var el_secs := OrcArg( "openheart", 2, 6 );
	BroodSay( "splits open, and its heart lies bare. Beware its poison!" );
	PlaySoundEffect( me, 0x0231 );
	OrcTakes( me, 200, el_secs );
	SetObjProperty( me, "#HeartOpen", ReadGameClock() + el_secs );
	return 1;

endfunction

function ElemHeartTurn()

	var el_until := GetObjProperty( me, "#HeartOpen" );
	if( !el_until )
		return 0;
	endif
	if( ReadGameClock() > CInt( el_until ) )
		EraseObjProperty( me, "#HeartOpen" );
		BroodSay( "closes over its heart" );
	elseif( OrcEvery( "heartglow", 1 ) )
		PlayObjectCenteredEffectEx( me, 0x374A, 10, 15, 1370 );
	endif
	return 0;

endfunction

// Somebody hit it (orcabilities.inc OrcHitsTaken).
function ElemHeartSpits( el_by )

	if( ReadGameClock() > CInt( GetObjProperty( me, "#HeartOpen" ) ) )
		return 0;
	endif
	if( !BroodValidPlayer( el_by ) )
		return 0;
	endif
	if( Distance( me, el_by ) > 2 or el_by.poisoned )
		return 0;
	endif
	PlayMovingEffectEx( me, el_by, 0x36D4, 7, 10, 1370 );
	SetPoison( el_by, OrcArg( "openheart", 3, 5 ), "The heart spits poison at you.", 0, 0, me );
	return 1;

endfunction

function ElemShareRot()

	var el_who := BroodRandomPlayer( 12 );
	if( !el_who )
		return 0;
	endif
	BroodSay( "fills " + el_who.name + " with rot. Stand together and share it!" );
	PlaySoundEffect( el_who, 0x0231 );
	Start_Script( ":orcs:elshare", array{ me, el_who, OrcArg( "sharerot", 2, 6 ), OrcArg( "sharerot", 3, 100 ), OrcArg( "sharerot", 4, 400 ) } );
	return 1;

endfunction
