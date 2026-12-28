// humanabilities.inc -- the human super bosses' own fights (2026-12-22, Humans designer). Words of CProp Tricks like the orc, troll, giant,
// plant, undead, predator, daemon, gargoyle and elemental ones, numbers behind colons; ai/combat/orcabilities.inc calls them. All ordinary
// humans, lesser bosses and bosses use words that were there before.
//
//   barrels sec secs lo hi         every sec seconds he hides in one of three barrels and they change places; struck within secs seconds he falls
//                                  out stunned for 5 seconds, a wrong barrel does lo-hi to whoever struck it (:orcs:barrels) (the Rogue King)
//   powderkegs sec secs n lo hi    every sec seconds three powder kegs (one for a lone player); n blows put one out. After secs seconds each that is
//                                  left does lo-hi within 12 tiles (:orcs:powderkegs) (the Dread Admiral)
//   joust sec r lo hi secs         every sec seconds a lane r tiles long through the player furthest away, ridden 2 seconds later: lo-hi and held for
//                                  2 seconds. Hits nobody: he stands still and takes double damage for secs seconds (Lord Cain)
//   ninewords sec secs lo hi       every sec seconds three words; every player within 12 tiles says them in chat in that order within secs seconds
//                                  or takes lo-hi (:orcs:ninewords, item 0x400101) (the Archmage of Nine Words)
//   threerules sec secs lo hi      every sec seconds one of three rules, looked at secs seconds later (the Hand of the Guardian)
//   latecut sec secs lo hi         every sec seconds he flashes to up to four players; secs seconds later the lines cut (:orcs:latecut) (the Black Daimyo)
//   lamps sec lo hi                four lamps while she fights, one goes out every sec seconds, a blow lights it again; all dark: lo-hi a second within 14 tiles
//                                  (:orcs:lamps) (the Lady of Yomi)
//   totems                         at 75, 50 and 25% health four totems (item 0x400100, three swings each): bear, snake, hawk, jaguar (the Spirit King)
//   quarantine sec secs lo hi      every sec seconds half of the players are sick; in secs seconds they must be more than 3 tiles from everyone else
//                                  (:orcs:quarantine) (the Plague Lord)
//   faeriefire                     a light on one player: only that one hurts her in full, the others a quarter (include/orcdamage.inc, #FaerieLight).
//                                  It burns more every second and jumps to whoever stands beside them (:orcs:faeriefire) (the Spider Matron)
//   thedance sec secs lo hi        every sec seconds, for secs seconds, whoever stands still for more than a second is held and takes lo-hi
//                                  (:orcs:thedance) (the Queen of Thorns)
//   lightbeam sec secs r lo hi     every sec seconds, for secs seconds, a beam r tiles long turns round him once in 10 seconds (:orcs:lightbeam)
//                                  (the Archangel Lord)
//   chessmove sec secs r lo hi     every sec seconds he calls a chess piece and strikes the way it moves secs seconds later (Blackthorn)
//   thinice sec secs lo hi         every sec seconds, for secs seconds, the tiles players leave crack; on a cracked one lo-hi and held for 2 seconds
//                                  (:orcs:thinice) (the High King of the Ice)
//   minecarts sec secs lo hi       every sec seconds, for secs seconds, two rails with a cart each: lo-hi and thrown 3 tiles (:orcs:minecarts) (the King
//                                  Under Rust)
//   wolfbite secs pct lo hi        with twoshapes: each time he turns into the wolf he bites a player; under pct% health secs seconds later they burst,
//                                  lo-hi within 3 tiles (:orcs:wolfbite) (the First Wolf)
//   heelshadow sec secs lag lo hi  every sec seconds, for secs seconds, a shadow follows every player lag seconds behind (:orcs:heelshadow) (the
//                                  Listener in the Dark)
//   twoshapes sec                  every sec seconds he changes, man to wolf and back: body, gear (equip.cfg firstwolf, firstwolfman) and CProp Type.
//                                  Needs CProp TwoShapes i1 (ai/setup/setup.inc leaves his body alone then) (the First Wolf)

const HM_TOTEM := 0x400100;

// ------------------------------------------------------------------------------------------------ the words
// Stages and changes: called every turn. Returns 1 when it held the AI for a moment.
function HumanAlways( hm_word, hm_opp )

	case( hm_word )
		"lamps":	return HumanKeepsUp( "lamps", "#LampsOn", "#LampsBeat", array{ me, OrcArg( "lamps", 1, 10 ), OrcArg( "lamps", 2, 30 ), OrcArg( "lamps", 3, 45 ) }, "lights four lamps. Do not let them go dark!" );
		"faeriefire":	return HumanKeepsUp( "faeriefire", "#FaerieOn", "#FaerieBeat", array{ me }, "lets a violet light go" );
		"totems":	return HumanTotems();
		"twoshapes":	if( BroodReady( "twoshapes", OrcArg( "twoshapes", 1, 20 ) ) )
					return HumanShift( hm_opp );
				endif
	endcase
	return 0;

endfunction

// The timed ones, one a turn at most. Their wait is up when this is called.
function HumanTimed( hm_word, hm_opp )

	if( OrcStuck() )
		return 0;
	endif
	case( hm_word )
		"joust":	return HumanJoust( hm_opp );
		"threerules":	return HumanThreeRules( hm_opp );
		"latecut":	return HumanLateCut();
		"chessmove":	return HumanChessMove( hm_opp );
		"ninewords":	return HumanNineWords();
	endcase
	if( !BroodPlayers( 12 ).size() )
		return 0;
	endif
	case( hm_word )
		"barrels":	Start_Script( ":orcs:barrels", array{ me, OrcArg( "barrels", 2, 8 ), OrcArg( "barrels", 3, 110 ), OrcArg( "barrels", 4, 150 ) } );
		"powderkegs":	return HumanKegs();
		"quarantine":	BroodSay( "sends the sickness round. Keep away from the sick!" );
				Start_Script( ":orcs:quarantine", array{ me, BroodPlayers( 12 ), OrcArg( "quarantine", 2, 5 ), OrcArg( "quarantine", 3, 110 ), OrcArg( "quarantine", 4, 150 ) } );
		"thedance":	BroodSay( "claps her hands, and the music starts. Dance!" );
				Start_Script( ":orcs:thedance", array{ me, OrcArg( "thedance", 2, 8 ), OrcArg( "thedance", 3, 60 ), OrcArg( "thedance", 4, 85 ) } );
		"lightbeam":	BroodSay( "lets the light out. Walk round with it!" );
				Start_Script( ":orcs:lightbeam", array{ me, OrcArg( "lightbeam", 2, 20 ), OrcArg( "lightbeam", 3, 10 ), OrcArg( "lightbeam", 4, 110 ), OrcArg( "lightbeam", 5, 150 ) } );
		"thinice":	BroodSay( "stamps, and the ice groans. Do not walk back!" );
				Start_Script( ":orcs:thinice", array{ me, OrcArg( "thinice", 2, 10 ), OrcArg( "thinice", 3, 60 ), OrcArg( "thinice", 4, 85 ) } );
		"minecarts":	BroodSay( "pulls the old lever. Off the rails!" );
				Start_Script( ":orcs:minecarts", array{ me, OrcArg( "minecarts", 2, 12 ), OrcArg( "minecarts", 3, 110 ), OrcArg( "minecarts", 4, 150 ) } );
		"heelshadow":	BroodSay( "whispers, and the shadows get up. Keep moving!" );
				Start_Script( ":orcs:heelshadow", array{ me, BroodPlayers( 12 ), OrcArg( "heelshadow", 2, 12 ), OrcArg( "heelshadow", 3, 3 ), OrcArg( "heelshadow", 4, 80 ), OrcArg( "heelshadow", 5, 110 ) } );
	endcase
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ helpers
// Keeps a script alive while it fights: that one stops by itself some seconds after the last turn (hm_on), one at a time (hm_beat).
function HumanKeepsUp( hm_script, hm_on, hm_beat, hm_parms, hm_text )

	SetObjProperty( me, hm_on, ReadGameClock() + 8 );
	if( ReadGameClock() > CInt( GetObjProperty( me, hm_beat ) ) + 4 )
		SetObjProperty( me, hm_beat, ReadGameClock() );
		BroodSay( hm_text );
		Start_Script( ":orcs:" + hm_script, hm_parms );
	endif
	return 0;

endfunction

// A picture on every tile of a list, at the height one stands there.
function HumanShowTiles( hm_tiles, hm_effect, hm_hue := 0 )

	foreach hm_tile in hm_tiles
		var hm_info := GetStandingHeight( hm_tile[1], hm_tile[2], me.z, me.realm );
		if( hm_info )
			PlayStationaryEffectEx( hm_tile[1], hm_tile[2], hm_info.z, me.realm, hm_effect, 10, 20, hm_hue );
		endif
	endforeach
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Dread Admiral
function HumanKegs()

	var hm_near := BroodPlayers( 12 ), hm_spots := array{}, hm_n, hm_many := 3;
	if( hm_near.size() == 1 )
		hm_many := 1;
	endif
	for( hm_n := 1; hm_n <= 9 and hm_spots.size() < hm_many; hm_n := hm_n + 1 )
		var hm_who := hm_near[( hm_n - 1 ) % hm_near.size() + 1];
		var hm_spot := DaemonSpot( hm_who.x, hm_who.y, hm_who.z, 2, 5 );
		if( hm_spot )
			var hm_apart := 1;
			foreach hm_old in hm_spots
				if( CoordinateDistance( hm_old[1], hm_old[2], hm_spot[1], hm_spot[2] ) < 2 )
					hm_apart := 0;
				endif
			endforeach
			if( hm_apart )
				hm_spots.append( hm_spot );
			endif
		endif
	endfor
	if( !hm_spots.size() )
		return 0;
	endif
	BroodSay( "lights the powder kegs. Knock the fuses out!" );
	PlaySoundEffect( me, 0x0026 );
	Start_Script( ":orcs:powderkegs", array{ me, hm_spots, OrcArg( "powderkegs", 2, 12 ), OrcArg( "powderkegs", 3, 3 ), OrcArg( "powderkegs", 4, 110 ), OrcArg( "powderkegs", 5, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ Lord Cain
function HumanJoust( hm_opp )

	var hm_who := OrcFurthest( 2, 10 );
	if( !hm_who )
		return 0;
	endif
	var hm_lane := OrcLine( hm_who.x, hm_who.y, OrcArg( "joust", 2, 10 ) );
	if( !hm_lane.size() )
		return 0;
	endif
	BroodSay( "lowers his lance at " + hm_who.name + ". Out of the lane!" );
	PlaySoundEffect( me, 0x00A9 );
	TurnToward( hm_who );
	SetOpponent( 0 );
	var hm_n;
	for( hm_n := 1; hm_n <= 2; hm_n := hm_n + 1 )
		HumanShowTiles( hm_lane, 0x3728 );
		Sleep( 1 );
		if( me.dead or OrcStuck() )
			return 1;
		endif
	endfor
	var hm_way := struct{ "lo" := OrcArg( "joust", 3, 110 ), "hi" := OrcArg( "joust", 4, 150 ), "hold" := 2, "drain" := 0 }, hm_hit := dictionary;
	foreach hm_tile in hm_lane
		foreach hm_mob in OrcReached( hm_tile[1], hm_tile[2], me.z, 0, me.realm, 0, 0 )
			if( !hm_hit.exists( hm_mob.serial ) )
				hm_hit[hm_mob.serial] := 1;
				OrcTrampled( hm_mob, hm_way, hm_tile );
			endif
		endforeach
		if( !MoveObjectToLocation( me, hm_tile[1], hm_tile[2], me.z, me.realm ) )
			break;
		endif
		Sleepms( 60 );
	endforeach
	if( !hm_hit.size() )
		BroodSay( "hits nothing but air, and is winded" );
		OrcTakes( me, 200, OrcArg( "joust", 5, 5 ) );
		return OrcStandStill( hm_opp, OrcArg( "joust", 5, 5 ) );
	endif
	return OrcStandStill( hm_opp, 0 );

endfunction

// ------------------------------------------------------------------------------------------------ the Archmage of Nine Words
function HumanNineWords()

	var hm_near := BroodPlayers( 12 );
	if( !hm_near.size() )
		return 0;
	endif
	var hm_words := array{ "Vas", "Ort", "Flam", "Corp", "Por", "Grav", "Hur", "Ylem", "Sanct" }, hm_three := array{}, hm_who := array{}, hm_n;
	for( hm_n := 1; hm_n <= 3; hm_n := hm_n + 1 )
		var hm_pick := RandomInt( hm_words.size() ) + 1;
		hm_three.append( hm_words[hm_pick] );
		hm_words.erase( hm_pick );
	endfor
	foreach hm_mob in hm_near
		hm_who.append( CInt( hm_mob.serial ) );
	endforeach
	var hm_desc := GetItemDescriptor( 0x400101 );
	hm_desc.CProps.Insert( "EarOwner", CInt( me.serial ) );
	hm_desc.CProps.Insert( "EarWords", hm_three );
	hm_desc.CProps.Insert( "EarWho", hm_who );
	hm_desc.CProps.Insert( "EarSecs", OrcArg( "ninewords", 2, 10 ) );
	hm_desc.CProps.Insert( "EarLo", OrcArg( "ninewords", 3, 110 ) );
	hm_desc.CProps.Insert( "EarHi", OrcArg( "ninewords", 4, 150 ) );
	if( !CreateItemAtLocation( me.x, me.y, me.z, hm_desc, 1, me.realm ) )
		return 0;
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Hand of the Guardian
function HumanThreeRules( hm_opp )

	var hm_near := BroodPlayers( 12 );
	if( !hm_near.size() )
		return 0;
	endif
	// never the same rule twice running
	var hm_rule := RandomInt( 3 ) + 1;
	if( hm_rule == CInt( GetObjProperty( me, "#LastRule" ) ) )
		hm_rule := hm_rule % 3 + 1;
	endif
	SetObjProperty( me, "#LastRule", hm_rule );
	var hm_calls := array{ "UNITY! Everyone strike me!", "TRUST! Turn your backs!", "WORTHINESS! Keep your distance!" };
	PrintTextAbove( me, hm_calls[hm_rule] );
	PlaySoundEffect( me, 0x0246 );
	SetOpponent( 0 );
	var hm_n, hm_secs := OrcArg( "threerules", 2, 4 ), hm_before := GetObjProperty( me, "#BroodTally" );
	if( TypeOf( hm_before ) != "Dictionary" )
		hm_before := dictionary;
	endif
	for( hm_n := hm_secs; hm_n >= 1; hm_n := hm_n - 1 )
		if( hm_n < hm_secs )
			PrintTextAbove( me, "*" + CStr( hm_n ) + "*" );
		endif
		Sleep( 1 );
		if( me.dead )
			return 1;
		endif
	endfor
	var hm_after := GetObjProperty( me, "#BroodTally" );	// what each player did to him so far (include/brooddamage.inc)
	if( TypeOf( hm_after ) != "Dictionary" )
		hm_after := dictionary;
	endif
	foreach hm_mob in hm_near
		if( OrcReaches( hm_mob ) )
			if( hm_mob.realm == me.realm and Distance( me, hm_mob ) <= 18 )
				var hm_kept := 0;
				case( hm_rule )
					1:	hm_kept := ( CInt( hm_after[hm_mob.serial] ) > CInt( hm_before[hm_mob.serial] ) );
					2:	hm_kept := !BroodFacesMe( hm_mob );
					3:	hm_kept := ( Distance( me, hm_mob ) >= 6 );
				endcase
				if( hm_kept )
					PlayObjectCenteredEffect( hm_mob, 0x376A, 10, 20 );
				else
					PrintTextAbove( hm_mob, "*" + hm_mob.name + " broke the rule*" );
					PlayObjectCenteredEffect( hm_mob, 0x3709, 10, 20 );
					PlaySoundEffect( hm_mob, 0x0208 );
					OrcHurt( hm_mob, me, OrcArg( "threerules", 3, 110 ), OrcArg( "threerules", 4, 150 ) );
				endif
			endif
		endif
	endforeach
	return OrcStandStill( hm_opp, 0 );

endfunction

// ------------------------------------------------------------------------------------------------ the Black Daimyo
function HumanLateCut()

	var hm_near := array{}, hm_cuts := array{}, hm_n;
	foreach hm_mob in BroodPlayers( 10 )
		if( CheckLineOfSight( me, hm_mob ) and hm_near.size() < 4 )
			hm_near.append( hm_mob );
		endif
	endforeach
	if( !hm_near.size() )
		return 0;
	endif
	BroodSay( "draws, and is everywhere at once. Off the lines!" );
	foreach hm_mob in hm_near
		var hm_line := OrcLine( hm_mob.x, hm_mob.y, Max( 3, Distance( me, hm_mob ) + 2 ) );
		HumanShowTiles( hm_line, 0x376A, 1153 );
		foreach hm_tile in hm_line
			hm_cuts.append( hm_tile );
		endforeach
		PlaySoundEffect( me, 0x023B );
		OrcBeside( hm_mob );
		TurnToward( hm_mob );
		Sleepms( 250 );
		if( me.dead )
			return 1;
		endif
	endforeach
	Start_Script( ":orcs:latecut", array{ me, hm_cuts, OrcArg( "latecut", 2, 2 ), OrcArg( "latecut", 3, 110 ), OrcArg( "latecut", 4, 150 ) } );
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Spirit King
function HumanTotems()

	if( BroodStage( "TotemStage", array{ 75, 50, 25 } ) )
		foreach hm_old in OrcThings( HM_TOTEM )
			DestroyItem( hm_old );
		endforeach
		BroodSay( "raises four totems" );
		PlaySoundEffect( me, 0x00F8 );
		var hm_looks := array{ array{ "bear", 0xAA2F, 0 }, array{ "snake", 0xAA27, 1271 }, array{ "hawk", 0xAA33, 0 }, array{ "jaguar", 0xAA2B, 1359 } };
		var hm_ways := array{ array{ -3, -3 }, array{ 3, -3 }, array{ 3, 3 }, array{ -3, 3 } };
		foreach hm_look in hm_looks
			var hm_x := me.x + hm_ways[_hm_look_iter][1], hm_y := me.y + hm_ways[_hm_look_iter][2];
			var hm_info := GetStandingHeight( hm_x, hm_y, me.z, me.realm );
			if( !hm_info or !CheckLosBetween( me.x, me.y, me.z, hm_x, hm_y, me.z, me.realm ) )
				var hm_spot := DaemonSpot( me.x, me.y, me.z, 1, 4 );
				if( hm_spot )
					hm_x := hm_spot[1];
					hm_y := hm_spot[2];
				endif
			endif
			var hm_totem := OrcThing( "totem", HM_TOTEM, hm_x, hm_y, 180, array{ array{ "TotemKind", hm_look[1] } } );
			if( hm_totem )
				hm_totem.graphic := hm_look[2];
				hm_totem.color := hm_look[3];
				SetName( hm_totem, "the " + hm_look[1] + " totem" );
			endif
		endforeach
		return 1;
	endif
	if( !CInt( GetObjProperty( me, "TotemStage" ) ) )
		return 0;
	endif

	var hm_stand := array{};
	foreach hm_old in OrcThings( HM_TOTEM )
		hm_stand.append( CStr( GetObjProperty( hm_old, "TotemKind" ) ) );
	endforeach
	if( "bear" in hm_stand )
		OrcTakes( me, 50, 4 );
	endif
	if( "jaguar" in hm_stand )
		if( OrcEvery( "jaguar", 2 ) )
			HealDamage( me, CInt( GetMaxHp( me ) / 100 ) );
			PlayObjectCenteredEffect( me, 0x376A, 10, 10 );
		endif
	endif
	if( "snake" in hm_stand )
		if( OrcEvery( "snake", 5 ) )
			foreach hm_mob in OrcReached( me.x, me.y, me.z, 5, me.realm )
				SetPoison( hm_mob, 4, "The snake totem poisons you.", 0, 0, me );
			endforeach
		endif
	endif
	return HumanHawk( ( "hawk" in hm_stand ) );

endfunction

// The hawk: his weapon is a third faster while it stands. The bonus is saved with the weapon, so what it is now is too.
function HumanHawk( hm_on )

	var hm_weapon := OrcWeapon();
	if( !hm_weapon )
		return 0;
	endif
	var hm_want := 0, hm_has := CInt( GetObjProperty( hm_weapon, "HawkSpeed" ) );
	if( hm_on )
		hm_want := CInt( CInt( GetConfigInt( FindConfigElem( ReadConfigFile( ":*:itemdesc" ), hm_weapon.objtype ), "Speed" ) ) / 3 );
	endif
	if( hm_want != hm_has )
		hm_weapon.speed_mod := CInt( hm_weapon.speed_mod ) - hm_has + hm_want;
		SetObjProperty( hm_weapon, "HawkSpeed", hm_want );
	endif
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ Blackthorn
function HumanChessTiles( hm_piece, hm_range )

	var hm_tiles := array{}, hm_n;
	if( hm_piece == "Knight" )
		foreach hm_way in ( array{ array{ 1, 2 }, array{ 2, 1 }, array{ 2, -1 }, array{ 1, -2 }, array{ -1, -2 }, array{ -2, -1 }, array{ -2, 1 }, array{ -1, 2 } } )
			hm_tiles.append( array{ me.x + hm_way[1], me.y + hm_way[2] } );
		endforeach
		return hm_tiles;
	endif
	for( hm_n := 1; hm_n <= hm_range; hm_n := hm_n + 1 )
		if( hm_piece != "Bishop" )
			foreach hm_way in ( array{ array{ 1, 0 }, array{ 0, 1 }, array{ -1, 0 }, array{ 0, -1 } } )
				hm_tiles.append( array{ me.x + hm_way[1] * hm_n, me.y + hm_way[2] * hm_n } );
			endforeach
		endif
		if( hm_piece != "Rook" )
			foreach hm_way in ( array{ array{ 1, 1 }, array{ -1, 1 }, array{ -1, -1 }, array{ 1, -1 } } )
				hm_tiles.append( array{ me.x + hm_way[1] * hm_n, me.y + hm_way[2] * hm_n } );
			endforeach
		endif
	endfor
	return hm_tiles;

endfunction

function HumanChessMove( hm_opp )

	var hm_range := OrcArg( "chessmove", 3, 8 );
	if( !BroodPlayers( hm_range ).size() )
		return 0;
	endif
	var hm_pieces := array{ "Rook", "Bishop", "Queen", "Knight" }, hm_n;
	var hm_piece := hm_pieces[RandomInt( 4 ) + 1];
	PrintTextAbove( me, hm_piece + "!" );
	PlaySoundEffect( me, 0x0125 );
	SetOpponent( 0 );	// he stands still: the squares are counted from him
	var hm_tiles := HumanChessTiles( hm_piece, hm_range );
	for( hm_n := OrcArg( "chessmove", 2, 3 ); hm_n >= 1; hm_n := hm_n - 1 )
		HumanShowTiles( hm_tiles, 0x376A, 1109 );
		Sleep( 1 );
		if( me.dead )
			return 1;
		endif
	endfor
	HumanShowTiles( hm_tiles, 0x3709 );
	PlaySoundEffect( me, 0x0208 );
	foreach hm_mob in OrcReached( me.x, me.y, me.z, hm_range, me.realm, 0, 0 )
		foreach hm_tile in hm_tiles
			if( hm_mob.x == hm_tile[1] and hm_mob.y == hm_tile[2] )
				OrcHurt( hm_mob, me, OrcArg( "chessmove", 4, 110 ), OrcArg( "chessmove", 5, 150 ) );
				break;
			endif
		endforeach
	endforeach
	return OrcStandStill( hm_opp, 0 );

endfunction

// ------------------------------------------------------------------------------------------------ the First Wolf
// Man to wolf and back: he howls for 2 seconds, then the body, what he wears, his weapon and CProp Type change. Health and armour stay.
function HumanShift( hm_opp )

	var hm_towolf := ( me.graphic == 400 ), hm_set := "firstwolfman";
	BroodSay( "howls" );
	PlaySoundEffect( me, 0x00E6 );
	SetOpponent( 0 );
	Sleep( 2 );
	if( me.dead )
		return 1;
	endif
	foreach hm_item in ListEquippedItems( me )
		if( hm_item.layer != 21 )
			DestroyItem( hm_item );
		endif
	endforeach
	PlayStationaryEffect( me.x, me.y, me.z, 0x3728, 10, 10, 0, me.realm );
	if( hm_towolf )
		hm_set := "firstwolf";
		me.graphic := 1070;
		me.color := 1109;
		SetObjProperty( me, "Type", "Animal" );
	else
		me.graphic := 400;
		me.color := 33770;
		SetObjProperty( me, "Type", "Human" );
	endif
	EquipFromTemplate( me, hm_set );
	foreach hm_item in ListEquippedItems( me )
		if( hm_item.layer != 21 )
			SetObjProperty( hm_item, "noloot", 1 );
		endif
	endforeach
	if( hm_towolf )
		BroodSay( "is a wolf again" );
		if( BroodHas( "wolfbite" ) )
			var hm_who := BroodRandomPlayer( 10 );
			if( hm_who )
				Start_Script( ":orcs:wolfbite", array{ me, hm_who, OrcArg( "wolfbite", 1, 12 ), OrcArg( "wolfbite", 2, 50 ), OrcArg( "wolfbite", 3, 110 ), OrcArg( "wolfbite", 4, 150 ) } );
			endif
		endif
	else
		BroodSay( "stands up as a man" );
	endif
	return OrcStandStill( hm_opp, 0 );

endfunction
