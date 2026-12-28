// paragondeath.inc -- what a paragon leaves behind (2026-12-11).
//
// misc/death.src calls ParagonCorpseDeath( corpse, chest_ok ) once the corpse's own loot is rolled.
//   - the chest: one container in the layer's colour inside the corpse, holding the item rolls
//     (the mob's tier x the layer's ChestRolls, each a loot item roll at the mob's item chance with the
//     layer's boost) and the reward lines of paragon.cfg (Rewards <layer>_<rank>)
//   - the kill count of whoever struck the killing blow (a pet's kill goes to its master), and the
//     layer's kill titles at their milestones
//   - the world message for a layer with Announce 1 (Gold)
//
// The including script must include "include/starteqp" (MakeParagonChestItems, RollLootNumber,
// ClampLootLevel); death.src does.

use uo;
use os;
use util;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/client";
include "include/paragonread";
include "include/combatlog";	// CLogOn / CLogPrint: the LOOT line of a logged fight
include ":paragon:include/paragoncfg";

// PARAGON_PROP_KILLS / PARAGON_PROP_TITLE are in paragoncfg.inc (the Skill Title Master reads the kills too)

function ParagonCorpseDeath( pd_corpse, pd_chest_ok )

	var pd_info := ParagonInfo( pd_corpse );
	if( !pd_info )
		return 0;
	endif

	// A body that rises again takes the layer with it (misc/rise.src): the rewards wait for the last
	// death. RiseLeavesLoot bodies (the Tainted shrines) keep their corpse and loot, so they pay now.
	if( GetObjProperty( pd_corpse, "rise" ) )
		if( !GetObjProperty( pd_corpse, "RiseLeavesLoot" ) )
			return 0;
		endif
	endif

	if( pd_chest_ok )
		ParagonMakeChest( pd_corpse, pd_info );
	endif

	var pd_killer := ParagonKiller( pd_corpse );
	if( pd_killer )
		if( pd_killer.cmdlevel )
			SendSysMessage( pd_killer, "Staff kill of a " + pd_info.tag + " Paragon: not counted, not announced.", FONT_NORMAL, pd_info.hue );
			return 1;
		endif
		ParagonCountKill( pd_info, pd_killer );
		if( CInt( pd_info.layer ) == PARAGON_LAYER_MAX )	// 2026-12-26: .records, the first Gold Paragon
			Start_Script( ":records:event", array{ "paragon", pd_killer.serial, CStr( pd_info.npcname ) } );
		endif
	endif

	if( pd_info.announce )
		if( pd_killer )
			Broadcast( pd_killer.name + " has slain " + pd_info.npcname + "!", FONT_BOLD, pd_info.hue );
		else
			Broadcast( pd_info.npcname + " has been slain!", FONT_BOLD, pd_info.hue );
		endif
	endif
	return 1;

endfunction

// Whoever struck the killing blow; a pet, summon or hireling hands the kill to its master. 0 = nobody.
function ParagonKiller( pd_corpse )

	var pd_serial := CInt( GetObjProperty( pd_corpse, "KilledBySerial" ) );
	if( !pd_serial )
		return 0;
	endif
	var pd_killer := SystemFindObjectBySerial( pd_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	if( !pd_killer )
		return 0;
	endif
	if( pd_killer.isA( POLCLASS_NPC ) )
		var pd_master := pd_killer.master;
		if( !pd_master )
			var pd_master_serial := CInt( GetObjProperty( pd_killer, "master" ) );
			if( pd_master_serial )
				pd_master := SystemFindObjectBySerial( pd_master_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
			endif
		endif
		if( !pd_master )
			return 0;
		endif
		return pd_master;
	endif
	return pd_killer;

endfunction

// The mob's own MagicItemChance and tier (MagicItemLevel), rolled the way corpse loot rolls them.
// A custom NPC's CustomLoot wins, as in MakeLoot. Returns struct{ chance, level }.
function ParagonCorpseLootNumbers( pd_corpse )

	var pd_numbers := struct{ chance := 0, level := 0 };
	var pd_custom := GetObjProperty( pd_corpse, "CustomLoot" );
	if( pd_custom )
		pd_numbers.chance := RollLootNumber( pd_custom[1] );
		pd_numbers.level := ClampLootLevel( RollLootNumber( pd_custom[2] ) );
		return pd_numbers;
	endif
	var pd_elem := NpcDescElem( GetObjProperty( pd_corpse, "npctemplate" ) );
	if( pd_elem )
		pd_numbers.chance := RollLootNumber( GetConfigString( pd_elem, "Magicitemchance" ) );
		pd_numbers.level := ClampLootLevel( RollLootNumber( GetConfigString( pd_elem, "Magicitemlevel" ) ) );
	endif
	return pd_numbers;

endfunction

function ParagonMakeChest( pd_corpse, pd_info )

	var pd_chest := CreateItemInContainer( pd_corpse, "paragonchest", 1 );
	if( !pd_chest )
		// a corpse that takes no more items: the chest stands beside it
		pd_chest := CreateItemAtLocation( pd_corpse.x, pd_corpse.y, pd_corpse.z, "paragonchest", 1, pd_corpse.realm );
	endif
	if( !pd_chest )
		SysLog( "paragon: could not create the chest for " + GetObjProperty( pd_corpse, "npctemplate" ) + ": " + pd_chest.errortext );
		return 0;
	endif
	if( pd_info.chesthue )
		pd_chest.color := pd_info.chesthue;
	endif
	SetName( pd_chest, "a " + pd_info.tag + " Paragon chest" );
	SetObjProperty( pd_chest, "ParagonChest", pd_info.layer );

	// ---- item rolls: tier x the layer's share, rounded up, each at the mob's boosted item chance
	var pd_numbers := ParagonCorpseLootNumbers( pd_corpse );
	var pd_chance := CInt( pd_numbers.chance );
	if( pd_chance > 0 )
		pd_chance := pd_chance + CInt( pd_info.chance );
		if( pd_chance > 100 )
			pd_chance := 100;
		endif
	endif
	var pd_level := CInt( pd_numbers.level );
	var pd_exact := CDbl( pd_level ) * CDbl( pd_info.chestx ) - 0.001;
	var pd_rolls := 0;
	if( pd_exact > 0.0 )
		pd_rolls := CInt( pd_exact );
		if( CDbl( pd_rolls ) < pd_exact )
			pd_rolls := pd_rolls + 1;
		endif
	endif
	var pd_items := 0;
	if( pd_rolls > 0 )
		if( pd_chance > 0 )
			pd_items := MakeParagonChestItems( pd_chest, pd_rolls, pd_chance, pd_level, CInt( pd_info.bump ), CInt( pd_info.bumpmax ) );
		endif
	endif

	// ---- reward lines: every chest, then the mob's rank
	var pd_rank := CStr( pd_info.rank );
	if( pd_rank == "regular" )
		var pd_hightier := 5;
		var pd_ranks := ParagonSettings( "Ranks" );
		if( pd_ranks )
			pd_hightier := CInt( GetConfigInt( pd_ranks, "HighTier" ) );
		endif
		if( pd_level >= pd_hightier )
			pd_rank := "high";
		else
			pd_rank := "low";
		endif
	endif
	var pd_extras := ParagonRewardLines( pd_chest, CStr( pd_info.layer ) + "_all" );
	pd_extras := pd_extras + ParagonRewardLines( pd_chest, CStr( pd_info.layer ) + "_" + pd_rank );

	if( CLogOn() )
		CLogPrint( "LOOT " + GetObjProperty( pd_corpse, "npctemplate" ) + " " + pd_info.tag + " Paragon (" + pd_rank + ") tier " + pd_level
			+ " chance " + pd_chance + "% bump " + CInt( pd_info.bump ) + "% chest rolls " + pd_rolls + " -> " + pd_items + " magic items, "
			+ pd_extras + " reward items" );
	endif
	return pd_chest;

endfunction

// Rolls every "Item <objname[,objname...]> <chance %> [amount]" line of "Rewards <pd_key>".
// Returns how many lines paid out.
function ParagonRewardLines( pd_chest, pd_key )

	var pd_cfg := ParagonCfg();
	if( !pd_cfg )
		return 0;
	endif
	var pd_elem := FindConfigElem( pd_cfg, pd_key );
	if( !pd_elem )
		return 0;
	endif

	var pd_paid := 0;
	var pd_lines := GetConfigStringArray( pd_elem, "Item" );
	foreach pd_line in pd_lines
		var pd_words := SplitWords( pd_line );
		var pd_names := SplitWords( pd_words[1], "," );
		var pd_odds := CDbl( pd_words[2] );
		if( pd_names.size() and pd_odds > 0.0 )
			if( pd_odds >= 100.0 or RandomFloat( 100.0 ) < pd_odds )
				var pd_amount := 1;
				if( pd_words[3] )
					pd_amount := CInt( RandomDiceRoll( pd_words[3] ) );
					if( pd_amount < 1 )
						pd_amount := CInt( pd_words[3] );
					endif
					if( pd_amount < 1 )
						pd_amount := 1;
					endif
				endif
				var pd_objname := pd_names[ RandomInt( pd_names.size() ) + 1 ];
				var pd_item := CreateItemInContainer( pd_chest, pd_objname, pd_amount );
				if( pd_item )
					pd_paid := pd_paid + 1;
				else
					SysLog( "paragon: reward '" + pd_objname + "' x" + pd_amount + " (Rewards " + pd_key + ") was not created: " + pd_item.errortext );
				endif
			endif
		endif
	endforeach
	return pd_paid;

endfunction

// One more kill of this layer for the character, and the layer's kill titles at their milestones
// (paragon.cfg "Slayer <kills> <title>" lines, four a layer).
function ParagonCountKill( pd_info, pd_killer )

	var pd_layer := CInt( pd_info.layer );
	if( pd_layer < 1 or pd_layer > PARAGON_LAYER_MAX )
		return 0;
	endif

	var pd_kills := GetObjProperty( pd_killer, PARAGON_PROP_KILLS );
	if( TypeOf( pd_kills ) != "Array" )
		pd_kills := array{ 0, 0, 0 };
	endif
	while( pd_kills.size() < PARAGON_LAYER_MAX )
		pd_kills.append( 0 );
	endwhile
	pd_kills[pd_layer] := CInt( pd_kills[pd_layer] ) + 1;
	SetObjProperty( pd_killer, PARAGON_PROP_KILLS, pd_kills );
	var pd_slain := CInt( pd_kills[pd_layer] );

	// how many rungs of the layer's title ladder this count has reached, and the next one to earn
	var pd_ladder := ParagonSlayerLadder( pd_layer );
	var pd_reached := 0;
	var pd_next_kills := 0;
	var pd_next_title := "";
	foreach pd_rung in pd_ladder
		if( pd_slain >= pd_rung.kills )
			pd_reached := pd_reached + 1;
		elseif( !pd_next_kills )
			pd_next_kills := pd_rung.kills;
			pd_next_title := pd_rung.title;
		endif
	endforeach

	var pd_text := "You have slain a " + pd_info.tag + " Paragon. " + pd_info.tag + " Paragons slain: " + pd_slain;
	if( pd_next_kills )
		pd_text := pd_text + " of the " + pd_next_kills + " for the title " + pd_next_title;
	endif
	SendSysMessage( pd_killer, pd_text + ".", FONT_NORMAL, pd_info.hue );

	if( pd_reached > 0 )
		ParagonGrantTitle( pd_killer, pd_layer, pd_ladder, pd_reached );
	endif
	return pd_slain;

endfunction

// A kill title is earned once, when the layer's kill count reaches its milestone ("Name, Gilded Slayer").
// It is worn at once only when nothing else is in the way: no title after the name, or a lower title of the
// same layer's ladder. A title the player already wears is left alone. Either way the Skill Title Master
// offers every earned title from then on (say "title" to one), so it can be put on, taken off and put back
// (2026-12-11 review: before, a title that was not worn at once could never be worn at all).
// pd_ladder = ParagonSlayerLadder( pd_layer ), pd_reached = how many of its rungs the kill count has reached.
function ParagonGrantTitle( pd_killer, pd_layer, pd_ladder, pd_reached )

	// PARAGON_PROP_TITLE: per layer, how many rungs of its ladder have been announced
	var pd_told := GetObjProperty( pd_killer, PARAGON_PROP_TITLE );
	if( TypeOf( pd_told ) != "Array" )
		pd_told := array{ 0, 0, 0 };
	endif
	while( pd_told.size() < PARAGON_LAYER_MAX )
		pd_told.append( 0 );
	endwhile
	if( pd_reached <= CInt( pd_told[pd_layer] ) )
		return 0;
	endif
	pd_told[pd_layer] := pd_reached;
	SetObjProperty( pd_killer, PARAGON_PROP_TITLE, pd_told );

	var pd_earned := pd_ladder[pd_reached];
	var pd_title := pd_earned.title;
	SendSysMessage( pd_killer, "You have earned the title " + pd_title + "!", FONT_BOLD, 2213 );

	var pd_current := CStr( pd_killer.title_suffix );
	var pd_wear := 0;
	if( pd_current == "" )
		pd_wear := 1;
	else
		var pd_n;
		for( pd_n := 1; pd_n < pd_reached; pd_n := pd_n + 1 )
			var pd_low := pd_ladder[pd_n];
			if( pd_current == ", " + pd_low.title )
				pd_wear := 1;
			endif
		endfor
	endif
	if( pd_wear )
		pd_killer.title_suffix := ", " + pd_title;
		SendSysMessage( pd_killer, "It now shows after your name. A Skill Title Master can remove it or put it back.", FONT_NORMAL, 2213 );
	else
		SendSysMessage( pd_killer, "Say 'title' to a Skill Title Master to wear it.", FONT_NORMAL, 2213 );
	endif
	return 1;

endfunction
