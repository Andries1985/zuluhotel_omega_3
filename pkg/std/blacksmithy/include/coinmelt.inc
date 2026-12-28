// coinmelt.inc
//
// 2026-12-22: melting coins into ingots. Used by the tongs (meltdown.src) and by double-clicking coins
// (blacksmithy.src), so both give the same.

use uo;
use os;

include "include/client";
include "include/objtype";
include "include/itemutil";

const SOUND_EFFECT_BELLOWS 	:= 0x2c;
const SOUND_EFFECT_BUBBLE 	:= 0x22;

// How many coins of each type melt down into a single ingot.
// 2026-12-22: silver was 1000 and copper 2000; coins are 10 to 1 now, an ingot costs the same value.
// Gold was 500 with the tongs and 100 with a double click
const GOLD_COIN_TO_INGOT_RATIO		:= 100;
const SILVER_COIN_TO_INGOT_RATIO	:= 100;
const COPPER_COIN_TO_INGOT_RATIO	:= 20;

function GetCoinIngotType( what )
	case( what.objtype )
		UOBJ_GOLD_COIN:		return UOBJ_GOLD_INGOT;
		UOBJ_SILVER_COIN:	return UOBJ_SILVER_INGOT;
		UOBJ_COPPER_COIN:	return UOBJ_COIN_COPPER_INGOT;
		default:		return 0;
	endcase
endfunction

function GetCoinRatio( what )
	case( what.objtype )
		UOBJ_GOLD_COIN:		return GOLD_COIN_TO_INGOT_RATIO;
		UOBJ_SILVER_COIN:	return SILVER_COIN_TO_INGOT_RATIO;
		UOBJ_COPPER_COIN:	return COPPER_COIN_TO_INGOT_RATIO;
		default:		return 0;
	endcase
endfunction

function IsCoin( what )
	return (GetCoinIngotType(what) != 0);
endfunction

function MeltCoinsToIngot( character, coinstack )

	var ingottype := GetCoinIngotType( coinstack );
	var ratio := GetCoinRatio( coinstack );
	var ingots := CInt( coinstack.amount / ratio );

	if( ingots < 1 )
		SendSysmessage( character, "You need at least " + ratio + " coins to melt down an ingot." );
		return;
	endif

	PlaySoundEffect(character,SOUND_EFFECT_BELLOWS);
	Sleep (1);
	PlaySoundEffect(character,SOUND_EFFECT_BELLOWS);
	Sleep (1);
	PlaySoundEffect(character,SOUND_EFFECT_BUBBLE);

	var spent := ingots * ratio;
	// 2026-12-21 (review): checked again after the pause, and no ingots unless the coins were taken
	if( !IsInOwnPack( character, coinstack ) or coinstack.amount < spent )
		SendSysmessage( character, "Those coins have to be in your backpack." );
		return;
	endif
	if( !SubtractAmount( coinstack, spent ) )
		return;
	endif

	var item := CreateInPackOrAtFeet( character, ingottype, ingots );
	if( item )
		SendSysmessage( character, "You melt down " + spent + " coins into " + ingots + " ingots." );
	endif

endfunction
