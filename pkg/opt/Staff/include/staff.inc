use uo;
use os;
use datafile;

include "include/time";

//////////////////////////////////////////////////////////////////////////////////////////
// Toadstool
//
// Logoff() - Records when the staff member logs off
//
//////////////////////////////////////////////////////////////////////////////////////////
function LogCommand(who, command, targ := 0, other := 0)

var timeanddate := SplitWords(NowString());
var date := timeanddate[1];
var time := timeanddate[2];
// 2026-10-25: NPCs have no account; CStr() of that error named a datafile the world save can't write (ZH2.5 1.1.5 port)
if (!who.acctname)
	return 0;
endif
var filename := CStr(who.acctname);
var file := OpenDataFile(":staff:"+filename);
if (!file)
	CreateDataFile( ":staff:"+filename, flags := DF_KEYTYPE_STRING );
	file := OpenDataFile(":staff:"+filename);	// 2026-10-25: re-open after creating, or a new account's first line was lost (as logspeech, 2026-09-22)
endif
if (!file)
	return 0;
endif

var currentelement := file.FindElement(date);

if (!currentelement)
	currentelement := file.CreateElement(date);
endif

/* if (!currentelement)
	SendSysMessage(who, "There was a fatal error on your account. You are banned until it's sorted. Contact a dev!", 3, 33);
	sleep(5);
	who.acct.ban();
	DisconnectClient(who);
endif */

var settingprop := "["+time+"-"+who.x+","+who.y+","+who.z+"]"; // set log with time date, 

command := SplitWords(command, "/");
command := command[len(command)];
var toset := "CMD: "+command;

if (targ != 0)
	toset := toset+" - TGT: "+targ;
endif

if (other != 0)
	toset := toset+" - OTHER: "+other;
endif

settingprop := StaffLogFreeKey(currentelement, settingprop);
currentelement.SetProp(settingprop, toset);

UnloadDataFile(":staff:"+filename);

SetObjProperty(who, "#LogXYZ", {who.x, who.y, who.z});

endfunction

//////////////////////////////////////////////////////////////////////////////////////////
// Toadstool
//
// Logoff() - Records when the staff member logs off
//
//////////////////////////////////////////////////////////////////////////////////////////
function LogAction(who, action)

var timeanddate := SplitWords(NowString());
var date := timeanddate[1];
var time := timeanddate[2];
// 2026-10-25: NPCs have no account; CStr() of that error named a datafile the world save can't write (ZH2.5 1.1.5 port)
if (!who.acctname)
	return 0;
endif
var filename := CStr(who.acctname);
var file := OpenDataFile(":staff:"+filename);
if (!file)
	CreateDataFile( ":staff:"+filename, flags := DF_KEYTYPE_STRING );
	file := OpenDataFile(":staff:"+filename);	// 2026-10-25: re-open after creating, or a new account's first line was lost (as logspeech, 2026-09-22)
endif
if (!file)
	return 0;
endif

var currentelement := file.FindElement(date);

if (!currentelement)
	currentelement := file.CreateElement(date);
endif

var settingprop := "["+time+"-"+who.x+","+who.y+","+who.z+"]"; // set log with time date,

settingprop := StaffLogFreeKey(currentelement, settingprop);
currentelement.SetProp(settingprop, action);

UnloadDataFile(":staff:"+filename);

SetObjProperty(who, "#LogXYZ", {who.x, who.y, who.z});

endfunction

// 2026-12-10: log lines are keyed "[time - x,y,z]" to the second, so a second command in the same
// second at the same spot overwrote the first (e.g. .adminpanel logging "Opened ..." and the tool it
// started logging its own line). A taken key now gets "#2", "#3"... appended.
// 2026-12-27: no spaces in a key. The engine ends a saved name at the first space, so after every world save the lines
// of one second became one line again. The keys are "[time-x,y,z]" now, in every script that writes this log.
function StaffLogFreeKey(elem, key)
	if(elem.GetProp(key) == error)
		return key;
	endif
	var n := 2;
	while(elem.GetProp(key + "#" + n) != error)
		n := n + 1;
	endwhile
	return key + "#" + n;
endfunction
