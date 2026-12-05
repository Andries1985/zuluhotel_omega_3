/*
        Created by *Edwards

        2010-11-12
*/
use uo;
use os;
use cfgfile;

// 2026-12-05: BETA TESTING RULES - SET TO 0 BEFORE THE SERVER GOES LIVE.
// 1 (beta): a disconnect mid-ritual fizzles (circle torn down, item returned unenchanted,
//   nobody hurt), and a bystander who walks into a circle dies while the caster's ritual
//   carries on (the caster's own pets are spared).
// 0 (live): a disconnect counts as a failed ritual on that ritual's own risk rung, and a
//   bystander's death also collapses the circle (the old behaviour: item destroyed, caster killed).
const RITUAL_BETA_RULES := 1;

function RITUAL_GetSettingsCfgFile()

	var settings_path := ":rituals:rituals";
	var cfg := ReadConfigFile( settings_path );
	if( cfg.errortext )
		SysLog( "Error::RITUAL_GetSettingsCfgFile() - Unable to open ["+settings_path+".cfg] ->"+cfg.errortext );
	endif

	return cfg;
endfunction

function RITUAL_GetSettingsCfgElem( elem_name, byref cfg_file := 0 )

	if( !cfg_file )
		cfg_file := RITUAL_GetSettingsCfgFile();
	endif
	
	var elem := cfg_file[elem_name];
	if( elem.errortext )
		SysLog( "Error::RITUAL_GetSettingsCfgElem() - Unable to find elem ["+elem_name+"] ->"+elem.errortext );
	endif

	return elem;
endfunction
