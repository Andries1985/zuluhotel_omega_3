/*
 * storageSweep.inc
 *
 * 2026-12-17: removes storage boxes whose owner no longer exists, so storage.txt stops filling with
 * orphans. Replaces the old scripts/storagewipe (disabled 2026-09-03), which walked every serial number
 * and never finished, and never looked at the NPC vendors' ShopSell/ShopBuy/ShopResale boxes.
 *
 * Boxes it knows (anything else is never touched, only counted as unknown):
 *   Merchant Storage  "[Root Container] 0x<npc> ShopSell|ShopBuy|ShopResale"  NPC vendor stock (mrcspawn.inc)
 *   Merchant Storage  "<serial> FS|PB|1C"                                     player vendor stock (playermerchant.src)
 *   Merchant Storage  "temp storage of <serial>"                              old snooping box (removepack.src)
 *   Tamed Storage     "Bankbox  0x<npc>"                                      pet pack (NPCBackpacks.inc)
 * A box is removed when its owner is gone OR when its serial now belongs to something that can't own it.
 * 2026-12-17: the second test matters after an NPC file wipe: the engine hands the deleted NPCs' serials
 * to new spawns, so old vendor boxes ended up "owned" by bankers and healers and were never swept.
 *   Shop boxes     the owner must be an NPC running the merchant, vanityvendor or animaltrainer AI
 *                  (the same test the spawnpoint and .createnpc use before Create_Node_Merc)
 *   FS/PB/1C       the owner must be an NPC with a "master" (every player vendor has one)
 *   snoop / pet    the owner only has to exist
 */

use uo;
use os;
use basic;
use file;
use storage;

include ":containers:storageAreas";

const SWEEP_TAMED_AREA	:= "Tamed Storage";
const SWEEP_LOG_FILE	:= "::log/storagesweep.log";

/*
 * StorageSweep_Run( dry_run )
 *
 * dry_run 1 only counts and lists what would go. Returns a struct:
 *   .checked .kept .removed .unknown  counts
 *   .lines                            "<area> | <box name>" for each box removed (or that would be)
 */
function StorageSweep_Run( dry_run := 0 )

	var checked := 0;
	var kept := 0;
	var removed := 0;
	var unknown := 0;
	var lines := {};

	var area_names := { CP_MERCHANT_AREA, SWEEP_TAMED_AREA };
	var all_areas := StorageAreas();

	foreach area_name in area_names
		var area := all_areas[area_name];
		if( !area )
			continue;
		endif

		// Collect first and destroy afterwards, so the loop never walks an area it is changing.
		var doomed := {};
		foreach root in area
			checked := checked + 1;
			if( checked % 100 == 0 )
				SleepMS( 5 );
			endif

			var box := StorageSweep_BoxInfo( area_name, root.name );
			if( !box )
				unknown := unknown + 1;
			elseif( StorageSweep_OwnerHolds( box ) )
				kept := kept + 1;
			else
				doomed.append( root.name );
			endif
		endforeach

		foreach root_name in doomed
			// 2026-12-17: the boot sweep runs while spawners create vendors on recycled serials. Check the owner
			// again right before destroying, with no other script running in between, or a vendor spawned since
			// the first pass loses its new boxes (it happened to 3 vendors on the first wipe test).
			set_critical( 1 );
			var gone := !StorageSweep_OwnerHolds( StorageSweep_BoxInfo( area_name, root_name ) );
			if( gone )
				if( !dry_run )
					DestroyRootItemInStorageArea( area, root_name );
				endif
			endif
			set_critical( 0 );

			if( gone )
				removed := removed + 1;
				lines.append( area_name + " | " + root_name );
			else
				kept := kept + 1;
			endif
		endforeach
	endforeach

	var result := struct;
	result.+checked := checked;
	result.+kept := kept;
	result.+removed := removed;
	result.+unknown := unknown;
	result.+lines := lines;

	return result;
endfunction

/*
 * StorageSweep_BoxInfo( area_name, root_name )
 *
 * { owner serial, kind } for a known box name ("shop", "playervendor", "snoop", "pet"), or 0.
 */
function StorageSweep_BoxInfo( area_name, root_name )

	var words := SplitWords( root_name );	// splits on runs of spaces, so "Bankbox  0x.." gives 2 words
	var token := 0;
	var kind := "";

	if( area_name == SWEEP_TAMED_AREA )
		if( words.size() == 2 )
			if( words[1] == "Bankbox" )
				token := words[2];
				kind := "pet";
			endif
		endif

	elseif( words.size() == 4 )
		if( words[1] == "[Root" && words[2] == "Container]" )
			case( words[4] )
				"ShopSell":
				"ShopBuy":
				"ShopResale":
					token := words[3];
					kind := "shop";
			endcase
		elseif( words[1] == "temp" && words[2] == "storage" && words[3] == "of" )
			token := words[4];
			kind := "snoop";
		endif

	elseif( words.size() == 2 )
		case( words[2] )
			"FS":
			"PB":
			"1C":
				token := words[1];
				kind := "playervendor";
		endcase
	endif

	var serial := StorageSweep_SerialFromToken( token );
	if( !serial )
		return 0;
	endif

	return { serial, kind };
endfunction

/*
 * StorageSweep_OwnerHolds( box )
 *
 * 1 while the object on the box's serial is something that can own that kind of box.
 */
function StorageSweep_OwnerHolds( box )

	if( !box )
		return 1;	// never destroy what we can't read
	endif

	var owner := SystemFindObjectBySerial( box[1], SYSFIND_SEARCH_OFFLINE_MOBILES );
	if( !owner )
		return 0;
	endif

	case( box[2] )
		"shop":
			if( !owner.IsA( POLCLASS_NPC ) )
				return 0;
			endif
			case( owner.script )
				"merchant":
				"vanityvendor":
				"animaltrainer":
					return 1;
			endcase
			return 0;

		"playervendor":
			if( !owner.IsA( POLCLASS_NPC ) )
				return 0;
			endif
			if( GetObjProperty( owner, "master" ) )
				return 1;
			endif
			return 0;
	endcase

	return 1;
endfunction

/*
 * StorageSweep_SerialFromToken( token )
 *
 * "0x113" or "275" -> 275. Anything that does not read back as the same number gives 0, so a
 * half-readable name ("12abc") never counts as a serial.
 */
function StorageSweep_SerialFromToken( token )

	if( !token )
		return 0;
	endif

	var serial := CInt( token );
	if( serial <= 0 )
		return 0;
	endif

	if( Lower( token ) != Lower( Hex( serial ) ) )
		if( token != CStr( serial ) )
			return 0;
		endif
	endif

	return serial;
endfunction

/*
 * StorageSweep_Log( result, dry_run, who_name )
 *
 * One line per box, then the totals, in log/storagesweep.log.
 */
function StorageSweep_Log( result, dry_run, who_name )

	var verb := "removed";
	if( dry_run )
		verb := "would remove";
	endif

	var lines := result.lines;
	foreach line in lines
		LogToFile( SWEEP_LOG_FILE, verb + ": " + line, LOG_DATETIME );
	endforeach

	LogToFile( SWEEP_LOG_FILE, who_name + ": checked " + result.checked + ", kept " + result.kept + ", " + verb + " " + result.removed + ", unknown names left alone " + result.unknown, LOG_DATETIME );

	return 1;
endfunction
