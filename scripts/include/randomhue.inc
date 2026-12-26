// randomhue.inc -- one random colour from the client's hue table, never a black or a dotted one.
//
// 2026-12-24: hues.mul has 5,997 colours since patch 3.2.2. 1-3000 are the OSI ones, and 564 of
// those are empty slots that show as black; our own colours start at 3001. The old Random( 3000 )
// calls gave black about one time in five and never one of our own.
//
//   RandomHue()                     any colour
//   RandomHue( HUE_CUSTOM_FIRST )   only our own colours and the live server's
//
// 2026-12-24: also leaves out the colours in config/badhues.cfg: the ones that come out dotted on cloth and the
// ones that only look black.
//
// When hues.mul changes, HUE_LAST, the list below and config/badhues.cfg have to change with it.

use util;
use cfgfile;

const HUE_CUSTOM_FIRST := 3001;
const HUE_LAST         := 5997;

function RandomHue( low := 1, high := HUE_LAST )

	var hue := low + RandomInt( high - low + 1 );
	while( IsBlackHue( hue ) or IsBadHue( hue ) )
		hue := low + RandomInt( high - low + 1 );
	endwhile
	return hue;

endfunction

// Dotted or nearly black, from config/badhues.cfg. The engine keeps the file in memory after the first read.
function IsBadHue( hue )

	var badhues := ReadConfigFile( "::badhues" );
	if( CInt( GetConfigInt( FindConfigElem( badhues, "spotted" ), CStr( hue ) ) ) )
		return 1;
	endif
	return CInt( GetConfigInt( FindConfigElem( badhues, "nearblack" ), CStr( hue ) ) );

endfunction

// The black colours of hues.mul, as first and last number of each stretch.
function IsBlackHue( hue )

	var stretches := {
		1, 1, 1199, 1199, 1279, 1280, 1464, 1464, 1483, 1487, 1665, 1672, 1684, 1684, 1780, 1800,
		1909, 1909, 1998, 2000, 2055, 2057, 2068, 2068, 2073, 2074, 2077, 2100, 2131, 2200, 2225, 2300,
		2319, 2400, 2431, 2497, 2645, 2650, 2663, 2670, 2719, 2719, 2800, 2946, 2948, 2948, 2950, 2950,
		2954, 2954, 2957, 2957, 2971, 3000, 3228, 3228, 3365, 3365, 3482, 3482, 3490, 3490, 4142, 4142,
		4391, 4391, 4538, 4538, 4616, 4616, 4758, 4758, 4797, 4797, 5643, 5643, 5650, 5650, 5767, 5767
	};
	var i;
	for( i := 1; i < stretches.size(); i := i + 2 )
		if( hue >= stretches[i] && hue <= stretches[i + 1] )
			return 1;
		endif
	endfor
	return 0;

endfunction
