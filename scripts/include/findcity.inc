use os;
use uo;
use cfgfile;

// 2026-12-23: the region the object stands in, when regions/regions.cfg says it is of type City; "notincity" elsewhere.
// It tested the boxes of every region without looking at the map they belong to.
function WhatCityAmIIn(object)

  var city := GetRegionNameAtLocation(object.x, object.y, object.realm);
  if(!city)
    return "notincity";
  endif
  var region := FindConfigElem(ReadConfigFile("::regions/regions"), city);
  if(!region)
    return "notincity";
  endif
  if(GetConfigString(region, "Type") != "City")
    return "notincity";
  endif

  return city;

endfunction


function GetTownCurrency(town)

  var regions := {};                                    // Array of city names
  var region;
  var DEFAULTCURRENCY := 0x0EED;
  var FoundCurrency := "";
  // 2026-12-23: read here; every script that includes this file read it at its start
  var regions_cfg := ReadConfigFile("::regions/regions");

  regions := GetConfigStringKeys( regions_cfg );          // Creates an array of city names

  foreach place in regions
    region := FindConfigElem( regions_cfg, place );
    if(Lower(place) == Lower(town))
      FoundCurrency := GetConfigString( region, "Currency" );
      if(!FoundCurrency)
        return CInt(DEFAULTCURRENCY);
      endif
      break;
    endif
  endforeach

  return CInt(FoundCurrency);

endfunction


// Used by the retired .admin panel. 2026-12-23: was a list of old Britannia towns.
function FindCity(me)

  var region_name := GetRegionName(me);
  if(!region_name)
    return "Unknown";
  endif
  return region_name;

endfunction
