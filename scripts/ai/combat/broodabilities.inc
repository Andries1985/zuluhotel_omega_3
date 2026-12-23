// broodabilities.inc -- the Broodkin abilities (2026-12-15, Broodkin rework part two).
//
// Included by ai/combat/npcabilities.inc, so every AI on the shared fight and idle loops runs it. A template switches abilities
// on with ONE CProp, Tricks, a comma separated list in lower case, e.g. "CProp Tricks seggs,deathfeeds". 2026-12-17: a word may carry
// numbers behind colons ("sburrow:30:45"), read with OrcArg; the words of the orc clans are in orcabilities.inc:
//
//   eggs           an egg every 20 s, four at most; each hatches two solenhatchling after 10 s (pkg/opt/broodkin egg.src)
//   eggselem       with eggs: every egg and its hatchlings have an element
//   deathfeeds     a Solen or a player who dies within 8 tiles heals her 4% (broodkin:brooddeath, and corpses of players here)
//   raisesdead     every 40 s up to four dead Solen within 10 tiles rise as solenhusk; a carved corpse cannot
//   withering      below half health: players within 5 tiles keep only half of what they are healed
//   turning        changes to fire, cold, lightning or stone every 30 s: hue, spells, own element, and double damage from its opposite
//   cavein lo hi   below half health: three rocks every 8 s (broodkin:cavein), 85 to 115 damage unless it says otherwise
//   burrow lo hi   every 25 s: digs in and bursts up under a player within 10 tiles, 75 to 105 damage unless it says otherwise
//   groundonce     the same once, below half health, under whoever it is fighting
//   gathers        three Anlorzen within 4 tiles for 20 s melt into one Anlorlem
//   voidspread     a Terathan that dies within 8 tiles rises as an Anlorzen, two at most (broodkin:brooddeath)
//   chooses        the Insect Lord's changes at 75, 50 and 25% health
//   rift lo hi     every 25 s a rift that pulls players in and bursts (broodkin:rift), 110 to 150 damage unless it says otherwise
//   noholds        below half health: blessings on players within 8 tiles end in half the time
//   stonegaze      every 40 s: players within 8 tiles who face her turn to stone for 4 s; Free Action does not help
//   shedskin       at 66 and 33% health: effects drop off, heals 10%
//   flood          every 25 s: players within 6 tiles are pushed back 3 tiles and hurt by water
//   sixblades      every 12 s: everyone within 2 tiles is hit, after a 1.5 s warning
//   blooddance     below half health: swings a quarter faster
//   zeal           below half health: swings a third faster and stops casting
//   fearpotion     every 20 s: freezes its target for 2 s; Free Action blocks it
//   shatter        every 15 s: wears the target's shield
//   serpents       at 75, 50 and 25% health: the Serpents of Order and Chaos; it cannot be hurt while one lives
//   balance        a player who does more than half of the damage in 15 s heals it with the next hit
//   judgement      every 25 s: a player's damage comes back by half for 6 s; then the one who hurt it most is struck
//   protector      takes 40% of the damage meant for a Brood Matriarch or the Queen within 8 tiles
//   blessing       every 20 s: rears up for 3 s, then heals every Ophidian within 6 tiles by 8%; one hit of 100 breaks it
//   zenith         every 40 s: after 3 s holy light burns every player more than 4 tiles away
//   callsknight    at half health a Knight-Errant joins it
//   coldblood      1,000 cold damage stops its casting for 10 s, once a minute
//   callsbrood     at 75, 50 and 25% health three broodlings; half damage while one lives
//   hiveheart      Terathans within 12 tiles do 15% more damage; when she dies, 20% less for a minute (broodkin:brooddeath)
//   webs           every 20 s: webs the player furthest away for 8 s (broodkin:web)
//   panics         runs from the Hivebreaker (template bug) when it comes within 8 tiles
//
// Damage rules (half damage, shared damage, judgement ...) are in include/brooddamage.inc, read by ApplyTheDamage for templates
// with CProp BroodHook i1. Runtime values are "#" CProps, never saved. Summoned helpers carry LeaderSerial and go with their leader.

use uo;
use os;
use util;
use npc;
use vitals;
use basic;
use math;

include "include/client";
include "include/attributes";
include "include/random";
include "include/damages";
include "include/dotempmods";
include "include/areas";
include "include/acidwear";
include "ai/main/feud";		// FeudFriend

const BROOD_EGG_OBJTYPE := 0x4000D2;
const BROOD_SIGHT       := 12;

var brood_list   := array{};
var brood_args   := dictionary;		// 2026-12-17: word -> array of the numbers behind its colons
var brood_next   := dictionary;		// ability -> game clock of its next use, for this script start
var brood_health := dictionary;		// withering: player serial -> health last time
var brood_ends   := dictionary;		// noholds: effect key -> when it ends now
var brood_turned := "";			// turning: the element it is now
var brood_fast   := 0;			// blooddance / zeal: done
var brood_own    := 0;			// 2026-12-21 (review): 1 when it has a word of the Broodkin themselves; the two hooks below skip everybody else

function BroodLoad()

	brood_list := array{};
	brood_own := 0;
	// 2026-12-21 (review): the words BroodIdleTick and BroodCombatTick look for; a new one there must be added here too
	var bk_ownwords := array{
		"balance", "blessing", "blooddance", "burrow", "callsbrood", "callsknight", "cavein", "chooses", "coldblood", "deathfeeds",
		"eggs", "fearpotion", "flood", "gathers", "groundonce", "hiveheart", "judgement", "noholds", "panics", "protector", "raisesdead",
		"rift", "serpents", "shatter", "shedskin", "sixblades", "stonegaze", "turning", "webs", "withering", "zeal", "zenith"
	};
	if( GetObjProperty( me, "BroodDug" ) )	// the server stopped while it was under the ground
		EraseObjProperty( me, "BroodDug" );
		me.hidden := 0;
	endif
	var bk_text := GetObjProperty( me, "Tricks" );
	if( !bk_text )
		return 0;
	endif
	// 2026-12-17: "gores:20:3" is the word gores with the numbers 20 and 3
	var bk_parts := SplitWords( CStr( bk_text ), "," );
	foreach bk_part in bk_parts
		var bk_split := SplitWords( bk_part, ":" );
		var bk_word := bk_split[1];
		bk_split.erase( 1 );
		brood_list.append( bk_word );
		brood_args[bk_word] := bk_split;
		if( bk_word in bk_ownwords )
			brood_own := 1;
		endif
	endforeach
	return brood_list.size();

endfunction

function BroodHas( bk_word )

	if( bk_word in brood_list )
		return 1;
	endif
	return 0;

endfunction

// 1 when the ability may be used now; starts its next wait. The first use comes after a third of the wait.
function BroodReady( bk_word, bk_secs )

	var bk_now := ReadGameClock();
	if( !brood_next.exists( bk_word ) )
		brood_next[bk_word] := bk_now + CInt( bk_secs / 3 );
		return 0;
	endif
	if( bk_now < brood_next[bk_word] )
		return 0;
	endif
	brood_next[bk_word] := bk_now + bk_secs;
	return 1;

endfunction

// 2026-12-21 (review): 1 while a started wait still runs. It starts nothing itself: ask it before a search for players, then BroodReady.
function BroodWaits( bk_word )

	if( !brood_next.exists( bk_word ) )
		return 0;
	endif
	return ( ReadGameClock() < brood_next[bk_word] );

endfunction

function BroodPercent()

	var bk_max := GetMaxHp( me );
	if( bk_max < 1 )
		return 100;
	endif
	return GetHp( me ) * 100 / bk_max;

endfunction

// The stage abilities: 1 each time its health first drops under the next mark. Counted in a plain CProp, so a heal or an AI
// restart never repeats a stage.
function BroodStage( bk_prop, bk_marks )

	var bk_stage := CInt( GetObjProperty( me, bk_prop ) );
	if( bk_stage >= bk_marks.size() )
		return 0;
	endif
	if( BroodPercent() > bk_marks[bk_stage + 1] )
		return 0;
	endif
	SetObjProperty( me, bk_prop, bk_stage + 1 );
	return 1;

endfunction

function BroodValidPlayer( bk_who )

	if( !bk_who )
		return 0;
	endif
	if( bk_who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( bk_who.dead or bk_who.cmdlevel or bk_who.hidden or bk_who.concealed )
		return 0;
	endif
	if( IsInSafeArea( bk_who ) )
		return 0;
	endif
	if( FeudFriend( bk_who ) )
		return 0;	// a friend of its side is spared
	endif
	return 1;

endfunction

function BroodPlayers( bk_range )

	var bk_found := array{};
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, bk_range, me.realm )
		if( BroodValidPlayer( bk_mob ) )
			bk_found.append( bk_mob );
		endif
	endforeach
	return bk_found;

endfunction

function BroodRandomPlayer( bk_range )

	var bk_found := BroodPlayers( bk_range );
	if( !bk_found.size() )
		return 0;
	endif
	return bk_found[ RandomInt( bk_found.size() ) + 1 ];

endfunction

// Ability damage: the target's protection against the element counts, armour does not. bk_element is the CProp's first word
// ("Holy", "Water"), or "" for a blow nothing resists.
function BroodHurt( bk_who, bk_amount, bk_element := "" )

	var bk_type := DMGID_NO_RESIST;
	if( bk_element != "" )
		var bk_prot := CInt( GetObjProperty( bk_who, bk_element + "Protection" ) );
		if( bk_prot >= 100 )
			return 0;
		endif
		bk_amount := CInt( bk_amount * ( 100 - bk_prot ) / 100 );
		case( bk_element )
			"Fire":		bk_type := DMGID_FIRE;
			"Air":		bk_type := DMGID_AIR;
			"Earth":	bk_type := DMGID_EARTH;
			"Water":	bk_type := DMGID_WATER;
			"Necro":	bk_type := DMGID_NECRO;
			"Holy":		bk_type := DMGID_HOLY;
		endcase
	endif
	return ApplyTheDamage( bk_who, me, bk_amount, bk_type );

endfunction

// A helper beside it that leaves with it and drops nothing.
function BroodHelper( bk_template, bk_x, bk_y, bk_z )

	var bk_npc := CreateNpcFromTemplate( bk_template, bk_x, bk_y, bk_z, 0, me.realm );
	if( !bk_npc )
		bk_npc := CreateNpcFromTemplate( bk_template, me.x, me.y, me.z, 0, me.realm );
	endif
	if( !bk_npc )
		return 0;
	endif
	SetObjProperty( bk_npc, "LeaderSerial", me.serial );
	SetObjProperty( bk_npc, "noloot", 1 );
	RestartScript( bk_npc );	// its AI reads its ability CProps once, at start: let it see LeaderSerial
	return bk_npc;

endfunction

// Its living helpers of one template (or any of the two given).
function BroodHelpers( bk_template, bk_other := "" )

	var bk_found := array{};
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 20, me.realm )
		if( bk_mob.npctemplate == bk_template or ( bk_other != "" and bk_mob.npctemplate == bk_other ) )
			if( CInt( GetObjProperty( bk_mob, "LeaderSerial" ) ) == me.serial and !bk_mob.dead )
				bk_found.append( bk_mob );
			endif
		endif
	endforeach
	return bk_found;

endfunction

// The same for helpers its fight hangs on (a wolf that keeps her alive). 2026-12-22 (review): once seen they are known by serial, however far
// away they are led, and come back to it; one more than 20 tiles away used to count as dead.
function BroodKept( bk_template, bk_other := "" )

	var bk_prop := "#Kept" + bk_template, bk_known := GetObjProperty( me, "#Kept" + bk_template );
	var bk_found := BroodHelpers( bk_template, bk_other ), bk_serials := array{};
	foreach bk_mob in bk_found
		bk_serials.append( CInt( bk_mob.serial ) );
	endforeach
	if( TypeOf( bk_known ) == "Array" )
		foreach bk_serial in bk_known
			var bk_far := SystemFindObjectBySerial( bk_serial );
			if( bk_far and !( bk_serial in bk_serials ) )
				if( !bk_far.dead and CInt( GetObjProperty( bk_far, "LeaderSerial" ) ) == me.serial )
					bk_found.append( bk_far );
					bk_serials.append( bk_serial );
				endif
			endif
		endforeach
	endif
	foreach bk_mob in bk_found
		BroodFetch( bk_mob );
	endforeach
	SetObjProperty( me, bk_prop, bk_serials );
	return bk_found;

endfunction

// More than 14 tiles away or in another realm: back beside it, and at its target.
function BroodFetch( bk_mob, bk_opp := 0 )

	if( bk_mob.realm == me.realm and Distance( me, bk_mob ) <= 14 )
		return 0;
	endif
	MoveObjectToLocation( bk_mob, me.x, me.y, me.z, me.realm, MOVEOBJECT_FORCELOCATION );
	if( !bk_opp )
		bk_opp := me.opponent;
	endif
	if( bk_opp )
		SetObjProperty( bk_mob, "#NewTarget", array{ bk_opp.serial, ReadGameClock() + 4 } );
	endif
	return 1;

endfunction

function BroodSay( bk_text )

	PrintTextAbove( me, "*" + me.name + " " + bk_text + "*" );

endfunction

// ------------------------------------------------------------------------------------------------ the hooks
function BroodIdleTick()

	if( !brood_own )
		return 0;	// 2026-12-21 (review): none of its words are in here
	endif
	if( BroodHas( "panics" ) )
		BroodPanic();
	endif
	if( BroodHas( "gathers" ) )
		BroodGather();
	endif
	if( BroodHas( "hiveheart" ) )
		BroodHiveHeart();
	endif
	if( BroodHas( "protector" ) )
		BroodProtect();
	endif
	return 1;

endfunction

function BroodCombatTick( bk_opponent )

	if( !brood_own )
		return 0;	// 2026-12-21 (review): none of its words are in here
	endif
	BroodIdleTick();
	if( me.hidden or me.dead )
		return 0;
	endif

	// always on
	if( BroodHas( "deathfeeds" ) )
		BroodPlayerCorpses();
	endif
	if( BroodHas( "serpents" ) )
		BroodSerpents();
	endif
	if( BroodHas( "callsbrood" ) )
		BroodCallsBrood();
	endif
	if( BroodHas( "chooses" ) )
		BroodChooses();
	endif
	if( BroodHas( "shedskin" ) )
		BroodShedSkin();
	endif
	if( BroodHas( "coldblood" ) )
		BroodColdBlood();
	endif
	if( BroodHas( "balance" ) )
		BroodBalance();
	endif
	if( BroodHas( "callsknight" ) )
		if( BroodStage( "KnightStage", array{ 50 } ) )
			BroodSay( "calls her protector" );
			BroodHelper( "ophidianknighterrant", me.x + 1, me.y, me.z );
		endif
	endif
	if( BroodPercent() <= 50 )
		if( BroodHas( "blooddance" ) )
			BroodFaster( 25, OrcWords( "Dance", "dances in her own blood" ) );	// 2026-12-17: CProp SayDance
		endif
		if( BroodHas( "zeal" ) )
			BroodFaster( 33, "is seized by zeal" );
			SetObjProperty( me, "#lastbreath", ReadGameClock() + 10 );	// the spell AI waits for this clock: no more casting
			SetObjProperty( me, "#NoCasting", ReadGameClock() + 10 );	// nor healing itself (spellcombatevent.inc)
		endif
		if( BroodHas( "withering" ) )
			BroodWithering();
		endif
		if( BroodHas( "noholds" ) )
			BroodNoHolds();
		endif
	elseif( brood_health.size() )
		brood_health := dictionary;	// withering starts afresh when she was healed above half
	endif

	if( !bk_opponent )
		return 1;
	endif

	// timed, one a turn at most: each may hold the AI for a moment
	if( BroodHas( "eggs" ) )
		if( BroodReady( "eggs", 20 ) )
			return BroodEgg();
		endif
	endif
	if( BroodHas( "raisesdead" ) )
		if( BroodReady( "raisesdead", 40 ) )
			return BroodRaiseDead();
		endif
	endif
	if( BroodHas( "turning" ) )
		if( BroodReady( "turning", 30 ) )
			return BroodTurn();
		endif
	endif
	if( BroodHas( "cavein" ) )
		if( BroodPercent() <= 50 )
			if( BroodReady( "cavein", 8 ) )
				return BroodCaveIn();
			endif
		endif
	endif
	if( BroodHas( "burrow" ) )
		if( BroodReady( "burrow", 25 ) )
			return BroodBurrow( BroodRandomPlayer( 10 ) );
		endif
	endif
	if( BroodHas( "groundonce" ) )
		if( BroodStage( "GroundStage", array{ 50 } ) )
			return BroodBurrow( bk_opponent );
		endif
	endif
	if( BroodHas( "rift" ) )
		if( BroodReady( "rift", 25 ) )
			return BroodRift();
		endif
	endif
	if( BroodHas( "stonegaze" ) )
		if( BroodReady( "stonegaze", 40 ) )
			return BroodStoneGaze();
		endif
	endif
	if( BroodHas( "flood" ) )
		if( BroodReady( "flood", 25 ) )
			return BroodFlood();
		endif
	endif
	if( BroodHas( "sixblades" ) )
		if( Distance( me, bk_opponent ) <= 2 )
			if( BroodReady( "sixblades", 12 ) )
				return BroodSixBlades();
			endif
		endif
	endif
	if( BroodHas( "fearpotion" ) )
		if( Distance( me, bk_opponent ) >= 3 )
			if( BroodReady( "fearpotion", 20 ) )
				return BroodFear( bk_opponent );
			endif
		endif
	endif
	if( BroodHas( "shatter" ) )
		if( Distance( me, bk_opponent ) >= 3 )
			if( BroodReady( "shatter", 15 ) )
				return BroodShatter( bk_opponent );
			endif
		endif
	endif
	if( BroodHas( "judgement" ) )
		if( BroodReady( "judgement", 25 ) )
			return BroodJudge();
		endif
		BroodSentence();
	endif
	if( BroodHas( "blessing" ) )
		if( BroodReady( "blessing", 20 ) )
			return BroodBlessing();
		endif
	endif
	if( BroodHas( "zenith" ) )
		if( BroodReady( "zenith", 40 ) )
			return BroodZenith();
		endif
	endif
	if( BroodHas( "webs" ) )
		if( BroodReady( "webs", 20 ) )
			return BroodWeb();
		endif
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Solen
function BroodEgg()

	var bk_mine := 0;
	foreach bk_item in ListItemsNearLocationOfType( me.x, me.y, me.z, 15, BROOD_EGG_OBJTYPE, me.realm )
		if( CInt( GetObjProperty( bk_item, "EggQueen" ) ) == me.serial )
			bk_mine := bk_mine + 1;
		endif
	endforeach
	if( bk_mine >= 4 )
		return 0;
	endif
	var bk_egg := CreateItemAtLocation( me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z, BROOD_EGG_OBJTYPE, 1, me.realm );
	if( !bk_egg )
		return 0;
	endif
	bk_egg.name := "a Solen egg";	// 2026-12-15: the picture puts "an" before the itemdesc name
	SetObjProperty( bk_egg, "EggQueen", me.serial );
	if( BroodHas( "eggselem" ) )
		case( RandomInt( 4 ) )
			0:	SetObjProperty( bk_egg, "EggElement", "Fire" );		bk_egg.color := 3015;
			1:	SetObjProperty( bk_egg, "EggElement", "Water" );	bk_egg.color := 3024;
			2:	SetObjProperty( bk_egg, "EggElement", "Air" );		bk_egg.color := 1346;
			3:	SetObjProperty( bk_egg, "EggElement", "Earth" );	bk_egg.color := 1134;
		endcase
	endif
	BroodSay( "lays an egg" );
	return 1;

endfunction

// Players leave no Broodkin corpse script behind, so she looks for their fresh corpses herself.
function BroodPlayerCorpses()

	foreach bk_item in ListItemsNearLocation( me.x, me.y, me.z, 8, me.realm )
		if( bk_item.isA( POLCLASS_CORPSE ) )
			if( !GetObjProperty( bk_item, "npctemplate" ) and !GetObjProperty( bk_item, "#BroodFed" ) )
				SetObjProperty( bk_item, "#BroodFed", 1 );
				HealDamage( me, CInt( GetMaxHp( me ) * 4 / 100 ) );
				BroodSay( "feeds on the dead" );
			endif
		endif
	endforeach

endfunction

function BroodRaiseDead()

	var bk_raised := 0;
	foreach bk_item in ListItemsNearLocation( me.x, me.y, me.z, 10, me.realm )
		if( bk_raised < 4 and bk_item.isA( POLCLASS_CORPSE ) )
			var bk_side := CStr( GetObjProperty( bk_item, "Feud" ) );
			if( bk_side == "redsolen" or bk_side == "blacksolen" )
				if( !GetObjProperty( bk_item, "cut" ) and !GetObjProperty( bk_item, "#BroodRaised" ) )
					SetObjProperty( bk_item, "#BroodRaised", 1 );	// the corpse and its loot stay
					if( BroodHelper( "solenhusk", bk_item.x, bk_item.y, bk_item.z ) )
						bk_raised := bk_raised + 1;
					endif
				endif
			endif
		endif
	endforeach
	if( bk_raised )
		BroodSay( "calls the dead back to work" );
	endif
	return bk_raised;

endfunction

function BroodWithering()

	foreach bk_mob in BroodPlayers( 5 )
		var bk_now := GetHp( bk_mob );
		if( brood_health.exists( bk_mob.serial ) )
			var bk_gain := bk_now - brood_health[bk_mob.serial];
			if( bk_gain > 5 )	// more than regeneration: a heal
				SetHp( bk_mob, bk_now - CInt( bk_gain / 2 ) );
				bk_now := GetHp( bk_mob );
				PrintTextAbovePrivate( bk_mob, "Your healing withers!", bk_mob );
			endif
		else
			PrintTextAbovePrivate( bk_mob, "Wounds close slowly this near to her.", bk_mob );
		endif
		brood_health[bk_mob.serial] := bk_now;
	endforeach
	// whoever steps out of reach starts fresh next time
	foreach bk_serial in ( brood_health.keys() )
		var bk_away := SystemFindObjectBySerial( bk_serial );
		if( !bk_away or Distance( me, bk_away ) > 5 )
			brood_health.erase( bk_serial );
		endif
	endforeach

endfunction

function BroodTurn()

	var bk_kinds := array{ "Fire", "Water", "Air", "Earth" };
	var bk_kind := bk_kinds[ RandomInt( 4 ) + 1 ];
	if( bk_kind == brood_turned )
		bk_kind := bk_kinds[ ( ( bk_kind in bk_kinds ) % 4 ) + 1 ];
	endif
	// its own protections, read once and saved: after a restart the changed ones would be taken for its own
	var brood_base := GetObjProperty( me, "TurnBase" );
	if( TypeOf( brood_base ) != "Dictionary" )
		brood_base := dictionary;
		foreach bk_word in bk_kinds
			brood_base[bk_word] := CInt( GetObjProperty( me, bk_word + "Protection" ) );
		endforeach
		SetObjProperty( me, "TurnBase", brood_base );
	endif
	foreach bk_word in bk_kinds
		SetObjProperty( me, bk_word + "Protection", brood_base[bk_word] );
	endforeach
	brood_turned := bk_kind;
	SetObjProperty( me, bk_kind + "Protection", 150 );
	case( bk_kind )
		"Fire":		SetObjProperty( me, "WaterProtection", -100 );
				SetObjProperty( me, "CustomSpells", array{ "flamestrike", "risingfire", "fireball" } );
				me.color := 3015;
				BroodSay( "bursts into flame" );
		"Water":	SetObjProperty( me, "FireProtection", -100 );
				SetObjProperty( me, "CustomSpells", array{ "icestrike", "massicestrike" } );
				me.color := 3024;
				BroodSay( "freezes over" );
		"Air":		SetObjProperty( me, "EarthProtection", -100 );
				SetObjProperty( me, "CustomSpells", array{ "lightning", "calllightning", "masscalllightning" } );
				me.color := 1346;
				BroodSay( "crackles with lightning" );
		"Earth":	SetObjProperty( me, "AirProtection", -100 );
				SetObjProperty( me, "CustomSpells", array{ "shiftingearth", "massshiftingearth" } );
				me.color := 1134;
				BroodSay( "turns to stone" );
	endcase
	return 1;

endfunction

function BroodCaveIn()

	var bk_near := BroodPlayers( BROOD_SIGHT );
	if( !bk_near.size() )
		return 0;
	endif
	var bk_spots := array{};
	var bk_n;
	for( bk_n := 1; bk_n <= 3; bk_n := bk_n + 1 )
		var bk_mob := bk_near[ RandomInt( bk_near.size() ) + 1 ];
		if( bk_n == 1 )
			bk_spots.append( array{ bk_mob.x, bk_mob.y, bk_mob.z } );
		else
			bk_spots.append( array{ bk_mob.x + RandomInt( 5 ) - 2, bk_mob.y + RandomInt( 5 ) - 2, bk_mob.z } );
		endif
	endfor
	// 2026-12-17: its own damage and words (CProps SayCave, CaveMark, CaveHue)
	BroodSay( OrcWords( "Cave", "shakes the tunnel" ) );
	var bk_mark := GetObjProperty( me, "CaveMark" );
	if( !bk_mark )
		bk_mark := "rocks creak above";
	endif
	Start_Script( ":broodkin:cavein", array{ me, bk_spots, me.realm, OrcArg( "cavein", 1, 85 ), OrcArg( "cavein", 2, 115 ), bk_mark, 0x1363, CInt( GetObjProperty( me, "CaveHue" ) ) } );
	return 1;

endfunction

// Burrow and Goes to ground: gone for 2 seconds, cracks under the target, and up a second later.
function BroodBurrow( bk_target )

	if( !bk_target )
		return 0;
	endif
	if( me.paralyzed or me.frozen )
		return 0;
	endif
	// 2026-12-17: dust and cracks where it sinks, a trail of dust on its way, a burst where it comes up (CProps SayDig, DigHue)
	var bk_hue := CInt( GetObjProperty( me, "DigHue" ) );
	BroodSay( OrcWords( "Dig", "digs into the ground" ) );
	PlaySoundEffect( me, SFX_SPELL_EARTHQUAKE );
	var bk_hole := CreateItemAtLocation( me.x, me.y, me.z, 0x4000D4, 1, me.realm );	// goes by itself (crack.src)
	if( bk_hole and bk_hue )
		bk_hole.color := bk_hue;
	endif
	PlayStationaryEffectEx( me.x, me.y, me.z, me.realm, 0x3728, 10, 15, bk_hue );
	SetObjProperty( me, "BroodDug", 1 );
	me.hidden := 1;
	var bk_n;
	for( bk_n := 1; bk_n <= 5; bk_n := bk_n + 1 )
		Sleepms( 400 );
		if( bk_target )
			PlayStationaryEffectEx( me.x + CInt( ( bk_target.x - me.x ) * bk_n / 5 ), me.y + CInt( ( bk_target.y - me.y ) * bk_n / 5 ), bk_target.z, me.realm, 0x3728, 10, 10, bk_hue );
		endif
	endfor
	var bk_x := me.x, bk_y := me.y, bk_z := me.z;
	if( bk_target )
		if( !bk_target.dead and bk_target.realm == me.realm and Distance( me, bk_target ) <= 15 and !IsInSafeArea( bk_target ) )
			bk_x := bk_target.x;
			bk_y := bk_target.y;
			bk_z := bk_target.z;
		endif
	endif
	var bk_crack := CreateItemAtLocation( bk_x, bk_y, bk_z, 0x4000D4, 1, me.realm );
	if( bk_crack )
		if( bk_hue )
			bk_crack.color := bk_hue;
		endif
		PrintTextAbove( bk_crack, "*the ground cracks!*" );
	endif
	Sleep( 1 );
	MoveObjectToLocation( me, bk_x, bk_y, bk_z, me.realm, MOVEOBJECT_FORCELOCATION );
	me.hidden := 0;
	EraseObjProperty( me, "BroodDug" );
	if( bk_crack )
		DestroyItem( bk_crack );
	endif
	PlayStationaryEffectEx( me.x, me.y, me.z, me.realm, 0x3728, 10, 20, bk_hue );
	PlayStationaryEffect( me.x, me.y, me.z, FX_SPELL_EXPLOSION, 10, 10, 0, me.realm );
	PlaySoundEffect( me, SFX_SPELL_EXPLOSION );
	var bk_low := OrcArg( "burrow", 1, 75 );
	foreach bk_mob in BroodPlayers( 1 )
		BroodHurt( bk_mob, RandomInt( OrcArg( "burrow", 2, 105 ) - bk_low + 1 ) + bk_low );
	endforeach
	return 1;

endfunction

// Any Solen near the Hivebreaker runs from it.
function BroodPanic()

	var bk_now := ReadGameClock();
	if( brood_next.exists( "panics" ) )
		if( bk_now < brood_next["panics"] )
			return 0;
		endif
	endif
	brood_next["panics"] := bk_now + 3;
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 8, me.realm )
		if( bk_mob.npctemplate == "bug" and !bk_mob.dead )
			if( me.frozen or me.paralyzed )
				return 0;
			endif
			BroodSay( "flees from the Hivebreaker" );
			var bk_steps := 0;
			while( bk_steps < 6 )
				RunAwayFrom( bk_mob );
				Sleepms( GetNpcMoveDelay( me ) + 50 );
				bk_steps := bk_steps + 1;
			endwhile
			return 1;
		endif
	endforeach
	return 0;

endfunction

// ------------------------------------------------------------------------------------------------ the Terathans
function BroodGather()

	if( me.hidden )
		return 0;
	endif
	var bk_now := ReadGameClock();
	if( brood_next.exists( "gathers" ) )
		if( bk_now < brood_next["gathers"] )
			return 0;
		endif
	endif
	brood_next["gathers"] := bk_now + 4;

	var bk_group := array{};
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 4, me.realm )
		if( bk_mob.npctemplate == "anlorzen" and bk_mob.serial != me.serial and !bk_mob.dead )
			if( bk_mob.serial < me.serial )
				return 0;	// the lowest serial of the group leads, so only one of them counts
			endif
			bk_group.append( bk_mob );
		endif
	endforeach
	if( bk_group.size() < 2 )
		EraseObjProperty( me, "#GatherSince" );
		return 0;
	endif
	var bk_since := CInt( GetObjProperty( me, "#GatherSince" ) );
	if( !bk_since )
		SetObjProperty( me, "#GatherSince", bk_now );
		BroodSay( "reaches for its kin" );
		return 0;
	endif
	if( bk_now - bk_since < 20 )
		return 0;
	endif
	var bk_lem := CreateNpcFromTemplate( "anlorlem", me.x, me.y, me.z, 0, me.realm );
	if( !bk_lem )
		return 0;
	endif
	PrintTextAbove( bk_lem, "*three become one*" );
	PlaySoundEffect( bk_lem, SFX_SPELL_EXPLOSION );
	BroodSwallow( bk_group[1] );
	BroodSwallow( bk_group[2] );
	BroodSwallow( me );
	return 1;

endfunction

// Gone without a corpse or loot.
function BroodSwallow( bk_mob )

	SetObjProperty( bk_mob, "noloot", 1 );
	SetObjProperty( bk_mob, "nocorpse", 1 );
	SetObjProperty( bk_mob, "#Swallowed", 1 );	// broodkin:brooddeath ignores it
	bk_mob.kill();

endfunction

function BroodHiveHeart()

	var bk_now := ReadGameClock();
	if( brood_next.exists( "hiveheart" ) )
		if( bk_now < brood_next["hiveheart"] )
			return 0;
		endif
	endif
	brood_next["hiveheart"] := bk_now + 5;
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 12, me.realm )
		if( GetObjProperty( bk_mob, "Feud" ) == "terathan" and bk_mob.serial != me.serial )
			SetObjProperty( bk_mob, "#HiveHit", 115 );	// apart from #BroodHit, which the Insect Lord earns
			SetObjProperty( bk_mob, "#HiveHitUntil", bk_now + 10 );
		endif
	endforeach
	return 1;

endfunction

function BroodCallsBrood()

	if( BroodStage( "BroodStage", array{ 75, 50, 25 } ) )
		BroodSay( "calls the brood" );
		var bk_n;
		for( bk_n := 1; bk_n <= 3; bk_n := bk_n + 1 )
			BroodHelper( "terathanbroodling", me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z );
		endfor
	endif
	if( !CInt( GetObjProperty( me, "BroodStage" ) ) )
		return 0;
	endif
	var bk_brood := BroodHelpers( "terathanbroodling" );
	if( bk_brood.size() )
		SetObjProperty( me, "#BroodTake", 50 );
	elseif( GetObjProperty( me, "#BroodTake" ) )
		EraseObjProperty( me, "#BroodTake" );
		BroodSay( "stands alone" );
	endif
	return 1;

endfunction

function BroodWeb()

	var bk_far := 0, bk_dist := 1;
	foreach bk_mob in BroodPlayers( BROOD_SIGHT )
		if( Distance( me, bk_mob ) > bk_dist )
			if( CanMod( bk_mob, "p" ) and CheckLineOfSight( me, bk_mob ) )
				bk_far := bk_mob;
				bk_dist := Distance( me, bk_mob );
			endif
		endif
	endforeach
	if( !bk_far )
		return 0;
	endif
	var bk_web := CreateItemAtLocation( bk_far.x, bk_far.y, bk_far.z, 0x4000D3, 1, me.realm );
	if( !bk_web )
		return 0;
	endif
	SetObjProperty( bk_web, "WebVictim", bk_far.serial );
	SetObjProperty( bk_web, "WebHealth", 150 );
	BroodSay( "wraps " + bk_far.name + " in silk" );
	SendSysMessage( bk_far, "You are wrapped in silk! Someone else can cut you out.", FONT_BOLD, 3871 );
	DoTempMod( bk_far, "p", 1, 8 );
	return 1;

endfunction

function BroodChooses()

	if( !BroodStage( "ChoiceStage", array{ 75, 50, 25 } ) )
		return 0;
	endif
	var bk_near := array{};
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 8, me.realm )
		if( GetObjProperty( bk_mob, "Feud" ) == "terathan" and bk_mob.serial != me.serial and !bk_mob.dead )
			bk_near.append( bk_mob );
		endif
	endforeach
	PlaySoundEffect( me, SFX_SPELL_EXPLOSION );
	if( GetObjProperty( me, "#PlayerDied" ) )
		EraseObjProperty( me, "#PlayerDied" );
		var bk_power := CInt( GetObjProperty( me, "#BroodHit" ) );
		if( !bk_power )
			bk_power := 100;
		endif
		SetObjProperty( me, "#BroodHit", bk_power + 20 );
		SetObjProperty( me, "#BroodHitUntil", ReadGameClock() + 86400 );
		me.color := 1194;
		BroodSay( "has tasted death, and grows stronger" );
	elseif( bk_near.size() >= 2 )
		me.color := 3051;
		BroodSay( "draws the hive into itself" );
		foreach bk_mob in bk_near
			BroodSwallow( bk_mob );
			HealDamage( me, CInt( GetMaxHp( me ) / 20 ) );
		endforeach
	else
		me.color := 1109;
		me.ar_mod := me.ar_mod + 100;
		BroodSay( "hardens its shell" );
	endif
	return 1;

endfunction

function BroodRift()

	var bk_mob := BroodRandomPlayer( BROOD_SIGHT );
	if( !bk_mob )
		return 0;
	endif
	BroodSay( OrcWords( "Rift", "tears the world open" ) );	// 2026-12-22: its own words and damage
	Start_Script( ":broodkin:rift", array{ me, bk_mob.x, bk_mob.y, bk_mob.z, me.realm, OrcArg( "rift", 1, 110 ), OrcArg( "rift", 2, 150 ) } );
	return 1;

endfunction

// Blessings (positive timed effects) near it end halfway. The entries are those of include/dotempmods.inc: { stat, amount, end, liche }.
function BroodNoHolds()

	var bk_now := ReadGameClock();
	foreach bk_mob in BroodPlayers( 8 )
		Set_Critical( 1 );
		var bk_mods := GetObjProperty( bk_mob, "#mods" );
		if( TypeOf( bk_mods ) == "Array" )
			var bk_keep := array{}, bk_ended := 0;
			foreach bk_mod in bk_mods
				var bk_gone := 0;
				if( CInt( bk_mod[2] ) > 0 and !bk_mod[4] and ( CStr( bk_mod[1] ) in array{ "str", "dex", "int", "all", "ebless", "ar" } ) )
					var bk_key := CStr( bk_mob.serial ) + bk_mod[1] + bk_mod[3];
					if( !brood_ends.exists( bk_key ) )
						brood_ends[bk_key] := bk_now + CInt( ( CInt( bk_mod[3] ) - bk_now ) / 2 );
					endif
					if( bk_now >= brood_ends[bk_key] )
						UndoTheMod( bk_mob, bk_mod[1], bk_mod[2] );
						brood_ends.erase( bk_key );
						bk_gone := 1;
						bk_ended := 1;
					endif
				endif
				if( !bk_gone )
					bk_keep.append( bk_mod );
				endif
			endforeach
			if( bk_ended )
				if( bk_keep.size() )
					SetObjProperty( bk_mob, "#mods", bk_keep );
				else
					EraseObjProperty( bk_mob, "#mods" );
				endif
				PrintTextAbovePrivate( bk_mob, "A blessing slips away from you.", bk_mob );
			endif
		endif
		Set_Critical( 0 );
	endforeach

endfunction

// ------------------------------------------------------------------------------------------------ the Ophidians
function BroodSerpents()

	if( BroodStage( "SerpentStage", array{ 75, 50, 25 } ) )
		BroodSay( "calls the Serpents of Order and Chaos" );
		BroodHelper( "serpentoforder", me.x - 1, me.y, me.z );
		BroodHelper( "serpentofchaos", me.x + 1, me.y, me.z );
		SetObjProperty( me, "#BroodTake", 0 );
		SetObjProperty( me, "SerpentsOut", 1 );
		EraseObjProperty( me, "#SerpentAlone" );
		return 1;
	endif
	if( !GetObjProperty( me, "SerpentsOut" ) )
		return 0;
	endif
	SetObjProperty( me, "#BroodTake", 0 );
	var bk_out := BroodKept( "serpentoforder", "serpentofchaos" );	// 2026-12-22 (review)
	if( !bk_out.size() )
		EraseObjProperty( me, "#BroodTake" );
		EraseObjProperty( me, "SerpentsOut" );
		EraseObjProperty( me, "#SerpentAlone" );
		BroodSay( "has lost the balance" );
	elseif( bk_out.size() == 1 )
		var bk_since := CInt( GetObjProperty( me, "#SerpentAlone" ) );
		if( !bk_since )
			SetObjProperty( me, "#SerpentAlone", ReadGameClock() );
			BroodSay( "will restore the balance" );
		elseif( ReadGameClock() - bk_since >= 10 )
			EraseObjProperty( me, "#SerpentAlone" );
			var bk_alive := bk_out[1];
			if( bk_alive.npctemplate == "serpentoforder" )
				BroodHelper( "serpentofchaos", me.x, me.y + 1, me.z );
			else
				BroodHelper( "serpentoforder", me.x, me.y + 1, me.z );
			endif
		endif
	else
		EraseObjProperty( me, "#SerpentAlone" );
	endif
	return 1;

endfunction

// Every 15 seconds: did one player do more than half of the damage? The tally is kept by brooddamage.inc.
function BroodBalance()

	if( !BroodReady( "balance", 15 ) )
		return 0;
	endif
	var bk_top := BroodTopOfTally();
	EraseObjProperty( me, "#BroodTally" );
	if( !bk_top )
		return 0;
	endif
	if( bk_top.total >= 300 and bk_top.amount * 2 > bk_top.total )
		SetObjProperty( me, "#BroodHealFrom", bk_top.serial );
		BroodSay( "weighs your deeds, and finds one of you too heavy" );
	endif
	return 1;

endfunction

// The player with the most damage in the tally: struct{ serial, amount, total }, or 0.
function BroodTopOfTally()

	var bk_tally := GetObjProperty( me, "#BroodTally" );
	if( TypeOf( bk_tally ) != "Dictionary" )
		return 0;
	endif
	var bk_top := struct{ "serial" := 0, "amount" := 0, "total" := 0 };
	foreach bk_serial in ( bk_tally.keys() )
		var bk_amount := CInt( bk_tally[bk_serial] );
		bk_top.total := bk_top.total + bk_amount;
		if( bk_amount > bk_top.amount )
			bk_top.amount := bk_amount;
			bk_top.serial := CInt( bk_serial );
		endif
	endforeach
	if( !bk_top.serial )
		return 0;
	endif
	return bk_top;

endfunction

function BroodJudge()

	var bk_mob := BroodRandomPlayer( BROOD_SIGHT );
	if( !bk_mob )
		return 0;
	endif
	EraseObjProperty( me, "#BroodTally" );
	SetObjProperty( me, "#Judged", array{ bk_mob.serial, ReadGameClock() + 6 } );
	SetObjProperty( me, "#Sentence", ReadGameClock() + 6 );
	BroodSay( "judges " + bk_mob.name );
	PrintTextAbove( bk_mob, "*the scales of judgement hang over " + bk_mob.name + "*" );
	SendSysMessage( bk_mob, "You are being judged: for 6 seconds, half the damage you do to him comes back to you.", FONT_BOLD, 3871 );
	return 1;

endfunction

function BroodSentence()

	var bk_when := CInt( GetObjProperty( me, "#Sentence" ) );
	if( !bk_when or ReadGameClock() < bk_when )
		return 0;
	endif
	EraseObjProperty( me, "#Sentence" );
	EraseObjProperty( me, "#Judged" );
	var bk_top := BroodTopOfTally();
	EraseObjProperty( me, "#BroodTally" );
	if( !bk_top )
		return 0;
	endif
	var bk_mob := SystemFindObjectBySerial( bk_top.serial );
	if( !BroodValidPlayer( bk_mob ) )
		return 0;
	endif
	if( Distance( me, bk_mob ) > 15 or bk_mob.realm != me.realm )
		return 0;
	endif
	BroodSay( "passes sentence on " + bk_mob.name );
	PlayLightningBoltEffect( bk_mob );
	PlaySoundEffect( bk_mob, SFX_SPELL_DIVINE_FURY );
	BroodHurt( bk_mob, RandomInt( 41 ) + 100, "Holy" );
	return 1;

endfunction

// The Knight-Errant shields a Brood Matriarch or the Queen within 8 tiles: brooddamage.inc hands it 40% of her damage.
function BroodProtect()

	var bk_now := ReadGameClock();
	if( brood_next.exists( "protector" ) )
		if( bk_now < brood_next["protector"] )
			return 0;
		endif
	endif
	brood_next["protector"] := bk_now + 2;
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 8, me.realm )
		if( bk_mob.npctemplate == "ophidianqueen" or bk_mob.npctemplate == "ophidianmatriarch" )
			SetObjProperty( bk_mob, "#BroodGuard", array{ me.serial, bk_now + 5 } );
		endif
	endforeach
	return 1;

endfunction

function BroodBlessing()

	SetObjProperty( me, "#BroodMaxHit", 0 );
	BroodSay( "rears up to bless her brood" );
	var bk_n;
	for( bk_n := 1; bk_n <= 6; bk_n := bk_n + 1 )
		Sleepms( 500 );
		if( CInt( GetObjProperty( me, "#BroodMaxHit" ) ) >= 100 )
			EraseObjProperty( me, "#BroodMaxHit" );
			BroodSay( "is struck down from her prayer" );
			return 0;
		endif
	endfor
	EraseObjProperty( me, "#BroodMaxHit" );
	foreach bk_mob in ListMobilesNearLocation( me.x, me.y, me.z, 6, me.realm )
		if( GetObjProperty( bk_mob, "Feud" ) == "ophidian" and !bk_mob.dead )
			HealDamage( bk_mob, CInt( GetMaxHp( bk_mob ) * 8 / 100 ) );
			PlayObjectCenteredEffect( bk_mob, FX_SPELL_HOLY_BOLT, 10, 10 );
		endif
	endforeach
	return 1;

endfunction

function BroodZenith()

	BroodSay( "lifts the Scion's Zenith! Run to her!" );
	PlayObjectCenteredEffect( me, FX_SPELL_HOLY_BOLT, 10, 30 );
	Sleep( 3 );
	if( me.dead )
		return 0;
	endif
	PlaySoundEffect( me, SFX_SPELL_HOLY_BOLT );
	foreach bk_mob in BroodPlayers( 15 )
		if( Distance( me, bk_mob ) > 4 )
			PlayObjectCenteredEffect( bk_mob, FX_SPELL_HOLY_BOLT, 10, 10 );
			BroodHurt( bk_mob, RandomInt( 41 ) + 110, "Holy" );
		endif
	endforeach
	return 1;

endfunction

// The cold damage she has taken is counted by brooddamage.inc.
function BroodColdBlood()

	if( ReadGameClock() < CInt( GetObjProperty( me, "#ColdUntil" ) ) )
		SetObjProperty( me, "#lastbreath", ReadGameClock() + 2 );	// the spell AI waits for this clock
		SetObjProperty( me, "#NoCasting", ReadGameClock() + 2 );
		return 1;
	endif
	if( CInt( GetObjProperty( me, "#BroodCold" ) ) < 1000 )
		return 0;
	endif
	EraseObjProperty( me, "#BroodCold" );
	if( ReadGameClock() < CInt( GetObjProperty( me, "#ColdNext" ) ) )
		return 0;
	endif
	SetObjProperty( me, "#ColdNext", ReadGameClock() + 60 );
	SetObjProperty( me, "#ColdUntil", ReadGameClock() + 10 );
	BroodSay( "grows sluggish with cold" );
	return 1;

endfunction

function BroodFaster( bk_percent, bk_text )

	if( brood_fast )
		return 0;
	endif
	// not me.weapon: of somebody unarmed that is the one pair of fists the whole server shares
	var bk_weapon := GetEquipmentByLayer( me, 1 );
	if( !bk_weapon )
		bk_weapon := GetEquipmentByLayer( me, 2 );
	endif
	if( !bk_weapon )
		return 0;
	endif
	brood_fast := 1;
	if( GetObjProperty( bk_weapon, "BroodFast" ) )
		return 0;	// done before an AI or server restart (the speed bonus is saved with the weapon, so this is too)
	endif
	SetObjProperty( bk_weapon, "BroodFast", 1 );
	bk_weapon.speed_mod := CInt( bk_weapon.speed_mod ) + CInt( CInt( bk_weapon.speed ) * bk_percent / 100 );
	BroodSay( bk_text );
	return 1;

endfunction

function BroodFear( bk_target )

	if( !BroodValidPlayer( bk_target ) )
		return 0;
	endif
	if( !CheckLineOfSight( me, bk_target ) )
		return 0;
	endif
	// 2026-12-22: CProp SayFear, its own words (coils, venom, a grab): no bottle flies then.
	var bk_own := GetObjProperty( me, "SayFear" );
	if( !bk_own )
		PlayMovingEffectXYZ( me.x, me.y, me.z + 15, bk_target.x, bk_target.y, bk_target.z, 0x0F0C, 8, 0, 0, me.realm );
	endif
	BroodSay( OrcWords( "Fear", "throws a potion of fear" ) );
	if( GetObjProperty( bk_target, "FreeAction" ) )
		return 0;
	endif
	if( !CanMod( bk_target, "p" ) )
		return 0;
	endif
	var bk_text := "You are frozen with fear!";
	if( bk_own )
		bk_text := "You are held fast!";
	endif
	PrintTextAbovePrivate( bk_target, bk_text, bk_target );
	DoTempMod( bk_target, "p", 1, 2 );
	return 1;

endfunction

function BroodShatter( bk_target )

	if( !BroodValidPlayer( bk_target ) )
		return 0;
	endif
	var bk_shield := AcidShield( bk_target );
	if( !bk_shield )
		return 0;
	endif
	if( !CheckLineOfSight( me, bk_target ) )
		return 0;
	endif
	PlayMovingEffectXYZ( me.x, me.y, me.z + 15, bk_target.x, bk_target.y, bk_target.z, 0x0F0E, 8, 0, 0, me.realm );
	PlaySoundEffect( bk_target, 0x003F );
	BroodSay( "throws a shattering potion" );
	if( CInt( bk_shield.hp ) > 7 )
		bk_shield.hp := CInt( bk_shield.hp ) - 5;
		IncRevision( bk_shield );
		SendSysMessage( bk_target, "The potion cracks your " + bk_shield.desc + "." );
	endif
	return 1;

endfunction

// ------------------------------------------------------------------------------------------------ the Nagas
// Is this player looking at me? Their facing (0 north, clockwise) against the direction from them to me, one step either way.
function BroodFacesMe( bk_who )

	var bk_dx := me.x - bk_who.x;
	var bk_dy := me.y - bk_who.y;
	var bk_dir := 0;
	if( bk_dx == 0 and bk_dy == 0 )
		return 1;
	endif
	if( bk_dy < 0 )
		bk_dir := 0;
		if( bk_dx > 0 )
			bk_dir := 1;
		elseif( bk_dx < 0 )
			bk_dir := 7;
		endif
	elseif( bk_dy > 0 )
		bk_dir := 4;
		if( bk_dx > 0 )
			bk_dir := 3;
		elseif( bk_dx < 0 )
			bk_dir := 5;
		endif
	elseif( bk_dx > 0 )
		bk_dir := 2;
	else
		bk_dir := 6;
	endif
	var bk_off := Abs( CInt( bk_who.facing ) - bk_dir );
	if( bk_off > 4 )
		bk_off := 8 - bk_off;
	endif
	if( bk_off <= 1 )
		return 1;
	endif
	return 0;

endfunction

function BroodStoneGaze()

	BroodSay( OrcWords( "Gaze", "lifts her eyes! Look away!" ) );	// 2026-12-22: its own words
	PlaySoundEffect( me, 0x0614 );
	Sleep( 2 );
	if( me.dead )
		return 0;
	endif
	foreach bk_mob in BroodPlayers( 8 )
		if( BroodFacesMe( bk_mob ) and CheckLineOfSight( me, bk_mob ) )
			if( CanMod( bk_mob, "p" ) )
				PrintTextAbove( bk_mob, "*" + bk_mob.name + " turns to stone*" );
				PlaySoundEffect( bk_mob, SFX_SPELL_PARALYZE );
				DoTempMod( bk_mob, "p", 1, 4 );
			endif
		endif
	endforeach
	return 1;

endfunction

function BroodShedSkin()

	if( !BroodStage( "SkinStage", array{ 66, 33 } ) )
		return 0;
	endif
	BroodSay( "slips out of her skin" );
	WipeMods( me );
	if( me.poisoned )
		CurePoison( me );
	endif
	if( me.paralyzed )
		me.setparalyzed( 0 );
	endif
	HealDamage( me, CInt( GetMaxHp( me ) / 10 ) );
	return 1;

endfunction

function BroodFlood()

	var bk_near := BroodPlayers( 6 );
	if( !bk_near.size() )
		return 0;
	endif
	BroodSay( "raises the flood" );
	PlaySoundEffect( me, 0x0026 );
	foreach bk_mob in bk_near
		var bk_dx := BroodSign( bk_mob.x - me.x );
		var bk_dy := BroodSign( bk_mob.y - me.y );
		if( !bk_dx and !bk_dy )
			bk_dx := 1;
		endif
		var bk_n;
		for( bk_n := 1; bk_n <= 3; bk_n := bk_n + 1 )
			if( !MoveObjectToLocation( bk_mob, bk_mob.x + bk_dx, bk_mob.y + bk_dy, bk_mob.z, bk_mob.realm ) )
				break;	// a wall or a drop stops the wave
			endif
		endfor
		PlayObjectCenteredEffect( bk_mob, 0x352D, 10, 10 );
		BroodHurt( bk_mob, RandomInt( 31 ) + 80, "Water" );
	endforeach
	return 1;

endfunction

function BroodSign( bk_value )

	if( bk_value > 0 )
		return 1;
	elseif( bk_value < 0 )
		return -1;
	endif
	return 0;

endfunction

function BroodSixBlades()

	BroodSay( OrcWords( "Coil", "hisses and coils" ) );	// 2026-12-17: CProps SayCoil, SayBlades
	Sleepms( 1500 );
	if( me.dead )
		return 0;
	endif
	PlaySoundEffect( me, 0x023B );
	foreach bk_mob in BroodPlayers( 2 )
		BroodHurt( bk_mob, RandomInt( 41 ) + 90 );
	endforeach
	BroodSay( OrcWords( "Blades", "spins with six blades" ) );
	return 1;

endfunction
