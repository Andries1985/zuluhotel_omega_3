// corpseraise.inc -- which NPCs and NPC corpses may never be raised or taken control of (2026-12-14).
//
// Used by every way a monster corpse turns back into an NPC: Veterinary resurrection
// (pkg/std/veterinary/vet.src), Animate Dead (pkg/opt/necro/animatedead.src) and the
// Alchemy Plus revive potion (pkg/opt/alchemyplus/newpotions.src). A corpse keeps its NPC's
// CProps, so the same flags the live creature had are read off the corpse. Control Undead and
// Spellbind (pkg/opt/necro) use it on the live creature.

include "include/paragonread";

// 1 when the creature or corpse must never be raised or bound: paragons (3.1.9: "a paragon cannot be tamed"),
// untamable creatures, bosses of every rank, champions, quest givers, summons, and creatures
// that rise or die by their own rules (rise, LootOnRisen, FinalDeath, SlainOnlyBy).
function CannotBeRaisedOrBound( cr_thing )

	if( ParagonInfo( cr_thing ) )
		return 1;
	endif

	var cr_props := array{ "untamable", "Boss", "SuperBoss", "LesserBoss", "Champion", "QuestGiverTag",
	                       "summoned", "rise", "LootOnRisen", "FinalDeath", "SlainOnlyBy" };
	foreach cr_prop in cr_props
		if( GetObjProperty( cr_thing, cr_prop ) )
			return 1;
		endif
	endforeach

	return 0;

endfunction
