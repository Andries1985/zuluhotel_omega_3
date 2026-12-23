// include "include/starteqp";
use uo;
use os;
use npc;
include "include/npcspawncolor";	// 2026-12-09: colorlist / colorrange spawn hue (ApplySpawnHue)
include "include/paragonread";	// 2026-12-11: ParagonFleePoint / ParagonCasts
include "include/townsfolkrace";	// 2026-12-19: gargoyle townsfolk (CProp Race) for the actor and artist copies


set_critical(0);
var speech;
var ammotype;
var ammoamount;
var theammo;

var master;
var spells := {};
var me := self();

var cast_pct;
var num_casts;
var saywords := 1;
var summons := 3;

var graphics;
var num_changes;
var will_cast;
var will_breathe;
var flee_point;

	drop_anchor(me);

var npccfg := readconfigfile("::npcdesc"); // 2026-10-29: "::" so a package script reads config/, not its own package config (ZH2.5 1.1.5 port)
var speechelem := npccfg[me.npctemplate];
speech := getconfigstring(speechelem, "speech") ;
spells := GetConfigStringArray( speechelem, "spell" );
cast_pct := speechelem.cast_pct;
num_casts  := speechelem.num_casts;	// 2026-12-05: casts allowed per fight (spellcombatevent.inc); unset = unlimited. count_casts removed.
num_casts  := ParagonCasts( me, num_casts );	// 2026-12-11: a paragon gets more casts where the template caps them
var equipname := speechelem.equip;
saywords := speechelem.saywords;
if (!cast_pct)
        cast_pct := 50;	// 2026-12-06: % chance per 2 s check that a spell goes off; 50 = the old fixed rate (~15 casts a minute)
endif
flee_point := speechelem.flee_point;
if (!flee_point)
        flee_point := 10;
endif
flee_point := ParagonFleePoint( me, flee_point );	// 2026-12-11: a paragon never flees (include/paragonread)
var mybow := npccfg[me.npctemplate].missileweapon;
if (!me.backpack)
	if( me.name["<random>"] )
		if( TFR_Race( me ) )	// 2026-12-19: a townsperson with a race (CProp Race): the race's body, elf or gargoyle or human, male or female
			me.gender := Random(2);
			TFR_SetBody( me );
		elseif ((me.graphic == 400) or (me.graphic == 401))
			me.gender := Random(2);
			me.graphic := 400 + me.gender;
		endif
	endif
	var newbackpack := CreateItemAtLocation(me.x, me.y, me.z, 0xe75,1,me.realm);
	EquipItem(me, newbackpack);
	ApplySpawnHue( me, npccfg[me.npctemplate] );	// 2026-12-09: colorlist / colorrange, also sets truecolor (include/npcspawncolor)
	if( TFR_IsGargoyle( me ) )	// 2026-12-19: gargish clothes in the template's dress style; a human outfit would not show on the gargoyle body
		var tfr_style := npccfg[me.npctemplate].dress;
		if( !tfr_style )
			tfr_style := "rich";
		endif
		TFR_Dress( me, tfr_style );
	elseif (npccfg[me.npctemplate].dress)
		var parms := {};
		parms[1]:= me;
		parms[2]:= npccfg[me.npctemplate].dress;
		start_script("::/misc/dressme", parms);
	elseif (npccfg[me.npctemplate].equip)
    		EquipFromTemplate(me, npccfg[me.npctemplate].equip);
	elseif (equipname)
        	equipfromtemplate(me, equipname);
	elseif (npccfg[me.npctemplate].ammotype)
		ammotype := npccfg[me.npctemplate].ammotype;
		if (ammotype)
        		if (me.backpack)
                		destroyitem(me.backpack);
        		endif
				if(mybow)
        			equipfromtemplate(me, mybow);
				endif
        		ammoamount := npccfg[me.npctemplate].ammoamount;
			if (!ammoamount)
				ammoamount := 30;
			endif
			theammo := createiteminbackpack(me, ammotype, ammoamount);
		endif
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
if( me.name["<random>"] )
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
		me.name := tname;
		me.title_suffix := ttitle;
	else
		me.name := RandomName(me);
	endif
endif

if( TFR_Race( me ) )	// 2026-12-19: keeps a townsperson's race body (elf, gargoyle or human) and gender
	TFR_SetBody( me );
elseif ((me.graphic == 400) or (me.graphic == 401))
	me.graphic := 400 + me.gender;
elseif( !GetObjProperty( me, "EitherSex" ) and !GetObjProperty( me, "TwoShapes" ) )	// 2026-12-22: a dressed gargoyle or human keeps the body modsetup.inc gave it, man or woman; the First Wolf the shape he is in
	me.graphic := me.trueobjtype;
endif
