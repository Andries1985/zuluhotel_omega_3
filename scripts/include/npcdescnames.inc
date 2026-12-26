// npcdescnames.inc -- the name of every NPC template there is, for the lists and searches of the staff tools (2026-12-25).
// On its own because it needs polsys and file; one template by name is include/npcdesc.

use cfgfile;
use file;
use polsys;

include "include/npcdesc";

// config/npcdesc.cfg first, then the packages that have an npcdesc.cfg, as ":package:name": what CreateNpcFromTemplate takes.
function NpcDescNames()

	var nd_names := GetConfigStringKeys( ReadConfigFile( "::npcdesc" ) );
	foreach nd_package in ( Packages() )
		var nd_prefix := ":"+nd_package.name+":";
		// looked for first: reading a file that isn't there prints a line on the console
		if( FileExists( nd_prefix+"config/npcdesc.cfg" ) or FileExists( nd_prefix+"npcdesc.cfg" ) )
			foreach nd_key in ( GetConfigStringKeys( ReadConfigFile( nd_prefix+"npcdesc" ) ) )
				nd_names.append( nd_prefix+nd_key );
			endforeach
		endif
	endforeach
	return nd_names;

endfunction
