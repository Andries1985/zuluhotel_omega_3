// npcabilities.inc -- special abilities an NPC template switches on with a CProp (2026-12-11, Slimes rework).
//
// Included by ai/combat/fight.inc and ai/main/killpcsloop.inc, so every AI on the shared fight and idle
// loops (killpcs, slime, poisonkillpcs ...) gets them without its own code:
//   NpcAbilityCombatTick( opponent )   once per fight-loop turn
//   NpcAbilityDamaged( ev )            each time the NPC is hit while fighting
//   NpcAbilityIdleTick()               once per idle-loop turn
// An NPC with none of the CProps costs one cached check per call.
//
//   AcidSpit i1       1 in 25 per turn and per hit taken, at a player within 2 tiles: a shield blocks it and takes
//                     the wear; otherwise one worn item loses 1 durability (never below 2) and the player takes an
//                     acid burn (6d6+39, not reduced by armour)
//   RangedSpit iN     from 2 to 6 tiles, about every 8 seconds: a glob that poisons at level N
//   FleesFire i1      runs from its attacker for about 4 seconds when fire damage hits it
//   SwallowsItems i1  while idle, absorbs movable items lying on the ground within 3 tiles (not in houses);
//                     they are in its pack, so they drop with its corpse. At most 25 in its life.
//   Devours i1        absorbs a monster corpse within 2 tiles (not a player's, a pet's or a hireling's): heals 10% of max HP and max HP
//                     rises 10% of its original value, up to +50%. The corpse's loot drops on the ground.
//   AcidPools i1      1 in 6 per hit taken: a pool of acid where it stands (pkg/opt/slimes, 30 seconds); i2 = under whoever hit it
//                     (2026-12-17, needs HitHook i1)
//   ShedsSlimes i1    at 75% HP two tier 3 slimes, at 50% and at 25% two tier 7 slimes; they drop nothing and
//                     die off after 5 minutes
//   LesserCopies iN   creates N lesserparoxysmus beside it once; each carries CProp LeaderSerial and removes
//                     itself when its leader is gone
//   PlaguePuzzle i1   the Plague Beast Lord: Free Action only above 25% HP, hardens when paralysed below it,
//                     then waits for its puzzle (pkg/opt/plaguebeast)
// 2026-12-14 (Beholders rework):
//   GazeEvery iN      the paralysing gaze (include/gazergaze.inc): once every N seconds at a player within 8 tiles
//                     in sight, paralysed GazeMin to GazeMax seconds; Free Action does not block it
//   Thralls iN        the first time it fights, calls N seekerthrall (or CProp ThrallTemplate, 2026-12-15) beside it; they carry LeaderSerial and go
//                     when it is gone
//   Eyes i1           the Matriarch: its gaze is one of its eyes (include/gazereyes.inc, through its spell casts),
//                     so the timed gaze here is skipped
//   ReflectEvery iN   reflects the next spell cast at it (CProp mr), renewed N seconds after the last one is used; ready from the
//                     first second (2026-12-17)
// 2026-12-17 (orc clans): CProp Tricks also takes the words of orcabilities.inc, and CProp SayThralls gives Thralls its own words
//
// The including AI provides the global `me` (the NPC) as every AI script here does.

use uo;
use os;
use util;
use npc;
use vitals;

include "include/client";
include "include/attributes";
include "include/damages";
include "include/dotempmods";		// SetPoison
include "include/paragonread";		// ParagonPoisonBonus
include "include/acidwear";
include ":attributes:npcvitals";	// SetNpcVitalOverride (Devours)
include ":plaguebeast:include/plaguelord";	// PlagueLordTick (PlaguePuzzle)
include "include/gazergaze";		// 2026-12-14: GazerGaze (GazeEvery)
include "ai/combat/broodabilities";	// 2026-12-15: CProp Tricks, the Broodkin abilities
include "ai/combat/orcabilities";	// 2026-12-17: the words of the orc clans

const NPCABIL_SPIT_ROLL      := 25;
const NPCABIL_SPIT_RANGE     := 2;
const NPCABIL_RANGED_MIN     := 2;
const NPCABIL_RANGED_MAX     := 6;
const NPCABIL_RANGED_DELAY   := 8;
const NPCABIL_POOL_ROLL      := 6;
const NPCABIL_DEVOUR_RANGE   := 2;
const NPCABIL_DEVOUR_MAX     := 5;
const NPCABIL_SWALLOW_MAX    := 25;
const NPCABIL_SHED_LIFE      := 300;
const NPCABIL_REFLECT_CIRCLE := 99;	// 2026-12-14: ReflectEvery reflects a spell of any circle

var npcabil_loaded := 0;
var npcabil_flags := 0;

// This NPC's ability flags, read from its CProps once per script start.
function NpcAbil()

	if( npcabil_loaded )
		return npcabil_flags;
	endif
	npcabil_loaded := 1;
	npcabil_flags := struct;
	npcabil_flags.+spit      := CInt( GetObjProperty( me, "AcidSpit" ) );
	npcabil_flags.+ranged    := CInt( GetObjProperty( me, "RangedSpit" ) );
	npcabil_flags.+fleesfire := CInt( GetObjProperty( me, "FleesFire" ) );
	npcabil_flags.+swallows  := CInt( GetObjProperty( me, "SwallowsItems" ) );
	npcabil_flags.+devours   := CInt( GetObjProperty( me, "Devours" ) );
	npcabil_flags.+pools     := CInt( GetObjProperty( me, "AcidPools" ) );
	npcabil_flags.+sheds     := CInt( GetObjProperty( me, "ShedsSlimes" ) );
	npcabil_flags.+copies    := CInt( GetObjProperty( me, "LesserCopies" ) );
	npcabil_flags.+leader    := CInt( GetObjProperty( me, "LeaderSerial" ) );
	npcabil_flags.+puzzle    := CInt( GetObjProperty( me, "PlaguePuzzle" ) );
	npcabil_flags.+gaze      := CInt( GetObjProperty( me, "GazeEvery" ) );	// 2026-12-14: the gazers
	npcabil_flags.+thralls   := CInt( GetObjProperty( me, "Thralls" ) );
	npcabil_flags.+eyes      := CInt( GetObjProperty( me, "Eyes" ) );
	npcabil_flags.+reflect   := CInt( GetObjProperty( me, "ReflectEvery" ) );
	npcabil_flags.+brood     := BroodLoad();	// 2026-12-15: how many Tricks it has
	npcabil_flags.+hithook   := CInt( GetObjProperty( me, "HitHook" ) );	// 2026-12-17
	npcabil_flags.+any       := 0;
	if( npcabil_flags.spit or npcabil_flags.ranged or npcabil_flags.fleesfire or npcabil_flags.swallows or npcabil_flags.devours )
		npcabil_flags.any := 1;
	endif
	if( npcabil_flags.pools or npcabil_flags.sheds or npcabil_flags.copies or npcabil_flags.leader or npcabil_flags.puzzle )
		npcabil_flags.any := 1;
	endif
	if( npcabil_flags.gaze or npcabil_flags.thralls or npcabil_flags.reflect or npcabil_flags.brood )
		npcabil_flags.any := 1;
	endif
	// a tamed pet keeps its stats and weapon, not its AI tricks
	if( me.script == "tamed" )
		npcabil_flags.any := 0;
	endif
	return npcabil_flags;

endfunction

function NpcAbilityCombatTick( na_opponent )

	var na := NpcAbil();
	if( !na.any )
		return 0;
	endif
	if( na.puzzle )
		PlagueLordTick();
	endif
	if( na.leader )
		NpcAbilCheckLeader( na );
	endif
	if( na.copies )
		NpcAbilCopies( na );
	endif
	if( na.sheds )
		NpcAbilShed();
	endif
	if( na.devours )
		NpcAbilDevour();
	endif
	if( na.thralls )
		NpcAbilThralls( na );
	endif
	if( na.hithook )
		OrcHitsTaken( na );	// 2026-12-17
	endif
	if( na.reflect )
		NpcAbilReflect( na );
	endif
	if( na.brood )
		OrcDazed( na_opponent );		// 2026-12-22
		BroodCombatTick( na_opponent );	// 2026-12-15
		OrcCombatTick( na_opponent );	// 2026-12-17
	endif
	if( !na_opponent )
		return 1;
	endif
	if( na.gaze and !na.eyes )
		NpcAbilGaze( na, na_opponent );
	endif
	if( na.spit )
		if( Distance( me, na_opponent ) <= NPCABIL_SPIT_RANGE )
			if( RandomInt( NPCABIL_SPIT_ROLL ) == 0 )
				NpcAbilAcidSpit( na_opponent );
			endif
		endif
	endif
	if( na.ranged )
		NpcAbilRangedSpit( na_opponent, na.ranged );
	endif
	return 1;

endfunction

function NpcAbilityDamaged( na_ev )

	var na := NpcAbil();
	if( !na.any )
		return 0;
	endif
	if( na.puzzle )
		PlagueLordTick();
	endif
	var na_source := na_ev.source;
	if( na.spit )
		if( na_source )
			if( Distance( me, na_source ) <= NPCABIL_SPIT_RANGE )
				if( RandomInt( NPCABIL_SPIT_ROLL ) == 0 )
					NpcAbilAcidSpit( na_source );
				endif
			endif
		endif
	endif
	if( na.pools == 1 )	// 2026-12-17: i2 = OrcHitsTaken
		if( RandomInt( NPCABIL_POOL_ROLL ) == 0 )
			NpcAbilPool( me );
		endif
	endif
	if( na.sheds )
		NpcAbilShed();
	endif
	if( na.fleesfire )
		if( na_source )
			// damages.inc stamps "#FireHit" on an NPC whenever fire damage reaches it
			if( ReadGameClock() - CInt( GetObjProperty( me, "#FireHit" ) ) <= 2 )
				NpcAbilFleeFire( na_source );
			endif
		endif
	endif
	return 1;

endfunction

function NpcAbilityIdleTick()

	var na := NpcAbil();
	if( !na.any )
		return 0;
	endif
	// 2026-12-11 (review): a spawner keeps a new NPC hidden at its staging spot until it is placed, and the
	// AI is already running there. Nothing fires until it stands in the world (the Chief's copies were
	// created at the staging spot when the first placement try failed).
	if( me.hidden )
		return 0;
	endif
	if( na.puzzle )
		PlagueLordTick();
	endif
	if( na.leader )
		NpcAbilCheckLeader( na );
	endif
	if( na.copies )
		NpcAbilCopies( na );
	endif
	if( na.devours )
		NpcAbilDevour();
	endif
	if( na.swallows )
		NpcAbilSwallow();
	endif
	if( na.reflect )
		NpcAbilReflect( na );	// 2026-12-17: the mirror is up before the fight starts
	endif
	if( na.brood )
		BroodIdleTick();	// 2026-12-15
		OrcIdleTick();		// 2026-12-17
	endif
	return 1;

endfunction

// ---- AcidSpit
function NpcAbilAcidSpit( na_target )

	if( na_target.isA( POLCLASS_NPC ) )
		return 0;	// players only: a pet has no gear to eat
	endif
	if( na_target.dead or na_target.cmdlevel )
		return 0;
	endif
	if( !CheckLineOfSight( me, na_target ) )
		return 0;
	endif

	PrintTextAbove( me, "*" + me.name + " spits acid!*" );
	var na_shield := AcidShield( na_target );
	if( na_shield )
		PrintTextAbovePrivate( na_target, "Your shield blocks the acid!", na_target );
		AcidWearItem( na_target, na_shield );
		return 1;
	endif
	AcidWearRandom( na_target, 0 );
	AcidBurn( na_target, me );
	return 1;

endfunction

// ---- RangedSpit
function NpcAbilRangedSpit( na_target, na_level )

	var na_clock := ReadGameClock();
	if( na_clock < CInt( GetObjProperty( me, "#NextSpit" ) ) )
		return 0;
	endif
	var na_dist := Distance( me, na_target );
	if( na_dist < NPCABIL_RANGED_MIN or na_dist > NPCABIL_RANGED_MAX )
		return 0;
	endif
	if( na_target.dead )
		return 0;
	endif
	if( !CheckLineOfSight( me, na_target ) )
		return 0;
	endif
	SetObjProperty( me, "#NextSpit", na_clock + NPCABIL_RANGED_DELAY );

	PrintTextAbove( me, "*" + me.name + " spits a glob of acid!*" );
	PlayMovingEffectXYZ( me.x, me.y, me.z + 10, na_target.x, na_target.y, na_target.z, 0x0F0A, 8, 0, 0, me.realm );
	SetPoison( na_target, CInt( na_level ) + ParagonPoisonBonus( me ), "You have been poisoned by " + me.name );
	return 1;

endfunction

// ---- FleesFire
function NpcAbilFleeFire( na_source )

	EraseObjProperty( me, "#FireHit" );
	if( me.frozen or me.paralyzed )
		return 0;
	endif
	PrintTextAbove( me, "*" + me.name + " recoils from the flames*" );
	var na_until := ReadGameClock() + 4;
	var na_delay := GetNpcMoveDelay( me );
	var na_moves := 0;
	while( ReadGameClock() < na_until and na_moves < 40 )
		RunAwayFrom( na_source );
		Sleepms( na_delay + 50 );
		na_moves := na_moves + 1;
	endwhile
	return 1;

endfunction

// ---- AcidPools
function NpcAbilPool( na_where )

	var na_here := ListItemsAtLocation( na_where.x, na_where.y, na_where.z, me.realm );
	foreach na_item in na_here
		if( na_item.objtype == 0x4000CF )
			return 0;	// one pool a tile
		endif
	endforeach
	var na_pool := CreateItemAtLocation( na_where.x, na_where.y, na_where.z, "acidpool", 1, me.realm );
	if( !na_pool )
		return 0;
	endif
	SetObjProperty( na_pool, "PoolOwner", me.serial );
	return 1;

endfunction

// ---- ShedsSlimes: one stage per threshold, counted in a plain CProp so a heal or an AI restart never repeats one
function NpcAbilShed()

	var na_stage := CInt( GetObjProperty( me, "ShedStage" ) );
	if( na_stage >= 3 )
		return 0;
	endif
	var na_maxhp := GetMaxHp( me );
	if( na_maxhp < 1 )
		return 0;
	endif
	var na_pct := GetHp( me ) * 100 / na_maxhp;
	var na_marks := array{ 75, 50, 25 };
	if( na_pct > na_marks[na_stage + 1] )
		return 0;
	endif
	SetObjProperty( me, "ShedStage", na_stage + 1 );

	var na_kinds;
	if( na_stage == 0 )
		na_kinds := array{ "darklingslime", "blackslime", "blobmonster" };	// tier 3
	else
		na_kinds := array{ "corrosiveslime", "acidslime" };			// tier 7
	endif
	PrintTextAbove( me, "*" + me.name + " sheds part of itself!*" );
	var na_made := 0;
	var na_n;
	for( na_n := 1; na_n <= 2; na_n := na_n + 1 )
		var na_kind := na_kinds[ RandomInt( na_kinds.size() ) + 1 ];
		var na_slime := CreateNpcFromTemplate( na_kind, me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z, 0, me.realm );
		if( na_slime )
			SetObjProperty( na_slime, "summoned", 1 );	// death.src: no corpse, no loot
			SetObjProperty( na_slime, "noloot", 1 );
			SetObjProperty( na_slime, "killme", 1 );	// a shed slime does not split (slimecombatevent.inc)
			Start_Script( ":slimes:shedlife", array{ na_slime, NPCABIL_SHED_LIFE } );
			na_made := na_made + 1;
		endif
	endfor
	return na_made;

endfunction

// ---- Devours
function NpcAbilDevour()

	var na_clock := ReadGameClock();
	if( na_clock < CInt( GetObjProperty( me, "#NextDevour" ) ) )
		return 0;
	endif
	SetObjProperty( me, "#NextDevour", na_clock + 5 );
	var na_eaten := CInt( GetObjProperty( me, "Devoured" ) );
	if( na_eaten >= NPCABIL_DEVOUR_MAX )
		return 0;
	endif

	var na_near := ListItemsNearLocation( me.x, me.y, me.z, NPCABIL_DEVOUR_RANGE, me.realm );
	foreach na_item in na_near
		if( na_item.isA( POLCLASS_CORPSE ) )
			// a monster's corpse carries its template; a player's has none. Its death script must be done
			// (3 seconds), and a body that will rise again is left alone.
			if( GetObjProperty( na_item, "npctemplate" ) )
				// 2026-12-11 (review): never an owned creature's corpse (a pet, an Omega Mount, a hired
				// warrior): its owner brings it back from the body
				var na_owned := 0;
				if( GetObjProperty( na_item, "master" ) or GetObjProperty( na_item, "WarriorForHire" ) or GetObjProperty( na_item, "OmegaMountOwner" ) )
					na_owned := 1;
				endif
				if( !GetObjProperty( na_item, "rise" ) and !GetObjProperty( na_item, "#Stirring" ) and !na_owned )	// 2026-12-17: #Stirring, an orc about to rise again
					if( na_clock - CInt( GetObjProperty( na_item, "DeathTime" ) ) >= 3 )
						var na_inside := EnumerateItemsInContainer( na_item );
						foreach na_thing in na_inside
							if( na_thing.container == na_item )
								MoveObjectToLocation( na_thing, na_item.x, na_item.y, na_item.z, na_item.realm, MOVEOBJECT_FORCELOCATION );
							endif
						endforeach
						DestroyItem( na_item );

						var na_base := CInt( GetObjProperty( me, "DevourBaseHp" ) );
						if( na_base < 1 )
							na_base := CInt( GetMaxHp( me ) );
							SetObjProperty( me, "DevourBaseHp", na_base );
						endif
						na_eaten := na_eaten + 1;
						SetObjProperty( me, "Devoured", na_eaten );
						SetNpcVitalOverride( me, "HITS", CInt( na_base * ( 10 + na_eaten ) / 10 ) );
						HealDamage( me, CInt( GetMaxHp( me ) / 10 ) );
						PrintTextAbove( me, "*" + me.name + " devours the corpse and grows*" );
						return 1;
					endif
				endif
			endif
		endif
	endforeach
	return 0;

endfunction

// ---- SwallowsItems
function NpcAbilSwallow()

	var na_clock := ReadGameClock();
	if( na_clock < CInt( GetObjProperty( me, "#NextSwallow" ) ) )
		return 0;
	endif
	SetObjProperty( me, "#NextSwallow", na_clock + 4 );
	if( CInt( GetObjProperty( me, "Swallowed" ) ) >= NPCABIL_SWALLOW_MAX )
		return 0;
	endif
	var na_pack := me.backpack;
	if( !na_pack )
		return 0;
	endif

	var na_near := ListItemsNearLocation( me.x, me.y, me.z, 3, me.realm );
	foreach na_item in na_near
		var na_ok := 1;
		if( !na_item.movable or na_item.invisible )
			na_ok := 0;
		elseif( na_item.isA( POLCLASS_CORPSE ) or na_item.multi )
			na_ok := 0;
		elseif( na_item.objtype == 0x4000CF )
			na_ok := 0;
		endif
		if( na_ok )
			if( Distance( me, na_item ) > 1 )
				WalkTowardLocation( na_item.x, na_item.y );
				return 0;	// one step a turn; it gets there over the next turns
			endif
			if( MoveItemToContainer( na_item, na_pack ) )
				SetObjProperty( me, "Swallowed", CInt( GetObjProperty( me, "Swallowed" ) ) + 1 );
				PrintTextAbove( me, "*" + me.name + " absorbs something from the ground*" );
				return 1;
			endif
		endif
	endforeach
	return 0;

endfunction

// ---- LesserCopies (the leader) and LeaderSerial (a copy)
function NpcAbilCopies( na )

	if( me.hidden )
		return 0;	// 2026-12-11 (review): still at a spawner's staging spot
	endif
	if( GetObjProperty( me, "CopiesMade" ) )
		return 0;
	endif
	SetObjProperty( me, "CopiesMade", 1 );
	var na_made := 0;
	var na_n;
	for( na_n := 1; na_n <= na.copies; na_n := na_n + 1 )
		var na_copy := CreateNpcFromTemplate( "lesserparoxysmus", me.x + RandomInt( 5 ) - 2, me.y + RandomInt( 5 ) - 2, me.z, 0, me.realm );
		if( na_copy )
			SetObjProperty( na_copy, "LeaderSerial", me.serial );
			na_made := na_made + 1;
		endif
	endfor
	return na_made;

endfunction

function NpcAbilCheckLeader( na )

	var na_leader := SystemFindObjectBySerial( na.leader );
	if( na_leader )
		if( !na_leader.dead )
			return 0;
		endif
	endif
	// the leader is gone: so is this copy, with no corpse
	SetObjProperty( me, "guardkill", 1 );
	me.kill(); // 2026-12-12: was ApplyRawDamage(hp+n), a no-op above 65535 hp
	return 1;

endfunction

// ---- GazeEvery (2026-12-14): the timer is set only when a gaze lands, so a gazer with no one to gaze keeps it ready
function NpcAbilGaze( na, na_opponent )

	var na_clock := ReadGameClock();
	if( na_clock < CInt( GetObjProperty( me, "#NextGaze" ) ) )
		return 0;
	endif
	if( me.hidden or me.frozen or me.paralyzed )
		return 0;
	endif
	var na_target := GazerGazeTarget( me, na_opponent );
	if( !na_target )
		return 0;
	endif
	SetObjProperty( me, "#NextGaze", na_clock + na.gaze );
	return GazerGaze( me, na_target, GazerGazeSeconds( me ) );

endfunction

// ---- Thralls (2026-12-14): once per spawn, kept in a plain CProp so an AI restart never calls a second pair
function NpcAbilThralls( na )

	if( me.hidden )
		return 0;	// still at a spawner's staging spot
	endif
	if( GetObjProperty( me, "ThrallsCalled" ) )
		return 0;
	endif
	SetObjProperty( me, "ThrallsCalled", 1 );
	// 2026-12-15: CProp ThrallTemplate = another template to call (the Snakeman Chieftain's guards, the Naga Lord's)
	var na_template := CStr( GetObjProperty( me, "ThrallTemplate" ) );
	var na_call := " calls its guards!*";
	if( !GetObjProperty( me, "ThrallTemplate" ) )
		na_template := "seekerthrall";
		na_call := " calls its thralls!*";
	endif
	if( GetObjProperty( me, "SayThralls" ) )	// 2026-12-17
		na_call := " " + GetObjProperty( me, "SayThralls" ) + "*";
	endif
	PrintTextAbove( me, "*" + me.name + na_call );
	var na_made := 0;
	var na_n;
	for( na_n := 1; na_n <= na.thralls; na_n := na_n + 1 )
		var na_thrall := CreateNpcFromTemplate( na_template, me.x + RandomInt( 3 ) - 1, me.y + RandomInt( 3 ) - 1, me.z, 0, me.realm );
		if( na_thrall )
			SetObjProperty( na_thrall, "LeaderSerial", me.serial );
			RestartScript( na_thrall );	// its AI reads its ability CProps once, at start: let it see LeaderSerial
			na_made := na_made + 1;
		endif
	endfor
	return na_made;

endfunction

// ---- ReflectEvery (2026-12-14): a spell that reflects erases CProp mr (spelldata.inc Reflected); the next one is
// ready na.reflect seconds after that
function NpcAbilReflect( na )

	if( GetObjProperty( me, "mr" ) )
		EraseObjProperty( me, "#ReflectGone" );
		return 0;
	endif
	// 2026-12-17: the first one is there at once (it used to come N seconds into the first fight)
	if( !GetObjProperty( me, "#ReflectUp" ) )
		SetObjProperty( me, "#ReflectUp", 1 );
		SetObjProperty( me, "mr", NPCABIL_REFLECT_CIRCLE );
		return 1;
	endif
	var na_clock := ReadGameClock();
	var na_gone := CInt( GetObjProperty( me, "#ReflectGone" ) );
	if( !na_gone )
		SetObjProperty( me, "#ReflectGone", na_clock );
		return 0;
	endif
	if( na_clock < na_gone + na.reflect )
		return 0;
	endif
	EraseObjProperty( me, "#ReflectGone" );
	SetObjProperty( me, "mr", NPCABIL_REFLECT_CIRCLE );
	PlaySoundEffect( me, SFX_SPELL_MAGIC_REFLECTION );
	PlayObjectCenteredEffect( me, FX_SPELL_MAGIC_REFLECTION, 10, 10 );
	PrintTextAbove( me, "*" + me.name + " draws a ward of hidden lore about itself*" );
	return 1;

endfunction
