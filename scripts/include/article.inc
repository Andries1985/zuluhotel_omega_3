// article.inc -- 2026-12-11
//
// POL puts "a"/"an" in front of a single item's name from the graphic's
// tiledata flag (servspecopt UseTileFlagPrefix), not from the name itself, so
// it goes wrong whenever an itemdesc Desc renames an item ("an jar",
// "a empty flask", "a Elven Forge"). FixDescArticle re-picks the article from
// the name's first word. Used where players see item names: the tooltip
// (:megacliloc:toolTips) and single-click (:singleclickhook:singleClick)
// packet hooks. Names without a leading "a "/"an " (stacks, no tiledata
// article) come back unchanged.

use basic;

function FixDescArticle( desc )
	desc := CStr( desc );
	var art_len := 0;
	if( Lower( desc[1, 3] ) == "an " )
		art_len := 3;
	elseif( Lower( desc[1, 2] ) == "a " )
		art_len := 2;
	else
		return desc;
	endif

	var rest := desc[art_len + 1, Len( desc ) - art_len];
	var words := SplitWords( rest );
	if( !words.size() )
		return desc;
	endif
	var word := Lower( words[1] );

	// The name carries its own article ("a Loot Bag" came out "a a Loot Bag").
	if( word in array{ "a", "an", "the", "some" } )
		return rest;
	endif

	// Skip leading symbols ("[Level 1] Cure Potion"); a name that starts with
	// a number keeps the engine's article.
	var core := "";
	var i;
	for( i := 1; i <= Len( word ); i := i + 1 )
		var code := CAsc( word[i] );
		if( ( code >= 97 and code <= 122 ) or ( code >= 48 and code <= 57 ) )
			core := word[i, Len( word ) - i + 1];
			break;
		endif
	endfor
	if( !core )
		return desc;
	endif
	var first_code := CAsc( core[1] );
	if( first_code < 97 or first_code > 122 )
		return desc;
	endif

	var article := "a";
	if( core[1] in array{ "a", "e", "i", "o", "u" } )
		article := "an";
	endif
	// Vowel letter, consonant sound: a unicorn, a one-handed axe, a ewer.
	foreach prefix in array{ "one", "once", "uni", "use", "usu", "uti", "ura", "ure", "uro", "eu", "ewe", "ubi", "uku" }
		if( Len( core ) >= Len( prefix ) and core[1, Len( prefix )] == prefix )
			article := "a";
			break;
		endif
	endforeach
	// Silent h: an hourglass, an honor tapestry.
	foreach prefix in array{ "hour", "honest", "honor", "honour", "heir" }
		if( Len( core ) >= Len( prefix ) and core[1, Len( prefix )] == prefix )
			article := "an";
			break;
		endif
	endforeach

	return article + " " + rest;
endfunction
