// boards.inc -- the message boards (2026-12-27). The posts, the checks and the packets of the client's board window.
// A board has a key (CProp BB_Key). The datafile :bulletinboards:boards holds one element per key with the prop Posts:
// an array of struct{ id, parent, serial, name, subject, lines, at }. parent is the id of the thread's first post, 0 on
// that first post. The client only knows serials, so each post gets BB_SERIAL_BASE + id. No items are made for posts.
use uo;
use os;
use basic;
use util;
use polsys;
use cfgfile;
use datafile;

include "include/findcity";

const BB_BOARDS_DF          := ":bulletinboards:boards";
const BB_SERIAL_BASE := 0x7E000000;	// far above any real item serial
const BB_SUBJECT_MAX := 60;
const BB_LINE_MAX    := 200;
const BB_LINES_MAX   := 10;
const BB_PACKET_MAX  := 6000;	// a longer post packet isn't read at all
const BB_META_KEY    := "#meta";

const BB_TOWN_SOUTH  := 0x30500;
const BB_TOWN_EAST   := 0x30501;
const BB_HOUSE_SOUTH := 0x30502;
const BB_HOUSE_EAST  := 0x30503;

function BB_Setting( bb_name, bb_default )

	var bb_elem := FindConfigElem( ReadConfigFile( ":bulletinboards:settings" ), "General" );
	if( !bb_elem )
		return bb_default;
	endif
	var bb_value := CInt( GetConfigInt( bb_elem, bb_name ) );
	if( !bb_value )
		return bb_default;
	endif
	return bb_value;

endfunction

function BB_Now()

	return CInt( POLCore().systime );

endfunction

// ---------------------------------------------------------------------------------------------------- the store

function BB_Open()

	var bb_df := OpenDataFile( BB_BOARDS_DF );
	if( !bb_df )
		CreateDataFile( BB_BOARDS_DF, DF_KEYTYPE_STRING );
		bb_df := OpenDataFile( BB_BOARDS_DF );
	endif
	return bb_df;

endfunction

function BB_Load( bb_key )

	var bb_posts := array{};
	var bb_df := BB_Open();
	if( !bb_df )
		return bb_posts;
	endif
	var bb_elem := bb_df.FindElement( bb_key );
	if( bb_elem )
		var bb_saved := bb_elem.GetProp( "Posts" );
		if( TypeOf( bb_saved ) == "Array" )
			bb_posts := bb_saved;
		endif
	endif
	UnloadDataFile( BB_BOARDS_DF );
	return bb_posts;

endfunction

function BB_Save( bb_key, bb_posts )

	var bb_df := BB_Open();
	if( !bb_df )
		return 0;
	endif
	var bb_elem := bb_df.FindElement( bb_key );
	if( !bb_elem )
		bb_elem := bb_df.CreateElement( bb_key );
	endif
	if( bb_elem )
		bb_elem.SetProp( "Posts", bb_posts );
	endif
	UnloadDataFile( BB_BOARDS_DF );
	return 1;

endfunction

function BB_Delete( bb_key )

	var bb_df := BB_Open();
	if( !bb_df )
		return 0;
	endif
	bb_df.DeleteElement( bb_key );
	UnloadDataFile( BB_BOARDS_DF );
	return 1;

endfunction

// One number series for all boards, so two open boards never share a serial.
function BB_NextId()

	var bb_df := BB_Open();
	if( !bb_df )
		return 0;
	endif
	var bb_elem := bb_df.FindElement( BB_META_KEY );
	if( !bb_elem )
		bb_elem := bb_df.CreateElement( BB_META_KEY );
	endif
	var bb_id := CInt( bb_elem.GetProp( "NextId" ) ) + 1;
	bb_elem.SetProp( "NextId", bb_id );
	UnloadDataFile( BB_BOARDS_DF );
	return bb_id;

endfunction

// Takes out what is older than the limit. Returns the posts that stay, saved when something went.
function BB_LoadFresh( bb_key )

	set_critical( 1 );
	var bb_posts := BB_Load( bb_key );
	var bb_limit := BB_Now() - BB_Setting( "ExpireDays", 60 ) * 86400;
	var bb_kept := array{};
	foreach bb_post in bb_posts
		if( bb_post.at > bb_limit )
			bb_kept.append( bb_post );
		endif
	endforeach
	if( bb_kept.size() != bb_posts.size() )
		BB_Save( bb_key, bb_kept );
	endif
	set_critical( 0 );
	return bb_kept;

endfunction

function BB_FindPost( bb_posts, bb_id )

	foreach bb_post in bb_posts
		if( bb_post.id == bb_id )
			return bb_post;
		endif
	endforeach
	return 0;

endfunction

function BB_ThreadOf( bb_post )

	if( bb_post.parent )
		return bb_post.parent;
	endif
	return bb_post.id;

endfunction

// The thread with the newest post first; inside a thread the oldest first.
function BB_InOrder( bb_posts )

	var bb_roots := array{};
	var bb_i;
	for( bb_i := bb_posts.size(); bb_i >= 1; bb_i := bb_i - 1 )
		var bb_root := BB_ThreadOf( bb_posts[bb_i] );
		if( !( bb_root in bb_roots ) )
			bb_roots.append( bb_root );
		endif
	endfor
	var bb_sorted := array{};
	foreach bb_one in bb_roots
		foreach bb_post in bb_posts
			if( BB_ThreadOf( bb_post ) == bb_one )
				bb_sorted.append( bb_post );
			endif
		endforeach
	endforeach
	return bb_sorted;

endfunction

// ---------------------------------------------------------------------------------------------------- the board and who

function BB_IsTownBoard( bb_board )

	return ( bb_board.objtype == BB_TOWN_SOUTH ) or ( bb_board.objtype == BB_TOWN_EAST );

endfunction

function BB_IsBoard( bb_board )

	return BB_IsTownBoard( bb_board ) or ( bb_board.objtype == BB_HOUSE_SOUTH ) or ( bb_board.objtype == BB_HOUSE_EAST );

endfunction

// The board's key, made on first use: the town for a town board, the board itself otherwise.
function BB_BoardKey( bb_board )

	var bb_key := GetObjProperty( bb_board, "BB_Key" );
	if( bb_key )
		return CStr( bb_key );
	endif
	if( BB_IsTownBoard( bb_board ) )
		var bb_town := WhatCityAmIIn( bb_board );
		if( bb_town != "notincity" )
			bb_key := "town_" + Lower( CStr( bb_town ) );
			SetObjProperty( bb_board, "BB_Title", CStr( bb_town ) );
		else
			bb_key := "board_" + bb_board.serial;
		endif
	else
		bb_key := "house_" + bb_board.serial;
	endif
	SetObjProperty( bb_board, "BB_Key", bb_key );
	return bb_key;

endfunction

// The window has room for 21 letters.
function BB_Title( bb_board )

	if( !BB_IsTownBoard( bb_board ) )
		return "Bulletin Board";
	endif
	var bb_town := GetObjProperty( bb_board, "BB_Title" );
	if( !bb_town )
		return "Town Board";
	endif
	bb_town := CStr( bb_town );
	if( Len( bb_town ) <= 15 )
		return bb_town + " Board";
	endif
	if( Len( bb_town ) > 21 )
		return SubStr( bb_town, 1, 21 );
	endif
	return bb_town;

endfunction

// Is this a board the character can use right now? Returns it, or 0.
function BB_Reach( who, bb_serial )

	var bb_board := SystemFindObjectBySerial( CInt( bb_serial ) );	// a cut-off packet has no number here
	if( !bb_board )
		return 0;
	endif
	if( !bb_board.isa( POLCLASS_ITEM ) )
		return 0;
	endif
	if( !BB_IsBoard( bb_board ) )
		return 0;
	endif
	if( bb_board.container )
		return 0;
	endif
	if( bb_board.realm != who.realm )
		return 0;
	endif
	if( Distance( who, bb_board ) > BB_Setting( "Range", 3 ) )
		SendSysMessage( who, "You are too far away from the board." );
		return 0;
	endif
	if( !CheckLineOfSight( who, bb_board ) )
		SendSysMessage( who, "You can't see the board." );
		return 0;
	endif
	return bb_board;

endfunction

// Staff, or an owner of the house the board is locked down in.
function BB_Moderates( who, bb_board )

	if( who.cmdlevel > 0 )
		return 1;
	endif
	if( BB_IsTownBoard( bb_board ) )
		return 0;
	endif
	var bb_sign_serial := CInt( GetObjProperty( bb_board, "signserial" ) );
	if( !bb_sign_serial )
		return 0;
	endif
	var bb_sign := SystemFindObjectBySerial( bb_sign_serial );
	if( !bb_sign )
		return 0;
	endif
	if( bb_sign.IsCoOwnerOrOwner( who ) == 1 )
		return 1;
	endif
	return 0;

endfunction

// The character's own name: Incognito and the shape spells keep it in a property while they last.
function BB_NameOf( who )

	var bb_real := GetObjProperty( who, "realname" );
	if( bb_real )
		return CStr( bb_real );
	endif
	bb_real := GetObjProperty( who, "tn" );
	if( bb_real )
		return CStr( bb_real );
	endif
	return CStr( who.name );

endfunction

// ---------------------------------------------------------------------------------------------------- to the client

function BB_PutString( byref bb_packet, byref bb_at, bb_text )

	bb_packet.SetInt8( bb_at, Len( bb_text ) + 1 );
	bb_packet.SetString( bb_at + 1, bb_text, 1 );
	bb_at := bb_at + Len( bb_text ) + 2;

endfunction

function BB_SendBoard( who, bb_board )

	var bb_packet := CreatePacket( 0x71, 38 );
	bb_packet.SetInt16( 1, 38 );
	bb_packet.SetInt8( 3, 0 );
	bb_packet.SetInt32( 4, bb_board.serial );
	bb_packet.SetString( 8, BB_Title( bb_board ), 1 );
	bb_packet.SetInt32( 30, 0x402000FF );
	bb_packet.SetInt32( 34, 0 );
	bb_packet.SendPacket( who );

endfunction

// The list of serials on the board. The client then asks for the headline of each.
function BB_SendList( who, bb_board, bb_posts )

	var bb_sorted := BB_InOrder( bb_posts );
	var bb_packet := CreatePacket( 0x3C, MSGLEN_VARIABLE );
	bb_packet.SetInt8( 0, 0x3C );
	bb_packet.SetInt16( 3, bb_sorted.size() );
	var bb_at := 5;
	foreach bb_post in bb_sorted
		bb_packet.SetInt32( bb_at, BB_SERIAL_BASE + bb_post.id );
		bb_packet.SetInt16( bb_at + 4, 0x0EB0 );
		bb_packet.SetInt8( bb_at + 6, 0 );
		bb_packet.SetInt16( bb_at + 7, 1 );
		bb_packet.SetInt16( bb_at + 9, 0 );
		bb_packet.SetInt16( bb_at + 11, 0 );
		bb_packet.SetInt8( bb_at + 13, 0 );
		bb_packet.SetInt32( bb_at + 14, bb_board.serial );
		bb_packet.SetInt16( bb_at + 18, 0 );
		bb_at := bb_at + 20;
	endforeach
	bb_packet.SetInt16( 1, bb_packet.GetSize() );
	bb_packet.SendPacket( who );

endfunction

function BB_SendGone( who, bb_serial )

	var bb_packet := CreatePacket( 0x1D, 5 );
	bb_packet.SetInt32( 1, bb_serial );
	bb_packet.SendPacket( who );

endfunction

function BB_SendHeadline( who, bb_board, bb_post )

	var bb_packet := CreatePacket( 0x71, MSGLEN_VARIABLE );
	bb_packet.SetInt8( 3, 1 );
	bb_packet.SetInt32( 4, bb_board.serial );
	bb_packet.SetInt32( 8, BB_SERIAL_BASE + bb_post.id );
	var bb_parent := 0;
	if( bb_post.parent )
		bb_parent := BB_SERIAL_BASE + bb_post.parent;
	endif
	bb_packet.SetInt32( 12, bb_parent );
	var bb_at := 16;
	BB_PutString( bb_packet, bb_at, bb_post.name );
	BB_PutString( bb_packet, bb_at, bb_post.subject );
	BB_PutString( bb_packet, bb_at, StrFormatTime( "%d %b", bb_post.at ) );
	bb_packet.SetInt16( 1, bb_packet.GetSize() );
	bb_packet.SendPacket( who );

endfunction

function BB_SendPost( who, bb_board, bb_post )

	var bb_packet := CreatePacket( 0x71, MSGLEN_VARIABLE );
	bb_packet.SetInt8( 3, 2 );
	bb_packet.SetInt32( 4, bb_board.serial );
	bb_packet.SetInt32( 8, BB_SERIAL_BASE + bb_post.id );
	var bb_at := 12;
	BB_PutString( bb_packet, bb_at, bb_post.name );
	BB_PutString( bb_packet, bb_at, bb_post.subject );
	BB_PutString( bb_packet, bb_at, StrFormatTime( "%d %b %Y %H:%M", bb_post.at ) );
	bb_packet.SetInt32( bb_at, 0 );		// picture and colour of the writer, not used
	bb_packet.SetInt8( bb_at + 4, 0 );	// no worn items
	var bb_lines := bb_post.lines;
	bb_packet.SetInt8( bb_at + 5, bb_lines.size() );
	bb_at := bb_at + 6;
	foreach bb_line in bb_lines
		BB_PutString( bb_packet, bb_at, bb_line );
	endforeach
	bb_packet.SetInt16( 1, bb_packet.GetSize() );
	bb_packet.SendPacket( who );

endfunction

// ---------------------------------------------------------------------------------------------------- from the client

// Reads a text up to its closing zero and keeps only plain letters, digits and signs. The length byte in front is
// not trusted. Returns struct{ text, at }, at = the byte after the zero.
function BB_ReadText( byref bb_packet, bb_at, bb_size, bb_max )

	var bb_text := "";
	var bb_kept := 0, bb_cut := 0;
	while( bb_at < bb_size )
		var bb_byte := CInt( bb_packet.GetInt8( bb_at ) );
		bb_at := bb_at + 1;
		if( !bb_byte )
			break;
		endif
		var bb_letter := "";
		if( bb_byte >= 32 and bb_byte <= 126 )
			bb_letter := CChr( bb_byte );
		elseif( bb_byte == 9 )
			bb_letter := " ";
		elseif( bb_byte >= 192 )
			bb_letter := "?";
		endif
		if( bb_letter != "" )
			if( bb_kept < bb_max )
				bb_text := bb_text + bb_letter;
				bb_kept := bb_kept + 1;
			else
				bb_cut := 1;
			endif
		endif
	endwhile
	return struct{ text := bb_text, at := bb_at, cut := bb_cut };

endfunction

function BB_ReadPacket( who, byref packet )

	var bb_size := CInt( packet.GetSize() );
	if( bb_size > BB_PACKET_MAX )
		SendSysMessage( who, "That post is too long. It was not posted." );
		return 0;
	endif
	if( bb_size < 15 )
		return 0;
	endif
	var bb_read := BB_ReadText( packet, 13, bb_size, BB_SUBJECT_MAX );
	var bb_subject := Trim( bb_read.text );
	var bb_cut := bb_read.cut;
	var bb_at := bb_read.at;
	var bb_count := 0;
	if( bb_at < bb_size )
		bb_count := CInt( packet.GetInt8( bb_at ) );
		bb_at := bb_at + 1;
	endif

	var bb_lines := array{};
	var bb_i;
	for( bb_i := 1; bb_i <= bb_count and bb_at < bb_size; bb_i := bb_i + 1 )
		// a paragraph arrives as one long line: cut it into pieces of BB_LINE_MAX
		var bb_para := BB_ReadText( packet, bb_at + 1, bb_size, BB_LINE_MAX * BB_LINES_MAX );
		bb_at := bb_para.at;
		if( bb_para.cut )
			bb_cut := 1;
		endif
		var bb_rest := bb_para.text;
		while( Len( bb_rest ) > BB_LINE_MAX )
			bb_lines.append( SubStr( bb_rest, 1, BB_LINE_MAX ) );
			bb_rest := SubStr( bb_rest, BB_LINE_MAX + 1, Len( bb_rest ) - BB_LINE_MAX );
		endwhile
		bb_lines.append( bb_rest );
	endfor

	while( bb_lines.size() > BB_LINES_MAX )
		if( Trim( bb_lines[bb_lines.size()] ) != "" )
			bb_cut := 1;
		endif
		bb_lines.erase( bb_lines.size() );
	endwhile
	var bb_empty := 1;
	foreach bb_line in bb_lines
		if( Trim( bb_line ) != "" )
			bb_empty := 0;
		endif
	endforeach

	if( bb_subject == "" )
		if( bb_empty )
			SendSysMessage( who, "There is nothing to post." );
			return 0;
		endif
		bb_subject := "(no subject)";
	endif
	if( bb_cut )
		SendSysMessage( who, "Your post was too long and was cut short." );
	endif
	return struct{ subject := bb_subject, lines := bb_lines };

endfunction

// Removes the oldest threads until there is room for one more. keep_root is never taken out.
function BB_MakeRoom( byref bb_posts, keep_root )

	var bb_max := BB_Setting( "MaxPosts", 100 );
	while( bb_posts.size() >= bb_max )
		var bb_old := 0;
		foreach bb_post in bb_posts
			if( !bb_old )
				if( BB_ThreadOf( bb_post ) != keep_root )
					bb_old := BB_ThreadOf( bb_post );
				endif
			endif
		endforeach
		if( !bb_old )
			return 0;
		endif
		var bb_kept := array{};
		foreach bb_post in bb_posts
			if( BB_ThreadOf( bb_post ) != bb_old )
				bb_kept.append( bb_post );
			endif
		endforeach
		bb_posts := bb_kept;
	endwhile
	return 1;

endfunction

function BB_AddPost( who, byref packet )

	var bb_board := BB_Reach( who, packet.GetInt32( 4 ) );
	if( !bb_board )
		return 0;
	endif
	if( !who.cmdlevel )
		var bb_wait := CInt( GetObjProperty( who, "#BB_NextPost" ) ) - ReadGameClock();
		if( bb_wait > 0 )
			SendSysMessage( who, "You must wait " + bb_wait + " seconds before you post again." );
			return 0;
		endif
	endif
	var bb_text := BB_ReadPacket( who, packet );
	if( !bb_text )
		return 0;
	endif

	var bb_key := BB_BoardKey( bb_board );
	var bb_posts := BB_LoadFresh( bb_key );
	var bb_parent := 0;
	var bb_answered := CInt( packet.GetInt32( 8 ) );
	if( bb_answered )
		var bb_old := BB_FindPost( bb_posts, bb_answered - BB_SERIAL_BASE );
		if( bb_old )
			bb_parent := BB_ThreadOf( bb_old );
		endif
	endif
	if( !BB_MakeRoom( bb_posts, bb_parent ) )
		SendSysMessage( who, "That thread is full." );
		return 0;
	endif
	var bb_id := BB_NextId();
	if( !bb_id )
		SendSysMessage( who, "The board can't take posts right now." );
		return 0;
	endif
	bb_posts.append( struct{ id := bb_id, parent := bb_parent, serial := who.serial, name := BB_NameOf( who ),
		subject := bb_text.subject, lines := bb_text.lines, at := BB_Now() } );
	BB_Save( bb_key, bb_posts );
	SetObjProperty( who, "#BB_NextPost", ReadGameClock() + BB_Setting( "PostSeconds", 60 ) );
	SendSysMessage( who, "Your post is on the board." );
	BB_SendList( who, bb_board, bb_posts );
	return 1;

endfunction

// Takes one post off. Only its writer, staff and the house owner may.
function BB_Remove( who, bb_board_serial, bb_id )

	var bb_board := BB_Reach( who, bb_board_serial );
	if( !bb_board )
		return 0;
	endif
	var bb_key := BB_BoardKey( bb_board );
	set_critical( 1 );
	var bb_posts := BB_Load( bb_key );
	var bb_post := BB_FindPost( bb_posts, bb_id );
	if( !bb_post )
		set_critical( 0 );
		BB_SendGone( who, BB_SERIAL_BASE + bb_id );
		return 0;
	endif
	var bb_allowed := ( bb_post.serial == who.serial );
	if( !bb_allowed )
		bb_allowed := BB_Moderates( who, bb_board );
	endif
	if( !bb_allowed )
		set_critical( 0 );
		SendSysMessage( who, "You can't remove that post." );
		return 0;
	endif
	var bb_kept := array{};
	foreach bb_one in bb_posts
		if( bb_one.id != bb_id )
			bb_kept.append( bb_one );
		endif
	endforeach
	BB_Save( bb_key, bb_kept );
	set_critical( 0 );
	SendSysMessage( who, "The post was removed." );
	BB_SendGone( who, BB_SERIAL_BASE + bb_id );
	return 1;

endfunction
