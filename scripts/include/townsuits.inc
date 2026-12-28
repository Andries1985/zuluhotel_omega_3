// townsuits.inc -- the job suits of the townsfolk, config/townsuits.cfg.
//
// 2026-12-25: a townsperson wears one suit of its job, picked at random when it is made. The job is the template
// name without the race word: humanmerchantbaker, elfmerchantbaker and gargoylemerchantbaker all look under
// merchantbaker. Only misc/dressme.src includes this file; the AIs start dressme.

use uo;
use os;
use cfgfile;
use basic;

include "include/randomhue";
include "include/client";

// puts a suit on; 0 when the config has none for this townsperson, and then nothing is touched
function TS_Wear( ts_who )

	var ts_fits := TS_Fitting( ts_who );
	if( !ts_fits.size() )
		return 0;
	endif

	// 2026-12-26: in one go, two dressings of the same new townsperson got in each other's way
	set_critical( 1 );
	foreach ts_worn in ListEquippedItems( ts_who )
		if( !( ts_worn.layer in { LAYER_HAIR, LAYER_BEARD } ) && ts_worn.objtype != 0x0E75 )
			DestroyItem( ts_worn );
		endif
	endforeach

	var ts_suit := ts_fits[Random( ts_fits.size() ) + 1];
	var ts_first := -1;
	var i;
	for( i := 2; i <= ts_suit.size(); i := i + 1 )
		var ts_parts := SplitWords( ts_suit[i], ":" );
		var ts_colour := 0;
		case( ts_parts[2] )
			"own":	ts_colour := 0;
			"same":	if( ts_first >= 0 ) ts_colour := ts_first; endif
			"roll":	ts_colour := RandomHue();
			default:	ts_colour := CInt( ts_parts[2] );
		endcase
		if( ts_first < 0 && ts_parts[2] != "own" )
			ts_first := ts_colour;
		endif
		TS_PutOn( ts_who, TS_Objtype( ts_who, ts_parts[1] ), ts_colour );
	endfor

	SetObjProperty( ts_who, "TownSuit", 1 );
	set_critical( 0 );
	return 1;

endfunction

// the suits of this townsperson's job that fit its body, each one as an array of words
function TS_Fitting( ts_who )

	var ts_fits := array{};
	var ts_found := TS_Lines( ts_who );
	if( !ts_found )
		return ts_fits;
	endif

	var ts_gargoyle := ( ts_who.graphic in { 0x029a, 0x029b } );
	var ts_sex := "man";
	if( ts_who.gender )
		ts_sex := "woman";
	endif

	foreach ts_line in ts_found
		var ts_words := SplitWords( ts_line );
		if( ts_gargoyle )
			if( ts_words[1] == "gargoyle" )
				ts_fits.append( ts_words );
			endif
		elseif( ts_words[1] in { "any", ts_sex } )
			ts_fits.append( ts_words );
		endif
	endforeach
	return ts_fits;

endfunction

function TS_Lines( ts_who )

	var ts_cfg := ReadConfigFile( "::townsuits" );
	if( !ts_cfg )
		return 0;
	endif

	var ts_name := Lower( CStr( ts_who.npctemplate ) );
	var ts_elem := FindConfigElem( ts_cfg, ts_name );
	if( !ts_elem )
		// the race word comes first, only the player vendors have it at the end
		var ts_races := array{ "human", "barbarian", "darkelf", "dwarf", "elf", "goblin", "orc", "gargoyle" };
		foreach ts_race in ts_races
			var ts_len := Len( ts_race );
			var ts_all := Len( ts_name );
			if( ts_all > ts_len )
				if( ts_name[1, ts_len] == ts_race )
					ts_elem := FindConfigElem( ts_cfg, ts_name[ts_len + 1, ts_all - ts_len] );
				elseif( ts_name[ts_all - ts_len + 1, ts_len] == ts_race )
					ts_elem := FindConfigElem( ts_cfg, ts_name[1, ts_all - ts_len] );
				endif
			endif
			if( ts_elem )
				break;
			endif
		endforeach
	endif
	if( !ts_elem )
		return 0;
	endif
	return GetConfigStringArray( ts_elem, "Suit" );

endfunction

// "0x302/0x301" is the man's and the woman's piece, "0x1517|0x1EFD" one of the two at random
function TS_Objtype( ts_who, ts_text )

	var ts_choice := SplitWords( ts_text, "|" );
	var ts_pair := SplitWords( ts_choice[Random( ts_choice.size() ) + 1], "/" );
	if( ts_who.gender && ts_pair.size() > 1 )
		return CInt( ts_pair[2] );
	endif
	return CInt( ts_pair[1] );

endfunction

function TS_PutOn( ts_who, ts_type, ts_colour )

	var ts_item := CreateItemAtLocation( ts_who.x, ts_who.y, ts_who.z, ts_type, 1, ts_who.realm );
	if( !ts_item )
		SysLog( "townsuits.cfg: cannot make " + Hex( ts_type ) + " for " + ts_who.npctemplate );
		return;
	endif
	SetObjProperty( ts_item, "noloot", 1 );
	ts_item.color := ts_colour;
	if( ts_type in { 0x0A0F, 0x0A12, 0x0A15 } )
		ts_item.facing := 1;	// lit candle, torch and lantern
	endif
	if( !EquipItem( ts_who, ts_item ) )
		SysLog( "townsuits.cfg: " + ts_who.npctemplate + " cannot wear " + Hex( ts_type ) );
		DestroyItem( ts_item );
	endif

endfunction
