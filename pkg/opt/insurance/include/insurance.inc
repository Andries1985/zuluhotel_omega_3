// insurance.inc -- 2026-12-27: item insurance. A piece is insured when its serial is on the character's list (INS_list)
// AND the piece carries that character's serial (INS_owner). One without the other does nothing.
use uo;
use os;
use basic;
use cfgfile;

const INS_PROP_OWNER   := "INS_owner";		// on the item
const INS_PROP_LIST    := "INS_list";		// on the character: serials of the insured pieces
const INS_GLOBAL_ON    := "INS_switch";		// set by .insurance, wins over the settings file
const INS_WEARABLE     := 0x00400000;		// tiledata flag (tiles.cfg UoFlags)

function INS_Number( ins_name, ins_default )

	var ins_elem := FindConfigElem( ReadConfigFile( ":insurance:settings" ), "General" );
	if( !ins_elem )
		return ins_default;
	endif
	var ins_value := GetConfigInt( ins_elem, ins_name );
	if( ins_value == error )
		return ins_default;
	endif
	return CInt( ins_value );

endfunction

function INS_IsOn()

	var ins_switch := GetGlobalProperty( INS_GLOBAL_ON );
	if( ins_switch != error )
		return CInt( ins_switch );
	endif
	return INS_Number( "Enabled", 0 );

endfunction

function INS_List( who )

	var ins_serials := GetObjProperty( who, INS_PROP_LIST );
	if( TypeOf( ins_serials ) != "Array" )
		return array{};
	endif
	return ins_serials;

endfunction

function INS_SaveList( who, ins_serials )

	if( ins_serials.size() )
		SetObjProperty( who, INS_PROP_LIST, ins_serials );
	else
		EraseObjProperty( who, INS_PROP_LIST );
	endif

endfunction

function INS_IsMine( who, ins_item )

	if( !ins_item )
		return 0;
	endif
	return CInt( GetObjProperty( ins_item, INS_PROP_OWNER ) ) == who.serial;

endfunction

// "" when the piece may be insured, else the reason to tell the player.
function INS_WhyNot( ins_item )

	if( !ins_item )
		return "That is not an item.";
	endif
	if( !ins_item.isa( POLCLASS_ITEM ) )
		return "That is not an item.";
	endif
	if( ins_item.isa( POLCLASS_CONTAINER ) or ins_item.isa( POLCLASS_SPELLBOOK ) )
		return "Containers and books can't be insured.";
	endif
	var ins_tile := FindConfigElem( ReadConfigFile( "::tiles" ), CInt( ins_item.graphic ) );
	var ins_flags := 0;
	if( ins_tile )
		ins_flags := CInt( GetConfigInt( ins_tile, "UoFlags" ) );
	endif
	var ins_layer := CInt( ins_item.tile_layer );
	if( !( ins_flags & INS_WEARABLE ) or ins_layer < 1 or ins_layer > 24 )
		return "Only things you wear or hold can be insured.";
	endif
	if( ins_layer == 11 or ins_layer == 15 or ins_layer == 16 or ins_layer == 21 )
		return "Only things you wear or hold can be insured.";
	endif
	if( ins_item.stackable or ins_item.amount > 1 )
		return "Stacked things can't be insured.";
	endif
	if( !ins_item.movable or !ins_item.saveonexit )
		return "That can't be insured.";
	endif
	if( ins_item.newbie or ins_item.insured )
		return "That stays with you already.";
	endif
	if( GetObjProperty( ins_item, "UnIDedMagicalItem" ) )
		return "Identify it first.";
	endif
	if( GetObjProperty( ins_item, "Cursed" ) or GetObjProperty( ins_item, "StayEquipped" ) )
		return "Cursed things can't be insured.";
	endif
	if( GetObjProperty( ins_item, "QuestId" ) or GetObjProperty( ins_item, "QuestOwner" ) or GetObjProperty( ins_item, "bmItem" ) )
		return "Quest and event things can't be insured.";
	endif
	var ins_elem := FindConfigElem( ReadConfigFile( ":insurance:settings" ), "General" );
	if( ins_elem )
		var ins_never := GetConfigIntArray( ins_elem, "NoInsure" );
		foreach ins_type in ins_never
			if( CInt( ins_type ) == ins_item.objtype )
				return "That can't be insured.";
			endif
		endforeach
	endif
	return "";

endfunction

// One bonus as a small number of points, whatever scale it is written in.
function INS_Points( ins_value, ins_step )

	var ins_worth := CInt( ins_value );
	if( ins_worth < 0 )
		return 0;
	endif
	if( !ins_worth )
		return 0;
	endif
	ins_worth := CInt( ins_worth / ins_step );
	if( ins_worth < 1 )
		ins_worth := 1;
	endif
	return ins_worth;

endfunction

// How much magic the piece has. A plain piece scores 0.
function INS_Score( ins_item )

	var ins_total := 0;
	ins_total := ins_total + INS_Points( ins_item.dmg_mod, 5 );
	ins_total := ins_total + INS_Points( ins_item.ar_mod, 5 );
	ins_total := ins_total + INS_Points( ins_item.maxhp_mod, 10 );
	ins_total := ins_total + INS_Points( GetObjProperty( ins_item, "ArBonus" ), 1 );
	ins_total := ins_total + INS_Points( GetObjProperty( ins_item, "str" ), 2 );
	ins_total := ins_total + INS_Points( GetObjProperty( ins_item, "int" ), 2 );
	ins_total := ins_total + INS_Points( GetObjProperty( ins_item, "dex" ), 2 );
	var ins_skill := CInt( GetObjProperty( ins_item, "skilladvamount" ) );
	if( GetObjProperty( ins_item, "WeapAdv" ) )
		ins_total := ins_total + INS_Points( ins_skill, 5 );
	else
		ins_total := ins_total + INS_Points( ins_skill, 2 );
	endif

	// element wards run to 100, the other wards are small levels
	var ins_wards := { "AirProtection", "EarthProtection", "FireProtection", "WaterProtection", "HolyProtection", "NecroProtection", "PhysicalProtection", "HealingIncrease", "FreeAction", "Permmr", "PermMagicImmunity", "PermPoisonImmunity" };
	foreach ins_ward in ins_wards
		var ins_power := CInt( GetObjProperty( ins_item, ins_ward ) );
		if( ins_power > 12 )
			ins_total := ins_total + INS_Points( ins_power, 25 );
		else
			ins_total := ins_total + INS_Points( ins_power, 1 );
		endif
	endforeach

	var ins_regens := { "HpRegen", "ManaRegen", "StamRegen" };
	foreach ins_regen in ins_regens
		ins_total := ins_total + INS_Points( GetObjProperty( ins_item, ins_regen ), 200 );
	endforeach

	var ins_flags := { "PoisonImmunity", "MagicImmunity", "SpellReflect", "HitscriptNumber", "OnHitscriptNumber" };
	foreach ins_flag in ins_flags
		if( GetObjProperty( ins_item, ins_flag ) )
			ins_total := ins_total + 4;
		endif
	endforeach

	return ins_total;

endfunction

// Gold per death for this piece.
function INS_Price( ins_item )

	var ins_cost := INS_Number( "MinCost", 200 ) + INS_Score( ins_item ) * INS_Number( "PerPoint", 100 );
	var ins_most := INS_Number( "MaxCost", 2000 );
	if( ins_cost > ins_most )
		ins_cost := ins_most;
	endif
	return ins_cost;

endfunction
