use uo;
use os;
use util;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg

function imanundead(npctemplate)

	var undead := NpcDescElem( npctemplate ).undead;
	if (!undead) return 0; else return undead; endif

endfunction

function HasNoCorpse(npctemplate)

	if (NpcDescElem( npctemplate ).nocorpse) return 1; else return 0; endif

endfunction

// 2026-09-30: IsHostile() and IsGood() removed -- nothing ever called them, and the "hostile"
// template field they read was dropped from npcdesc.cfg in the reformat. Target choice lives in
// the combat/fight includes.

// 2026-12-06: optional npcdesc key AngerSound = the NPC's cry when it starts a fight, played from
// Fight() in combat/fight.inc and combat/chaosfight.inc. At most once every 10 s, so re-engaging
// mid-fight doesn't spam it. Templates without the key stay silent.
function PlayAngerSound( who )

	if( CInt( GetObjProperty( who, "#AngerSoundAt" ) ) > ReadGameClock() )
		return 0;
	endif

	var anger_elem := NpcDescElem( who.npctemplate );
	if( !anger_elem )
		return 0;
	endif

	var anger_snd := CInt( GetConfigInt( anger_elem, "AngerSound" ) );
	if( !anger_snd )
		return 0;
	endif

	SetObjProperty( who, "#AngerSoundAt", ReadGameClock() + 10 );
	PlaySoundEffect( who, anger_snd );
	return 1;

endfunction
