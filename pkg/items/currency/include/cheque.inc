// cheque.inc -- 2026-12-23: paying, and being paid, with gold cheques (Banker's Orders). Only cheques in the player's
// backpack count, bags inside it included, never the bank. Silver and copper cheques are left alone.
use uo;
use os;

const GOLDCHEQUE_OBJTYPE	:= 0x14000;
const GOLDCHEQUE_COIN		:= 0x0EED;
const GOLDCHEQUE_STACK		:= 60000;

// What a cheque is worth in gold; 0 for anything else. One without a coin type is a treasury cheque from .gettowngold.
function GoldCheque_Amount(item)
	if (!item)
		return 0;
	endif
	if (item.objtype != GOLDCHEQUE_OBJTYPE)
		return 0;
	endif
	var coin := CInt(GetObjProperty(item, "Currency"));
	if (coin && coin != GOLDCHEQUE_COIN)
		return 0;
	endif
	var amount := CInt(GetObjProperty(item, "Amount"));
	if (amount <= 0)
		amount := CInt(GetObjProperty(item, "checkamount"));
	endif
	if (amount < 0)
		amount := 0;
	endif
	return amount;
endfunction

function GoldCheque_Write(cheque, amount)
	SetObjProperty(cheque, "Currency", GOLDCHEQUE_COIN);
	SetObjProperty(cheque, "Amount", amount);
	EraseObjProperty(cheque, "checkamount");
	cheque.name := "A Cheque for " + amount + " Gold";
endfunction

// A new cheque in the backpack, or 0 when it can't be made.
function GoldCheque_Make(who, amount)
	var cheque := CreateItemInBackpack(who, GOLDCHEQUE_OBJTYPE, 1);
	if (!cheque)
		return 0;
	endif
	GoldCheque_Write(cheque, amount);
	SetObjProperty(cheque, "IssuingBank", "notincity");
	SetObjProperty(cheque, "PurchaserSerial", who.serial); // a banker only takes a cheque that has this
	cheque.color := 0xbbd;
	return cheque;
endfunction

// Reserves enough cheques to cover the amount, so nobody can move them. Empty, and nothing reserved, when they don't.
function GoldCheque_Hold(who, amount)
	var held := {};
	var total := 0;
	foreach thing in EnumerateItemsInContainer(who.backpack)
		if (total >= amount)
			break;
		endif
		var worth := GoldCheque_Amount(thing);
		if (worth)
			if (ReserveItem(thing))
				held.append(thing);
				total := total + worth;
			endif
		endif
	endforeach
	if (total < amount)
		GoldCheque_Take(held, 0);
		return {};
	endif
	return held;
endfunction

// Takes the amount off the held cheques and lets go of the rest. The last one stays, made out for what is left on it.
function GoldCheque_Take(held, amount)
	var left := amount;
	foreach cheque in held
		var worth := GoldCheque_Amount(cheque);
		if (worth <= left)
			left := left - worth;
			DestroyItem(cheque);
		else
			if (left)
				GoldCheque_Write(cheque, worth - left);
				left := 0;
			endif
			ReleaseItem(cheque);
		endif
	endforeach
endfunction

// Use instead of who.spendgold(): coins first, cheques for the rest. Returns 1, or 0 with nothing taken.
function GoldCheque_Pay(who, cost)
	var coins := who.gold;
	if (coins >= cost)
		if (who.spendgold(cost))
			return 1;
		endif
		return 0;
	endif
	var held := GoldCheque_Hold(who, cost - coins);
	if (!held.size())
		return 0;
	endif
	if (coins)
		if (!who.spendgold(coins))
			GoldCheque_Take(held, 0);
			return 0;
		endif
	endif
	GoldCheque_Take(held, cost - coins);
	SendSysMessage(who, CStr(cost - coins) + " gold was paid from your cheques.", color := 66);
	return 1;
endfunction

// Changes this much from cheques into coins in the backpack, for a payment the server itself takes. Only what really
// became coins comes off the cheques. Returns 1 when all of it did.
function GoldCheque_ToCoins(who, amount)
	var held := GoldCheque_Hold(who, amount);
	if (!held.size())
		return 0;
	endif
	var made := 0;
	while (made < amount)
		var chunk := amount - made;
		if (chunk > GOLDCHEQUE_STACK)
			chunk := GOLDCHEQUE_STACK;
		endif
		if (!CreateItemInBackpack(who, GOLDCHEQUE_COIN, chunk))
			break;
		endif
		made := made + chunk;
	endwhile
	GoldCheque_Take(held, made);
	return made == amount;
endfunction
