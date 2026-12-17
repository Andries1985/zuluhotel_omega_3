// include "include/starteqp";
include ":spawnpoint:customnpc";
include "include/npcspawncolor";	// 2026-12-09: colorlist / colorrange spawn hue (ApplySpawnHue)
include "include/paragonread";	// 2026-12-17: ParagonFleePoint

	set_critical(0);
	var me := self();
	var flee_point := ParagonFleePoint( me, 10 );	// 2026-12-17: bosses and paragons among the fire breathers stand their ground
	drop_anchor(me);

	if (!me.backpack)
		var npccfg := readconfigfile("::npcdesc"); // 2026-10-29: "::" so a package script reads config/, not its own package config (ZH2.5 1.1.5 port)
		var newbackpack := CreateItemAtLocation( DEFAULT_LOCATION_ITEM_CREATION_X, DEFAULT_LOCATION_ITEM_CREATION_Y, DEFAULT_LOCATION_ITEM_CREATION_Z, 0xe75, 1, DEFAULT_LOCATION_ITEM_CREATION_R );
		EquipItem(me, newbackpack);
		ApplySpawnHue( me, npccfg[me.npctemplate] );	// 2026-12-09: colorlist / colorrange, also sets truecolor (include/npcspawncolor)

		if (npccfg[me.npctemplate].Name == "a Horse")
			if(!GetObjProperty(me, "nocut"))
				if(Random(100000) > 90000)
					me.color := Random(1050)+1;
					me.truecolor := me.color;	// 2026-12-17: a dispel turned it back into a plain horse
					setobjproperty(me,"color",me.color); 
				endif
			endif
		endif

		if( me.name["<random>"] )
			SetName ( me , RandomName( me ) );
		endif

		// custom npc dress
			if (GetObjProperty(me, "customnpc"))
			foreach item in ListEquippedItems(me)
				if (item != newbackpack)
					Destroyitem(item);
				endif
			endforeach
			DressNPCCustom(me);
		endif
		// MagicalEquip(me);

	endif
