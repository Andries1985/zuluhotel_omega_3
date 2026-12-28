// dstcommon.inc -- what the distillery, the brewing barrel and the bottle share (2026-12-27).
use uo;
use os;
use basic;
use cfgfile;

const DST_BARREL       := 0x30544;
const DST_BOTTLE       := 0x30546;
const DST_EMPTY_BOTTLE := 0x0F0E;

function DST_Setting( dst_name, dst_default )

	var dst_elem := FindConfigElem( ReadConfigFile( ":distillery:settings" ), "General" );
	if( !dst_elem )
		return dst_default;
	endif
	var dst_value := CInt( GetConfigInt( dst_elem, dst_name ) );
	if( !dst_value )
		return dst_default;
	endif
	return dst_value;

endfunction

// The block of one liquor, 0 when there is none of that name.
function DST_Liquor( dst_kind )

	if( !dst_kind )
		return 0;
	endif
	var dst_elem := FindConfigElem( ReadConfigFile( ":distillery:liquors" ), CStr( dst_kind ) );
	if( !dst_elem )
		return 0;
	endif
	return dst_elem;

endfunction

// The keys of all liquors in the order of the window.
function DST_Kinds()

	var dst_cfg := ReadConfigFile( ":distillery:liquors" );
	var dst_keys := GetConfigStringKeys( dst_cfg );
	var dst_sorted := array{};
	foreach dst_key in dst_keys
		var dst_elem := FindConfigElem( dst_cfg, dst_key );
		dst_sorted.append( array{ CInt( GetConfigInt( dst_elem, "Order" ) ), dst_key } );
	endforeach
	dst_sorted.sort( 1 );	// by Order; without the 1 arrays are compared by where they lie in memory
	var dst_list := array{};
	foreach dst_pair in dst_sorted
		dst_list.append( dst_pair[2] );
	endforeach
	return dst_list;

endfunction

function DST_LiquorName( dst_kind )

	var dst_elem := DST_Liquor( dst_kind );
	if( !dst_elem )
		return "liquor";
	endif
	return GetConfigString( dst_elem, "Name" );

endfunction

// Whole days since the barrel was filled, 0 to 7.
function DST_AgeOf( dst_cask )

	var dst_age := CInt( ( POLCore().systime - CInt( GetObjProperty( dst_cask, "DSTFilled" ) ) ) / DST_Setting( "DaySeconds", 86400 ) );
	if( dst_age < 0 )
		return 0;
	endif
	if( dst_age > 7 )
		return 7;
	endif
	return dst_age;

endfunction

function DST_AgeWord( dst_age )

	var dst_words := array{ "young", "fresh", "settled", "mellow", "smooth", "aged", "well aged" };
	if( dst_age < 1 or dst_age > 7 )
		return "raw";
	endif
	return dst_words[dst_age];

endfunction

// Bottles left in a barrel, 0 = empty.
function DST_Left( dst_cask )

	if( !GetObjProperty( dst_cask, "DSTKind" ) )
		return 0;
	endif
	return CInt( GetObjProperty( dst_cask, "DSTLeft" ) );

endfunction

// Is it in this player's backpack, bags included?
function DST_InPack( who, dst_thing )

	if( !who.backpack )
		return 0;
	endif
	var dst_up := dst_thing.container;
	var dst_steps := 0;
	while( dst_up and dst_steps < 20 )
		if( dst_up.serial == who.backpack.serial )
			return 1;
		endif
		dst_up := dst_up.container;
		dst_steps := dst_steps + 1;
	endwhile
	return 0;

endfunction
