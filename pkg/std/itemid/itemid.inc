use uo;
use os;

include "include/client";
include "include/namingbyenchant";
include "include/skillpoints";
include "include/itemutil";
//include "include/chests";
include ":containers:checks";

// 2026-09-21: which skill stands in for Item ID depends on the class. This was
// an if-chain inside SelectItemToID; it is shared now so do_itemid's cooldown
// can use the same value (at 100+ there is no wait at all).
// 2026-10-05: split so ItemID() can roll on the same skill. ItemIDClassSkillId
// returns the skill id, ItemIDClassSkill its effective value.
// 2026-12-16: Paladin, Bladesinger and Mystic Archer have a stand-in too. They rolled on Item ID,
// which is not a class skill of theirs, and level 6 leaves no room for it. The highest-level class
// decides now (GetPrimaryClasseId, as the other class rules since 3.1.4), not the first one held.
function ItemIDClassSkillId( who )

	case( GetPrimaryClasseId( who ) )
		CLASSEID_BARD:			return SKILLID_TASTEID;
		CLASSEID_BLADESINGER:	return SKILLID_ANATOMY;
		CLASSEID_CRAFTER:		return SKILLID_ARMSLORE;
		CLASSEID_MYSTIC_ARCHER:	return SKILLID_EVALINT;
		CLASSEID_PALADIN:		return SKILLID_EVALINT;
		CLASSEID_RANGER:		return SKILLID_CAMPING;
		CLASSEID_THIEF:			return SKILLID_REMOVETRAP;
		CLASSEID_WARRIOR:		return SKILLID_ANATOMY;
		default:				return SKILLID_ITEMID; // Mage, Powerplayer, no class
	endcase

	return SKILLID_ITEMID;

endfunction


function ItemIDClassSkill( who )

	return GetEffectiveSkill( who, ItemIDClassSkillId( who ) );

endfunction


function SelectItemToID( who, delay )

	var the_item;
	var skillID := ItemIDClassSkill( who );
	var intelligence := GetAttribute( who, ATTRIBUTEID_INTELLIGENCE );
	const MIN_DELAYMS := 250;
	const MIN_SKILLFORBATCH := 100;
	const MIN_INTFORBATCH := 100;

	if( skillID >= 100 )
		delay := 0;
	endif

	SendSysMessage( who, "Select an object to identify." );
	the_item := Target( who, TGTOPT_CHECK_LOS );
	if( !the_item )
		SendSysMessage( who, "Identification cancelled." );
		return 0;
	endif

	// 2026-12-17: checked first; Accessible() is false for a mobile, so a person or creature got "You can't reach that."
	if( !the_item.IsA(POLCLASS_ITEM) )
		SendSysMessage( who , "That's not an item!" );
		return 0;
	endif

	if( !Accessible( who , the_item ) )
		SendSysMessage( who , "You can't reach that." );
		return 0;
	endif

	if( Distance( who , the_item ) > 2 )
		SendSysMessage( who , "That is too far." );
		return 0;
	endif

	if( !ReserveItem( the_item ) )
		SendSysMessage( who, "That item is currently in use. Please try again." );
		return 0;
	endif

	if( GetObjProperty( the_item , PROPID_CHEST_SPAWNPOINT_CHEST ) )
		if( GetObjProperty( the_item , PROPID_CHEST_TRAP_TYPE ))
			SendSysMessage( who, "You cannot identify a trapped chest!" );
			ReleaseItem( the_item );
			return 0;
		elseif( the_item.locked )
			SendSysMessage( who, "You cannot identify a locked chest!" );
			ReleaseItem( the_item );
			return 0;
		elseif( the_item.IsSecured() )
			SendSysMessage( who, "You cannot identify a secured chest!" );
			ReleaseItem( the_item );
			return 0;
		endif
	endif

	if (the_item.isa(POLCLASS_CONTAINER))
	 	if ((skillID >= MIN_SKILLFORBATCH) && (intelligence >= MIN_INTFORBATCH))
			var itemlist := {};
			foreach thing in EnumerateItemsInContainer(the_item)
				// 2026-12-03: same rule as the "Unidentified" tooltip (CanBeIDed), not
				// just UnIDedMagicalItem -- pre-built Mystical/Swift/Stygian weapons
				// (throwing weapons, or a weapon that missed its magic roll) carry
				// only an Enchanted tag and were skipped by batch ID.
				if( !CanBeIDed( thing ) )
					itemlist.append(thing);
				endif
			endforeach
			if (itemlist.Size() == 0)
				SendSysMessage(who, "There's nothing to identify in there.");
				ReleaseItem( the_item );
				return 0;
			else
				SendSysMessage(who,"Your vast intellect tries to uncover the mysteries of your hoard.", FONT_NORMAL, 3871 );
				SendSysMessage(who,"There's "+itemlist.Size()+" magical items to identify.", FONT_NORMAL, 3871 );
				var batch_idx := 0;
				var batch_total := itemlist.Size();
				foreach item in itemlist
					batch_idx := batch_idx + 1;
					if( !Accessible( who , item ) || Distance( who , item ) > 2)
						SendSysMessage( who , "You can't reach that." );
						ReleaseItem( the_item );
						return 0;
					endif
					if( !ReserveItem( item ) )
						continue;
					endif
					ItemID( who, item);
					ReleaseItem( item );
					if( batch_idx < batch_total )
						sleepms( Max( delay * 1000, MIN_DELAYMS ) );
					endif
				endforeach
			endif
			ReleaseItem( the_item );
			return 1;
		else
			SendSysMessage(who, "You cannot do that yet.");
			ReleaseItem( the_item );
			return 0;
		endif
	endif
	
	if( !the_item.movable )
		SendSysMessage( who, "You can't id unmovable items." );
		ReleaseItem( the_item );
		return 0;
	endif

	if( GetObjProperty(the_item, "IDed") )
		var hasdetails := GetItemDetails(who, the_item);
		if( !hasdetails )
			SendSysMessage( who, the_item.desc+" has already been identified.", FONT_NORMAL, 4372 );
		endif
		ReleaseItem( the_item );
		return 0;
	endif

	var identified := ItemID( who, the_item );
	ReleaseItem( the_item );
	return identified;

endfunction

function ItemID( who, the_item )

	// 2026-10-05: the roll uses the class's stand-in skill (Anatomy for a Warrior,
	// Taste ID for a Bard...), the same one the wait and the batch gate already read;
	// it was always Item ID before, so a 150 Anatomy Warrior identified 2% of tries.
	// A stand-in class rolls with 0 points and gains nothing from identifying; a
	// character rolling on Item ID itself (Mage, Powerplayer, no class) gains as before.
	var skillid := ItemIDClassSkillId( who );
	var thepoints := 0;
	if( skillid == SKILLID_ITEMID )
		thepoints := get_default_points( SKILLID_ITEMID );
	endif
	var ided := GetObjProperty( the_item , "IDed" );

	if( !ided )		
		if( !IsIDable( the_item ) )
			SendSysmessage( who , "This is a normal item." );
			SetObjProperty( the_item , "IDed" , 1 );
			return 1;
		elseif( !CheckSkill( who , skillid , -2 , thepoints ) )
			SendSysmessage (who, "I'm not sure . . .");
			return 0;
		endif
	endif 

	if( GetObjProperty( the_item , "UnIDedMagicalItem" ) or 
		GetObjProperty( the_item , "Enchanted" ) or 
		GetObjProperty( the_item , "IsGMItem" ) or 
		GetObjProperty( the_item , "EnchantColor" ) or
		GetObjProperty( the_item , "StaticName" ) )	
		if( !ided )
			SetNameByEnchant( the_item );
		endif
		GetItemDetails(who, the_item);			
	else
		SendSysmessage( who , "This is a normal item." );
	endif
	
	SetObjProperty( the_item , "IDed" , 1 );
	
	return 1;
		
endfunction


function GetItemDetails(who, the_item)

	var hasdetails := 0;

	var ncharges   := GetObjProperty( the_item , "charges" );
	var manastored := GetObjProperty( the_item , "ManaLevel" );

	if( GetObjProperty( the_item , "IsGMItem" ))
		SendSysMessage( who , "It appears to be a " + the_item.desc + "," , FONT_NORMAL, 4325 );
	elseif( GetObjProperty( the_item , "isLegendary" ))
		SendSysMessage( who , "Woohoo! It appears to be a " + the_item.desc + "," , FONT_BOLD, 2736 );	// 2026-12-22: legendary is bright orange
	elseif( GetObjProperty( the_item , "isRare" ))
		SendSysMessage( who , "It appears to be a " + the_item.desc + "," , FONT_NORMAL, 5735 );
	elseif( GetObjProperty( the_item , "isRareProt" ))
		SendSysMessage( who , "It appears to be a " + the_item.desc + "," , FONT_NORMAL, 68 );
	elseif( GetObjProperty( the_item , "isUncommonProt" ))
		SendSysMessage( who , "It appears to be a " + the_item.desc + "," , FONT_NORMAL, 6 );
	elseif( GetObjProperty( the_item , "isUncommon" ))
		SendSysMessage( who , "It appears to be a " + the_item.desc + "," , FONT_NORMAL, 53 );
	else
		SendSysmessage( who , "It appears to be a " + the_item.desc + "," );
	endif
	if( ncharges )
		var staticname := GetObjProperty( the_item , "StaticName" );
		var true_name := GetObjProperty( the_item , "tname" );
				
		if( staticname )
			Setname( the_item , staticname );		
		elseif( true_name ) 
			Setname( the_item , true_name );
		endif
		
		SendSysmessage( who , "and there's " + ncharges + " charges left in that item." );
		hasdetails := 1;
		
	elseif( manastored )
		var staticname := GetObjProperty( the_item , "StaticName" );
		var true_name := GetObjProperty( the_item , "tname" );
				
		if( staticname )
			Setname( the_item , staticname );		
		elseif( true_name ) 
			Setname( the_item , true_name );
		endif
		
		SendSysmessage( who , "and there's " + manastored + " mana stored in it." );
		hasdetails := 1;
	endif

	if( GetObjProperty( the_item , "EffectCircle") )
		SendSysmessage( who , "Circle: " + GetObjProperty( the_item , "EffectCircle") );
		SendSysmessage( who , "Chance: " + GetObjProperty( the_item , "ChanceOfEffect") );
		hasdetails := 1;
	endif
		
	if( GetObjProperty( the_item , "Poisonlvl") )		
		SendSysmessage( who , "And it seems to be imbued with a Deadly level " + GetObjProperty( the_item , "Poisonlvl") + " poison!", FONT_NORMAL, 1061 );
		hasdetails := 1;
	endif

	return hasdetails;

endfunction


function CanBeIDed(the_item)

	if(GetObjProperty( the_item , "IDed" ))
		return 1;
	elseif(GetObjProperty( the_item , "UnIDedMagicalItem"))
		return 0;
	elseif(GetObjProperty( the_item , "Enchanted" ))
		return 0;
	elseif(GetObjProperty( the_item , "IsGMItem" ))
		return 0;
	elseif(GetObjProperty( the_item , "EnchantColor" ))
		return 0;
	elseif(GetObjProperty( the_item , "StaticName" ))
		return 0;
	else
		return 1;
	endif

endfunction