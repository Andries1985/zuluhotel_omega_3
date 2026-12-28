// housecurve.inc -- 2026-12-22: the one size rule for house storage and prices, from the number of floor tiles, all
// floors together. Custom houses and static houses work it out here. The classic house deeds were filled in with the
// same rule (pkg/multis/house/config/itemdesc.cfg), so change those too when a number here changes.
use math;

const HOUSECURVE_TILES_PER_LOCKDOWN	:= 3.26;
const HOUSECURVE_MIN_LOCKDOWNS		:= 25;
const HOUSECURVE_MAX_LOCKDOWNS		:= 1000;
const HOUSECURVE_LOCKDOWNS_PER_SECURE	:= 40.0;
const HOUSECURVE_MAX_SECURES		:= 25;
// 200,000 gold at 25 lockdowns, 17,560,000 at 1,000.
const HOUSECURVE_MIN_PRICE		:= 200000.0;
const HOUSECURVE_EXPONENT		:= 1.2131221842;

function HouseCurve_Lockdowns(floor_tiles)
	var amount := CInt(floor_tiles / HOUSECURVE_TILES_PER_LOCKDOWN);
	if (amount < HOUSECURVE_MIN_LOCKDOWNS)
		return HOUSECURVE_MIN_LOCKDOWNS;
	elseif (amount > HOUSECURVE_MAX_LOCKDOWNS)
		return HOUSECURVE_MAX_LOCKDOWNS;
	endif
	return amount;
endfunction

function HouseCurve_Secures(floor_tiles)
	var amount := CInt(HouseCurve_Lockdowns(floor_tiles) / HOUSECURVE_LOCKDOWNS_PER_SECURE + 0.5);
	if (amount < 1)
		return 1;
	elseif (amount > HOUSECURVE_MAX_SECURES)
		return HOUSECURVE_MAX_SECURES;
	endif
	return amount;
endfunction

// Rounded to 1,000 gold.
function HouseCurve_Price(floor_tiles)
	var size := HouseCurve_Lockdowns(floor_tiles) / 25.0;
	return CInt(HOUSECURVE_MIN_PRICE * Pow(size, HOUSECURVE_EXPONENT) / 1000 + 0.5) * 1000;
endfunction
