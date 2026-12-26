/////////////////////////////////////////////////////////////////////////////
//  Omega Mounts -- shared data and summon/dismiss helpers (2026-12-03).
//
//  Replaces the vanity mount stones (pkg/opt/vanityshop/mountstone.src).
//  One whistle per character holds every Omega Mount the character owns.
//
//  Datafile :omegamounts:records, one element per account (keyed by the
//  account name):
//    "Hues"        array of hues the account has unlocked (Mount Dyes)
//    "c<serial>"   one record per character (OM_NewRecord):
//                    Whistle  serial of the only whistle that works
//                    NextId   next permanent mount id
//                    DefMount mount id the whistle summons ("Default"
//                             is a reserved word, so it can't be a member)
//                    Charges  shared rebirth charges (max OM_MAX_CHARGES)
//                    Mounts   array of OM_NewEntry structs, each with a
//                             permanent Id so duplicates never mix up
//
//  The live mount is tracked on the character, not in the datafile, so the
//  core hooks (dismount.inc, tamed.src) never touch the datafile:
//    character  OmegaMountSerial  serial of the mount item or mount NPC
//               OmegaMountId      which entry it is
//    mount      OmegaMountOwner   character serial (item and NPC alike)
//               OmegaMountId      entry id
//               OmegaMountQuiet   set before a non-death removal so
//                                 death.src doesn't report it as killed
/////////////////////////////////////////////////////////////////////////////

use uo;
use os;
use cfgfile;
use datafile;
use util;
use math;
use polsys;
use basic;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/client";
include "include/attributes";
include "include/constants/locations";
include ":mdgumps:include/yesNo";

const OM_DATAFILE           := ":omegamounts:records";
const OM_TYPES_CFG          := ":omegamounts:mounttypes";
const OM_DYES_CFG           := ":omegamounts:mountdyes";
const OM_HUENAMES_CFG       := ":omegamounts:huenames";
const OM_RARITY_DATAFILE    := ":omegamounts:dyerarity";	// .mountdyerarity labels
const OM_MAX_HUE            := 5997;	// 2026-12-22: the last hue in hues.mul (was 3000)

const OM_OBJ_WHISTLE        := 0x4000C0;
const OM_OBJ_DYE_COMMON     := 0x4000C1;
const OM_OBJ_DYE_RARE       := 0x4000C2;
const OM_OBJ_DYE_LEGENDARY  := 0x4000C3;
const OM_OBJ_STATION_SOUTH  := 0x4000C4;
const OM_OBJ_STATION_EAST   := 0x4000C5;
const OM_OBJ_TOKEN          := 0x4000AA;
const OM_OBJ_MOUNTITEM      := 0x1F021;

const OM_MAX_MOUNTS         := 50;
const OM_MAX_CHARGES        := 10;
const OM_START_CHARGES      := 3;
const OM_HUE_COST           := 5000;
const OM_TRANSFER_TOKENS    := 1;
const OM_STATION_RANGE      := 3;
const OM_MSG_COLOR          := 100;
const OM_ERR_COLOR          := 33;

/////////////////////////////////////////////////////////////////////////////
//  Datafile access. Each helper opens, reads or writes, and unloads (the
//  engine only drops the file after the next world save has written it).
/////////////////////////////////////////////////////////////////////////////

function OM_OpenData()
	var df := OpenDataFile( OM_DATAFILE );
	if( !df )
		CreateDataFile( OM_DATAFILE, DF_KEYTYPE_STRING );
		df := OpenDataFile( OM_DATAFILE );
	endif
	return df;
endfunction

function OM_CharKey( char_serial )
	return "c" + CStr( CInt(char_serial) );
endfunction

function OM_NewRecord()
	return struct{ "Whistle" := 0, "NextId" := 1, "DefMount" := 0, "Charges" := OM_START_CHARGES, "Mounts" := array{} };
endfunction

function OM_NewEntry( id, kind )
	return struct{ "Id" := id, "Kind" := kind, "Hue" := 0, "Name" := "", "HP" := 0, "Mana" := 0, "Stam" := 0, "Dead" := 0, "Life" := 0 };
endfunction

// Returns the character's record struct, or 0 when there is none.
function OM_LoadRecordFor( acctname, char_serial )
	if( !acctname )
		return 0;
	endif
	var df := OM_OpenData();
	if( !df )
		return 0;
	endif
	var rec := 0;
	var elem := df.FindElement( CStr(acctname) );
	if( elem )
		rec := elem.GetProp( OM_CharKey(char_serial) );
	endif
	UnloadDataFile( OM_DATAFILE );
	if( !rec )
		return 0;
	endif
	return rec;
endfunction

function OM_SaveRecordFor( acctname, char_serial, rec )
	if( !acctname )
		return 0;
	endif
	var df := OM_OpenData();
	if( !df )
		return 0;
	endif
	var elem := df.FindElement( CStr(acctname) );
	if( !elem )
		elem := df.CreateElement( CStr(acctname) );
	endif
	var res := 0;
	if( elem )
		res := elem.SetProp( OM_CharKey(char_serial), rec );
	endif
	UnloadDataFile( OM_DATAFILE );
	// The whistle's mouseover shows default mount and charges: make the
	// client ask for it again.
	if( res and CInt(rec.Whistle) )
		var whistle_item := SystemFindObjectBySerial( CInt(rec.Whistle) );
		if( whistle_item )
			IncRevision( whistle_item );
		endif
	endif
	return res;
endfunction

function OM_LoadRecord( who )
	return OM_LoadRecordFor( who.acctname, who.serial );
endfunction

function OM_SaveRecord( who, rec )
	return OM_SaveRecordFor( who.acctname, who.serial, rec );
endfunction

// Unlocked hues are per ACCOUNT, shared by every character on it.
function OM_LoadHues( acctname )
	if( !acctname )
		return array{};
	endif
	var df := OM_OpenData();
	if( !df )
		return array{};
	endif
	var hues := 0;
	var elem := df.FindElement( CStr(acctname) );
	if( elem )
		hues := elem.GetProp( "Hues" );
	endif
	UnloadDataFile( OM_DATAFILE );
	if( !hues )
		return array{};
	endif
	return hues;
endfunction

function OM_SaveHues( acctname, hues )
	if( !acctname )
		return 0;
	endif
	var df := OM_OpenData();
	if( !df )
		return 0;
	endif
	var elem := df.FindElement( CStr(acctname) );
	if( !elem )
		elem := df.CreateElement( CStr(acctname) );
	endif
	var res := 0;
	if( elem )
		res := elem.SetProp( "Hues", hues );
	endif
	UnloadDataFile( OM_DATAFILE );
	return res;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Mount types (mounttypes.cfg)
/////////////////////////////////////////////////////////////////////////////

function OM_KindElem( kind )
	var cfg := ReadConfigFile( OM_TYPES_CFG );
	if( !cfg )
		return 0;
	endif
	var elem := FindConfigElem( cfg, CStr(kind) );
	if( !elem )
		return 0;
	endif
	return elem;
endfunction

function OM_KindName( kind )
	var elem := OM_KindElem( kind );
	if( elem )
		return GetConfigString( elem, "Name" );
	endif
	return CStr( kind );
endfunction

function OM_KindIcon( kind )
	var elem := OM_KindElem( kind );
	if( elem )
		return GetConfigInt( elem, "Icon" );
	endif
	return 0x211F;
endfunction

// Icon art size {width, height} from the IconSize line (default 44 x 44).
function OM_KindIconSize( kind )
	var size := array{ 44, 44 };
	var elem := OM_KindElem( kind );
	if( elem )
		var words := SplitWords( StrReplace(CStr(GetConfigString(elem, "IconSize")), CChr(9), " ") );
		var nums := array{};
		foreach word in words
			if( CInt(word) > 0 )
				nums.append( CInt(word) );
			endif
		endforeach
		if( nums.size() >= 2 )
			size := array{ nums[1], nums[2] };
		endif
	endif
	return size;
endfunction

// All mount type keys, in mounttypes.cfg order of the names (used by the
// admin "add mount" list).
function OM_AllKinds()
	var cfg := ReadConfigFile( OM_TYPES_CFG );
	var kinds := array{};
	if( !cfg )
		return kinds;
	endif
	var keys := GetConfigStringKeys( cfg );
	foreach k in keys
		kinds.append( k );
	endforeach
	return kinds;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Record helpers
/////////////////////////////////////////////////////////////////////////////

// Index (1-based) of the entry with this id, or 0.
function OM_EntryIndex( rec, id )
	var mounts := rec.Mounts;
	foreach entry in mounts
		if( CInt(entry.Id) == CInt(id) )
			return _entry_iter;
		endif
	endforeach
	return 0;
endfunction

function OM_EntryLabel( entry )
	if( entry.Name )
		return entry.Name + " (" + OM_KindName(entry.Kind) + ")";
	endif
	return OM_KindName( entry.Kind );
endfunction

// Adds a mount. Returns the new entry id, or 0 when the whistle is full.
function OM_AddEntry( byref rec, kind, hue := 0, petname := "" )
	var mounts := rec.Mounts;
	if( mounts.size() >= OM_MAX_MOUNTS )
		return 0;
	endif
	var id := CInt( rec.NextId );
	if( id < 1 )
		id := 1;
	endif
	var entry := OM_NewEntry( id, kind );
	entry.Hue := CInt( hue );
	if( petname )
		entry.Name := CStr( petname );
	endif
	mounts.append( entry );
	rec.Mounts := mounts;
	rec.NextId := id + 1;
	if( !rec.DefMount )
		rec.DefMount := id;
	endif
	return id;
endfunction

function OM_RemoveEntry( byref rec, id )
	var idx := OM_EntryIndex( rec, id );
	if( !idx )
		return 0;
	endif
	var mounts := rec.Mounts;
	mounts.erase( idx );
	rec.Mounts := mounts;
	if( CInt(rec.DefMount) == CInt(id) )
		rec.DefMount := 0;
		if( mounts.size() )
			rec.DefMount := mounts[1].Id;
		endif
	endif
	return 1;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Whistle validation and binding
/////////////////////////////////////////////////////////////////////////////

// Returns the whistle in the top level of the backpack, or 0.
// 2026-12-03 (review): prefers the whistle bound to who, so an unbound gift
// whistle carried alongside it isn't picked (it used to take the first one).
function OM_FindWhistle( who )
	var found := 0;
	var contents := EnumerateItemsInContainer( who.backpack, ENUMERATE_ROOT_ONLY );
	foreach thing in contents
		if( thing.objtype == OM_OBJ_WHISTLE )
			if( CInt(GetObjProperty(thing, "OmegaWhistleOwner")) == who.serial )
				return thing;
			endif
			if( !found )
				found := thing;
			endif
		endif
	endforeach
	return found;
endfunction

// Checks the whistle belongs to who and is the one on their record. An
// unbound whistle is bound here (first use). Returns the record, or 0
// after telling the player why not.
function OM_ValidateWhistle( who, whistle )
	if( !whistle or whistle.objtype != OM_OBJ_WHISTLE )
		SendSysMessage( who, "That is not an Omega Mount Whistle.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	var owner := CInt( GetObjProperty(whistle, "OmegaWhistleOwner") );
	if( owner and owner != who.serial )
		SendSysMessage( who, "This whistle is bound to someone else.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	var rec := OM_LoadRecord( who );

	if( owner )
		// 2026-12-03 review: a record that can't be read (datafile trouble, an
		// older ds/ snapshot) must never cost the player their whistle.
		if( !rec )
			SendSysMessage( who, "Your whistle's records could not be read. Please tell a staff member.", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif
		if( !CInt(rec.Whistle) )
			// Record without a whistle (e.g. made by staff): this one is it.
			rec.Whistle := whistle.serial;
			OM_SaveRecord( who, rec );
			return rec;
		endif
		if( CInt(rec.Whistle) != whistle.serial )
			// Only a whistle the record names as replaced is destroyed.
			SendSysMessage( who, "This whistle has gone silent and crumbles away.", FONT_NORMAL, OM_ERR_COLOR );
			DestroyItem( whistle );
			return 0;
		endif
		return rec;
	endif

	// Unbound whistle: bind it, unless another of the character's whistles still exists.
	if( rec and CInt(rec.Whistle) and CInt(rec.Whistle) != whistle.serial )
		var old_whistle := SystemFindObjectBySerial( CInt(rec.Whistle) );
		if( old_whistle )
			SendSysMessage( who, "You already have an Omega Mount Whistle. If it is lost, use .omegamount transfer.", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif
	endif
	// 2026-12-03: ask first, so a whistle bought for a friend isn't bound to
	// the buyer by an accidental double-click.
	if( !YesNo(who, "Bind this Omega Mount Whistle to " + who.name + "? Once bound, only this character can use it.", "Bind it to me", "Not now") )
		SendSysMessage( who, "The whistle stays unbound.", FONT_NORMAL, OM_MSG_COLOR );
		return 0;
	endif
	// Re-check after the prompt: the whistle may have moved or been bound.
	if( CInt(GetObjProperty(whistle, "OmegaWhistleOwner")) or !Accessible(who, whistle) )
		return 0;
	endif
	rec := OM_LoadRecord( who );
	if( !rec )
		rec := OM_NewRecord();
	endif
	rec.Whistle := whistle.serial;
	if( !OM_SaveRecord(who, rec) )
		SendSysMessage( who, "The whistle could not be bound. Please tell a staff member.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	SetObjProperty( whistle, "OmegaWhistleOwner", who.serial );
	IncRevision( whistle );
	SendSysMessage( who, "The Omega Mount Whistle is now bound to you.", FONT_NORMAL, OM_MSG_COLOR );
	return rec;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Live mount: find, dismiss, summon
/////////////////////////////////////////////////////////////////////////////

// The character's Omega Mount that is out right now (mount item or NPC), or 0.
function OM_GetLiveMount( who )
	var ridden := GetEquipmentByLayer( who, LAYER_MOUNT );
	if( ridden and CInt(GetObjProperty(ridden, "OmegaMountOwner")) == who.serial )
		return ridden;
	endif
	var live_serial := CInt( GetObjProperty(who, "OmegaMountSerial") );
	if( live_serial )
		var live := SystemFindObjectBySerial( live_serial );
		if( live and CInt(GetObjProperty(live, "OmegaMountOwner")) == who.serial )
			if( live.isa(POLCLASS_ITEM) or !live.dead )
				return live;
			endif
		endif
	endif
	// Nothing out. A pointer to a mount that no longer exists means it was
	// killed (every quiet removal clears or moves the pointer itself), so flag
	// the entry as lost: OM_ApplyLost() marks it dead before the next summon.
	// This closes the gap before death.src's async "died" event lands.
	if( live_serial )
		var lost_id := CInt( GetObjProperty(who, "OmegaMountId") );
		if( lost_id )
			SetObjProperty( who, "OmegaMountLost", lost_id );
		endif
	endif
	EraseObjProperty( who, "OmegaMountSerial" );
	EraseObjProperty( who, "OmegaMountId" );
	return 0;
endfunction

// Applies a mount flagged lost by OM_GetLiveMount(): marks its entry dead.
// Returns 1 when rec changed (caller saves).
function OM_ApplyLost( who, byref rec )
	var lost_id := CInt( GetObjProperty(who, "OmegaMountLost") );
	if( !lost_id )
		return 0;
	endif
	EraseObjProperty( who, "OmegaMountLost" );
	if( !rec )
		return 0;
	endif
	var idx := OM_EntryIndex( rec, lost_id );
	if( !idx )
		return 0;
	endif
	var mounts := rec.Mounts;
	var entry := mounts[idx];
	if( entry.Dead )
		return 0;
	endif
	entry.Dead := 1;
	entry.HP := 0;
	entry.Mana := 0;
	entry.Stam := 0;
	mounts[idx] := entry;
	rec.Mounts := mounts;
	return 1;
endfunction

// The template's own name ("a Polar Bear") is not a pet name; store "".
function OM_CleanName( kind, petname )
	petname := CStr( petname );
	if( !petname )
		return "";
	endif
	var elem := OM_KindElem( kind );
	if( elem )
		var tmpl := NpcDescElem( GetConfigString(elem, "Template") );
		if( tmpl and Lower(GetConfigString(tmpl, "Name")) == Lower(petname) )
			return "";
		endif
	endif
	return petname;
endfunction

// Colour a mount shows: its stored hue, or the type's natural hue
// (mounttypes.cfg "Hue", e.g. the white Polar Bear) when none is stored.
function OM_EffectiveHue( entry )
	if( CInt(entry.Hue) )
		return CInt( entry.Hue );
	endif
	return OM_KindHue( entry.Kind );
endfunction

// Preview hue for an undyed mount: IconHue when the type sets one, else Hue.
function OM_KindIconHue( kind )
	var elem := OM_KindElem( kind );
	if( elem )
		var icon_hue := GetConfigString( elem, "IconHue" );
		if( icon_hue != error and icon_hue != "" )
			return CInt( icon_hue );
		endif
	endif
	return OM_KindHue( kind );
endfunction

function OM_KindHue( kind )
	var elem := OM_KindElem( kind );
	if( elem )
		return CInt( GetConfigInt(elem, "Hue") );
	endif
	return 0;
endfunction

// Removes a mount item or NPC without counting it as a death.
function OM_RemoveLiveObject( live )
	if( live.isa(POLCLASS_ITEM) )
		return DestroyItem( live );
	endif
	SetObjProperty( live, "OmegaMountQuiet", 1 );
	SetObjProperty( live, "guardkill", 1 );
	PlayStationaryEffectEX( live.x, live.y, live.z, live.realm, FX_SMOKE, 0xa, 0xa, live.color, 4 );
	MoveObjectToLocation( live, DEFAULT_LOCATION_NPC_RELOCATION_X, DEFAULT_LOCATION_NPC_RELOCATION_Y, DEFAULT_LOCATION_NPC_RELOCATION_Z, DEFAULT_LOCATION_NPC_RELOCATION_R, MOVEOBJECT_FORCELOCATION );
	RevokePrivilege( live, "invul" );
	live.kill();
	return 1;
endfunction

// Dismisses whatever Omega Mount who has out, saving its vitals and name
// into rec. Never costs a charge. Caller saves rec. Returns 1 if one was out.
function OM_Dismiss( who, byref rec )
	var live := OM_GetLiveMount( who );
	if( !live )
		return 0;
	endif

	var id := CInt( GetObjProperty(live, "OmegaMountId") );
	var idx := 0;
	if( rec )
		idx := OM_EntryIndex( rec, id );
	endif
	if( idx )
		var mounts := rec.Mounts;
		var entry := mounts[idx];
		if( live.isa(POLCLASS_ITEM) )
			entry.HP   := CInt( GetObjProperty(live, "pethp") );
			entry.Mana := CInt( GetObjProperty(live, "petmana") );
			entry.Stam := CInt( GetObjProperty(live, "petstamina") );
			var item_name := GetObjProperty( live, "petname" );
			if( item_name )
				entry.Name := OM_CleanName( entry.Kind, item_name );
			endif
		else
			entry.HP   := GetHP( live );
			entry.Mana := GetMana( live );
			entry.Stam := GetStamina( live );
			entry.Name := OM_CleanName( entry.Kind, live.name );
		endif
		mounts[idx] := entry;
		rec.Mounts := mounts;
	endif

	if( live.isa(POLCLASS_ITEM) )
		PlayObjectCenteredEffectEX( who, FX_SMOKE, 0xa, 0xa, live.color, 4 );
	endif
	OM_RemoveLiveObject( live );
	EraseObjProperty( who, "OmegaMountSerial" );
	EraseObjProperty( who, "OmegaMountId" );
	return 1;
endfunction

// Summons mount id and puts who on it. Spends a rebirth charge if that mount
// died. Caller saves rec. Returns 1 on success.
function OM_Summon( who, byref rec, id )
	if( who.dead )
		SendSysMessage( who, "You cannot do that while dead.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	if( GetEquipmentByLayer(who, LAYER_MOUNT) )
		SendSysMessage( who, "You are already mounted.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	// 2026-12-12: no riding in a Polymorph, Shapeshift, Liche or Wraithform form (the mount put the rider's body
	// back and the form's stats stayed)
	if( GetObjProperty(who, "ActiveForm") || GetObjProperty(who, "IsLiche") )
		SendSysMessage( who, "You cannot ride while transformed.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	var idx := OM_EntryIndex( rec, id );
	if( !idx )
		SendSysMessage( who, "That mount is not on your whistle.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	var mounts := rec.Mounts;
	var entry := mounts[idx];

	var kind := OM_KindElem( entry.Kind );
	if( !kind )
		SendSysMessage( who, "That mount type no longer exists. Please tell a staff member.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	var revived := 0;
	if( entry.Dead )
		if( CInt(rec.Charges) < 1 )
			SendSysMessage( who, OM_EntryLabel(entry) + " has died. Your whistle needs a rebirth charge (use a Rebirth Potion on it).", FONT_NORMAL, OM_ERR_COLOR );
			return 0;
		endif
		revived := 1;
	endif

	var mount := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, OM_OBJ_MOUNTITEM, 1, DEFAULT_LOCATION_ITEM_CREATION_R );
	if( !mount )
		SendSysMessage( who, "Your mount could not be summoned. Please tell a staff member.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	mount.graphic := GetConfigInt( kind, "MountTile" );
	mount.color := OM_EffectiveHue( entry );
	// Life numbers each summon, so a late death event for an earlier summon
	// of this entry (mountevent.src) can't kill the one out now.
	if( entry.Life == error )
		entry.+Life := 0;
	endif
	var life := CInt( entry.Life ) + 1;
	SetObjProperty( mount, "OmegaMountLife", life );
	SetObjProperty( mount, "npctemplate", GetConfigString(kind, "Template") );
	if( entry.Name )
		SetObjProperty( mount, "petname", entry.Name );
	endif
	if( !revived )
		if( CInt(entry.HP) > 0 )
			SetObjProperty( mount, "pethp", CInt(entry.HP) );
		endif
		if( CInt(entry.Mana) > 0 )
			SetObjProperty( mount, "petmana", CInt(entry.Mana) );
		endif
		if( CInt(entry.Stam) > 0 )
			SetObjProperty( mount, "petstamina", CInt(entry.Stam) );
		endif
	endif
	SetObjProperty( mount, "OmegaMountOwner", who.serial );
	SetObjProperty( mount, "OmegaMountId", CInt(entry.Id) );

	if( !EquipItem(who, mount) )
		DestroyItem( mount );
		SendSysMessage( who, "You cannot mount right now.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif

	entry.Life := life;
	if( revived )
		rec.Charges := CInt( rec.Charges ) - 1;
		entry.Dead := 0;
		entry.HP := 0;
		entry.Mana := 0;
		entry.Stam := 0;
	endif
	mounts[idx] := entry;
	rec.Mounts := mounts;
	if( revived )
		SendSysMessage( who, OM_EntryLabel(entry) + " is reborn. Rebirth charges left: " + CInt(rec.Charges) + ".", FONT_NORMAL, OM_MSG_COLOR );
	endif

	SetObjProperty( who, "OmegaMountSerial", mount.serial );
	SetObjProperty( who, "OmegaMountId", CInt(entry.Id) );
	PlayObjectCenteredEffectEX( who, FX_SMOKE, 0xa, 0xa, mount.color, 4 );
	return 1;
endfunction

// Whistle double-click and ".omegamount N": dismiss if a mount is out,
// otherwise summon id. Saves the record. Returns 1 if anything happened.
function OM_ToggleMount( who, byref rec, id )
	set_critical( 1 );
	var fresh := OM_LoadRecord( who );
	if( fresh )
		rec := fresh;
	endif
	// A mount killed a moment ago is marked dead now, before any summon.
	OM_GetLiveMount( who );
	if( OM_ApplyLost(who, rec) )
		OM_SaveRecord( who, rec );
	endif
	if( OM_Dismiss(who, rec) )
		OM_SaveRecord( who, rec );
		set_critical( 0 );
		SendSysMessage( who, "Your mount has been dismissed.", FONT_NORMAL, OM_MSG_COLOR );
		return 1;
	endif
	if( !id )
		set_critical( 0 );
		SendSysMessage( who, "Your whistle has no default mount. Add a mount certificate to it first.", FONT_NORMAL, OM_ERR_COLOR );
		return 0;
	endif
	var done := OM_Summon( who, rec, id );
	if( done )
		OM_SaveRecord( who, rec );
	endif
	set_critical( 0 );
	return done;
endfunction

// Puts a new whistle bound to owner's existing record into owner's backpack
// and destroys the old one wherever it is. Works on offline characters
// (admin use). Returns the new whistle, or 0.
function OM_ReissueWhistle( owner )
	var new_whistle := CreateItemInContainer( owner.backpack, OM_OBJ_WHISTLE, 1 );
	if( !new_whistle )
		return 0;
	endif
	set_critical( 1 );
	var rec := OM_LoadRecordFor( owner.acctname, owner.serial );
	if( !rec )
		rec := OM_NewRecord();
	endif
	var old_whistle := 0;
	if( CInt(rec.Whistle) )
		old_whistle := SystemFindObjectBySerial( CInt(rec.Whistle) );
	endif
	rec.Whistle := new_whistle.serial;
	if( !OM_SaveRecordFor(owner.acctname, owner.serial, rec) )
		set_critical( 0 );
		DestroyItem( new_whistle );
		return 0;
	endif
	SetObjProperty( new_whistle, "OmegaWhistleOwner", owner.serial );
	if( old_whistle and old_whistle.objtype == OM_OBJ_WHISTLE )
		DestroyItem( old_whistle );
	endif
	set_critical( 0 );
	return new_whistle;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Misc
/////////////////////////////////////////////////////////////////////////////

// True when thing is anywhere inside who's backpack (any depth).
function OM_InBackpack( who, thing )
	var holder := thing.container;
	var hops := 0;
	while( holder and hops < 20 )
		if( holder.serial == who.backpack.serial )
			return 1;
		endif
		holder := holder.container;
		hops := hops + 1;
	endwhile
	return 0;
endfunction

function OM_StationNear( who )
	var near := ListItemsNearLocation( who.x, who.y, who.z, OM_STATION_RANGE, who.realm );
	foreach thing in near
		if( thing.objtype == OM_OBJ_STATION_SOUTH or thing.objtype == OM_OBJ_STATION_EAST )
			return thing;
		endif
	endforeach
	return 0;
endfunction

function OM_IsStation( thing )
	if( thing.objtype == OM_OBJ_STATION_SOUTH or thing.objtype == OM_OBJ_STATION_EAST )
		return 1;
	endif
	return 0;
endfunction

/////////////////////////////////////////////////////////////////////////////
//  Mount Dyes (2026-12-03): tiers, colour names, item names
/////////////////////////////////////////////////////////////////////////////

function OM_IsDye( thing )
	if( thing.objtype >= OM_OBJ_DYE_COMMON and thing.objtype <= OM_OBJ_DYE_LEGENDARY )
		return 1;
	endif
	return 0;
endfunction

// 1 common, 2 rare, 3 legendary: the DyeTier CProp, else the objtype.
function OM_DyeTier( dye )
	var tier := CInt( GetObjProperty(dye, "DyeTier") );
	if( tier < 1 or tier > 3 )
		tier := CInt( dye.objtype ) - OM_OBJ_WHISTLE;
	endif
	if( tier < 1 or tier > 3 )
		tier := 1;
	endif
	return tier;
endfunction

function OM_DyeTierName( tier )
	case( CInt(tier) )
		2:	return "Rare";
		3:	return "Legendary";
	endcase
	return "Common";
endfunction

// The hues of one DyeTier block in mountdyes.cfg (plain "Hue <n>" lines,
// written by pythonscripts/_export_mountdye_tiers.py). Returns an array of
// ints. GetConfigIntArray is read natively, so a long tier is cheap.
function OM_TierHues( tier )
	var cfg := ReadConfigFile( OM_DYES_CFG );
	if( !cfg )
		return array{};
	endif
	var elem := FindConfigElem( cfg, CStr(CInt(tier)) );
	if( !elem )
		return array{};
	endif
	var hues := GetConfigIntArray( elem, "Hue" );
	if( !hues )
		return array{};
	endif
	return hues;
endfunction

// Which DyeTier a hue drops as: 1 common, 2 rare, 3 legendary, 0 not a
// Mount Dye colour.
function OM_HueRarity( hue )
	hue := CInt( hue );
	var tier;
	for( tier := 3; tier >= 1; tier := tier - 1 )
		if( hue in OM_TierHues(tier) )
			return tier;
		endif
	endfor
	return 0;
endfunction

// .mountdyerarity labels (datafile OM_RARITY_DATAFILE, element "Labels",
// prop "Pairs": hue, code, hue, code... for non-Common hues only). Code per
// hue: 0 doesn't drop, 1 Common (never stored), 2 Rare, 3 Legendary.
function OM_OpenRarityElem()
	var df := OpenDataFile( OM_RARITY_DATAFILE );
	if( !df )
		CreateDataFile( OM_RARITY_DATAFILE, DF_KEYTYPE_STRING );
		df := OpenDataFile( OM_RARITY_DATAFILE );
	endif
	if( !df )
		return 0;
	endif
	var elem := df.FindElement( "Labels" );
	if( !elem )
		elem := df.CreateElement( "Labels" );
	endif
	return elem;
endfunction

// hue -> code for every labelled hue that isn't Common.
// 2026-12-22: with nothing saved yet the labels start as mountdyes.cfg has them,
// so an export after the first change keeps the tiers.
function OM_LoadRarityLabels()
	var labels := dictionary{};
	var saved := 0;
	var elem := OM_OpenRarityElem();
	if( elem )
		var pairs := elem.GetProp( "Pairs" );
		if( pairs )
			saved := 1;
			var pair_idx;
			for( pair_idx := 1; pair_idx < pairs.size(); pair_idx := pair_idx + 2 )
				labels[CInt(pairs[pair_idx])] := CInt( pairs[pair_idx + 1] );
			endfor
		endif
	endif
	UnloadDataFile( OM_RARITY_DATAFILE );
	if( !saved )
		var tiers := OM_ConfiguredTiers();
		var hue;
		for( hue := 1; hue <= OM_MAX_HUE; hue := hue + 1 )
			if( !tiers.Exists(hue) )
				labels[hue] := 0;
			elseif( tiers[hue] != 1 )
				labels[hue] := tiers[hue];
			endif
		endfor
	endif
	return labels;
endfunction

function OM_SaveRarityLabels( byref labels )
	var hues := labels.keys();
	hues.sort();
	var pairs := array{};
	foreach hue in hues
		pairs.append( CInt(hue) );
		pairs.append( CInt(labels[hue]) );
	endforeach
	var elem := OM_OpenRarityElem();
	var ok := 0;
	if( elem )
		ok := elem.SetProp( "Pairs", pairs );
	endif
	UnloadDataFile( OM_RARITY_DATAFILE );
	return ok;
endfunction

function OM_RarityLabelOf( byref labels, hue )
	if( labels.Exists(hue) )
		return CInt( labels[hue] );
	endif
	return 1;
endfunction

// hue -> tier (1-3) for every hue in mountdyes.cfg's DyeTier lists, i.e. what
// the running shard actually drops (cfg files are cached until a restart).
function OM_ConfiguredTiers()
	var tiers := dictionary{};
	var tier;
	for( tier := 1; tier <= 3; tier := tier + 1 )
		foreach hue in ( OM_TierHues(tier) )
			tiers[CInt(hue)] := tier;
		endforeach
	endfor
	return tiers;
endfunction

// Display name of a rarity code (0 = does not drop).
function OM_RarityName( code )
	case( CInt(code) )
		1:	return "Common";
		2:	return "Rare";
		3:	return "Legendary";
	endcase
	return "Doesn't drop";
endfunction

// Colour name for a hue: a "HueNames Custom" line in mountdyes.cfg
// (H<hue> <name>) wins, then huenames.cfg (generated from the client's
// hues.mul), else "". Both are direct lookups.
function OM_HueName( hue )
	hue := CInt( hue );
	if( hue < 1 )
		return "";
	endif
	var colour_name := OM_HueNameFrom( OM_DYES_CFG, "Custom", hue );
	if( !colour_name )
		colour_name := OM_HueNameFrom( OM_HUENAMES_CFG, "All", hue );
	endif
	return colour_name;
endfunction

function OM_HueNameFrom( cfg_name, elem_key, hue )
	var cfg := ReadConfigFile( cfg_name );
	if( !cfg )
		return "";
	endif
	var elem := FindConfigElem( cfg, elem_key );
	if( !elem )
		return "";
	endif
	var colour_name := GetConfigString( elem, "H" + hue );
	if( !colour_name )
		return "";
	endif
	return colour_name;
endfunction

// 2026-12-04: a Mount Dye in a random droppable hue - any hue on the three
// DyeTier lists, each equally likely, so a tier's odds follow its list size.
// Made in who's backpack as that tier's dye (bottle, rarity). Used by the
// vanity shop's Random Mount Dye (1 token). Returns the dye or an error.
function OM_CreateRandomDye( who )
	var tiers := array{ OM_TierHues(1), OM_TierHues(2), OM_TierHues(3) };
	var total := tiers[1].size() + tiers[2].size() + tiers[3].size();
	if( total < 1 )
		return error{ "errortext" := "No Mount Dye colours are set up yet." };
	endif
	var roll := RandomInt( total ) + 1;
	var tier;
	for( tier := 1; tier <= 3; tier := tier + 1 )
		if( roll <= tiers[tier].size() )
			break;
		endif
		roll := roll - tiers[tier].size();
	endfor
	if( tier > 3 )
		tier := 3;
		roll := tiers[3].size();
	endif
	var hue := CInt( tiers[tier][roll] );
	var desc := GetItemDescriptor( OM_OBJ_DYE_COMMON + tier - 1 );
	desc.Color := hue;
	var dye := CreateItemInBackpack( who, desc, 1 );
	if( !dye )
		return dye;
	endif
	OM_NameDye( dye );
	var colour_name := OM_HueName( hue );
	if( colour_name )
		colour_name := " (" + colour_name + ")";
	endif
	SendSysMessage( who, "You got a " + OM_DyeTierName(tier) + " Mount Dye: hue " + hue + colour_name + ".", FONT_NORMAL, OM_MSG_COLOR );
	return dye;
endfunction

// "Mount Dye - Hue 1153". Call after the dye's colour is set.
function OM_NameDye( dye )
	var hue := CInt( dye.color );
	if( hue )
		SetName( dye, "Mount Dye - Hue " + hue );
	else
		SetName( dye, "Mount Dye" );
	endif
	IncRevision( dye );
endfunction

// 2026-12-04: after a hue is unlocked or removed, make the client ask again
// for the mouseover ("Collected" / "Not collected") of every Mount Dye of
// that hue in who's backpack, bags inside it included. Dyes elsewhere
// correct themselves at the next login.
function OM_RefreshDyeTooltips( who, hue )
	if( !who.backpack )
		return 0;
	endif
	var contents := EnumerateItemsInContainer( who.backpack );
	foreach thing in contents
		if( OM_IsDye(thing) and CInt(thing.color) == CInt(hue) )
			IncRevision( thing );
		endif
	endforeach
	return 1;
endfunction

function OM_CountTokens( who )
	var total := 0;
	var contents := EnumerateItemsInContainer( who.backpack );
	foreach thing in contents
		if( thing.objtype == OM_OBJ_TOKEN )
			total := total + thing.amount;
		endif
	endforeach
	return total;
endfunction

function OM_TakeTokens( who, amount )
	if( OM_CountTokens(who) < amount )
		return 0;
	endif
	var left := amount;
	var contents := EnumerateItemsInContainer( who.backpack );
	foreach thing in contents
		if( left > 0 and thing.objtype == OM_OBJ_TOKEN )
			var take := Min( thing.amount, left );
			if( SubtractAmount(thing, take) )
				left := left - take;
			endif
		endif
	endforeach
	return ( left <= 0 );
endfunction
