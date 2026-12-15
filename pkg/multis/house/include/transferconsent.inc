// transferconsent.inc -- the new owner of a house has to agree (2026-12-15). Handing one over used to go through at once, so
// anybody could fill another player's house limit with houses they did not want.
// Used by the classic sign (multiSign/use.src) and the custom sign (customhousing include/house.inc). A house deed in a trade
// needs no question: the new owner uses it themselves.

use uo;
use os;

include ":mdgumps:yesNo";

const TRANSFER_ANSWER_SECONDS := 60;

// 1 when the player said yes. The caller checks owner, limit and guild house again afterwards: a minute may have passed.
function NewOwnerAccepts( oldowner, newowner, sign )

	if( newowner.isA( POLCLASS_NPC ) )
		return 0;
	endif
	var tc_owner := CInt( GetObjProperty( sign, "ownerserial" ) );
	SendSysMessage( oldowner, "Waiting for " + newowner.name + " to accept the house...", color := 88 );
	var tc_yes := YesNo( newowner, oldowner.name + " wants to give you the house at " + sign.x + ", " + sign.y + ". It counts for your house limit. Do you accept it?", delay := TRANSFER_ANSWER_SECONDS );
	if( !tc_yes )
		SendSysMessage( oldowner, newowner.name + " did not accept the house.", color := 33 );
		return 0;
	endif
	if( CInt( GetObjProperty( sign, "ownerserial" ) ) != tc_owner )
		SendSysMessage( oldowner, "That house has a new owner already.", color := 33 );
		SendSysMessage( newowner, "That house has a new owner already.", color := 33 );
		return 0;
	endif
	return 1;

endfunction
