/////////////////
// tinkeringfunctions.inc
//
// RunTinkeringGump and everything else tinkering.src's tool program used to
// contain except MakeTinkerItems itself -- split out (crafting-station
// rollout, 2026-09-12) so a double-click entry point OTHER than a tinker tool
// (Tinkering stations, and the Glassblowing Table's light-toggle wrapper in
// pkg/items/lighting/glassblowing/use.src) can open the same gump. Include
// files can't contain a program block, which tinkering.src has
// (MakeTinkerItems), so this had to move into its own .inc instead of being
// included directly.
////////////////

use uo;
use cfgfile;
use os;
use math;

include ":mdgumps:yesNo";
include "include/client";
include "include/objtype";
include "include/dotempmods";
include "include/drinkpotion";
include "include/itemutil";
include "include/classes";
include "include/random";
include "include/autoloop";
include "include/attributes";
include "include/difficulty";
include ":crafting:craftingfunctions";
include "include/resourcemanager";
include ":crafting:craftmenu";
include ":traps:canSetTrap";	// 2026-12-21 (review): CanSetTrapHere for SetTrap
include ":achievements:include/achcount";	// 2026-12-27: achievements

const CARPENTER_SOUND	:= 0x23e;
const UOBJECT_CHEST	:= 0x0e42;
const UOBJECT_POISON_POTION := 0x0f0a;
const UOBJECT_PURPLE_POTION := 0x0f0d;
const EXPLOSION_SOUND	:= 0x208;
const EXPLOSION_ANIM	:= 0x36b0;
const POISON_SOUND 	:= 0x247;
const HIT_ACTION	:= 0x148b;

const DIVIDER		:= 4;
const APPEAR_AT		:= -10;
const POINTS_MULTIPLIER	:= 10;
const TINKER_LOCKABLE	:= 90;
const FAME_BONUS	:= 10;

// Non-objtype button-id sentinels for the category gump's Options. All real
// recipe objtypes in tinker.cfg are well under this.
// TK_BTN_POTIONKEG retired 2026-09-15 -- Potion Keg assembly moved to the
// Multi-Item Crafting System (Artificer's Toolbox/Cooper's Bench), see
// pkg/items/toolbox/config/barrelparts.cfg. TryToMakePotionKeg removed below.
const TK_BTN_TOTEM	:= 900022;
const TK_BTN_TRAP	:= 900023;

// 2026-09-15: package-qualified, NOT a bare name -- see the matching note in
// pkg/std/blacksmithy/blacksmithgump.inc's smith_cfg. A bare "tinker" resolves
// against exec.prog()->pkg (the ACTUALLY EXECUTING program's package), which
// is wrong for any cross-package station caller of this shared .inc (e.g.
// Glassblowing's toggle-and-open wrapper) -- it silently returned an error/
// empty cfg for those, showing zero categories/recipes in the gump.
var tinker_cfg	:= ReadConfigFile( ":tinkering:tinker" );
// tinker.cfg's own Category/MaterialType fields drive the gump now (see
// craftmenu.inc) -- Log/Ingot Difficulty/Quality still live in Carpentry's
// and Blacksmithy's own resource tables, the same ones Bowcraft/Blacksmithy
// already reuse for their own material selection (CraftMenu_GetFamily-
// QualityDifficulty reads them directly, but TryToMakeItem below still needs
// carpentry_cfg/blacksmithy_cfg for the statues' wood-or-ore second material).
var carpentry_cfg   := ReadConfigFile( ":carpentry:carpentry" );
var blacksmithy_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );


// Top-level loop: category/selection gump -> detail gump -> back to top,
// until the player crafts something, picks an Option, or closes out
// entirely. The gump flow itself lives in the shared craftmenu.inc -- this
// is just the tinkering-specific wiring: Potion Keg/Totem/Trap handling, and
// dispatching a completed pick into TryToMakeItem below.
exported function RunTinkeringGump( character )

	while( 1 )
		var extra_options := array{
			struct{ label := "Make Obsidian Totem", value := TK_BTN_TOTEM },
			struct{ label := "Set a Trap", value := TK_BTN_TRAP }
		};
		var choice := CraftMenu_ShowCategoryGump( character, tinker_cfg, "Tinkering", SKILLID_TINKERING, APPEAR_AT, extra_options, DIVIDER );
		if( !choice )
			return;
		endif

		if( choice == TK_BTN_TOTEM )
			SendSysmessage( character, "Select the obsidian." );
			var obs := Target( character, TGTOPT_CHECK_LOS );
			if( !obs )
				return;
			endif
			if( obs.objtype != UOBJ_OBSIDIAN )
				SendSysMessage( character, "That's not obsidian." );
				return;
			endif
			if( Accessible(character, obs) and ReserveItem(obs) )
				MakeTotem( character, obs );
			endif
			return;
		endif

		if( choice == TK_BTN_TRAP )
			SendSysmessage( character, "What would you like to trap?" );
			var chest := Target( character, TGTOPT_CHECK_LOS );
			if( chest and Accessible(character, chest) and ReserveItem(chest) )
				SetTrap( character, chest );
			endif
			return;
		endif

		var element := tinker_cfg[choice];
		if( !element )
			continue;
		endif

		var detail := CraftMenu_ShowDetailGump( character, tinker_cfg, choice, SKILLID_TINKERING, "Tinkering", array{}, DIVIDER );
		if( !detail )
			continue;
		endif

		TryToMakeItem( character, detail.slot1, choice, detail.slot2 );
		// 2026-12-24: the menu opens again when the crafting is done
		if( !CraftMenu_StayOpen( character ) )
			return;
		endif
	endwhile

endfunction


function TryToMakeComplex( character , use_on , to_be_done_objtype , needed_objtype , sfx );

	var itemname;
	var points;
	var skill;
	var have_it;
	var have_it_qual := 1;

	if( needed_objtype )
		have_it := FindObjtypeInContainer( character.backpack , needed_objtype );
		if( !have_it )
			return;
		endif
		// 2026-12-21 (review): held for the whole job, so it can't be moved away during the delay.
		if( !ReserveItem( have_it ) )
			SendSysMessage( character , "That is being used." );
			return;
		endif
		have_it_qual := have_it.quality;
	endif

	var element := FindConfigElem( tinker_cfg , to_be_done_objtype );
	if( element )
	   	itemname := element.Name;
		skill 	 := element.Skill;
	else
		return;
	endif

	points	:= Cint( skill * POINTS_MULTIPLIER );

	_Play_Sound( character , sfx );

	sendDiff( character , skill );

	// 2026-12-21 (review): one of each part is taken, here and once, whatever the
	// outcome below. This used to destroy both whole stacks. The first part may be
	// gone after the take, so what the product inherits is read before it.
	var part_quality := use_on.quality;
	var part_color := use_on.color;
	var part_objtype := use_on.objtype;
	if( !SubtractAmount( use_on , 1 ) )
		SendSysMessage( character , "You no longer have the parts for that." );
		return;
	endif
	if( needed_objtype )
		if( !SubtractAmount( have_it , 1 ) )
			SendSysMessage( character , "You no longer have the parts for that." );
			return;
		endif
	endif

	if( CheckSkill( character , SKILLID_TINKERING , skill , points ) )

		var theitem := CreateItemInBackpack( character , to_be_done_objtype );
		if( !theitem )
			SendSysMessage( character , "Error in creation process please report this bug to staff." );
			return;
		endif
		ACH_Count( character, "craft.tinkering" );	// 2026-12-27: achievements

		theitem.movable := 1;
		var item_cfg	:= ReadConfigFile( ":*:itemdesc" );
		// Not Needed since price calculated in vendor AI based on quality
		// var sell_price := item_cfg[to_be_done_objtype].VendorBuysFor;

		var result_qual := Cint( ( part_quality + have_it_qual ) / 2 );
		if( theitem.quality )
			if( result_qual )
				theitem.quality := result_qual;
			endif
		endif

		var excep_ch	:= 10;
	  	if( GetObjProperty( character , CLASSEID_CRAFTER ) )
			excep_ch := Cint( excep_ch * ClasseBonus( character , CLASSEID_CRAFTER ) );
		else
			skill := skill + 20;
		endif

		if( skill < 90 )
			skill := 90;
		endif

		if( element.Exceptional and (GetObjProperty(character, "ForceExceptional") or ((Random(100) < excep_ch) and CheckSkill( character , SKILLID_TINKERING , skill , 0 ))) )
			if( theitem.quality )
				//Made something Exceptional
				// 2026-09-01: now shares the same helper bowcraft.src uses instead
				// of its own inline copy of this formula.
				var multiplier := CalcExceptionalQualityMultiplier( character, GetObjProperty( character, CLASSEID_CRAFTER ) );
				var newquality := Cint(theitem.quality * multiplier);
				newquality := Cdbl(newquality);
				newquality := newquality / 100;
				theitem.quality := newquality;
			endif

			itemname := "Exceptional " + itemname;
//			if( YesNo( character , "Add Builder Mark?" ) )
					SetObjProperty( theitem , "CraftedBy" , character.name );
//			endif

			/* Not needed since SellPrice calculated on quality now in vendor AI
			if( sell_price )
				theitem.buyprice := Cint( sell_price * 2 );
			endif
			*/
			SendSysmessage( character , "You make an exceptional item and put it in your pack" );
			SetObjProperty( theitem , "IsExceptional" , 1 );
			if( skill >= 130 )
				SendSysmessage( character , "This masterpiece will make you famous around the world." );
				AwardFame( character , FAME_BONUS );
			elseif( GetObjProperty( character , CLASSEID_CRAFTER ) and skill >= 110 )
				SendSysmessage( character , "This masterpiece will make you famous around the world." );
				AwardFame( character , FAME_BONUS );
			endif
		else

			SendSysmessage( character , "You create the item and place it in your pack." );
		endif

		if( part_objtype == UOBJ_GOLD_INGOT )
			theitem.color := GOLD_COLOR;
		else
			theitem.color := part_color;
		endif

		SetObjProperty( theitem , "BaseName" , itemname );
		SetName( theitem , itemname );

	else
		SendSysmessage( character , "You fail to create the item and destroy the material." );

	endif

endfunction


function _Play_Sound( who , sfx )

	PlaySoundEffect( who , sfx );
	Sleep (2);
	PlaySoundEffect( who , sfx );
	Sleep (2);
	if( !GetObjProperty( who, CLASSEID_CRAFTER ))
		PlaySoundEffect( who , sfx );
		Sleep (2);
	endif

endfunction


// item is the recipe's own key/objtype (a plain number, as returned by
// CraftMenu_ShowCategoryGump/ShowDetailGump) -- category browsing, recipe
// visibility, and material defaulting/picking are all handled by the shared
// craftmenu.inc now; this only does the tinkering-specific craft attempt.
function TryToMakeItem( character , resourceRequest , item , slot2Request := 0 )

	var material;
	var itemname;
	var give_deed;
	var deedname;

	var element := FindConfigElem( tinker_cfg , item );
	if( element )
		material := element.Material;
		deedname := element.Name;
	else
		return;
	endif

	// Crystal Items (Metal: Crystal Items) need an Elven Anvil/Forge nearby --
	// this used to gate the OLD submenu itself (choice==29) before any
	// individual recipe was even shown; now it's a craft-time gate instead,
	// same idea as Carpentry's NearASoulforge check.
	if( element.Category == "Ingot: Crystal Items" ) // 2026-12-11: Metal:/Wood: categories renamed Ingot:/Log: to match Carpentry
		if( !NearAnElvenAnvilOrForge(character) )
			SendSysMessage(character,"You must be closer to an Elven Anvil or Forge!");
			return;
		endif
	endif

	var sfx;
	case( element.MaterialType )
		"Log":		sfx := CARPENTER_SOUND;
		"Ingot":	sfx := SFX_ANVIL;
		"Glass":	sfx := SFX_GLASSBREAK4;
		"Clay":		sfx := SFX_HAMMER;
		default:	sfx := CARPENTER_SOUND;
	endcase

	// Difficulty this specific resolved material (whichever wood/ore ended
	// up in resourceRequest -- default or hand-picked) contributes to the
	// skill roll below -- 0 for Glass/Clay, which don't have a quality table.
	var resource_diff := CraftMenu_GetFamilyQualityDifficulty( element.MaterialType, CInt(resourceRequest.objtype) );
	if( GetEffectiveSkill( character , SKILLID_TINKERING ) < resource_diff )
		SendSysmessage( character, "You aren't skilled enough to make anything with this yet." );
		return;
	endif

	// Second material, from the crafting window's slot 2 (Material2/
	// Material2Type in tinker.cfg). 2026-12-11: both used to be Target()
	// prompts, the gem one on every craft of a Make Max run.
	//   "Log or Ingot" (statues): wood or ore, gated by that material's own
	//     craft skill (Carpentry for logs, Blacksmithy for ingots) on top of
	//     Tinkering; its name/hue is what ends up on the item, not the clay.
	//   "Gem" (jewelry): one gem of any kind, a plain ingredient.
	var material2 := CInt( element.Material2 );
	var secondaryRequest := 0;
	var names_from_slot2 := 0;
	var skillid2 := 0;
	var skill2;
	var points2;

	if( material2 )
		secondaryRequest := slot2Request;
		if( !secondaryRequest )
			SendSysmessage( character , "You don't have the " + Lower( element.Material2Type ) + " for this item." );
			return;
		endif

		if(GetGlobalProperty("PHC") || GetObjProperty(character, "#PPHC"))
			material2 := CInt(Ceil(material2/2.0)); // 2026-09-21: /2.0, see the note below
		endif

		if( element.Material2Type == CRAFTMENU_FAMILY_LOG_OR_INGOT )
			names_from_slot2 := 1;
			var use_with_diff;
			if( IsLog( secondaryRequest ) )
				skillid2 := SKILLID_CARPENTRY;
				use_with_diff := carpentry_cfg[secondaryRequest.objtype].Difficulty;
			elseif( IsIngot( secondaryRequest ) )
				skillid2 := SKILLID_BLACKSMITHY;
				use_with_diff := blacksmithy_cfg[secondaryRequest.objtype].Difficulty;
			else
				SendSysmessage( character , "That must be wood or metal ore." );
				return;
			endif

			skill2 := element.CoSkill + CInt( use_with_diff / DIVIDER );
			if( skill2 < 1 )
				skill2 := 1;
			elseif( skill2 > 150 )
				skill2 := 150;
			endif

			if( GetEffectiveSkill( character , skillid2 ) < skill2 )
				SendSysmessage( character , "You aren't skilled enough with that material to use it here." );
				return;
			endif

			points2 := CInt( (skill2 + CInt(material2 / 3)) * POINTS_MULTIPLIER / 3 );
		endif

		if( GetAvailableResource(character, secondaryRequest).total < material2 )
			SendSysmessage( character , "You don't have enough of that material." );
			return;
		endif
	endif

	var skill := element.Skill + CInt( resource_diff / DIVIDER );
	if( skill < 1 )
		skill := 1;
	elseif( skill > 150 )
		skill := 150;
	endif
	var points	:= CInt( (skill + element.Material) * POINTS_MULTIPLIER );

	//Require half resources during Crafting PH
	// 2026-09-21: /2.0, not /2 -- int/int is whole-number division in the engine,
	// so Ceil had nothing left to round: 1 became 0 (lockpicks, cutlery and mugs
	// were free in a Power Hour) and 25 became 12.
	craft_half_cost := CraftHalfCostNow( character );	// 2026-12-24
	if( craft_half_cost )
		material := CInt(Ceil(material/2.0));
	endif

	var excep_ch := 10;
	var excep_diff	:= skill;

	if( GetObjProperty( character, CLASSEID_CRAFTER ) )
		excep_ch := Cint( excep_ch * ClasseBonus( character, CLASSEID_CRAFTER ) );
		excep_diff += 20;
	else
		excep_diff += 40;
	endif

	if( excep_diff < 90 )
		excep_diff := 90;
	endif



	LeaseResource( character, resourceRequest, material );
	if( material2 )
		LeaseResource( character, secondaryRequest, material2 );
	endif

	// Loop count was already fixed by CraftMenu_ShowDetailGump
	// (AutoLoop_initFixed for Make Max/Now, or AutoLoop_init with a capped
	// maxx for Make Number) -- do NOT call AutoLoop_init again here, it
	// would overwrite that count (e.g. turning Make Now's fixed 1 back into
	// an "ask every time" prompt).
	while( AutoLoop_more() && GetAvailableResource(character, resourceRequest).total >= material && (!material2 || GetAvailableResource(character, secondaryRequest).total >= material2) && NOT character.dead)

		sendDiff( character , skill );
		if( skillid2 )
			sendSecDiff( character , skill2 );
			CheckSkill( character , skillid2 , skill2 , points2 );
		endif

		itemname := element.Name;
		deedname := element.Name;
		give_deed := element.MakeDeed;

		_Play_Sound( character , sfx );

		var namingResource := resourceRequest;
		if( names_from_slot2 )
			namingResource := secondaryRequest;
		endif

		if( CheckSkill( character , SKILLID_TINKERING , skill , points ) )

			// 2026-09-21: consume first and honour the result (see
			// HasCraftingResources in resourcemanager.inc). This used to create
			// the item, then consume with the result ignored, so materials
			// lifted out of the pack during _Play_Sound gave a free item.
			var free_craft := RaceFreeCraft( character );	// 2026-12-17
			if( !HasCraftingResources( character, resourceRequest, material, secondaryRequest, material2 ) )
				SendSysMessage( character, "You no longer have the materials for that." );
				break;
			endif
			if( !CraftCharge( character, resourceRequest, material, free_craft ) )
				break;
			endif
			if( material2 )
				if( !CraftCharge( character, secondaryRequest, material2, free_craft ) )
					break;
				endif
			endif

			var theitem;
			// 2026-12-04 (beta logs): not every ingot type has an entry in tinker.cfg.
			var cprops := array{};
			var resource_elem := tinker_cfg[resourceRequest.objtype];
			if( resource_elem )
				cprops := GetConfigStringArray( resource_elem, "CProp" );
			endif
			var randomchance := Random(150);

			// 2026-12-12: honour the recipe's Exceptional flag (line 200 always did).
			// Exceptional 0 items (bottles, gears, scrolls...) were rolling it, and the
			// IsExceptional/CraftedBy CProps kept them from stacking with plain ones.
			if( element.Exceptional and (GetObjProperty(character, "ForceExceptional") or (( randomchance < excep_ch ) && CheckSkill( character, SKILLID_TINKERING, excep_diff, 0 ))) )

				//Made something Exceptional
				if( give_deed )
					var product_desc := GetItemDescriptor(CInt(give_deed));
					ApplyMaterialPropertiesDeed(product_desc, namingResource, 1, character, SKILLID_TINKERING, deedname);
					theitem := CreateItemInBackpack( character , product_desc );
					itemname := GetObjProperty( theitem , "DeedName" );
					SetName( theitem, itemname );
					IncRevision(theitem);
				else
					//Non Deed Item
					var product_desc := GetItemDescriptor(CInt(item));
					ApplyMaterialProperties(product_desc, namingResource, 1, character, SKILLID_TINKERING);
					theitem := CreateItemInBackpack( character , product_desc );
					IncRevision(theitem);
				endif

				if( skill >= 130 )
					SendSysmessage( character , "This masterpiece will make you famous around the world." );
					AwardFame( character , FAME_BONUS );
				elseif( GetObjProperty( character , CLASSEID_CRAFTER ) and skill >= 110 )
					SendSysmessage( character , "This masterpiece will make you famous around the world." );
					AwardFame( character , FAME_BONUS );
				endif
			else
				//Failed to make Exceptional, make normal item
				if( give_deed )
					var product_desc := GetItemDescriptor(CInt(give_deed));
					ApplyMaterialPropertiesDeed(product_desc, namingResource, 0, character, SKILLID_TINKERING, deedname);
					theitem := CreateItemInBackpack( character , product_desc );
					itemname := GetObjProperty( theitem , "DeedName" );
					SetName( theitem, itemname );
					IncRevision(theitem);
				else
					//Non Deed Item
					var product_desc := GetItemDescriptor(CInt(item));
					// 2026-12-22: plain glassware (empty bottles, empty flasks) keeps its normal colour
					// and quality, or it doesn't stack with bought ones
					if( element.Exceptional or resourceRequest.objtype != UOBJ_GLASS )
						ApplyMaterialProperties(product_desc, namingResource, 0, character, SKILLID_TINKERING);
					endif
					theitem := CreateItemInBackpack( character , product_desc );
					IncRevision(theitem);
					//itemname := GetObjProperty( theitem , "BaseName" );
				endif
				SendSysmessage( character, "You create the item and place it in your pack." );
			endif

			// Materials were already charged once above.
			if( !theitem )
				SendSysmessage( character, "Your backpack is full." );
				break;
			endif
			ACH_Count( character, "craft.tinkering" );	// 2026-12-27: achievements

			if( resourceRequest.objtype != UOBJ_GLASS and resourceRequest.objtype != UOBJ_CLAY )
				if( resourceRequest.objtype == UOBJ_GOLD_INGOT )
					theitem.color := GOLD_COLOR;
				endif
			endif

			theitem.hp := theitem.maxhp;
			if(GetObjProperty(theitem, "IsExceptional"))
				if(theitem.hitscript)
					//was *12.. changed to *8
					theitem.speed_mod := Cint(ClasseBonus(character, CLASSEID_CRAFTER)*8); //18 at 6, 15 at 5 etc
				elseif(theitem.ar)
					// maybe something for armor too?
				endif
			endif
		else
			var tink := GetEffectiveSkill( character , SKILLID_TINKERING );
			var destroy_pct := 75 - Cint( tink / 2 );
			if( GetObjProperty( character , CLASSEID_CRAFTER ) )
				destroy_pct := Cint( destroy_pct / ClasseBonus( character , CLASSEID_CRAFTER ) );
			endif

			if( destroy_pct > 50 )
				destroy_pct	:= 50;
			endif

			var destroy	:= Cint( material * destroy_pct / 100 );
			if( destroy < 1 )
				destroy	:= 1;
			endif

			ConsumeResource( character , resourceRequest , destroy );

			if( material2 )
				var destroy2 := Cint( material2 * destroy_pct / 100 );
				if( destroy2 < 1 )
					destroy2 := 1;
				endif
				ConsumeResource( character , secondaryRequest , destroy2 );
			endif

			SendSysmessage( character , "You destroyed some resources." );
		endif

		if( !ExtendResourceLease(resourceRequest, character, material) )
			break;
		endif
		if( material2 and !ExtendResourceLease(secondaryRequest, character, material2) )
			break;
		endif

	endwhile
	ReleaseResourceLease(resourceRequest);
	if( material2 )
		ReleaseResourceLease(secondaryRequest);
	endif
	AutoLoop_finish();

endfunction


function SetTrap( character , chest )

	var cfg_id;
	var skill;
	var strength;
	var trap_type;
	var retval;
	var poison_level;
	var trap_item;

	if (!GetObjProperty( chest , "lockable" )) // || chest.Lockable<>1 )
		SendSysMessage( character, "You can trap only lockable containers." );
		return;
	endif

	if( chest.usescript )
		if( chest.usescript == ":traps:traps" )
			SendSysMessage( character , "This is already trapped." );
			return;
		else
			SendsysMessage( character , "You can trap this." );
			return;
		endif
	endif

	SendSysMessage( character, "Trap with what?" );
	trap_item := Target( character , TGTOPT_CHECK_LOS );

	if( !trap_item )
		SendSysmessage( character , "Canceled." );
		return;
	endif

	if( !Accessible( character , trap_item ) )
		SendSysmessage( character , "You can't reach that!" );
		return;
	endif

	// 2026-12-21 (review): the house and reach checks the other two ways of setting a
	// trap already have. A chest in someone else's house could be trapped or blown up.
	if( Distance( character , chest ) > 2 )
		SendSysmessage( character , "That is too far away." );
		return;
	endif
	if( !CanSetTrapHere( character , chest ) )	// sends its own message
		return;
	endif

	if( !ReserveItem( trap_item ) )
		return;
	endif

	if (trap_item.graphic == UOBJECT_POISON_POTION)
		cfg_id := 0xffff;
		strength := GetPotionStrength( trap_item );
		trap_type := 2;

	elseif(trap_item.graphic == UOBJECT_PURPLE_POTION )
		strength := GetPotionStrength( trap_item );
		cfg_id := 0xfffe;
		trap_type := 3;

	elseif( trap_item.objtype == 0x1bfb )
		cfg_id := 0xfffd;
		strength := 1;
		trap_type := 1;

	else
		SendSysmessage (character, "I don't know how to use these items together");
		return;
	endif

	var element := FindConfigElem( tinker_cfg , cfg_id );

	if( element )
		skill := element.Skill;
	else
		// 2026-12-22: ended without a word
		SendSysmessage (character, "I don't know how to use these items together");
		return;
	endif

	var points := Cint( skill * POINTS_MULTIPLIER );
	SubtractAmount( trap_item , 1 );

	sendDiff( character , skill );

	if( CheckSkill( character , SKILLID_TINKERING , skill , points ) )
		//var permanent;
		var tinkering := GetEffectiveSkill( character , SKILLID_TINKERING );
		if( tinkering < 40 )
			strength := strength - 1;
		elseif( tinkering < 80 )
			strength := strength;
		elseif( tinkering < 120 )
			strength := strength + 1;
		else
			strength := strength + 2;
		endif

		if( GetObjProperty( character , CLASSEID_CRAFTER ) )
			strength := strength + 1;
//		if( Random(200) < tinkering )
//				SetObjProperty( chest , "keep" , 1 );
//				permanent := 1;
//			endif

		elseif( strength <= 0 )
			strength := 1;
		endif

		// 2026-12-21 (review): the trap item was taken a second time here.
		SetObjProperty( chest , "Trap_Type" , trap_type );	// 2026-12-24: a number, was text and the trap never fired
		SetObjProperty( chest , "Trap_Strength" , strength );
		SetObjProperty( chest , "Trapped_By" , character.serial );
		//if( permanent )
		//	SendSysmessage( character , "You made the trap permanent!" );
		//else
			SendSysmessage( character , "The trap is set successfully" );
		//endif
		chest.usescript := ":traps:traps";
	else
		var results := Random(5) + 1;
		if (results == 1)
			var the_damage := (Random(30) + 1) * strength;

			if (trap_type == 1)
				SendSysmessage( character , "You fail and harm yourself!");
				ApplyDamage( character , the_damage );
				DestroyItem( chest );

			elseif (trap_type == 2)
				SetPoison( character , strength , "You fail, and poison yourself!" );
				DestroyItem( chest );
			else
				SendSysmessage( character , "You fail, and set off the explosion!" );
				PlayObjectCenteredEffect( character ,  EXPLOSION_ANIM , 5 , 0 );
				PlaySoundEffect( character, EXPLOSION_SOUND );
				ApplyDamage( character , the_damage );
				DestroyItem( chest );
			endif
		else
			SendSysmessage(character, "You failed to place the trap");
		endif
	endif

endfunction


function MakeTotem( me , it )
	var material := 100;
	//Require half resources during Crafting PH
	if(GetGlobalProperty("PHC") || GetObjProperty(me, "#PPHC"))
		material := CInt(Ceil(material/2.0)); // 2026-09-21: /2.0, see MakeTinkerItems
	endif

	if( it.amount < material )
		sendsysmessage( me , "You don't have enough obsidian to make anything." );
		return;
	endif

	if( GetEffectiveSkill( me , SKILLID_MAGERY ) < 70 )
		SendSysMessage( me , "You're not a skilled enough mage to work with that." );
		SendSysmessage( me , "You need atleast 70 magery to work with that.");
		return;
	endif

	if (GetEffectiveSkill( me , SKILLID_TINKERING ) < 70 )
		SendSysMessage( me , "You're not a skilled enough tinker to work with that." );
		SendSysmessage( me , "You need atleast 70 tinkering to work with that.");
		return;
	endif

	_Play_Sound( me , SFX_GLASSBREAK4 );
	SubtractAmount( it , material );

	sendDiff( me , 90);
	sendSecDiff( me , 90);
	if( !CheckSkill( me , SKILLID_MAGERY , 90 , 0 ) or !CheckSkill( me , SKILLID_TINKERING , 90 , 0 ) )
		SendSysMessage( me , "You fail to make anything useful." );
		return;
	endif

	var totem := CreateItemInContainer( me.backpack , 0x20d7 );
	if( !totem )
		SendSysMessage( me , "Your backpack is full!" );
		return;
	endif

	totem.name := "an obsidian golem";
	totem.color := 906;

	SetObjProperty( totem , "critter" ,"earthelementallord" );
	SetObjProperty( totem , "critcolor" , 1109 );
	SetObjProperty( totem , "totemhp" , 170 );
	totem.usescript := ":dundee:totem";
	totem.decay := 0;
	totem.movable := 1;

endfunction


// TryToMakePotionKeg removed 2026-09-15 -- Potion Keg is now built straight
// from barrel parts via the Multi-Item Crafting System, see
// pkg/items/toolbox/config/barrelparts.cfg's PotionKeg recipe.
