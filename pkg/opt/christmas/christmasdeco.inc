// christmasdeco.inc -- shared by .setupchristmas, .setupsanta, .removechristmas, .capturechristmas
//
// 2026-12-03: realm now comes from each cfg block (was hard-coded "britannia", the unused old
// map), setup skips pieces already standing, removal follows the cfg instead of the old Ocllo
// box. Block format in autodeco.cfg / autosanta.cfg:
//
//   Elem Zento
//   {
//       Realm    tokuno
//       Disabled 1                        (optional: setup skips the block, removal still runs)
//       Icicle   x y z objtype [color]    (one line per piece; color optional)
//   }

use uo;
use os;
use cfgfile;
use polsys;
use basic;
use basicio;

const CHRISTMAS_DECO_CFG  := ":christmas:autodeco";
const CHRISTMAS_SANTA_CFG := ":christmas:autosanta";
const CHRISTMAS_TAG       := "ChristmasDeco";

// Splits one "x y z objtype [color]" line. Returns 0 if it has fewer than 4 fields.
function ParseChristmasEntry(line)
	var fields := SplitWords(CStr(line));
	if(fields.size() < 4)
		return 0;
	endif
	var piece := struct{ x := CInt(fields[1]), y := CInt(fields[2]), z := CInt(fields[3]), objtype := CInt(fields[4]), color := 0 };
	if(fields.size() >= 5)
		piece.color := CInt(fields[5]);
	endif
	return piece;
endfunction

// A tagged piece of the same objtype already standing on this exact spot.
function FindPlacedChristmasPiece(piece, realm)
	var here := ListItemsAtLocation(piece.x, piece.y, piece.z, realm);
	foreach thing in here
		if(thing.objtype == piece.objtype)
			if(GetObjProperty(thing, CHRISTMAS_TAG))
				return thing;
			endif
		endif
	endforeach
	return 0;
endfunction

// Places every enabled block of cfgname. Returns {placed, skipped, failed, blocks}.
function PlaceChristmasConfig(cfgname)
	var result := struct{ placed := 0, skipped := 0, failed := 0, blocks := 0 };
	var cfg := ReadConfigFile(cfgname);
	if(!cfg)
		Print("[Christmas] could not read " + cfgname + ": " + cfg.errortext);
		return result;
	endif

	var keys := GetConfigStringKeys(cfg);
	foreach elem_name in keys
		var elem := cfg[elem_name];
		if(CInt(elem.Disabled))
			continue;
		endif
		var realm := CStr(elem.Realm);
		if(!elem.Realm or !Realms(realm))
			Print("[Christmas] " + cfgname + " block " + elem_name + " skipped: missing or unknown Realm '" + realm + "'");
			continue;
		endif
		result.blocks := result.blocks + 1;

		var lines := GetConfigStringArray(elem, "Icicle");
		foreach line in lines
			var piece := ParseChristmasEntry(line);
			if(!piece)
				result.failed := result.failed + 1;
				continue;
			endif
			if(FindPlacedChristmasPiece(piece, realm))
				result.skipped := result.skipped + 1;
				continue;
			endif
			var made := CreateItemAtLocation(piece.x, piece.y, piece.z, piece.objtype, 1, realm);
			if(!made)
				Print("[Christmas] " + elem_name + " " + CStr(line) + " failed: " + made.errortext);
				result.failed := result.failed + 1;
				continue;
			endif
			SetObjProperty(made, CHRISTMAS_TAG, 1);
			made.movable := 0;
			if(piece.color)
				made.color := piece.color;
			endif
			result.placed := result.placed + 1;
			SleepMS(2);
		endforeach
	endforeach

	UnloadConfigFile(cfgname);
	return result;
endfunction

// Destroys the tagged pieces every block of cfgname lists, disabled blocks included (so the
// old Ocllo layout can still be cleaned off the old map). Returns how many were destroyed.
function RemoveChristmasConfig(cfgname)
	var removed := 0;
	var cfg := ReadConfigFile(cfgname);
	if(!cfg)
		Print("[Christmas] could not read " + cfgname + ": " + cfg.errortext);
		return 0;
	endif

	var keys := GetConfigStringKeys(cfg);
	foreach elem_name in keys
		var elem := cfg[elem_name];
		var realm := CStr(elem.Realm);
		if(!elem.Realm or !Realms(realm))
			continue;
		endif
		var lines := GetConfigStringArray(elem, "Icicle");
		foreach line in lines
			var piece := ParseChristmasEntry(line);
			if(piece)
				var found := FindPlacedChristmasPiece(piece, realm);
				if(found)
					if(DestroyItem(found))
						removed := removed + 1;
					endif
				endif
			endif
		endforeach
		SleepMS(2);
	endforeach

	UnloadConfigFile(cfgname);
	return removed;
endfunction

function ChristmasConfigHasBlock(cfgname, block_name)
	var cfg := ReadConfigFile(cfgname);
	if(!cfg)
		return 0;
	endif
	var found := 0;
	if(FindConfigElem(cfg, block_name))
		found := 1;
	endif
	UnloadConfigFile(cfgname);
	return found;
endfunction
