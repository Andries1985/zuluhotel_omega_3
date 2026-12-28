use npc;
use uo;
use cfgfile;
use vitals;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/constants/locations";
include "include/constants/propids";
include "include/random";

// 2026-09-30: the psub template field is gone (only healer ever set it, to 20); every leash uses
// this: % chance per tile past dstart that a step further away fails.
const ANCHOR_PSUB := 10;

function drop_anchor(me)

        // assumes that var me = npc::self


        var dstart := NpcDescElem( me.npctemplate ).dstart;

        if (dstart)
                SetAnchor(me.x, me.y, dstart, ANCHOR_PSUB);
        endif

endfunction

// 2026-12-15: ties an NPC to the spawnpoint it came from (CProp "Anchor", set by the spawnpoint), not to the spot it happens to
// stand on: with that, every restart moved its post a little. Puts it back when it is further away than that already.
// Returns 0 when it has no spawnpoint.
function AnchorToSpawnpoint(me, leash, leash_psub)

        var post := GetObjProperty(me, PROPID_MOBILE_ANCHOR);
        if (TypeOf(post) != "Array")
                return 0;
        endif
        if (post[6] && post[6] != me.realm)
                return 0;
        endif
        if (CoordinateDistance(me.x, me.y, post[1], post[2]) > leash)
                MoveObjectToLocation(me, post[1], post[2], post[5], me.realm, MOVEOBJECT_FORCELOCATION);
        endif
        SetAnchor(post[1], post[2], leash, leash_psub);
        return 1;

endfunction

function InitTownBounds()
        var me := Self();

        // 2026-12-23: an area spawner is still looking for a spot and this one waits at the holding place, which is no town. It
        // went to jail from there and died. The spawner starts this script again once it stands where it belongs.
        while (GetObjProperty(me, "#AreaPlacing"))
                Sleep(5);
        endwhile

        UnloadConfigFile("regions");

        var spawnpoint_serial := GetObjProperty(me, PROPID_MOBILE_SPAWNPOINT_SERIAL);
        var home_x;
        var home_y;
        var home_z;
        var home_realm;
        var home_region_name;

        if (spawnpoint_serial)
                var spawnpoint := SystemFindObjectBySerial(CInt(spawnpoint_serial));
                if (spawnpoint)
                        home_x := spawnpoint.x;
                        home_y := spawnpoint.y;
                        home_z := spawnpoint.z;
                        home_realm := spawnpoint.realm;
                        home_region_name := GetRegionName(spawnpoint);
                else
                        home_x := me.x;
                        home_y := me.y;
                        home_z := me.z;
                        home_realm := me.realm;
                        home_region_name := GetRegionName(me);
                endif
        else
                home_x := me.x;
                home_y := me.y;
                home_z := me.z;
                home_realm := me.realm;
                home_region_name := GetRegionName(me);
        endif

        SetObjProperty(me, "TownHomeX", home_x);
        SetObjProperty(me, "TownHomeY", home_y);
        SetObjProperty(me, "TownHomeZ", home_z);
        SetObjProperty(me, "TownHomeRealm", home_realm);
        SetObjProperty(me, "TownHomeRegion", home_region_name);

        if (!home_region_name)
                SendToJailAndRespawn();
                return 0;
        endif

        var regions_cfg := ReadConfigFile("::regions/regions");
        var region_elem := FindConfigElem(regions_cfg, home_region_name);
        var region_type := "";
        if (region_elem)
                region_type := Lower(GetConfigString(region_elem, "Type"));
        endif
        // 2026-12-23: AreaTownsfolk = put here by an area spawner, which may also fill a farm, a chapel or an inn
        if (region_type != "city" and !GetObjProperty(me, "AreaTownsfolk"))
                SendToJailAndRespawn();
                return 0;
        endif

        return 1;
endfunction

function IsInsideHomeTown()
        var me := Self();

        var home_realm := GetObjProperty(me, "TownHomeRealm");
        var home_region_name := GetObjProperty(me, "TownHomeRegion");

        if (!home_realm or !home_region_name)
                return 0;
        endif

        if (me.realm != home_realm)
                return 0;
        endif

        var current_region := GetRegionName(me);
        if (current_region != home_region_name)
                return 0;
        endif

        var regions_cfg := ReadConfigFile("::regions/regions");
        var region_elem := FindConfigElem(regions_cfg, home_region_name);
        var region_type := "";
        if (region_elem)
                region_type := Lower(GetConfigString(region_elem, "Type"));
        endif

        return (region_type == "city" or GetObjProperty(me, "AreaTownsfolk"));
endfunction

// 2026-12-24: GetStandingHeight hands back a struct, and CInt() of that was always 0, so the way home failed in every town
// above height 0. A spot far above home (a roof, a cliff) is refused too.
function PlaceAtHome(byref who, spot_x, spot_y, home_z, home_realm)
        var stand := GetStandingHeight(spot_x, spot_y, home_z, home_realm);
        if (TypeOf(stand) != "Struct")
                return 0;
        endif
        if (stand.z > home_z + 10)
                return 0;
        endif
        if (!MoveObjectToLocation(who, spot_x, spot_y, stand.z, home_realm, MOVEOBJECT_NORMAL))
                return 0;
        endif
        return 1;
endfunction

function EnforceTownBounds(from_combat)
        var me := Self();

        if (IsInsideHomeTown())
                return 1;
        endif

        if (from_combat)
                SendToJailAndRespawn();
                return 0;
        endif

        var home_x := CInt(GetObjProperty(me, "TownHomeX"));
        var home_y := CInt(GetObjProperty(me, "TownHomeY"));
        var home_z := CInt(GetObjProperty(me, "TownHomeZ"));
        var home_realm := GetObjProperty(me, "TownHomeRealm");
        var try_x;
        var try_y;
        var moved := 0;
        var i;

        if (!home_realm)
                SendToJailAndRespawn();
                return 0;
        endif

        moved := PlaceAtHome(me, home_x, home_y, home_z, home_realm);

        for (i := 1; i <= 10; i := i + 1)
                if (moved)
                        break;
                endif

                try_x := home_x + (Random(41) - 20);
                try_y := home_y + (Random(41) - 20);
                moved := PlaceAtHome(me, try_x, try_y, home_z, home_realm);
        endfor

        if (!moved)
                SendToJailAndRespawn();
                return 0;
        endif

        return 1;
endfunction

function WanderWithinTown()
        var me := Self();
        me := me;

        if (!EnforceTownBounds(0))
                return;
        endif

        TryOpenNearbyNpcDoors();
        Wander();
        EnforceTownBounds(0);
endfunction

function TryOpenNearbyNpcDoors()
        var me := Self();
        start_script("::/misc/npcdoor", me);
endfunction

function SendToJailAndRespawn()
        var me := Self();

        MoveObjectToLocation(
                me,
                DEFAULT_LOCATION_JAIL_X,
                DEFAULT_LOCATION_JAIL_Y,
                DEFAULT_LOCATION_JAIL_Z,
                DEFAULT_LOCATION_JAIL_R,
                MOVEOBJECT_FORCELOCATION
        );
        me.kill();
endfunction