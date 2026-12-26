use npc;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/starteqp";
include "include/npcspawncolor";	// 2026-12-09: colorlist / colorrange spawn hue (ApplySpawnHue)
include "include/paragonread";	// 2026-12-11: ParagonFleePoint / ParagonCasts
include ":spawnpoint:customnpc";
include "include/random";
include "include/randname";

set_critical(0);
var speech;
var master;
var spells := {};
var me := self();

var cast_pct;
var num_casts;
var saywords := 1;
var summons := 3;

var will_cast;
var flee_point;

var speechelem := NpcDescElem( me.npctemplate );
speech := getconfigstring(speechelem, "speech") ;
spells := GetConfigStringArray( speechelem, "spell" );
cast_pct := speechelem.cast_pct;
num_casts  := speechelem.num_casts;	// 2026-12-05: casts allowed per fight (spellcombatevent.inc); unset = unlimited. count_casts removed.
num_casts  := ParagonCasts( me, num_casts );	// 2026-12-11: a paragon gets more casts where the template caps them
saywords := speechelem.saywords;
if (!cast_pct)
        cast_pct := 50;	// 2026-12-06: % chance per 2 s check that a spell goes off; 50 = the old fixed rate (~15 casts a minute)
endif
flee_point := speechelem.flee_point;
if (!flee_point)
        flee_point := 10;
endif
flee_point := ParagonFleePoint( me, flee_point );	// 2026-12-11: a paragon never flees (include/paragonread)

if(GetObjProperty(me, "Champion"))
	me.title_guild := "Champion";
endif

var ammotype;
var ammoamount;
var theammo := NpcDescElem( me.npctemplate ).ammotype;	// 2026-12-24: the bow AIs ask whether there is ammunition; true on restarts too
if (!me.backpack)
	var newbackpack := CreateItemAtLocation(me.x, me.y, me.z, 0xe75, 1, me.realm);
	EquipItem(me, newbackpack);
	ApplySpawnHue( me, NpcDescElem( me.npctemplate ) );	// 2026-12-09: colorlist / colorrange, also sets truecolor (include/npcspawncolor)
	if (NpcDescElem( me.npctemplate ).dress)
		var parms := {};
		parms[1]:= me;
		parms[2]:= NpcDescElem( me.npctemplate ).dress;
		start_script("::/misc/dressme", parms);
	elseif (GetObjProperty(me, "customnpc"))
		foreach item in ListEquippedItems(me)
			if (item != newbackpack)
				Destroyitem(item);
			endif
		endforeach
		DressNPCCustom(me);
	elseif (NpcDescElem( me.npctemplate ).equip)
    		EquipFromTemplate(me, NpcDescElem( me.npctemplate ).equip);
	endif

	if( me.name["<random>"] )
		if ((me.graphic == 400) or (me.graphic == 401))
			me.gender := Random(2);
			me.graphic := 400 + me.gender;
		endif
		SetName ( me , RandomName( me ) );
	endif

	if ( NpcDescElem( me.npctemplate ).mount )
		var mymount := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, 0x1F021, 1, DEFAULT_LOCATION_ITEM_CREATION_R);
		var mountparms := splitwords(NpcDescElem( me.npctemplate ).mount);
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

	// 2026-12-24: ammunition only at the first start, as in archersetup
	if (NpcDescElem( me.npctemplate ).ammotype)
		ammotype := NpcDescElem( me.npctemplate ).ammotype;
		if (ammotype)
	       		ammoamount := NpcDescElem( me.npctemplate ).ammoamount;
			if (!ammoamount)
				ammoamount := 30;
			endif
			theammo := createiteminbackpack(me, ammotype, ammoamount);
		endif
	endif

endif
