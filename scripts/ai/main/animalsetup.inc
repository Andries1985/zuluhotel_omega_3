use npc;
use cfgfile;


include "include/random";
include "include/randname";
include "include/anchors";
include "include/paragonread";	// 2026-12-11: ParagonFleePoint / ParagonCasts

var me := self();

var flee_point;

drop_anchor(me);

var npccfg := readconfigfile("::npcdesc"); // 2026-10-29: "::" so a package script reads config/, not its own package config (ZH2.5 1.1.5 port)
var speechelem := npccfg[me.npctemplate];
flee_point := speechelem.flee_point;
if (!flee_point)
        flee_point := 10;
endif
flee_point := ParagonFleePoint( me, flee_point );	// 2026-12-11: a paragon never flees (include/paragonread)

if (!me.backpack)
	var newbackpack := CreateItemAtLocation(me.x, me.y, me.z, 0xe75, 1, me.realm);
	EquipItem(me, newbackpack);
	if (npccfg[me.npctemplate].colorrange)
		var parms := splitwords(npccfg[me.npctemplate].colorrange);
		me.color := Random(cint(parms[2]) - cint(parms[1]))+cint(parms[1]);
	endif
endif

if( me.name["<random>"] )
	SetName ( me , RandomName( me ) );
endif
