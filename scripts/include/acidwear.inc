// acidwear.inc -- acid that eats worn gear (2026-12-11, Slimes rework).
// Used by the slime abilities (scripts/ai/combat/npcabilities.inc: acid spit, acid pools) and the two hit
// scripts :combat:acidtouchhit and :combat:engulfhit. Acid never destroys an item: it stops at 2 durability,
// so only normal combat wear can break the piece. Hair, beard, backpack, mount, newbie items and anything
// without durability are never touched.
//
// The including script needs include "include/client" (LAYER_*) and "include/damages" (ApplyTheDamage).

use uo;
use util;
use polsys;	// IncRevision

const ACID_BURN_DICE   := "6d6+39";	// 45 to 75; armour does not reduce it (the cloth wearer's share)
const ACID_WEAR_FLOOR  := 2;		// acid never takes an item below this durability

// Worn items acid may eat. aw_only: 0 = anything worn, 1 = armour pieces only (shields included),
// 2 = boots and leggings only (acid pools).
function AcidWornItems( aw_who, aw_only := 0 )

	var aw_out := array{};
	var aw_worn := ListEquippedItems( aw_who );
	foreach aw_item in aw_worn
		var aw_ok := 1;
		var aw_layer := CInt( aw_item.layer );
		if( aw_layer == LAYER_HAIR or aw_layer == LAYER_BEARD or aw_layer == LAYER_PACK or aw_layer == LAYER_MOUNT )
			aw_ok := 0;
		elseif( aw_item.newbie )
			aw_ok := 0;
		elseif( !aw_item.maxhp )
			aw_ok := 0;
		elseif( aw_only == 1 )
			if( !aw_item.isA( POLCLASS_ARMOR ) )
				aw_ok := 0;
			endif
		elseif( aw_only == 2 )
			if( aw_layer != LAYER_SHOES and aw_layer != LAYER_PANTS and aw_layer != LAYER_LEGS )
				aw_ok := 0;
			endif
		endif
		if( aw_ok )
			aw_out.append( aw_item );
		endif
	endforeach
	return aw_out;

endfunction

// One point of durability off one item, never below the floor. Returns 1 when the item lost a point.
function AcidWearItem( aw_who, aw_item )

	if( !aw_item )
		return 0;
	endif
	if( CInt( aw_item.hp ) <= ACID_WEAR_FLOOR )
		return 0;
	endif
	aw_item.hp := CInt( aw_item.hp ) - 1;
	IncRevision( aw_item );
	if( !aw_who.isA( POLCLASS_NPC ) )
		SendSysMessage( aw_who, "Acid eats into your " + aw_item.desc + "." );
	endif
	return 1;

endfunction

// One random eligible worn item loses a point. Returns the item, or 0 when nothing could be worn down.
function AcidWearRandom( aw_who, aw_only := 0 )

	var aw_items := AcidWornItems( aw_who, aw_only );
	if( !aw_items.size() )
		return 0;
	endif
	var aw_pick := aw_items[ RandomInt( aw_items.size() ) + 1 ];
	if( AcidWearItem( aw_who, aw_pick ) )
		return aw_pick;
	endif
	return 0;

endfunction

// The shield in hand, as combat's own test sees it (an armour item in the shield hand), or 0.
function AcidShield( aw_who )

	var aw_shield := GetEquipmentByLayer( aw_who, LAYER_HAND2 );
	if( aw_shield )
		if( aw_shield.isA( POLCLASS_ARMOR ) )
			return aw_shield;
		endif
	endif
	return 0;

endfunction

// The acid burn: straight damage of type acid, no armour, no resist roll.
function AcidBurn( aw_victim, aw_attacker )

	// 2026-12-11 (review): with no attacker (an acid pool whose creature has died) ApplyTheDamage takes the burn
	// for player-versus-player damage and cuts it to 60%. The pool burns the same with or without its owner.
	var aw_cut := 1;
	if( !aw_attacker )
		aw_cut := 0;
	endif
	return ApplyTheDamage( aw_victim, aw_attacker, CInt( RandomDiceRoll( ACID_BURN_DICE ) ), DMGID_ACID, aw_cut );

endfunction
