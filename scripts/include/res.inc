use uo;
use os;
use basic;

include ":karmafame:karmafame";
include "include/attributes";
include ":attributes:regen";

const MAX_LOSS_PERCENT	:= 0.5;

function ResurrectMobile( who, by_who := 0 )
	by_who := by_who;

	SetObjProperty(who, "ResProtection", ReadGameClock()+5);

	Resurrect( who );
	FixColor( who );
	
	ClearAllVitalRegenRateMods(who, VITALID_LIFE);
	ClearAllVitalRegenRateMods(who, VITALID_MANA);
	ClearAllVitalRegenRateMods(who, VITALID_STAMINA);

	// Destroy a base colour non newbie robe in players pack after res
	var robe := GetEquipmentByLayer( who, 0x16 );
	if (robe && robe.color == 0 && !robe.newbie && robe.objtype == 0x1f03)
		DestroyItem(robe);
	endif

endfunction


// 2026-12-17: truecolor is the skin of every race (raceset.inc writes it). The list of colours that stood here had the
// wrong one for an Orc and never matched "Dark Elf" or a race with an age behind it ("Dwarf - 5th Age").
function FixColor( who )

   who.color := who.truecolor;

endfunction

