/////////////////////////////////////////////////////////////////////////////
//
//  soulwhispererfight.inc: the whole fight of the Soul Whisperer and Sutek
//
//  2026-12-23: taken out of ai/soulwhisperer.src and :quests:ai/sutek, which
//  were the same script twice. Only the names differ, so only the names and
//  the program block are left in those two.
//
//  At 75%, 50%, and 25% HP the boss tears open a portal and summons a random
//  superboss (11-in-1000 chance: champion boss instead).
//
/////////////////////////////////////////////////////////////////////////////

use npc;
use os;
use uo;
use cfgfile;

include "include/myutil";
include "include/randomhue";
include "include/attributes";

include "include/eventid";
include "include/randname";
include "include/objtype";
include "include/npccast";
include "include/anchors";
include "ai/main/chaoskillpcsloop";
include "ai/combat/chaosfight";
include "ai/combat/spellcombatevent";
include "ai/setup/spellsetup";
include "ai/setup/modsetup";
include "ai/main/sleepmode";

const HALT_THRESHOLD := 8;

var runaway  := 0;
var najs75   := 0;   // have we summoned at 75% HP?
var najs50   := 0;   // have we summoned at 50% HP?
var najs25   := 0;   // have we summoned at 25% HP?
var thecritter;

/////////////////////////////////////////////////////////////////////////////
//
//  SummonWithPortal
//
//  Creates a coloured moongate portal at the boss's feet,
//  then offloads spawn and cleanup timing to a detached worker script.
//
/////////////////////////////////////////////////////////////////////////////

function SummonWithPortal()

	// --- Shift summon event to one shared colour ---
	var summonColor := RandomHue( HUE_CUSTOM_FIRST ); // 2026-12-24: 3001 and up, never a black one
	me.color := summonColor;

	// --- Superboss pool (Soul Whisperer excluded to prevent recursion) ---
	var superBosses := {
		"glutton",           "chiefparoxysmus",  "worldtree",
		"monstrousgrizzle",  "spiderlord",        "remorhaz",
		"wizardfrog",        "kraken",            "vrykollakas",
		"blueslaad",         "hydrael",           "aeolon",	// 2026-12-19: the giant super bosses take the places of the deleted
		"laststormcrown",    "ignarr",		// hulk, thor, loke, scourgegladiator, scourgecommander and titanwarmaster
		"worldpillar",	// 2026-12-09: hyperion + buran deleted, merged into worldpillar
		"summonboss",        "abyssalinfernal",    "dreadhorn",
		"ladymelisande",     "darkfather",         "tiamat",
		"scourgewyrm",       "dragonqueen",        "dragonking",
		"ancientwyrm",       "archangel",          "nemesis",
		"legendaryhunter",   "scourgeterminator",  "plague",
		"pestilence",        "scourgeinfiltrator", "scourgebattlemaster"
	};

	// --- Champion boss pool ---
	var champBosses := {
		"barracoon", "rikktor", "erebuschaosgod", "nyxseductress"
	};

	// --- Pick boss template: 11-in-1000 chance for a champion ---
	var bossTemplate;
	if ( Random( 1000 ) <= 10 )
		bossTemplate := champBosses[ Random( len( champBosses ) ) + 1 ];
	else
		bossTemplate := superBosses[ Random( len( superBosses ) ) + 1 ];
	endif

	// --- Summoning taunts ---
	var summonShouts := {
		"From shadow and bone, rise and serve!",
		"Through this rift, obey my will!",
		"Awaken, hunter of souls!",
		"I call the ancient terror forth!",
		"Break the veil and devour them!",
		"By blood and ruin, come to me!",
		"Answer my command, dark champion!",
		"The abyss opens. Step through!",
		"Kneel to my voice and strike!",
		"Arise, my servant, and slaughter!",
		"I tear the world so you may enter!",
		"From the void, your master calls!"
	};
	say( summonShouts[ Random( len( summonShouts ) ) + 1 ] );

	// --- Open the portal using the same summon colour ---
	var portal := CreateItemAtLocation( me.x, me.y, me.z, 13279, 1, me.realm );
	if ( portal )
		portal.color := summonColor;
		portal.movable := 0;
	endif

	// --- Step away from the portal so it appears between boss and summoner ---
	var startX := me.x;
	var startY := me.y;
	var offsets := {
		{ 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 },
		{ 2, 1 }, { 2, -1 }, { -2, 1 }, { -2, -1 }
	};
	var idx := Random( len( offsets ) ) + 1;
	var moved := 0;
	var attempts := 0;
	repeat
		attempts := attempts + 1;
		var offset := offsets[ idx ];
		var moveX := startX + offset[ 1 ];
		var moveY := startY + offset[ 2 ];
		if ( MoveObjectToLocation( me, moveX, moveY, me.z, me.realm ) )
			moved := 1;
			break;
		endif
		idx := idx + 1;
		if ( idx > len( offsets ) )
			idx := 1;
		endif
	until ( moved or attempts >= len( offsets ) );

	// --- Offload delayed summon + portal cleanup to detached scripts ---
	// "::misc" is scripts/misc; without the colons a script in a package looks in its own folder
	if ( portal )
		SetObjProperty( portal, "SoulWhispererPortal", 1 );
		start_script( "::misc/deleter", { portal, 60 } );
	endif
	start_script( "::misc/soulwhispererportal", { portal, bossTemplate, startX, startY, me.z, me.realm, summonColor } );

endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  ClearHandsAndAmmo
//
/////////////////////////////////////////////////////////////////////////////

function ClearHandsAndAmmo()
	var weaponone := GetEquipmentByLayer( me, LAYER_HAND1 );
	var weapontwo := GetEquipmentByLayer( me, LAYER_HAND2 );

	if ( weaponone )
		MoveItemToContainer( weaponone, me.backpack );
		DestroyItem( weaponone );
	endif

	if ( weapontwo )
		MoveItemToContainer( weapontwo, me.backpack );
		DestroyItem( weapontwo );
	endif
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  ReadyMondainStaff
//
/////////////////////////////////////////////////////////////////////////////

function ReadyMondainStaff()
	// Already using staff — check it's actually equipped
	var equipped := GetEquipmentByLayer( me, LAYER_HAND1 );
	if ( equipped and equipped.objtype == 0xF229 )
		SetObjProperty( me, "amethod", "magicstaff" );
		return;
	endif

	if ( GetObjProperty( me, "amethod" ) != "magicstaff" )
		SetObjProperty( me, "amethod", "magicstaff" );
		PlaySoundEffect( me, 0x0057 );
		// Destroy any arrows left in backpack from bow mode
		foreach item in EnumerateItemsInContainer( me.backpack )
			if ( item.graphic == 0xf3f )
				DestroyItem( item );
			endif
		endforeach
		ClearHandsAndAmmo();
		var weaponone := CreateItemInInventory( me.backpack, 0xF229, 1 );
		SetObjProperty( weaponone, "noloot", 1 );
		EquipItem( me, weaponone );
	endif
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  ReadyBanishBow
//
/////////////////////////////////////////////////////////////////////////////

function ReadyBanishBow()
	// Already using bow — check it's actually equipped
	var equipped := GetEquipmentByLayer( me, LAYER_HAND1 );
	if ( equipped and equipped.objtype == 0xF22A )
		SetObjProperty( me, "amethod", "banishbow" );
		return;
	endif

	if ( GetObjProperty( me, "amethod" ) != "banishbow" )
		SetObjProperty( me, "amethod", "banishbow" );
		PlaySoundEffect( me, 0x0057 );
		ClearHandsAndAmmo();
		var weaponone := CreateItemInInventory( me.backpack, 0xF22A, 1 );
		weaponone.hitscript := ":combat:banishscript";
		SetObjProperty( weaponone, "noloot", 1 );
		EquipItem( me, weaponone );
		// Provide ammo
		foreach item in EnumerateItemsInContainer( me.backpack )
			if ( item.graphic == 0xf3f )
				DestroyItem( item );
			endif
		endforeach
		CreateItemInInventory( me.backpack, 0xf3f, 3000 );
	endif
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  CheckSummonThresholds
//
//  Run HP-threshold summons regardless of combat style (melee or spell).
//
/////////////////////////////////////////////////////////////////////////////

function CheckSummonThresholds()
	if ( GetObjProperty( me, "RiseLootTransfer" ) )
		return;
	endif

	if ( GetHP( me ) <= 0 )
		return;
	endif

	var summon_count := CInt( GetObjProperty( me, "SoulWhispererSummonCount" ) );
	if ( summon_count >= 3 )
		return;
	endif

	// Re-entrancy guard in case multiple AI paths tick this concurrently.
	// Expiring lock avoids permanent lockout if a runtime fault happens mid-check.
	var now := ReadGameClock();
	var lock_until := CInt( GetObjProperty( me, "SoulWhispererSummonLock" ) );
	if ( lock_until and lock_until > now )
		return;
	endif
	SetObjProperty( me, "SoulWhispererSummonLock", now + 2 );

	var did_summon := 0;
	var hp := GetHP( me );
	var maxhp := GetMaxHP( me );

	var summoned75 := CInt( GetObjProperty( me, "SoulWhispererSummoned75" ) );
	var summoned50 := CInt( GetObjProperty( me, "SoulWhispererSummoned50" ) );
	var summoned25 := CInt( GetObjProperty( me, "SoulWhispererSummoned25" ) );

	// Enforce at most one threshold summon per evaluation tick.
	if ( hp <= ( maxhp * 75 / 100 ) and !summoned75 and summon_count < 3 )
		SummonWithPortal();
		SetObjProperty( me, "SoulWhispererSummoned75", 1 );
		summon_count := summon_count + 1;
		did_summon := 1;
		najs75 := 1;

	elseif ( hp <= ( maxhp * 50 / 100 ) and !summoned50 and summon_count < 3 )
		SummonWithPortal();
		SetObjProperty( me, "SoulWhispererSummoned50", 1 );
		summon_count := summon_count + 1;
		did_summon := 1;
		najs50 := 1;

	elseif ( hp <= ( maxhp * 25 / 100 ) and !summoned25 and summon_count < 3 )
		SummonWithPortal();
		SetObjProperty( me, "SoulWhispererSummoned25", 1 );
		summon_count := summon_count + 1;
		did_summon := 1;
		najs25 := 1;
	endif

	if ( did_summon )
		SetObjProperty( me, "SoulWhispererSummonCount", summon_count );
	endif

	EraseObjProperty( me, "SoulWhispererSummonLock" );
endfunction

function IsMagicResistClass( opponent )
	return ( GetObjProperty( opponent, "IsMage" ) or
		 GetObjProperty( opponent, "IsMysticArcher" ) or
		 GetObjProperty( opponent, "IsPaladin" ) or
		 GetObjProperty( opponent, "IsPowerplayer" ) );
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  UpdateCombatLoadout
//
//  Against summoned/animated/charmed attackers, switch to banish bow.
//  Otherwise keep Mondain's Staff equipped.
//
/////////////////////////////////////////////////////////////////////////////

function UpdateCombatLoadout( opponent )
	if ( GetObjProperty( opponent, "summoned" ) or
	     GetObjProperty( opponent, "animated" ) or
	     GetObjProperty( opponent, "charmed" ) or
	     GetObjProperty( opponent, "EBSummons" ) )
		// Banish bow against summoned/animated mobs
		ReadyBanishBow();
	elseif ( IsMagicResistClass( opponent ) )
		// Chase magic-resistant classes with the staff.
		ReadyMondainStaff();
	else
		// Non-resistant classes stay on spell pressure.
		ReadyMondainStaff();
	endif
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  TryDetectNearbyHidden
//
//  Pulse detection only when a hidden player is within 3 tiles.
//  The shard does not expose a direct DetectHidden skill call in NPC AI,
//  so this emulates a detect pulse with a short cooldown.
//
/////////////////////////////////////////////////////////////////////////////

function TryDetectNearbyHidden()
	var nextPulse := GetObjProperty( me, "nextDetectHiddenPulse" );
	if ( nextPulse and nextPulse > ReadGameClock() )
		return;
	endif

	var detectSkill := GetBaseSkillBaseValue( me, SKILLID_DETECTINGHIDDEN );
	if ( !detectSkill or detectSkill <= 0 )
		return;
	endif

	// 2026-12-24: the plain list leaves hidden mobiles out
	foreach mobile in ListMobilesNearLocationEx( me.x, me.y, me.z, 3, LISTEX_FLAG_HIDDEN, me.realm )
		if ( mobile and mobile != me and !mobile.npctemplate and mobile.hidden )
			SetObjProperty( me, "nextDetectHiddenPulse", ReadGameClock() + 10 );
			PlaySoundEffect( me, 0x0057 );

			var stealthSkill := GetBaseSkillBaseValue( mobile, SKILLID_STEALTH );
			if ( !stealthSkill )
				stealthSkill := 0;
			endif

			if ( Random( detectSkill ) > stealthSkill )
				mobile.hidden := 0;
			endif
			return;
		endif
	endforeach
endfunction

/////////////////////////////////////////////////////////////////////////////
//
//  CloseDistance
//
//  Returns: 1  distance is 0-1 (no move needed)
//           0  distance >= 2  (still moving)
//           2  no line of sight
//
/////////////////////////////////////////////////////////////////////////////

function CloseDistance( opponent )

	TryDetectNearbyHidden();
	UpdateCombatLoadout( opponent );
	CheckSummonThresholds();
	var meleeResistTarget := IsMagicResistClass( opponent );

	// Dispel any fields blocking line of sight
	var Near;
	Near := ListItemsNearLocation( me.x, me.y, me.z, 5, me.realm ); // 2026-09-23: no realm searched britannia
	var kwall    := 0;
	var runaround := 0;
	foreach item in Near
		if ( item.objtype == 0x5f or item.objtype == 0x57 or
		     item.objtype == 0x3946 or item.objtype == 0x3955 )
			if ( kwall == 0 )
				if ( !CheckLineOfSight( me, opponent ) )
					if ( Random( 2 ) == 1 )
						SetMana( me, GetMana( me ) + 50 );
						CastSpell( me, me, "dispel_field" );
						kwall := 1;
					else
						while ( runaround < 15 )
							runaround := runaround + 1;
							RunToward( opponent );
						endwhile
						runaround := 0;
					endif
				endif
			endif
		endif
	endforeach

	var sleepdelay := 300 - ( CInt( GetDexterity( me ) ) * 1.5 ); // 2026-09-23: was me.dexterity, not a member (always 0)
	if ( sleepdelay < 0 ) sleepdelay := 0; endif

	var d := distance( me, opponent );
	if ( d > 10 and !meleeResistTarget )
		RunToward( opponent );
		Sleepms( sleepdelay );
		return 0;
	endif

	if ( meleeResistTarget and d <= 2 )
		return 1;
	endif

	case ( d )
		1:
		0:
			// At melee range: always stand and fight, never back away
			return 1;

		default:
			runaway := 0;
			if ( meleeResistTarget )
				var steps := 0;
				while ( distance( me, opponent ) > 2 and steps < 40 )
					RunToward( opponent );
					steps := steps + 1;
				endwhile

				if ( distance( me, opponent ) > 2 )
					SetMana( me, GetMana( me ) + 30 );
					CastSpell( me, opponent, "teleport" );
				endif

				if ( distance( me, opponent ) <= 2 )
					return 1;
				endif
				return 0;
			elseif ( GetMana( me ) < 1000 )
				// Low mana: close to melee and swing instead of backing off
				var steps := 0;
				while ( distance( me, opponent ) > 1 and steps < 40 )
					RunToward( opponent );
					steps := steps + 1;
				endwhile
				return 0;
			elseif ( !CheckLineOfSight( me, opponent ) )
				if ( GetObjProperty( me, "lastnolos" ) != opponent.name )
					if ( runrandom( opponent ) )
						Sleepms( sleepdelay );
					endif
				endif
				SetObjProperty( me, "lastnolos", opponent.name );
				foreach mobile in ListMobilesNearLocation( me.x, me.y, me.z, 9, me.realm )
					if ( CheckLineOfSight( me, mobile ) and !mobile.npctemplate )
						opponent := mobile;
					endif
				endforeach
				var choice := Random( 4 ) + 1;
				if ( choice == 1 )
					EraseObjProperty( me, "lastnolos" );
					SetObjProperty( me, "#QuickStart", ReadGameClock() );	// 2026-12-21 (review): the setup is done already, a short start will do (ai/setup/modsetup.inc)
					RestartScript( me );
				elseif ( choice == 2 )
					runaround := 0;
					while ( runaround < 15 )
						RunToward( opponent );
						runaround := runaround + 1;
					endwhile
				elseif ( choice == 3 )
					EraseObjProperty( me, "lastnolos" );
					spellattack( opponent );
				elseif ( choice == 4 )
					runaround := 0;
					while ( runaround < 10 )
						runrandom( opponent );
						runaround := runaround + 1;
					endwhile
				endif
				return 2;
			else
				spellattack( opponent );
			endif
			return 1;

	endcase

endfunction
