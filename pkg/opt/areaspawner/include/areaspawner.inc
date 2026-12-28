use os;
use uo;
use cfgfile;
use datafile;
use util;
use vitals;
use attributes;
use basic;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/constants/propids";
include "include/constants/cfgfiles";
include "include/constants/usescriptids";	// USESCRIPTID_TRAPPED_CONTAINER - chest kind traps, matches pkg/opt/spawnpoint
include "include/constants/locations";	// DEFAULT_LOCATION_ITEM_CREATION_X/Y/Z/R - chest kind stages offsite before moving into the box, matches pkg/opt/spawnpoint's CreateSpawnPointContainer
include "include/all";	// KillMobile
include "include/attributes";	// GetStrength/GetDexterity/GetIntelligence/GetMaxHp/GetMaxStamina/GetMaxMana/SetBaseStrength/SetBaseDexterity/SetBaseIntelligence/VITALID_* - custom npc stat capture/apply
include ":attributes:npcvitals";	// SetNpcVitalOverride - custom npc max HP/Stam/Mana ceilings and HITSREGEN/MANAREGEN (2026-09-30)
include "include/npcdifficulty";	// GetSnoopDifficulty/GetStealDifficulty - snoopme/stealme are template fields now (2026-09-30)
include "include/npcrollprops";	// 2026-12-21 (review): RollTemplateCProps for the scratch npc below (RandomDiceStr comes in with include/starteqp)
include "include/starteqp";	// MakeLoot - chest kind loot rolling, matches pkg/opt/spawnpoint's CreateSpawnPointContainer
include ":spawnpoint:nospawner";	// 2026-12-24: SpawnerBarred (NoSpawner templates)
include ":areas:include/areapolicy";	// pulls in :datafile:datafile for DFOpenDataFile/DFFindElement/DFGetProp
include ":paragon:include/paragonspawn";	// 2026-12-11: ParagonSpawnRoll (a rare spawn comes up as a Copper, Silver or Gold paragon)

const AREASPAWNER_CFG				:= ":areaspawner:areagroups";
const AREASPAWNER_CHESTS_CFG			:= ":areaspawner:areachests";
// Event chest spawners get their own curated catalog, separate from the
// regular one - starts as a plain copy (see config/eventareachests.cfg) but
// is free to diverge over time (richer/rarer event-only chest types, etc.)
// without touching what regular Chest spawners offer.
const AREASPAWNER_EVENT_CHESTS_CFG		:= ":areaspawner:eventareachests";

const AREASPAWNER_ENTRY_MIN_CAP		:= 1;
const AREASPAWNER_ENTRY_MAX_CAP		:= 200;
const AREASPAWNER_BATCH_MAX_CAP		:= 50;	// 2026-12-17: most creatures one entry may bring back per timer
const AREASPAWNER_PLACEMENT_MAX_TRIES		:= 20;
const AREASPAWNER_FILL_MAX_MISSES		:= 10;	// 2026-12-23: a full fill of a line stops after this many monsters found no room
const AREASPAWNER_ROOM_TRIES			:= 15;	// 2026-12-23: the first tries want room around the spot (AreaSpawnerSpotHasRoom)
const AREASPAWNER_PLACEMENT_RETRY_DELAY	:= 100;	// ms between placement tries, keeps a bad box from hammering the shard

// A mixed-terrain box (land + water) can legitimately roll all-water on a
// given 20-try cycle by chance without meaning the entry is actually stuck -
// this is how many CONSECUTIVE full-cycle failures in a row before an entry
// pauses itself rather than retrying forever. 10 cycles * 20 tries = 200
// random samples of the box is a fair shot before assuming it's not working.
const AREASPAWNER_ENTRY_FAIL_THRESHOLD		:= 10;

const AREASPAWNER_HOME_X			:= 6338;
const AREASPAWNER_HOME_Y			:= 1581;

//const AREASPAWNER_DEBUG			:= 0;	// 1 = print debug to console, 0 = silent

// Coarse safety-net sweep interval (seconds) - not a poll loop, just a rare
// catch-all in case a kick chain died or drifted, mirroring spawnpoint's
// allspawner.src TimeBetweenAllSpawn (default there is 5 hours).
const AREASPAWNER_SAFETYNET_INTERVAL		:= 4 * 3600;

// 2026-12-17: an entry still marked refilling this many seconds after its due
// time has lost its script; the sweep only restarts those, healthy timers run on.
const AREASPAWNER_STUCK_GRACE			:= 300;

// 2026-12-10: debug helper commented out with all its calls (no longer needed); uncomment the const, this function and the calls to trace again.
//function AreaSpawnerDebug(msg)
	//if( AREASPAWNER_DEBUG )
		//Print("[areaspawner] " + msg);
	//endif
	//return 1;
//endfunction


function AreaSpawnerRealms()
	return array{ "britannia", "britannia_alt", "malas", "tokuno", "ilshenar", "termur" };
endfunction


function AreaSpawnerKinds()
	return array{ "area", "individual", "customnpc", "item", "chest" };
endfunction


// Every (kind, regular/event) combination gets its own datafile per realm, so
// e.g. wiping all Item spawns is just deleting that kind's datafiles across
// realms - it never shares storage with Area/Chest/etc. "area" keeps its
// original unsuffixed name (no "_area" suffix) so spawners already saved
// before this scheme existed - like live production data - aren't orphaned.
function AreaSpawnerKindPrefix(kind, is_event := 0)
	var base := is_event ? "eventareaspawner" : "areaspawner";
	if( kind == "area" )
		return base;
	endif
	return base+"_"+kind;
endfunction


// Derives which of AreaSpawnerKinds() a datafile prefix belongs to - "area"
// has no suffix (legacy, pre-dates the kind split) so it's the fallback; every
// other kind is "areaspawner_"+kind or "eventareaspawner_"+kind per
// AreaSpawnerKindPrefix. Used where a function only has realm/name/prefix in
// hand (e.g. areaspawnerentrytick) but needs to know which kind's placement/
// box rules apply, without a separate record field to keep in sync.
function AreaSpawnerKindFromPrefix(prefix)
	var kinds := AreaSpawnerKinds();
	foreach kind in kinds
		if( kind == "area" )
			continue;
		endif
		if( prefix == "areaspawner_"+kind || prefix == "eventareaspawner_"+kind )
			return kind;
		endif
	endforeach
	return "area";
endfunction


// True for any "eventareaspawner"/"eventareaspawner_"+kind prefix - used
// where a function only has prefix in hand but needs to pick between a
// regular-side and event-side resource (right now: which chest catalog to
// read, see AREASPAWNER_EVENT_CHESTS_CFG).
function AreaSpawnerIsEventPrefix(prefix)
	return (SubStr(prefix, 1, 5) == "event");
endfunction


// "area" and "chest" spawn across a roamed box - a degenerate (single-point)
// box for them means "never configured." "individual"/"item"/"customnpc" are
// single-XY by design (the box fields just hold that one point), so the same
// box shape is normal, not a misconfiguration.
function AreaSpawnerKindUsesBox(kind)
	return (kind == "area" || kind == "chest");
endfunction


// The last tile of each map: width and height from realm/<name>/realm.cfg, minus 1.
// 2026-12-17: Ter Mur is 1280 x 4096. It had Ilshenar's 2304 x 1600 here, so ClampBoxToRealm
// squeezed every box south of y 1600 onto the single row y = 1600.
function AreaSpawnerRealmBounds(realm)
	var bounds := struct;
	case( Lower(realm) )
		"britannia":		bounds := struct{"minx":=0,"maxx":=7167,"miny":=0,"maxy":=4095};
		"britannia_alt":	bounds := struct{"minx":=0,"maxx":=7167,"miny":=0,"maxy":=4095};
		"malas":		bounds := struct{"minx":=0,"maxx":=2559,"miny":=0,"maxy":=2047};
		"tokuno":		bounds := struct{"minx":=0,"maxx":=1447,"miny":=0,"maxy":=1447};
		"ilshenar":		bounds := struct{"minx":=0,"maxx":=2303,"miny":=0,"maxy":=1599};
		"termur":		bounds := struct{"minx":=0,"maxx":=1279,"miny":=0,"maxy":=4095};
		default:		bounds := struct{"minx":=0,"maxx":=0,"miny":=0,"maxy":=0};
	endcase
	return bounds;
endfunction


// prefix selects which datafile namespace to use - "areaspawner" (default, the
// regular GM spawner list) or "eventareaspawner" (isolated event spawners, kept
// out of the regular list so admins don't have to scroll past event content).
function GetAreaSpawnerDatafileName(realm, prefix := "areaspawner")
	return ":areaspawner:"+prefix+"_"+Lower(realm);
endfunction


function OpenAreaSpawnerDataFile(realm, create := DF_CREATE, prefix := "areaspawner")
	return DFOpenDataFile( GetAreaSpawnerDatafileName(realm, prefix), create );
endfunction


function GetAreaSpawnerNames(realm, prefix := "areaspawner")
	var df := OpenAreaSpawnerDataFile(realm, DF_NO_CREATE, prefix);
	if( !df || df == error )
		return array{};
	endif

	var names := DFGetElemNames(df);
	UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );

	if( names == error )
		return array{};
	endif

	return names;
endfunction


function NewAreaSpawnerRecord(who)
	var record := struct;
	record.+enabled	:= 0;
	record.+disabled_reason	:= "";	// set when areaspawnerentrytick auto-disables (e.g. zero-sized box), cleared on any manual Enabled toggle
	record.+allow_water	:= 0;	// 0 (default) = land-only via GetStandingHeight, ignoring each template's MoveMode - 1 = movemode-aware via GetStandingCoordinates, so a swim-capable template can land on water tiles in the box
	record.+area_label	:= "";	// cosmetic only - last area.cfg entry picked, box below is authoritative
	record.+minx		:= 0;
	record.+maxx		:= 0;
	record.+miny		:= 0;
	record.+maxy		:= 0;
	record.+entries	:= array{};
	record.+next_entry_id	:= 1;
	record.+updated_at	:= ReadGameClock();
	record.+updated_by	:= who ? who.name : "";
	return record;
endfunction


function CreateAreaSpawner(realm, name, who, prefix := "areaspawner")
	var df := OpenAreaSpawnerDataFile(realm, DF_CREATE, prefix);
	if( !df || df == error )
		return 0;
	endif

	var elem := DFFindElement(df, name, DF_NO_CREATE);
	if( elem && elem != error )
		UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
		return 0;	// already exists
	endif

	elem := DFFindElement(df, name, DF_CREATE);
	if( !elem || elem == error )
		UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
		return 0;
	endif

	elem.SetProp( "Data", NewAreaSpawnerRecord(who) );
	UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
	//AreaSpawnerDebug("created '"+name+"' ("+realm+") ["+prefix+"]"+(who ? " by "+who.name : ""));
	return 1;
endfunction


// The whole spawner is one property, so SaveAreaSpawner writes every entry at once. 2026-12-17: never
// hold a loaded record across anything that waits (a gump, a target, a Sleep - placing a creature can
// sleep too) and then save it: whatever other scripts saved in between is lost. Load again after the
// wait, and keep load + change + save inside set_critical( 1 ) so no other script runs between them.
// set_critical does not help across a wait: the engine runs other scripts while this one sleeps.
function LoadAreaSpawner(realm, name, prefix := "areaspawner")
	var df := OpenAreaSpawnerDataFile(realm, DF_NO_CREATE, prefix);
	if( !df || df == error )
		return 0;
	endif

	var elem := DFFindElement(df, name, DF_NO_CREATE);
	if( !elem || elem == error )
		UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
		return 0;
	endif

	var record := DFGetProp(elem, "Data", DF_NO_CREATE);
	UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );

	if( record == error )
		return 0;
	endif

	return record;
endfunction


function SaveAreaSpawner(realm, name, record, who, prefix := "areaspawner")
	var df := OpenAreaSpawnerDataFile(realm, DF_CREATE, prefix);
	if( !df || df == error )
		return 0;
	endif

	var elem := DFFindElement(df, name, DF_CREATE);
	if( !elem || elem == error )
		UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
		return 0;
	endif

	record.updated_at := ReadGameClock();
	if( who )
		record.updated_by := who.name;
	endif

	elem.SetProp( "Data", record );
	UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
	return 1;
endfunction


function DeleteAreaSpawnerRecord(realm, name, prefix := "areaspawner")
	var df := OpenAreaSpawnerDataFile(realm, DF_NO_CREATE, prefix);
	if( !df || df == error )
		return 0;
	endif

	df.DeleteElement(name);
	UnloadDataFile( GetAreaSpawnerDatafileName(realm, prefix) );
	return 1;
endfunction


function ClampEntryCount(value)
	value := CInt(value);
	if( value < AREASPAWNER_ENTRY_MIN_CAP )
		value := AREASPAWNER_ENTRY_MIN_CAP;
	elseif( value > AREASPAWNER_ENTRY_MAX_CAP )
		value := AREASPAWNER_ENTRY_MAX_CAP;
	endif
	return value;
endfunction


// 2026-12-17: how many creatures an entry brings back each time its timer goes
// off. Entries saved before this setting existed have no per_spawn and count as 1.
function ClampEntryBatch(value)
	value := CInt(value);
	if( value < 1 )
		value := 1;
	elseif( value > AREASPAWNER_BATCH_MAX_CAP )
		value := AREASPAWNER_BATCH_MAX_CAP;
	endif
	return value;
endfunction


// Seconds until this entry may spawn again (at least 1, for use as a Sleep).
function AreaSpawnerEntryWait(entry)
	var wait_left := CInt(entry.next_spawn_time) - ReadGameClock();
	if( wait_left < 1 )
		wait_left := 1;
	endif
	return wait_left;
endfunction


// overrides is only meaningful for source=="customnpc" - the full field set
// is NewCustomNpcOverrides()'s shape (stats/appearance/protections/etc),
// captured/edited via the Custom NPC editor and applied on top of the
// scaffold template at placement time. Every other kind leaves it an empty
// struct, unused.
function AddAreaSpawnerEntry(byref record, source, ref, min_count, max_count, frequency, overrides := 0, per_spawn := 1)
	min_count := ClampEntryCount(min_count);
	max_count := ClampEntryCount(max_count);
	if( max_count < min_count )
		max_count := min_count;
	endif

	frequency := CInt(frequency);
	if( frequency < 1 )
		frequency := 1;
	endif

	var entry := struct;
	entry.+id		:= record.next_entry_id;
	entry.+source		:= Lower(source);
	entry.+ref		:= ref;
	entry.+min		:= min_count;
	entry.+max		:= max_count;
	entry.+frequency	:= frequency;
	entry.+per_spawn	:= ClampEntryBatch(per_spawn);	// creatures per timer
	entry.+target		:= min_count + RandomInt(max_count-min_count+1);
	entry.+serials		:= array{};
	entry.+next_spawn_time	:= 0;
	entry.+last_fail_time	:= 0;
	entry.+refilling	:= 0;	// 1 while a areaspawnerentrytick chain is already in flight for this entry
	entry.+config_error	:= "";	// set by areaspawnerentrytick/FullRespawn when the problem won't fix itself by retrying (bad template, etc.)
	entry.+fail_cycles	:= 0;	// consecutive full-cycle placement failures - resets to 0 on any success
	entry.+paused_reason	:= "";	// set once fail_cycles crosses AREASPAWNER_ENTRY_FAIL_THRESHOLD - pauses just this entry, not the whole spawner
	entry.+overrides	:= overrides ? overrides : struct;	// customnpc stat overrides, see comment above

	record.entries.append(entry);
	record.next_entry_id := record.next_entry_id + 1;
	return record;
endfunction


function RemoveAreaSpawnerEntry(byref record, entry_id)
	var kept := array{};
	var current_entries := record.entries;
	foreach entry in current_entries
		if( entry.id != entry_id )
			kept.append(entry);
		endif
	endforeach
	record.entries := kept;
	return record;
endfunction


function FindAreaSpawnerEntryIndex(record, entry_id)
	var i;
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		if( record.entries[i].id == entry_id )
			return i;
		endif
	endfor
	return 0;
endfunction


function UpdateAreaSpawnerEntry(byref record, entry_id, source, ref, min_count, max_count, frequency, overrides := 0, per_spawn := 1)
	var idx := FindAreaSpawnerEntryIndex(record, entry_id);
	if( !idx )
		return record;
	endif

	min_count := ClampEntryCount(min_count);
	max_count := ClampEntryCount(max_count);
	if( max_count < min_count )
		max_count := min_count;
	endif

	frequency := CInt(frequency);
	if( frequency < 1 )
		frequency := 1;
	endif

	var entry := record.entries[idx];
	entry.source	:= Lower(source);
	entry.ref	:= ref;
	entry.min	:= min_count;
	entry.max	:= max_count;
	entry.frequency	:= frequency;
	// entries saved before 2026-12-17 don't have the field yet; ".+" fails on one that exists
	if( CInt(entry.per_spawn) > 0 )
		entry.per_spawn := ClampEntryBatch(per_spawn);
	else
		entry.+per_spawn := ClampEntryBatch(per_spawn);
	endif
	if( overrides )
		entry.overrides := overrides;
	endif
	if( entry.target < min_count )
		entry.target := min_count;
	elseif( entry.target > max_count )
		entry.target := max_count;
	endif

	// an explicit edit is the admin signaling "I changed something, try
	// again fresh" - give it a full new run at the fail threshold instead
	// of counting against whatever it had accumulated before the edit.
	// Also clears refilling - same reasoning as AreaSpawnerResetEntry-
	// Cooldowns: if a prior kick chain died mid-run and left this stuck at
	// 1, nothing else would ever recover it short of the 4-hour safety net,
	// and an explicit "I edited and saved this entry" is exactly the moment
	// a GM expects it to actually start trying again.
	entry.fail_cycles := 0;
	entry.paused_reason := "";
	entry.config_error := "";	// 2026-12-17: a fixed template kept its old error, which could switch the spawner off again
	entry.refilling := 0;
	entry.next_spawn_time := 0;	// 2026-12-17: a staff edit fills right away, then the new timer applies

	record.entries[idx] := entry;
	return record;
endfunction


// 2026-12-17: empties the list of one entry (entry_id 0 = of all entries) and returns the serials that were in
// it. Save the record before handing them to DespawnAreaSpawnerSerials: a chest reports itself gone while
// DestroyItem is still running, and must find its serial already off the list, or it starts a refill.
function TakeAreaSpawnerSerials(byref record, entry_id := 0)
	var taken := array{};
	var i;
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		if( !entry_id || record.entries[i].id == entry_id )
			var serials := record.entries[i].serials;
			foreach serial in serials
				taken.append(serial);
			endforeach
			record.entries[i].serials := array{};
		endif
	endfor
	return taken;
endfunction


function DespawnAreaSpawnerSerials(serials)
	foreach serial in serials
		var obj := SystemFindObjectBySerial(serial);
		if( obj )
			if( !AreaSpawnerItemTaken(obj) )	// 2026-12-21 (review): never out of somebody's pack
				AreaSpawnerDespawnObject(obj);
			endif
		endif
	endforeach
	return 1;
endfunction


// 2026-12-21 (review): 1 for a spawned item that somebody has picked up. Nothing reports a pickup, so the serial stayed on the list: the
// entry counted as full, and a respawn or delete destroyed the item in the player's pack. An item that is seen inside a container (or
// worn) loses its mark here and is the player's from then on, also when it is put down again. Creatures are never "taken" this way.
function AreaSpawnerItemTaken(obj)
	if( obj.isa(POLCLASS_NPC) )
		return 0;
	endif
	if( obj.container.serial )
		EraseObjProperty(obj, PROPID_MOBILE_AREASPAWNER);
		return 1;
	endif
	if( !GetObjProperty(obj, PROPID_MOBILE_AREASPAWNER) )
		return 1;
	endif
	return 0;
endfunction


// The record's minx/maxx/miny/maxy are always authoritative - whether they were
// typed in directly or filled in once via LookupAreaCfgBox() below, there's no
// ongoing "cfg vs coords" distinction to resolve at tick time.
// 2026-12-10: dropped the unused 'realm' param (ClampBoxToRealm does the realm work)
function ResolveAreaSpawnerBox(record)
	var box := struct;
	box.+minx := CInt(record.minx);
	box.+maxx := CInt(record.maxx);
	box.+miny := CInt(record.miny);
	box.+maxy := CInt(record.maxy);
	box.+skip := record.skip ? record.skip : array{};	// 2026-12-18: boxes inside it where nothing is placed (spawn plans' Skip lines)
	return box;
endfunction


// 2026-12-18: a random spot in the box that lies in none of its Skip boxes (a sealed pocket nobody can walk into, say).
// After 30 rolls in a box that is nearly all skipped it gives up and returns the last roll.
function AreaSpawnerRollSpot(box)
	var spot := struct{ x := 0, y := 0 };
	var skips := box.skip;
	var tries := 0;
	while( tries < 30 )
		tries := tries + 1;
		spot.x := box.minx + RandomInt(box.maxx - box.minx + 1);
		spot.y := box.miny + RandomInt(box.maxy - box.miny + 1);
		var inside := 0;
		if( skips )
			foreach skip in skips
				if( spot.x >= CInt(skip[1]) && spot.x <= CInt(skip[2]) && spot.y >= CInt(skip[3]) && spot.y <= CInt(skip[4]) )
					inside := 1;
					break;
				endif
			endforeach
		endif
		if( !inside )
			return spot;
		endif
	endwhile
	return spot;
endfunction


// 2026-12-23: 1 when at least four of the eight tiles around a spot can be stood on at about its height. A monster put into
// a slit inside a cave wall can never be killed and keeps its place in the count for good (one in seven in the Ogre Cave).
function AreaSpawnerSpotHasRoom(realm, x, y, z)
	var room := 0;
	var dx;
	var dy;
	for( dx := -1; dx <= 1; dx := dx + 1 )
		for( dy := -1; dy <= 1; dy := dy + 1 )
			if( dx != 0 || dy != 0 )
				// gives the lowest place to stand at or above the height asked for
				var beside := GetStandingHeight(x + dx, y + dy, z - 12, realm);
				if( beside )
					if( beside.z <= z + 12 )
						room := room + 1;
					endif
				endif
			endif
		endfor
	endfor
	return room >= 4;
endfunction


// One-time lookup used by the "Pick Area" gump flow to fill minx/maxx/miny/maxy
// from a chosen areas.cfg entry. Returns 0 if the realm/id can't be resolved.
function LookupAreaCfgBox(realm, area_id)
	var lines := GetRealmAreaLines(realm);
	if( lines == error )
		return 0;
	endif

	foreach line in lines
		var info := ParseAreaLine(line);
		if( info == error )
			continue;
		endif

		if( Lower(info.area_id) == Lower(area_id) )
			var box := struct;
			box.+minx := info.min_x;
			box.+maxx := info.max_x;
			box.+miny := info.min_y;
			box.+maxy := info.max_y;
			box.+label := info.name;
			return box;
		endif
	endforeach

	return 0;
endfunction


function ClampBoxToRealm(realm, box)
	var bounds := AreaSpawnerRealmBounds(realm);
	var clamped := struct;
	clamped.+minx := box.minx;
	clamped.+maxx := box.maxx;
	clamped.+miny := box.miny;
	clamped.+maxy := box.maxy;
	clamped.+skip := box.skip ? box.skip : array{};

	if( clamped.minx < bounds.minx )
		clamped.minx := bounds.minx;
	endif
	if( clamped.maxx > bounds.maxx )
		clamped.maxx := bounds.maxx;
	endif
	if( clamped.miny < bounds.miny )
		clamped.miny := bounds.miny;
	endif
	if( clamped.maxy > bounds.maxy )
		clamped.maxy := bounds.maxy;
	endif
	if( clamped.minx > clamped.maxx )
		clamped.minx := clamped.maxx;
	endif
	if( clamped.miny > clamped.maxy )
		clamped.miny := clamped.maxy;
	endif

	return clamped;
endfunction


function AreaSpawnerPopulationSummary(record)
	var alive := 0;
	var target_sum := 0;
	var entries := record.entries;
	foreach entry in entries
		alive := alive + entry.serials.size();
		target_sum := target_sum + entry.target;
	endforeach
	return CStr(alive)+"/"+CStr(target_sum);
endfunction


// A paused entry doesn't disable the whole record (see AREASPAWNER_ENTRY_FAIL_
// THRESHOLD), so it needs its own visibility path - this is that path, used
// by both the list gump and the staff login/`.areaspawnerauto` notice. Only
// reports the first one found; if more than one entry is paused, the admin
// sees the rest by opening Entries.
function AreaSpawnerFindPausedReason(record)
	var entries := record.entries;
	foreach entry in entries
		if( entry.paused_reason )
			return "entry #"+CStr(entry.id)+" ("+entry.source+":"+CStr(entry.ref)+") - "+entry.paused_reason;
		endif
	endforeach
	return "";
endfunction


// prefix picks which chest catalog a "chestgroup" entry resolves against
// (regular vs event, see AREASPAWNER_EVENT_CHESTS_CFG) - unused for every
// other source, default keeps existing regular-side callers unchanged.
function ResolveAreaSpawnerTemplate(entry, prefix := "areaspawner")
	if( entry.source == "group" )
		var cfg := ReadConfigFile(AREASPAWNER_CFG);
		if( !cfg )
			return 0;
		endif

		var elem := cfg[CInt(entry.ref)];
		if( !elem )
			return 0;
		endif

		var possibles := GetConfigStringArray(elem, "spawn");
		if( !possibles || !possibles.size() )
			return 0;
		endif

		return possibles[RandomInt(possibles.size())+1];
	endif

	// Chest kind entries reference a curated areachests.cfg id (same shape as
	// "group" above, just a different cfg/key) instead of a raw item template -
	// keeps chest spawns limited to the curated, known-good container list
	// instead of any arbitrary itemdesc entry. Event-side spawners read from
	// their own separate catalog.
	if( entry.source == "chestgroup" )
		var chestcfgname := AreaSpawnerIsEventPrefix(prefix) ? AREASPAWNER_EVENT_CHESTS_CFG : AREASPAWNER_CHESTS_CFG;
		var chestcfg := ReadConfigFile(chestcfgname);
		if( !chestcfg )
			return 0;
		endif

		var chestelem := chestcfg[CInt(entry.ref)];
		if( !chestelem )
			return 0;
		endif

		var chestpossibles := GetConfigStringArray(chestelem, "item");
		if( !chestpossibles || !chestpossibles.size() )
			return 0;
		endif

		return chestpossibles[RandomInt(chestpossibles.size())+1];
	endif

	return CStr(entry.ref);
endfunction


// Only meaningful for npc/group sources - PROPID_GLOBAL_SPAWNPOINTS_FORBIDDEN_
// TEMPLATES is spawnpoint's forbidden NPC template list, keyed by npc template
// name. Checking it against an item/chest template would just be a coincidental
// name collision, never an intentional exclusion, so item/chestgroup sources
// skip this entirely (see PlaceAreaSpawnerBatch).
function IsAreaSpawnerTemplateForbidden(template)
	if( SpawnerBarred(template) )	// 2026-12-24
		return 1;
	endif
	var forbidden := GetGlobalProperty( PROPID_GLOBAL_SPAWNPOINTS_FORBIDDEN_TEMPLATES );
	if( !forbidden )
		return 0;
	endif
	return (Lower(template) in forbidden);
endfunction


// Resolves a template string to an itemdesc objtype - Cint() first (a numeric
// objtype typed directly), falling back to GetObjtypeByName() (a template
// name), same idiom pkg/opt/spawnpoint's IsValidTemplate() Container branch
// uses since this repo has no dedicated FindItemDesc/ItemDescExists helper.
// Returns 0 if neither resolves, or no itemdesc entry exists for the result.
function ResolveItemDescObjtype(template)
	var objtype := Cint(template);
	if( !objtype )
		objtype := GetObjtypeByName(CStr(template));
	endif
	if( !objtype )
		return 0;
	endif

	var cfg := ReadConfigFile(CFGFILE_ITEMS_ALL);
	if( !cfg || !cfg[objtype] )
		return 0;
	endif

	return objtype;
endfunction


function TagAreaSpawnerObject(obj, realm, name, entry_id, prefix := "areaspawner")
	var info := struct;
	info.+name	:= name;
	info.+realm	:= realm;
	info.+entry_id	:= entry_id;
	info.+prefix	:= prefix;
	SetObjProperty( obj, PROPID_MOBILE_AREASPAWNER, info );
	SetObjProperty( obj, PROPID_MOBILE_SELF_SERIAL, obj.serial );
	return 1;
endfunction


// obj can be an NPC (area/individual/customnpc entries) or an item (item/
// chest entries) - despawn means different engine calls for each, so this is
// the one place that has to know both, instead of every call site branching.
function AreaSpawnerDespawnObject(obj)
	if( obj.isa(POLCLASS_NPC) )
		KillMobile(obj, 1);
	else
		DestroyItem(obj);
	endif
	return 1;
endfunction


// Creates the critter once, then retries placement inside the box with a small
// delay between attempts so a bad box (mostly water, packed city) can't hammer
// the shard with an unthrottled retry loop.
//
// CreateNpcFromTemplate's home x/y/realm here are just a scratch staging spot -
// the critter gets relocated to the real target realm/box below via
// MoveObjectToLocation. AREASPAWNER_HOME_X/Y are britannia_alt coordinates
// (same convention as pkg/opt/spawnpoint/checkpoint.src), so the creation realm
// must always be "britannia_alt" regardless of which realm this spawner targets
// - passing the target realm here made creation fail outright for any realm
// whose map is smaller than britannia_alt (e.g. tokuno).
// Returns struct{critter, config_error}. config_error is only ever set for
// a problem that will NEVER resolve itself by retrying (right now: a
// template name that doesn't exist) - callers use that to auto-disable the
// spawner instead of hammering the same failure every tick forever. A plain
// "couldn't find room" (critter=0, config_error="") is treated as transient.
//
// allow_water gates which placement check runs (this is the record's
// allow_water toggle, not per-template) - default 0 uses plain GetWorldHeight/
// GetStandingHeight (land-only, ignores the template's MoveMode entirely, same
// as spawnpoint), so a mixed-terrain box never accidentally drops something in
// open water just because the template happens to be swim-capable. Only when
// an admin explicitly opts a spawner in via allow_water=1 does this switch to
// GetStandingCoordinates(...,critter.movemode,...), which is movemode-aware
// and can land a swim-capable template on water tiles.
function TryPlaceAreaSpawnerCritter(realm, box, template, allow_water := 0)
	var critter := CreateNpcFromTemplate( template, AREASPAWNER_HOME_X, AREASPAWNER_HOME_Y, 0, 0, "britannia_alt" );
	if( !critter )
		//AreaSpawnerDebug("CreateNpcFromTemplate FAILED for template '"+template+"' - bad/missing npc template?");
		return struct{ critter := 0, config_error := "npc template '"+template+"' does not exist" };
	endif
	critter.hidden := 1;
	// 2026-12-23: peasants, nobles and the like jail themselves outside a town (InitTownBounds, include/anchors): they wait until
	// they stand in the box, and may then live there whatever kind of region it is.
	SetObjProperty( critter, "#AreaPlacing", 1 );
	if( GetObjProperty( critter, "Type" ) == "Townsfolk" )
		SetObjProperty( critter, "AreaTownsfolk", 1 );
	endif

	var tries := 0;
	var placed := 0;
	var x;
	var y;

	// breaks down *why* attempts failed, since "placement FAILED" alone
	// doesn't say whether it's void/blocked or just rejected by the final
	// move - GetStandingCoordinates(...,critter.movemode,...) is movemode-
	// aware (unlike the old GetStandingHeight land-only check), so a
	// swim-capable template's water tiles come back as valid candidates now.
	var fail_no_standing := 0;
	var fail_multi := 0;
	var fail_moveobject := 0;

	while( tries < AREASPAWNER_PLACEMENT_MAX_TRIES && !placed )
		tries := tries + 1;
		var rolled := AreaSpawnerRollSpot(box);	// 2026-12-18: re-rolls a spot that falls in one of the box's Skip boxes
		x := rolled.x;
		y := rolled.y;

		if( allow_water )
			// radius 0 = just this exact tile, tested against this template's
			// own MoveMode (e.g. "LS" for a walrus) instead of assuming land-only
			var candidates := GetStandingCoordinates(x, y, 0, -128, 127, realm, critter.movemode, 0);
			if( candidates && candidates.size() )
				var spot := candidates[1];
				// GetStandingCoordinates doesn't filter out house/boat footprints
				// on its own (pkg/multis/house/walkOn.src needs its own separate
				// ban-tile filter on top of it for the same reason) - so still
				// cross-check .multi here, same guard the land-only path has,
				// just applied to the movemode-valid spot
				var standing := GetStandingHeight(spot.x, spot.y, spot.z, realm);
				if( standing && standing.multi )
					fail_multi := fail_multi + 1;
				elseif( MoveObjectToLocation( critter, spot.x, spot.y, spot.z, realm, MOVEOBJECT_FORCELOCATION ) )
					placed := 1;
					x := spot.x;
					y := spot.y;
				else
					fail_moveobject := fail_moveobject + 1;
				endif
			else
				fail_no_standing := fail_no_standing + 1;
			endif
		else
			// land-only, same check spawnpoint uses - never lands anything on
			// open water regardless of what the template's MoveMode allows
			var z := CInt( GetWorldHeight(x, y, realm) );
			var standing := GetStandingHeight(x, y, z, realm);
			if( !standing )
				fail_no_standing := fail_no_standing + 1;
			elseif( standing.multi )
				fail_multi := fail_multi + 1;
			elseif( tries <= AREASPAWNER_ROOM_TRIES && !AreaSpawnerSpotHasRoom(realm, x, y, z) )
				fail_no_standing := fail_no_standing + 1;	// 2026-12-23: a slit in a wall; the last tries take any spot, for tiny boxes
			elseif( MoveObjectToLocation( critter, x, y, z, realm, MOVEOBJECT_FORCELOCATION ) )
				placed := 1;
			else
				fail_moveobject := fail_moveobject + 1;
			endif
		endif

		if( !placed )
			SleepMs(AREASPAWNER_PLACEMENT_RETRY_DELAY);
		endif
	endwhile

	if( !placed )
		//AreaSpawnerDebug("placement FAILED for template '"+template+"' after "+CStr(tries)+" tries, realm="+realm+" - MoveMode='"+CStr(critter.movemode)+"', allow_water="+CStr(allow_water)+", no_standing="+CStr(fail_no_standing)+" multi_blocked="+CStr(fail_multi)+" moveobject_rejected="+CStr(fail_moveobject));
		KillMobile(critter, 1);
		return struct{ critter := 0, config_error := "" };
	endif

	//AreaSpawnerDebug("placed '"+template+"' at "+CStr(x)+","+CStr(y)+" ("+realm+") after "+CStr(tries)+" tries");
	// 2026-12-11 (paragons): an npc / group spawn rolls for a paragon layer once it stands in the box. The custom
	// NPC path (TryPlaceAreaSpawnerCustomNpc) never rolls; the layer itself is applied by :paragon:makeparagon.
	ParagonSpawnRoll( critter );
	EraseObjProperty( critter, "#AreaPlacing" );
	RestartScript(critter);
	critter.hidden := 0;
	return struct{ critter := critter, config_error := "" };
endfunction


// Item/chest analog of TryPlaceAreaSpawnerCritter - same retry-with-delay
// shape, but items never swim, so this always uses the land-only check
// regardless of the spawner's allow_water toggle (that toggle only means
// anything for a template with a MoveMode, which items don't have). Returns
// struct{item, config_error}, same contract as the critter version.
function TryPlaceAreaSpawnerItem(realm, box, template)
	var objtype := ResolveItemDescObjtype(template);
	if( !objtype )
		//AreaSpawnerDebug("item template '"+template+"' does not resolve to a known itemdesc entry");
		return struct{ item := 0, config_error := "item template '"+template+"' does not exist" };
	endif

	var tries := 0;
	var placed := 0;
	var x;
	var y;
	var z;
	var item := 0;

	while( tries < AREASPAWNER_PLACEMENT_MAX_TRIES && !placed )
		tries := tries + 1;
		var rolled := AreaSpawnerRollSpot(box);	// 2026-12-18: re-rolls a spot that falls in one of the box's Skip boxes
		x := rolled.x;
		y := rolled.y;
		z := CInt( GetWorldHeight(x, y, realm) );

		var standing := GetStandingHeight(x, y, z, realm);
		if( standing && !standing.multi )
			item := CreateItemAtLocation(x, y, z, objtype, 1, realm);
			if( item )
				placed := 1;
			endif
		endif

		if( !placed )
			SleepMs(AREASPAWNER_PLACEMENT_RETRY_DELAY);
		endif
	endwhile

	if( !placed )
		//AreaSpawnerDebug("item placement FAILED for template '"+template+"' after "+CStr(tries)+" tries, realm="+realm);
		return struct{ item := 0, config_error := "" };
	endif

	//AreaSpawnerDebug("placed item '"+template+"' at "+CStr(x)+","+CStr(y)+" ("+realm+") after "+CStr(tries)+" tries");
	return struct{ item := item, config_error := "" };
endfunction


// Chest kind's placement - a chest isn't just a plain container like
// TryPlaceAreaSpawnerItem places: it needs rolled loot, a lock difficulty,
// and a trap. This ports pkg/opt/spawnpoint's CreateSpawnPointContainer
// (checkpoint.src) almost verbatim, including staging: the chest is created
// hidden at DEFAULT_LOCATION_ITEM_CREATION_X/Y/Z/R (same offsite spot
// dressme.src/playermerchant.src etc. use for scratch creation) and fully
// loaded with loot/lock/trap there, BEFORE it ever appears in the box - so
// there's no window where a real, findable chest sits unlocked/untrapped/
// empty. Only once it's fully set up does it get moved to its real spot.
// template resolves the CHEST'S GRAPHIC only (which physical chest shape to
// use, from the curated areachests.cfg) - the loot inside is independent of
// which graphic was picked, exactly like spawnpoint (a "Container"
// spawnpoint's pt_data[2] objtype vs its separate pt_data[5]==300 loot-roll
// gate).
function TryPlaceAreaSpawnerChest(realm, box, template)
	var objtype := ResolveItemDescObjtype(template);
	if( !objtype )
		//AreaSpawnerDebug("chest template '"+template+"' does not resolve to a known itemdesc entry");
		return struct{ item := 0, config_error := "chest template '"+template+"' does not exist" };
	endif

	var chest := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, objtype, 1, DEFAULT_LOCATION_ITEM_CREATION_R );
	if( !chest )
		//AreaSpawnerDebug("CreateItemAtLocation FAILED for chest template '"+template+"' - bad/missing item template?");
		return struct{ item := 0, config_error := "chest template '"+template+"' does not exist" };
	endif
	if( !chest.IsA(POLCLASS_CONTAINER) )
		// a curated areachests.cfg entry should never hit this - guards
		// against a bad hand-edit to that file
		//AreaSpawnerDebug("chest template '"+template+"' resolved to objtype "+CStr(objtype)+" but is not a container");
		DestroyItem(chest);
		return struct{ item := 0, config_error := "chest template '"+template+"' is not a container" };
	endif
	chest.hidden := 1;

	SetObjProperty( chest, PROPID_CHEST_SPAWNPOINT_CHEST, 1 );

	// Weighted loot group roll (301-307) out of 1000, same distribution as
	// checkpoint.src: 307:2% 306:10% 305:12% 304:15% 303:18% 302:21% 301:22%
	var roll := RandomInt(1000);
	var lootgroup;
	if( roll < 20 )
		lootgroup := 307;
	elseif( roll < 120 )
		lootgroup := 306;
	elseif( roll < 240 )
		lootgroup := 305;
	elseif( roll < 390 )
		lootgroup := 304;
	elseif( roll < 570 )
		lootgroup := 303;
	elseif( roll < 780 )
		lootgroup := 302;
	else
		lootgroup := 301;
	endif

	var magic_chance;
	var magic_level;
	var lock_difficulty;
	if( lootgroup == 307 )
		magic_level  := 10;
		magic_chance := 80 + RandomInt(20);	// 80-99
		lock_difficulty := 140 + RandomInt(11);	// 140-150
	elseif( lootgroup == 306 )
		magic_level  := 9;
		magic_chance := 70 + RandomInt(30);	// 70-99
		lock_difficulty := 120 + RandomInt(21);	// 120-140
	else
		magic_level  := 1 + RandomInt(9);	// 1-9
		magic_chance := 30 + RandomInt(70);	// 30-99
		lock_difficulty := 50 + RandomInt(71);	// 50-120
	endif

	MakeLoot( chest, lootgroup, magic_chance, magic_level );

	chest.locked := 1;
	SetObjProperty( chest, PROPID_CHEST_SPAWNPOINT_LOCK_DIFFICULTY, lock_difficulty );
	SetObjProperty( chest, PROPID_CHEST_TRAP_TYPE, RandomInt(3)+1 );
	SetObjProperty( chest, PROPID_CHEST_TRAP_STRENGTH, CInt(magic_level + 1) );
	SetObjProperty( chest, PROPID_CHEST_TRAPPED_BY, "AreaSpawner" );
	chest.usescript := USESCRIPTID_TRAPPED_CONTAINER;

	var tries := 0;
	var placed := 0;
	var x;
	var y;
	var z;
	chest.movable := 1;

	while( tries < AREASPAWNER_PLACEMENT_MAX_TRIES && !placed )
		tries := tries + 1;
		var rolled := AreaSpawnerRollSpot(box);	// 2026-12-18: re-rolls a spot that falls in one of the box's Skip boxes
		x := rolled.x;
		y := rolled.y;
		z := CInt( GetWorldHeight(x, y, realm) );

		var standing := GetStandingHeight(x, y, z, realm);
		if( standing && !standing.multi )
			// Unlike NPCs/plain items, a chest can't tolerate landing on top
			// of another container - two lootable chests stacked on one tile
			// is confusing and lets a player miss/loot the wrong one. Reject
			// the tile (regardless of exact z) if any container is already
			// sitting there and just retry like any other bad placement.
			var tile_occupied := 0;
			foreach existing in ListItemsNearLocation(x, y, LIST_IGNORE_Z, 0, realm)
				if( existing.IsA(POLCLASS_CONTAINER) )
					tile_occupied := 1;
					break;
				endif
			endforeach

			if( !tile_occupied )
				if( MoveObjectToLocation( chest, x, y, z, realm, MOVEOBJECT_FORCELOCATION ) )
					placed := 1;
				endif
			endif
		endif

		if( !placed )
			SleepMs(AREASPAWNER_PLACEMENT_RETRY_DELAY);
		endif
	endwhile

	if( !placed )
		//AreaSpawnerDebug("chest placement FAILED for template '"+template+"' after "+CStr(tries)+" tries, realm="+realm);
		DestroyItem(chest);
		return struct{ item := 0, config_error := "" };
	endif

	chest.movable := 0;
	chest.hidden := 0;

	//AreaSpawnerDebug("placed chest '"+template+"' (lootgroup "+CStr(lootgroup)+", lock "+CStr(lock_difficulty)+") at "+CStr(x)+","+CStr(y)+" ("+realm+") after "+CStr(tries)+" tries");
	return struct{ item := chest, config_error := "" };
endfunction


// Canonical shape of a Custom NPC entry's overrides struct - both
// GetNpcTemplateBaseStats (below) and ShowCustomNpcEntryEditor's "New Custom
// NPC" default must produce a struct with exactly this field set, since
// Load Template replaces the whole struct wholesale (ov := basestats) rather
// than merging field-by-field. Every field follows the same "0/blank means
// not overridden, scaffold template's own value wins" convention already
// established for str/dex/intel/etc - EXCEPT gender, which has no unset
// state worth protecting (see TryPlaceAreaSpawnerCustomNpc's apply block).
function NewCustomNpcOverrides()
	return struct{
		name := "",
		str := 0, dex := 0, intel := 0,
		hits := 0, stam := 0, mana := 0,
		hpregen := 0, manaregen := 0,
		regenunits := "ppm",	// 2026-09-30: hpregen/manaregen are points per minute; a saved definition without this marker holds the old BaseHpRegen unit
		color := 0, truecolor := 0,
		objtype := 0,
		gender := 0,
		lesserboss := 0, boss := 0, superboss := 0,
		runspeed := 0, movespeed := "",
		snoopme := 0, stealme := 0, looter := 0,
		slaytype := "",
		fireprot := 0, waterprot := 0, airprot := 0, earthprot := 0, holyprot := 0, necroprot := 0, physicalprot := 0,
		permpoisonimmunity := 0, permmagicimmunity := 0, freeaction := 0, permmr := 0
	};
endfunction

// 2026-09-30: hpregen/manaregen changed unit (old BaseHpRegen number -> points per minute,
// x12/100). A definition saved before that carries no regenunits marker; convert it once at
// every read boundary (the spawn path and the editor both call this), and stamp the marker so
// the next save persists the new unit.
function NormalizeCustomNpcOverrides( ov )
	if( !ov || ov.regenunits == "ppm" )
		return ov;
	endif
	ov.hpregen := Cint( CInt(ov.hpregen) * 12 / 100 );
	ov.manaregen := Cint( CInt(ov.manaregen) * 12 / 100 );
	ov.+regenunits := "ppm";
	return ov;
endfunction

// x100 value from GetNpcVitalSetting (-1 = the template has no such field) -> points for the
// editor: 0 when absent, a Double when fractional (250 -> 2.5), an Integer otherwise.
function RegenPointsFromSetting( setting )
	if( setting < 0 )
		return 0;
	endif
	if( setting % 100 )
		return CDbl( setting ) / 100;
	endif
	return setting / 100;
endfunction


// The full set of NPC "Type" CProp values this shard's combat system
// actually checks for slayer-weapon bonus damage - see
// pkg/systems/combat/include/hitscriptinc.inc's GetSlayMultiplier, whose
// RandomInt(16) case statement for SlayType "WhoKnows" is the single place
// in the codebase that enumerates them (npcdesc.cfg's own header comment
// documents the same list by hand, which is what actually drifts - this
// mirrors the combat script instead, plus "Human", which GetSlayMultiplier
// checks for separately since it means "not an npctemplate" rather than a
// Type CProp match, but which npcdesc.cfg entries do still assign npcs
// directly (e.g. the "beckon" fairy template)). There's no runtime API to
// enumerate a case statement's literals, so this has to be hand-kept in sync
// with that one function - nowhere else.
function AreaSpawnerSlayTypes()
	return array{
		"Slime", "Ratkin", "Plant", "Animal", "Beholder", "Orc", "Broodkin",	// 2026-12-15: Broodkin = Terathan + Ophidian
		"Animated", "Gargoyle", "Troll", "Giantkin", "Elemental",
		"Undead", "Daemon", "Dragonkin", "Human",
		"Townsfolk"	// 2026-10-25: town NPC templates' Type since the ZH2.5 1.1.5 port (no slayer matches it)
	};
endfunction


// Reads a template's base stats by instantiating a scratch NPC (hidden, at
// the same staging spot placement uses) and reading its live values back -
// same approach pkg/opt/spawnpoint's customnpc.inc uses to capture a live
// NPC's stats, and more reliable than trying to parse STR/DEX/INT/Hits/etc.
// out of npcdesc.cfg directly (CProp overrides, ranges, script-computed
// values, etc. make that fragile). Returns 0 if the template doesn't exist.
// Read-only lookup of a template's loot-roll fields straight from
// npcdesc.cfg - same 3 fields pkg/opt/spawnpoint/include/customnpc.inc's
// CustomNPCGump reads for the same purpose (informational display next to
// the template picker, not a capturable/override stat like Appearance/
// Stats/Prots). Returns 0 if the template doesn't exist in npcdesc.cfg.
function AreaSpawnerNpcLootInfo(template)
	var elem := NpcDescElem( template );
	if( !elem )
		return 0;
	endif

	var info := struct;
	info.+lootgroup	:= GetConfigInt(elem, "lootgroup");
	info.+miclevel	:= GetConfigString(elem, "MagicItemLevel");	// 2026-12-05: text, so a range shows as "8-9"
	info.+micchance	:= GetConfigString(elem, "MagicItemChance");
	return info;
endfunction


// This is the "copy stats from a template" half of the Custom NPC kind - the
// GM then edits the returned struct's fields before it's saved as an entry's
// overrides.
function GetNpcTemplateBaseStats(template)
	if( SpawnerBarred(template) )	// 2026-12-24
		return 0;
	endif
	var scratch := CreateNpcFromTemplate( template, AREASPAWNER_HOME_X, AREASPAWNER_HOME_Y, 0, 0, "britannia_alt" );
	if( !scratch )
		return 0;
	endif
	scratch.hidden := 1;
	// 2026-12-21 (review): its AI has not rolled the dice-string CProps yet (protections, tamableAt, provoke, snoopme...):
	// CInt("1d16+29") is 1, which then beat the template field. Roll them here, as ai/setup/modsetup.inc would.
	RollTemplateCProps( scratch );

	// CreateNpcFromTemplate runs the scratch npc's normal AI startup just
	// like any other spawn, so every CProp npcdesc.cfg sets on this template
	// (the *Protection fields, Type, etc.) is already sitting on this live
	// instance as an ObjProperty - straight GetObjProperty reads, same as
	// pkg/opt/spawnpoint/include/customnpc.inc and scripts/ai/setup/modsetup.inc
	// both already rely on for a live npc. Regen and snoop/steal are template
	// FIELDS since 2026-09-30 and go through their helpers.
	var stats := NewCustomNpcOverrides();
	stats.name	:= scratch.name;
	stats.str	:= GetStrength(scratch);
	stats.dex	:= GetDexterity(scratch);
	stats.intel	:= GetIntelligence(scratch);
	stats.hits	:= GetMaxHp(scratch);
	stats.stam	:= GetMaxStamina(scratch);
	stats.mana	:= GetMaxMana(scratch);
	stats.hpregen	:= RegenPointsFromSetting( GetNpcVitalSetting(scratch, "HITSREGEN") );	// 2026-09-30: template field, points per minute
	stats.manaregen	:= RegenPointsFromSetting( GetNpcVitalSetting(scratch, "MANAREGEN") );
	stats.color	:= scratch.color;
	stats.truecolor	:= CInt(scratch.TrueColor);
	stats.objtype	:= scratch.graphic;
	stats.gender	:= CInt(scratch.gender);
	stats.lesserboss	:= GetObjProperty(scratch, "LesserBoss") ? 1 : 0;
	stats.boss		:= GetObjProperty(scratch, "Boss") ? 1 : 0;
	stats.superboss		:= GetObjProperty(scratch, "SuperBoss") ? 1 : 0;
	stats.runspeed	:= scratch.run_speed;
	// 2026-09-30: MoveSpeed is a word (Fastest/Fast/Normal/Slow/Slowest): an instance override if one
	// is set, else the template's MoveSpeed field, else blank (= Dex-based default).
	stats.movespeed	:= CStr(GetObjProperty(scratch, "MoveSpeed"));
	if( !stats.movespeed )
		stats.movespeed := CStr(GetConfigString( NpcDescElem( scratch.npctemplate ), "MoveSpeed" ));
	endif
	stats.snoopme	:= GetSnoopDifficulty(scratch);	// 2026-09-30: template field (instance override first)
	stats.stealme	:= GetStealDifficulty(scratch);
	stats.looter	:= GetObjProperty(scratch, "Looter") ? 1 : 0;
	stats.slaytype	:= GetObjProperty(scratch, "Type") ? GetObjProperty(scratch, "Type") : "";
	stats.fireprot		:= CInt(GetObjProperty(scratch, "FireProtection"));
	stats.waterprot		:= CInt(GetObjProperty(scratch, "WaterProtection"));
	stats.airprot		:= CInt(GetObjProperty(scratch, "AirProtection"));
	stats.earthprot		:= CInt(GetObjProperty(scratch, "EarthProtection"));
	stats.holyprot		:= CInt(GetObjProperty(scratch, "HolyProtection"));
	stats.necroprot		:= CInt(GetObjProperty(scratch, "NecroProtection"));
	stats.physicalprot	:= CInt(GetObjProperty(scratch, "PhysicalProtection"));
	stats.permpoisonimmunity	:= CInt(GetObjProperty(scratch, "PermPoisonImmunity"));
	stats.permmagicimmunity	:= CInt(GetObjProperty(scratch, "PermMagicImmunity"));
	stats.freeaction		:= GetObjProperty(scratch, "FreeAction") ? 1 : 0;
	stats.permmr			:= CInt(GetObjProperty(scratch, "Permmr"));

	KillMobile(scratch, 1);
	return stats;
endfunction


// Custom NPC kind's placement - same retry-with-delay shape as
// TryPlaceAreaSpawnerCritter, but stamps the entry's captured/edited stat
// overrides onto the fresh scaffold critter right after creation, before any
// placement attempt - so if placement ultimately fails, the already-
// customized critter still gets cleaned up the normal way. overrides missing
// a field (an old entry saved before some field existed) just leaves that
// stat at the scaffold template's own default via the 0-check per field.
function TryPlaceAreaSpawnerCustomNpc(realm, box, template, overrides, allow_water := 0)
	var critter := CreateNpcFromTemplate( template, AREASPAWNER_HOME_X, AREASPAWNER_HOME_Y, 0, 0, "britannia_alt" );
	if( !critter )
		//AreaSpawnerDebug("CreateNpcFromTemplate FAILED for custom npc scaffold '"+template+"' - bad/missing npc template?");
		return struct{ critter := 0, config_error := "npc template '"+template+"' does not exist" };
	endif
	critter.hidden := 1;

	overrides := NormalizeCustomNpcOverrides( overrides );	// 2026-09-30: old-unit regen values from pre-change saves
	if( overrides )
		if( overrides.name )
			critter.name := overrides.name;
			SetObjProperty(critter, "NameOptionDone", 1);	// 2026-12-15: no random title over a name staff chose (nameoption.inc)
		endif
		if( overrides.str )
			SetBaseStrength(critter, Cint(overrides.str));
		endif
		if( overrides.dex )
			SetBaseDexterity(critter, Cint(overrides.dex));
		endif
		if( overrides.intel )
			SetBaseIntelligence(critter, Cint(overrides.intel));
		endif
		// Max HP/Stam/Mana overrides go through the vitals port's per-instance
		// override API (pkg/systems/attributes/include/npcvitals.inc): it writes the
		// "RolledNpcVitals" entry the MaximumFunction hook reads before the template's
		// HITS/MANA/STAM field, in the engine's x100 scale, and recalcs. SetHp/
		// SetStamina/SetMana then fill the current value up to the new ceiling.
		// (2026-09-30: replaced the retired CustomHitsLevel/CustomStaminaLevel/
		// CustomManaLevel CProps.)
		if( overrides.hits )
			SetNpcVitalOverride(critter, "HITS", Cint(overrides.hits));
			SetHp(critter, Cint(overrides.hits));
		endif
		if( overrides.stam )
			SetNpcVitalOverride(critter, "STAM", Cint(overrides.stam));
			SetStamina(critter, Cint(overrides.stam));
		endif
		if( overrides.mana )
			SetNpcVitalOverride(critter, "MANA", Cint(overrides.mana));
			SetMana(critter, Cint(overrides.mana));
		endif
		if( overrides.color )
			critter.color := Cint(overrides.color);
		endif
		if( overrides.truecolor )
			critter.TrueColor := Cint(overrides.truecolor);
		endif
		if( overrides.objtype )
			critter.graphic := Cint(overrides.objtype);
			critter.trueobjtype := Cint(overrides.objtype);
		endif
		// No 0-skip here - unlike everything else, 0 (male) is exactly as
		// valid an explicit choice as 1 (female), and GetNpcTemplateBaseStats
		// always seeds this from the real scratch npc on Load, so this is
		// just "whatever Appearance last showed", never a stale/missing value
		critter.gender := Cint(overrides.gender);
		if( overrides.lesserboss )
			SetObjProperty(critter, "LesserBoss", 1);
		endif
		if( overrides.boss )
			SetObjProperty(critter, "Boss", 1);
		endif
		if( overrides.superboss )
			SetObjProperty(critter, "SuperBoss", 1);
		endif
		if( overrides.runspeed )
			critter.run_speed := Cint(overrides.runspeed);
		endif
		if( overrides.movespeed )
			SetObjProperty(critter, "MoveSpeed", CStr(overrides.movespeed));	// 2026-09-30: a word, not a number
		endif
		if( overrides.snoopme )
			SetObjProperty(critter, "snoopme", Cint(overrides.snoopme));
		endif
		if( overrides.stealme )
			SetObjProperty(critter, "stealme", Cint(overrides.stealme));
		endif
		if( overrides.looter )
			SetObjProperty(critter, "Looter", 1);
		endif
		if( overrides.slaytype )
			SetObjProperty(critter, "Type", overrides.slaytype);
		endif
		// Elemental/alt protections are plain ObjProperty CProps read by
		// scripts/ai/setup/modsetup.inc (*Protection/Perm*/FreeAction -> its
		// possible_prots Karma/Fame bonus loop) - that setup script runs when
		// the AI process (re)starts, which is exactly what RestartScript below
		// does, so setting these here before that call is what makes them
		// actually take effect, same idea as the vital overrides above.
		// 2026-09-30: regen overrides go into the same RolledNpcVitals slot as
		// HITS (points per minute); modsetup.inc reads that slot first.
		if( overrides.hpregen )
			SetNpcVitalOverride(critter, "HITSREGEN", overrides.hpregen);
		endif
		if( overrides.manaregen )
			SetNpcVitalOverride(critter, "MANAREGEN", overrides.manaregen);
		endif
		if( overrides.fireprot )
			SetObjProperty(critter, "FireProtection", Cint(overrides.fireprot));
		endif
		if( overrides.waterprot )
			SetObjProperty(critter, "WaterProtection", Cint(overrides.waterprot));
		endif
		if( overrides.airprot )
			SetObjProperty(critter, "AirProtection", Cint(overrides.airprot));
		endif
		if( overrides.earthprot )
			SetObjProperty(critter, "EarthProtection", Cint(overrides.earthprot));
		endif
		if( overrides.holyprot )
			SetObjProperty(critter, "HolyProtection", Cint(overrides.holyprot));
		endif
		if( overrides.necroprot )
			SetObjProperty(critter, "NecroProtection", Cint(overrides.necroprot));
		endif
		if( overrides.physicalprot )
			SetObjProperty(critter, "PhysicalProtection", Cint(overrides.physicalprot));
		endif
		if( overrides.permpoisonimmunity )
			SetObjProperty(critter, "PermPoisonImmunity", Cint(overrides.permpoisonimmunity));
		endif
		if( overrides.permmagicimmunity )
			SetObjProperty(critter, "PermMagicImmunity", Cint(overrides.permmagicimmunity));
		endif
		if( overrides.freeaction )
			SetObjProperty(critter, "FreeAction", 1);
		endif
		if( overrides.permmr )
			SetObjProperty(critter, "Permmr", Cint(overrides.permmr));
		endif
	endif

	var tries := 0;
	var placed := 0;
	var x;
	var y;
	var fail_no_standing := 0;
	var fail_multi := 0;
	var fail_moveobject := 0;

	while( tries < AREASPAWNER_PLACEMENT_MAX_TRIES && !placed )
		tries := tries + 1;
		var rolled := AreaSpawnerRollSpot(box);	// 2026-12-18: re-rolls a spot that falls in one of the box's Skip boxes
		x := rolled.x;
		y := rolled.y;

		if( allow_water )
			var candidates := GetStandingCoordinates(x, y, 0, -128, 127, realm, critter.movemode, 0);
			if( candidates && candidates.size() )
				var spot := candidates[1];
				var standing := GetStandingHeight(spot.x, spot.y, spot.z, realm);
				if( standing && standing.multi )
					fail_multi := fail_multi + 1;
				elseif( MoveObjectToLocation( critter, spot.x, spot.y, spot.z, realm, MOVEOBJECT_FORCELOCATION ) )
					placed := 1;
					x := spot.x;
					y := spot.y;
				else
					fail_moveobject := fail_moveobject + 1;
				endif
			else
				fail_no_standing := fail_no_standing + 1;
			endif
		else
			var z := CInt( GetWorldHeight(x, y, realm) );
			var standing2 := GetStandingHeight(x, y, z, realm);
			if( !standing2 )
				fail_no_standing := fail_no_standing + 1;
			elseif( standing2.multi )
				fail_multi := fail_multi + 1;
			elseif( MoveObjectToLocation( critter, x, y, z, realm, MOVEOBJECT_FORCELOCATION ) )
				placed := 1;
			else
				fail_moveobject := fail_moveobject + 1;
			endif
		endif

		if( !placed )
			SleepMs(AREASPAWNER_PLACEMENT_RETRY_DELAY);
		endif
	endwhile

	if( !placed )
		//AreaSpawnerDebug("custom npc placement FAILED for template '"+template+"' after "+CStr(tries)+" tries, realm="+realm+" - allow_water="+CStr(allow_water)+", no_standing="+CStr(fail_no_standing)+" multi_blocked="+CStr(fail_multi)+" moveobject_rejected="+CStr(fail_moveobject));
		KillMobile(critter, 1);
		return struct{ critter := 0, config_error := "" };
	endif

	//AreaSpawnerDebug("placed custom npc '"+template+"' at "+CStr(x)+","+CStr(y)+" ("+realm+") after "+CStr(tries)+" tries");
	RestartScript(critter);
	critter.hidden := 0;
	return struct{ critter := critter, config_error := "" };
endfunction


// Dispatches to the NPC, custom-npc, or item placement path based on
// entry.source, and normalizes each struct's differently-named payload field
// (critter/item) to a common .obj - lets
// PlaceAreaSpawnerBatch stay source-agnostic instead of branching at every
// call site. overrides is only read for source=="customnpc".
function TryPlaceAreaSpawnerEntity(realm, box, source, template, allow_water := 0, overrides := 0)
	if( source == "chestgroup" )
		var chestresult := TryPlaceAreaSpawnerChest(realm, box, template);
		return struct{ obj := chestresult.item, config_error := chestresult.config_error };
	endif
	if( source == "item" )
		var itemresult := TryPlaceAreaSpawnerItem(realm, box, template);
		return struct{ obj := itemresult.item, config_error := itemresult.config_error };
	endif
	if( source == "customnpc" )
		var customresult := TryPlaceAreaSpawnerCustomNpc(realm, box, template, overrides, allow_water);
		return struct{ obj := customresult.critter, config_error := customresult.config_error };
	endif
	var critterresult := TryPlaceAreaSpawnerCritter(realm, box, template, allow_water);
	return struct{ obj := critterresult.critter, config_error := critterresult.config_error };
endfunction


// The serials that still exist (a death, capture or GM removal may not have been reported).
function LiveAreaSpawnerSerials(serials)
	var alive := array{};
	foreach serial in serials
		if( serial )
			var obj := SystemFindObjectBySerial(serial);
			if( obj )
				if( !AreaSpawnerItemTaken(obj) )	// 2026-12-21 (review): an item in somebody's pack is gone from here
					alive.append(serial);
				endif
			endif
		endif
	endforeach
	return alive;
endfunction


// 2026-12-17: puts one freshly placed creature/item on its entry's list, on a freshly loaded record, so nothing that
// was saved while the placement slept is overwritten. Returns how many more the entry has room for, or -1 when it is
// not wanted any more (spawner or entry deleted, entry full) - the caller then despawns it.
// due is the next_spawn_time the caller claimed. If that has changed, or the spawner was switched off, staff stepped in
// while the creature was being placed and the batch is void. 0 = a full respawn, which answers to neither.
function RegisterAreaSpawnerObject(realm, name, prefix, entry_id, obj, due)
	var record := LoadAreaSpawner(realm, name, prefix);
	if( !record )
		return -1;
	endif
	var idx := FindAreaSpawnerEntryIndex(record, entry_id);
	if( !idx )
		return -1;
	endif

	var entry := record.entries[idx];
	if( due )
		if( !record.enabled || CInt(entry.next_spawn_time) != due )
			return -1;
		endif
	endif
	if( entry.serials.size() >= entry.target )
		return -1;
	endif

	TagAreaSpawnerObject(obj, realm, name, entry_id, prefix);
	entry.serials.append(obj.serial);
	entry.config_error := "";
	entry.fail_cycles := 0;
	entry.paused_reason := "";
	record.entries[idx] := entry;
	SaveAreaSpawner(realm, name, record, 0, prefix);

	return entry.target - entry.serials.size();
endfunction


// 2026-12-17: places up to how_many creatures/items for one entry, never past its target. Each rolls its own template
// and spot, and is registered (and saved) the moment it stands in the world. entry is only read here: the caller loads
// the record again afterwards. Run it inside set_critical( 1 ); it waits between placement tries, so other scripts run.
// Returns struct{ placed, config_error, no_room_for }: config_error = will not fix itself by retrying (missing or
// forbidden template), no_room_for = the template that found no spot.
function PlaceAreaSpawnerBatch(realm, name, prefix, entry, box, allow_water, how_many, due, pause_ms := 0)
	var outcome := struct{ placed := 0, config_error := "", no_room_for := "" };

	// forbidden-template check only means anything for npc/group sources -
	// see IsAreaSpawnerTemplateForbidden's comment
	var isnpcsource := (entry.source == "group" || entry.source == "npc" || entry.source == "customnpc");

	var misses := 0;
	while( outcome.placed < how_many )
		var template := ResolveAreaSpawnerTemplate(entry, prefix);
		if( !template || (isnpcsource && IsAreaSpawnerTemplateForbidden(template)) )
			outcome.config_error := "could not resolve a template for "+entry.source+":"+CStr(entry.ref)+" - missing/forbidden";
			break;
		endif

		var result := TryPlaceAreaSpawnerEntity(realm, box, entry.source, template, allow_water, entry.overrides);
		if( !result.obj )
			outcome.config_error := result.config_error;
			if( !result.config_error )
				outcome.no_room_for := template;
				// 2026-12-23: a full fill goes on after a miss, or one unlucky roll in a mountain range left the line a third empty
				misses := misses + 1;
				if( pause_ms && misses < AREASPAWNER_FILL_MAX_MISSES )
					continue;
				endif
			endif
			break;
		endif

		var room := RegisterAreaSpawnerObject(realm, name, prefix, entry.id, result.obj, due);
		if( room < 0 )
			AreaSpawnerDespawnObject(result.obj);
			break;
		endif
		outcome.placed := outcome.placed + 1;
		if( !room )
			break;
		endif
		if( pause_ms )
			SleepMs(pause_ms);
		endif
	endwhile

	return outcome;
endfunction


// Event/timer-driven, same idea as pkg/opt/spawnpoint: no global poll. A spawner
// sits idle once every entry is at target, and only wakes back up when something
// dies (RemoveAreaSpawnerSerial kicks the entry that lost a serial) or a GM
// action changes what's needed (Enable toggled on, entry added/edited). Each
// kick is a one-shot script (areaspawnerentrytick) that tries one spawn, then
// re-kicks itself (paced by the entry's own frequency) if still under target -
// it stops rescheduling itself the moment nothing is left to do.
function AreaSpawnerKickEntry(realm, name, prefix, entry_id, delay)
	//AreaSpawnerDebug("kicking '"+name+"' ("+realm+") entry #"+CStr(entry_id)+" - firing in "+CStr(delay)+"s ["+prefix+"]");
	return Start_Script( ":areaspawner:areaspawnerentrytick", array{realm,name,prefix,entry_id,delay} );
endfunction


// Pure in-memory mark, no Start_Script - only actually marks "refilling" if
// no chain is already in flight for this entry (a death, or a hundred, while
// a chain is already running just adds to the deficit that chain will notice
// and keep trickling in on its own, rather than spinning up N parallel
// chains all doing the same job). Split out from the kick itself so callers
// can save the mark BEFORE starting the entrytick script - see
// AreaSpawnerMarkAndKickEntry for why that order matters.
function AreaSpawnerMarkEntryRefilling(byref record, entry_id)
	var idx := FindAreaSpawnerEntryIndex(record, entry_id);
	if( !idx )
		return 0;
	endif
	if( record.entries[idx].refilling )
		return 0;
	endif
	record.entries[idx].refilling := 1;
	return 1;
endfunction


// Marks + saves + kicks, in that order. The save has to happen BEFORE
// Start_Script, not after - areaspawnerentrytick loads its own fresh copy of
// this record the moment it runs, and if the "refilling" mark (or whatever
// else the caller already changed on `record`) hasn't hit disk yet, it can
// load stale data. Whether POL's scheduler could actually let the new script
// run before this caller finishes isn't something this comment can promise
// either way, so this just closes the window rather than relying on timing.
function AreaSpawnerMarkAndKickEntry(realm, name, prefix, byref record, entry_id, delay)
	if( !AreaSpawnerMarkEntryRefilling(record, entry_id) )
		return 0;
	endif
	SaveAreaSpawner(realm, name, record, 0, prefix);
	AreaSpawnerKickEntry(realm, name, prefix, entry_id, delay);
	return 1;
endfunction


// areaspawnerentrytick paces itself with next_spawn_time = last attempt +
// frequency, set on both success AND failure - so a run of failed attempts
// (e.g. an invalid/zero box) leaves a cooldown sitting in the future. A kick
// that's meant to retry right now (re-enabling, or saving a just-fixed box)
// needs to clear that first, or it silently sits there doing nothing until
// the stale cooldown finally expires on its own.
//
// Also force-clears refilling. That flag is only ever supposed to come back
// down to 0 when areaspawnerentrytick itself runs to completion - if that
// script ever fails to actually start (a bad Start_Script call) or dies
// mid-run before reaching its own save/reschedule logic, refilling is left
// stuck at 1 forever with NOTHING able to recover it: AreaSpawnerMarkEntry-
// Refilling refuses to re-mark an already-refilling entry, so every future
// death, edit, Enable toggle, and even the coarse safety-net sweep would
// silently no-op on it indefinitely. Every caller of this function is
// exactly the moment a GM (or the safety net) is explicitly saying "make
// sure this is actually running" - the ideal, and only, place to break that
// stuck state loose again, at the small cost of possibly firing a second
// concurrent kick for an entry whose chain genuinely was still healthy and
// mid-Sleep (harmless - both chains wait for the same due time).
//
// 2026-12-17: staff actions only. The safety-net sweep and the boot priming
// used to call this too, which threw away every running timer (a 6 hour boss
// came back at the next 4 hour sweep or restart); they now go through
// AreaSpawnerReleaseStuckEntries below.
function AreaSpawnerResetEntryCooldowns(byref record)
	var i;
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		record.entries[i].next_spawn_time := 0;
		record.entries[i].refilling := 0;
		// 2026-12-17: staff said "try again", so old errors go too. One left on an entry that was already
		// full made the next tick switch the whole spawner off again for a problem that was fixed.
		record.entries[i].config_error := "";
		record.entries[i].paused_reason := "";
		record.entries[i].fail_cycles := 0;
	endfor
	return 1;
endfunction


// Clears refilling where no script can still be working on the entry, and
// leaves next_spawn_time alone, so a kick afterwards waits out what is left of
// the timer. At boot that is every entry (no script survives a restart);
// otherwise only an entry well past its due time.
// 2026-12-21 (review): returns how many it released; when no kick follows (which saves), the caller has to save the record.
function AreaSpawnerReleaseStuckEntries(byref record, at_boot)
	var clock := ReadGameClock();
	var released := 0;
	var i;
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		if( !record.entries[i].refilling )
			continue;
		endif
		if( at_boot || clock > CInt(record.entries[i].next_spawn_time) + AREASPAWNER_STUCK_GRACE )
			record.entries[i].refilling := 0;
			released := released + 1;
		endif
	endfor
	return released;
endfunction


// 2026-12-21 (review): an entry with nothing to do: full, and no old error or pause left that the tick would take off.
function AreaSpawnerEntryIsFine(entry)
	if( entry.config_error || entry.paused_reason || entry.fail_cycles )
		return 0;
	endif
	return ( LiveAreaSpawnerSerials(entry.serials).size() >= entry.target );
endfunction


// 2026-12-21 (review): kicks only the entries that need something. It started a script and saved the whole record for every entry, full or
// not, at boot and at every sweep. Returns how many it kicked; each kick saves the record, so with 0 the caller saves its own changes.
function AreaSpawnerKickAllEntries(realm, name, prefix, byref record, delay)
	// AreaSpawnerMarkAndKickEntry saves before every kick it actually fires,
	// so nothing extra is needed here - no leftover "unsaved mark" to catch
	// after the loop the way there used to be.
	var entries := record.entries;
	var kicked := 0;
	foreach entry in entries
		if( !AreaSpawnerEntryIsFine(entry) )
			kicked := kicked + AreaSpawnerMarkAndKickEntry(realm, name, prefix, record, entry.id, delay);
		endif
	endforeach
	return kicked;
endfunction


// Boot-time priming and the coarse safety-net sweep both just re-kick every
// entry of every enabled spawner - cheap no-ops for anything already at target
// (areaspawnerentrytick checks and doesn't reschedule), real work only for
// anything that's actually short. Also the one place a permanently-stuck
// refilling flag (see AreaSpawnerReleaseStuckEntries) gets a chance to
// recover on its own, without a GM having to notice and manually touch the
// spawner - this sweep exists specifically to catch things that drifted.
// 2026-12-17: running timers are kept, at boot too (at_boot = 1).
function AreaSpawnerKickAllEnabled(delay, at_boot := 0)
	var arealms := AreaSpawnerRealms();
	var kinds := AreaSpawnerKinds();
	var eventflags := array{ 0, 1 };
	foreach realm in arealms
		foreach kind in kinds
			foreach is_event in eventflags
				var prefix := AreaSpawnerKindPrefix(kind, is_event);
				var names := GetAreaSpawnerNames(realm, prefix);
				foreach name in names
					set_critical(1);	// 2026-12-17: a death between the load and the save was lost
					var record := LoadAreaSpawner(realm, name, prefix);
					if( record && record.enabled )
						var released := AreaSpawnerReleaseStuckEntries(record, at_boot);
						var kicked := AreaSpawnerKickAllEntries(realm, name, prefix, record, delay);
						if( released && !kicked )
							SaveAreaSpawner(realm, name, record, 0, prefix);	// 2026-12-21 (review): or the entry stays marked as refilling
						endif
					endif
					set_critical(0);
				endforeach
			endforeach
		endforeach
	endforeach
	return 1;
endfunction


// Used by the staff login notice and the .aserror* commands - flags two
// distinct situations so staff know to go check: "disabled" (record.enabled=0,
// the whole spawner stopped) and "paused" (still enabled and mostly working,
// but one entry gave up after repeated placement failures - see
// AREASPAWNER_ENTRY_FAIL_THRESHOLD). A paused entry alone never sets
// record.enabled=0, so without this it would fail silently with nothing in
// the list gump to hint at it beyond opening Entries and reading each row.
//
// kindfilter/eventfilter narrow the sweep for the per-kind commands - pass
// "" / -1 (the defaults) to scan everything, matching the old no-argument
// behavior. kindfilter must be one of AreaSpawnerKinds(); eventfilter is
// 0 (regular only), 1 (event only), or -1 (both).
function ListAreaSpawnerAutoDisabled(kindfilter := "", eventfilter := -1)
	var found := array{};
	var arealms := AreaSpawnerRealms();
	var kinds := AreaSpawnerKinds();
	var eventflags := array{ 0, 1 };
	foreach realm in arealms
		foreach kind in kinds
			if( kindfilter && kind != kindfilter )
				continue;
			endif
			foreach is_event in eventflags
				if( eventfilter != -1 && is_event != eventfilter )
					continue;
				endif
				var prefix := AreaSpawnerKindPrefix(kind, is_event);
				var names := GetAreaSpawnerNames(realm, prefix);
				foreach name in names
					var record := LoadAreaSpawner(realm, name, prefix);
					if( !record )
						continue;
					endif
					if( !record.enabled && record.disabled_reason )
						found.append( struct{ realm := realm, name := name, prefix := prefix, kind := kind, is_event := is_event, status := "disabled", reason := record.disabled_reason } );
					elseif( record.enabled )
						var pausedreason := AreaSpawnerFindPausedReason(record);
						if( pausedreason )
							found.append( struct{ realm := realm, name := name, prefix := prefix, kind := kind, is_event := is_event, status := "paused", reason := pausedreason } );
						endif
					endif
				endforeach
			endforeach
		endforeach
	endforeach
	return found;
endfunction


function CountAreaSpawnerAutoDisabled()
	return ListAreaSpawnerAutoDisabled().size();
endfunction


// Deliberately ignores record.enabled - Full Respawn is a manual, one-shot GM
// action, not the passive automatic tick, so it shouldn't be silently gated by
// the same toggle that governs whether the manager keeps this spawner topped up.
// 2026-12-17: runs inside set_critical( 1 ) (areaspawnerfullrespawn.src) and loads the record again after every wait.
// It used to fill everything from one copy and save that at the end, which brought back creatures killed meanwhile
// and undid any edit made in between.
function FullRespawnAreaSpawner(realm, name, prefix := "areaspawner")
	var record := LoadAreaSpawner(realm, name, prefix);
	if( !record || !record.entries.size() )
		return 0;
	endif

	var box := ClampBoxToRealm(realm, ResolveAreaSpawnerBox(record));
	if( box.minx > box.maxx || box.miny > box.maxy )
		return 0;
	endif

	// refilling stays 1 until the end: a death meanwhile then only takes its serial off the list,
	// and the timer keeps a tick that wakes up now from filling along
	var entry_ids := array{};
	var i;
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		var fresh := record.entries[i];
		fresh.target := fresh.min + RandomInt(fresh.max - fresh.min + 1);
		fresh.next_spawn_time := ReadGameClock() + fresh.frequency;
		fresh.refilling := 1;
		fresh.config_error := "";
		fresh.paused_reason := "";
		fresh.fail_cycles := 0;
		record.entries[i] := fresh;
		entry_ids.append(fresh.id);
	endfor
	var old_serials := TakeAreaSpawnerSerials(record);
	SaveAreaSpawner(realm, name, record, 0, prefix);
	DespawnAreaSpawnerSerials(old_serials);

	var config_error := "";
	var idx;
	foreach entry_id in entry_ids
		record := LoadAreaSpawner(realm, name, prefix);
		if( !record )
			return 0;	// deleted meanwhile
		endif
		idx := FindAreaSpawnerEntryIndex(record, entry_id);
		if( !idx )
			continue;
		endif

		var filling := record.entries[idx];
		var outcome := PlaceAreaSpawnerBatch(realm, name, prefix, filling, box, record.allow_water, filling.target, 0, AREASPAWNER_PLACEMENT_RETRY_DELAY);

		record := LoadAreaSpawner(realm, name, prefix);
		if( !record )
			return 0;
		endif
		idx := FindAreaSpawnerEntryIndex(record, entry_id);
		if( !idx )
			continue;
		endif
		var filled := record.entries[idx];
		filled.next_spawn_time := ReadGameClock() + filled.frequency;
		if( outcome.config_error || outcome.no_room_for )
			filled.last_fail_time := ReadGameClock();
		endif
		if( outcome.config_error )
			filled.config_error := outcome.config_error;
			config_error := outcome.config_error;
		endif
		record.entries[idx] := filled;
		SaveAreaSpawner(realm, name, record, 0, prefix);
	endforeach

	// nothing waits from here on
	record := LoadAreaSpawner(realm, name, prefix);
	if( !record )
		return 0;
	endif

	// same reasoning as areaspawnerentrytick's zero-box case: a bad/missing
	// template won't fix itself by retrying, so surface it in the list
	// instead of leaving the spawner sitting "ON" and quietly short forever
	if( config_error )
		record.enabled := 0;
		record.disabled_reason := config_error;
	elseif( record.disabled_reason )
		// a previous run auto-disabled this (bad template, etc.) and this
		// run completed clean - whatever was broken got fixed, so clear the
		// stale flag instead of leaving it stuck OFF with an outdated reason
		record.enabled := 1;
		record.disabled_reason := "";
	endif
	for( i := 1; i <= record.entries.size(); i := i + 1 )
		record.entries[i].refilling := 0;
	endfor
	SaveAreaSpawner(realm, name, record, 0, prefix);

	// 2026-12-17: an entry that is still short (no room, or already hunted) used to wait for the next death or sweep
	if( record.enabled )
		for( i := 1; i <= record.entries.size(); i := i + 1 )
			if( record.entries[i].serials.size() < record.entries[i].target )
				AreaSpawnerMarkAndKickEntry(realm, name, prefix, record, record.entries[i].id, AreaSpawnerEntryWait(record.entries[i]));
			endif
		endfor
	endif

	return 1;
endfunction


// 2026-12-17: the record goes first, so nothing it despawns can start a refill for it
function DeleteAreaSpawner(realm, name, prefix := "areaspawner")
	set_critical(1);
	var serials := array{};
	var record := LoadAreaSpawner(realm, name, prefix);
	if( record )
		serials := TakeAreaSpawnerSerials(record);
	endif
	var deleted := DeleteAreaSpawnerRecord(realm, name, prefix);
	DespawnAreaSpawnerSerials(serials);
	set_critical(0);
	return deleted;
endfunction


// Plain items (the "item" kind) still have no on-demand refill kick - nothing
// hooks generic item destruction the way scripts/misc/death.src hooks NPC
// death, so those only get topped up eventually via areaspawnerentrytick's
// serial-liveness pruning, whenever something else kicks that entry (an
// edit, an Enable toggle, or the coarse AreaSpawnerManager safety-net sweep -
// AREASPAWNER_SAFETYNET_INTERVAL, currently 4 hours). Chest kind entries DO
// get an on-demand kick now - pkg/items/containers/container/canDestroy.src
// (every container's DestroyScript) and pkg/std/lockpicking/use/picklock.src
// (a legit pick) both call NotifyAreaSpawnerChestGone below.
function RemoveAreaSpawnerSerial(area_info, mobile_serial)
	if( !area_info || !area_info.name || !area_info.realm )
		return 0;
	endif

	var prefix := area_info.prefix ? area_info.prefix : "areaspawner";

	var record := LoadAreaSpawner(area_info.realm, area_info.name, prefix);
	if( !record )
		return 0;
	endif

	var idx := FindAreaSpawnerEntryIndex(record, area_info.entry_id);
	if( !idx )
		return 0;
	endif

	var kept := array{};
	var serials := record.entries[idx].serials;
	foreach serial in serials
		if( serial != mobile_serial )
			kept.append(serial);
		endif
	endforeach

	// .kill/.akill call this both explicitly and (via mob.kill() triggering
	// the organic death path in scripts/misc/death.src) a second time for the
	// same corpse - only act the first time a given serial is actually seen
	// gone, otherwise the duplicate would also schedule its own redundant
	// refill kick, roughly doubling the effective respawn rate.
	if( kept.size() == serials.size() )
		return 0;
	endif

	record.entries[idx].serials := kept;

	//AreaSpawnerDebug("death report: '"+CStr(area_info.name)+"' entry #"+CStr(area_info.entry_id)+" lost serial "+CStr(mobile_serial)+", "+CStr(kept.size())+" remain");

	// This is the whole reason the passive side doesn't need to poll - a death
	// is exactly when a slot opens up, so kick a refill for just this entry
	// right here instead of waiting for some later sweep to notice. But if a
	// chain is already in flight for this entry (e.g. an .akill just killed
	// a dozen of them), don't start another - the existing chain re-checks
	// the real deficit every cycle regardless of how many died in the meantime.
	if( !record.enabled )
		//AreaSpawnerDebug("death report: '"+CStr(area_info.name)+"' not Enabled - not kicking a refill");
		SaveAreaSpawner(area_info.realm, area_info.name, record, 0, prefix);
	elseif( record.entries[idx].refilling )
		//AreaSpawnerDebug("death report: '"+CStr(area_info.name)+"' entry #"+CStr(area_info.entry_id)+" already has a refill chain running - letting it continue");
		SaveAreaSpawner(area_info.realm, area_info.name, record, 0, prefix);
	else
		// 2026-12-17: the timer starts at the death and its due time is saved,
		// so the safety-net sweep and a restart can wait out the rest of it.
		// AreaSpawnerMarkAndKickEntry saves record (pruned serials, due time
		// and refilling flag together) right before kicking.
		record.entries[idx].next_spawn_time := ReadGameClock() + record.entries[idx].frequency;
		AreaSpawnerMarkAndKickEntry(area_info.realm, area_info.name, prefix, record, area_info.entry_id, record.entries[idx].frequency);
	endif

	return 1;
endfunction


// Called two places: pkg/items/containers/container/canDestroy.src (any
// areaspawner chest actually being destroyed - the generic DestroyScript
// hook every container in this repo already fires, same mechanism
// pkg/opt/spawnpoint relies on for its own chests via that same script's
// WarnSpawnPoint) and pkg/std/lockpicking/use/picklock.src's PickTreasureChest
// (a legit lockpick roll, fired at unlock time as a speed optimization -
// picking is always followed by a destroy 30s later anyway, this just
// avoids waiting for it). Both call sites are safe to fire twice for the
// same chest (unlock now, destroy later) because RemoveAreaSpawnerSerial's
// own duplicate guard (see its "kept.size() == serials.size()" check) makes
// the second call a no-op - unlike pkg/opt/spawnpoint's spawndeath.src,
// which is NOT duplicate-safe, which is why that system only ever gets
// notified once, at actual destroy time (see canDestroy.src).
//
// No-ops harmlessly for any chest this package didn't spawn (a spawnpoint
// chest, a player's own locked container, etc.) - those never have
// PROPID_MOBILE_AREASPAWNER set, so area_info comes back falsy.
function NotifyAreaSpawnerChestGone(chest)
	var area_info := GetObjProperty(chest, PROPID_MOBILE_AREASPAWNER);
	if( !area_info )
		return 0;
	endif
	set_critical(1);	// 2026-12-17: RemoveAreaSpawnerSerial loads, changes and saves the record
	var removed := RemoveAreaSpawnerSerial(area_info, chest.serial);
	set_critical(0);
	return removed;
endfunction
