// 2026-12-14: where a house may be placed. The classic deed (multiDeed/use.src) and
// the custom house deed (:customhousing:scripts/customhousedeed) both ask
// GetHousePlacementBlock and nothing else, so the rules and messages are the same.
// The engine still does its own check afterwards (slope, obstacles, other houses).
use uo;
use os;
use cfgfile;

const HOUSE_PLACEMENT_MAX_DISTANCE := 50;
const HOUSE_PLACEMENT_STAFF_LEVEL  := 3; // not held to the distance and ground rules

// Why this house can't go here, as the message for the player, or "" when it can.
// blocked_ground: pass ListBlockedHouseGround() of a wider area when trying many
// spots in a row; left out, the ground under this one spot is read.
function GetHousePlacementBlock(who, housetype, where, blocked_ground := 0)
  if(IsHousePlacementBlockedByRegionType(housetype, where, "city"))
    return "You can't build in cities.";
  endif
  if(IsHousePlacementBlockedByRegionType(housetype, where, "dungeon"))
    return "You can't build in dungeons.";
  endif
  var special := IsHousePlacementBlockedByNearbySpecialObjects(where);
  if(special)
    return special;
  endif

  if(who.cmdlevel >= HOUSE_PLACEMENT_STAFF_LEVEL)
    return "";
  endif
  if(CoordinateDistance(who.x, who.y, where.x, where.y) > HOUSE_PLACEMENT_MAX_DISTANCE)
    return "You are too far from where you are trying to build.";
  endif

  var bounds := GetHouseFootprintBounds(housetype, where.x, where.y);
  if(!bounds)
    return "";
  endif
  if(!blocked_ground)
    blocked_ground := ListBlockedHouseGround(bounds[1], bounds[2], bounds[3], bounds[4], where.realm);
  endif
  foreach spot in blocked_ground
    if(spot[1] >= bounds[1] && spot[1] <= bounds[3] && spot[2] >= bounds[2] && spot[2] <= bounds[4])
      return spot[3];
    endif
  endforeach
  return "";
endfunction

// Every farmland or road tile in the box, as { x, y, message }.
function ListBlockedHouseGround(x1, y1, x2, y2, realm)
  var found := {};
  var x;
  var y;
  var reason;
  for(x := x1; x <= x2; x := x + 1)
    for(y := y1; y <= y2; y := y + 1)
      reason := GetLandTileBlock(GetMapInfo(x, y, realm).landtile);
      if(reason)
        found.append({x, y, reason});
      endif
    endfor
  endfor

  foreach thing in ListStaticsInBox(x1, y1, -128, x2, y2, 127, 0, realm)
    if(thing.objtype >= 0x31f4 && thing.objtype <= 0x31fb) // dirt laid as statics
      found.append({thing.x, thing.y, "You can't build on farmland."});
    elseif(thing.objtype >= 0x515 && thing.objtype <= 0x518) // cobblestones
      found.append({thing.x, thing.y, "You can't build on a road."});
    endif
  endforeach
  return found;
endfunction

// The map has no "road" mark, only dirt: a bare patch in the wild counts as a road
// too (user's pick, 2026-12-14). Ids checked against tiledata.
function GetLandTileBlock(landtile)
  // furrows
  if((landtile >= 0x9 && landtile <= 0x15) || (landtile >= 0x150 && landtile <= 0x15c))
    return "You can't build on farmland.";
  endif
  // dirt
  if((landtile >= 0x71 && landtile <= 0x78) || (landtile >= 0x27e && landtile <= 0x281) || (landtile >= 0x377 && landtile <= 0x37a) || (landtile >= 0x553 && landtile <= 0x556))
    return "You can't build on a dirt road or bare dirt.";
  endif
  // cobblestones
  if((landtile >= 0x3e9 && landtile <= 0x3ec) || landtile == 0x3f8 || (landtile >= 0x685 && landtile <= 0x688) || (landtile >= 0x68d && landtile <= 0x694) || (landtile >= 0x69d && landtile <= 0x6a0) || (landtile >= 0x79a && landtile <= 0x7ad))
    return "You can't build on a road.";
  endif
  return "";
endfunction

function IsHousePlacementBlockedByRegionType(housetype, where, region_type)
  var bounds := GetHouseFootprintBounds(housetype, where.x, where.y);
  if(!bounds)
    return 0;
  endif

  var regions_cfg := ReadConfigFile("::regions/regions");
  if(!regions_cfg)
    return 0;
  endif

  var keys := GetConfigStringKeys(regions_cfg);
  var region;
  var range;
  var x1 := bounds[1];
  var y1 := bounds[2];
  var x2 := bounds[3];
  var y2 := bounds[4];

  foreach key in keys
    region := FindConfigElem(regions_cfg, key);
    if(!region)
      continue;
    endif

    if(Lower(GetConfigString(region, "Type")) != Lower(region_type))
      continue;
    endif

    var region_realm := Lower(GetConfigString(region, "Realm"));
    if(len(region_realm) && (region_realm != Lower(where.realm)))
      continue;
    endif

    range := SplitWords(GetConfigString(region, "Range"));
    if(len(range) < 4)
      continue;
    endif

    var rx1 := CInt(range[1]);
    var ry1 := CInt(range[2]);
    var rx2 := CInt(range[3]);
    var ry2 := CInt(range[4]);

    if((x1 <= rx2) && (x2 >= rx1) && (y1 <= ry2) && (y2 >= ry1))
      return 1;
    endif
  endforeach

  return 0;
endfunction

function IsHousePlacementBlockedByNearbySpecialObjects(where)
  var nearby := ListObjectsInBox(where.x-25, where.y-25, where.z-25, where.x+25, where.y+25, where.z+25, where.realm);
  foreach item in nearby
    if(item.objtype == 0xa3c8)
      return "Anti-House Nearby.";
    endif

    if(item.objtype == 0x6200)
      return "Dungeon teleporter nearby, no house allowed.";
    endif
  endforeach

  return "";
endfunction

function GetHouseFootprintBounds(housetype, x, y)
  var bounds := {};
  case(housetype)
    0x16060:
    0x16061:
    0x16062:
    0x16063:
    0x16064:
    0x16073:
    0x16079:
    0x1607A:
    0x1607B:
    0x1607C:
      bounds := {x - 2, y - 2, x + 2, y + 2};
    0x16077:
      bounds := {x - 4, y - 4, x + 6, y + 4};
    0x16065:
    0x16072:
    0x16074:
      bounds := {x - 6, y - 6, x + 6, y + 5};
    0x16066:
    0x16068:
    0x16076:
    0x16078:
      bounds := {x - 6, y - 6, x + 5, y + 5};
    0x16069:
      bounds := {x - 10, y - 6, x + 11, y + 5};
    0x16070:
      bounds := {x - 10, y - 10, x + 11, y + 11};
    0x16071:
      bounds := {x - 14, y - 14, x + 14, y + 14};
    0x1607D:
      bounds := {x - 15, y - 15, x + 15, y + 16};
    0x16075:
      bounds := {x - 3, y - 3, x + 3, y + 3};
    default:
      var id := ReadConfigFile("itemdesc");
      var elem := id[housetype];
      if(!elem)
        return 0;
      endif
      var multiid := CInt(elem.MultiID);
      var dims := GetMultiDimensions(multiid);
      if(!dims)
        return 0;
      endif
      bounds := {x + dims.xmin, y + dims.ymin, x + dims.xmax, y + dims.ymax};
  endcase
  return bounds;
endfunction
