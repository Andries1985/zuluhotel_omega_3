// 2026-12-14: what has to happen to a custom house whenever the design tool
// closes. The engine destroys every door and teleporter tile when the tool opens
// and makes new ones when it closes. It calls the CloseCustomHouse hook for a
// close or a disconnect, but NOT for a commit while misc/customhousecommit.ecl
// exists, so the commit script calls these too. (It didn't before: every commit
// left the doors unlocked and the teleporters unlinked.)
use uo;
use os;
use cfgfile;

include "include/housedesign";

const CUSTOMHOUSE_TELE_FIRST := 0x181d;
const CUSTOMHOUSE_TELE_LAST  := 0x1828;
const CUSTOMHOUSE_TILE_PRICE := 500;

// Makes the player visible again and takes the "customizing" marker off.
function CustomHouse_ReleaseEditor (who)
	if (who.concealed < 2)
		who.concealed := 0;
	endif
	EraseObjProperty (who, HOUSEDESIGN_PROP);
endfunction

// The lock id on the house's own sign (0xFFF4, linked through "signserial"), as
// "LockID", the key package's property. A 0x0BD0/0x0BD2 component sign is still
// accepted for any classic multi placed through this package.
function CustomHouse_GetLockId (house)
	var hsign := SystemFindObjectBySerial (CInt (GetObjProperty (house, "signserial")));
	if (hsign)
		var sign_lockid := GetObjProperty (hsign, "LockID");
		if (sign_lockid)
			return sign_lockid;
		endif
	endif
	var parts := GetObjProperty (house, "components");
	foreach part_serial in parts
		var part := SystemFindObjectBySerial (part_serial);
		if (part.objtype in array {0xFFF4, 0x0bd0, 0x0bd2})
			var part_lockid := GetObjProperty (part, "LockID");
			if (part_lockid)
				return part_lockid;
			endif
		endif
	endforeach
	return 0;
endfunction

// Locks every door to the house key and links the teleporter tiles.
function CustomHouse_SetupFixtures (house)
	var lockid := CustomHouse_GetLockId (house);
	var teles := array {};
	foreach item in (house.components)
		if (item.isa (POLCLASS_DOOR))
			// Only when there is a real id to lock to; a sign that has not been
			// through MigrateCustomHouseLockIds yet leaves the doors as they are.
			if (lockid)
				item.locked := 1;
				SetObjProperty (item, "LockID", lockid);
				EraseObjProperty (item, "lockid");
			endif
		elseif (item.objtype >= CUSTOMHOUSE_TELE_FIRST and item.objtype <= CUSTOMHOUSE_TELE_LAST)
			teles.append (item);
		endif
	endforeach

	// Tiles with the same symbol belong together: two make a pair, more make a
	// ring. teleporterwalk.src reads the destination.
	foreach tele in teles
		var partner := 0;
		foreach other in teles
			if (other.objtype == tele.objtype)
				if (_other_iter > _tele_iter)
					partner := other;
					break;
				elseif (_other_iter < _tele_iter)
					if (!partner)
						partner := other;
					endif
				endif
			endif
		endforeach
		if (partner)
			SetObjProperty (tele, "DestX", partner.x);
			SetObjProperty (tele, "DestY", partner.y);
			SetObjProperty (tele, "DestZ", partner.z);
			SetObjProperty (tele, "DestRealm", partner.realm);
		else
			EraseObjProperty (tele, "DestX");
		endif
	endforeach
endfunction

// Tiles that came with the foundation, which the deed already paid for. They are
// part of house.house_parts, so billing has to start from them.
// 2026-12-15 (review): counted in config/multis.cfg, as the engine does. The formula that was
// here was right for only 14 of the 104 foundations (up to 5 tiles off, 500 gold each).
function CustomHouse_FoundationParts (house)
	var multis_cfg := ReadConfigFile ("::multis");
	if (!multis_cfg)
		return 0;
	endif
	var foundation := FindConfigElem (multis_cfg, CInt (house.multiid));
	if (!foundation)
		return 0;
	endif
	var tiles := GetConfigStringArray (foundation, "static");
	return tiles.size();
endfunction
