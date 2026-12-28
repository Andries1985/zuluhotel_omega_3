//$Id: settings.inc 373 2006-06-17 18:27:33Z austinheilman $

/*===============================================================
* Current Version
* SETTINGS.INC - v1.0
* Updated 9/27/2005 2:54PM
*
* -- Revision v1.0 --
* Austin:
*  Created include file
===============================================================*/

use uo;
use os;
use cfgfile;

var STH_DEBUG_ENABLED := error;

/*
 * STH_GetSettingsCfgFile(engine_name)
 *
 * Purpose
 * Reads in :statichousing:configs/settings.cfg
 *
 * Parameters
 *
 * Return value
 * A config file reference.
 *
 */
function STH_GetSettingsCfgFile()
	// 2026-12-21 (review): no UnloadConfigFile here any more, it re-read the file from disk on every call; use .unloadcfg after an edit
	var cfg := ReadConfigFile(":statichousing:settings");

	if ( cfg.errortext )
		SysLog("Error::STH_GetSettingsCfgFile() - Unable to open [:statichousing:settings.cfg] ->"+cfg.errortext);
	endif

	return cfg;
endfunction

/*
 * STH_GetSettingsCfgElem(elem_name, cfg_file)
 *
 * Purpose
 * Retrieves an elem from a config file. 
 *
 * Parameters
 * elem_name:	A string matching the elem name to be retrieved.
 * cfg_file:	Optional parameter - reference to a config already read in by STH_GetSettingsCfgFile()
 *
 * Return value
 * A config file elem reference.
 *
 */
function STH_GetSettingsCfgElem(elem_name, byref cfg_file:=0)

  if ( !cfg_file )
		cfg_file := STH_GetSettingsCfgFile();
	endif
	
	var elem := cfg_file[elem_name];

  if ( elem.errortext )
		SysLog("Error::STH_GetSettingsCfgElem() - Unable to find elem ["+elem_name+"] ->"+elem.errortext);
	endif

	return elem;
endfunction

function STH_IsDebugEnabled()
	if(STH_DEBUG_ENABLED != error)
		return STH_DEBUG_ENABLED;
	endif
	var settings := STH_GetSettingsCfgElem("Settings");
	if(settings && !settings.errortext)
		var value := GetConfigString(settings, "DebugLogging");
		if(value != error)
			STH_DEBUG_ENABLED := CInt(value);
			return STH_DEBUG_ENABLED;
		endif
	endif
	// Default to enabled so diagnostics remain visible unless explicitly disabled.
	STH_DEBUG_ENABLED := 1;
	return STH_DEBUG_ENABLED;
endfunction
