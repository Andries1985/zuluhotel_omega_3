// jobboardgump.inc -- the window of a town job board (2026-12-27): the jobs on it, the jobs the reader has, and what town points buy.
use uo;
use os;

include ":mdgumps:gumps_ex";
include ":quests:jobstore";
include ":quests:questpkg_gumpstyle";

const QJB_RANGE := 4;
const QJB_BTN_JOBS := 2;	// never 1: a closed window can answer with it
const QJB_BTN_MINE := 3;
const QJB_BTN_THANKS := 4;
const QJB_BTN_TAKE := 100;
const QJB_BTN_QUIT := 200;
const QJB_BTN_HAND := 300;
const QJB_BTN_SOUTH := 400;
const QJB_BTN_EAST := 500;

// The town of a board: written on it by .townboards, or else the town it stands in.
function QJB_BoardTown( board )

	var qj_town := GetObjProperty( board, "JobTown" );
	if( qj_town )
		return qj_town;
	endif
	var qj_cfg := ReadConfigFile( ":townlife:towns" );
	var qj_towns := QJB_Towns();
	foreach qj_id in qj_towns
		var qj_elem := FindConfigElem( qj_cfg, qj_id );
		var qj_box := SplitWords( CStr( GetConfigString( qj_elem, "Box" ) ) );
		if( GetConfigString( qj_elem, "Realm" ) != board.realm )
			continue;
		endif
		if( board.x >= CInt( qj_box[1] ) and board.x <= CInt( qj_box[3] ) and board.y >= CInt( qj_box[2] ) and board.y <= CInt( qj_box[4] ) )
			SetObjProperty( board, "JobTown", qj_id );
			return qj_id;
		endif
	endforeach
	return "";

endfunction

function QJB_ShowBoard( who, board )

	var qj_town := QJB_BoardTown( board );
	if( QJB_TownName( qj_town ) == "" )
		SendSysMessage( who, "This board belongs to no town yet." );
		return 0;
	endif

	var qj_page := QJB_BTN_JOBS;
	while( who and board )
		var qj_person := QJB_Load( who );
		var qj_offers := QJB_Offers( qj_town );
		var qj_gump := GFCreateGump();
		GFPage( qj_gump, 0 );
		QuestPkg_DrawOsiFrame( qj_gump );
		GFTextLine( qj_gump, 130, 44, 1152, "Jobs in " + QJB_TownName( qj_town ) );
		QJB_Tab( qj_gump, 95, "Jobs", QJB_BTN_JOBS, qj_page );
		QJB_Tab( qj_gump, 185, "Your jobs (" + qj_person.jobs.size() + ")", QJB_BTN_MINE, qj_page );
		QJB_Tab( qj_gump, 310, "Thanks", QJB_BTN_THANKS, qj_page );
		case( qj_page )
			QJB_BTN_JOBS:	QJB_DrawOffers( qj_gump, qj_person, qj_offers );
			QJB_BTN_MINE:	QJB_DrawMine( qj_gump, qj_person );
			QJB_BTN_THANKS:	QJB_DrawThanks( qj_gump, qj_person, qj_town );
		endcase

		var qj_data := GFSendGump( who, qj_gump );
		var qj_button := CInt( qj_data[0] );
		if( !qj_button )
			return 0;
		endif
		if( Distance( who, board ) > QJB_RANGE or who.realm != board.realm )
			SendSysMessage( who, "You are too far away from the board." );
			return 0;
		endif
		if( who.dead )
			SendSysMessage( who, "The dead can't do that." );
			return 0;
		endif

		if( qj_button <= QJB_BTN_THANKS )
			qj_page := qj_button;
		elseif( qj_button >= QJB_BTN_SOUTH )
			var qj_east := ( qj_button >= QJB_BTN_EAST );
			var qj_number := qj_button - QJB_BTN_SOUTH;
			if( qj_east )
				qj_number := qj_button - QJB_BTN_EAST;
			endif
			QJB_Say( who, QJB_BuyThanks( who, qj_town, qj_number, qj_east ), "It is in your pack." );
		elseif( qj_button >= QJB_BTN_HAND )
			var qj_job := qj_person.jobs[qj_button - QJB_BTN_HAND];
			if( qj_job )
				QJB_BoardHandIn( who, qj_job );
			endif
		elseif( qj_button >= QJB_BTN_QUIT )
			var qj_job := qj_person.jobs[qj_button - QJB_BTN_QUIT];
			if( qj_job )
				if( QJB_GiveUp( who, qj_job.id ) )
					QJB_Tell( who, "You gave up: " + qj_job.title + "." );
				endif
			endif
		else
			var qj_offer := qj_offers[qj_button - QJB_BTN_TAKE];
			if( qj_offer )
				QJB_Say( who, QJB_Take( who, qj_town, qj_offer.id ), "Job taken: " + qj_offer.title + ". You find it in your quest journal too." );
			endif
		endif
	endwhile
	return 1;

endfunction

// The answer of the job store when something went wrong, or else this line.
function QJB_Say( who, qj_answer, qj_fine )

	if( qj_answer != "" )
		QJB_Tell( who, qj_answer );
	else
		QJB_Tell( who, qj_fine );
	endif

endfunction

function QJB_Tab( byref qj_gump, qj_x, qj_text, qj_button, qj_page )

	if( qj_button == qj_page )
		GFTextLine( qj_gump, qj_x, 76, 1152, qj_text );
	else
		GFAddButton( qj_gump, qj_x, 80, 2103, 2104, GF_CLOSE_BTN, qj_button );
		GFTextLine( qj_gump, qj_x + 15, 76, 999, qj_text );
	endif

endfunction

function QJB_DrawOffers( byref qj_gump, qj_person, qj_offers )

	var qj_y := 104, qj_i;
	for( qj_i := 1; qj_i <= qj_offers.size(); qj_i := qj_i + 1 )
		var qj_offer := qj_offers[qj_i];
		GFTextLine( qj_gump, 130, qj_y, 1152, qj_offer.title );
		GFTextLine( qj_gump, 130, qj_y + 18, 999, QJB_PayText( qj_offer ) );
		if( qj_offer.id in qj_person.taken )
			GFTextLine( qj_gump, 95, qj_y, 88, "had" );
		else
			GFAddButton( qj_gump, 95, qj_y, 4005, 4007, GF_CLOSE_BTN, QJB_BTN_TAKE + qj_i );
		endif
		qj_y := qj_y + 45;
	endfor
	GFTextLine( qj_gump, 95, 432, 999, "New jobs every hour. Every board pays for every town's job." );
	GFTextLine( qj_gump, 95, 452, 999, "Giving a job up costs you half an hour." );

endfunction

function QJB_DrawMine( byref qj_gump, qj_person )

	var qj_y := 104, qj_i;
	if( !qj_person.jobs.size() )
		GFTextLine( qj_gump, 95, qj_y, 999, "You have no jobs." );
		return 0;
	endif
	for( qj_i := 1; qj_i <= qj_person.jobs.size(); qj_i := qj_i + 1 )
		var qj_job := qj_person.jobs[qj_i];
		GFTextLine( qj_gump, 95, qj_y, 1152, qj_job.title );
		GFTextLine( qj_gump, 95, qj_y + 18, 999, QJB_StateText( qj_job ) );
		var qj_x := 95;
		if( qj_job.sort != "steal" and ( qj_job.sort != "kill" or qj_job.have >= qj_job.need ) )
			GFAddButton( qj_gump, qj_x, qj_y + 38, 4005, 4007, GF_CLOSE_BTN, QJB_BTN_HAND + qj_i );
			GFTextLine( qj_gump, qj_x + 35, qj_y + 40, 88, "Hand in" );
			qj_x := 210;
		endif
		GFAddButton( qj_gump, qj_x, qj_y + 38, 4017, 4019, GF_CLOSE_BTN, QJB_BTN_QUIT + qj_i );
		GFTextLine( qj_gump, qj_x + 35, qj_y + 40, 33, "Give up" );
		qj_y := qj_y + 82;
	endfor
	return 1;

endfunction

// How far a job is and how long is left. Also used by the quest journal.
function QJB_StateText( qj_job )

	var qj_left := QP_FormatCooldown( qj_job.ends_at - ReadGameClock() ) + " left";
	case( qj_job.sort )
		"steal":	return qj_job.now + ", " + qj_left;
		"kill":		return CStr( qj_job.have ) + " of " + qj_job.need + ", " + qj_job.gold + " gold so far, " + qj_left;
		default:	return CStr( qj_job.have ) + " of " + qj_job.need + ", pays " + qj_job.gold + " gold, " + qj_left;
	endcase

endfunction

function QJB_DrawThanks( byref qj_gump, qj_person, qj_town )

	GFTextLine( qj_gump, 95, 104, 1152, "You have " + QJB_Points( qj_person, qj_town ) + " points of " + QJB_TownName( qj_town ) + "." );
	GFTextLine( qj_gump, 270, 128, 999, "South" );
	GFTextLine( qj_gump, 330, 128, 999, "East" );
	var qj_list := QJB_Thanks( qj_town ), qj_y := 150, qj_i;
	for( qj_i := 1; qj_i <= qj_list.size(); qj_i := qj_i + 1 )
		var qj_gift := qj_list[qj_i];
		GFTextCrop( qj_gump, 95, qj_y, 175, 20, 1152, qj_gift.name );
		GFTextLine( qj_gump, 95, qj_y + 18, 999, CStr( qj_gift.points ) + " points" );
		GFAddButton( qj_gump, 272, qj_y + 4, 4005, 4007, GF_CLOSE_BTN, QJB_BTN_SOUTH + qj_i );
		if( qj_gift.east )
			GFAddButton( qj_gump, 332, qj_y + 4, 4005, 4007, GF_CLOSE_BTN, QJB_BTN_EAST + qj_i );
		endif
		qj_y := qj_y + 48;
	endfor
	GFTextLine( qj_gump, 95, 440, 999, "Jobs of this town earn its points." );

endfunction

// Raw goods come out of the pack by themselves; for made things the player points at each piece, or at a bag with them.
function QJB_BoardHandIn( who, qj_job )

	if( qj_job.sort == "kill" or qj_job.sort == "bring" )
		var qj_things := array{};
		if( qj_job.sort == "bring" )
			qj_things := QJB_InPack( who, qj_job );
			if( !qj_things.size() )
				QJB_Tell( who, "You have none of that in your pack." );
				return 0;
			endif
		endif
		var qj_count := QJB_HandIn( who, qj_job.id, qj_things );
		if( qj_count )
			QJB_Tell( who, "Handed in: " + qj_count + "." );
		endif
		return 1;
	endif

	QJB_Tell( who, "Show me a piece, or a bag with them. Press Escape to stop." );
	while( who )
		var qj_shown := Target( who, TGTOPT_NEUTRAL );
		if( !qj_shown )
			return 0;
		endif
		if( !QJB_Carries( who, qj_shown ) )
			QJB_Tell( who, "It has to be in your pack." );
			continue;
		endif
		var qj_things := array{ qj_shown }, qj_answer := "";
		if( qj_shown.IsA( POLCLASS_CONTAINER ) )
			qj_things := EnumerateItemsInContainer( qj_shown, ENUMERATE_ROOT_ONLY );
			qj_answer := "Nothing in there is what they asked for.";
		else
			qj_answer := QJB_Refuses( qj_job, qj_shown );
		endif
		var qj_count := QJB_HandIn( who, qj_job.id, qj_things );
		if( !qj_count )
			QJB_Tell( who, qj_answer );
			continue;
		endif
		QJB_Tell( who, "Handed in: " + qj_count + "." );
		if( !QJB_Find( QJB_Load( who ), qj_job.id ) )
			return 1;	// done and paid
		endif
	endwhile
	return 1;

endfunction
