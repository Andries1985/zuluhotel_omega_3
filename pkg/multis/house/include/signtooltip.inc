// 2026-12-27: what the mouse-over of a house sign says, one text a line, for deed, custom and static houses. The title
// is set by :megacliloc:toolTips, the lines by :megacliloc:itemdata. The client keeps a tooltip until the sign's
// revision changes, so the sign loops call HouseTip_Refresh every two minutes.
use uo;
use os;
use guilds;
use polsys;
use basic;

include "include/housevendors";

// A sign of a house. The same pictures also hang as plain decoration, those have no owner and are not for sale.
function HouseTip_IsHouseSign(item)
	var tip_known := 0;
	case(item.objtype)
		0xBCF:
		0xBD0:
		0xBD1:
		0xBD2:
		0x20BCF:
		0x20BD0:
		0x20BD1:
		0x20BD2:
		0x260FA:
		0xFFF4:
			tip_known := 1;
	endcase
	if(!tip_known)
		return 0;
	endif
	if(GetObjProperty(item, "ownerserial"))
		return 1;
	endif
	if(GetObjProperty(item, "NewHouse"))
		return 1;
	endif
	return 0;
endfunction

function HouseTip_Title(sign)
	if(GetObjProperty(sign, "NewHouse"))
		return "House for sale";
	endif
	var tip_name := GetObjProperty(sign, "signname");
	if(!tip_name)
		tip_name := GetObjProperty(sign, "housename");
	endif
	if(!tip_name)
		return "A house";
	endif
	if(tip_name == "a house")
		return "A house";
	endif
	return CStr(tip_name);
endfunction

// 1250000 -> "1,250,000"
function HouseTip_Commas(tip_number)
	tip_number := CInt(tip_number);
	var tip_text := "";
	while(tip_number >= 1000)
		var tip_group := CStr(tip_number % 1000);
		while(Len(tip_group) < 3)
			tip_group := "0" + tip_group;
		endwhile
		tip_text := "," + tip_group + tip_text;
		tip_number := CInt(tip_number / 1000);
	endwhile
	return CStr(tip_number) + tip_text;
endfunction

// The owner's name as it is now. The name stored on the sign is only for an owner that no longer exists.
function HouseTip_OwnerName(sign)
	var tip_owner := SystemFindObjectBySerial(CInt(GetObjProperty(sign, "ownerserial")), SYSFIND_SEARCH_OFFLINE_MOBILES);
	if(tip_owner)
		return tip_owner.name;
	endif
	var tip_stored := GetObjProperty(sign, "ownername");
	if(!tip_stored)
		tip_stored := GetObjProperty(sign, "lastownername");
	endif
	if(!tip_stored)
		return "Unknown";
	endif
	return CStr(tip_stored);
endfunction

// The building of a deed or custom house, 0 for a static house.
function HouseTip_Building(sign)
	var tip_serial := CInt(GetObjProperty(sign, "houseserial"));
	if(!tip_serial)
		tip_serial := CInt(GetObjProperty(sign, "house_serial"));
	endif
	if(!tip_serial)
		return 0;
	endif
	var tip_building := SystemFindObjectBySerial(tip_serial);
	if(!tip_building)
		return 0;
	endif
	return tip_building;
endfunction

// The same steps as the text in the sign's name.
function HouseTip_Condition(sign)
	var tip_state := "<basefont color=#66FF66>Condition: Like new</basefont>";
	var tip_decay := GetObjProperty(sign, "decay");
	if(!tip_decay or GetObjProperty(sign, "nodecay"))
		return tip_state;
	endif
	var tip_left := CInt(tip_decay) - ReadGameClock();
	if(tip_left > 861000)
		return tip_state;
	elseif(tip_left > 604800)
		tip_state := "<basefont color=#FFFF66>Condition: Slightly worn</basefont>";
	elseif(tip_left > 259200)
		tip_state := "<basefont color=#FFC84A>Condition: Fairly worn</basefont>";
	elseif(tip_left > 86400)
		tip_state := "<basefont color=#FF9933>Condition: Greatly worn</basefont>";
	else
		tip_state := "<basefont color=#FF5555>Condition: In danger of collapsing</basefont>";
	endif
	return tip_state;
endfunction

function HouseTip_CountVendors(sign, tip_building)
	var tip_found := {};
	if(tip_building)
		var tip_inside := tip_building.mobiles;
		foreach tip_mob in tip_inside
			if(IsPlayerVendorNpc(tip_mob))
				tip_found.append(tip_mob.serial);
			endif
		endforeach
		return tip_found.size();
	endif
	// A static house has its rooms as boxes, which can overlap; floors a little uneven, as in GetHouseMobiles.
	var tip_boxes := GetObjProperty(sign, "footage");
	if(!tip_boxes)
		return 0;
	endif
	foreach tip_box in tip_boxes
		var tip_near := ListMobilesInBox(tip_box[1], tip_box[2], tip_box[3] - 5, tip_box[4], tip_box[5], tip_box[6], sign.realm);
		foreach tip_mob in tip_near
			if(IsPlayerVendorNpc(tip_mob))
				if(!(tip_mob.serial in tip_found))
					tip_found.append(tip_mob.serial);
				endif
			endif
		endforeach
	endforeach
	return tip_found.size();
endfunction

// The lines everybody sees.
function HouseTip_Lines(sign)
	var tip_lines := {};
	if(GetObjProperty(sign, "NewHouse"))
		tip_lines.append("Price: " + HouseTip_Commas(GetObjProperty(sign, "Price")) + " gold");
		tip_lines.append("Lockdowns: " + CInt(GetObjProperty(sign, "MaxLockdowns")));
		tip_lines.append("Secures: " + CInt(GetObjProperty(sign, "MaxSecures")));
		return tip_lines;
	endif

	tip_lines.append("Owner: " + HouseTip_OwnerName(sign));
	var tip_building := HouseTip_Building(sign);
	var tip_guild := GetGuildHouseName(tip_building);
	if(tip_guild)
		tip_lines.append("Guild house: " + tip_guild);
	endif
	tip_lines.append(HouseTip_Condition(sign));
	var tip_vendors := HouseTip_CountVendors(sign, tip_building);
	if(tip_vendors)
		tip_lines.append("Vendors: " + tip_vendors);
	endif
	return tip_lines;
endfunction

// What the house is to the one who looks, "" for a stranger. Same rules as IsOwner, IsACoOwner, IsAFriend and IsBanned
// of the sign: every character on the owner's account is an owner.
function HouseTip_ViewerLine(sign, who)
	if(GetObjProperty(sign, "NewHouse"))
		return "";
	endif
	if(who.serial == CInt(GetObjProperty(sign, "ownerserial")))
		return "This is your house";
	endif
	var tip_acct := GetObjProperty(sign, "owneracct");
	if(!tip_acct)
		tip_acct := GetObjProperty(sign, "account");
	endif
	if(tip_acct and who.acctname)
		if(Lower(CStr(tip_acct)) == Lower(who.acctname))
			return "This is your house";
		endif
	endif
	if(who.serial in GetObjProperty(sign, "coowners"))
		return "You are a co-owner here";
	endif
	if(who.serial in GetObjProperty(sign, "banlist"))
		return "<basefont color=#FF5555>You are banned here</basefont>";
	endif
	if(who.serial in GetObjProperty(sign, "friendlist"))
		return "You are a friend here";
	endif
	return "";
endfunction

// Lets the clients ask for the tooltip again, only when something on it has changed.
function HouseTip_Refresh(sign)
	var tip_now := HouseTip_Title(sign);
	var tip_lines := HouseTip_Lines(sign);
	foreach tip_line in tip_lines
		tip_now := tip_now + "|" + tip_line;
	endforeach
	var tip_lists := {"ownerserial", "coowners", "friendlist", "banlist"};
	foreach tip_list in tip_lists
		tip_now := tip_now + "|" + CStr(GetObjProperty(sign, tip_list));
	endforeach
	if(GetObjProperty(sign, "#housetip") != tip_now)
		SetObjProperty(sign, "#housetip", tip_now);
		IncRevision(sign);
	endif
endfunction

// 2026-12-27: moved here from signcommon.inc.
function GetGuildHouseName(house)
	if(!house)
		return "";
	endif

	var guild_house_id := GetObjProperty(house, "GuildHouse");
	if(!guild_house_id || guild_house_id.errortext)
		return "";
	endif

	foreach guild in ListGuilds()
		if(CInt(guild.guildid) == CInt(guild_house_id) && CInt(guild.getprop("GuildHouse")) == CInt(house.serial))
			var guild_name := guild.getprop("GuildName");
			if(guild_name && !guild_name.errortext)
				return guild_name;
			endif
			return "Unknown Guild";
		endif
	endforeach

	return "";
endfunction
