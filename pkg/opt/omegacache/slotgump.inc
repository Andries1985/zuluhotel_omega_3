// slotgump.inc -- staff-only Omega Cache slot gump
//
// 2026-11-29: lets GM+ staff grant (or take back unused) Omega Cache slots on
// a house from its House Management gump, the way a house can be given extra
// teleporters. Called from pkg/multis/house/multiSign/use.src and
// pkg/multis/customhousing/sign.src. Slot math lives in
// include/omegacache_utils (AdjustOmegaCacheSlots).

use uo;
use os;

include "include/omegacache_utils";
include ":mdgumps:gumps";
include ":mdgumps:gumps_ex";

const OMEGACACHE_SLOT_STAFF_LEVEL := 3;
const BTN_CACHESLOT_GRANT := 1;
const BTN_CACHESLOT_REMOVE := 2;

function OpenOmegaCacheSlotGump(who, house, sign)
	if(who.cmdlevel < OMEGACACHE_SLOT_STAFF_LEVEL)
		return;
	endif
	if(!house)
		SendSysMessage(who, "Could not find the house for this sign.", color := 33);
		return;
	endif

	while(1)
		var state := GetOmegaCacheSlotState(house);
		var remaining := state[1];
		var max_slots := state[2];
		var placed := CountPlacedOmegaCaches(house);

		var gump := GFCreateGump(0, 0, 280, 210);
		GFDisposable(gump, 0);
		GFResizePic(gump, 0, 0, 40288, 280, 210);
		GFTextLine(gump, 55, 15, 20, "Omega Cache Slots (Staff)");
		GFTextLine(gump, 35, 45, 2302, "Caches placed: " + CStr(placed));
		GFTextLine(gump, 35, 65, 2302, "Slots used: " + CStr(max_slots - remaining) + " / " + CStr(max_slots));
		GFTextLine(gump, 35, 85, 2302, "Slots free: " + CStr(remaining));
		GFAddButton(gump, 35, 115, 2714, 2715, GF_CLOSE_BTN, BTN_CACHESLOT_GRANT);
		GFTextLine(gump, 70, 115, 2302, "Grant one cache slot");
		GFAddButton(gump, 35, 137, 2714, 2715, GF_CLOSE_BTN, BTN_CACHESLOT_REMOVE);
		GFTextLine(gump, 70, 137, 2302, "Remove one free slot");
		GFAddButton(gump, 105, 170, 243, 241, GF_CLOSE_BTN, 99);

		var result := GFSendGump(who, gump);
		case(result[0])
			BTN_CACHESLOT_GRANT:
				AdjustOmegaCacheSlots(house, sign, 1);
				SendSysMessage(who, "Granted one Omega Cache slot. This house now allows " + CStr(max_slots + 1) + ".", color := 66);
			BTN_CACHESLOT_REMOVE:
				if(AdjustOmegaCacheSlots(house, sign, -1) == 0)
					SendSysMessage(who, "No free slot to remove. Remove a placed cache first.", color := 33);
				else
					SendSysMessage(who, "Removed one Omega Cache slot. This house now allows " + CStr(max_slots - 1) + ".", color := 66);
				endif
			default:
				return;
		endcase
		SleepMs(150);
	endwhile
endfunction
