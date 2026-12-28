// npcdesc.inc -- the template of an NPC, whichever npcdesc.cfg it is in (2026-12-25).
//
// An NPC of a package goes by ":package:name" (:townlife:shadyvendor) and is in that package's own npcdesc.cfg; every other name is
// in config/npcdesc.cfg. ReadConfigFile( ":*:npcdesc" ) is no help: that list has the package's NPCs without the ":package:" part,
// so it never finds them by their npctemplate. All the names: include/npcdescnames.

use cfgfile;

// The npcdesc.cfg block of npc.npctemplate, or an error when there is none.
function NpcDescElem( nd_template )

	var nd_name := CStr( nd_template );
	if( nd_name[1] == ":" )
		var nd_cut := Find( nd_name, ":", 2 );
		return FindConfigElem( ReadConfigFile( nd_name[1, nd_cut]+"npcdesc" ), nd_name[nd_cut+1, Len( nd_name )] );
	endif
	return FindConfigElem( ReadConfigFile( "::npcdesc" ), nd_name );

endfunction
