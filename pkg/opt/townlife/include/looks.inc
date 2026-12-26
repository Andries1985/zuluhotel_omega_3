// looks.inc -- who somebody is: race, body, name and clothes (2026-12-24), out of config/races.cfg and config/outfits.cfg.

use uo;
use os;
use basic;
use util;
use cfgfile;

const TLL_RACE_PROP := "TownLifeRace";
const TLL_OUTFIT_PROP := "TownLifeOutfit";

function TL_AnyOf( tll_list )

	if( TypeOf( tll_list ) != "Array" )
		return "";
	endif
	if( !tll_list.size() )
		return "";
	endif
	return tll_list[RandomInt( tll_list.size() ) + 1];

endfunction

function TL_RaceElem( tll_race )

	return FindConfigElem( ReadConfigFile( ":townlife:races" ), tll_race );

endfunction

// "Dwarven" for "Dwarf"
function TL_RaceWord( tll_race )

	return GetConfigString( TL_RaceElem( tll_race ), "Word" );

endfunction

// A race that is not tll_not.
function TL_OtherRace( tll_not )

	var tll_races := array{};
	var tll_ids := GetConfigStringKeys( ReadConfigFile( ":townlife:races" ) );
	foreach tll_id in tll_ids
		if( Lower( tll_id ) != Lower( tll_not ) )
			tll_races.append( tll_id );
		endif
	endforeach
	return TL_AnyOf( tll_races );

endfunction

// The Race of a town in towns.cfg: "Any" is a different one each time (2026-12-25).
function TL_TownRace( tll_race )

	if( Lower( tll_race ) == "any" )
		return TL_OtherRace( "" );
	endif
	return tll_race;

endfunction

// Gives race, gender, skin, body, name and title. tll_taken: first names that are in use.
function TL_Become( byref tll_who, tll_race, tll_gender, tll_title, tll_taken )

	var tll_elem := TL_RaceElem( tll_race );
	var tll_body := CInt( GetConfigInt( tll_elem, "Man" ) );
	var tll_list := "He";
	if( tll_gender )
		tll_body := CInt( GetConfigInt( tll_elem, "Woman" ) );
		tll_list := "She";
	endif
	SetObjProperty( tll_who, TLL_RACE_PROP, tll_race );
	tll_who.gender := tll_gender;
	tll_who.race := CInt( GetConfigInt( tll_elem, "BodyRace" ) );
	tll_who.trueobjtype := tll_body;
	tll_who.graphic := tll_body;
	tll_who.color := CInt( GetConfigInt( tll_elem, "Color" ) );
	tll_who.truecolor := CInt( GetConfigInt( tll_elem, "Color" ) );

	var tll_names := GetConfigStringArray( tll_elem, tll_list );
	var tll_name := TL_AnyOf( tll_names );
	var tll_try;
	for( tll_try := 1; tll_try <= 10; tll_try := tll_try + 1 )
		if( !( tll_name in tll_taken ) )
			break;
		endif
		tll_name := TL_AnyOf( tll_names );
	endfor
	tll_who.name := tll_name + " the " + TL_RaceWord( tll_race ) + " " + tll_title;

endfunction

// 2026-12-25: a block of outfits.cfg as this race wears it: <block>_<race> when there is one, else <block>.
function TL_LooksBlock( tll_block, tll_race )

	var tll_cfg := ReadConfigFile( ":townlife:outfits" );
	var tll_own := FindConfigElem( tll_cfg, tll_block + "_" + Lower( tll_race ) );
	if( tll_own )
		return tll_own;
	endif
	return FindConfigElem( tll_cfg, tll_block );

endfunction

// 2026-12-25: the item type of a Wear or Dye line. Two on a line: the second is the woman's.
function TL_Piece( tll_line, tll_gender )

	var tll_types := SplitWords( Trim( tll_line ) );
	if( tll_gender and tll_types.size() >= 2 )
		return CInt( tll_types[2] );
	endif
	return CInt( tll_types[1] );

endfunction

// Puts on one item. Nothing they wear can be looted.
function TL_Wear( byref tll_who, tll_type, tll_color := 0 )

	var tll_new := CreateItemAtLocation( tll_who.x, tll_who.y, tll_who.z, CInt( tll_type ), 1, tll_who.realm );
	if( !tll_new )
		return 0;
	endif
	SetObjProperty( tll_new, "noloot", 1 );
	if( tll_color )
		tll_new.color := tll_color;
	endif
	if( !EquipItem( tll_who, tll_new ) )
		SysLog( "townlife: " + tll_who.name + " can't wear " + Hex( tll_new.objtype ) );
		DestroyItem( tll_new );
		return 0;
	endif
	return 1;

endfunction

// An outfit that the fewest of the others wear; never one that starts with a z or belongs to one race only (<name>_<race>).
function TL_AnyOutfit( tll_others )

	var tll_worn := dictionary;
	foreach tll_mob in tll_others
		var tll_has := GetObjProperty( tll_mob, TLL_OUTFIT_PROP );
		if( tll_has )
			tll_worn[tll_has] := CInt( tll_worn[tll_has] ) + 1;
		endif
	endforeach

	var tll_names := array{};
	var tll_fewest := 9999;
	var tll_ids := GetConfigStringKeys( ReadConfigFile( ":townlife:outfits" ) );
	foreach tll_id in tll_ids
		if( Lower( tll_id[1, 1] ) != "z" and !Find( tll_id, "_", 1 ) )
			var tll_count := CInt( tll_worn[tll_id] );
			if( tll_count < tll_fewest )
				tll_fewest := tll_count;
				tll_names := array{};
			endif
			if( tll_count == tll_fewest )
				tll_names.append( tll_id );
			endif
		endif
	endforeach
	return TL_AnyOf( tll_names );

endfunction

function TL_Dress( byref tll_who, tll_outfit )

	SetObjProperty( tll_who, TLL_OUTFIT_PROP, tll_outfit );
	var tll_race := GetObjProperty( tll_who, TLL_RACE_PROP );
	var tll_elem := TL_LooksBlock( tll_outfit, tll_race );
	var tll_looks := TL_LooksBlock( "zcolors", tll_race );
	var tll_cloth := TL_AnyOf( GetConfigIntArray( tll_looks, "Cloth" ) );
	var tll_things := GetConfigStringArray( tll_elem, "Wear" );
	if( TypeOf( tll_things ) == "Array" )
		foreach tll_thing in tll_things
			TL_Wear( tll_who, TL_Piece( tll_thing, tll_who.gender ) );
		endforeach
	endif
	tll_things := GetConfigStringArray( tll_elem, "Dye" );
	if( TypeOf( tll_things ) == "Array" )
		foreach tll_thing in tll_things
			TL_Wear( tll_who, TL_Piece( tll_thing, tll_who.gender ), tll_cloth );
		endforeach
	endif

	var tll_hair := TL_AnyOf( GetConfigIntArray( tll_looks, "Hair" ) );
	if( tll_who.gender )
		TL_Wear( tll_who, TL_AnyOf( GetConfigIntArray( tll_looks, "She" ) ), tll_hair );
	else
		TL_Wear( tll_who, TL_AnyOf( GetConfigIntArray( tll_looks, "He" ) ), tll_hair );
		if( RandomInt( 100 ) < CInt( GetConfigInt( TL_RaceElem( tll_race ), "Beard" ) ) )
			TL_Wear( tll_who, TL_AnyOf( GetConfigIntArray( tll_looks, "Beard" ) ), tll_hair );
		endif
	endif

endfunction
