use cfgfile;
use os;
use uo;
use guilds;

// 2026-12-23: no UnloadConfigFile here any more, every script with this include re-read the file from disk each time it ran; use .unloadcfg after an edit
var	housing_cfg := ReadConfigFile(":house:settings");
if(!housing_cfg)
	Broadcast("No housing settings file found.");
endif

function get_abandon_time()

var	elem := FindConfigElem( housing_cfg, "Settings" );
var	decayperiod := GetConfigInt( elem, "Abandoned_Timeout" );

return decayperiod;

endfunction




///////////////////
//  maximum number of houses (of any package) a single account may own at once
///////////////////

function get_max_houses_per_account()
	var elem := FindConfigElem( housing_cfg, "Settings" );
	var maxhouses := GetConfigInt( elem, "MaxHousesPerAccount" );
	if (!maxhouses)
		maxhouses := 2;
	endif
	return maxhouses;
endfunction




///////////////////
//  registers a house sign against its owning account's global house-count
//  list. Shared across house, staticHousing, and customhousing so the account
//  cap is enforced the same way no matter which package the house belongs to.
///////////////////

function RegisterAccountHouseSign(sign, acctname)
	if (!acctname or !sign)
		return;
	endif
	acctname := Lower(acctname);
	var propname := "#housing_of_" + acctname;
	var existing := GetGlobalProperty(propname);
	if (!existing)
		existing := array{};
	endif
	if (!(sign.serial in existing))
		existing.append(sign.serial);
		SetGlobalProperty(propname, existing);
	endif
endfunction




///////////////////
//  removes a house sign from its owning account's global house-count list
///////////////////

function UnregisterAccountHouseSign(sign, acctname)
	if (!acctname or !sign)
		return;
	endif
	acctname := Lower(acctname);
	var propname := "#housing_of_" + acctname;
	var existing := GetGlobalProperty(propname);
	if (!existing)
		return;
	endif
	var idx := sign.serial in existing;
	if (idx)
		existing.erase(idx);
		SetGlobalProperty(propname, existing);
	endif
endfunction




///////////////////
//  counts how many houses (of any package) an account currently owns,
//  self-healing the tracking list against destroyed signs or stale entries
//  left behind by a transfer that didn't own its unregister step.
///////////////////

function GetAccountHouseCount(acctname)
	if (!acctname)
		return 0;
	endif
	acctname := Lower(acctname);
	var propname := "#housing_of_" + acctname;
	var existing := GetGlobalProperty(propname);
	if (!existing or !len(existing))
		return 0;
	endif

	var live := array{};
	foreach signserial in existing
		var candidate := SystemFindObjectBySerial(signserial);
		if (candidate)
			// 2026-08-10: also accept the legacy "account" cprop (customhousing
			// only) as a fallback -- a custom house registered under the old
			// system has "account" but not "owneracct" until its owner opens
			// the sign at least once (MigrateCustomHouseSignOwnership). Without
			// this fallback, the first house-count check for that account
			// permanently drops a still-valid, still-owned house from the
			// registry, undercounting toward MaxHousesPerAccount.
			var candidate_acct := GetObjProperty(candidate, "owneracct");
			if (!candidate_acct)
				candidate_acct := GetObjProperty(candidate, "account");
			endif
			if (Lower(candidate_acct) == acctname)
				live.append(signserial);
			endif
		endif
	endforeach

	if (len(live) != len(existing))
		SetGlobalProperty(propname, live);
	endif

	return len(live);
endfunction




// 2026-12-24: the signs of every house (of any package) the account owns
function GetAccountHouseSigns(acctname)
	var signs := {};
	if (!GetAccountHouseCount(acctname))
		return signs;
	endif
	var serials := GetGlobalProperty("#housing_of_" + Lower(acctname));
	foreach signserial in serials
		var house_sign := SystemFindObjectBySerial(signserial);
		if (house_sign)
			signs.append(house_sign);
		endif
	endforeach
	return signs;
endfunction


///////////////////
//  determines if an account can register one more house without exceeding
//  the configured MaxHousesPerAccount cap
///////////////////

function IsAccountUnderHouseCap(acctname)
	return GetAccountHouseCount(acctname) < get_max_houses_per_account();
endfunction


// 2026-12-15 (review): 1 when a guild has this house (the multi) as its guild house. Such a house can't change
// owner: the guild master keeps access to everything in it, so the seller could empty the buyer's chests.
function IsActiveGuildHouseMulti( house )
	var gh_id := GetObjProperty( house, "GuildHouse" );
	if( !gh_id )
		return 0;
	endif
	foreach gh_guild in ( ListGuilds() )
		if( CInt( gh_guild.guildid ) == CInt( gh_id ) && CInt( gh_guild.getprop( "GuildHouse" ) ) == CInt( house.serial ) )
			return 1;
		endif
	endforeach
	return 0;
endfunction
