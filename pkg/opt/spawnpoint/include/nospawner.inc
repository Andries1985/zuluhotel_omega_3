// nospawner.inc -- NPC templates that no spawner may use (2026-12-24): the ones with the line "NoSpawner 1" in their npcdesc.cfg.
// Read by the spawnpoints and the area spawners.

use cfgfile;
use basic;

function SpawnerBarred( ns_template )

	var ns_cfg := ReadConfigFile( ":*:npcdesc" );
	var ns_name := Lower( CStr( ns_template ) );
	if( CInt( GetConfigInt( FindConfigElem( ns_cfg, ns_name ), "NoSpawner" ) ) )
		return 1;
	endif
	// a template of a package goes by ":package:name" or by its bare name
	var ns_parts := SplitWords( ns_name, ":" );
	if( ns_parts.size() > 1 )
		return CInt( GetConfigInt( FindConfigElem( ns_cfg, ns_parts[ns_parts.size()] ), "NoSpawner" ) );
	endif
	return 0;

endfunction
