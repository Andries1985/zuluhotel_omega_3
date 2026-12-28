// platinum.inc -- Platinum Coins: 1 is worth 100,000 gold. Made and changed back only by a banker.
use uo;
use os;

const PLATINUM_OBJTYPE	:= 0x305D0;
const PLATINUM_WORTH	:= 100000;
const PLATINUM_STACK	:= 60000;

// Coins in the container that nobody has reserved, bags inside it included.
function Platinum_Count(cont)
	var total := 0;
	foreach thing in EnumerateItemsInContainer(cont)
		if (thing.objtype == PLATINUM_OBJTYPE)
			if (!thing.inuse)
				total := total + thing.amount;
			endif
		endif
	endforeach
	return total;
endfunction

// How many coins it takes to cover this much gold, and what comes back as change.
function Platinum_Needed(gold)
	var need := CInt(gold / PLATINUM_WORTH);
	var rest := gold % PLATINUM_WORTH;
	var change := 0;
	if (rest)
		need := need + 1;
		change := PLATINUM_WORTH - rest;
	endif
	return struct{ "coins" := need, "change" := change };
endfunction

// Reserves piles that hold at least this many coins. Empty, and nothing reserved, when there aren't enough.
function Platinum_Hold(cont, coins)
	var held := {};
	var total := 0;
	foreach thing in EnumerateItemsInContainer(cont)
		if (total >= coins)
			break;
		endif
		if (thing.objtype == PLATINUM_OBJTYPE)
			if (ReserveItem(thing))
				held.append(thing);
				total := total + thing.amount;
			endif
		endif
	endforeach
	if (total < coins)
		Platinum_Take(held, 0);
		return {};
	endif
	return held;
endfunction

// Takes this many coins off the held piles and lets go of the rest.
function Platinum_Take(held, coins)
	var left := coins;
	foreach pile in held
		var part := pile.amount;
		if (part > left)
			part := left;
		endif
		if (part)
			if (SubtractAmount(pile, part))
				left := left - part;
			endif
		endif
		if (pile)
			ReleaseItem(pile);
		endif
	endforeach
	return left == 0;
endfunction

// Puts coins into the container. Returns 1, or 0 with nothing left behind.
function Platinum_Give(cont, coins)
	var made := 0;
	while (made < coins)
		var chunk := coins - made;
		if (chunk > PLATINUM_STACK)
			chunk := PLATINUM_STACK;
		endif
		if (!CreateItemInContainer(cont, PLATINUM_OBJTYPE, chunk))
			if (made)
				ConsumeSubstance(cont, PLATINUM_OBJTYPE, made);
			endif
			return 0;
		endif
		made := made + chunk;
	endwhile
	return 1;
endfunction
