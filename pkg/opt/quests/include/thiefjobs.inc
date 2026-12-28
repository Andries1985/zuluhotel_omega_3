// thiefjobs.inc -- the Shady Vendor's jobs (2026-12-27): steal a money box in a town or a treasure in a dungeon, then carry it to a buyer in
// another town in time. Spots, buyers and numbers: config/thiefjobs.cfg. The job sits in the character's list of jobstore.inc with sort "steal":
//   goods = the spot, buyer = the town of the buyer, have = 1 once it is stolen, now = what to do next (for the quest journal).
// Nothing is ever stolen from a player, and the thief can't recall or gate from the theft until the job is over (scripts/include/areas.inc, pkg/opt/moongates/moongate/ynwalkOnmoon.src).
use uo;
use os;
use basic;
use cfgfile;
use util;

include ":quests:jobstore";
include "include/lands";	// 2026-12-28: LandAt

const TJ_SHOPBOX  := 0x305C0;
const TJ_PEDESTAL := 0x305C1;
const TJ_GOODS    := 0x305C2;

function TJ_Cfg( tj_block )

	return FindConfigElem( ReadConfigFile( ":quests:thiefjobs" ), tj_block );

endfunction

function TJ_Setting( tj_name, tj_fallback )

	var tj_value := CInt( GetConfigInt( TJ_Cfg( "setup" ), tj_name ) );
	if( tj_value < 1 )
		return tj_fallback;
	endif
	return tj_value;

endfunction

// "x y z" of a block as { x, y, z }.
function TJ_At( tj_elem )

	var tj_parts := SplitWords( CStr( GetConfigString( tj_elem, "At" ) ) );
	return array{ CInt( tj_parts[1] ), CInt( tj_parts[2] ), CInt( tj_parts[3] ) };

endfunction

// The names of all blocks that have this property.
function TJ_Blocks( tj_property )

	var tj_names := array{};
	var tj_file := ReadConfigFile( ":quests:thiefjobs" );
	var tj_keys := GetConfigStringKeys( tj_file );
	foreach tj_key in tj_keys
		if( GetConfigString( FindConfigElem( tj_file, tj_key ), tj_property ) )
			tj_names.append( tj_key );
		endif
	endforeach
	return tj_names;

endfunction

// The place in the list of the job to steal something, 0 when there is none.
function TJ_JobAt( qj_person )

	var tj_i;
	for( tj_i := 1; tj_i <= qj_person.jobs.size(); tj_i := tj_i + 1 )
		if( qj_person.jobs[tj_i].sort == "steal" )
			return tj_i;
		endif
	endfor
	return 0;

endfunction

// The Shady Vendor hands somebody a note. Returns what he says.
function TJ_GiveNote( who )

	var tj_was_critical := Is_Critical();
	set_critical( 1 );
	var tj_line := TJ_NewJob( who );
	set_critical( tj_was_critical );
	return tj_line;

endfunction

function TJ_NewJob( who )

	var tj_skill := CInt( GetEffectiveSkill( who, SKILLID_STEALING ) );
	if( tj_skill < TJ_Setting( "MinStealing", 60 ) )
		return "Your fingers are too slow for my kind of work. Practise.";
	endif
	var qj_person := QJB_Load( who );
	if( TJ_JobAt( qj_person ) )
		return "You already have a note of mine. Read your journal.";
	endif
	if( qj_person.note_at + TJ_Setting( "NoteMinutes", 60 ) * 60 > ReadGameClock() )
		return "One note an hour. I have others to feed.";
	endif

	var tj_fits := array{}, tj_spots := TJ_Blocks( "Difficulty" );
	foreach tj_spot in tj_spots
		if( CInt( GetConfigInt( TJ_Cfg( tj_spot ), "Difficulty" ) ) <= tj_skill + 20 )
			tj_fits.append( tj_spot );
		endif
	endforeach
	if( !tj_fits.size() )
		return "Nothing for you today.";
	endif
	var tj_goal := tj_fits[RandomInt( tj_fits.size() ) + 1];
	var tj_elem := TJ_Cfg( tj_goal );
	var tj_buyer := TJ_PickBuyer( tj_elem );
	if( tj_buyer == "" )
		return "Nothing for you today.";
	endif

	var tj_least := TJ_Setting( "GoldLeast", 500 ), tj_most := TJ_Setting( "GoldMost", 2000 );
	var tj_gold := tj_least + CInt( ( CInt( GetConfigInt( tj_elem, "Difficulty" ) ) - 60 ) * ( tj_most - tj_least ) / 70 ) + RandomInt( 151 );
	if( tj_gold > tj_most )
		tj_gold := tj_most;
	elseif( tj_gold < tj_least )
		tj_gold := tj_least;
	endif
	var tj_place := GetConfigString( tj_elem, "Place" );
	qj_person.jobs.append( struct{ "id" := QJB_NextId(), "town" := tj_buyer, "sort" := "steal", "goods" := tj_goal, "need" := 1, "gold" := tj_gold, "points" := 0,
		"title" := "Steal " + GetConfigString( tj_elem, "Loot" ), "now" := "It is in " + tj_place, "have" := 0, "weight" := 0, "buyer" := tj_buyer,
		"ends_at" := ReadGameClock() + TJ_Setting( "FindMinutes", 120 ) * 60 } );
	qj_person.note_at := ReadGameClock();
	QJB_Save( who, qj_person );
	QJB_Tell( who, "He slips you a note: steal " + GetConfigString( tj_elem, "Loot" ) + " in " + tj_place + ". It pays " + tj_gold + " gold. Your quest journal has it too." );
	return "Read it, then eat it. We never met.";

endfunction

// A buyer in another town on the same land, not too far off; the nearest one when all are far.
function TJ_PickBuyer( tj_elem )

	var tj_from := TJ_At( tj_elem ), tj_realm := GetConfigString( tj_elem, "Realm" ), tj_town := CStr( GetConfigString( tj_elem, "Town" ) );
	if( GetConfigString( tj_elem, "Door" ) )	// a dungeon lies in a corner of the map: measure from its way in
		var tj_door := SplitWords( CStr( GetConfigString( tj_elem, "Door" ) ) );
		tj_from := array{ CInt( tj_door[1] ), CInt( tj_door[2] ), 0 };
	endif
	var tj_near := array{}, tj_nearest := "", tj_least := 99999;
	var tj_buyers := TJ_Blocks( "Buys" );
	foreach tj_buyer in tj_buyers
		var tj_other := TJ_Cfg( tj_buyer );
		if( tj_buyer == tj_town or GetConfigString( tj_other, "Realm" ) != tj_realm )
			continue;
		endif
		var tj_to := TJ_At( tj_other );
		// 2026-12-28: Malas, Ter Mur and Tokuno share a map, but nobody can walk from one to the other
		if( LandAt( tj_realm, tj_from[1], tj_from[2] ) != LandAt( tj_realm, tj_to[1], tj_to[2] ) )
			continue;
		endif
		var tj_far := CoordinateDistance( tj_from[1], tj_from[2], tj_to[1], tj_to[2] );
		if( tj_far <= TJ_Setting( "FarTiles", 2500 ) )
			tj_near.append( tj_buyer );
		endif
		if( tj_far < tj_least )
			tj_least := tj_far;
			tj_nearest := tj_buyer;
		endif
	endforeach
	if( tj_near.size() )
		return tj_near[RandomInt( tj_near.size() ) + 1];
	endif
	return tj_nearest;

endfunction

// Puts the goods of this job in the thief's pack: at the theft, and again after a restart, because they are never saved. 0 when the pack is full.
function TJ_MakeGoods( who, tj_job )

	var tj_goods := CreateItemInBackpack( who, TJ_GOODS, 1 );
	if( !tj_goods )
		return 0;
	endif
	tj_goods.name := GetConfigString( TJ_Cfg( tj_job.goods ), "Loot" );
	SetObjProperty( tj_goods, "TJJob", tj_job.id );
	return tj_goods;

endfunction

// The goods of this job in somebody's pack, or 0.
function TJ_GoodsOf( who, tj_job_id )

	var tj_pack := EnumerateItemsInContainer( who.backpack );
	foreach tj_thing in tj_pack
		if( tj_thing.objtype == TJ_GOODS and CInt( GetObjProperty( tj_thing, "TJJob" ) ) == tj_job_id )
			return tj_thing;
		endif
	endforeach
	return 0;

endfunction
