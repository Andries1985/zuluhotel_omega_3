use uo;
use cfgfile;

var immunities := {  "AirProtection"		,
			"EarthProtection"	,
			"FreeAction"		,
			"FireProtection"	,
			"HealingIncrease"	,
			"HolyProtection"	,
			"NecroProtection"	,
			"PermMagicImmunity"	,
			"Permmr"		,
			"PermPoisonImmunity"	,
			"PhysicalProtection"	,
		  	"WaterProtection"
		  	 			};
		  	 			
var regenerations := { "HpRegen"		,
			  "ManaRegen"		,
			  "StamRegen"		};
			  

function SetNameByEnchant( item , cursed := 5 )

	if( GetObjProperty( item , "UnIDedMagicalItem" ) )
		EraseObjProperty( item , "UnIDedMagicalItem" );
	endif
	
	SetObjProperty( item , "IDed" , 1 );
	
	var staticname;
	if( cursed == 5 )
		staticname := GetObjProperty( item , "StaticName" );
	else
		staticname := GetObjProperty( item , "StaticCursedName" );
	endif
	
	if( staticname )
		var static_c := Cint( GetObjProperty( item , "StaticColor" ) );
		if( static_c )
			item.color := static_c;
		endif
		SetName( item , staticname );
		return;
	endif
	
	var basename := GetObjProperty( item , "BaseName" );
	if( !basename )
		var conf := ReadConfigFile(":*:itemdesc");
		var newname := conf[item.objtype].Desc;
		if( newname )	// 2026-12-04: some itemdesc entries have no Desc; keep the current name
			SetName( item , newname );
		endif
	else
		SetName( item , basename );
	endif
	

	//See if the base item is a normal one or a special one
	if (GetObjProperty( item , "Enchanted" ))
		SetName( item , GetObjProperty( item , "Enchanted" ) + " " + item.desc );
	endif

	//See if there's a special color for the item
	if (GetObjProperty( item , "EnchantColor" ))
		item.color := Cint( GetObjProperty( item , "EnchantColor" ) );
	endif

	//See if it's a gm item
	var gmname := GetObjProperty( item , "IsGMItem" );
	if ( gmname )
		SetName( item , gmname );
		SetObjProperty(item , "IDed" , 1 );
		return;
	endif
	
	//See if the item have a special hitscript and apply the name
	var hitscript := GetObjProperty( item , "HitscriptNumber" );
	if ( hitscript )
		RenameByHitscript( item , hitscript , cursed );
	endif


	//See if the item have a special onhitscript and apply the name
	var onhit := GetObjProperty( item , "OnHitscriptNumber" );
	if ( onhit )
		RenameByOnHitscript( item , onhit , cursed );
	endif


	//See if the item have a dmg mod and apply the name
	var dmgmod := item.dmg_mod;
	if ( dmgmod )
		RenameByMod( item , "dmg" , dmgmod , cursed );
	endif


	//See if the item have a armor mod and apply the name
	var armod := item.ar_mod;
	if ( armod )
		RenameByMod( item , "ar" , armod , cursed );
	endif
	
	
	//See if the item got an armor bonus and apply the name	 
	var arbonus := GetObjProperty( item , "ArBonus" );
	if ( arbonus )
		RenameByMod( item , "ArBonus" , arbonus * 5 , cursed );
	endif
	
	
	//See if the item have immunities and apply the name	 
	foreach prot in immunities
		if ( GetObjProperty( item , prot ) )
			RenameByImmunity( item , prot , GetObjProperty( item , prot ) , cursed );
		endif
	endforeach
	
	//Look for the regenerations mods
	foreach mod in regenerations
		if ( GetObjProperty( item , mod ) )
			// 2026-09-26: regen tiers are 200..1200 (hundredths/min), so tier = value/200 (was /100 on a
			// 100..600 scale). Clamped to 1..6 because modenchantdesc.cfg only has Name1-6/CName1-6.
			var regentier := Cint(GetObjProperty( item , mod )/200);
			if( regentier < 1 )
				regentier := 1;
			elseif( regentier > 6 )
				regentier := 6;
			endif
			RenameByImmunity( item , mod , regentier , cursed );
		endif
	endforeach
	
	//See if the item have a poison protection
	if ( GetObjProperty( item , "PoisonImmunity" ) )
		RenameByProt( item , "PoisonImmunity" , cursed );
	endif


	//See if the item have a magic protection
	if ( GetObjProperty( item , "MagicImmunity" ) )
		RenameByProt( item , "MagicImmunity" , cursed );
	endif
	
	
	//See if the item have a reflection enchantment
	if ( GetObjProperty( item , "SpellReflect" ) )
		RenameByProt( item , "SpellReflect" , cursed );
	endif
	
	
	//See if the item have a hp mod and apply the name
	var hpmod := item.maxhp_mod;
	if ( hpmod )
		RenameByMod( item , "maxhp" , hpmod / 2 , cursed );
	endif


	//See if the item have a stat mod and apply the name
	if ( GetObjProperty( item , "str" ) )
		RenameByStatMod( item , "str" , Cint(GetObjProperty( item , "str" )) , cursed );
	elseif ( GetObjProperty( item , "int" ) )
		RenameByStatMod( item , "int" , Cint(GetObjProperty( item , "int" )) , cursed );
	elseif ( GetObjProperty( item , "dex" ) )
		RenameByStatMod( item , "dex" , Cint(GetObjProperty( item , "dex" )) , cursed );
	endif


	//See if the item have a skill mod and apply the name
	var skillid := GetObjProperty( item , "skilladv" );
	if ( skillid or skillid == 0 )
		RenameBySkill( item , skillid , cursed );
	endif
	
	//Swift/Mystical/Stygian is a signature tier color, but every RenameBy* call above
	//(hitscript/onhitscript/dmg/ar/ArBonus/immunity/regen/stat/skill) can silently
	//overwrite item.color via its own Color/CColor field if that mod happens to define
	//one - so a Swift/Mystical/Stygian item that also picks up e.g. a slayer type loses
	//its tier color to the slayer's color. Reapply EnchantColor here, after everything
	//else, so the tier color always wins. StaticColor below is a deliberate GM/admin
	//lock and still takes priority over this.
	var enchanted_tier := GetObjProperty( item , "Enchanted" );
	if( enchanted_tier == "Swift" or enchanted_tier == "Mystical" or enchanted_tier == "Stygian" )
		var tier_color := Cint( GetObjProperty( item , "EnchantColor" ) );
		if( tier_color )
			item.color := tier_color;
		endif
	endif

	var static_color := Cint( GetObjProperty( item , "StaticColor" ) );
	if( static_color )
		item.color := static_color;
	endif

endfunction


function RenameByHitscript( item , hitscript , cursed := 0 )

	var itemcfg	:= ReadConfigFile( ":combat:hitscriptdesc" );
	var elem	:= FindConfigElem( itemcfg , hitscript );
	var key	:= "Name";
	item.hitscript	:= Cstr( elem.Hitscript );
	SetAdjective( item , elem , key , cursed );

endfunction


function RenameByOnHitscript( item , onhit , cursed := 0 )

	var itemcfg := ReadConfigFile( ":combat:onhitscriptdesc" );
	var elem := FindConfigElem( itemcfg , onhit );
	var key := "Name";
	SetAdjective( item , elem , key , cursed );

endfunction


function RenameByMod( item , stat , modam , cursed := 0 )

	var itemcfg := ReadConfigFile( ":combat:modenchantdesc" );
	var elem := FindConfigElem( itemcfg , stat );
	modam := modam / 5;
	var key := "Name" + modam;
	SetAdjective( item , elem , key , cursed );

endfunction


function RenameByStatMod( item , stat , modam , cursed := 0 )

	var itemcfg := ReadConfigFile( ":combat:modenchantdesc" );
	var elem := FindConfigElem( itemcfg , stat );
	modam := modam / 2;
	var key := "Name" + modam;
	SetAdjective( item , elem , key , cursed );

endfunction


function RenamebySkill( item , id := 0 , cursed := 0)

	var itemcfg := ReadConfigFile( ":combat:modenchantdesc" );
	var elem := FindConfigElem( itemcfg , id );

	var amount := Cint(GetObjProperty( item , "skilladvamount" ));
	if (GetObjProperty( item , "WeapAdv" ))
		amount := Cint( amount / 5 );
	endif

	var divider := Cint( GetObjProperty( item , "SpecMult" ) );
	if( divider )
		amount := Cint( amount / divider );
	endif

	// 2026-12-24: a shield's bonus is 2, 5, 7, 10, 12 or 15 (starteqp.inc ShieldApplyArSkillMod): names 1 to 6
	if( GetObjProperty( item , "ShieldAdv" ) )
		amount := CInt( ( amount * 2 + 1 ) / 5 );
	endif

	if(amount == 10)
		SetObjProperty(item, "isLegendary", 1);
	endif

	var key := "Name" + amount;
	SetAdjective( item , elem , key , cursed );

endfunction


function RenameByImmunity( item , id , power , cursed := 0 )

	var cfg := ReadConfigFile( ":combat:modenchantdesc" );
	var elem := FindConfigElem( cfg , id );
	
	var key;
	
	if (id == "FireProtection" || id == "WaterProtection" || id == "EarthProtection" || id == "AirProtection" || id == "NecroProtection" || id == "HolyProtection")
		var name := SplitWords(item.desc);
		if (power == 95)
			key := "Name" + 6;
		elseif(power == 85)
			key := "Name" + 5;
		elseif(power == 75)
			key := "Name" + 4;
		elseif(power == 65)
			key := "Name" + 3;
		else
			key := "Name" + power/25;
		endif
	else
		key := "Name" + power;
	endif
	
	SetAdjective( item , elem , key , cursed );

endfunction


function RenameByProt( item , id , cursed )

	var cfg := ReadConfigFile( ":combat:modenchantdesc" );
	var elem := FindConfigElem( cfg , id );
	var key := "Name";
	SetAdjective( item , elem , key , cursed );

endfunction


function RevealCurse( item )

	SetNameByEnchant( item , 1 );
	OpposeEffect( item );
	SetObjProperty( item , "Cursed" , 2 );

endfunction


function BanishCurse( item )

	var curselevel := GetObjProperty( item , "Cursed" );
	if( !curselevel )
		if( GetObjProperty( item , "UnIDedMagicalItem" ) )
			SetNameByEnchant( item );
		endif

	elseif( curselevel == 1 )
		EraseObjProperty( item , "Cursed" );
	
	else
		OpposeEffect( item );
		if (!GetObjProperty( item , "UnIDedMagicalItem" ))
			var conf := ReadConfigFile(":*:itemdesc");
			var newname := conf[item.objtype].Desc;
			SetName( item , newname );
		endif
		SetNameByEnchant( item );
		EraseObjProperty( item , "Cursed" );
		EraseObjProperty( item , "StayEquipped" );
		SetObjProperty( item , "WasCursed" , 1 );
	endif

endfunction


function OpposeEffect( item )

	if ( item.maxhp_mod )
		item.maxhp_mod := 0 - item.maxhp_mod;
		if( item.hp > item.maxhp )
			item.hp := item.maxhp;
		endif
	endif

	if ( GetObjProperty( item , "skilladv" ) || GetObjProperty( item , "skilladv" ) == 0 )
		var amount := Cint(GetObjProperty( item , "skilladvamount" ));
		SetObjProperty( item , "skilladvamount" , 0 - amount );
	endif

	if ( GetObjProperty( item , "str" ) )
		SetObjProperty( item , "str" , 0 - Cint(GetObjProperty (item , "str")) );
	endif

	if ( GetObjProperty( item , "int" ) )
		SetObjProperty( item , "int" , 0 - Cint(GetObjProperty (item , "int")) );
	endif

	if ( GetObjProperty( item , "dex" ) )
		SetObjProperty( item , "dex" , 0 - Cint(GetObjProperty (item , "dex")) );
	endif

	if ( item.dmg_mod )
		item.dmg_mod := 0 - item.dmg_mod;
	endif

	if ( item.ar_mod )
		item.ar_mod := 0 - item.ar_mod;
	endif
	
	if ( GetObjProperty( item , "ArBonus" ) )
		SetObjProperty( item , "ArBonus" , 0 - Cint(GetObjProperty( item , "ArBonus" )) );
	endif
	
	foreach prot in immunities
		if ( GetObjProperty( item , prot ) )
			SetObjProperty( item , prot , 0 - Cint( GetObjProperty( item , prot )) );
		endif
	endforeach
	
	foreach regen in regenerations
		if ( GetObjProperty( item , regen ) )
			SetObjProperty( item , regen , 0 - Cint( GetObjProperty( item , regen )) );
		endif
	endforeach


endfunction


function SetAdjective( item , elem , basekey , cursed := 0 )

	var colorkey := "Color";
	if ( cursed == 1 )
		basekey := "C" + basekey;
		colorkey := "C" + colorkey;
	endif

	var place := GetConfigInt( elem , "Place" );
	var adjective := GetConfigString( elem , basekey );
	if(item)
		if(adjective)
			if(item.desc)
				if (place == 1)
					SetName( item , adjective + " " + item.desc );
				else
					SetName( item , item.desc + " " + adjective );
				endif
			else
				if (place == 1)
					SetName( item , adjective + " " + item.name );
				else
					SetName( item , item.name + " " + adjective );
				endif
			endif
		endif

		var color := Cint( GetConfigString( elem , colorkey ) );
		if( color )
			item.color := color;
		endif
	endif

endfunction