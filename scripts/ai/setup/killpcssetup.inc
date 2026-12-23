// include "include/starteqp";
include ":spawnpoint:customnpc";
include "include/npcspawncolor";	// 2026-12-09: colorlist / colorrange spawn hue (ApplySpawnHue)
include "include/paragonread";	// 2026-12-11: ParagonFleePoint / ParagonCasts
include "ai/setup/modsetup";
set_critical(0);
var me := self();

var npccfg := readconfigfile("::npcdesc"); // 2026-10-29: "::" so a package script reads config/, not its own package config (ZH2.5 1.1.5 port)
var speechelem := npccfg[me.npctemplate];
var flee_point := speechelem.flee_point;
if (!flee_point)
        flee_point := 10;
endif
flee_point := ParagonFleePoint( me, flee_point );	// 2026-12-11: a paragon never flees (include/paragonread)

if(GetObjProperty(me, "Champion"))
	me.title_guild := "Champion";
endif

if (!me.backpack)
	var newbackpack := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, 0xe75,1, DEFAULT_LOCATION_ITEM_CREATION_R );
	EquipItem(me, newbackpack);
	if (!GetObjProperty(me, "customnpc"))
		ApplySpawnHue( me, npccfg[me.npctemplate] );	// 2026-12-09: colorlist / colorrange, also sets truecolor (include/npcspawncolor)
	endif
	if (npccfg[me.npctemplate].dress)
		var parms := {};
		parms[1]:= me;
		parms[2]:= npccfg[me.npctemplate].dress;
		start_script("::/misc/dressme", parms);
	elseif (GetObjProperty(me, "customnpc"))
		foreach item in ListEquippedItems(me)
			if (item != newbackpack)
				Destroyitem(item);
			endif
		endforeach
		DressNPCCustom(me);
	elseif (npccfg[me.npctemplate].equip)
    		EquipFromTemplate(me, npccfg[me.npctemplate].equip);
	endif

	if( me.name["<random>"] )
		if ((me.graphic == 400) or (me.graphic == 401))
			me.gender := Random(2);
			me.graphic := 400 + me.gender;
		endif
		if (npccfg[me.npctemplate].title)
			var title := Random(20);
			var ttitle := "";

			case (title) 
        	  	0: ttitle := "";
          		1: ttitle := " the townsperson";
	          	2: ttitle := " the farmer";
        	  	3: ttitle := " the sailor";
	          	4: ttitle := " the drunkard";
	          	5: ttitle := " the wanderer";
	          	6: ttitle := " the villager";
	          	7: ttitle := " the gypsie";
	          	8: ttitle := " the vagabond";
	          	9: ttitle := " the laborer";
        		default: ttitle := "";
			endcase
			var tname := randomname(me);
			setname(me, tname + ttitle);
		else
			SetName ( me , RandomName( me ) );
		endif
	endif

	if ( npccfg[me.npctemplate].mount )
		var mymount := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, 0x1F021, 1, DEFAULT_LOCATION_ITEM_CREATION_R );
		var mountparms := splitwords(npccfg[me.npctemplate].mount);
		mymount.graphic := cint(mountparms[1]);
		mymount.color := cint(mountparms[2]);
		EquipItem(me, mymount);
	endif

	// 2026-12-21: worn gear shows but is never looted: CProp WornNoLoot marks every worn item noloot (misc/death destroys noloot items)
	if( GetObjProperty( me, "WornNoLoot" ) )
		foreach wnl_item in ListEquippedItems( me )
			if( wnl_item != me.backpack )
				SetObjProperty( wnl_item, "noloot", 1 );
			endif
		endforeach
	endif

	// MagicalEquip(me);

endif
