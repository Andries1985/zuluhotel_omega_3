//randname.inc
//
//assigns a random name from the list according to obtype and gender

use uo;
use os;
use basic;
use util;
use cfgfile;

include "include/randname_util";
include "include/random";
include "include/townsfolkrace";	// 2026-12-19: CProp Race picks the name list

function RandomName( me )

	var newname := " ";
	// 2026-12-19: a townsperson of a race (CProp Race) takes that race's names, whatever body it uses
	var race_list := TFR_NameList( me );
	if( race_list )
		return AssignName( me , race_list );
	endif

	case( me.graphic )
	    OBJ_BIRD:		newname := AssignName( me , BIRD_IDX );
	    OBJ_DAEMON:		newname := AssignName( me , DAEMON_IDX );
	    OBJ_DAEMON_SWORD:	newname := AssignName( me , DAEMON_IDX );
		OBJ_DAEMON_FALLEN:	newname := AssignName( me, DAEMON_IDX);
	    OBJ_DRAGON_RED:	newname := AssignName( me , DRAGON_IDX );
	    OBJ_DRAGON_GREY: 	newname := AssignName( me , DRAGON_IDX );
	    OBJ_MALE: 		newname := AssignName( me , MALE_IDX );
	    OBJ_FEMALE:		newname := AssignName( me , FEMALE_IDX );
	    OBJ_LIZARD:		newname := AssignName( me , LIZARD_IDX );
	    OBJ_LIZARD_MACE:	newname := AssignName( me , LIZARD_IDX );
	    OBJ_LIZARD_SPEAR:	newname := AssignName( me , LIZARD_IDX );
	    OBJ_ORC:		newname := AssignName( me , ORC_IDX );
	    OBJ_ORC_CLUB:	newname := AssignName( me , ORC_IDX );
	    OBJ_ORC_CAPT:	newname := AssignName( me , ORC_IDX );
	    // 2026-12-17: the orc scout, bomber and bow bodies
	    181:		newname := AssignName( me , ORC_IDX );
	    182:		newname := AssignName( me , ORC_IDX );
	    393:		newname := AssignName( me , ORC_IDX );
	    OBJ_OGRE:		newname := AssignName( me , OGRE_IDX );
	    0x25d:
	    0x29a:		newname := AssignName( me , MALE_IDX );
	    0x25e:
	    0x29b:		newname := AssignName( me , FEMALE_IDX );
	    OBJ_RATMAN:		newname := AssignName( me , RATMAN_IDX );
	    OBJ_RATMAN_SWORD:	newname := AssignName( me , RATMAN_IDX );
	    OBJ_RATMAN_AXE:	newname := AssignName( me , RATMAN_IDX );
	    // 2026-12-06: the other ratkin bodies (tier 2 and 3 ratmen); without them <random> hit `default: exit` and the AI stopped at spawn
	    274:		newname := AssignName( me , RATMAN_IDX );	// twin blades
	    275:		newname := AssignName( me , RATMAN_IDX );	// flail
	    288:		newname := AssignName( me , RATMAN_IDX );	// twin blades, green armour
	    1282:		newname := AssignName( me , RATMAN_IDX );	// big blade
	    1310:		newname := AssignName( me , RATMAN_IDX );	// bow
	    1827:		newname := AssignName( me , RATMAN_IDX );	// robed, staff
	    // 2026-12-15: the snakeman and naga bodies (NameOption lines with <random>)
	    367:
	    856:
	    1002:
	    1076:
	    1085:
	    1132:		newname := AssignName( me , SNAKE_IDX );
	    0x22a:
	    0x1b3:		if( RandomInt(2) )
	    				newname := AssignName( me , MALE_IDX );
	    			else
	    				newname := AssignName( me , FEMALE_IDX );
	    			endif
	    default: 		exit;
	endcase

	return(newname);
endfunction


function AssignName( me , index )

    var cfg := ReadConfigFile( "::names" );
    var elem := FindConfigElem( cfg , index );
    var number := GetConfigInt( elem , "Count" ); 

    var dice_str := "1d" + cstr(number);

    var choice := RandomDiceStr( dice_str );
    var entry := "Name" + choice;

    var str := GetConfigString( elem , entry );
    var title := PreserveTitle( me );

    str := str + title;
    // 2026-12-06: keep text before <random> too ("Elder <random> the Ratmage" -> "Elder Grak the Ratmage"); it was dropped
    str := PreservePrefix( me ) + str;
    return( str );

endfunction


// 2026-12-06: whatever the template name has before "<random>" ("" when the name starts with it)
function PreservePrefix( me )

	var myname := me.name;
	var start := find( myname , "<random>" , 1 );
	if( start <= 1 )
		return "";
	endif
	return myname[ 1 , start - 1 ];

endfunction


function PreserveTitle( me )

  var myname := me.name;
  var start := find( myname , ">" , 1 );

if( !start )
  return;
endif

  var title := myname[ start+1 , (len( myname ) - start) ];	// 2026-12-06: was len-8, which only fits when <random> starts the name
if( !title )
  return("");
endif

	
  return( title );

endfunction




