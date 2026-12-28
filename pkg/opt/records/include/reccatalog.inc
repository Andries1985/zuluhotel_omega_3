// reccatalog.inc -- every list the record book has, and its title (2026-12-26). The window and the public file both read it from here.
//
// The ids:  class.<class>.<level>   skill.<id>.<points>   gold.<amount>   boss.<template>   champ                 keep everybody
//           first.house .castle .paragon .platinum .tame .karma .evil .fame .chest.<level> .legend.<fish>         one name, for good
//           best.fish .kind.<fish> .karma .evil .fame .pot                                                            records to beat
//           live.rich .karma .evil .fame .kills .deaths .trash .wins                                              rebuilt all the time
use uo;
use os;
use basic;
use cfgfile;

include "include/classes";
include ":records:include/recstore";

const REC_CLASS_LEVELS := 6;

// array of struct{ key, title }
function Rec_Groups()

	return array{
		struct{ "key" := "class", "title" := "Class levels" },
		struct{ "key" := "skill", "title" := "Skill masters" },
		struct{ "key" := "gold", "title" := "Gold" },
		struct{ "key" := "boss", "title" := "Boss slayers" },
		struct{ "key" := "first", "title" := "Shard firsts" },
		struct{ "key" := "best", "title" := "Best ever" },
		struct{ "key" := "live", "title" := "Right now" } };

endfunction

function Rec_Line( rc_id, rc_title )

	return struct{ "id" := rc_id, "title" := rc_title };

endfunction

// "AnimalTaming" -> "Animal Taming"
function Rec_SkillTitle( rc_skillid )

	var rc_elem := FindConfigElem( ReadConfigFile( ":attributes:skillsdef" ), CInt( rc_skillid ) );
	if( !rc_elem )
		return "Skill " + rc_skillid;
	endif
	var rc_name := GetConfigString( rc_elem, "Name" );
	var rc_text := "", rc_i;
	for( rc_i := 1; rc_i <= Len( rc_name ); rc_i := rc_i + 1 )
		var rc_letter := SubStr( rc_name, rc_i, 1 );
		if( rc_i > 1 and Lower( rc_letter ) != rc_letter )
			rc_text := rc_text + " ";
		endif
		rc_text := rc_text + rc_letter;
	endfor
	return rc_text;

endfunction

// The name of a super boss that has a list, or "".
function Rec_BossName( rc_template )

	var rc_elem := FindConfigElem( ReadConfigFile( ":records:bosses" ), Lower( rc_template ) );
	if( !rc_elem )
		return "";
	endif
	return GetConfigString( rc_elem, "Name" );

endfunction

// Every rare and legendary catch: array of struct{ key, title, legendary, crab, east, south }, by name.
function Rec_FishKinds()

	var rc_found := array{};
	var rc_items := ReadConfigFile( ":fishing:itemdesc" );
	foreach rc_table in ( array{ "catchtable", "crustaceantable" } )
		var rc_cfg := ReadConfigFile( ":fishing:" + rc_table );
		var rc_keys := GetConfigStringKeys( rc_cfg );
		foreach rc_key in rc_keys
			var rc_elem := FindConfigElem( rc_cfg, rc_key );
			var rc_tier := GetConfigString( rc_elem, "Tier" );
			if( rc_tier == "Rare" or rc_tier == "Legendary" )
				var rc_east := CInt( GetConfigString( rc_elem, "ObjtypeEast" ) );
				var rc_title := GetConfigString( FindConfigElem( rc_items, rc_east ), "Desc" );
				if( !rc_title )
					rc_title := rc_key;
				endif
				rc_found.append( array{ rc_title, struct{ "key" := Lower( rc_key ), "title" := rc_title, "legendary" := ( rc_tier == "Legendary" ),
					"crab" := ( rc_table == "crustaceantable" ), "east" := rc_east, "south" := CInt( GetConfigString( rc_elem, "ObjtypeSouth" ) ) } } );
			endif
		endforeach
	endforeach
	rc_found.sort( 1 );
	var rc_kinds := array{};
	foreach rc_pair in rc_found
		rc_kinds.append( rc_pair[2] );
	endforeach
	return rc_kinds;

endfunction

// The kind a caught item belongs to, or 0.
function Rec_FishKind( rc_objtype )

	foreach rc_kind in ( Rec_FishKinds() )
		if( rc_kind.east == rc_objtype or rc_kind.south == rc_objtype )
			return rc_kind;
		endif
	endforeach
	return 0;

endfunction

// Every list of a group, in the order they are shown: array of struct{ id, title }.
function Rec_Lines( rc_group )

	var rc_lines := array{}, rc_i;
	case( rc_group )
		"class":
			foreach rc_classe in ( GetClasseIds() )
				for( rc_i := 1; rc_i <= REC_CLASS_LEVELS; rc_i := rc_i + 1 )
					rc_lines.append( Rec_Line( "class." + rc_classe + "." + rc_i, GetClasseName( rc_classe ) + " level " + rc_i ) );
				endfor
			endforeach
		"skill":
			var rc_skills := array{};
			foreach rc_skillid in ( GetSkillIds() )
				rc_skills.append( array{ Rec_SkillTitle( rc_skillid ), rc_skillid } );
			endforeach
			rc_skills.sort( 1 );
			foreach rc_skill in rc_skills
				foreach rc_points in ( Rec_SettingList( "SkillSteps" ) )
					rc_lines.append( Rec_Line( "skill." + rc_skill[2] + "." + rc_points, rc_skill[1] + " " + rc_points ) );
				endforeach
			endforeach
		"gold":
			foreach rc_amount in ( Rec_SettingList( "GoldSteps" ) )
				rc_lines.append( Rec_Line( "gold." + rc_amount, Rec_Commas( rc_amount ) + " gold" ) );
			endforeach
		"boss":
			rc_lines.append( Rec_Line( "champ", "Champion spawns" ) );
			var rc_bosses := array{};
			var rc_boss_cfg := ReadConfigFile( ":records:bosses" );
			var rc_templates := GetConfigStringKeys( rc_boss_cfg );
			foreach rc_template in rc_templates
				var rc_boss := Rec_BossName( rc_template );
				var rc_sort := Lower( rc_boss );
				if( SubStr( rc_sort, 1, 4 ) == "the " )
					rc_sort := SubStr( rc_sort, 5, Len( rc_sort ) - 4 );
				endif
				rc_bosses.append( array{ rc_sort, Lower( rc_template ), rc_boss } );
			endforeach
			rc_bosses.sort( 1 );
			foreach rc_entry in rc_bosses
				rc_lines.append( Rec_Line( "boss." + rc_entry[2], Rec_Capital( rc_entry[3] ) ) );
			endforeach
		"first":
			rc_lines.append( Rec_Line( "first.house", "First house" ) );
			rc_lines.append( Rec_Line( "first.castle", "First castle" ) );
			if( Rec_Setting( "PlatinumType", 0 ) )
				rc_lines.append( Rec_Line( "first.platinum", "First platinum coin" ) );
			endif
			rc_lines.append( Rec_Line( "first.paragon", "First Gold Paragon slain" ) );
			rc_lines.append( Rec_Line( "first.tame", "First tamed boss" ) );
			rc_lines.append( Rec_Line( "first.karma", "First to the top of karma" ) );
			rc_lines.append( Rec_Line( "first.evil", "First to the bottom of karma" ) );
			rc_lines.append( Rec_Line( "first.fame", "First to the top of fame" ) );
			for( rc_i := 1; rc_i <= 7; rc_i := rc_i + 1 )
				rc_lines.append( Rec_Line( "first.chest." + rc_i, "First level " + rc_i + " treasure" ) );
			endfor
			foreach rc_kind in ( Rec_FishKinds() )
				if( rc_kind.legendary )
					rc_lines.append( Rec_Line( "first.legend." + rc_kind.key, "First " + rc_kind.title ) );
				endif
			endforeach
		"best":
			rc_lines.append( Rec_Line( "best.fish", "Biggest fish" ) );
			rc_lines.append( Rec_Line( "best.karma", "Best karma" ) );
			rc_lines.append( Rec_Line( "best.evil", "Worst karma" ) );
			rc_lines.append( Rec_Line( "best.fame", "Most fame" ) );
			rc_lines.append( Rec_Line( "best.pot", "Biggest poker pot" ) );	// 2026-12-28
			foreach rc_kind in ( Rec_FishKinds() )
				rc_lines.append( Rec_Line( "best.kind." + rc_kind.key, "Heaviest " + rc_kind.title ) );
			endforeach
		"live":
			foreach rc_board in ( Rec_Boards() )
				rc_lines.append( Rec_Line( rc_board.id, rc_board.title ) );
			endforeach
	endcase
	return rc_lines;

endfunction

// The "right now" lists: the property of the people file each is made from, and what the shard hears when somebody new leads.
function Rec_Boards()

	return array{
		struct{ "id" := "live.rich", "prop" := "Gold", "title" := "Richest player", "tell" := " is now the richest player on the shard with # gold!" },
		struct{ "id" := "live.karma", "prop" := "Karma", "title" := "Best karma now", "tell" := " now has the best karma on the shard: #!" },
		struct{ "id" := "live.evil", "prop" := "Karma", "title" := "Worst karma now", "tell" := " now has the worst karma on the shard: #!" },
		struct{ "id" := "live.fame", "prop" := "Fame", "title" := "Most famous now", "tell" := " is now the most famous player on the shard: #!" },
		struct{ "id" := "live.kills", "prop" := "Kills", "title" := "Most monsters killed", "tell" := " has now killed the most monsters on the shard: #!" },
		struct{ "id" := "live.deaths", "prop" := "Deaths", "title" := "Most deaths", "tell" := " has now died more often than anybody else: # times!" },
		struct{ "id" := "live.trash", "prop" := "Trash", "title" := "Most items trashed", "tell" := " has now trashed the most items on the shard: #!" },
		struct{ "id" := "live.wins", "prop" := "Wins", "title" := "Most Arcomage wins", "tell" := " now has the most Arcomage wins on the shard: #!" } };

endfunction

// The number of a row as people read it, or "".
function Rec_ValueText( rc_id, rc_val )

	if( rc_id == "best.fish" or SubStr( rc_id, 1, 10 ) == "best.kind." )
		return rc_val + " stones";
	elseif( rc_id == "live.rich" or rc_id == "best.pot" )
		return Rec_Commas( rc_val ) + " gold";
	elseif( rc_id == "champ" or SubStr( rc_id, 1, 5 ) == "boss." )
		if( rc_val > 1 )
			return Rec_Commas( rc_val ) + " times";
		endif
		return "once";
	elseif( SubStr( rc_id, 1, 5 ) == "best." or SubStr( rc_id, 1, 5 ) == "live." )
		return Rec_Commas( rc_val );
	endif
	return "";

endfunction
