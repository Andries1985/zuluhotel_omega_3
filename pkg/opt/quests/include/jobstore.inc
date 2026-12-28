// jobstore.inc -- the town job boards (2026-12-27): what hangs on each board, what each character has taken on, and the pay.
// Settings, goods and towns: config/jobs.cfg. Everything is kept in one datafile of this package:
//   board.<town>   Offers (array), RolledAt      a board rolls new jobs when somebody looks at it after an hour
//   who.<serial>   Person (struct)               jobs taken, when one was given up, jobs done today, town points
//   counter        Next                          the number of the next job
// The thief jobs (include/thiefjobs.inc) sit in the same list with sort "steal"; they are given out by the Shady Vendor, not by a board.
use uo;
use os;
use basic;
use cfgfile;
use datafile;
use util;

include "include/attributes";
include ":quests:queststate";		// QP_CreateReward

const QJB_FILE := ":quests:jobstore";
const QJB_HUNT_PROP := "QJobHunt";	// on a character with a hunting job: the only thing a dying monster looks at
const QJB_MESSAGE_HUE := 73;
const QJB_STOLEN := 0x305C2;		// the goods of a thief job

function QJB_Elem( qj_key )

	var qj_file := OpenDataFile( QJB_FILE );
	if( !qj_file )
		CreateDataFile( QJB_FILE, DF_KEYTYPE_STRING );
		qj_file := OpenDataFile( QJB_FILE );
	endif
	if( !qj_file )
		SysLog( "quests: can't open " + QJB_FILE );
		return 0;
	endif
	var qj_elem := qj_file.FindElement( qj_key );
	if( !qj_elem )
		qj_elem := qj_file.CreateElement( qj_key );
	endif
	return qj_elem;		// the file stays loaded, as queststate does

endfunction

function QJB_Cfg( qj_block )

	return FindConfigElem( ReadConfigFile( ":quests:jobs" ), qj_block );

endfunction

// A number of the "Setup jobs" block.
function QJB_Setting( qj_name, qj_fallback )

	var qj_value := CInt( GetConfigInt( QJB_Cfg( "jobs" ), qj_name ) );
	if( qj_value < 1 )
		return qj_fallback;
	endif
	return qj_value;

endfunction

function QJB_TownName( qj_town )

	var qj_name := GetConfigString( QJB_Cfg( qj_town ), "Name" );
	if( !qj_name )
		return "";
	endif
	return qj_name;

endfunction

// The ids of every town in jobs.cfg.
function QJB_Towns()

	var qj_towns := array{};
	var qj_cfg := ReadConfigFile( ":quests:jobs" );
	var qj_keys := GetConfigStringKeys( qj_cfg );
	foreach qj_key in qj_keys
		if( GetConfigString( FindConfigElem( qj_cfg, qj_key ), "Statue" ) )
			qj_towns.append( qj_key );
		endif
	endforeach
	return qj_towns;

endfunction

// ---- what a character has -------------------------------------------------------------------------------------------------------

function QJB_Load( who )

	var qj_person := 0;
	var qj_elem := QJB_Elem( "who." + who.serial );
	if( qj_elem )
		qj_person := qj_elem.GetProp( "Person" );
	endif
	if( TypeOf( qj_person ) != "Struct" )
		qj_person := struct{ "jobs" := array{}, "taken" := array{}, "quit_at" := 0, "day" := 0, "finished" := 0, "points" := dictionary, "note_at" := 0 };
	endif

	// jobs whose time has run out are gone
	var qj_open := array{}, qj_now := ReadGameClock(), qj_late := 0;
	var qj_jobs := qj_person.jobs;
	foreach qj_job in qj_jobs
		if( qj_job.ends_at > qj_now )
			qj_open.append( qj_job );
		else
			qj_late := 1;
			QJB_Tell( who, "Too late: " + qj_job.title + "." );
			if( qj_job.sort == "steal" )
				QJB_DropGoods( who );
			endif
		endif
	endforeach
	qj_person.jobs := qj_open;
	if( qj_late )
		QJB_Save( who, qj_person );
	endif
	var qj_today := CInt( qj_now / 86400 );
	if( qj_person.day != qj_today )
		qj_person.day := qj_today;
		qj_person.finished := 0;
	endif
	return qj_person;

endfunction

function QJB_Save( who, qj_person )

	var qj_elem := QJB_Elem( "who." + who.serial );
	if( !qj_elem )
		return 0;
	endif
	qj_elem.SetProp( "Person", qj_person );
	var qj_hunts := 0, qj_carries := "";
	var qj_jobs := qj_person.jobs;
	foreach qj_job in qj_jobs
		if( qj_job.sort == "kill" )
			qj_hunts := 1;
		elseif( qj_job.sort == "steal" and qj_job.have )
			qj_carries := qj_job.buyer;
		endif
	endforeach
	if( qj_hunts )
		SetObjProperty( who, QJB_HUNT_PROP, 1 );
	else
		EraseObjProperty( who, QJB_HUNT_PROP );
	endif
	if( qj_carries != "" )
		SetObjProperty( who, "QJobCarry", qj_carries );	// the town of the buyer: thiefkeeper.src looks for these
	else
		EraseObjProperty( who, "QJobCarry" );
	endif
	return 1;

endfunction

// Stolen goods are worth nothing once the job is over.
function QJB_DropGoods( who )

	var qj_pack := EnumerateItemsInContainer( who.backpack );
	foreach thing in qj_pack
		if( thing.objtype == QJB_STOLEN )
			DestroyItem( thing );
		endif
	endforeach

endfunction

// Where a job is in the list, 0 when it is gone.
function QJB_Find( qj_person, qj_id )

	var qj_i;
	for( qj_i := 1; qj_i <= qj_person.jobs.size(); qj_i := qj_i + 1 )
		if( qj_person.jobs[qj_i].id == qj_id )
			return qj_i;
		endif
	endfor
	return 0;

endfunction

function QJB_Points( qj_person, qj_town )

	return CInt( qj_person.points[qj_town] );

endfunction

function QJB_Tell( who, qj_text )

	SendSysMessage( who, qj_text, 3, QJB_MESSAGE_HUE );

endfunction

// ---- the boards -----------------------------------------------------------------------------------------------------------------

function QJB_NextId()

	var qj_elem := QJB_Elem( "counter" );
	var qj_id := CInt( qj_elem.GetProp( "Next" ) ) + 1;
	qj_elem.SetProp( "Next", qj_id );
	return qj_id;

endfunction

// The jobs on a town's board now.
function QJB_Offers( qj_town )

	if( QJB_TownName( qj_town ) == "" )
		return array{};
	endif
	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_elem := QJB_Elem( "board." + qj_town );
	var qj_offers := qj_elem.GetProp( "Offers" );
	var qj_rolled_at := CInt( qj_elem.GetProp( "RolledAt" ) );
	if( TypeOf( qj_offers ) != "Array" or ReadGameClock() >= qj_rolled_at + QJB_Setting( "RollMinutes", 60 ) * 60 )
		qj_offers := QJB_Roll( qj_town );
		qj_elem.SetProp( "Offers", qj_offers );
		qj_elem.SetProp( "RolledAt", ReadGameClock() );
	endif
	set_critical( qj_was_critical );
	return qj_offers;

endfunction

function QJB_Roll( qj_town )

	var qj_offers := array{};
	var qj_town_elem := QJB_Cfg( qj_town );

	var qj_types := QJB_Some( GetConfigStringArray( qj_town_elem, "Kill" ), QJB_Setting( "OffersKill", 3 ) );
	foreach qj_type in qj_types
		var qj_plural := GetConfigString( QJB_Cfg( qj_type ), "Plural" );
		if( !qj_plural )
			continue;
		endif
		var qj_few := QJB_Setting( "KillFewest", 8 );
		var qj_need := qj_few + RandomInt( QJB_Setting( "KillMost", 20 ) - qj_few + 1 );
		qj_offers.append( struct{ "id" := QJB_NextId(), "town" := qj_town, "sort" := "kill", "goods" := qj_type, "need" := qj_need, "gold" := 0, "points" := 4,
			"title" := "Slay " + qj_need + " " + qj_plural } );
	endforeach

	var qj_raw := QJB_Some( QJB_GoodsOf( array{ "bring" } ), QJB_Setting( "OffersBring", 2 ) );
	foreach qj_goods in qj_raw
		qj_offers.append( QJB_GoodsOffer( qj_town, qj_goods ) );
	endforeach
	var qj_made := QJB_Some( QJB_GoodsOf( array{ "craft", "brew" } ), QJB_Setting( "OffersCraft", 2 ) );
	foreach qj_goods in qj_made
		qj_offers.append( QJB_GoodsOffer( qj_town, qj_goods ) );
	endforeach
	return qj_offers;

endfunction

// So many different ones out of a list.
function QJB_Some( qj_list, qj_count )

	var qj_some := array{};
	if( TypeOf( qj_list ) != "Array" )
		return qj_some;
	endif
	while( qj_some.size() < qj_count and qj_list.size() )
		var qj_pick := RandomInt( qj_list.size() ) + 1;
		qj_some.append( qj_list[qj_pick] );
		qj_list.erase( qj_pick );
	endwhile
	return qj_some;

endfunction

function QJB_GoodsOf( qj_sorts )

	var qj_goods := array{};
	var qj_cfg := ReadConfigFile( ":quests:jobs" );
	var qj_keys := GetConfigStringKeys( qj_cfg );
	foreach qj_key in qj_keys
		if( GetConfigString( FindConfigElem( qj_cfg, qj_key ), "Sort" ) in qj_sorts )
			qj_goods.append( qj_key );
		endif
	endforeach
	return qj_goods;

endfunction

function QJB_GoodsOffer( qj_town, qj_goods )

	var qj_elem := QJB_Cfg( qj_goods );
	var qj_sort := GetConfigString( qj_elem, "Sort" );
	var qj_few := CInt( GetConfigInt( qj_elem, "Fewest" ) );
	var qj_step := CInt( GetConfigInt( qj_elem, "Step" ) );
	if( qj_step < 1 )
		qj_step := 1;
	endif
	var qj_need := qj_few + RandomInt( CInt( ( CInt( GetConfigInt( qj_elem, "Most" ) ) - qj_few ) / qj_step ) + 1 ) * qj_step;
	var qj_gold := qj_need * CInt( GetConfigInt( qj_elem, "Gold" ) );
	if( qj_sort == "bring" )
		qj_gold := CInt( qj_gold / 10 );
	endif
	return struct{ "id" := QJB_NextId(), "town" := qj_town, "sort" := qj_sort, "goods" := qj_goods, "need" := qj_need, "gold" := qj_gold,
		"points" := CInt( GetConfigInt( qj_elem, "Points" ) ), "title" := "Bring " + qj_need + " " + GetConfigString( qj_elem, "Name" ) };

endfunction

// What one monster of this level is worth.
function QJB_KillPay( qj_level )

	if( qj_level > 8 )
		qj_level := 8;
	elseif( qj_level < 1 )
		qj_level := 1;
	endif
	return CInt( GetConfigInt( QJB_Cfg( "killpay" ), "Level" + qj_level ) );

endfunction

// One line about the pay of a job, taken or not.
function QJB_PayText( qj_job )

	if( qj_job.sort == "kill" )
		return "" + QJB_KillPay( 1 ) + " to " + QJB_KillPay( 8 ) + " gold for each, more for strong ones";
	endif
	return "" + qj_job.gold + " gold and " + qj_job.points + " town points";

endfunction

// ---- taking, giving up, being paid ----------------------------------------------------------------------------------------------

// "" when it worked, or why not.
function QJB_Take( who, qj_town, qj_id )

	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_answer := QJB_TakeNow( who, qj_town, qj_id );
	set_critical( qj_was_critical );
	return qj_answer;

endfunction

function QJB_TakeNow( who, qj_town, qj_id )

	var qj_person := QJB_Load( who );
	var qj_working := 0;
	var qj_jobs := qj_person.jobs;
	foreach qj_job in qj_jobs
		if( qj_job.sort != "steal" )
			qj_working := qj_working + 1;
		endif
	endforeach
	if( qj_working >= QJB_Setting( "MaxActive", 3 ) )
		return "You have " + qj_working + " jobs already. Finish one first.";
	endif
	var qj_wait := qj_person.quit_at + QJB_Setting( "GiveUpMinutes", 30 ) * 60 - ReadGameClock();
	if( qj_person.quit_at and qj_wait > 0 )
		return "You gave up a job. You can take a new one in " + QP_FormatCooldown( qj_wait ) + ".";
	endif
	if( qj_person.finished + qj_working >= QJB_Setting( "PerDay", 20 ) )
		return "That is enough work for one day. Come back tomorrow.";
	endif
	if( qj_id in qj_person.taken )
		return "You had that job already.";
	endif
	var qj_offers := QJB_Offers( qj_town );
	foreach qj_offer in qj_offers
		if( qj_offer.id == qj_id )
			qj_offer.+ends_at := ReadGameClock() + QJB_Setting( "HoursToFinish", 48 ) * 3600;
			qj_offer.+have := 0;
			qj_offer.+weight := 0;	// hunting: the levels of the monsters added up
			qj_person.jobs.append( qj_offer );
			qj_person.taken.append( qj_id );
			while( qj_person.taken.size() > 60 )
				qj_person.taken.erase( 1 );
			endwhile
			QJB_Save( who, qj_person );
			return "";
		endif
	endforeach
	return "That job is no longer on the board.";

endfunction

function QJB_GiveUp( who, qj_id )

	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_person := QJB_Load( who );
	var qj_at := QJB_Find( qj_person, qj_id );
	if( qj_at )
		var qj_sort := qj_person.jobs[qj_at].sort;
		qj_person.jobs.erase( qj_at );
		if( qj_sort != "steal" )
			qj_person.quit_at := ReadGameClock();
		else
			QJB_DropGoods( who );
		endif
		QJB_Save( who, qj_person );
	endif
	set_critical( qj_was_critical );
	return qj_at;

endfunction

// Pays for a finished job. Only call this inside set_critical, with the person just loaded.
function QJB_Pay( who, byref qj_person, qj_at )

	var qj_job := qj_person.jobs[qj_at];
	var qj_points := qj_job.points;
	if( qj_job.sort == "kill" )
		qj_points := qj_points + CInt( qj_job.weight / 6 );
	endif
	qj_person.jobs.erase( qj_at );
	qj_person.finished := qj_person.finished + 1;
	qj_person.points[qj_job.town] := QJB_Points( qj_person, qj_job.town ) + qj_points;
	QJB_Save( who, qj_person );
	if( qj_job.gold > 0 )
		QP_CreateReward( who, UOBJ_GOLD_COIN, qj_job.gold );
	endif
	QJB_Tell( who, QJB_TownName( qj_job.town ) + " thanks you: " + qj_job.gold + " gold and " + qj_points + " town points." );
	return 1;

endfunction

// ---- hunting --------------------------------------------------------------------------------------------------------------------

// One monster counts for one job only, the oldest that wants it. Called by jobkill.src.
function QJB_CountKill( who, qj_type, qj_level )

	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_person := QJB_Load( who );
	var qj_text := "", qj_i;
	for( qj_i := 1; qj_i <= qj_person.jobs.size(); qj_i := qj_i + 1 )
		var qj_job := qj_person.jobs[qj_i];
		if( qj_job.sort != "kill" )
			continue;
		endif
		if( qj_job.goods != qj_type or qj_job.have >= qj_job.need )
			continue;
		endif
		qj_job.have := qj_job.have + 1;
		qj_job.gold := qj_job.gold + QJB_KillPay( qj_level );
		qj_job.weight := qj_job.weight + qj_level;
		qj_person.jobs[qj_i] := qj_job;
		qj_text := qj_job.title + ": " + qj_job.have + " of " + qj_job.need;
		if( qj_job.have >= qj_job.need )
			qj_text := qj_text + ". Any town's job board pays you.";
		endif
		break;
	endfor
	QJB_Save( who, qj_person );	// also when nothing counted: the mark goes when the last hunting job has run out
	set_critical( qj_was_critical );
	if( qj_text != "" )
		QJB_Tell( who, qj_text );
	endif
	return 1;

endfunction

// ---- bringing things ------------------------------------------------------------------------------------------------------------

// "" when this item counts for the job, or why not.
function QJB_Refuses( qj_job, thing )

	var qj_elem := QJB_Cfg( qj_job.goods );
	if( qj_job.sort == "brew" )
		if( CStr( GetObjProperty( thing, "LiquorKind" ) ) != GetConfigString( qj_elem, "Liquor" ) or !GetObjProperty( thing, "LiquorKind" ) )
			return "That isn't the drink they asked for.";
		endif
		if( CInt( GetObjProperty( thing, "LiquorAge" ) ) < CInt( GetConfigInt( qj_elem, "Age" ) ) )
			return "That hasn't aged long enough.";
		endif
	else
		if( !( thing.objtype in GetConfigIntArray( qj_elem, "Objtype" ) ) )
			return "That isn't what they asked for.";
		endif
		if( qj_job.sort == "craft" and !GetObjProperty( thing, "IsExceptional" ) )
			return "They asked for an exceptional piece.";
		endif
	endif
	if( thing.newbie or thing.insured )
		return "They won't take something you'd never lose.";
	endif
	return "";

endfunction

// Hands in what is in qj_things, no more than the job still needs. Returns how many were taken; a full job is paid at once.
function QJB_HandIn( who, qj_id, qj_things )

	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_person := QJB_Load( who );
	var qj_at := QJB_Find( qj_person, qj_id );
	var qj_taken := 0;
	if( qj_at )
		var qj_job := qj_person.jobs[qj_at];
		if( qj_job.sort != "kill" and qj_job.sort != "steal" )
			foreach thing in qj_things
				var qj_open := qj_job.need - qj_job.have;
				if( qj_open < 1 )
					break;
				endif
				if( !thing )
					continue;
				endif
				if( QJB_Refuses( qj_job, thing ) != "" or !QJB_Carries( who, thing ) )
					continue;
				endif
				var qj_part := thing.amount, qj_done;
				if( qj_part > qj_open )
					qj_part := qj_open;
					qj_done := SubtractAmount( thing, qj_part );
				else
					qj_done := DestroyItem( thing );
				endif
				if( qj_done )
					qj_job.have := qj_job.have + qj_part;
					qj_taken := qj_taken + qj_part;
				endif
			endforeach
			qj_person.jobs[qj_at] := qj_job;
			QJB_Save( who, qj_person );
		endif
		if( qj_job.sort != "steal" and qj_job.have >= qj_job.need )
			QJB_Pay( who, qj_person, qj_at );
		endif
	endif
	set_critical( qj_was_critical );
	return qj_taken;

endfunction

// Everything loose in the pack that counts for the job.
function QJB_InPack( who, qj_job )

	var qj_things := array{};
	var qj_pack := EnumerateItemsInContainer( who.backpack );
	foreach thing in qj_pack
		if( QJB_Refuses( qj_job, thing ) == "" )
			qj_things.append( thing );
		endif
	endforeach
	return qj_things;

endfunction

// Is it in this character's backpack, or in a bag in there?
function QJB_Carries( who, thing )

	var qj_steps := 0, qj_holder := thing.container;
	while( qj_holder and qj_steps < 20 )
		if( qj_holder.serial == who.backpack.serial )
			return 1;
		endif
		qj_holder := qj_holder.container;
		qj_steps := qj_steps + 1;
	endwhile
	return 0;

endfunction

// ---- town points ----------------------------------------------------------------------------------------------------------------

// The thanks of a town as { number, name, points, south, east, hue }; east is 0 when there is only one picture.
function QJB_Thanks( qj_town )

	var qj_list := array{}, qj_n := 1;
	var qj_town_elem := QJB_Cfg( qj_town );
	var qj_statue := SplitWords( GetConfigString( qj_town_elem, "Statue" ), "|" );
	while( qj_n < 50 )
		var qj_elem := QJB_Cfg( CStr( qj_n ) );
		if( !qj_elem )
			break;
		endif
		var qj_item := SplitWords( GetConfigString( qj_elem, "Item" ) );
		var qj_south, qj_east, qj_what := "";
		if( qj_item[1] == "Banner" )
			qj_south := CInt( GetConfigInt( qj_town_elem, "Banner" ) );
			qj_east := qj_south - 1;
		elseif( qj_item[1] == "Statue" )
			qj_what := qj_statue[1];
			qj_south := CInt( qj_statue[2] );
			qj_east := CInt( qj_statue[3] );
		else
			qj_south := CInt( qj_item[1] );
			qj_east := CInt( qj_item[2] );
		endif
		var qj_name := StrReplace( GetConfigString( qj_elem, "Name" ), "%town%", QJB_TownName( qj_town ) );
		qj_name := StrReplace( qj_name, "%statue%", qj_what );
		var qj_hue := 0;
		if( CInt( GetConfigInt( qj_elem, "Coloured" ) ) )
			qj_hue := CInt( GetConfigInt( qj_town_elem, "Hue" ) );
		endif
		qj_list.append( struct{ "name" := qj_name, "points" := CInt( GetConfigInt( qj_elem, "Points" ) ), "south" := qj_south, "east" := qj_east, "hue" := qj_hue } );
		qj_n := qj_n + 1;
	endwhile
	return qj_list;

endfunction

// "" when it is in the pack, or why not.
function QJB_BuyThanks( who, qj_town, qj_number, qj_facing_east )

	var qj_list := QJB_Thanks( qj_town );
	var qj_gift := qj_list[qj_number];
	if( !qj_gift )
		return "The town doesn't have that.";
	endif
	var qj_objtype := qj_gift.south;
	if( qj_facing_east and qj_gift.east )
		qj_objtype := qj_gift.east;
	endif
	var qj_was_critical := Is_Critical();
	set_critical( 1 );
	var qj_answer := "";
	var qj_person := QJB_Load( who );
	var qj_has := QJB_Points( qj_person, qj_town );
	if( qj_has < qj_gift.points )
		qj_answer := "You need " + qj_gift.points + " points of this town. You have " + qj_has + ".";
	else
		var qj_made := CreateItemInBackpack( who, qj_objtype, 1 );
		if( !qj_made )
			qj_answer := "Make room in your pack first.";
		else
			qj_made.name := qj_gift.name;
			if( qj_gift.hue )
				qj_made.color := qj_gift.hue;
			endif
			qj_person.points[qj_town] := qj_has - qj_gift.points;
			QJB_Save( who, qj_person );
		endif
	endif
	set_critical( qj_was_critical );
	return qj_answer;

endfunction
