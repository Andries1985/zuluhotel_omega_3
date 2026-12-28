// recpublic.inc -- records.json, the public part of the record book (2026-12-26). The game writes it in this package's folder; a small script
// outside the game (server/ZHO-RecordsUpload.ps1) sends it to GitHub, where the website reads it.
// Only names, dates, places and numbers go in. Never add an account name, an address or a serial here.
//
//   { "updated": "2027-01-15 20:05", "open": 1,
//     "classes": { "Paladin": { "3": [ { "place": 1, "name": "Sample One", "date": "2027-01-12" }, ... ] } },
//     "lists":   [ { "group": "Boss slayers", "what": "The Dark Father", "people": [ { place, name, date, value }, ... ] }, ... ],
//     "firsts":  [ { "what": "First house", "name": "Sample Three", "date": "2027-01-09" }, ... ],
//     "best":    [ { "what": "Biggest fish", "place": 1, "name": "Sample Four", "date": "2027-01-11", "value": "198 stones", "people": [ ... ] }, ... ],
//     "now":     [ the same as best ],
//     "roleplayers": { classes, lists, firsts, best, now }, "beta": { classes, lists, firsts, best, now } }
use uo;
use os;
use basic;
use util;
use file;

include "include/classes";
include ":records:include/recstore";
include ":records:include/reccatalog";

const REC_PUBLIC_FILE := ":records:records.json";

// The rows people may see, each with its true place: a hidden entry leaves a gap instead of moving somebody else up.
function Rec_PublicRows( rc_side, rc_id )

	var rc_people := array{};
	var rc_rows := Rec_Rows( rc_side, rc_id );
	foreach rc_row in rc_rows
		if( !rc_row.hid )
			var rc_person := struct{ "place" := _rc_row_iter, "name" := rc_row.name, "date" := Rec_Day( rc_row.at ) };
			var rc_value := Rec_ValueText( rc_id, rc_row.val );
			if( rc_value != "" )
				rc_person.+value := rc_value;
			endif
			if( rc_row.role )
				rc_person.+roleplayer := 1;
			endif
			rc_people.append( rc_person );
		endif
	endforeach
	return rc_people;

endfunction

function Rec_PublicSide( rc_side )

	var rc_part := struct{ "classes" := dictionary, "lists" := array{}, "firsts" := array{}, "best" := array{}, "now" := array{} };

	var rc_classes := dictionary;
	foreach rc_classe in ( GetClasseIds() )
		var rc_levels := dictionary, rc_i;
		for( rc_i := 1; rc_i <= REC_CLASS_LEVELS; rc_i := rc_i + 1 )
			var rc_people := Rec_PublicRows( rc_side, "class." + rc_classe + "." + rc_i );
			if( rc_people.size() )
				rc_levels[CStr( rc_i )] := rc_people;
			endif
		endfor
		if( rc_levels.size() )
			rc_classes[GetClasseName( rc_classe )] := rc_levels;
		endif
	endforeach
	rc_part.classes := rc_classes;
	SleepMS( 5 );

	foreach rc_group in ( Rec_Groups() )
		if( rc_group.key != "class" )
			foreach rc_line in ( Rec_Lines( rc_group.key ) )
				var rc_people := Rec_PublicRows( rc_side, rc_line.id );
				if( rc_people.size() )
					case( rc_group.key )
						"first":
							rc_part.firsts.append( struct{ "what" := rc_line.title, "name" := rc_people[1].name, "date" := rc_people[1].date } );
						"best":
							rc_part.best.append( Rec_PublicTop( rc_line.title, rc_people ) );
						"live":
							rc_part.now.append( Rec_PublicTop( rc_line.title, rc_people ) );
						default:
							rc_part.lists.append( struct{ "group" := rc_group.title, "what" := rc_line.title, "people" := rc_people } );
					endcase
				endif
			endforeach
			SleepMS( 5 );
		endif
	endforeach
	return rc_part;

endfunction

function Rec_PublicTop( rc_title, rc_people )

	// place: 2 when staff hid number one, so nobody is shown as the holder of a record that isn't theirs
	return struct{ "what" := rc_title, "place" := rc_people[1].place, "name" := rc_people[1].name, "date" := rc_people[1].date, "value" := rc_people[1].value, "people" := rc_people };

endfunction

// Writes the file when something changed. rc_written: the last text, kept by the caller. Returns 1 when it wrote.
function Rec_WriteFile( byref rc_written )

	var rc_all := Rec_PublicSide( REC_SIDE_MAIN );
	rc_all.+roleplayers := Rec_PublicSide( REC_SIDE_ROLE );
	rc_all.+beta := Rec_PublicSide( REC_SIDE_BETA );
	rc_all.+open := Rec_IsOpen();
	var rc_text := PackJSON( rc_all );
	if( rc_text == rc_written )
		return 0;
	endif
	rc_all.+updated := StrFormatTime( "%Y-%m-%d %H:%M", Rec_Now() );
	var rc_result := WriteFile( REC_PUBLIC_FILE, array{ PackJSON( rc_all ) } );
	if( !rc_result )
		Print( "[Records] records.json could not be written: " + rc_result.errortext );
		return 0;
	endif
	rc_written := rc_text;
	return 1;

endfunction
