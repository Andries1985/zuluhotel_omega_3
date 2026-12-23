/*
        Donation box shared constants / helpers.
*/
use uo;
use os;

const DONATION_OBJTYPE      := 0xf703;
const DONATED_AT_PROP       := "donatedat";   // ReadGameClock() seconds when donated
const DONATED_BY_PROP       := "donatedby";   // donor serial (informational)
const DONATION_TTL_SECONDS  := 1209600;       // 14 days (2 weeks)
const DONATION_SWEEP_PERIOD := 3600;          // 1 hour
// 2026-12-21 (review): was "#DonationBoxes"; a # property is not saved, so after a restart the sweeper knew no boxes
const DONATION_REGISTRY     := "DonationBoxes";
const DONATION_SWEEP_DISABLED_PROP := "#DonationSweepDisabled";
// 2026-12-10: sweep paused for beta so donated items stay until launch (the # toggle above resets on reboot).
// SET TO 0 AT RELEASE - the first sweep after that deletes every item donated more than 14 days earlier.
const DONATION_SWEEP_BETA_PAUSE := 1;
//const DONATION_DEBUG        := 0;             // 1 = print debug to console, 0 = silent

// 2026-12-10: debug helper commented out with all its calls (no longer needed); uncomment the const, this function and the calls to trace again.
//function DonationDebug(msg)
	//if (DONATION_DEBUG)
		//Print("[donationbox] " + msg);
	//endif
	//return 1;
//endfunction

function DonationBoxList()
	var list := GetGlobalProperty(DONATION_REGISTRY);
	if (TypeOf(list) != "Array")
		list := array{};
	endif
	return list;
endfunction

function DonationBoxRegister(serial)
	var list := DonationBoxList();
	foreach existing in list
		if (existing == serial)
			return list;
		endif
	endforeach
	list.append(serial);
	SetGlobalProperty(DONATION_REGISTRY, list);
	return list;
endfunction

function DonationBoxUnregister(serial)
	var list := DonationBoxList();
	var kept := array{};
	foreach existing in list
		if (existing != serial)
			kept.append(existing);
		endif
	endforeach
	SetGlobalProperty(DONATION_REGISTRY, kept);
	return kept;
endfunction

function DonationSweepEnabled()
	if (DONATION_SWEEP_BETA_PAUSE) // 2026-12-10: the beta pause overrides the .donationboxesweep toggle
		return 0;
	endif
	return !GetGlobalProperty(DONATION_SWEEP_DISABLED_PROP);
endfunction

function SetDonationSweepEnabled(enabled)
	if (enabled)
		EraseGlobalProperty(DONATION_SWEEP_DISABLED_PROP);
	else
		SetGlobalProperty(DONATION_SWEEP_DISABLED_PROP, 1);
	endif
	return DonationSweepEnabled();
endfunction
