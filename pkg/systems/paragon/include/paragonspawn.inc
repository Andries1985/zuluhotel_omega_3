// paragonspawn.inc -- the spawn roll of the Paragon system (2026-12-11).
//
// The spawnpoint and area spawner code call ParagonSpawnRoll( critter ) once the new NPC stands on its
// final tile. It decides whether this spawn is a paragon and of which layer, and hands the work to the
// :paragon:makeparagon script, which waits for the NPC's first AI setup (random name, spawn colour,
// equipped weapon) before it applies the layer. Nothing here changes the NPC itself, so a spawner only
// pays for a config lookup and one random number on the 95% of spawns that stay normal.
//
// Champion spawns never call this. Custom and quest spawnpoint NPCs are not passed in either.

use uo;
use os;
use util;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/paragonread";
include ":paragon:include/paragoncfg";

const PARAGON_MAKE_SCRIPT := ":paragon:makeparagon";

// Rolls for a freshly placed spawn. Returns the layer it will become (1-3) or 0.
function ParagonSpawnRoll( ps_npc )

	var ps_layer := ParagonRollLayer( ps_npc );
	if( !ps_layer )
		return 0;
	endif
	Start_Script( PARAGON_MAKE_SCRIPT, array{ ps_npc, ps_layer, "spawn" } );
	return ps_layer;

endfunction

// The roll itself: 0 = stays normal, else the layer. Changes nothing.
function ParagonRollLayer( ps_npc )

	var ps_set := ParagonSettings();
	if( !ps_set )
		return 0;
	endif
	if( !GetConfigInt( ps_set, "Enabled" ) )
		return 0;
	endif
	if( !ParagonEligible( ps_npc, ps_set ) )
		return 0;
	endif

	var ps_chance := ParagonReal( ps_set, "SpawnChance", 0.0 ) * ParagonRealmRate( ps_set, ps_npc.realm );
	if( GetGlobalProperty( PARAGON_GPROP_HOUR ) )
		ps_chance := ps_chance * ParagonReal( ps_set, "PowerHourRate", 1.0 );
	endif
	if( ps_chance <= 0.0 )
		return 0;
	endif
	if( RandomFloat( 100.0 ) >= ps_chance )
		return 0;
	endif

	return ParagonPickLayer();

endfunction

// A layer by its Weight line (50 / 30 / 20). 0 only when no layer has a weight.
function ParagonPickLayer()

	var ps_weights := array{};
	var ps_total := 0.0;
	var ps_n;
	for( ps_n := 1; ps_n <= PARAGON_LAYER_MAX; ps_n := ps_n + 1 )
		var ps_weight := 0.0;
		var ps_elem := ParagonLayerElem( ps_n );
		if( ps_elem )
			ps_weight := ParagonReal( ps_elem, "Weight", 0.0 );
		endif
		if( ps_weight < 0.0 )
			ps_weight := 0.0;
		endif
		ps_weights.append( ps_weight );
		ps_total := ps_total + ps_weight;
	endfor
	if( ps_total <= 0.0 )
		return 0;
	endif

	var ps_roll := RandomFloat( ps_total );
	for( ps_n := 1; ps_n <= PARAGON_LAYER_MAX; ps_n := ps_n + 1 )
		if( ps_roll < ps_weights[ps_n] )
			return ps_n;
		endif
		ps_roll := ps_roll - ps_weights[ps_n];
	endfor
	return PARAGON_LAYER_MAX;

endfunction

// SpawnChance multiplier of a facet ("RealmRate <realm> <multiplier>" lines); 1 when not listed.
function ParagonRealmRate( ps_set, ps_realm )

	var ps_lines := GetConfigStringArray( ps_set, "RealmRate" );
	foreach ps_line in ps_lines
		var ps_words := SplitWords( ps_line );
		if( Lower( CStr( ps_words[1] ) ) == Lower( CStr( ps_realm ) ) )
			return CDbl( ps_words[2] );
		endif
	endforeach
	return 1.0;

endfunction

// Can this NPC be a paragon at all? Used by the roll; the staff command skips it on purpose.
// 2026-12-12: MagicItemLevel takes the four forms RollLootNumber (include/starteqp) rolls: a number,
// a range "8-9", a list "8,9,9" or dice "1d2+7". Eligibility uses the highest tier the template can drop;
// a plain CInt() read only the leading number (dice gave its count, "0,1" gave 0).
function ParagonLootLevelMax( ps_value )

	if( !ps_value )
		return 0;
	endif
	if( TypeOf( ps_value ) == "Integer" or TypeOf( ps_value ) == "Double" )
		return CInt( ps_value );
	endif

	var ps_text := Lower( CStr( ps_value ) );
	if( ps_text[","] )
		var ps_best := 0;
		foreach ps_pick in SplitWords( ps_text, "," )
			if( CInt( ps_pick ) > ps_best )
				ps_best := CInt( ps_pick );
			endif
		endforeach
		return ps_best;
	elseif( ps_text["d"] )
		var ps_dpos := Find( ps_text, "d", 1 );
		var ps_count := 1;
		if( ps_dpos > 1 )
			ps_count := CInt( ps_text[1, ps_dpos - 1] );
		endif
		var ps_rest := ps_text[ps_dpos + 1, Len( ps_text )];
		var ps_sign := 1;
		var ps_opos := Find( ps_rest, "+", 1 );
		if( !ps_opos )
			ps_opos := Find( ps_rest, "-", 1 );
			ps_sign := -1;
		endif
		if( ps_opos )
			var ps_sides := CInt( ps_rest[1, ps_opos - 1] );
			var ps_bonus := CInt( ps_rest[ps_opos + 1, Len( ps_rest )] );
			return ps_count * ps_sides + ps_sign * ps_bonus;
		endif
		return ps_count * CInt( ps_rest );
	elseif( ps_text["-"] && ps_text[1] != "-" )
		var ps_bounds := SplitWords( ps_text, "-" );
		var ps_lo := CInt( ps_bounds[1] );
		var ps_hi := CInt( ps_bounds[2] );
		if( ps_lo > ps_hi )
			return ps_lo;
		endif
		return ps_hi;
	endif

	return CInt( ps_text );

endfunction

function ParagonEligible( ps_npc, ps_set := 0 )

	if( !ps_npc )
		return 0;
	endif
	if( !ps_npc.isA( POLCLASS_NPC ) )
		return 0;
	endif
	if( ParagonInfo( ps_npc ) )
		return 0;
	endif
	if( !ps_set )
		ps_set := ParagonSettings();
		if( !ps_set )
			return 0;
		endif
	endif

	// never: champions and their waves, anything owned, summoned or hand-built, and opt-outs
	var ps_blockers := array{ "Champion", "iChampSpawn", "NoParagon", "summoned", "master", "customnpc",
	                          "WarriorForHire", "OmegaMountOwner", "PeaceKeeper", "QuestId", "guardkill" };
	foreach ps_blocker in ps_blockers
		if( GetObjProperty( ps_npc, ps_blocker ) )
			return 0;
		endif
	endforeach
	if( ps_npc.master )
		return 0;
	endif

	var ps_elem := NpcDescElem( ps_npc.npctemplate );
	if( !ps_elem )
		return 0;
	endif
	if( Lower( CStr( GetConfigString( ps_elem, "Privs" ) ) ) == "invul" )
		return 0;
	endif
	if( Lower( CStr( GetConfigString( ps_elem, "alignment" ) ) ) == "good" )
		return 0;
	endif

	// only mobs that drop magic loot: a tier (MagicItemLevel) and a lootgroup
	var ps_minlevel := GetConfigInt( ps_set, "MinLootLevel" );
	if( ps_minlevel < 1 )
		ps_minlevel := 1;
	endif
	if( ParagonLootLevelMax( GetConfigString( ps_elem, "Magicitemlevel" ) ) < ps_minlevel )
		return 0;
	endif
	var ps_groups := GetConfigStringArray( ps_elem, "lootgroup" );
	if( !ps_groups.size() )
		return 0;
	endif

	var ps_script := Lower( CStr( ps_npc.script ) );
	var ps_scripts := GetConfigStringArray( ps_set, "ExcludeScript" );
	foreach ps_excluded in ps_scripts
		if( ps_script == Lower( CStr( ps_excluded ) ) )
			return 0;
		endif
	endforeach
	if( ps_script == "tamed" )
		return 0;
	endif

	var ps_template := Lower( CStr( ps_npc.npctemplate ) );
	var ps_templates := GetConfigStringArray( ps_set, "ExcludeTemplate" );
	foreach ps_excluded_tpl in ps_templates
		if( ps_template == Lower( CStr( ps_excluded_tpl ) ) )
			return 0;
		endif
	endforeach

	return 1;

endfunction
