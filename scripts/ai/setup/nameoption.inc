// nameoption.inc -- 2026-12-15: NameOption lines in an npcdesc template: one is picked the first time the NPC starts and replaces
// its Name for good (also on its corpse). "<random>" in a line becomes a personal name, for the bodies randname.inc knows.

use uo;
use os;
use cfgfile;
use basic;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include "include/randname";
include "include/random";

function ApplyNameOption( no_who )

	if( GetObjProperty( no_who, "NameOptionDone" ) )
		return 0;
	endif
	if( GetObjProperty( no_who, "customnpc" ) )
		return 0;	// named by staff in the area spawner
	endif
	if( GetObjProperty( no_who, "master" ) )
		return 0;	// somebody's pet keeps its name
	endif
	var no_elem := NpcDescElem( no_who.npctemplate );
	if( !no_elem )
		return 0;
	endif
	var no_names := GetConfigStringArray( no_elem, "NameOption" );
	if( TypeOf( no_names ) != "Array" )
		return 0;
	endif
	if( !no_names.size() )
		return 0;
	endif
	SetObjProperty( no_who, "NameOptionDone", 1 );
	// a paragon made before its AI first ran already has its tag, "a Naga (Gold Paragon)": keep it
	var no_tag := "";
	if( GetObjProperty( no_who, "Paragon" ) )
		var no_at := Find( no_who.name, " (", 1 );
		if( no_at )
			no_tag := no_who.name[ no_at, Len( no_who.name ) - no_at + 1 ];
		endif
	endif
	no_who.name := no_names[ RandomInt( no_names.size() ) + 1 ];
	if( no_who.name["<random>"] )
		no_who.name := RandomName( no_who );
	endif
	if( no_tag != "" )
		no_who.name := no_who.name + no_tag;
	endif
	return 1;

endfunction
