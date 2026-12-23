// strikes.inc -- things a boss puts down that players strike (2026-12-22): item 0x400102. A swing or a shot takes 1 of its 1000 health and
// notes who it was in #HitBy (pkg/systems/combat/hooks/omegaattack.inc); a double click from 2 tiles counts as a blow once a second
// (striketap.src). The fight's own script looks at it and takes it away; thing.src does when its maker dies or its time is up.

const STRIKE_THING := 0x400102;

function StrikeThing( sk_by, sk_name, sk_graphic, sk_hue, sk_x, sk_y, sk_z, sk_secs )

	var sk_desc := GetItemDescriptor( STRIKE_THING );
	sk_desc.CProps.Insert( "ThingKind", "prop" );
	sk_desc.CProps.Insert( "ThingOwner", CInt( sk_by.serial ) );
	sk_desc.CProps.Insert( "ThingSecs", sk_secs );
	var sk_item := CreateItemAtLocation( sk_x, sk_y, sk_z, sk_desc, 1, sk_by.realm );
	if( !sk_item )
		return 0;
	endif
	sk_item.graphic := sk_graphic;
	sk_item.color := sk_hue;
	SetName( sk_item, sk_name );
	return sk_item;

endfunction

function StrikeBlows( sk_item )

	return 1000 - CInt( sk_item.hp );

endfunction

// Who struck it last: a player, or a pet's master. 0 for nobody.
function StrikeBy( sk_item )

	var sk_who := SystemFindObjectBySerial( CInt( GetObjProperty( sk_item, "#HitBy" ) ) );
	if( !sk_who )
		return 0;
	endif
	if( sk_who.isA( POLCLASS_NPC ) )
		sk_who := SystemFindObjectBySerial( CInt( GetObjProperty( sk_who, "master" ) ) );
	endif
	if( !sk_who )
		return 0;
	endif
	return sk_who;

endfunction

function StrikeGone( sk_items )

	foreach sk_item in sk_items
		if( sk_item.serial )
			DestroyItem( sk_item );
		endif
	endforeach
	return 1;

endfunction

// 1 while the boss is there and alive.
function StrikeAlive( sk_by )

	if( !sk_by )
		return 0;
	endif
	return !sk_by.dead;

endfunction

// Holds a boss where he is for some seconds. AbilityHeld: a shard stop in between does not leave him frozen (ai/setup/modsetup.inc).
function StrikeStun( sk_by, sk_secs )

	SetObjProperty( sk_by, "AbilityHeld", 1 );
	sk_by.frozen := 1;
	OrcStunMark( sk_by, sk_secs + 1 );	// 2026-12-22: no blows and no abilities either (orchurt.inc)
	Sleep( sk_secs );
	if( sk_by )
		EraseObjProperty( sk_by, "#Dazed" );
		sk_by.frozen := 0;
		EraseObjProperty( sk_by, "AbilityHeld" );
	endif
	return 1;

endfunction

// A helper of the boss: drops nothing, leaves with him.
function StrikeHelper( sk_by, sk_template, sk_x, sk_y, sk_z )

	var sk_npc := CreateNpcFromTemplate( sk_template, sk_x, sk_y, sk_z, 0, sk_by.realm );
	if( !sk_npc )
		return 0;
	endif
	SetObjProperty( sk_npc, "LeaderSerial", CInt( sk_by.serial ) );
	SetObjProperty( sk_npc, "noloot", 1 );
	RestartScript( sk_npc );
	return sk_npc;

endfunction

// Takes a helper away without a corpse.
function StrikeDismiss( sk_npc )

	if( !sk_npc )
		return 0;
	endif
	if( sk_npc.dead )
		return 0;
	endif
	SetObjProperty( sk_npc, "guardkill", 1 );
	return sk_npc.kill();

endfunction
