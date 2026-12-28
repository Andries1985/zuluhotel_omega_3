use uo;
use os;
use basic;

include "include/myutil";
include "include/attributes";
include "include/client";
include "include/constants/locations";

//function returns 0 if the animal couldn't be created and/or
//if the mount wasn't destroyed; otherwise the new animal (2026-12-03: was 1,
//so callers like hunger.src's "goes wild" could never act on the animal)

function dismount( me, mount := 0 )

	set_critical(1);

	if( !mount )
		if( !me )
			set_critical(0);
			return 0;
		else
			if( !me.corpseType )
				mount := GetEquipmentByLayer( me, LAYER_MOUNT );
			else
				mount := FindObjtypeInContainer(me, 0x1f021, FINDOBJTYPE_ROOT_ONLY);
			endif
		endif
	endif

	if( !mount )
		set_critical(0);
		return 0;
	endif

	var critter := GetObjProperty( mount, "npctemplate" );
	if( !critter )
		critter := "horse";
	endif

	var animal := CreateNpcFromTemplate(critter, me.x, me.y, me.z, 0, me.realm);
	if( !animal )
		// Death tiles can fail NPC spawn; fallback to relocation coords.
		animal := CreateNpcFromTemplate(
			critter,
			DEFAULT_LOCATION_NPC_RELOCATION_X,
			DEFAULT_LOCATION_NPC_RELOCATION_Y,
			DEFAULT_LOCATION_NPC_RELOCATION_Z,
			0,
			DEFAULT_LOCATION_NPC_RELOCATION_R
		);
	endif
	if( !animal )
		Print( "dismount(): failed to spawn mount npc template '"+CStr(critter)+"' near "+CStr(me.x)+","+CStr(me.y)+","+CStr(me.z)+" in realm "+CStr(me.realm) );
		set_critical(0);
		return 0;
	endif

	SetObjProperty(animal, "nocut", 1);
	SetObjProperty(animal, "noloot", 1);

	// 2026-12-03 Omega Mounts: the walking mount keeps its owner and entry id,
	// and the owner's live-mount pointer follows it to the new NPC serial.
	var om_owner := CInt( GetObjProperty( mount, "OmegaMountOwner" ) );
	if( om_owner )
		SetObjProperty( animal, "OmegaMountOwner", om_owner );
		SetObjProperty( animal, "OmegaMountId", CInt( GetObjProperty( mount, "OmegaMountId" ) ) );
		SetObjProperty( animal, "OmegaMountLife", CInt( GetObjProperty( mount, "OmegaMountLife" ) ) );
		SetObjProperty( animal, "OmegaMount", 1 );	// 2026-12-06: was DonatorMount
		var om_master := SystemFindObjectBySerial( om_owner, SYSFIND_SEARCH_OFFLINE_MOBILES );
		if( om_master )
			SetObjProperty( om_master, "OmegaMountSerial", animal.serial );
		endif
	endif

	// 2026-12-03: mount hunger (hunger.src) carries over to the walking pet.
	if( GetObjProperty( mount, "hunger" ) != error )
		SetObjProperty( animal, "hunger", CInt( GetObjProperty( mount, "hunger" ) ) );
	endif

	// 2026-12-24: a feeding timer that is still running carries over too
	var feed_timer := CInt( GetObjProperty( mount, "freetime" ) );
	if( feed_timer > ReadGameClock() )
		SetObjProperty( animal, "freetime", feed_timer );
	endif

	animal.color := mount.color;
	SetObjProperty( animal, "color", mount.color );

	if (GetObjProperty(mount, "petname"))
		animal.name := GetObjProperty(mount, "petname");
	endif

	if (Getobjproperty(mount,"pethp"))
		SetHP(animal,  Getobjproperty(mount,"pethp"));
	endif
	
	if (Getobjproperty(mount,"petmana"))
		SetMana(animal, Getobjproperty(mount,"petmana"));
	endif

	if (Getobjproperty(mount,"petstamina"))
		SetStamina(animal, Getobjproperty(mount,"petstamina"));
	endif

	if( me )
		if( me.corpseType )
			SetObjProperty(animal, "master", me.serial );
			var master := SystemFindObjectBySerial( CInt(GetObjProperty( me, "whose" )) );
			if( master )
				animal.script := "tamed";
				animal.setmaster( master );
			endif
			MoveObjectToLocation( animal, me.x, me.y, me.z, me.realm, MOVEOBJECT_FORCELOCATION );
			animal.facing := me.facing;
			RestartScript(animal);
		elseif( !me.npctemplate )
			SetObjProperty( animal, "master", me.serial );
			animal.setmaster( me );
			animal.script := "tamed";
			MoveObjectToLocation( animal, me.x, me.y, me.z, me.realm, MOVEOBJECT_FORCELOCATION );
			animal.facing := me.facing;
			RestartScript(animal);
		endif
	else
		SetObjProperty(animal,"killme",1);
	endif



	if (DestroyItem( mount ))
		set_critical(0);
		return animal;
	else
		set_critical(0);
		return 0;
	endif

endfunction