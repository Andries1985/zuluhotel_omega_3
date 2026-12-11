use uo;
use cfgfile;

include ":mdgumps:yesNo";
include "include/client";
include "include/classes";
include "include/math";

const GOLD_COLOR	:= 0x0033;

// Shared exceptional-quality multiplier: ArmsLore + Crafter-class bonus on
// top of a 100% base. Previously duplicated inline in both tinkering.src and
// bowcraft.src (which had drifted to a 50% base instead of 100% -- a real
// bug, not an intentional archery-specific balance choice, confirmed and
// fixed 2026-09-01). Callers still own their own "is this exceptional"
// roll and their own theitem.quality assignment; this only computes the
// multiplier to apply.
function CalcExceptionalQualityMultiplier(character, crafter)
	var armslore := GetEffectiveSkill( character, SKILLID_ARMSLORE );
	var multiplier := 5 + Cint( armslore / 10 );

	if( crafter )
		multiplier := Cint( multiplier * ClasseBonus( character, CLASSEID_CRAFTER ) );
	endif

	return 100 + multiplier;
endfunction

// name_material (2026-12-10): optional second resource that supplies the
// material name and colour instead of `material` (Carpentry log + special
// ingot, see carpentry.src). Quality always comes from `material`.
function ApplyMaterialProperties(byref product_desc, material, is_exceptional, character, skill_id, name_material := 0)

	var material_cfg;
	//Print("Material Objtype: " + material.objtype + "And name: " + material.Name);

	case(skill_id)
		SKILLID_BLACKSMITHY:
			material_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
		SKILLID_TAILORING:
			material_cfg := ReadConfigFile( ":tailoring:tailoring" );
		SKILLID_CARPENTRY:
			material_cfg := ReadConfigFile( ":carpentry:carpentry" );
		SKILLID_BOWCRAFT:
			material_cfg := ReadConfigFile( ":carpentry:carpentry" );
		SKILLID_TINKERING:
			if( IsIngot( material ) );
				material_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
				//Print("Ingot Material detected for Tinkering.");
			elseif( IsLog( material ) );
				material_cfg := ReadConfigFile( ":carpentry:carpentry" );
				//Print("Log Material detected for Tinkering.");
			endif
		default:
			return 0;
	endcase

	var material_desc := material_cfg[material.objtype];
	var naming_desc := GetNamingMaterialDesc( material_desc, name_material );
	var colour_source := material;
	if( name_material )
		colour_source := name_material;
	endif
	// 2026-12-10: debug Print()s below commented out (console spam on every craft).
	//Print(material_desc.Name);
	//Print(product_desc.Name);
	//Print(product_desc.desc);

	// if (skill_id == SKILLID_CARPENTRY)
	// 	product_desc.Desc := product_desc.Desc;
	// 	Print("Carpentry detected, not adding material name to desc.");
	// else
		if( !naming_desc.Name || naming_desc.Name == "" )
			product_desc.Desc := product_desc.Desc;
			//Print("No material name found, leaving desc as is.");
		else
			product_desc.Material := naming_desc.Name;
			product_desc.Desc := naming_desc.Name +" "+product_desc.Desc;
			//Print("Material Name: " + naming_desc.Name);
			//Print("Product Desc Material: " + product_desc.Material);
		endif
		//product_desc.Desc := material_desc.Name +" "+product_desc.Desc;
	//endif

	//Print(product_desc.desc);
	product_desc.quality := material_desc.Quality;

	if( colour_source.objtype == UOBJ_GOLD_INGOT )
		product_desc.Color := GOLD_COLOR;
	else
		product_desc.Color := colour_source.Color;
	endif

	// 2026-12-10: crafted items are always movable. Furniture whose art is
	// impassable (sword displays, bonsai, futons...) otherwise took tiledata's
	// unmovable default and could neither be picked up nor rotated.
	product_desc.Movable := 1;

	//Specific Exceptional properties
	if(is_exceptional)

		product_desc.CProps.insert( "IsExceptional", 1 );
		product_desc.Desc := "Exceptional " + product_desc.Desc;
		//Print(product_desc.desc);

		if(GetObjProperty(character, "ToggleBuildMark"))
			if( YesNo( character , "Add Builder Mark?" ))
				product_desc.CProps.insert( "CraftedBy", character.name );
				//product_desc.Desc := product_desc.Desc + " (Crafted by " + character.name + ")";
			endif
		else
			product_desc.CProps.insert( "CraftedBy", character.name );
			//product_desc.Desc := product_desc.Desc + " (Crafted by " + character.name + ")";
		endif

		var multiplier := 5 + Cint(GetEffectiveSkill(character, SKILLID_ARMSLORE) / 10 );
		
		if(GetObjProperty(character , CLASSEID_CRAFTER))
			multiplier := Cint(multiplier * ClasseBonus(character, CLASSEID_CRAFTER));
		endif

		multiplier := (100 + multiplier);
        product_desc.quality := Trunc((product_desc.quality * multiplier) / 100.0, 2);

	endif

	product_desc.CProps.insert("CraftedWith", material.objtype);
	product_desc.CProps.insert("BaseName", product_desc.Desc);

	if(product_desc.hitscript)// only weapons have hitscripts, right??
		if (material_desc.ElemDamage)
			product_desc.CProps.insert("ElementalDamage",material_desc.ElemDamage);
		endif
		if (material_desc.SlayType)
			product_desc.CProps.insert("SlayType",material_desc.SlayType);
			product_desc.Hitscript := ":combat:slayerscript";
		endif
	elseif(product_desc.ar)
		foreach cprop in GetConfigStringArray( material_desc , "CProp" );
			var split_prop := SplitWords( cprop );
			var prop_name := split_prop[1];
			var prop_mod  := Cint(split_prop[2]);
			
			var presently := Cint(product_desc.CProps[prop_name]);
			if( !presently )
				presently := 0;
			endif

			if( presently && (abs(prop_mod) > abs(presently) ))
				prop_mod := 0 - presently;
			endif

			var resulting := presently + prop_mod;
			if( resulting > 0 and prop_name == "DefaultDex" )
				resulting := 0;
			endif
			product_desc.CProps[prop_name] := resulting;
		endforeach
	endif

endfunction

function NearASoulforge(me)

	foreach item in ListItemsNearLocation( me.x, me.y, me.z, 2, me.realm )
		if (item.objtype >= UOBJ_MINISOULFORGE_START and item.objtype <= UOBJ_MINISOULFORGE_END)
			return 1;
		elseif (item.objtype >= UOBJ_LARGESOULFORGE_START and item.objtype <= UOBJ_LARGESOULFORGE_END)
			return 1;
		endif
	endforeach

	return 0;

endfunction

function NearAnElvenAnvilOrForge(me)

	foreach item in ListItemsNearLocation( me.x, me.y, me.z, 2, me.realm )
		if (item.objtype == UOBJ_ELVEN_ANVIL1 or item.objtype == UOBJ_ELVEN_ANVIL2 or item.objtype == UOBJ_ELVEN_FORGE)
			return 1;
		endif
	endforeach

	return 0;

endfunction

// OSI-style Blacksmithy requirement: both an anvil-type AND a forge-type
// object within range, whether the player got here via the hand hammer or
// by double-clicking a station directly. Radius 2, matching the other
// station-proximity checks above (NearASoulforge / NearAnElvenAnvilOrForge).
function NearForgeAndAnvil(me)

	var have_anvil := 0;
	var have_forge := 0;

	foreach item in ListItemsNearLocation( me.x, me.y, me.z, 2, me.realm )
		// Blacksmith Machine is a single self-contained apparatus -- every tile
		// in its whole graphic range (0x9A82-0x9A91, 0x9AA8-0x9AA9) is tiledata-
		// labeled "Machine Blacksmith" with no separate matching anvil piece
		// anywhere in the set (unlike Large Forge/Soulforge, which each have a
		// real distinct anvil companion) -- so it satisfies both requirements
		// by itself instead of needing a second object placed next to it.
		if (item.objtype >= UOBJ_BLACKSMITH_MACHINE_START and item.objtype <= UOBJ_BLACKSMITH_MACHINE_END)
			have_anvil := 1;
			have_forge := 1;
		endif
		if (item.objtype == UOBJ_ANVIL1 or item.objtype == UOBJ_ANVIL2 or item.objtype == UOBJ_ELVEN_ANVIL1 or item.objtype == UOBJ_ELVEN_ANVIL2 or (item.objtype >= UOBJ_SOULFORGE_ANVIL_START and item.objtype <= UOBJ_SOULFORGE_ANVIL_END))
			have_anvil := 1;
		endif
		if (item.objtype == UOBJ_SMALL_FORGE or (item.objtype >= UOBJ_FORGE_START and item.objtype <= UOBJ_FORGE_END) or item.objtype == UOBJ_ELVEN_FORGE or item.objtype == UOBJ_SOULFORGE or (item.objtype >= UOBJ_MINISOULFORGE_START and item.objtype <= UOBJ_MINISOULFORGE_END) or (item.objtype >= UOBJ_LARGESOULFORGE_START and item.objtype <= UOBJ_LARGESOULFORGE_END))
			have_forge := 1;
		endif
	endforeach

	return (have_anvil and have_forge);

endfunction

// 2026-12-10: the material cfg entry that names the product. name_material is
// an ingot (blacksmithy.cfg) or a log (carpentry.cfg); 0 keeps material_desc.
function GetNamingMaterialDesc( material_desc, name_material )
	if( !name_material )
		return material_desc;
	endif
	var naming_cfg := ReadConfigFile( ":carpentry:carpentry" );
	if( IsIngot( name_material ) )
		naming_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
	endif
	return naming_cfg[name_material.objtype];
endfunction

// name_material (2026-12-10): see ApplyMaterialProperties.
function ApplyMaterialPropertiesDeed(byref product_desc, material, is_exceptional, character, skill_id, deedname, name_material := 0)

	var material_cfg;
	//Print("Material Objtype: " + material.objtype + "And name: " + material.Name);
	product_desc.deedname := deedname;

	case(skill_id)
		SKILLID_BLACKSMITHY: 
			material_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
		SKILLID_TAILORING:
			material_cfg := ReadConfigFile( ":tailoring:tailoring" );
		SKILLID_CARPENTRY:
			material_cfg := ReadConfigFile( ":carpentry:carpentry" );
		SKILLID_BOWCRAFT:
			material_cfg := ReadConfigFile( ":carpentry:carpentry" );
		SKILLID_TINKERING:
			if( IsIngot( material ) );
				material_cfg := ReadConfigFile( ":blacksmithy:blacksmithy" );
			elseif( IsLog( material ) );
				material_cfg := ReadConfigFile( ":carpentry:carpentry" );
			endif
		default:
			return 0;
	endcase
		
	var material_desc := material_cfg[material.objtype];
	var naming_desc := GetNamingMaterialDesc( material_desc, name_material );
	var colour_source := material;
	if( name_material )
		colour_source := name_material;
	endif
	//Print(material_desc.Name);
	//Print(product_desc.Name);
	//Print(product_desc.deedname);

	// if (skill_id == SKILLID_CARPENTRY)
	// 	product_desc.Desc := product_desc.Desc;
	// else
		if( !naming_desc.Name || naming_desc.Name == "" )
			product_desc.Desc := product_desc.Desc;
		else
			product_desc.Desc := naming_desc.Name +" "+product_desc.Desc;
			product_desc.Material := naming_desc.Name;
			// Print("Material Name: " + naming_desc.Name);
			// Print("Product Desc Material: " + product_desc.Material);
			product_desc.deedname := naming_desc.Name + " " + product_desc.deedname;
		endif
		//product_desc.Desc := material_desc.Name +" "+product_desc.Desc;
	// endif

	product_desc.quality := material_desc.Quality;

	if( colour_source.objtype == UOBJ_GOLD_INGOT )
		product_desc.Color := GOLD_COLOR;
	else
		product_desc.Color := colour_source.Color;
	endif

	//Specific Exceptional properties
	if(is_exceptional)

		product_desc.CProps.insert( "IsExceptional", 1 );
		product_desc.Desc := "Exceptional " + product_desc.Desc;
		product_desc.deedname := "Exceptional " + product_desc.deedname;
		//Print("Deed Name after exceptional: " + product_desc.deedname);

		if(GetObjProperty(character, "ToggleBuildMark"))
			if( YesNo( character , "Add Builder Mark?" ))
				product_desc.CProps.insert( "CraftedBy", character.name );
				//product_desc.Desc := product_desc.Desc + " (Crafted by " + character.name + ")";
			endif
		else
			product_desc.CProps.insert( "CraftedBy", character.name );
			//product_desc.Desc := product_desc.Desc + " (Crafted by " + character.name + ")";
		endif

		var multiplier := 5 + Cint(GetEffectiveSkill(character, SKILLID_ARMSLORE) / 10 );
		
		if(GetObjProperty(character , CLASSEID_CRAFTER))
			multiplier := Cint(multiplier * ClasseBonus(character, CLASSEID_CRAFTER));
		endif

		multiplier := (100 + multiplier);
        product_desc.quality := Trunc((product_desc.quality * multiplier) / 100.0, 2);

	endif

	product_desc.CProps.insert("CraftedWith", material.objtype);
	product_desc.CProps.insert("BaseName", product_desc.Desc);
	product_desc.CProps.insert("DeedName", product_desc.deedname);

	// if(product_desc.hitscript)// only weapons have hitscripts, right??
	// 	if (material_desc.ElemDamage)
	// 		product_desc.CProps.insert("ElementalDamage",material_desc.ElemDamage);
	// 	endif
	// 	if (material_desc.SlayType)
	// 		product_desc.CProps.insert("SlayType",material_desc.SlayType);
	// 		product_desc.Hitscript := ":combat:slayerscript";
	// 	endif
	// elseif(product_desc.ar)
	// 	foreach cprop in GetConfigStringArray( material_desc , "CProp" );
	// 		var split_prop := SplitWords( cprop );
	// 		var prop_name := split_prop[1];
	// 		var prop_mod  := Cint(split_prop[2]);
			
	// 		var presently := Cint(product_desc.CProps[prop_name]);
	// 		if( !presently )
	// 			presently := 0;
	// 		endif

	// 		if( presently && (abs(prop_mod) > abs(presently) ))
	// 			prop_mod := 0 - presently;
	// 		endif

	// 		var resulting := presently + prop_mod;
	// 		if( resulting > 0 and prop_name == "DefaultDex" )
	// 			resulting := 0;
	// 		endif
	// 		product_desc.CProps[prop_name] := resulting;
	// 	endforeach
	// endif

endfunction