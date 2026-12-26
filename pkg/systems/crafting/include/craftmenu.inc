// craftmenu.inc -- shared OSI-style crafting gump (category list -> recipe
// detail -> material picker), extracted from pkg/std/bowcraft/bowcraft.src
// (2026-08-29) so every crafting skill can reuse the same browsing/picking
// gump instead of each reimplementing it. Visual chrome (tiled panels,
// checkered overlay, title bar) matches the reference OSI crafting-menu
// mockup at pkg/opt/alryc/textcmd/test/osibsgump.src -- 2026-08-30 restyle,
// see that file for the literal raw-gump-string layout this was matched to.
//
// This include owns ONLY the gump flow and material-resolution bookkeeping.
// It never touches CheckSkill/CreateItemInBackpack/ConsumeResource -- the
// actual craft-attempt logic stays local to each skill's own .src (see
// CraftLogRecipe/CraftAmmoRecipe/CraftLogBulk/CraftAmmoBulk in bowcraft.src
// for the reference pattern a new skill's crafting functions should follow).
//
// Recipe cfg schema (see pkg/std/bowcraft/bowcraft.cfg for a worked example):
//   Element <objtype>
//   {
//       Name              <display name>
//       Category          <free-text category, drives the category list>
//       Skill             <difficulty, 1-150 -- this shard's real skill cap>
//       Bulk              <optional: 1 if a "Make Bulk" option should show>
//       Material          <amount needed of slot 1>
//       MaterialType      <"Log", or any other family name recognised by
//                          CraftMenu_IsPickableFamily below, or a free label
//                          for a single fixed objtype (e.g. "Shaft")>
//       Material1Objtype  <slot 1's real objtype -- required unless
//                          MaterialType is a pickable family>
//       Material2/Material2Type/Material2Objtype  <optional second slot>
//       Material3/Material3Type/Material3Objtype  <optional third slot>
//       Material4/Material4Type/Material4Objtype  <optional fourth slot --
//                          2026-12-03, for Alchemy Plus's Tamla/Rebirth>
//       ResultObjtype     <optional: crafted objtype, if different from the
//                          Element's own key -- see bowcraft.cfg's "Improve"
//                          recipes>
//       Color             <optional: hue for the detail page's item preview,
//                          overriding the itemdesc Color -- 2026-12-09>
//       RequiresCProp     <optional: hidden unless the character has this
//                          cprop, e.g. a mage-only recipe -- 2026-12-03>
//   }
//
// 2026-12-03: a MaterialType can also name an element of
// :crafting:materialfamilies (pkg/systems/crafting/materialfamilies.cfg) --
// a data-driven pickable family listing its objtypes (e.g. Greater Heal
// Potion = the plain potion + its Level 1-5 versions). See the "Group
// families" section below.
//
// 2026-12-03: ShowCategoryGump/CanMakeElement/ShowDetailGump take an
// optional costDivider/costRoundUp pair: every material amount is divided by
// costDivider (min 1, rounded down unless costRoundUp) before it's checked or
// shown -- alchemy passes the mage class bonus here so mages see recipes at
// their reduced reagent cost. 0 (the default) leaves amounts untouched.
//
// "Pickable family" material types are MaterialTypes that can resolve to
// more than one real objtype (e.g. any color of Log, or any kind of Hide), so
// they need a picker gump and a family-wide total instead of a single fixed
// objtype. "Log" (bowcraft) and "Hide" (tailoring) are implemented. Add new
// families by extending CraftMenu_IsPickableFamily and the five
// CraftMenu_*Family* dispatch functions below -- Ingot (blacksmithy/
// tinkering) is a known future addition, not yet implemented. Not every
// multi-color material needs a family: tailoring's Cloth is a single fixed
// objtype (UOBJ_MUTLI_CLOTH) whose crafted item just inherits the source
// item's own .color, exactly like Log does -- it uses a plain
// Material1Objtype slot, no family logic at all.
//
// PERFORMANCE: CraftMenu_ShowCategoryGump must call CraftMenu_CanMakeElement
// once per recipe in the whole cfg to decide what's visible. Each of those
// calls independently re-totals its material -- for a "pickable family"
// slot (Hide, Log) that means a full backpack scan plus a dozen-plus Omega
// Cache lookups, EVERY TIME, even though the total is identical for every
// recipe sharing that family. With ~130 Hide recipes and ~90 fixed-Cloth
// recipes (tailoring.cfg), that was measured taking several seconds to
// build one gump. CraftMenu_CanMakeElement/HasEnoughOfSlot/GetFamilyTotal/
// GetFixedMaterialTotal all take an optional `cache` dictionary (keyed by
// "family:<type>") -- CraftMenu_ShowCategoryGump builds
// one and passes it through its whole counting pass, so each distinct
// material is only ever totalled once per gump build. Pass 0 (the default)
// to skip caching for one-off calls (CraftMenu_ShowDetailGump only ever
// resolves the one recipe's own slots, so it doesn't need this).
// 2026-12-16: the totals themselves come from CraftMenu_LoadStock: the
// backpack and the Omega Cache are each read once per gump build, and every
// material is looked up in that. Before, each objtype of each family read the
// whole cache again.

use uo;
use os;
use cfgfile;
use basic;
use basicio;

include ":mdgumps:gumps";
include "include/client";
include "include/random";
include "include/objtype";
include "include/itemutil";
include "include/autoloop";
include "include/resourcemanager";

const CRAFTMENU_BTN_BACK           := 900001;
const CRAFTMENU_BTN_MAKE_MAX       := 900003;
const CRAFTMENU_BTN_MAKE_NUMBER    := 900004;
const CRAFTMENU_BTN_MAKE_NOW       := 900005;
const CRAFTMENU_BTN_MAKE_BULK      := 900006;
const CRAFTMENU_BTN_AUTOLOOP       := 900007; // NOTE: distinct from every per-craft .src extra_options sentinel (900002, 900021-900023 in use as of 2026-08-30) -- pick a new .src sentinel outside 900001-900012 and 900021-900023 to avoid colliding with this or future shared buttons.
const CRAFTMENU_BTN_PICK_MATERIAL  := 900010;
const CRAFTMENU_BTN_PICK_MATERIAL2 := 900011;
const CRAFTMENU_BTN_PICK_MATERIAL3 := 900012;
const CRAFTMENU_BTN_PICK_MATERIAL4 := 900013; // 2026-12-03 -- shared range is now 900001-900013
const CRAFTMENU_BTN_MATERIAL_BASE  := 800000; // + index into a family picker's option list
const CRAFTMENU_BTN_CATEGORY_BASE  := 910000; // + index into the categories list (sidebar click / bank switch)
const CRAFTMENU_BTN_GROUP_BASE     := 920000; // 2026-12-24: + number of the material (CraftMenu_GetGroups)
const CRAFTMENU_BTN_ALL_GROUPS     := 930000; // 2026-12-24: back to the list of materials

// OSI-style chrome shared by every gump this include draws -- backdrop
// resizepic, the leather/stone tile used to fill panels, and a debug-print
// toggle (set 1 to get build-time timing in the server console).
const CRAFTMENU_BACKDROP  := 5054;
const CRAFTMENU_PANEL_BG  := 2624;
//const CRAFTMENU_DEBUG_ON  := 0;

const CRAFTMENU_SIDEBAR_BANK_SIZE  := 10; // categories per sidebar page (row 11 reserved for << >> nav)
const CRAFTMENU_CATEGORY_PAGE_SIZE := 10; // recipes per selections-panel page (row 11 reserved for Prev/Next nav)

// 2026-12-10: debug helper commented out with all its calls (no longer needed); uncomment the const, this function and the calls to trace again.
//function CraftMenu_Debug( msg )
	//if( CRAFTMENU_DEBUG_ON )
		//Print( "[craftmenu] " + msg );
	//endif
//endfunction


// All gump text goes through these two rather than calling GFTextLine
// directly. Briefly tried routing this through GFHTMLArea (HTMLGump
// elements) to get real <center> support and see if it also explained a
// font mismatch against osibsgump's screenshot -- it didn't fix the font
// (that was never an HTML-vs-text issue), and on tailoring's 258-recipe/
// 33-page gump it blew the client's gump packet buffer ("Buffer length
// exceeded", gump wouldn't even open). Reverted to GFTextLine, which has no
// layout engine at all (fixed x,y, no centering) -- CraftMenu_CenteredText
// fakes centering by estimating the classic gump font's average character
// width. Good enough for short header labels; don't rely on it for
// long/variable-length strings.
const CRAFTMENU_APPROX_CHAR_WIDTH := 8;

function CraftMenu_Text( byref gump, x, y, unused width, text )
	GFTextLine( gump, x, y, 1153, text );
endfunction


function CraftMenu_CenteredText( byref gump, x, y, width, text )
	var offset := CInt( (width - len(text) * CRAFTMENU_APPROX_CHAR_WIDTH) / 2 );
	if( offset < 0 )
		offset := 0;
	endif
	GFTextLine( gump, x + offset, y, 1153, text );
endfunction


function CraftMenu_GetCategories( cfg )
	var cats := array{};
	var seen := dictionary;
	foreach key in GetConfigStringKeys( cfg )
		var cat := cfg[key].Category;
		if( cat and !seen[cat] )
			seen[cat] := 1;
			cats.append(cat);
		endif
	endforeach
	cats.sort();	// 2026-12-24: A to Z (it was the order of the config file)
	return cats;
endfunction


// 2026-12-24: the recipes of one category, A to Z by name. Smelting stays in ore order.
function CraftMenu_SortKeys( cfg, keys )
	if( len(keys) < 2 )
		return keys;
	endif
	if( cfg[keys[1]].Category == "Smelting" )
		return keys;
	endif
	var rows := array{};
	foreach key in keys
		rows.append( array{ CraftMenu_SortName( cfg[key].Name ) + " " + key, key } );
	endforeach
	rows.sort( 1 );
	var sorted_keys := array{};
	foreach row in rows
		sorted_keys.append( row[2] );
	endforeach
	return sorted_keys;
endfunction


// A number at the end is padded, so "Banner 2" comes before "Banner 10".
function CraftMenu_SortName( name )
	var text := Lower( CStr(name) );
	var digits := "";
	var cut := len(text);
	while( cut > 0 )
		var letter := text[cut];
		if( letter < "0" or letter > "9" )
			break;
		endif
		digits := letter + digits;
		cut := cut - 1;
	endwhile
	if( cut < 1 or digits == "" )
		return text;
	endif
	while( len(digits) < 4 )
		digits := "0" + digits;
	endwhile
	return text[1, cut] + digits;
endfunction


// 2026-12-24: Carpentry and Tinkering name their categories "Ingot: Smith Furniture". When every category
// reads like that, the menu shows the materials first and then the categories of the one that was picked.
// Returns the materials as structs{ name, cats } (cats = indexes into categories), or an empty array.
function CraftMenu_GetGroups( categories )
	var groups := array{};
	var group_index := dictionary{};
	foreach cat in categories
		var split_at := Find( cat, ": ", 1 );
		if( split_at < 2 )
			return array{};
		endif
		var group_name := cat[1, split_at - 1];
		if( !group_index.Exists(group_name) )
			groups.append( struct{ name := group_name, cats := array{} } );
			group_index[group_name] := len(groups);
		endif
		groups[group_index[group_name]].cats.append( _cat_iter );
	endforeach
	if( len(groups) < 2 )
		return array{};
	endif
	return groups;
endfunction


// 2026-12-24: the category and page a character last used in each craft's menu, kept on the character until
// the server restarts (a "#" property is never saved).
function CraftMenu_GetSpot( character, title )
	var spots := GetObjProperty( character, "#CraftMenuSpot" );
	if( spots )
		if( spots.Exists(title) )
			return spots[title];
		endif
	endif
	return array{ "", 0 };
endfunction


function CraftMenu_SetSpot( character, title, cat, page_nr )
	var spots := GetObjProperty( character, "#CraftMenuSpot" );
	if( !spots )
		spots := dictionary{};
	endif
	spots[title] := array{ cat, page_nr };
	SetObjProperty( character, "#CraftMenuSpot", spots );
endfunction


// 2026-12-24: asked by each craft after making something: 1 = open the menu again. Not when the crafter
// died, logged out, or walked off (which is also how a loop is stopped).
function CraftMenu_StayOpen( character )
	if( character.dead or !character.connected )
		return 0;
	endif
	if( character.x != AL_charX or character.y != AL_charY )
		return 0;
	endif
	return 1;
endfunction


// ------------------------------------------------------------------
// Pickable-family dispatch. "Log" and "Hide" exist today.
// ------------------------------------------------------------------

// 2026-12-11: Tinkering's statues take wood OR ore in slot 2 -- one family
// made of the Log and Ingot families together.
const CRAFTMENU_FAMILY_LOG_OR_INGOT := "Log or Ingot";

function CraftMenu_IsPickableFamily( materialType )
	if( materialType == "Log" or materialType == "Hide" or materialType == "Cloth" or materialType == "Ingot" or materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT )
		return 1;
	endif
	return CraftMenu_IsGroupFamily( materialType );
endfunction


function CraftMenu_GetFamilyTotal( character, materialType, byref cache )
	var cacheKey := "family:" + materialType;
	if( cache.Exists(cacheKey) )
		return cache[cacheKey];
	endif

	var total := 0;
	if( materialType == "Log" )
		total := CraftMenu_GetLogFamilyTotal( character, cache );
	elseif( materialType == "Hide" )
		total := CraftMenu_GetHideFamilyTotal( character, cache );
	elseif( materialType == "Cloth" )
		total := CraftMenu_GetClothFamilyTotal( character, cache );
	elseif( materialType == "Ingot" )
		total := CraftMenu_GetIngotFamilyTotal( character, cache );
	elseif( materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT )
		total := CraftMenu_GetFamilyTotal( character, "Log", cache ) + CraftMenu_GetFamilyTotal( character, "Ingot", cache );
	elseif( CraftMenu_IsGroupFamily( materialType ) )
		total := CraftMenu_GetGroupFamilyTotal( character, materialType, cache );
	endif

	cache[cacheKey] := total;
	return total;
endfunction


function CraftMenu_EnumerateFamilyOptions( character, materialType, byref cache )
	if( materialType == "Log" )
		return CraftMenu_EnumerateLogOptions( character, cache );
	elseif( materialType == "Hide" )
		return CraftMenu_EnumerateHideOptions( character, cache );
	elseif( materialType == "Cloth" )
		return CraftMenu_EnumerateClothOptions( character, cache );
	elseif( materialType == "Ingot" )
		return CraftMenu_EnumerateIngotOptions( character, cache );
	elseif( materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT )
		var both := CraftMenu_EnumerateLogOptions( character, cache );
		foreach ingot_opt in ( CraftMenu_EnumerateIngotOptions( character, cache ) )
			both.append( ingot_opt );
		endforeach
		return both;
	elseif( CraftMenu_IsGroupFamily( materialType ) )
		return CraftMenu_EnumerateGroupOptions( character, materialType, cache );
	endif
	return array{};
endfunction


function CraftMenu_FamilyOptionToRequest( character, materialType, opt, byref cache )
	if( materialType == "Log" )
		return CraftMenu_LogOptionToRequest( character, opt, cache );
	elseif( materialType == "Hide" )
		return CraftMenu_HideOptionToRequest( character, opt, cache );
	elseif( materialType == "Cloth" )
		return CraftMenu_ClothOptionToRequest( character, opt, cache );
	elseif( materialType == "Ingot" or materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT ) // Log and Ingot options convert the same way
		return CraftMenu_IngotOptionToRequest( character, opt, cache );
	elseif( CraftMenu_IsGroupFamily( materialType ) )
		return CraftMenu_GroupOptionToRequest( character, opt, cache );
	endif
	return 0;
endfunction


function CraftMenu_FamilyOptionDisplayName( materialType, objtype )
	if( materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT )
		if( IsLog( struct{ objtype := CInt(objtype) } ) )
			materialType := "Log";
		else
			return GetItemDisplayName(objtype);
		endif
	endif
	if( materialType == "Log" )
		var logs_cfg := ReadConfigFile( ":carpentry:carpentry" );
		var name := logs_cfg[objtype].Name;
		if( !name or name == "" )
			name := GetItemDisplayName(objtype);
		endif
		return name;
	elseif( materialType == "Hide" )
		var hides_cfg := ReadConfigFile( ":tailoring:tailoring" );
		var hname := hides_cfg[objtype].Name;
		if( !hname or hname == "" )
			hname := GetItemDisplayName(objtype);
		endif
		return hname;
	endif
	return GetItemDisplayName(objtype);
endfunction


// Blacksmithy/Tinkering-style material-quality scaling: the "Difficulty" a
// given family-member objtype contributes to a recipe's effective skill (see
// CraftMenu_CanMakeElement's header comment). Log/Ingot both keep their
// quality tables in their own craft's cfg -- the same files
// CraftMenu_FamilyOptionDisplayName above already reads names from -- so a
// caller with a "plain" family like Hide/Cloth just never sets qualityDivider
// and this is never consulted.
function CraftMenu_GetFamilyQualityDifficulty( materialType, objtype )
	if( materialType == "Log" )
		var logs_cfg := ReadConfigFile( ":carpentry:carpentry" );
		return CInt( logs_cfg[objtype].Difficulty );
	elseif( materialType == "Ingot" )
		var ingots_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
		return CInt( ingots_cfg[objtype].Difficulty );
	endif
	return 0;
endfunction


// 2026-12-24: the material the detail page starts with when the backpack alone holds enough for one item: the
// plain one if that is there, otherwise the biggest pile the crafter is skilled enough to work. 0 = nothing
// fits, and the older rules (backpack and Omega Cache together) decide.
function CraftMenu_PackDefault( character, materialType, amount, skill, byref cache )
	CraftMenu_LoadStock( character, cache );
	if( CraftMenu_IsGroupFamily( materialType ) )
		foreach ot in CraftMenu_GroupObjtypeCandidates( materialType )
			if( CInt( cache["stock_pack"][CInt(ot)] ) >= amount )
				return CraftMenu_GetMaterialRequest( character, ot, cache );
			endif
		endforeach
		return 0;
	endif

	var best_opt := 0;
	var best_amount := 0;
	foreach opt in ( CraftMenu_EnumerateFamilyOptions( character, materialType, cache ) )
		var in_pack := CInt( cache["stock_pack"][CInt(opt.objtype)] );
		if( in_pack < amount )
			continue;
		endif
		if( CraftMenu_GetFamilyQualityDifficulty( materialType, CInt(opt.objtype) ) > skill )
			continue;
		endif
		case( CInt(opt.objtype) )
			UOBJ_LOGS:
			UOBJ_IRON_INGOT:
			UOBJ_HIDE1:
			UOBJ_HIDE2:
			UOBJ_MUTLI_CLOTH:
				return CraftMenu_FamilyOptionToRequest( character, materialType, opt, cache );
		endcase
		if( in_pack > best_amount )
			best_amount := in_pack;
			best_opt := opt;
		endif
	endforeach
	if( !best_opt )
		return 0;
	endif
	return CraftMenu_FamilyOptionToRequest( character, materialType, best_opt, cache );
endfunction


// amount and skill_id (2026-12-24) are only passed by the detail page: look in the backpack first.
function CraftMenu_ResolveFamilyDefault( character, materialType, byref cache, amount := 0, skill_id := 0 )
	if( amount > 0 and materialType != CRAFTMENU_FAMILY_LOG_OR_INGOT )
		var pack_req := CraftMenu_PackDefault( character, materialType, amount, GetEffectiveSkill( character, skill_id ), cache );
		if( pack_req )
			return pack_req;
		endif
	endif

	if( materialType == "Log" )
		return CraftMenu_ResolveLogDefault( character, cache );
	elseif( materialType == "Cloth" )
		return CraftMenu_ResolveClothDefault( character, cache );
	elseif( materialType == "Hide" )
		return CraftMenu_ResolveHideDefault( character, cache );
	elseif( materialType == "Ingot" )
		return CraftMenu_ResolveIngotDefault( character, cache );
	elseif( materialType == CRAFTMENU_FAMILY_LOG_OR_INGOT )
		// Wood is gated by Carpentry and ore by Blacksmithy, so default to the
		// one the character is better at; the other if they have none of it.
		var first_family := "Ingot", second_family := "Log";
		if( GetEffectiveSkill( character, SKILLID_CARPENTRY ) > GetEffectiveSkill( character, SKILLID_BLACKSMITHY ) )
			first_family := "Log";
			second_family := "Ingot";
		endif
		if( amount > 0 )
			var wood_skill := GetEffectiveSkill( character, SKILLID_CARPENTRY );
			var ore_skill := GetEffectiveSkill( character, SKILLID_BLACKSMITHY );
			foreach pack_family in ( array{ first_family, second_family } )
				var pack_skill := ore_skill;
				if( pack_family == "Log" )
					pack_skill := wood_skill;
				endif
				var both_req := CraftMenu_PackDefault( character, pack_family, amount, pack_skill, cache );
				if( both_req )
					return both_req;
				endif
			endforeach
		endif
		var default_req := CraftMenu_ResolveFamilyDefault( character, first_family, cache );
		if( !default_req )
			default_req := CraftMenu_ResolveFamilyDefault( character, second_family, cache );
		endif
		return default_req;
	elseif( CraftMenu_IsGroupFamily( materialType ) )
		return CraftMenu_ResolveGroupDefault( character, materialType, cache );
	endif

	// Any future family without its own "plain" default just takes
	// whichever option the player currently has the most of. On an exact
	// tie the first candidate in that family's enumeration order wins
	// (strict ">" below) -- confirmed 2026-08-30 (against Hide, before it
	// got its own plain-first default above) that this is why a pick can
	// shift after crafting: consuming the current winner down below an
	// exactly-tied runner-up hands the tie to that runner-up, which looks
	// like "random" flip-flopping but is really just a real stock change
	// reacted to correctly.
	var options := CraftMenu_EnumerateFamilyOptions( character, materialType, cache );
	return CraftMenu_BestOptionRequest( character, materialType, options, cache );
endfunction


// ------------------------------------------------------------------
// Log family (bowcraft/carpentry raw material -- any color of Log).
// ------------------------------------------------------------------

// Shared memoized access lookup -- see the PERFORMANCE note at the top of
// this file. Every family Get/Enumerate function below (and
// CraftMenu_GetMaterialRequest) resolves the player's accessible Omega
// Cache through here instead of calling FindAccessibleContainer directly,
// so one gump build (category counting-pass OR one detail-gump session)
// only ever does the nearby-scan/access-check once, no matter how many
// material families/slots it touches. Safe because everything that shares
// one `cache` dictionary runs within one synchronous call -- nothing can
// move the player in between -- and callers that DO need a fresh look
// (a new gump build, a new detail-gump session) simply pass in a new,
// empty dictionary.
function CraftMenu_GetCachedAccess( character, byref cache )
	if( cache.Exists("access") )
		return cache["access"];
	endif
	// 2026-12-16: no cache with autodraw off. The family totals counted it anyway
	// and listed recipes that could not be made.
	var access := 0;
	if( !GetObjProperty( character, "omegacache_no_autodraw" ) )
		access := FindAccessibleContainer( character, array{REMOVE_FROM_SECURE} );
	endif
	cache["access"] := access;
	return access;
endfunction


// 2026-12-16: reads the backpack and the Omega Cache once into two
// dictionaries (objtype -> amount) kept in cache. Only for what the gumps show
// and pick by default: Make Max and the crafting itself still count live.
function CraftMenu_LoadStock( character, byref cache )
	if( cache.Exists("stock_pack") )
		return;
	endif

	var pack_totals := dictionary{};
	foreach item in EnumerateItemsInContainer( character.backpack )
		var pack_type := CInt(item.objtype);
		pack_totals[pack_type] := CInt(pack_totals[pack_type]) + item.amount;
	endforeach

	var stored_totals := dictionary{};
	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		stored_totals := GetStoredTotals( access.df );
	endif

	cache["stock_pack"] := pack_totals;
	cache["stock_stored"] := stored_totals;
endfunction


// The amount of one objtype in the Omega Cache.
function CraftMenu_StoredAmount( character, objtype, byref cache )
	CraftMenu_LoadStock( character, cache );
	return CInt( cache["stock_stored"][CInt(objtype)] );
endfunction


// The amount of one objtype in the backpack and the Omega Cache together.
function CraftMenu_StockTotal( character, objtype, byref cache )
	CraftMenu_LoadStock( character, cache );
	return CInt( cache["stock_pack"][CInt(objtype)] ) + CInt( cache["stock_stored"][CInt(objtype)] );
endfunction


// Call after a gump was open: the player may have moved materials meanwhile.
function CraftMenu_ForgetStock( byref cache )
	if( cache.Exists("stock_pack") )
		cache.erase("stock_pack");
		cache.erase("stock_stored");
	endif
endfunction


// 2026-12-21 (review): call after a window was open. Looks the Omega Cache up again and puts it (or none) in
// every slot's request: the store found when the window opened stayed usable after the player had walked off or
// lost access to the house.
function CraftMenu_RefreshAccess( character, byref cache, byref slot1, byref slot2, byref slot3, byref slot4 )
	CraftMenu_ForgetStock( cache );
	if( cache.Exists("access") )
		cache.erase("access");
	endif
	var fresh_df := 0;
	var fresh_house := 0;
	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		fresh_df := access.df;
		if( access.house )
			fresh_house := access.house.serial;
		endif
	endif
	if( slot1 )
		slot1.dataFileHandle := fresh_df;
		slot1.houseSerial := fresh_house;
	endif
	if( slot2 )
		slot2.dataFileHandle := fresh_df;
		slot2.houseSerial := fresh_house;
	endif
	if( slot3 )
		slot3.dataFileHandle := fresh_df;
		slot3.houseSerial := fresh_house;
	endif
	if( slot4 )
		slot4.dataFileHandle := fresh_df;
		slot4.houseSerial := fresh_house;
	endif
endfunction


// A request for the option the player has the most of; on a tie the first one
// wins (see CraftMenu_ResolveFamilyDefault). 0 without options.
function CraftMenu_BestOptionRequest( character, materialType, options, byref cache )
	var best_opt := 0;
	var bestTotal := 0;
	foreach opt in options
		var total := CraftMenu_StockTotal( character, opt.objtype, cache );
		if( total > bestTotal )
			bestTotal := total;
			best_opt := opt;
		endif
	endforeach
	if( !bestTotal )
		return 0;
	endif
	return CraftMenu_FamilyOptionToRequest( character, materialType, best_opt, cache );
endfunction


function CraftMenu_GetLogFamilyTotal( character, byref cache )
	var total := 0;
	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsLog(item) )
			total := total + item.amount;
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		total := total + CraftMenu_StoredAmount( character, UOBJ_LOGS, cache );
		total := total + CraftMenu_StoredAmount( character, UOBJ_LOGS_GODDESS, cache );
		var c;
		for( c := UOBJ_LOGS_START; c <= UOBJ_LOGS_END; c := c + 1 )
			total := total + CraftMenu_StoredAmount( character, c, cache );
		endfor
	endif

	return total;
endfunction


// 2026-12-12: every backpack search in this file is recursive (was ROOT_ONLY),
// so materials in sub-bags show in the window; consumption was already
// recursive. Locked sub-containers are still skipped by the engine.
function CraftMenu_EnumerateLogOptions( character, byref cache )
	var options := array{};
	var seen := dictionary;

	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsLog(item) and !seen[CInt(item.objtype)] )
			seen[CInt(item.objtype)] := 1;
			options.append( struct{ objtype := CInt(item.objtype), item := item } );
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		var candidates := array{ UOBJ_LOGS, UOBJ_LOGS_GODDESS };
		var c;
		for( c := UOBJ_LOGS_START; c <= UOBJ_LOGS_END; c := c + 1 )
			candidates.append(c);
		endfor
		foreach ot in candidates
			if( !seen[CInt(ot)] )
				var amt := CraftMenu_StoredAmount( character, ot, cache );
				if( amt > 0 )
					seen[CInt(ot)] := 1;
					options.append( struct{ objtype := CInt(ot), item := 0 } );
				endif
			endif
		endforeach
	endif

	return options;
endfunction


function CraftMenu_LogOptionToRequest( character, opt, byref cache )
	if( opt.item )
		return MakeBackpackRequest( character, opt.item );
	endif
	return CraftMenu_GetMaterialRequest( character, opt.objtype, cache );
endfunction


function CraftMenu_ResolveLogDefault( character, byref cache )
	if( CraftMenu_StockTotal( character, UOBJ_LOGS, cache ) > 0 )
		return CraftMenu_GetMaterialRequest( character, UOBJ_LOGS, cache );
	endif

	var options := CraftMenu_EnumerateLogOptions( character, cache );
	return CraftMenu_BestOptionRequest( character, "Log", options, cache );
endfunction


// ------------------------------------------------------------------
// Ingot family (blacksmithy/tinkering raw material -- any color of ore
// ingot, plus Gold/Silver/melted-copper-coin). Quality/difficulty scaling
// for this family is handled separately -- see CraftMenu_GetFamilyQuality-
// Difficulty and CraftMenu_CanMakeElement's qualityDivider parameter -- this
// section is only about which objtypes count and how much of each you have.
// ------------------------------------------------------------------

function CraftMenu_IngotObjtypeCandidates()
	var candidates := array{ UOBJ_GOLD_INGOT, UOBJ_SILVER_INGOT, UOBJ_COIN_COPPER_INGOT };
	var c;
	for( c := UOBJ_INGOTS_START; c <= UOBJ_INGOTS_END; c := c + 1 )
		candidates.append(c);
	endfor
	for( c := UOBJ_INGOTS2_START; c <= UOBJ_INGOTS2_END; c := c + 1 )
		candidates.append(c);
	endfor
	return candidates;
endfunction


function CraftMenu_GetIngotFamilyTotal( character, byref cache )
	var total := 0;
	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsIngot(item) )
			total := total + item.amount;
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_IngotObjtypeCandidates()
			total := total + CraftMenu_StoredAmount( character, ot, cache );
		endforeach
	endif

	return total;
endfunction


function CraftMenu_EnumerateIngotOptions( character, byref cache )
	var options := array{};
	var seen := dictionary;

	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsIngot(item) and !seen[CInt(item.objtype)] )
			seen[CInt(item.objtype)] := 1;
			options.append( struct{ objtype := CInt(item.objtype), item := item } );
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_IngotObjtypeCandidates()
			if( !seen[CInt(ot)] )
				var amt := CraftMenu_StoredAmount( character, ot, cache );
				if( amt > 0 )
					seen[CInt(ot)] := 1;
					options.append( struct{ objtype := CInt(ot), item := 0 } );
				endif
			endif
		endforeach
	endif

	return options;
endfunction


function CraftMenu_IngotOptionToRequest( character, opt, byref cache )
	if( opt.item )
		return MakeBackpackRequest( character, opt.item );
	endif
	return CraftMenu_GetMaterialRequest( character, opt.objtype, cache );
endfunction


// Plain Iron first, since that's the "normal" material players expect by
// default; otherwise fall back to whichever ingot the player has the most
// of, same shape as CraftMenu_ResolveLogDefault.
function CraftMenu_ResolveIngotDefault( character, byref cache )
	if( CraftMenu_StockTotal( character, UOBJ_IRON_INGOT, cache ) > 0 )
		return CraftMenu_GetMaterialRequest( character, UOBJ_IRON_INGOT, cache );
	endif

	var options := CraftMenu_EnumerateIngotOptions( character, cache );
	return CraftMenu_BestOptionRequest( character, "Ingot", options, cache );
endfunction


// ------------------------------------------------------------------
// Hide family (tailoring raw material -- Leather plus every monster hide).
// ------------------------------------------------------------------

// Every hide objtype IsHide() recognises: the contiguous UOBJ_HIDES_START..
// UOBJ_HIDES_END range plus the handful of named exceptions that fall outside
// it (see itemutil.inc's IsHide for why -- Orc/Terathan/Angel/Silver Dragon
// hides aren't contiguous with the rest).
function CraftMenu_HideObjtypeCandidates()
	var candidates := array{ UOBJ_HIDE1, UOBJ_HIDE2, 0xdc13, 0xdc0a, 0xff17, 0xff18 }; // 2026-12-16: 0x702f and 0x7030 are in the range below and counted twice
	var c;
	for( c := UOBJ_HIDES_START; c <= UOBJ_HIDES_END; c := c + 1 )
		candidates.append(c);
	endfor
	return candidates;
endfunction


function CraftMenu_GetHideFamilyTotal( character, byref cache )
	var total := 0;
	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsHide(item.objtype) )
			total := total + item.amount;
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_HideObjtypeCandidates()
			total := total + CraftMenu_StoredAmount( character, ot, cache );
		endforeach
	endif

	return total;
endfunction


function CraftMenu_EnumerateHideOptions( character, byref cache )
	var options := array{};
	var seen := dictionary;

	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsHide(item.objtype) and !seen[CInt(item.objtype)] )
			seen[CInt(item.objtype)] := 1;
			options.append( struct{ objtype := CInt(item.objtype), item := item } );
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_HideObjtypeCandidates()
			if( !seen[CInt(ot)] )
				var amt := CraftMenu_StoredAmount( character, ot, cache );
				if( amt > 0 )
					seen[CInt(ot)] := 1;
					options.append( struct{ objtype := CInt(ot), item := 0 } );
				endif
			endif
		endforeach
	endif

	return options;
endfunction


function CraftMenu_HideOptionToRequest( character, opt, byref cache )
	if( opt.item )
		return MakeBackpackRequest( character, opt.item );
	endif
	return CraftMenu_GetMaterialRequest( character, opt.objtype, cache );
endfunction


// Regular Leather (UOBJ_HIDE1, or UOBJ_HIDE2 -- both are just plain cured
// leather, not a monster-specific hide) first, since that's the "normal"
// material players expect by default; otherwise fall back to whichever
// hide the player has the most of, same shape as CraftMenu_ResolveLogDefault
// and CraftMenu_ResolveClothDefault.
function CraftMenu_ResolveHideDefault( character, byref cache )
	if( CraftMenu_StockTotal( character, UOBJ_HIDE1, cache ) > 0 )
		return CraftMenu_GetMaterialRequest( character, UOBJ_HIDE1, cache );
	endif

	if( CraftMenu_StockTotal( character, UOBJ_HIDE2, cache ) > 0 )
		return CraftMenu_GetMaterialRequest( character, UOBJ_HIDE2, cache );
	endif

	var options := CraftMenu_EnumerateHideOptions( character, cache );
	return CraftMenu_BestOptionRequest( character, "Hide", options, cache );
endfunction


// ------------------------------------------------------------------
// Cloth family (tailoring raw material -- every "real cloth" graphic, see
// IsCloth()/UOBJ_CLOTH_START..END in itemutil.inc/objtype.inc).
//
// Investigated 2026-08-30: Bolts of Cloth (0x0F95-0x0F9C, 8 color variants)
// always scissor down into the SAME single graphic -- plain Cloth,
// UOBJ_MUTLI_CLOTH/0x1765 -- regardless of which bolt color was cut (see
// scissors.src's UOBJ_BOLT_START/END branch). That's the only cloth
// graphic the shard's bolt-cutting economy actually produces, which is why
// tailoring.cfg's Cloth slots were hardcoded to 0x1765 alone. The other 11
// graphics in the family (0x175D-0x1768 minus 0x1765) are valid items a
// player could still have from elsewhere (loot/spawner/GM) -- scissors.src
// treats THOSE as already-finished cloth and shears them into Bandages,
// not more Cloth, so they were never reachable through normal play either
// way. Making Cloth a pickable family (like Log/Hide) means a player who
// does have one of those other graphics can spend it here instead of it
// being unusable, while 0x1765 still resolves as the default everyone
// with bolts will have.
// ------------------------------------------------------------------

function CraftMenu_ClothObjtypeCandidates()
	var candidates := array{};
	var c;
	for( c := UOBJ_CLOTH_START; c <= UOBJ_CLOTH_END; c := c + 1 )
		candidates.append(c);
	endfor
	return candidates;
endfunction


function CraftMenu_GetClothFamilyTotal( character, byref cache )
	var total := 0;
	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsCloth(item) )
			total := total + item.amount;
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_ClothObjtypeCandidates()
			total := total + CraftMenu_StoredAmount( character, ot, cache );
		endforeach
	endif

	return total;
endfunction


function CraftMenu_EnumerateClothOptions( character, byref cache )
	var options := array{};
	var seen := dictionary;

	foreach item in EnumerateItemsInContainer( character.backpack )
		if( IsCloth(item) and !seen[CInt(item.objtype)] )
			seen[CInt(item.objtype)] := 1;
			options.append( struct{ objtype := CInt(item.objtype), item := item } );
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in CraftMenu_ClothObjtypeCandidates()
			if( !seen[CInt(ot)] )
				var amt := CraftMenu_StoredAmount( character, ot, cache );
				if( amt > 0 )
					seen[CInt(ot)] := 1;
					options.append( struct{ objtype := CInt(ot), item := 0 } );
				endif
			endif
		endforeach
	endif

	return options;
endfunction


function CraftMenu_ClothOptionToRequest( character, opt, byref cache )
	if( opt.item )
		return MakeBackpackRequest( character, opt.item );
	endif
	return CraftMenu_GetMaterialRequest( character, opt.objtype, cache );
endfunction


// Plain Cloth (0x1765) first, since that's what bolt-cutting actually
// produces; otherwise fall back to whichever cloth graphic the player has
// the most of, same shape as CraftMenu_ResolveLogDefault.
function CraftMenu_ResolveClothDefault( character, byref cache )
	if( CraftMenu_StockTotal( character, UOBJ_MUTLI_CLOTH, cache ) > 0 )
		return CraftMenu_GetMaterialRequest( character, UOBJ_MUTLI_CLOTH, cache );
	endif

	var options := CraftMenu_EnumerateClothOptions( character, cache );
	return CraftMenu_BestOptionRequest( character, "Cloth", options, cache );
endfunction


// Lists every option in the given family currently available (backpack +
// cache) with a total, lets the player pick which one to craft with.
function CraftMenu_PickFamilyMaterial( character, materialType, byref cache )

	var options := CraftMenu_EnumerateFamilyOptions( character, materialType, cache );

	if( len(options) == 0 )
		SendSysMessage( character, "You don't have any of that available." );
		return 0;
	endif

	const CRAFTMENU_FAMILY_PAGE_SIZE := 10;
	var total_options := len(options);
	var pageCount := CInt(Ceil( Cdbl(total_options) / CRAFTMENU_FAMILY_PAGE_SIZE ));
	if( pageCount < 1 )
		pageCount := 1;
	endif

	var gump := GFCreateGump(60, 60, 440, 460);
	GFPage( gump, 0 );
	GFResizePic( gump, 0, 0, CRAFTMENU_BACKDROP, 440, 460 );
	GFPicTiled( gump, 10, 10, 420, 22, CRAFTMENU_PANEL_BG );
	GFPicTiled( gump, 10, 37, 420, 380, CRAFTMENU_PANEL_BG );
	GFAddAlphaRegion( gump, 10, 10, 420, 407 );
	CraftMenu_CenteredText( gump, 10, 13, 420, Upper("Choose a Material") );

	// Page 0 is chrome ONLY -- item rows always start at page 1, matching the
	// same convention resourcemanager.inc's SelectMaterialFromList uses (page
	// 0 renders underneath every other page, so a page's worth of item rows
	// on page 0 bleeds through and overlaps every other page at the same
	// coordinates).
	var page;
	for( page := 1; page <= pageCount; page := page + 1 )
		GFPage( gump, page );

		var startIdx := (page - 1) * CRAFTMENU_FAMILY_PAGE_SIZE;
		var endIdx := Min(startIdx + CRAFTMENU_FAMILY_PAGE_SIZE, total_options) - 1;
		var y := 45;
		var idx;
		for( idx := startIdx; idx <= endIdx; idx := idx + 1 )
			var opt := options[idx+1];
			var amt := CraftMenu_StockTotal( character, opt.objtype, cache );
			var name := CraftMenu_FamilyOptionDisplayName( materialType, opt.objtype );
			GFAddButton( gump, 16, y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_MATERIAL_BASE + idx );
			CraftMenu_Text( gump, 50, y, 350, name + " (" + amt + ")" );
			y := y + 25;
		endfor

		if( page > 1 )
			GFAddButton( gump, 16, 385, 4014, 4016, GF_PAGE_BTN, page - 1 );
			CraftMenu_Text( gump, 50, 386, 150, "Previous Page" );
		endif
		if( page < pageCount )
			GFAddButton( gump, 220, 385, 4005, 4007, GF_PAGE_BTN, page + 1 );
			CraftMenu_Text( gump, 255, 386, 150, "Next Page" );
		endif
	endfor

	var result := GFSendGump( character, gump );
	if( !result )
		return 0;
	endif

	var btn := CInt(result[0]);
	if( btn < CRAFTMENU_BTN_MATERIAL_BASE )
		return 0;
	endif

	var picked_idx := btn - CRAFTMENU_BTN_MATERIAL_BASE;
	if( picked_idx < 0 or picked_idx >= total_options )
		return 0;
	endif

	return CraftMenu_FamilyOptionToRequest( character, materialType, options[picked_idx+1], cache );

endfunction


// ------------------------------------------------------------------
// Group families (2026-12-03): a MaterialType that names an element of
// :crafting:materialfamilies is a pickable family made of exactly the
// objtypes listed there (Objtype lines, hex is fine -- GetConfigIntArray).
// Same backpack + Omega Cache shape as the Cloth family above. The
// default pick is the first listed objtype the player has any of, so list
// the "plain" variant first.
// ------------------------------------------------------------------

function CraftMenu_GroupFamilyCfg()
	return ReadConfigFile( ":crafting:materialfamilies" );
endfunction


function CraftMenu_IsGroupFamily( materialType )
	if( !materialType )
		return 0;
	endif
	var fam_cfg := CraftMenu_GroupFamilyCfg();
	if( !fam_cfg )
		return 0;
	endif
	if( FindConfigElem( fam_cfg, materialType ) )
		return 1;
	endif
	return 0;
endfunction


function CraftMenu_GroupObjtypeCandidates( materialType )
	var fam_cfg := CraftMenu_GroupFamilyCfg();
	var elem := FindConfigElem( fam_cfg, materialType );
	if( !elem )
		return array{};
	endif
	return GetConfigIntArray( elem, "Objtype" );
endfunction


// 2026-12-03 (review): "Worth <objtype> <n>" lines in a group family say how
// many plain units one of that objtype counts as (default 1). Returns
// dictionary objtype -> worth for the ones listed.
function CraftMenu_GroupWorths( materialType )
	var worths := dictionary{};
	var fam_cfg := CraftMenu_GroupFamilyCfg();
	if( !fam_cfg )
		return worths;
	endif
	var elem := FindConfigElem( fam_cfg, materialType );
	if( !elem )
		return worths;
	endif
	foreach worth_line in ( GetConfigStringArray( elem, "Worth" ) )
		var words := SplitWords( StrReplace( worth_line, CChr(9), " " ) );
		var nums := array{};
		foreach word in words
			if( word )
				nums.append( CInt(word) );
			endif
		endforeach
		if( nums.size() >= 2 and nums[2] > 0 )
			worths[nums[1]] := nums[2];
		endif
	endforeach
	return worths;
endfunction

// The per-item cost of a slot paid with request: cost divided by the
// request's Worth in its group family, rounded up (minimum 1). Unchanged for
// non-family slots, objtypes without a Worth line, and a 0 cost.
function CraftMenu_WorthCost( materialType, request, cost )
	cost := CInt( cost );
	if( cost < 1 or !request or !CraftMenu_IsGroupFamily(materialType) )
		return cost;
	endif
	var worths := CraftMenu_GroupWorths( materialType );
	var ot := CInt( request.objtype );
	if( worths.Exists(ot) )
		cost := CInt( Ceil( cost / CDbl(worths[ot]) ) );
		if( cost < 1 )
			cost := 1;
		endif
	endif
	return cost;
endfunction

function CraftMenu_GetGroupFamilyTotal( character, materialType, byref cache )
	var candidates := CraftMenu_GroupObjtypeCandidates( materialType );
	var worths := CraftMenu_GroupWorths( materialType );
	var total := 0;
	foreach item in EnumerateItemsInContainer( character.backpack )
		var ot := CInt(item.objtype);
		if( ot in candidates )
			var worth := 1;
			if( worths.Exists(ot) )
				worth := worths[ot];
			endif
			total := total + item.amount * worth;
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in candidates
			var stored_worth := 1;
			if( worths.Exists(CInt(ot)) )
				stored_worth := worths[CInt(ot)];
			endif
			total := total + CraftMenu_StoredAmount( character, ot, cache ) * stored_worth;
		endforeach
	endif

	return total;
endfunction


function CraftMenu_EnumerateGroupOptions( character, materialType, byref cache )
	var candidates := CraftMenu_GroupObjtypeCandidates( materialType );
	var options := array{};
	var seen := dictionary;

	foreach item in EnumerateItemsInContainer( character.backpack )
		var ot := CInt(item.objtype);
		if( ot in candidates and !seen.Exists(ot) )
			seen[ot] := 1;
			options.append( struct{ objtype := ot, item := item } );
		endif
	endforeach

	var access := CraftMenu_GetCachedAccess( character, cache );
	if( access )
		foreach ot in candidates
			if( !seen.Exists(CInt(ot)) )
				if( CraftMenu_StoredAmount( character, ot, cache ) > 0 )
					seen[CInt(ot)] := 1;
					options.append( struct{ objtype := CInt(ot), item := 0 } );
				endif
			endif
		endforeach
	endif

	return options;
endfunction


function CraftMenu_GroupOptionToRequest( character, opt, byref cache )
	if( opt.item )
		return MakeBackpackRequest( character, opt.item );
	endif
	return CraftMenu_GetMaterialRequest( character, opt.objtype, cache );
endfunction


function CraftMenu_ResolveGroupDefault( character, materialType, byref cache )
	foreach ot in CraftMenu_GroupObjtypeCandidates( materialType )
		if( CraftMenu_StockTotal( character, ot, cache ) > 0 )
			return CraftMenu_GetMaterialRequest( character, ot, cache );
		endif
	endforeach
	return 0;
endfunction


// 2026-12-04: the Half-Resources Power Hour (global PHC, or the character's
// own #PPHC from .setph) halves every crafting cost except Smelting. One
// helper so the recipe list, the recipe page, Make Max and the crafts' own
// loops all charge the same amount.
function CraftMenu_PowerHourHalves( character, category )
	if( category == "Smelting" )
		return 0;
	endif
	if( GetGlobalProperty("PHC") )
		return 1;
	endif
	if( GetObjProperty( character, "#PPHC" ) )
		return 1;
	endif
	return 0;
endfunction

// amount halved and rounded up during that Power Hour (so 1 stays 1; 0 stays
// 0), otherwise unchanged.
function CraftMenu_PowerHourCost( character, amount, category )
	amount := CInt( amount );
	if( amount <= 0 )
		return amount;
	endif
	if( !CraftMenu_PowerHourHalves( character, category ) )
		return amount;
	endif
	return CInt( Ceil( amount / 2.0 ) );
endfunction

// 2026-12-03: one material amount after the optional costDivider (see the
// header). Never below 1, so a divider can't make a material free.
function CraftMenu_ScaleCost( amount, costDivider, costRoundUp )
	amount := CInt(amount);
	if( costDivider <= 0 or amount <= 0 )
		return amount;
	endif
	var scaled;
	if( costRoundUp )
		scaled := CInt( Ceil( amount / CDbl(costDivider) ) );
	else
		scaled := CInt( amount / CDbl(costDivider) );
	endif
	if( scaled < 1 )
		scaled := 1;
	endif
	return scaled;
endfunction


// ------------------------------------------------------------------
// Generic per-slot resolution (fixed-objtype slots + family slots alike).
// ------------------------------------------------------------------

function CraftMenu_GetMaterialRequest( character, objtype, byref cache )
	var item := CraftMenu_FindTypeInBackpack( character, objtype );
	if( item )
		return MakeBackpackRequest( character, item );
	endif

	var dataFileHandle := 0;
	if( !GetObjProperty(character, "omegacache_no_autodraw") )
		var access := CraftMenu_GetCachedAccess( character, cache );
		if( access )
			dataFileHandle := access.df;
		endif
	endif

	// No physical item to read .color from (cache-only) -- fall back to the
	// objtype's own registered default color instead of hardcoding 0, or a
	// colored material crafted purely from the cache loses its hue entirely.
	var default_color := 0;
	var desc_info := GetItemDescriptor(objtype);
	if( desc_info and desc_info.Color )
		default_color := CInt(desc_info.Color);
	endif

	return struct{
		objtype              := CInt(objtype),
		key                  := 0,
		color                := default_color,
		quality              := 0,
		preferredSourceOrder := array{ BACKPACK, OMEGA_CACHE },
		dataFileHandle       := dataFileHandle,
		houseSerial          := 0,
		leaseKey             := 0
	};
endfunction


function CraftMenu_FindTypeInBackpack( character, objtype )
	foreach item in EnumerateItemsInContainer( character.backpack )
		if( item.objtype == objtype )
			return item;
		endif
	endforeach
	return 0;
endfunction


function CraftMenu_GetFixedMaterialTotal( character, objtype, byref cache )
	return CraftMenu_StockTotal( character, objtype, cache );
endfunction


function CraftMenu_HasEnoughOfSlot( character, materialType, amountNeeded, fixedObjtype, byref cache )
	if( CraftMenu_IsPickableFamily(materialType) )
		return CraftMenu_GetFamilyTotal(character, materialType, cache) >= amountNeeded;
	else
		return CraftMenu_GetFixedMaterialTotal(character, CInt(fixedObjtype), cache) >= amountNeeded;
	endif
endfunction


// 2026-12-21 (review): adds a slot's amount to what the recipe already takes of the same material (family or
// fixed objtype) and returns the sum. needed = a dictionary kept for one recipe.
function CraftMenu_AddUpSlot( byref needed, materialType, fixedObjtype, amount )
	var slot_key := "type:" + CStr( CInt(fixedObjtype) );
	if( CraftMenu_IsPickableFamily(materialType) )
		slot_key := "family:" + materialType;
	endif
	needed[slot_key] := CInt(needed[slot_key]) + amount;
	return needed[slot_key];
endfunction


// DescribeSlot only ever resolves the one recipe's own slot (not a loop over
// many recipes), so it doesn't benefit from memoizing its OWN fixed-material
// total across calls -- but it's called up to 3x per single detail-gump
// redraw (once per slot), so it still needs to share the caller's access
// cache (byref cache, see the PERFORMANCE note at the top of this file)
// rather than resolving FindAccessibleContainer fresh each time.
function CraftMenu_DescribeSlot( character, materialType, fixedObjtype, chosenRequest, byref cache )
	if( chosenRequest )
		return GetItemDisplayName(CInt(chosenRequest.objtype)) + " (" + GetAvailableResource(character, chosenRequest).total + " available)";
	endif
	if( CraftMenu_IsPickableFamily(materialType) )
		return "not chosen yet (click to pick one)";
	endif
	var resolved := CInt(fixedObjtype);
	return GetItemDisplayName(resolved) + " (" + CraftMenu_GetFixedMaterialTotal(character, resolved, cache) + " available)";
endfunction


// If the player never opened the picker for this slot, resolve a sensible
// default automatically: for a family slot, defer to
// CraftMenu_ResolveFamilyDefault; for everything else there's only one
// possible objtype anyway.
function CraftMenu_ResolveDefaultSlot( character, materialType, fixedObjtype, byref cache, amount := 0, skill_id := 0 )
	if( !CraftMenu_IsPickableFamily(materialType) )
		return CraftMenu_GetMaterialRequest( character, CInt(fixedObjtype), cache );
	endif
	return CraftMenu_ResolveFamilyDefault( character, materialType, cache, amount, skill_id );
endfunction


// ------------------------------------------------------------------
// Category + recipe-detail gumps.
// ------------------------------------------------------------------

// Reads the display name for a skill id out of :attributes:skillsdef (the same
// data source starteqp.inc's GetSkillName uses) -- kept local instead of
// including starteqp.inc so this stays a self-contained one-line lookup
// rather than pulling in that file's other, unrelated content.
function CraftMenu_GetSkillName( skillid )
	var skills_cfg := ReadConfigFile( ":attributes:skillsdef" );
	var name := skills_cfg[skillid].name;
	if( !name or name == "" )
		return "Skill " + CStr(CInt(skillid));
	endif
	return name;
endfunction


// Same behavior as typing ".autoloop" with no argument (see
// scripts/textcmd/player/autoloop.src) -- always prompts, since a gump
// button click never carries an amount the way ".autoloop 5" would. Every
// craft menu offers this as its first Options entry so a player who has
// never configured autoloop isn't stuck getting the "how many loops?" gump
// on every single Make click.
function CraftMenu_ConfigureAutoloop( character )
	const CRAFTMENU_AUTOLOOP_MAX := 9999;

	var number := CInt( SendTextEntryGump(character, "How many? [0-"+CRAFTMENU_AUTOLOOP_MAX+"]", TE_CANCEL_ENABLE, TE_STYLE_NORMAL, 4) );

	if( number > CRAFTMENU_AUTOLOOP_MAX )
		number := CRAFTMENU_AUTOLOOP_MAX;
	elseif( number < 0 )
		number := 0;
	endif

	SetObjProperty( character, "autoloop", number );

	if( number == 0 )
		SendSysMessage( character, "Autoloop configured to ask you how many loops to do.", 3, 89 );
	elseif( number == 1 )
		SendSysMessage( character, "Autoloop configured to loop 1 time.", 3, 89 );
	else
		SendSysMessage( character, "Autoloop configured to loop " + number + " times.", 3, 89 );
	endif
endfunction


// True if the player currently has enough skill and enough of every required
// material (summed across the whole family for a pickable-family slot, since
// we haven't asked which specific one yet) to make at least 1 of this
// element. appear_at is the (usually negative) skill-visibility margin below
// the recipe's own Skill difficulty at which it starts showing up. `cache`
// is a dictionary the caller keeps across a whole loop of these calls (see
// the PERFORMANCE note at the top of this file) -- it's byref because this
// dialect copies structs/dictionaries into a call by value otherwise, which
// would silently throw away every memoized total on return.
//
// CoSkillid/CoSkill (optional) add a second skill requirement, gated the
// same way as the primary Skill -- see bowcraft.cfg's Fire Bow/Ice Bow/
// Thunder Crossbow (Magery, to imbue the elemental reagent) for the
// reference example. Unlike carpentry.cfg's CoSkillid/CoSkill/CoMaterial,
// there's no separate co-material check here -- the "second thing" is
// already whatever the recipe's own Material2/Material3 slot models.
//
// qualityDivider/materialQualityDifficulty (optional, both default off)
// support Blacksmithy/Tinkering/Carpentry-style material-quality scaling,
// where a recipe gets HARDER the rarer the material family-member you use
// (see blacksmithy.cfg's ore Difficulty table). Since the category list is
// built before the player has picked a specific ingot/log, visibility is
// judged against whichever family-member CraftMenu_ResolveDefaultSlot would
// pick right now -- the caller (CraftMenu_ShowCategoryGump) resolves that
// ONCE per MaterialType per gump build (not once per recipe) and passes the
// resulting Difficulty number in here. This only ever applies to the
// PRIMARY slot -- CoSkillid/CoSkill (the co-material's skill gate) is always
// a flat requirement, not scaled by the co-material's own quality, even for
// Carpentry's Ingot/Cloth/Bone co-materials. The actual crafting roll still
// uses whichever material the player really ends up with, computed locally
// in that skill's own .src via CraftMenu_GetFamilyQualityDifficulty.
function CraftMenu_CanMakeElement( character, key, cfg, skill_id, appear_at, byref cache, qualityDivider := 0, materialQualityDifficulty := 0, costDivider := 0, costRoundUp := 0 )

	// 2026-12-21 (review): the recipe is looked up once here (it was cfg[key] 20 to 25 times).
	var element := cfg[key];

	// 2026-12-03: optional per-recipe gate (e.g. Alchemy Plus's mage-only Totem/Elixir).
	if( element.RequiresCProp )
		if( !GetObjProperty( character, element.RequiresCProp ) )
			//CraftMenu_Debug( "REJECT key=" + key + " -- lacks cprop " + cfg[key].RequiresCProp );
			return 0;
		endif
	endif

	var effective_skill := GetEffectiveSkill( character, skill_id );
	var diff := element.Skill;
	if( qualityDivider > 0 )
		diff := diff + Cint( materialQualityDifficulty / qualityDivider );
	endif
	if( diff < 1 )
		diff := 1;
	elseif( diff > 150 )
		diff := 150;
	endif
	if( effective_skill < ( diff + appear_at ) )
		//CraftMenu_Debug( "REJECT key=" + key + " -- primary skill " + effective_skill + " < needed " + (diff + appear_at) + " (diff=" + diff + " appear_at=" + appear_at + ")" );
		return 0;
	endif

	if( element.CoSkillid )
		var co_diff := element.CoSkill;
		if( co_diff < 1 )
			co_diff := 1;
		elseif( co_diff > 150 )
			co_diff := 150;
		endif
		if( GetEffectiveSkill( character, CInt(element.CoSkillid) ) < ( co_diff + appear_at ) )
			//CraftMenu_Debug( "REJECT key=" + key + " -- CoSkillid " + cfg[key].CoSkillid + " skill " + GetEffectiveSkill(character, CInt(cfg[key].CoSkillid)) + " < needed " + (co_diff + appear_at) );
			return 0;
		endif
	endif

	// 2026-12-03: amounts go through CraftMenu_ScaleCost (a no-op unless the
	// caller passed a costDivider), and a 4th slot is checked.
	// 2026-12-04: then the Power Hour halving, so a recipe affordable at half
	// cost is listed during a Half-Resources Power Hour.
	// 2026-12-21 (review): slots that take the same material are added up (CraftMenu_AddUpSlot), so a
	// recipe that takes logs twice is only listed when both lots are there.
	var category := element.Category;
	var slot_needs := dictionary{};
	var need1 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material, costDivider, costRoundUp ), category );
	if( !CraftMenu_HasEnoughOfSlot( character, element.MaterialType, need1, element.Material1Objtype, cache ) )
		//CraftMenu_Debug( "REJECT key=" + key + " -- slot1 " + cfg[key].MaterialType + " short of " + need1 );
		return 0;
	endif
	if( element.Material2Type )
		CraftMenu_AddUpSlot( slot_needs, element.MaterialType, element.Material1Objtype, need1 );
		var need2 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material2, costDivider, costRoundUp ), category );
		need2 := CraftMenu_AddUpSlot( slot_needs, element.Material2Type, element.Material2Objtype, need2 );
		if( !CraftMenu_HasEnoughOfSlot( character, element.Material2Type, need2, element.Material2Objtype, cache ) )
			//CraftMenu_Debug( "REJECT key=" + key + " -- slot2 " + cfg[key].Material2Type + " short of " + need2 );
			return 0;
		endif
	endif
	if( element.Material3Type )
		var need3 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material3, costDivider, costRoundUp ), category );
		need3 := CraftMenu_AddUpSlot( slot_needs, element.Material3Type, element.Material3Objtype, need3 );
		if( !CraftMenu_HasEnoughOfSlot( character, element.Material3Type, need3, element.Material3Objtype, cache ) )
			//CraftMenu_Debug( "REJECT key=" + key + " -- slot3 " + cfg[key].Material3Type + " short of " + need3 );
			return 0;
		endif
	endif
	if( element.Material4Type )
		var need4 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material4, costDivider, costRoundUp ), category );
		need4 := CraftMenu_AddUpSlot( slot_needs, element.Material4Type, element.Material4Objtype, need4 );
		if( !CraftMenu_HasEnoughOfSlot( character, element.Material4Type, need4, element.Material4Objtype, cache ) )
			//CraftMenu_Debug( "REJECT key=" + key + " -- slot4 " + cfg[key].Material4Type + " short of " + need4 );
			return 0;
		endif
	endif

	//CraftMenu_Debug( "ACCEPT key=" + key + " cat=" + cfg[key].Category );
	return 1;

endfunction


// Redraws the left "CATEGORIES" sidebar for one bank of up to
// CRAFTMENU_SIDEBAR_BANK_SIZE categories, plus prev/next-bank icon buttons
// (bottom-left/bottom-right of the panel, no text label -- the matching
// icon-only page buttons on the Selections side already make the meaning
// obvious) if there's more than one bank.
//
// Category, material and bank-nav buttons all close the gump with a button id
// instead of client-side paging -- see CraftMenu_ShowCategoryGump's header
// comment for why (only ONE category's own pages are ever built into a single
// gump send now, so switching categories is a fresh server round-trip, not a
// page flip). Switching banks jumps to the first row of the target bank.
// 2026-12-24: rows = array of structs{ label, btn }, so the same panel can list
// the materials or the categories of one material. with_back adds the row that
// goes back to the materials (the banks are one row shorter then).
function CraftMenu_DrawSidebarBank( byref gump, heading, rows, bank, bank_count, bank_size, with_back )

	CraftMenu_CenteredText( gump, 10, 39, 200, Upper(heading) );

	var start_idx := bank * bank_size;
	var end_idx := Min(start_idx + bank_size, len(rows)) - 1;
	var row_y := 60;
	if( with_back )
		GFAddButton( gump, 15, row_y, 4014, 4016, GF_CLOSE_BTN, CRAFTMENU_BTN_ALL_GROUPS );
		CraftMenu_Text( gump, 50, row_y, 145, "All materials" );
		row_y := row_y + 20;
	endif
	var idx;
	for( idx := start_idx; idx <= end_idx; idx := idx + 1 )
		GFAddButton( gump, 15, row_y, 4005, 4007, GF_CLOSE_BTN, rows[idx+1].btn );
		CraftMenu_Text( gump, 50, row_y, 145, rows[idx+1].label );
		row_y := row_y + 20;
	endfor

	if( bank_count > 1 )
		var nav_y := 280;
		if( bank > 0 )
			GFAddButton( gump, 15, nav_y, 4014, 4016, GF_CLOSE_BTN, rows[(bank-1) * bank_size + 1].btn );
		endif
		if( bank < bank_count - 1 )
			GFAddButton( gump, 178, nav_y, 4005, 4007, GF_CLOSE_BTN, rows[(bank+1) * bank_size + 1].btn );
		endif
	endif

endfunction


// Gump page number for a 0-based selections page. The client always opens a gump
// on page 1, so the page to show first swaps numbers with the real first page.
function CraftMenu_GumpPage( p, open_page )
	if( p == open_page )
		return 1;
	elseif( p == 0 )
		return open_page + 1;
	endif
	return p + 1;
endfunction


// Category + selection gump. Returns the chosen Element's objtype (key into
// cfg), the .value of whichever extra_options entry was clicked, or 0 on
// cancel. extra_options is an array of struct{label, value} rendered in the
// OPTIONS footer panel (pass array{} for none) -- value is returned
// verbatim, so the caller's sentinel just needs to not collide with any real
// recipe-key objtype in cfg.
//
// Both panels paginate independently: a category with more recipes than fit
// on one page gets Previous/Next Page buttons (tailoring's banner/gonfalon
// buckets need this); a cfg with more categories than fit in one sidebar
// gets << Categories / Categories >> bank navigation (tailoring's 17
// categories need this -- 11 was the most the reference OSI mockup ever had
// to show, so this is real pagination the mockup itself never demonstrated).
//
// PERFORMANCE/SCALE: only the CURRENTLY SELECTED category's own pages are
// ever built into one gump send -- switching categories or banks closes the
// gump and rebuilds+resends for the new selection (see the outer while loop
// below and CraftMenu_DrawSidebarBank's CRAFTMENU_BTN_CATEGORY_BASE
// buttons), rather than baking every category's every page into one giant
// client-side-flippable gump. Carpentry's 368 recipes across 20 categories
// (49 total pages) hit "Buffer length exceeded" under the old all-in-one-
// gump approach; bounding each send to one category's own page count (worst
// case ~11 pages for its biggest category) fixed it, and scales to however
// many categories/recipes a future craft adds without hitting the same wall
// again.
function CraftMenu_ShowCategoryGump( character, cfg, title, skill_id, appear_at, extra_options, qualityDivider := 0, costDivider := 0, costRoundUp := 0 )

	//var build_start := ReadGameClock();
	//CraftMenu_Debug( "ShowCategoryGump(" + title + ") starting" );

	var categories := CraftMenu_GetCategories( cfg );
	var all_keys := GetConfigStringKeys( cfg );
	var total_cache := dictionary;

	// Root-cause fix, not just a defensive guard: several crafting cfgs
	// (carpentry.cfg's per-log-color Difficulty/Quality table, blacksmithy.cfg's
	// ore-Difficulty table, tailoring.cfg's hide-Difficulty table, ...) reuse
	// this same file's key namespace for pure lookup data consumed elsewhere
	// (CraftMenu_GetFamilyQualityDifficulty) rather than real recipes -- those
	// blocks have no Category/Skill/MaterialType at all, which is what was
	// crashing CraftMenu_CanMakeElement on missing/Uninit fields. Filter them
	// out here, once, so every loop below only ever sees genuine recipes.
	var real_keys := array{};
	foreach key in all_keys
		if( cfg[key].Category )
			real_keys.append(key);
		endif
	endforeach
	all_keys := real_keys;
	//CraftMenu_Debug( "ShowCategoryGump(" + title + "): " + len(categories) + " categories, " + len(all_keys) + " real recipe keys after filter, skill_id=" + skill_id + " qualityDivider=" + qualityDivider );

	// Blacksmithy/Tinkering/Carpentry-style quality scaling (qualityDivider >
	// 0): each distinct MaterialType's Difficulty is resolved against its
	// current default pick ONCE for this whole gump build (not once per
	// recipe) -- see CraftMenu_CanMakeElement's header comment for why. This
	// only ever covers the PRIMARY slot -- CoSkillid/CoSkill is always flat,
	// not scaled by the co-material's own quality.
	var quality_by_type := dictionary;
	if( qualityDivider > 0 )
		foreach key in all_keys
			var qualKey := cfg[key].MaterialType;
			if( qualKey and !quality_by_type.Exists(qualKey) )
				var qualDiff := 0;
				// 2026-12-21 (review): only Log and Ingot have a quality table (CraftMenu_GetFamilyQualityDifficulty);
				// every other type gave 0 after a full backpack walk, so it is no longer resolved here.
				if( qualKey == "Log" or qualKey == "Ingot" )
					var defaultReq := CraftMenu_ResolveDefaultSlot( character, qualKey, cfg[key].Material1Objtype, total_cache );
					if( defaultReq )
						qualDiff := CraftMenu_GetFamilyQualityDifficulty( qualKey, CInt(defaultReq.objtype) );
					endif
				endif
				quality_by_type[qualKey] := qualDiff;
			endif
		endforeach
	endif

	// Counting pass: figure out which recipes are craftable per category
	// (and therefore how many pages each category needs), and which sidebar
	// bank each category belongs to. Cheap -- server-side only, no gump
	// packet bytes -- so doing this for every category up front (even ones
	// the player never visits this gump-open) is fine. total_cache makes
	// every recipe sharing the same family/fixed material get totalled
	// exactly once for this whole pass, not once per recipe (see the
	// PERFORMANCE note at the top of this file).
	var cat_keys := array{};
	var cat_page_counts := array{};

	// 2026-12-04 (beta logs: 1,580 runaway-script warnings): one pass over the
	// recipes, each checked once and filed under its category. It used to loop
	// every recipe once PER CATEGORY with
	//   if( cfg[key].Category == cat and CraftMenu_CanMakeElement(...) )
	// and both sides of "and" always run here, so the full materials check ran
	// recipes x categories times (thousands for Carpentry's 400 recipes).
	var cat_index := dictionary{};
	var cat_idx := 0;
	foreach cat in categories
		cat_idx := cat_idx + 1;
		cat_index[cat] := cat_idx;
		cat_keys.append( array{} );
	endforeach

	foreach key in all_keys
		var key_cat := cfg[key].Category;
		if( !key_cat or !cat_index.Exists(key_cat) )
			continue;
		endif
		var matQual := 0;
		if( qualityDivider > 0 )
			// Guard matches the populate loop above: a key with no
			// MaterialType (e.g. carpentry.cfg's per-log-color
			// Difficulty/Quality lookup blocks, which reuse this same
			// file's key namespace but aren't real recipes) was never
			// inserted into quality_by_type, so indexing it directly
			// returns an error value that then blows up the division in
			// CraftMenu_CanMakeElement.
			var matType := cfg[key].MaterialType;
			if( matType and quality_by_type.Exists(matType) )
				matQual := quality_by_type[matType];
			endif
		endif
		if( CraftMenu_CanMakeElement(character, key, cfg, skill_id, appear_at, total_cache, qualityDivider, matQual, costDivider, costRoundUp) )
			var bucket := cat_index[key_cat];
			cat_keys[bucket].append( key );
		endif
	endforeach

	cat_idx := 0;
	foreach cat in categories
		cat_idx := cat_idx + 1;
		var keys := cat_keys[cat_idx];
		var pageCount;
		if( len(keys) == 0 )
			pageCount := 1;
		else
			pageCount := CInt(Ceil( Cdbl(len(keys)) / CRAFTMENU_CATEGORY_PAGE_SIZE ));
		endif

		cat_page_counts.append(pageCount);
	endforeach

	//CraftMenu_Debug( "ShowCategoryGump(" + title + ") counting pass done in " + (ReadGameClock()-build_start)
		//+ "s -- categories=" + len(categories) + " recipes=" + len(all_keys) + " materials_totalled=" + total_cache.Size() );

	var total_categories := len(categories);

	// 2026-12-24: which material each category belongs to; no groups = one plain list, as before.
	var groups := CraftMenu_GetGroups( categories );
	var cat_group := dictionary{};
	foreach group in groups
		foreach group_cat in ( group.cats )
			cat_group[group_cat] := _group_iter;
		endforeach
	endforeach

	var current_cat_idx := 1; // 1-based index into categories/cat_keys/etc.
	var current_group := 0; // the material whose categories are listed; 0 = the list of materials (or no groups)
	var open_page := 0; // 0-based page of that category to show first
	// 2026-12-14: back to the category and page of the last pick. 2026-12-24: also the next time the menu is opened.
	var spot := CraftMenu_GetSpot( character, title );
	if( cat_index.Exists(spot[1]) )
		current_cat_idx := cat_index[spot[1]];
		// The list can be shorter now if materials were used up.
		open_page := Min( CInt(spot[2]), cat_page_counts[current_cat_idx] - 1 );
		if( len(groups) )
			current_group := cat_group[current_cat_idx];
		endif
	endif
	var is_sorted := dictionary{};

	while( 1 )

		// The rows of the sidebar, and which bank of them holds the current category.
		var side_rows := array{};
		var side_heading := "Categories";
		var side_back := 0;
		var bank_size := CRAFTMENU_SIDEBAR_BANK_SIZE;
		var bank := 0;
		var pick_material := ( len(groups) > 0 and current_group == 0 );
		if( pick_material )
			side_heading := "Materials";
			foreach group in groups
				side_rows.append( struct{ label := group.name, btn := CRAFTMENU_BTN_GROUP_BASE + _group_iter } );
			endforeach
		else
			var listed := array{};
			if( len(groups) )
				listed := groups[current_group].cats;
				side_heading := groups[current_group].name;
				side_back := 1;
				bank_size := bank_size - 1;
			else
				foreach cat in categories
					listed.append( _cat_iter );
				endforeach
			endif
			foreach listed_cat in listed
				var side_label := categories[listed_cat];
				if( side_back )
					side_label := side_label[len(side_heading) + 3, len(side_label)];
				endif
				side_rows.append( struct{ label := side_label, btn := CRAFTMENU_BTN_CATEGORY_BASE + listed_cat - 1 } );
				if( listed_cat == current_cat_idx )
					bank := CInt( (_listed_cat_iter - 1) / bank_size );
				endif
			endforeach
		endif
		var bank_count := CInt(Ceil( Cdbl(len(side_rows)) / bank_size ));

		// Gump is 655 wide (was 530, +125) so the Selections panel has room
		// for the longest recipe name this framework has to accommodate --
		// Carpentry's "Large Forge Deed [Bellows Both Ends]" (~36 chars,
		// ~288px at CRAFTMENU_APPROX_CHAR_WIDTH) -- without crowding the
		// Skill column. See the Name/Skill column comments below for the
		// resulting widths/positions.
		var gump := GFCreateGump(50, 50, 655, 497);

		// -- Static chrome (drawn once, underneath every LOCAL page of the
		// currently selected category): backdrop, title bar, both panel
		// backgrounds, the checkered overlay, and the OPTIONS footer.
		//
		// The Categories/Selections panels are 20px taller than they used to
		// be (270 instead of 250) to make room for a full buffer row above
		// their page-nav buttons, and the whole OPTIONS block is shifted
		// down that same 20px to make room -- its own content start moves up
		// within the block by roughly that same amount, so this is a wash
		// for OPTIONS and nets out to the same total gump height. See
		// CraftMenu_DrawSidebarBank and the Selections page-nav buttons
		// below for the matching nav_y.
		GFResizePic( gump, 0, 0, CRAFTMENU_BACKDROP, 655, 497 );
		GFPicTiled( gump, 10, 10, 635, 22, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 10, 37, 200, 270, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 215, 37, 430, 270, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 10, 312, 150, 45, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 165, 312, 480, 45, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 10, 362, 635, 125, CRAFTMENU_PANEL_BG );
		GFAddAlphaRegion( gump, 10, 10, 635, 477 );
		CraftMenu_CenteredText( gump, 10, 13, 635, Upper(title) + " MENU" );
		CraftMenu_CenteredText( gump, 10, 314, 150, Upper("Options") );

		// Autoloop is always the first Options entry, on every craft's gump --
		// see CraftMenu_ConfigureAutoloop's header comment for why.
		var opt_y := 367;
		GFAddButton( gump, 15, opt_y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_AUTOLOOP );
		CraftMenu_Text( gump, 50, opt_y, 150, "Set Autoloop Count" );
		opt_y := opt_y + 25;

		foreach opt in extra_options
			GFAddButton( gump, 15, opt_y, 4005, 4007, GF_CLOSE_BTN, CInt(opt.value) );
			CraftMenu_Text( gump, 50, opt_y, 150, opt.label );
			opt_y := opt_y + 25;
		endforeach

		// -- Per-page content: only the SELECTED category's own pages.
		var keys := array{};
		var pageCount := 1;
		if( total_categories > 0 and !pick_material )
			if( !is_sorted.Exists(current_cat_idx) )
				is_sorted[current_cat_idx] := 1;
				cat_keys[current_cat_idx] := CraftMenu_SortKeys( cfg, cat_keys[current_cat_idx] );
			endif
			keys := cat_keys[current_cat_idx];
			pageCount := cat_page_counts[current_cat_idx];
		endif
		var total_keys := len(keys);

		var p;
		for( p := 0; p < pageCount; p := p + 1 )
			GFPage( gump, CraftMenu_GumpPage(p, open_page) );

			CraftMenu_DrawSidebarBank( gump, side_heading, side_rows, bank, bank_count, bank_size, side_back );

			CraftMenu_CenteredText( gump, 215, 39, 430, Upper("Selections") );
			CraftMenu_CenteredText( gump, 565, 39, 75, Upper("Skill") );

			if( pick_material )
				CraftMenu_Text( gump, 220, 60, 415, "Choose a material on the left." );
			elseif( total_keys == 0 )
				CraftMenu_Text( gump, 220, 60, 415, "Nothing craftable in this category yet." );
			else
				var startIdx := p * CRAFTMENU_CATEGORY_PAGE_SIZE;
				var endIdx := Min(startIdx + CRAFTMENU_CATEGORY_PAGE_SIZE, total_keys) - 1;
				var row_y := 60;
				var idx;
				for( idx := startIdx; idx <= endIdx; idx := idx + 1 )
					var key := keys[idx+1];
					GFAddButton( gump, 220, row_y, 4005, 4007, GF_CLOSE_BTN, Cint(key) );
					// 300px fits "Large Forge Deed [Bellows Both Ends]" (the
					// longest recipe name this framework has to accommodate,
					// ~36 chars) without reaching into the Skill column.
					CraftMenu_Text( gump, 255, row_y, 300, cfg[key].Name );
					// Compact skill-requirement readout in place of OSI's
					// per-row "item properties" button (osibsgump.src's
					// 480,y 4011/4012 button) -- we don't have per-item
					// property data to preview, but the skill needed is
					// useful to see without opening the detail gump.
					// Recipes with a real CoSkillid (e.g. bowcraft's
					// elemental bows needing Magery -- see bowcraft.cfg)
					// show both requirements; everything else just shows
					// the one Skill value. When quality scaling is on, this
					// is adjusted the same way CraftMenu_CanMakeElement's
					// visibility check was, against the current default
					// material -- picking a rarer one in the detail gump
					// can still push the real requirement higher than shown.
					var displaySkill := CInt(cfg[key].Skill);
					if( qualityDivider > 0 )
						// Same guard as the counting pass above -- a key
						// with no MaterialType was never inserted into
						// quality_by_type, so skip the adjustment instead
						// of indexing an error value.
						var rowMatType := cfg[key].MaterialType;
						if( rowMatType and quality_by_type.Exists(rowMatType) )
							displaySkill := displaySkill + Cint( quality_by_type[rowMatType] / qualityDivider );
						endif
						if( displaySkill > 150 )
							displaySkill := 150;
						endif
					endif
					var skill_readout := CStr(displaySkill);
					if( cfg[key].CoSkillid )
						skill_readout := skill_readout + " : " + CStr(CInt(cfg[key].CoSkill));
					endif
					// Column sized/positioned off "150 : 150" (the biggest
					// this text ever gets, since 150 is this shard's real
					// skill cap -- see project_zh_skill_cap) so it sits
					// flush against the panel's right edge, leaving the
					// Name column beside it as much room as possible.
					CraftMenu_Text( gump, 565, row_y, 75, skill_readout );
					row_y := row_y + 20;
				endfor
			endif

			// Icon-only nav, bottom corners of the panel -- no text label
			// needed, matches the sidebar bank-nav buttons. y matches
			// CraftMenu_DrawSidebarBank's nav_y (280) so both panels leave
			// the same buffer row above their nav row. Local page numbers
			// (1..pageCount) since this send only ever contains one
			// category's pages now.
			if( p > 0 )
				GFAddButton( gump, 220, 280, 4014, 4016, GF_PAGE_BTN, CraftMenu_GumpPage(p - 1, open_page) );
			endif
			if( p < pageCount - 1 )
				GFAddButton( gump, 605, 280, 4005, 4007, GF_PAGE_BTN, CraftMenu_GumpPage(p + 1, open_page) );
			endif
		endfor

		//CraftMenu_Debug( "ShowCategoryGump(" + title + ") built category " + current_cat_idx + " (" + pageCount + " pages) in "
			//+ (ReadGameClock()-build_start) + "s, sending..." );

		var result := GFSendGump( character, gump );
		if( !result )
			return 0;
		endif

		var btn := CInt(result[0]);
		if( btn >= CRAFTMENU_BTN_CATEGORY_BASE and btn < CRAFTMENU_BTN_CATEGORY_BASE + total_categories )
			current_cat_idx := (btn - CRAFTMENU_BTN_CATEGORY_BASE) + 1;
			open_page := 0;
			if( len(groups) )
				current_group := cat_group[current_cat_idx];
			endif
			CraftMenu_SetSpot( character, title, categories[current_cat_idx], 0 );
		elseif( btn > CRAFTMENU_BTN_GROUP_BASE and btn <= CRAFTMENU_BTN_GROUP_BASE + len(groups) )
			// 2026-12-24: a material was picked: list its categories, on the first one with something to make.
			current_group := btn - CRAFTMENU_BTN_GROUP_BASE;
			open_page := 0;
			current_cat_idx := groups[current_group].cats[1];
			foreach group_cat in ( groups[current_group].cats )
				if( len(cat_keys[group_cat]) > 0 )
					current_cat_idx := group_cat;
					break;
				endif
			endforeach
		elseif( btn == CRAFTMENU_BTN_ALL_GROUPS and len(groups) > 0 )
			current_group := 0;
			open_page := 0;
		elseif( btn == CRAFTMENU_BTN_AUTOLOOP )
			CraftMenu_ConfigureAutoloop( character );
			// Stay on the same category/bank -- configuring autoloop isn't a
			// pick, just a settings tweak mid-browse.
		else
			// 2026-12-21 (review): only a button this window really drew counts. A forged reply could pick a
			// recipe the list hides (RequiresCProp, skill or materials missing).
			var offered := 0;
			foreach picked_key in keys
				if( CInt(picked_key) == btn )
					offered := 1;
					CraftMenu_SetSpot( character, title, categories[current_cat_idx], CInt( (_picked_key_iter - 1) / CRAFTMENU_CATEGORY_PAGE_SIZE ) );
					break;
				endif
			endforeach
			foreach offered_opt in extra_options
				if( CInt(offered_opt.value) == btn )
					offered := 1;
				endif
			endforeach
			if( !offered )
				return 0;
			endif
			return btn;
		endif

	endwhile

endfunction


// 2026-12-09: item preview on the detail page.
// Preview area = the right-hand panel below its PREVIEW header.
const CRAFTMENU_PREVIEW_CX       := 592;    // centre x (panel 525..660)
const CRAFTMENU_PREVIEW_CY       := 186;    // centre y (60..312)
const CRAFTMENU_PREVIEW_DEFAULT_X := 540;   // no bounds entry: fixed top-left spot
const CRAFTMENU_PREVIEW_DEFAULT_Y := 70;
const CRAFTMENU_GOLD_HUE         := 0x0033; // = GOLD_COLOR in craftingfunctions.inc

// Art + placement for the preview. The crafted objtype is ResultObjtype when
// set, else the recipe's own key; a custom objtype (0x4000+) maps to its real
// art via the itemdesc Graphic. A TilePic draws the whole bitmap from its
// top-left and can't be scaled, so x/y centre the art's VISIBLE pixels using
// :crafting:previewart (generated by pythonscripts/_gen_craft_preview_art_cfg.py
// from the client art; covers every item graphic since 2026-12-11, so re-run
// it only when the client art changes); a graphic missing
// there gets a fixed spot instead. Returns 0 when there's no art to show.
function CraftMenu_GetPreviewArt( element, objtype )
	var made := CInt(objtype);
	if( element.ResultObjtype )
		made := CInt(element.ResultObjtype);
	endif

	var graphic := 0;
	var hue := 0;
	var desc := GetItemDescriptor( made );
	if( desc )
		graphic := CInt(desc.Graphic);
		hue := CInt(desc.Color);
	endif
	if( !graphic and made > 0 and made <= 0xFFFF )
		graphic := made;
	endif
	if( element.Color )
		hue := CInt(element.Color);
	endif
	if( !graphic )
		return 0;
	endif

	var px := CRAFTMENU_PREVIEW_DEFAULT_X;
	var py := CRAFTMENU_PREVIEW_DEFAULT_Y;
	var bounds := FindConfigElem( ReadConfigFile( ":crafting:previewart" ), graphic );
	if( bounds )
		px := CRAFTMENU_PREVIEW_CX - CInt(bounds.X) - CInt( CInt(bounds.W) / 2 );
		py := CRAFTMENU_PREVIEW_CY - CInt(bounds.Y) - CInt( CInt(bounds.H) / 2 );
	endif

	// 2026-12-24: furniture built from several pieces shows all of them.
	var pieces := array{ struct{ graphic := graphic, x := px, y := py, hue := 0 } };
	var extra_width := 0;
	if( element.MakeDeed )
		var built := CraftMenu_GetBuiltPieces( CInt(element.MakeDeed), made );
		if( built )
			pieces := built.pieces;
			extra_width := built.extra_width;
		endif
	endif

	return struct{ made := made, hue := hue, pieces := pieces, extra_width := extra_width };
endfunction


// 2026-12-24: where to draw every piece of a deeded add-on, from its build config (pkg/items/deed/built). The
// facing that holds the recipe's own piece is shown, otherwise the first one. Returns 0 for a single piece, or
// when a piece's size is not in :crafting:previewpieces (then only the one piece is shown, as before).
function CraftMenu_GetBuiltPieces( deed_objtype, made )
	var deed_elem := FindConfigElem( ReadConfigFile( ":*:itemdesc" ), deed_objtype );
	if( !deed_elem )
		return 0;
	endif
	var build_name := deed_elem.BuildCFG;
	if( !build_name )
		return 0;
	endif
	var build_cfg := ReadConfigFile( build_name );
	if( !build_cfg )
		return 0;
	endif

	var components := array{};
	foreach facing in GetConfigIntKeys( build_cfg )
		var facing_parts := GetConfigStringArray( build_cfg[facing], "Component" );
		if( !len(components) )
			components := facing_parts;
		endif
		var has_made := 0;
		foreach part_line in facing_parts
			if( CInt( SplitWords(part_line)[1] ) == made )
				has_made := 1;
			endif
		endforeach
		if( has_made )
			components := facing_parts;
			break;
		endif
	endforeach
	if( len(components) < 2 )
		return 0;
	endif

	var sizes := ReadConfigFile( ":crafting:previewpieces" );
	var bounds_cfg := ReadConfigFile( ":crafting:previewart" );
	var rows := array{};
	var min_x := 9999, min_y := 9999, max_x := -9999, max_y := -9999;
	foreach part_line in components
		var words := SplitWords( part_line );
		var part_graphic := CInt( words[1] );
		var part_desc := GetItemDescriptor( part_graphic );
		if( part_desc )
			part_graphic := CInt( part_desc.Graphic );
		endif
		var size := FindConfigElem( sizes, part_graphic );
		var bounds := FindConfigElem( bounds_cfg, part_graphic );
		if( !size or !bounds )
			return 0;
		endif
		var tile_x := CInt( words[2] );
		var tile_y := CInt( words[3] );
		var tile_z := CInt( words[4] );
		// The client draws item art with its bottom centre on the tile.
		var left := ( tile_x - tile_y ) * 22 - CInt( CInt(size.W) / 2 );
		var top := ( tile_x + tile_y ) * 22 - tile_z * 4 - CInt(size.H);
		min_x := Min( min_x, left + CInt(bounds.X) );
		min_y := Min( min_y, top + CInt(bounds.Y) );
		max_x := Max( max_x, left + CInt(bounds.X) + CInt(bounds.W) );
		max_y := Max( max_y, top + CInt(bounds.Y) + CInt(bounds.H) );
		// Back to front, then bottom to top.
		var depth := ( tile_x + tile_y + 100 ) * 1000000 + ( tile_z + 200 ) * 1000 + _part_line_iter;
		rows.append( array{ depth, struct{ graphic := part_graphic, x := left, y := top, hue := CInt( words[5] ) } } );
	endforeach
	rows.sort( 1 );

	var extra_width := Max( 0, max_x - min_x + 14 - 135 );
	var shift_x := CRAFTMENU_PREVIEW_CX + CInt( extra_width / 2 ) - CInt( ( min_x + max_x ) / 2 );
	var shift_y := CRAFTMENU_PREVIEW_CY - CInt( ( min_y + max_y ) / 2 );
	var pieces := array{};
	foreach row in rows
		var piece := row[2];
		piece.x := piece.x + shift_x;
		piece.y := piece.y + shift_y;
		pieces.append( piece );
	endforeach
	return struct{ pieces := pieces, extra_width := extra_width };
endfunction


// Preview hue for the materials currently picked -- mirrors what each
// craft's own make code paints the item, so the picture matches the result.
// Returns 0 when the material doesn't tint the item (the caller then keeps
// the itemdesc/recipe hue). Keep in step with:
//   carpentry.src (name_res), ApplyMaterialProperties in
//   craftingfunctions.inc (blacksmithy/tailoring/tinkering), bowcraft.src
//   CraftLogRecipe (logs_color + reagent fallback), refinement_gump.src.
function CraftMenu_PreviewMaterialHue( skill_id, element, made, slot1Request, slot2Request )
	var naming := slot1Request;
	var log_hue := 0;

	case( skill_id )
		SKILLID_CARPENTRY:
			// 2026-12-10: the log colours the item; a non-iron ingot takes over
			// only when the log is the plain one (carpentry.src name_res).
			if( slot2Request )
				if( IsIngot( slot2Request ) && CInt(slot2Request.objtype) != UOBJ_IRON_INGOT )
					var carp_cfg := ReadConfigFile( ":carpentry:carpentry" );
					var log_elem := carp_cfg[CInt(slot1Request.objtype)];
					if( log_elem && !log_elem.Name )
						if( CInt(slot2Request.objtype) == UOBJ_GOLD_INGOT )
							return CRAFTMENU_GOLD_HUE;
						endif
						return CInt(slot2Request.color);
					endif
				endif
			endif
			return CInt(slot1Request.color);

		SKILLID_TINKERING:
			// tinkeringfunctions.inc names/colours from slot 2 for the wood-or-ore
			// statues (2026-12-11: not the jewelry's gem slot).
			if( element.Material2Type == CRAFTMENU_FAMILY_LOG_OR_INGOT and slot2Request )
				naming := slot2Request;
			endif
			if( CInt(naming.objtype) == UOBJ_GOLD_INGOT or CInt(slot1Request.objtype) == UOBJ_GOLD_INGOT )
				return CRAFTMENU_GOLD_HUE;
			endif
			return CInt(naming.color);

		SKILLID_BOWCRAFT:
			// Only Log recipes take the material colour; ammo keeps its own.
			if( element.MaterialType != "Log" )
				return 0;
			endif
			log_hue := CInt(slot1Request.color);
			if( !log_hue and element.Material2Type )
				case( made )
					0x6050: log_hue := 3008;
					0xb201: log_hue := 1152;
					0x1403: log_hue := 3026;
				endcase
			endif
			return log_hue;

		SKILLID_BLACKSMITHY:
			// Smelting (ore -> ingot) keeps the ingot's own hue. Also covers
			// crafterboost refinement, which passes Blacksmithy's skill id.
			if( element.Category == "Smelting" )
				return 0;
			endif
			if( CInt(slot1Request.objtype) == UOBJ_GOLD_INGOT )
				return CRAFTMENU_GOLD_HUE;
			endif
			return CInt(slot1Request.color);

		SKILLID_TAILORING:
			return CInt(slot1Request.color);
	endcase

	return 0; // Alchemy and anything else: potions keep their own hue
endfunction


// Detail page for one recipe: shows required materials with picker buttons,
// then Make Max/Make Number/Make Now/(Make Bulk). skill_label is used only
// for the "<skill_label> skill needed"/"Your <skill_label>" text lines.
// extra_notes is an array of extra strings shown in the NOTES row (pass
// array{} for none -- e.g. bowcraft's Log-only maker's-mark/color notices).
//
// Returns 0 if the player backed out, or a struct{mode, qty, slot1, slot2,
// slot3, maxCraftable} once they committed to crafting -- mode is "max",
// "number", "now", or "bulk"; qty is only meaningful for "bulk" (AutoLoop is
// already initialized with the right count for the other three modes before
// this returns). The caller is responsible for dispatching mode/slot* into
// its own crafting-execution functions.
function CraftMenu_ShowDetailGump( character, cfg, objtype, skill_id, skill_label, extra_notes, qualityDivider := 0, costDivider := 0, costRoundUp := 0 )

	var element := cfg[objtype];
	if( !element )
		return 0;
	endif

	// Shared for this whole detail-gump session (see the PERFORMANCE note at
	// CraftMenu_GetCachedAccess) -- every slot resolution/redraw/Pick click
	// below shares one Omega Cache access lookup instead of re-resolving it
	// each time. A brand new session (recipe picked again from the category
	// gump) gets its own fresh dictionary, so nothing here persists longer
	// than one open-to-close pass through this gump.
	var cache := dictionary;

	// Pre-resolve a default for every slot up front (instead of only when
	// Make is clicked) so the description line shows a real material and
	// count right away -- e.g. "Log (140 available)" -- rather than
	// "not chosen yet" for slots the player almost never needs to hand-pick.
	// The Pick button still works for overriding to a specific variant.
	// 2026-12-03: amounts as this character pays them (costDivider, see the header).
	// 2026-12-04: and halved during a Half-Resources Power Hour, with a note.
	var show1 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material, costDivider, costRoundUp ), element.Category );
	var show2 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material2, costDivider, costRoundUp ), element.Category );
	var show3 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material3, costDivider, costRoundUp ), element.Category );
	var show4 := CraftMenu_PowerHourCost( character, CraftMenu_ScaleCost( element.Material4, costDivider, costRoundUp ), element.Category );

	// 2026-12-24: the amount makes the backpack come first (CraftMenu_PackDefault).
	var slot1Request := CraftMenu_ResolveDefaultSlot( character, element.MaterialType, element.Material1Objtype, cache, CInt(show1), skill_id );
	var slot2Request;
	if( element.Material2Type )
		slot2Request := CraftMenu_ResolveDefaultSlot( character, element.Material2Type, element.Material2Objtype, cache, CInt(show2), skill_id );
	endif
	var slot3Request;
	if( element.Material3Type )
		slot3Request := CraftMenu_ResolveDefaultSlot( character, element.Material3Type, element.Material3Objtype, cache, CInt(show3), skill_id );
	endif
	var slot4Request;
	if( element.Material4Type )
		slot4Request := CraftMenu_ResolveDefaultSlot( character, element.Material4Type, element.Material4Objtype, cache, CInt(show4), skill_id );
	endif

	var notes_shown := array{};
	foreach extra_note in extra_notes
		notes_shown.append( extra_note );
	endforeach
	if( CraftMenu_PowerHourHalves( character, element.Category ) )
		notes_shown.append( "Power Hour: half materials (the amounts above are halved)." );
	endif

	// 2026-12-09: item preview (player suggestion) -- the page is 140px wider
	// and the picture gets its own centred panel right of the text, so nothing
	// below can overlap it. Tile art can't be scaled; it draws at native size.
	// Its hue follows the picked material (recomputed each redraw, as Pick
	// can change it).
	var preview := CraftMenu_GetPreviewArt( element, objtype );

	while( 1 )

		var wide := 0;	// 2026-12-24: extra room for a preview wider than the panel
		if( preview )
			wide := preview.extra_width;
		endif
		var gump := GFCreateGump(50, 50, 670 + wide, 460);
		GFResizePic( gump, 0, 0, CRAFTMENU_BACKDROP, 670 + wide, 460 );
		GFPicTiled( gump, 10, 10, 650 + wide, 22, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 10, 37, 510, 280, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 525, 37, 135 + wide, 280, CRAFTMENU_PANEL_BG );
		GFPicTiled( gump, 10, 322, 650 + wide, 118, CRAFTMENU_PANEL_BG );
		GFAddAlphaRegion( gump, 10, 10, 650 + wide, 430 );
		CraftMenu_CenteredText( gump, 10, 13, 650 + wide, element.Name );
		CraftMenu_CenteredText( gump, 525, 39, 135 + wide, Upper("Preview") );
		if( preview )
			var preview_hue := CraftMenu_PreviewMaterialHue( skill_id, element, preview.made, slot1Request, slot2Request );
			if( !preview_hue )
				preview_hue := preview.hue;
			endif
			foreach piece in ( preview.pieces )
				var piece_hue := piece.hue;
				if( !piece_hue )
					piece_hue := preview_hue;
				endif
				GFTilePic( gump, piece.x, piece.y, piece.graphic, piece_hue );
			endforeach
		endif

		// Quality scaling (Blacksmithy/Tinkering): the real requirement
		// depends on whichever material is CURRENTLY resolved in slot1 --
		// recomputed every redraw since Pick can change it mid-gump.
		var displaySkillNeeded := CInt(element.Skill);
		if( qualityDivider > 0 and slot1Request )
			var qualDiff := CraftMenu_GetFamilyQualityDifficulty( element.MaterialType, CInt(slot1Request.objtype) );
			displaySkillNeeded := displaySkillNeeded + Cint( qualDiff / qualityDivider );
			if( displaySkillNeeded > 150 )
				displaySkillNeeded := 150;
			endif
		endif

		var y := 42;
		CraftMenu_Text( gump, 16, y, 480, skill_label + " skill needed: " + displaySkillNeeded );
		y := y + 20;
		CraftMenu_Text( gump, 16, y, 480, "Your " + skill_label + ": " + GetEffectiveSkill(character, skill_id) );
		y := y + 20;

		if( element.CoSkillid )
			var co_skill_name := CraftMenu_GetSkillName( CInt(element.CoSkillid) );
			// CoSkill is always flat -- not scaled by the co-material's own
			// quality, unlike the primary skill above.
			CraftMenu_Text( gump, 16, y, 480, co_skill_name + " skill also needed: " + element.CoSkill );
			y := y + 20;
			CraftMenu_Text( gump, 16, y, 480, "Your " + co_skill_name + ": " + GetEffectiveSkill(character, CInt(element.CoSkillid)) );
			y := y + 20;
		endif

		CraftMenu_Text( gump, 16, y+10, 200, Upper("Materials") );
		y := y + 30;

		var slot1Name := CraftMenu_DescribeSlot( character, element.MaterialType, element.Material1Objtype, slot1Request, cache );
		GFAddButton( gump, 16, y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_PICK_MATERIAL );
		CraftMenu_Text( gump, 50, y, 460, element.MaterialType + " (" + show1 + ") -- " + slot1Name );
		y := y + 22;

		if( element.Material2Type )
			var slot2Name := CraftMenu_DescribeSlot( character, element.Material2Type, element.Material2Objtype, slot2Request, cache );
			GFAddButton( gump, 16, y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_PICK_MATERIAL2 );
			CraftMenu_Text( gump, 50, y, 460, element.Material2Type + " (" + show2 + ") -- " + slot2Name );
			y := y + 22;
		endif

		if( element.Material3Type )
			var slot3Name := CraftMenu_DescribeSlot( character, element.Material3Type, element.Material3Objtype, slot3Request, cache );
			GFAddButton( gump, 16, y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_PICK_MATERIAL3 );
			CraftMenu_Text( gump, 50, y, 460, element.Material3Type + " (" + show3 + ") -- " + slot3Name );
			y := y + 22;
		endif

		if( element.Material4Type )
			var slot4Name := CraftMenu_DescribeSlot( character, element.Material4Type, element.Material4Objtype, slot4Request, cache );
			GFAddButton( gump, 16, y, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_PICK_MATERIAL4 );
			CraftMenu_Text( gump, 50, y, 460, element.Material4Type + " (" + show4 + ") -- " + slot4Name );
			y := y + 22;
		endif

		if( len(notes_shown) > 0 )
			CraftMenu_Text( gump, 16, y+12, 200, Upper("Notes") );
			var note_y := y + 32;
			foreach note in notes_shown
				CraftMenu_Text( gump, 16, note_y, 480, note );
				note_y := note_y + 20;
			endforeach
		endif

		GFAddButton( gump, 16, 340, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_BACK );
		CraftMenu_Text( gump, 50, 341, 100, "Back" );
		GFAddButton( gump, 170, 340, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_MAKE_MAX );
		CraftMenu_Text( gump, 204, 341, 140, "Make Max" );
		GFAddButton( gump, 330, 340, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_MAKE_NUMBER );
		CraftMenu_Text( gump, 364, 341, 150, "Make Number" );
		GFAddButton( gump, 16, 365, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_MAKE_NOW );
		CraftMenu_Text( gump, 50, 366, 100, "Make Now" );

		if( element.Bulk )
			GFAddButton( gump, 170, 365, 4005, 4007, GF_CLOSE_BTN, CRAFTMENU_BTN_MAKE_BULK );
			CraftMenu_Text( gump, 204, 366, 140, "Make Bulk" );
		endif

		var result := GFSendGump( character, gump );
		// 2026-12-16: it may have been open for a while. 2026-12-21 (review): so look the cache up again too, not only the stock.
		CraftMenu_RefreshAccess( character, cache, slot1Request, slot2Request, slot3Request, slot4Request );
		if( !result )
			return 0;
		endif

		var btn := CInt(result[0]);

		if( btn == CRAFTMENU_BTN_BACK )
			return 0;

		elseif( btn == CRAFTMENU_BTN_PICK_MATERIAL )
			if( CraftMenu_IsPickableFamily(element.MaterialType) )
				var picked := CraftMenu_PickFamilyMaterial( character, element.MaterialType, cache );
				if( picked )
					slot1Request := picked;
				endif
			else
				SendSysMessage( character, "There's only one kind of that -- nothing to choose." );
			endif

		elseif( btn == CRAFTMENU_BTN_PICK_MATERIAL2 )
			if( CraftMenu_IsPickableFamily(element.Material2Type) )
				var picked2 := CraftMenu_PickFamilyMaterial( character, element.Material2Type, cache );
				if( picked2 )
					slot2Request := picked2;
				endif
			else
				SendSysMessage( character, "There's only one kind of that -- nothing to choose." );
			endif

		elseif( btn == CRAFTMENU_BTN_PICK_MATERIAL3 )
			if( CraftMenu_IsPickableFamily(element.Material3Type) )
				var picked3 := CraftMenu_PickFamilyMaterial( character, element.Material3Type, cache );
				if( picked3 )
					slot3Request := picked3;
				endif
			else
				SendSysMessage( character, "There's only one kind of that -- nothing to choose." );
			endif

		elseif( btn == CRAFTMENU_BTN_PICK_MATERIAL4 )
			if( CraftMenu_IsPickableFamily(element.Material4Type) )
				var picked4 := CraftMenu_PickFamilyMaterial( character, element.Material4Type, cache );
				if( picked4 )
					slot4Request := picked4;
				endif
			else
				SendSysMessage( character, "There's only one kind of that -- nothing to choose." );
			endif

		elseif( btn == CRAFTMENU_BTN_MAKE_MAX or btn == CRAFTMENU_BTN_MAKE_NUMBER or btn == CRAFTMENU_BTN_MAKE_NOW or btn == CRAFTMENU_BTN_MAKE_BULK )

			if( !slot1Request )
				slot1Request := CraftMenu_ResolveDefaultSlot( character, element.MaterialType, element.Material1Objtype, cache );
			endif
			if( element.Material2Type and !slot2Request )
				slot2Request := CraftMenu_ResolveDefaultSlot( character, element.Material2Type, element.Material2Objtype, cache );
			endif
			if( element.Material3Type and !slot3Request )
				slot3Request := CraftMenu_ResolveDefaultSlot( character, element.Material3Type, element.Material3Objtype, cache );
			endif
			if( element.Material4Type and !slot4Request )
				slot4Request := CraftMenu_ResolveDefaultSlot( character, element.Material4Type, element.Material4Objtype, cache );
			endif

			if( !slot1Request or (element.Material2Type and !slot2Request) or (element.Material3Type and !slot3Request) or (element.Material4Type and !slot4Request) )
				SendSysMessage( character, "You don't have the materials to make that." );
				return 0;
			endif

			// 2026-10-03: count with the Half-Resources power hour cost, rounded up like the crafts
			// themselves do (it used the full cost, so Make Max stopped well short of your stock).
			// 2026-12-04: show1-4 already carry the costDivider and the Power Hour
			// halving (CraftMenu_PowerHourCost), the same amounts every craft loop
			// now charges, so nothing more is halved here.
			var cost1 := show1;
			var cost2 := show2;
			var cost3 := show3;
			var cost4 := show4;

			// 2026-12-03 (review): a family member worth more than one plain unit
			// (materialfamilies.cfg Worth) needs fewer of itself per item.
			cost1 := CraftMenu_WorthCost( element.MaterialType, slot1Request, cost1 );
			cost2 := CraftMenu_WorthCost( element.Material2Type, slot2Request, cost2 );
			cost3 := CraftMenu_WorthCost( element.Material3Type, slot3Request, cost3 );
			cost4 := CraftMenu_WorthCost( element.Material4Type, slot4Request, cost4 );

			if( cost1 < 1 )
				cost1 := 1;
			endif

			// 2026-12-21 (review): slots that take the same objtype share one stock, so their costs are added up
			// first (same rule as HasCraftingResources).
			var unit_costs := dictionary{};
			AddCraftNeed( unit_costs, slot1Request, cost1 );
			if( element.Material2Type and cost2 > 0 )
				AddCraftNeed( unit_costs, slot2Request, cost2 );
			endif
			if( element.Material3Type and cost3 > 0 )
				AddCraftNeed( unit_costs, slot3Request, cost3 );
			endif
			if( element.Material4Type and cost4 > 0 )
				AddCraftNeed( unit_costs, slot4Request, cost4 );
			endif

			var maxCraftable := GetAvailableResource(character, slot1Request).total / unit_costs[CInt(slot1Request.objtype)];
			if( element.Material2Type and cost2 > 0 )
				maxCraftable := Min( maxCraftable, GetAvailableResource(character, slot2Request).total / unit_costs[CInt(slot2Request.objtype)] );
			endif
			if( element.Material3Type and cost3 > 0 )
				maxCraftable := Min( maxCraftable, GetAvailableResource(character, slot3Request).total / unit_costs[CInt(slot3Request.objtype)] );
			endif
			if( element.Material4Type and cost4 > 0 )
				maxCraftable := Min( maxCraftable, GetAvailableResource(character, slot4Request).total / unit_costs[CInt(slot4Request.objtype)] );
			endif
			maxCraftable := CInt(maxCraftable);

			if( maxCraftable < 1 )
				SendSysMessage( character, "You don't have enough materials to make even one." );
				return 0;
			endif

			if( btn == CRAFTMENU_BTN_MAKE_BULK )
				var qty := CInt( SendTextEntryGump( character, "Make how many in one go? [0-"+maxCraftable+"]", TE_CANCEL_ENABLE, TE_STYLE_NORMAL, 5 ) );
				if( qty < 1 )
					SendSysMessage( character, "Nevermind." );
					return 0;
				elseif( qty > maxCraftable )
					qty := maxCraftable;
				endif
				CraftMenu_RefreshAccess( character, cache, slot1Request, slot2Request, slot3Request, slot4Request ); // 2026-12-21 (review): the prompt was open

				AL_charX := character.x;	// 2026-12-24: for CraftMenu_StayOpen; the other modes set it in AutoLoop_init
				AL_charY := character.y;
				return struct{
					mode         := "bulk",
					qty          := qty,
					slot1        := slot1Request,
					slot2        := slot2Request,
					slot3        := slot3Request,
					slot4        := slot4Request,
					maxCraftable := maxCraftable
				};
			endif

			var mode := "now";
			if( btn == CRAFTMENU_BTN_MAKE_MAX )
				AutoLoop_initFixed( character, maxCraftable );
				mode := "max";
			elseif( btn == CRAFTMENU_BTN_MAKE_NUMBER )
				AutoLoop_init( character, maxCraftable );
				CraftMenu_RefreshAccess( character, cache, slot1Request, slot2Request, slot3Request, slot4Request ); // 2026-12-21 (review): the prompt was open
				mode := "number";
			else
				AutoLoop_initFixed( character, 1 );
			endif

			return struct{
				mode         := mode,
				qty          := 0,
				slot1        := slot1Request,
				slot2        := slot2Request,
				slot3        := slot3Request,
				slot4        := slot4Request,
				maxCraftable := maxCraftable
			};

		endif

	endwhile

endfunction
