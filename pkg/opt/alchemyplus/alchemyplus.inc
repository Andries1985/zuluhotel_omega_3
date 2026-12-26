////////////////////////////////////////////////////////////////////////////
// alchemyplus.inc -- the Alchemy Plus crafting menu and brewing loop.
//
// 2026-12-03: replaces the old "target an ingredient, pick from a menu" flow
// in alchemyplus.src with the shared crafting menu Blacksmithy and Tinkering
// use (pkg/systems/crafting/include/craftmenu.inc). Recipes live in
// alchemyplusmenu.cfg; each one's strength/sounds still come from
// alchemyplus.cfg through its Itemtype field. Opened by:
//   - the Alchemy Machine (alchemymachine.src) -- counts as the mortar
//   - a heating stand's "Brew a Potion" (heatingstand.src) -- must be in the
//     backpack, and recipes marked NeedMortar need a Mortar and Pestle too
//
// Kept from the old flow: skill/points (skill x 15), mages pay
// CInt(amount / class bonus) of each material (min 1) and get Level 1-5
// potions, Totem/Elixir are mage-only, a Level 1-5 Tamla counts as two plain
// Tamlas, the ingredients are spent before the skill roll and the bottle only
// on success.
////////////////////////////////////////////////////////////////////////////
use uo;
use os;
use cfgfile;
use math;
use attributes;

include "include/client";
include "include/objtype";
include "include/attributes";
include "include/classes";
include "include/difficulty";
include "include/autoloop";
include "include/resourcemanager";
include ":crafting:craftmenu";

const APLUS_APPEAR_AT        := -10;
const APLUS_POINT_MULTIPLIER := 15;
const APLUS_UOBJ_MORTAR      := 0x0E9B;
const APLUS_TAMLA_FAMILY     := "Tamla Heal Potion";


// Mages pay less of every material (same divide-and-round-down as the old
// CanMakePotion); everyone else pays the listed amount (0 = no divider).
function APlus_CostDivider( character )
	if( GetObjProperty( character, CLASSEID_MAGE ) )
		return ClasseBonus( character, CLASSEID_MAGE );
	endif
	return 0;
endfunction


// Menu loop. station is the Alchemy Machine or the heating stand; at_machine
// says which (the machine counts as the mortar).
function RunAlchemyPlusGump( character, station, at_machine )

	var menu_cfg := ReadConfigFile( ":alchemyplus:alchemyplusmenu" );
	if( !menu_cfg )
		SendSysMessage( character, "The Alchemy Plus recipes could not be loaded." );
		return 0;
	endif

	var divider := APlus_CostDivider( character );

	while( 1 )
		var choice := CraftMenu_ShowCategoryGump( character, menu_cfg, "Alchemy Plus", SKILLID_ALCHEMY, APLUS_APPEAR_AT, array{}, 0, divider, 0 );
		if( !choice )
			return 0;
		endif

		var element := menu_cfg[choice];
		if( !element )
			continue;
		endif

		var notes := array{};
		if( element.NeedMortar and !at_machine )
			notes.append( "Needs a Mortar and Pestle in your backpack." );
		endif
		if( element.MaterialType == APLUS_TAMLA_FAMILY )
			notes.append( "A Level 1-5 Tamla counts as two plain Tamlas." );
		endif
		if( divider )
			notes.append( "Amounts shown are your reduced mage amounts." );
		endif

		var detail := CraftMenu_ShowDetailGump( character, menu_cfg, choice, SKILLID_ALCHEMY, "Alchemy", notes, 0, divider, 0 );
		if( !detail )
			continue;
		endif

		APlus_Brew( character, station, at_machine, element, detail, divider );
		// 2026-12-24: the menu opens again when the crafting is done
		if( !CraftMenu_StayOpen( character ) )
			return 1;
		endif
	endwhile

endfunction


// The amount of one slot this character pays for one potion: the mage
// divider, then half during a Half-Resources Power Hour (2026-12-04 - Alchemy
// Plus never halved before), then a Level 1-5 Tamla (0xff87-0xff8b) worth two
// plain ones (Worth lines in :crafting:materialfamilies) needs half as many,
// rounded up. The same steps, in the same order, as the menu's amounts and
// Make Max, so the menu and the brew loop agree.
function APlus_SlotCost( character, slotType, amount, request, divider, category )
	var cost := CraftMenu_ScaleCost( amount, divider, 0 );
	cost := CraftMenu_PowerHourCost( character, cost, category );
	return CraftMenu_WorthCost( slotType, request, cost );
endfunction


function APlus_HasMortar( character, at_machine, element )
	if( at_machine or !element.NeedMortar )
		return 1;
	endif
	if( FindObjtypeInContainer( character.backpack, APLUS_UOBJ_MORTAR ) )
		return 1;
	endif
	return 0;
endfunction


// The potion objtype for this recipe at this mage level (same strength-based
// level formula the old flow used).
function APlus_PotionFor( character, itemtype, data )
	var level := 0;
	if( GetObjProperty( character, CLASSEID_MAGE ) )
		var pstr := CInt( data.strength );
		if( pstr )
			level := CInt( pstr * ClasseBonus( character, CLASSEID_MAGE ) ) - pstr;
			if( level < 1 )
				level := 1;
			endif
		endif
	endif
	return APlus_ReturnTruePotion( itemtype, level );
endfunction


// The brewing loop. AutoLoop's count was already set by
// CraftMenu_ShowDetailGump -- don't call AutoLoop_init here.
// 2026-12-10: dropped the unused 'key' param (the recipe arrives in element/detail)
function APlus_Brew( character, station, at_machine, element, detail, divider )

	var data_cfg := ReadConfigFile( ":alchemyplus:alchemyplus" );
	var data := data_cfg[CInt(element.Itemtype)];
	if( !data )
		SendSysMessage( character, "That recipe is missing its potion data." );
		AutoLoop_finish();
		return 0;
	endif

	// Slot table: type, listed amount, chosen request, and whether it is the
	// empty bottle (spent only on success).
	var slots := array{};
	slots.append( struct{ type := element.MaterialType,  amount := element.Material,  req := detail.slot1 } );
	if( element.Material2Type )
		slots.append( struct{ type := element.Material2Type, amount := element.Material2, req := detail.slot2 } );
	endif
	if( element.Material3Type )
		slots.append( struct{ type := element.Material3Type, amount := element.Material3, req := detail.slot3 } );
	endif
	if( element.Material4Type )
		slots.append( struct{ type := element.Material4Type, amount := element.Material4, req := detail.slot4 } );
	endif

	var skill := CInt( element.Skill );
	var made := 0;

	while( AutoLoop_more() and !character.dead )

		if( !APlus_HasMortar( character, at_machine, element ) )
			SendSysMessage( character, "You need a Mortar and Pestle in your backpack to make that." );
			break;
		endif
		if( !at_machine )
			if( !station or !IsOnPlayer( character.backpack, station ) )
				SendSysMessage( character, "The heating stand has to be in your backpack." );
				break;
			endif
		else
			// 2026-12-03 (review): the machine is also the mortar, so walking away
			// has to stop the batch.
			if( !station or Distance( character, station ) > 2 )
				SendSysMessage( character, "You moved too far from the Alchemy Machine." );
				break;
			endif
		endif

		// Work: three beats, like the old heating stand.
		var i;
		for( i := 1; i <= 3; i := i + 1 )
			if( data.worknoise )
				PlaySoundEffect( character, CInt(data.worknoise) );
			endif
			PerformAction( character, ANIM_SALUTE );
			Sleep( 1 );
		endfor

		// Confirm every material (bottle included) right before charging, then
		// spend the ingredients -- the bottle waits for a successful roll.
		var reqs := array{ 0, 0, 0, 0 };
		var costs := array{ 0, 0, 0, 0 };
		var s;
		for( s := 1; s <= len(slots); s := s + 1 )
			reqs[s] := slots[s].req;
			costs[s] := APlus_SlotCost( character, slots[s].type, slots[s].amount, slots[s].req, divider, element.Category );
		endfor
		var free_craft := RaceFreeCraft( character );	// 2026-12-17
		if( !HasCraftingResources( character, reqs[1], costs[1], reqs[2], costs[2], reqs[3], costs[3], reqs[4], costs[4] ) )
			SendSysMessage( character, "You no longer have the materials for that." );
			break;
		endif

		var bottle_slot := 0;
		var spent_ok := 1;
		for( s := 1; s <= len(slots); s := s + 1 )
			if( CInt(slots[s].req.objtype) == UOBJ_EMPTY_BOTTLE )
				bottle_slot := s;
			elseif( !CraftCharge( character, reqs[s], costs[s], free_craft ) )
				spent_ok := 0;
				break;
			endif
		endfor
		if( !spent_ok )
			SendSysMessage( character, "You no longer have the materials for that." );
			break;
		endif

		sendDiff( character, skill );

		if( CheckSkill( character, SKILLID_ALCHEMY, skill, skill * APLUS_POINT_MULTIPLIER ) )
			if( data.makenoise )
				PlaySoundEffect( character, CInt(data.makenoise) );
			endif

			if( bottle_slot )
				if( !CraftCharge( character, reqs[bottle_slot], 1, free_craft ) )
					SendSysMessage( character, "You have no empty bottle to pour it into, and the mixture is lost." );
					break;
				endif
			endif

			var potion := CreateItemInBackpack( character, APlus_PotionFor( character, CInt(element.Itemtype), data ), 1 );
			if( !potion )
				SendSysMessage( character, "Your backpack is full." );
				break;
			endif
			made := made + 1;
			SendSysMessage( character, "You make " + element.Name + " and put it in your pack." );
		else
			if( data.failnoise )
				PlaySoundEffect( character, CInt(data.failnoise) );
			endif
			SendSysMessage( character, "The mixture spoils and the ingredients are lost." );
		endif

	endwhile

	AutoLoop_finish();
	return made;

endfunction


///////////////////////////////////////////////////////////////////////
// Toadstool - 20/04/2012 (moved here from alchemyplus.src 2026-12-03)
//
// APlus_ReturnTruePotion() - Workaround stacking script for POL093
//			Each type of potion can have a 'ByTrueMage' prop
//			This prop is destroyed when stack with other
//			potions with different props.
//			Had to create new potions for EVERY single possible
//			potion combination up to level 5 mage...
//
// Returns: an objtype
//
// Renamed from ReturnTruePotion: alchemyfunctions.inc has its own function
// of that name for the plain potions.
//////////////////////////////////////////////////////////////////////////
function APlus_ReturnTruePotion(itemtype, level)

// Unlike the normal alchemy function, this one HAS to return a valid potion type.
// 0 level means return the base potion type (no ByTrueMage bonus)

var type;

case (itemtype)

//invis potion
		23:
		case (level)
			0:
			default: type := 0xff95;
		endcase

//Phandels Fine Int
		24:
		case (level)
			0: type := 0xff4e;
			1: type := 0xff4f;
			2: type := 0xff50;
			3: type := 0xff51;
			default: type := 0xff51; // Only situation when default is called is if the level is HIGHER, so it's maxed at level 5 mage atm
		endcase

//Phandels Fab Int
		25:
		case (level)
			0: type := 0xff52;
			1: type := 0xff53;
			2: type := 0xff54;
			3: type := 0xff55;
			5: type := 0xff56;
			6: type := 0xff57;
			default: type := 0xff57;
		endcase

//Phandels Fan Int
		26:
		case (level)
			0: type := 0xff59;
			1: type := 0xff5a;
			3: type := 0xff5b;
			5: type := 0xff5c;
			7: type := 0xff5d;
			9: type := 0xff5e;
			default: type := 0xff5e;
		endcase

//Lesser Meg Inv
		27:
		case (level)
			0: type := 0xff62;
			1: type := 0xff63;
			2: type := 0xff64;
			3: type := 0xff65;
			4: type := 0xff66;
			5: type := 0xff67;
			default: type := 0xff67;
		endcase

//Meg Inv
		28:
		case (level)
			0: type := 0xff68;
			2: type := 0xff69;
			4: type := 0xff6a;
			6: type := 0xff6b;
			8: type := 0xff6c;
			10: type := 0xff6d;
			default: type := 0xff6d;
		endcase

//Greater Meg Inv
		29:
		case (level)
			0: type := 0xff6e;
			3: type := 0xff6f;
			6: type := 0xff70;
			9: type := 0xff71;
			12: type := 0xff72;
			15: type := 0xff73;
			default: type := 0xff73;
		endcase

//Grand Mage Ref
		30:
		case (level)
			0: type := 0xff74;
			2: type := 0xff75;
			4: type := 0xff76;
			6: type := 0xff77;
			7: type := 0xff78;
			8: type := 0xff79;
			default: type := 0xff79;
		endcase

//Homeric might
		31:
		case (level)
			0: type := 0xff7a;
			1: type := 0xff7b;
			2: type := 0xff7c;
			3: type := 0xff7d;
			4: type := 0xff7e;
			5: type := 0xff7f;
			default: type := 0xff7f;
		endcase

//Greater Homeric might
		32:
		case (level)
			0: type := 0xff80;
			2: type := 0xff81;
			4: type := 0xff82;
			6: type := 0xff83;
			9: type := 0xff84;
			11: type := 0xff85;
			default: type := 0xff85;
		endcase

//Tamla
		33:
		case (level)
			0: type := 0xff86;
			2: type := 0xff87;
			4: type := 0xff88;
			6: type := 0xff89;
			8: type := 0xff8a;
			10: type := 0xff8b;
			default: type := 0xff8b;
		endcase

//Taints minor trans
		34:
		case (level)
			0: type := 0xff8c;
			1: type := 0xff8d;
			default: type := 0xff8d;
		endcase

//Taints major trans
		35:
		case (level)
			0: type := 0xff8e;
			1: type := 0xff8f;
			2: type := 0xff90;
			default: type := 0xff90;
		endcase

//Totem - mage bonus isn't used hatching totem at all
		36:
		case (level)
			0:
			default: type := 0xff92;
		endcase

//Elixer - uses exact same script as totem
		37:
		case (level)
			0:
			default: type := 0xff93;
		endcase

//Dispel potion - this has no strength prop.
		38:
		case (level)
			0:
			default: type := 0xff94;
		endcase

//Rebirth potion - this has no strength prop.
		39:
		case (level)
			0:
			default: type := 0xffa2;
		endcase

		default: //Broadcast("Error in alchemy package with potion "+itemtype, 3, 57);

endcase

return type;

endfunction
