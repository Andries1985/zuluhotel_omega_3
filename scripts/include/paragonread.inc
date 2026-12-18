// paragonread.inc -- the small readers of the Paragon system (2026-12-11).
//
// A paragon NPC carries CProp "Paragon": a struct written once by MakeParagon
// (pkg/systems/paragon/include/paragon.inc) from config/paragon.cfg. Its corpse keeps the CProp.
// The combat, loot, karma and AI code only ever read that struct through the functions here, so
// none of them needs the paragon package or its config. No "#": the CProp must survive a restart.
//
//   layer     1 Copper, 2 Silver, 3 Gold          tag       "Copper" / "Silver" / "Gold"
//   dmg       weapon damage multiplier            spelldmg  spell damage multiplier
//   kf        karma and fame multiplier           basehp    max HP before the paragon bonus
//   chance    added to MagicItemChance            bump      % of magic items one tier higher
//   bumpmax   tier from which nothing bumps       coins     coin stack multiplier
//   casts     added to num_casts                  songs     added to num_songs
//   aggro     tiles added to the notice range     poison    poison levels added
//   hue       the layer's colour                  rank      "regular", "lesser", "boss" or "super"
//   dmgtotal  the layer's total damage number      hpmult    max HP now / basehp
//   chestx    chest item rolls per tier            chesthue  the chest's colour
//   announce  1 = spawn hint and world message     npcname   its name with the tag
//   ready     1 once the layer is fully applied

use uo;

const PARAGON_CPROP := "Paragon";

// The paragon record of a live NPC or of its corpse, or 0.
function ParagonInfo( pr_obj )

	if( !pr_obj )
		return 0;
	endif
	var pr_info := GetObjProperty( pr_obj, PARAGON_CPROP );
	if( TypeOf( pr_info ) != "Struct" )
		return 0;
	endif
	return pr_info;

endfunction

// 1 Copper, 2 Silver, 3 Gold; 0 = not a paragon.
function ParagonLayer( pr_obj )

	var pr_info := ParagonInfo( pr_obj );
	if( !pr_info )
		return 0;
	endif
	return CInt( pr_info.layer );

endfunction

// pr_kind: "melee", "ranged" or "spell". 1.0 for anything that is not a paragon.
function ParagonDamageMultiplier( pr_who, pr_kind )

	var pr_info := ParagonInfo( pr_who );
	if( !pr_info )
		return 1.0;
	endif
	var pr_mult;
	if( pr_kind == "spell" )
		pr_mult := CDbl( pr_info.spelldmg );
	else
		pr_mult := CDbl( pr_info.dmg );
	endif
	if( pr_mult <= 0.0 )
		return 1.0;
	endif
	return pr_mult;

endfunction

function ParagonKarmaFameMultiplier( pr_obj )

	var pr_info := ParagonInfo( pr_obj );
	if( !pr_info )
		return 1.0;
	endif
	var pr_mult := CDbl( pr_info.kf );
	if( pr_mult <= 0.0 )
		return 1.0;
	endif
	return pr_mult;

endfunction

// A paragon never flees: its flee point is 0% of its hit points. 2026-12-17: nor does a boss of any rank, and anybody else flees once
// (CProp "#HasFled", set by flee() in fight.inc / chaosfight.inc).
function ParagonFleePoint( pr_npc, pr_flee_point )

	if( ParagonInfo( pr_npc ) )
		return 0;
	endif
	if( GetObjProperty( pr_npc, "#HasFled" ) )
		return 0;
	endif
	if( GetObjProperty( pr_npc, "LesserBoss" ) or GetObjProperty( pr_npc, "Boss" ) or GetObjProperty( pr_npc, "SuperBoss" ) or GetObjProperty( pr_npc, "Champion" ) )
		return 0;
	endif
	return pr_flee_point;

endfunction

// More casts a fight, but only where the template caps them (no cap = unlimited already).
function ParagonCasts( pr_npc, pr_num_casts )

	if( CInt( pr_num_casts ) <= 0 )
		return pr_num_casts;
	endif
	var pr_info := ParagonInfo( pr_npc );
	if( !pr_info )
		return pr_num_casts;
	endif
	return CInt( pr_num_casts ) + CInt( pr_info.casts );

endfunction

function ParagonSongs( pr_npc, pr_num_songs )

	if( CInt( pr_num_songs ) <= 0 )
		return pr_num_songs;
	endif
	var pr_info := ParagonInfo( pr_npc );
	if( !pr_info )
		return pr_num_songs;
	endif
	return CInt( pr_num_songs ) + CInt( pr_info.songs );

endfunction

// The range an AI notices players at (its HALT_THRESHOLD), wider for a paragon.
function ParagonAggroRange( pr_npc, pr_range )

	var pr_info := ParagonInfo( pr_npc );
	if( !pr_info )
		return pr_range;
	endif
	return CInt( pr_range ) + CInt( pr_info.aggro );

endfunction

// Poison levels a paragon adds to any poison it applies. 0 for anything else.
function ParagonPoisonBonus( pr_mob )

	var pr_info := ParagonInfo( pr_mob );
	if( !pr_info )
		return 0;
	endif
	return CInt( pr_info.poison );

endfunction

// Fire breath is sized by the breather's current HP (firecombatevent.inc). A paragon breathes as its
// normal self would at the same share of health; ParagonDamageTotal then puts the layer's number on it.
function ParagonBreathHp( pr_npc, pr_hp )

	var pr_info := ParagonInfo( pr_npc );
	if( !pr_info )
		return pr_hp;
	endif
	var pr_hpmult := CDbl( pr_info.hpmult );
	if( pr_hpmult <= 0.0 )
		return pr_hp;
	endif
	return CInt( CDbl( pr_hp ) / pr_hpmult );

endfunction

// The layer's total damage number (1.15 / 1.3 / 1.5), for attacks no stat or skill feeds. 1.0 for anything else.
function ParagonDamageTotal( pr_who )

	var pr_info := ParagonInfo( pr_who );
	if( !pr_info )
		return 1.0;
	endif
	var pr_total := CDbl( pr_info.dmgtotal );
	if( pr_total <= 0.0 )
		return 1.0;
	endif
	return pr_total;

endfunction

// The poison AIs size their poison by max HP; a paragon uses the HP it had before its bonus,
// so the HP multiplier does not also push its poison to the cap.
function ParagonPoisonHp( pr_npc, pr_maxhp )

	var pr_info := ParagonInfo( pr_npc );
	if( !pr_info )
		return pr_maxhp;
	endif
	if( CInt( pr_info.basehp ) > 0 )
		return CInt( pr_info.basehp );
	endif
	return pr_maxhp;

endfunction
