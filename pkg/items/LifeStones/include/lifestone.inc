// 2026-12-23: what the health, mana and stamina stone have in common. It used to be pasted into each of the three.
use uo;
use os;
use util;
use basic;

///////////////////////////////////////////////////////////////////////////////////////////////////
// This function is called the first time a Health Stone is used to initialize the stones CProps //
///////////////////////////////////////////////////////////////////////////////////////////////////
        function Init(who, stone)

            SetObjProperty(stone, "MaxCharges", 10);
            SetObjProperty(stone, "Charges", 10);
            SetObjProperty(stone, "MaxCapacity", RandomInt(400) + 91);
            SetObjProperty(stone, "Amount", 0);
            LinkTheItem(who, stone); // This makes the stone only usable by the original user
        endfunction

function LinkTheItem(who, it)

//      Can only mark one stone at a time
	if (it.amount > 1 )
		PrintTextAbovePrivate(it, "You can't mark those.", who );
		return;
	endif

	PrintTextAbovePrivate(it, "The stone is now linked to your mind. Only you can use it.", who );
	PlaySoundEffect(who, 0x1e9);
	var ownerserial := who.serial;
	var ownername := who.name;
	var thename := it.desc;
	SetObjProperty(it, "oldname", thename);
	var longname := SplitWords(thename);
	if (longname[1]=="a" || longname[1]=="an")
		thename:="";
		foreach word in longname;
			if (word != longname[1])
				thename := thename + " "+ word;
			endif
		endforeach
                it.name := who.name+"'s" + thename;
	else
		it.name := who.name+"'s " + thename;
	endif
	it.sellprice := -1;
	SetObjProperty(it, "ownedby", ownerserial);
	SetObjProperty(it, "ownername", ownername);
endfunction

///////////////////////////////////////////////////////////////////////////////////////////////////////
// This function will check the wear on the stone and also gauge how much health the stone has left  //
// Used for placing something on the stone so the user can have an idea of the status of the stone   //
// ItemID uses this data for verifying a quantifiable, though not specific, amount of energy in the  //
// stone.                                                                                            //
// This was a fun function to write - NOT! *grins*                                                   //
///////////////////////////////////////////////////////////////////////////////////////////////////////
function Status (stone)

    //var maxcharges := GetObjProperty(stone, "MaxCharges");
    var charges := GetObjProperty(stone, "Charges");
    var capacity := GetObjProperty(stone, "MaxCapacity");
    var amt := GetObjProperty(stone, "Amount");
    var condition, quantity;

    var wear := CInt(charges /2); // Var used to calculate wear
    var storage := CInt(amt * 100 / capacity); // Var used to gauge the amt of life-energy stored in the stone (%).

    case(wear)
        5: condition := "unused";
        4: condition := "hardly used";
        3: condition := "used";
        2: condition := "worn";
        1: condition := "badly worn";
        default: condition := "unknown";
    endcase
    // "stone seems to hold " ... " Health"
    if (storage >= 85)
        quantity := "a very large amount of";
    elseif (storage >=70)
        quantity := "a large amount of";
    elseif (storage >=50)
        quantity := "a good amount of";
    elseif (storage >=25)
        quantity := "a fair amount of";
    elseif (storage > 0)
        quantity := "a small amount of";
    else
        quantity := "no";
    endif
    SetObjProperty(stone, "Quantity", quantity);
    SetObjProperty(stone, "Condition", condition);
endfunction

function InInventory(byref inventory, byref it)

	foreach item in EnumerateItemsInContainer(inventory)
		if (item == it)
			return 1;
		endif
	endforeach

	return 0;

endfunction
