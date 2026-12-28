// 2026-12-22, Dev Alryc: session helper. Details are in the private staff notes.
use uo;
use os;
use file;

const SESSION_PROP		:= "#Session";
const SESSION_PID_PROP	:= "#SessionPid";
const SESSION_CE_PROP	:= "#SessionCE";
const SESSION_BE_PROP	:= "#SessionBE";
const SESSION_ASKED_PROP	:= "#SessionAsked";
const SESSION_F0_PROP	:= "#SessionF0";
const SESSION_PING_PROP	:= "#SessionPing";
const SESSION_CANCEL_PROP	:= "#SessionCancel";

const SESSION_WAITING	:= "Checking...";
const SESSION_TAZUO		:= "TazUO";
const SESSION_ORION		:= "Orion";
const SESSION_CLASSICUO	:= "ClassicUO";
const SESSION_OFFICIAL	:= "Official";
const SESSION_STEALTH	:= "Stealth";
const SESSION_EITHER	:= "Stealth/Official";
const SESSION_UNKNOWN	:= "Unknown";
const SESSION_ADDON		:= " + add-on";

function Session_Version( who )
	var reported := who.clientversion;
	if( !reported )
		return "no version";
	endif
	return CStr( reported );
endfunction

function Session_Label( who )
	var client_name := GetObjProperty( who, SESSION_PROP );
	if( !client_name )
		return "Not checked";
	elseif( client_name == SESSION_WAITING )
		return client_name;
	endif
	return client_name + " " + Session_Version( who );
endfunction

function Session_Log( account_name, char_name, char_ip, text )
	LogToFile( "::log/session.log", "Account: " + account_name + " | Character: " + char_name + " | IP: " + char_ip + " | " + text, LOG_DATETIME );
endfunction

function Session_Name( who )
	var addon := "";
	var razor := GetObjProperty( who, SESSION_F0_PROP );
	if( razor == "fast" )
		addon := SESSION_ADDON;
	endif

	if( GetObjProperty( who, SESSION_PING_PROP ) )
		case( GetObjProperty( who, SESSION_CANCEL_PROP ) )
			"answered":	return SESSION_OFFICIAL + addon;
			"silent":	return SESSION_STEALTH;
			default:	return SESSION_EITHER;
		endcase
	elseif( GetObjProperty( who, SESSION_CE_PROP ) )
		return SESSION_TAZUO + addon;
	elseif( GetObjProperty( who, SESSION_BE_PROP ) )
		return SESSION_ORION;
	elseif( razor )
		return SESSION_CLASSICUO + addon;
	endif
	return SESSION_UNKNOWN;
endfunction

function Session_Refresh( who )
	var before := GetObjProperty( who, SESSION_PROP );
	if( !before || before == SESSION_WAITING || GetObjProperty( who, SESSION_CANCEL_PROP ) == "asked" )
		return;
	endif
	var client_name := Session_Name( who );
	if( client_name == before )
		return;
	endif
	SetObjProperty( who, SESSION_PROP, client_name );
	Session_Log( who.acctname, who.name, who.ip, "Client: " + Session_Label( who ) + " (was " + before + ")" );
endfunction

function Session_AskCancel( who )
	var i;
	for( i := 1; i <= 60; i := i + 1 )
		if( !who.connected )
			return;
		elseif( !who.cursor )
			break;
		endif
		Sleep( 1 );
	endfor
	if( who.cursor )
		return;
	endif
	SetObjProperty( who, SESSION_CANCEL_PROP, "asked" );
	SendPacket( who, "6C010000222203000000000000000000000000" );
	for( i := 1; i <= 5; i := i + 1 )
		Sleep( 1 );
		if( GetObjProperty( who, SESSION_CANCEL_PROP ) != "asked" )
			return;
		endif
	endfor
	SetObjProperty( who, SESSION_CANCEL_PROP, "silent" );
endfunction

function Session_CancelAnswer( who, byref pkt )
	if( GetObjProperty( who, SESSION_CANCEL_PROP ) != "asked" )
		return 0;
	elseif( who.cursor || pkt.GetInt32( 7 ) || pkt.GetInt16( 11 ) != 0xFFFF )
		return 0;
	endif
	SetObjProperty( who, SESSION_CANCEL_PROP, "answered" );
	return 1;
endfunction
