// paragoncfg.inc -- readers for pkg/systems/paragon/config/paragon.cfg (2026-12-11).
// The config is read through ReadConfigFile each call (the engine caches it), so ".paragon reload"
// (UnloadConfigFile) is all it takes for edited numbers to reach the next paragon.

use uo;
use basic;
use cfgfile;

const PARAGON_CFG        := ":paragon:paragon";
const PARAGON_LAYER_MAX  := 3;
const PARAGON_GPROP_HOUR := "PHP";	// set while the Paragon Hour runs (pkg/opt/powerhour)
const PARAGON_PROP_KILLS := "ParagonKills";	// on the character: { copper, silver, gold } kills
const PARAGON_PROP_TITLE := "ParagonTitle";	// on the character: per layer, how many rungs of its title ladder were announced

function ParagonCfg()

	return ReadConfigFile( PARAGON_CFG );

endfunction

// "Settings General" / "Settings Ranks" element, or an error.
function ParagonSettings( pc_which := "General" )

	var pc_cfg := ParagonCfg();
	if( !pc_cfg )
		return pc_cfg;
	endif
	return FindConfigElem( pc_cfg, pc_which );

endfunction

// "Layer <n>" element, or an error. Layers are keyed by their number, the same as the Rewards
// blocks; the two kinds share the config's key space, so a Layer key is checked for its Name.
function ParagonLayerElem( pc_layer )

	pc_layer := CInt( pc_layer );
	if( pc_layer < 1 or pc_layer > PARAGON_LAYER_MAX )
		return error{ "errortext" := "No such paragon layer." };
	endif
	var pc_cfg := ParagonCfg();
	if( !pc_cfg )
		return pc_cfg;
	endif
	var pc_elem := FindConfigElem( pc_cfg, CStr( pc_layer ) );
	if( !pc_elem )
		return pc_elem;
	endif
	if( !GetConfigString( pc_elem, "Name" ) )
		return error{ "errortext" := "Layer " + pc_layer + " has no Name in paragon.cfg." };
	endif
	return pc_elem;

endfunction

// "Copper" / "Silver" / "Gold", or "" for anything else.
function ParagonLayerName( pc_layer )

	var pc_elem := ParagonLayerElem( pc_layer );
	if( !pc_elem )
		return "";
	endif
	return CStr( GetConfigString( pc_elem, "Name" ) );

endfunction

// 1 / 2 / 3 from "copper" / "silver" / "gold" (any case) or from "1" / "2" / "3"; 0 = no match.
function ParagonLayerFromText( pc_text )

	pc_text := Lower( CStr( pc_text ) );
	if( !pc_text )
		return 0;
	endif
	var pc_n;
	for( pc_n := 1; pc_n <= PARAGON_LAYER_MAX; pc_n := pc_n + 1 )
		if( pc_text == CStr( pc_n ) )
			return pc_n;
		endif
		var pc_name := Lower( ParagonLayerName( pc_n ) );
		if( pc_name and pc_text == pc_name )
			return pc_n;
		endif
	endfor
	return 0;

endfunction

// The kill titles of a layer: array of struct{ kills, title }, lowest kill count first. One
// "Slayer <kills> <title>" line per milestone in the Layer block of paragon.cfg (2026-12-11: four a layer);
// the order of the lines does not matter.
function ParagonSlayerLadder( pc_layer )

	var pc_ladder := array{};
	var pc_elem := ParagonLayerElem( pc_layer );
	if( !pc_elem )
		return pc_ladder;
	endif
	var pc_lines := GetConfigStringArray( pc_elem, "Slayer" );
	foreach pc_line in pc_lines
		var pc_words := SplitWords( pc_line );
		var pc_rung := struct{ kills := CInt( pc_words[1] ), title := "" };
		var pc_w;
		for( pc_w := 2; pc_w <= pc_words.size(); pc_w := pc_w + 1 )
			if( pc_rung.title != "" )
				pc_rung.title := pc_rung.title + " ";
			endif
			pc_rung.title := pc_rung.title + pc_words[pc_w];
		endfor
		if( pc_rung.kills > 0 and pc_rung.title != "" )
			// kept in kill order
			var pc_at := pc_ladder.size() + 1;
			while( pc_at > 1 )
				var pc_before := pc_ladder[pc_at - 1];
				if( pc_before.kills <= pc_rung.kills )
					break;
				endif
				pc_at := pc_at - 1;
			endwhile
			pc_ladder.insert( pc_at, pc_rung );
		endif
	endforeach
	return pc_ladder;

endfunction

// Every kill title a character has earned: for each layer (Copper first), each rung of its ladder that the
// layer's kill count has reached, lowest first. The Skill Title Master (scripts/ai/titlemaster1.src) lists
// them, so an earned title can be worn, taken off and put back at any time (2026-12-11).
function ParagonEarnedTitles( pc_who )

	var pc_titles := array{};
	var pc_kills := GetObjProperty( pc_who, PARAGON_PROP_KILLS );
	if( TypeOf( pc_kills ) != "Array" )
		return pc_titles;
	endif
	var pc_n;
	for( pc_n := 1; pc_n <= PARAGON_LAYER_MAX; pc_n := pc_n + 1 )
		var pc_have := CInt( pc_kills[pc_n] );
		var pc_ladder := ParagonSlayerLadder( pc_n );
		foreach pc_rung in pc_ladder
			if( pc_have >= pc_rung.kills )
				pc_titles.append( pc_rung.title );
			endif
		endforeach
	endfor
	return pc_titles;

endfunction

// A real-number setting with a fallback for a missing line.
function ParagonReal( pc_elem, pc_key, pc_default )

	var pc_raw := GetConfigString( pc_elem, pc_key );
	if( !pc_raw )
		return CDbl( pc_default );
	endif
	return CDbl( pc_raw );

endfunction
