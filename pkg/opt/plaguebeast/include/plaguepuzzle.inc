// plaguepuzzle.inc -- the Plague Beast Lord puzzle: state, rules and window (2026-12-11).
//
// Modelled on OSI's (ServUO PlagueBeastBackpack / PlagueBeastOrgans): the same organs at the same places in
// the same window art (gump 0x2A63), but every piece is worked with a button instead of drag and drop.
// Scissors, bandages and the healthy gland only have to be in the player's pack.
//
// The state is one struct, kept in CProp PuzzleState on the Lord so the opener can close the window and
// open it again with a blade:
//   organs   seven structs: kind ("maiden" / "rock" / "rubble" / "backup"), x, y, opened, brain (its hue, 0 =
//            none), taken, wound (0 none, 1 bleeding, 2 bandaged), bleedat (game clock the wound kills at),
//            hue + veins[4]{hue, cut} + cutsleft (rubble), stage (backup: 0 closed, 1 diseased gland showing,
//            2 gland ripped out, 3 healed and open)
//   hand     brain hues the player holds
//   placed   four flags, one per receptacle (PP_BRAIN_HUES order)
//   core     1 once the core is exposed
//   ends     game clock at which the puzzle runs out
//   beat     flips each time the window is drawn (the heart's two pictures)
//
// Buttons: 100+i organ i's main action, 200+i*10+v vein v of organ i, 300+i bandage organ i's wound,
// 400+r receptacle r, 500 the core.

use uo;
use os;
use util;

include ":mdgumps:gumps";
include "include/client";
include "include/dotempmods";	// SetPoison
include "include/combatlog";

const PP_GUMP_ART      := 0x2A63;
const PP_SECONDS       := 90;		// once it is cut open
const PP_BLEED_SECONDS := 8;		// to bandage a wound
const PP_CUT_SECONDS   := 3;		// scissors on an organ or a vein
const PP_VEIN_PENALTY  := 15;		// seconds lost to the wrong vein
const PP_VEIN_POISON   := 3;		// and its poison level
const PP_RANGE         := 2;
const PP_BRAIN_ART     := 0x1CF0;
const PP_BTN_UP        := 0x4B9;
const PP_BTN_DOWN      := 0x4BA;
const PP_OBJ_BANDAGE   := 0x0E21;
const PP_OBJ_GLAND     := 0x4000D0;
const PP_OBJ_CORE      := 0x4000D1;

function PP_BrainHues()
	return array{ 0x42, 0x54, 0x2B, 0x60 };	// the four receptacles, in button order
endfunction

// ---------------------------------------------------------------------------------------------- new puzzle
function PP_NewState()

	// OSI's organ slots: [kind][slot] = { x, y }; the sixth slot is always a rock organ
	var pp_rock   := array{ array{275,85}, array{360,111}, array{375,184}, array{332,228}, array{141,105}, array{189,75} };
	var pp_maiden := array{ array{274,34}, array{327,89},  array{354,168}, array{304,225}, array{113,86},  array{189,75} };
	var pp_rubble := array{ array{276,79}, array{369,117}, array{372,192}, array{336,230}, array{141,116}, array{189,75} };
	var pp_rubble_hues := array{ 0xD, 0x17, 0x2B, 0x42, 0x54, 0x5D };

	var pp_st := struct;
	pp_st.+organs := array{};
	pp_st.+hand := array{};
	pp_st.+placed := array{ 0, 0, 0, 0 };
	pp_st.+core := 0;
	pp_st.+ends := ReadGameClock() + PP_SECONDS;
	pp_st.+beat := 0;

	var pp_slot;
	for( pp_slot := 1; pp_slot <= 6; pp_slot := pp_slot + 1 )
		var pp_kind := RandomInt( 3 );
		if( pp_slot == 6 )
			pp_kind := 0;
		endif
		var pp_organ := struct;
		pp_organ.+kind := "rock";
		var pp_at := pp_rock[pp_slot];
		if( pp_kind == 1 )
			pp_organ.kind := "maiden";
			pp_at := pp_maiden[pp_slot];
		elseif( pp_kind == 2 )
			pp_organ.kind := "rubble";
			pp_at := pp_rubble[pp_slot];
		endif
		pp_organ.+x := pp_at[1];
		pp_organ.+y := pp_at[2];
		pp_organ.+opened := 0;
		pp_organ.+brain := 0;
		pp_organ.+taken := 0;
		pp_organ.+wound := 0;
		pp_organ.+bleedat := 0;
		pp_organ.+stage := 0;
		pp_organ.+hue := 0;
		pp_organ.+cutsleft := 0;
		pp_organ.+veins := array{};
		if( pp_organ.kind == "rubble" )
			// three veins must be cut to open it; the fourth, in the organ's own colour, is the poisoned one
			pp_organ.hue := pp_rubble_hues[ RandomInt( pp_rubble_hues.size() ) + 1 ];
			pp_organ.cutsleft := 3;
			var pp_own := RandomInt( 4 ) + 1;
			var pp_v;
			for( pp_v := 1; pp_v <= 4; pp_v := pp_v + 1 )
				var pp_vein := struct;
				pp_vein.+hue := pp_organ.hue;
				pp_vein.+cut := 0;
				if( pp_v != pp_own )
					var pp_try := 0;
					while( pp_vein.hue == pp_organ.hue and pp_try < 20 )
						pp_vein.hue := pp_rubble_hues[ RandomInt( pp_rubble_hues.size() ) + 1 ];
						pp_try := pp_try + 1;
					endwhile
					if( pp_vein.hue == pp_organ.hue )
						pp_vein.hue := 0xD;
						if( pp_organ.hue == 0xD )
							pp_vein.hue := 0x17;
						endif
					endif
				endif
				pp_organ.veins.append( pp_vein );
			endfor
		endif
		pp_st.organs.append( pp_organ );
	endfor

	var pp_backup := struct;
	pp_backup.+kind := "backup";
	pp_backup.+x := 129;
	pp_backup.+y := 214;
	pp_backup.+opened := 0;
	pp_backup.+brain := 0;
	pp_backup.+taken := 0;
	pp_backup.+wound := 0;
	pp_backup.+bleedat := 0;
	pp_backup.+stage := 0;
	pp_backup.+hue := 0;
	pp_backup.+cutsleft := 0;
	pp_backup.+veins := array{};
	pp_st.organs.append( pp_backup );

	// four of the seven organs hold a brain, one of each colour
	var pp_free := array{ 1, 2, 3, 4, 5, 6, 7 };
	var pp_hues := PP_BrainHues();
	foreach pp_hue in pp_hues
		var pp_pick := RandomInt( pp_free.size() ) + 1;
		var pp_all := pp_st.organs;
		var pp_lucky := pp_all[ pp_free[pp_pick] ];
		pp_lucky.brain := pp_hue;
		pp_all[ pp_free[pp_pick] ] := pp_lucky;
		pp_st.organs := pp_all;
		pp_free.erase( pp_pick );
	endforeach

	return pp_st;

endfunction

// ---------------------------------------------------------------------------------------------- helpers
function PP_Save( pp_lord, byref pp_st )

	SetObjProperty( pp_lord, "PuzzleState", pp_st );
	SetObjProperty( pp_lord, "#PuzzleEnd", pp_st.ends );
	// the earliest wound still bleeding is the next thing that can kill the beast
	var pp_bleed := 0;
	var pp_organs := pp_st.organs;
	foreach pp_organ in pp_organs
		if( pp_organ.wound == 1 )
			if( !pp_bleed or pp_organ.bleedat < pp_bleed )
				pp_bleed := pp_organ.bleedat;
			endif
		endif
	endforeach
	SetObjProperty( pp_lord, "#PuzzleBleed", pp_bleed );

endfunction

function PP_Bleeding( byref pp_st )

	var pp_organs := pp_st.organs;
	foreach pp_organ in pp_organs
		if( pp_organ.wound == 1 )
			return 1;
		endif
	endforeach
	return 0;

endfunction

// A step of the puzzle: shown above the beast for everyone nearby, and in the combat log.
function PP_Step( pp_lord, pp_who, pp_text )

	PrintTextAbove( pp_lord, "*" + pp_who.name + " " + pp_text + "*" );
	if( CLogOn() )
		CLogPrint( "PUZZLE " + pp_who.name + " " + pp_text );
	endif

endfunction

function PP_FindInPack( pp_who, pp_objtype )

	if( !pp_who.backpack )
		return 0;
	endif
	var pp_items := EnumerateItemsInContainer( pp_who.backpack );
	foreach pp_item in pp_items
		if( pp_item.objtype == pp_objtype )
			return pp_item;
		endif
	endforeach
	return 0;

endfunction

function PP_HasScissors( pp_who )

	if( PP_FindInPack( pp_who, 0x0F9E ) )
		return 1;
	endif
	if( PP_FindInPack( pp_who, 0x0F9F ) )
		return 1;
	endif
	SendSysMessage( pp_who, "This is too crude an implement for such a procedure. You need scissors in your pack." );
	return 0;

endfunction

function PP_Wound( byref pp_organ )

	pp_organ.wound := 1;
	pp_organ.bleedat := ReadGameClock() + PP_BLEED_SECONDS;

endfunction

function PP_Hold( byref pp_st, pp_hue )

	var pp_hand_now := pp_st.hand;
	pp_hand_now.append( pp_hue );
	pp_st.hand := pp_hand_now;

endfunction

// All four brains in and nothing bleeding: the core opens.
function PP_CheckCore( pp_who, pp_lord, byref pp_st )

	if( pp_st.core )
		return 1;
	endif
	var pp_placed := pp_st.placed;
	foreach pp_flag in pp_placed
		if( !pp_flag )
			return 0;
		endif
	endforeach
	if( PP_Bleeding( pp_st ) )
		SendSysMessage( pp_who, "The plague beast is still bleeding from open wounds. You must seal any bleeding wounds before the core will open!" );
		return 0;
	endif
	pp_st.core := 1;
	PlaySoundEffect( pp_lord, 0x21 );
	PP_Step( pp_lord, pp_who, "exposes the plague beast's core" );
	return 1;

endfunction

// ---------------------------------------------------------------------------------------------- one button
// Returns "" to carry on, "solved" when the core is cut free. The caller saves the state.
function PP_Press( pp_who, pp_lord, byref pp_st, pp_btn )

	if( pp_btn == 500 )
		if( !pp_st.core )
			return "";
		endif
		if( !PP_HasScissors( pp_who ) )
			return "";
		endif
		return "solved";
	endif

	if( pp_btn >= 401 and pp_btn <= 404 )
		var pp_r := pp_btn - 400;
		var pp_hues := PP_BrainHues();
		if( pp_st.placed[pp_r] )
			return "";
		endif
		var pp_slot := 0;
		var pp_h;
		for( pp_h := 1; pp_h <= pp_st.hand.size(); pp_h := pp_h + 1 )
			if( pp_st.hand[pp_h] == pp_hues[pp_r] )
				pp_slot := pp_h;
			endif
		endfor
		if( !pp_slot )
			SendSysMessage( pp_who, "You are not holding an organ of that colour." );
			return "";
		endif
		var pp_hand_now := pp_st.hand;
		pp_hand_now.erase( pp_slot );
		pp_st.hand := pp_hand_now;
		var pp_placed_now := pp_st.placed;
		pp_placed_now[pp_r] := 1;
		pp_st.placed := pp_placed_now;
		PlaySoundEffect( pp_lord, 0x1BA );
		SendSysMessage( pp_who, "You place the organ in the fleshy receptacle near the core." );
		PP_Step( pp_lord, pp_who, "places an organ near the core" );
		PP_CheckCore( pp_who, pp_lord, pp_st );
		return "";
	endif

	var pp_i := 0;
	var pp_vein_no := 0;
	var pp_action := "";
	if( pp_btn >= 101 and pp_btn <= 107 )
		pp_i := pp_btn - 100;
		pp_action := "main";
	elseif( pp_btn >= 301 and pp_btn <= 307 )
		pp_i := pp_btn - 300;
		pp_action := "bandage";
	elseif( pp_btn >= 211 and pp_btn <= 274 )
		pp_i := CInt( ( pp_btn - 200 ) / 10 );
		pp_vein_no := ( pp_btn - 200 ) % 10;
		pp_action := "vein";
	endif
	if( pp_i < 1 or pp_i > pp_st.organs.size() )
		return "";
	endif
	var pp_organ := pp_st.organs[pp_i];

	if( pp_action == "bandage" )
		if( pp_organ.wound != 1 )
			return "";
		endif
		var pp_bandage := PP_FindInPack( pp_who, PP_OBJ_BANDAGE );
		if( !pp_bandage )
			SendSysMessage( pp_who, "You have no bandages to seal the wound with!" );
			return "";
		endif
		SubtractAmount( pp_bandage, 1 );
		pp_organ.wound := 2;
		pp_organ.bleedat := 0;
		PP_StoreOrgan( pp_st, pp_i, pp_organ );
		SendSysMessage( pp_who, "* You patch up the wound with a bandage *" );
		PP_Step( pp_lord, pp_who, "patches up a wound" );
		PP_CheckCore( pp_who, pp_lord, pp_st );
		return "";
	endif

	if( pp_action == "vein" )
		if( pp_organ.kind != "rubble" or pp_vein_no < 1 or pp_vein_no > 4 )
			return "";
		endif
		var pp_veins := pp_organ.veins;
		var pp_cutting := pp_veins[pp_vein_no];
		if( pp_cutting.cut )
			SendSysMessage( pp_who, "This vein has already been cut." );
			return "";
		endif
		if( !PP_HasScissors( pp_who ) )
			return "";
		endif
		SendSysMessage( pp_who, "You begin cutting through the vein." );
		PP_Step( pp_lord, pp_who, "begins cutting through a vein" );
		Sleep( PP_CUT_SECONDS );
		PlaySoundEffect( pp_lord, 0x199 );
		pp_cutting.cut := 1;
		pp_veins[pp_vein_no] := pp_cutting;
		pp_organ.veins := pp_veins;
		if( pp_cutting.hue == pp_organ.hue )
			// the vein in the organ's own colour: poison, and time lost (OSI ends the puzzle here)
			SendSysMessage( pp_who, "* As you cut the vein, a cloud of poison is expelled from the plague beast's organ *" );
			PlaySoundEffect( pp_who, 0x22F );
			SetPoison( pp_who, PP_VEIN_POISON, "The plague beast's poison burns in your veins!" );
			pp_st.ends := pp_st.ends - PP_VEIN_PENALTY;
			PP_Step( pp_lord, pp_who, "cuts the wrong vein and is engulfed in poison" );
		elseif( !pp_organ.opened )
			pp_organ.cutsleft := pp_organ.cutsleft - 1;
			if( pp_organ.cutsleft <= 0 )
				pp_organ.opened := 1;
				if( !pp_organ.brain )
					PP_Wound( pp_organ );
				endif
				PP_Step( pp_lord, pp_who, "opens an organ" );
			endif
		endif
		PP_StoreOrgan( pp_st, pp_i, pp_organ );
		return "";
	endif

	if( pp_action != "main" )
		return "";
	endif

	// ---- the organ's own button: what it does depends on how far the organ is
	if( pp_organ.kind == "maiden" )
		if( !pp_organ.opened )
			pp_organ.opened := 1;
			PlaySoundEffect( pp_lord, 0x187 );
			PP_Step( pp_lord, pp_who, "pries an organ open" );
		elseif( pp_organ.brain and !pp_organ.taken )
			pp_organ.taken := 1;
			PP_Hold( pp_st, pp_organ.brain );
			SendSysMessage( pp_who, "* You rip the organ out of the plague beast's flesh *" );
			PP_Step( pp_lord, pp_who, "rips an organ out" );
		endif

	elseif( pp_organ.kind == "rock" )
		if( !pp_organ.opened )
			if( !PP_HasScissors( pp_who ) )
				return "";
			endif
			SendSysMessage( pp_who, "You carefully cut into the organ." );
			PP_Step( pp_lord, pp_who, "carefully cuts into an organ" );
			Sleep( PP_CUT_SECONDS );
			PlaySoundEffect( pp_lord, 0x50 );
			pp_organ.opened := 1;
			if( !pp_organ.brain )
				PP_Wound( pp_organ );
			endif
		elseif( pp_organ.brain and !pp_organ.taken )
			pp_organ.taken := 1;
			PP_Hold( pp_st, pp_organ.brain );
			PP_Wound( pp_organ );
			SendSysMessage( pp_who, "* You rip the organ out of the plague beast's flesh *" );
			PP_Step( pp_lord, pp_who, "rips an organ out, and the wound bleeds" );
		else
			SendSysMessage( pp_who, "You have already cut this organ open." );
		endif

	elseif( pp_organ.kind == "rubble" )
		if( !pp_organ.opened )
			SendSysMessage( pp_who, "Its veins hold it shut." );
		elseif( pp_organ.brain and !pp_organ.taken )
			pp_organ.taken := 1;
			PP_Hold( pp_st, pp_organ.brain );
			PP_Wound( pp_organ );
			SendSysMessage( pp_who, "* You rip the organ out of the plague beast's flesh *" );
			PP_Step( pp_lord, pp_who, "rips an organ out, and the wound bleeds" );
		endif

	elseif( pp_organ.kind == "backup" )
		if( pp_organ.stage == 0 )
			if( !PP_HasScissors( pp_who ) )
				return "";
			endif
			SendSysMessage( pp_who, "You carefully cut into the organ." );
			PP_Step( pp_lord, pp_who, "carefully cuts into an organ" );
			Sleep( PP_CUT_SECONDS );
			PlaySoundEffect( pp_lord, 0x50 );
			pp_organ.stage := 1;
			pp_organ.opened := 1;
		elseif( pp_organ.stage == 1 )
			pp_organ.stage := 2;
			SendSysMessage( pp_who, "* You rip the diseased gland out of the plague beast's flesh *" );
			PP_Step( pp_lord, pp_who, "rips out a diseased gland" );
		elseif( pp_organ.stage == 2 )
			var pp_gland := PP_FindInPack( pp_who, PP_OBJ_GLAND );
			if( !pp_gland )
				SendSysMessage( pp_who, "The organ sac needs a healthy gland, carved from a lesser plague beast." );
				return "";
			endif
			DestroyItem( pp_gland );
			PlaySoundEffect( pp_lord, 0x20 );
			SendSysMessage( pp_who, "* You place the healthy gland inside the organ sac *" );
			PP_Step( pp_lord, pp_who, "places a healthy gland inside the organ sac" );
			Sleep( 3 );
			pp_organ.stage := 3;
		elseif( pp_organ.brain and !pp_organ.taken )
			pp_organ.taken := 1;
			PP_Hold( pp_st, pp_organ.brain );
			PP_Wound( pp_organ );
			SendSysMessage( pp_who, "* You rip the organ out of the plague beast's flesh *" );
			PP_Step( pp_lord, pp_who, "rips an organ out, and the wound bleeds" );
		endif
	endif

	PP_StoreOrgan( pp_st, pp_i, pp_organ );
	return "";

endfunction

// Structs and arrays are copied on assignment, so a changed organ is written back into the state whole.
function PP_StoreOrgan( byref pp_st, pp_i, byref pp_organ )

	var pp_all := pp_st.organs;
	pp_all[pp_i] := pp_organ;
	pp_st.organs := pp_all;

endfunction

// ---------------------------------------------------------------------------------------------- the window
function PP_Pic( byref pp_gump, pp_x, pp_y, pp_art, pp_hue := 0 )
	GFTilePic( pp_gump, pp_x, pp_y, pp_art, pp_hue );
endfunction

function PP_Button( byref pp_gump, pp_x, pp_y, pp_value )
	GFAddButton( pp_gump, pp_x, pp_y, PP_BTN_UP, PP_BTN_DOWN, GF_CLOSE_BTN, pp_value );
endfunction

// The wound of organ pp_i: bleeding (with its bandage button) or bandaged.
function PP_DrawWound( byref pp_gump, pp_organ, pp_i, pp_dx, pp_dy )

	if( pp_organ.wound == 1 )
		PP_Pic( pp_gump, pp_organ.x + pp_dx, pp_organ.y + pp_dy, 0x122C );
		PP_Button( pp_gump, pp_organ.x + pp_dx + 12, pp_organ.y + pp_dy + 8, 300 + pp_i );
	elseif( pp_organ.wound == 2 )
		PP_Pic( pp_gump, pp_organ.x + pp_dx, pp_organ.y + pp_dy, 0x1765 );
	endif

endfunction

function PP_BuildGump( byref pp_st )

	var pp_gump := GFCreateGump( 60, 60, 480, 400 );
	GFGumpPic( pp_gump, 0, 0, PP_GUMP_ART );

	// the innards that are only there to be looked at (OSI's list): { art, hue, x, y }
	var pp_innards := array{
		array{0x1CF6,0,227,128}, array{0x1D10,0,251,128}, array{0x1FBE,0x21,240,83}, array{0x1D06,0,283,91},
		array{0x1FAF,0x21,315,107}, array{0x1FB9,0x21,289,87}, array{0x9E7,0x21,304,96}, array{0x1B1A,0x66D,335,102},
		array{0x1D10,0,338,146}, array{0x1FB3,0x21,358,167}, array{0x1D0B,0,357,155}, array{0x9E7,0x21,339,184},
		array{0x1B1A,0x66D,157,172}, array{0x1D11,0,147,157}, array{0x1FB9,0x21,121,131}, array{0x9E7,0x21,166,176},
		array{0x1D0B,0,122,138}, array{0x1D0D,0,118,150}, array{0x1FB3,0x21,97,123}, array{0x1D08,0,115,113},
		array{0x9E7,0x21,109,109}, array{0x9E7,0x21,91,122}, array{0x9E7,0x21,94,160}, array{0x1B19,0x66D,170,121},
		array{0x1FAF,0x21,161,111}, array{0x1D0B,0,158,112}, array{0x9E7,0x21,159,101}, array{0x1D10,0,132,177},
		array{0x1D0E,0,110,178}, array{0x1FB3,0x21,95,194}, array{0x1FAF,0x21,154,203}, array{0x1B1A,0x66D,110,237},
		array{0x9E7,0x21,111,171}, array{0x9E7,0x21,90,197}, array{0x9E7,0x21,166,205}, array{0x9E7,0x21,96,242},
		array{0x1D10,0,334,196}, array{0x1D0B,0,322,270} };
	foreach pp_inn in pp_innards
		PP_Pic( pp_gump, pp_inn[3], pp_inn[4], pp_inn[1], pp_inn[2] );
	endforeach

	// the beating heart: two pictures, one per redraw
	if( pp_st.beat )
		PP_Pic( pp_gump, 229, 104, 0x1367, 0x21 );
	else
		PP_Pic( pp_gump, 229, 104, 0x1363, 0x21 );
	endif

	var pp_i;
	for( pp_i := 1; pp_i <= pp_st.organs.size(); pp_i := pp_i + 1 )
		var pp_organ := pp_st.organs[pp_i];
		var pp_x := pp_organ.x;
		var pp_y := pp_organ.y;
		var pp_brain := 0;
		if( pp_organ.brain and !pp_organ.taken )
			pp_brain := pp_organ.brain;
		endif

		if( pp_organ.kind == "maiden" )
			if( !pp_organ.opened )
				PP_Pic( pp_gump, pp_x, pp_y, 0x124D );
				PP_Button( pp_gump, pp_x + 16, pp_y + 30, 100 + pp_i );
			else
				PP_Pic( pp_gump, pp_x, pp_y, 0x1249 );
				PP_Pic( pp_gump, pp_x + 22, pp_y + 3, 0x1D0D );
				PP_Pic( pp_gump, pp_x + 15, pp_y + 18, 0x1D12 );
				PP_Pic( pp_gump, pp_x + 26, pp_y + 46, 0x1DA3, 0x21 );
				if( pp_brain )
					PP_Pic( pp_gump, pp_x + 22, pp_y + 29, PP_BRAIN_ART, pp_brain );
					PP_Button( pp_gump, pp_x + 30, pp_y + 40, 100 + pp_i );
				endif
			endif

		elseif( pp_organ.kind == "rock" )
			PP_Pic( pp_gump, pp_x, pp_y, 0x177A, 0x60 );
			if( !pp_organ.opened )
				PP_Button( pp_gump, pp_x + 14, pp_y + 14, 100 + pp_i );
			else
				PP_Pic( pp_gump, pp_x + 3, pp_y + 5, 0x1775, 0x60 );
				PP_Pic( pp_gump, pp_x + 10, pp_y + 14, 0x1777, 0x1 );
				if( pp_brain )
					PP_Pic( pp_gump, pp_x + 1, pp_y + 24, PP_BRAIN_ART, pp_brain );
					PP_Button( pp_gump, pp_x + 9, pp_y + 35, 100 + pp_i );
				endif
				PP_DrawWound( pp_gump, pp_organ, pp_i, -7, 24 );
			endif

		elseif( pp_organ.kind == "rubble" )
			PP_Pic( pp_gump, pp_x, pp_y, 0x3BB, pp_organ.hue );
			PP_Pic( pp_gump, pp_x + 4, pp_y + 6, 0x3BA, pp_organ.hue );
			PP_Pic( pp_gump, pp_x - 6, pp_y + 17, 0x3BA, pp_organ.hue );
			var pp_vein_at := array{ array{-23,-3}, array{19,4}, array{21,27}, array{10,40} };
			var pp_vein_art := array{ 0x1B1B, 0x1B1C, 0x1B1B, 0x1B1B };
			var pp_v;
			for( pp_v := 1; pp_v <= 4; pp_v := pp_v + 1 )
				var pp_vein := pp_organ.veins[pp_v];
				var pp_art := pp_vein_art[pp_v];
				if( pp_vein.cut )
					// a cut vein shows the other vein picture
					if( pp_art == 0x1B1B )
						pp_art := 0x1B1C;
					else
						pp_art := 0x1B1B;
					endif
				endif
				PP_Pic( pp_gump, pp_x + pp_vein_at[pp_v][1], pp_y + pp_vein_at[pp_v][2], pp_art, pp_vein.hue );
				if( !pp_vein.cut )
					PP_Button( pp_gump, pp_x + pp_vein_at[pp_v][1] + 8, pp_y + pp_vein_at[pp_v][2] + 8, 200 + pp_i * 10 + pp_v );
				endif
			endfor
			if( pp_organ.opened )
				PP_Pic( pp_gump, pp_x + 5, pp_y + 14, 0x1777, 0x1 );
				if( pp_brain )
					PP_Pic( pp_gump, pp_x - 5, pp_y + 22, PP_BRAIN_ART, pp_brain );
					PP_Button( pp_gump, pp_x + 3, pp_y + 33, 100 + pp_i );
				endif
				PP_DrawWound( pp_gump, pp_organ, pp_i, -13, 25 );
			endif

		else	// the backup organ: diseased green until a healthy gland goes in
			var pp_sick := 0x42;
			if( pp_organ.stage >= 3 )
				pp_sick := 0x6;
			endif
			PP_Pic( pp_gump, pp_x, pp_y, 0x1362, 0x6 );
			PP_Pic( pp_gump, pp_x + 16, pp_y + 39, 0x1B1B, pp_sick );
			PP_Pic( pp_gump, pp_x + 39, pp_y + 49, 0x1B1B, pp_sick );
			PP_Pic( pp_gump, pp_x + 44, pp_y + 42, 0x1B1B, pp_sick );
			PP_Pic( pp_gump, pp_x + 20, pp_y + 34, 0x1CF2, pp_sick );
			PP_Pic( pp_gump, pp_x + 47, pp_y + 58, 0x135F, pp_sick );
			PP_Pic( pp_gump, pp_x + 70, pp_y + 68, 0x1360, pp_sick );
			if( pp_organ.stage == 0 )
				PP_Button( pp_gump, pp_x + 14, pp_y + 14, 100 + pp_i );
			else
				PP_Pic( pp_gump, pp_x - 3, pp_y + 3, 0x1363, 0xF );
				PP_Pic( pp_gump, pp_x - 3, pp_y + 10, 0x1365, 0x1 );
				if( pp_organ.stage == 1 )
					PP_Pic( pp_gump, pp_x - 4, pp_y + 16, 0x1CEF, 0x3F );	// the diseased gland
					PP_Button( pp_gump, pp_x + 4, pp_y + 26, 100 + pp_i );
				elseif( pp_organ.stage == 2 )
					PP_Button( pp_gump, pp_x + 4, pp_y + 26, 100 + pp_i );	// the empty sac: a healthy gland goes here
				else
					PP_Pic( pp_gump, pp_x - 4, pp_y + 16, 0x1CEF, 0x6 );	// the healthy gland
					PP_Pic( pp_gump, pp_x + 55, pp_y + 61, 0x1367, 0xF );
					PP_Pic( pp_gump, pp_x + 57, pp_y + 66, 0x1366, 0x1 );
					if( pp_brain )
						PP_Pic( pp_gump, pp_x + 55, pp_y + 69, PP_BRAIN_ART, pp_brain );
						PP_Button( pp_gump, pp_x + 63, pp_y + 80, 100 + pp_i );
					endif
				endif
				PP_DrawWound( pp_gump, pp_organ, pp_i, 47, 72 );
			endif
		endif
	endfor

	// the main organ and its four receptacles (PP_BrainHues order): { hue, three pictures { art, dx, dy } }
	var pp_mx := 240;
	var pp_my := 161;
	PP_Pic( pp_gump, pp_mx + 23, pp_my, 0x1351, 0x15 );
	PP_Pic( pp_gump, pp_mx - 22, pp_my, 0x134F, 0x15 );
	PP_Pic( pp_gump, pp_mx, pp_my, 0x1350, 0x15 );
	var pp_recs := array{
		array{ array{0x1B1B,-36,-2}, array{0x1FB3,-42,0}, array{0x9DF,-53,-7} },
		array{ array{0x1B1C,29,9},   array{0x1D06,18,-2}, array{0x9DF,36,-1} },
		array{ array{0x1D10,-36,47}, array{0x1B1C,-24,62}, array{0x9DF,-41,74} },
		array{ array{0x1B1B,39,56},  array{0x1FB4,34,52}, array{0x9DF,45,71} } };
	var pp_hues := PP_BrainHues();
	var pp_r;
	for( pp_r := 1; pp_r <= 4; pp_r := pp_r + 1 )
		var pp_parts := pp_recs[pp_r];
		foreach pp_part in pp_parts
			PP_Pic( pp_gump, pp_mx + pp_part[2], pp_my + pp_part[3], pp_part[1], pp_hues[pp_r] );
		endforeach
		var pp_cup := pp_parts[3];
		if( pp_st.placed[pp_r] )
			PP_Pic( pp_gump, pp_mx + pp_cup[2], pp_my + pp_cup[3], PP_BRAIN_ART, pp_hues[pp_r] );
		else
			PP_Button( pp_gump, pp_mx + pp_cup[2] + 8, pp_my + pp_cup[3] + 8, 400 + pp_r );
		endif
	endfor
	if( pp_st.core )
		PP_Pic( pp_gump, pp_mx, pp_my + 22, 0x1363, 0x1 );
		PP_Pic( pp_gump, pp_mx, pp_my + 22, 0x1D04, 0xD );
		PP_Pic( pp_gump, pp_mx, pp_my + 34, PP_BRAIN_ART, 0x480 );
		PP_Button( pp_gump, pp_mx + 8, pp_my + 46, 500 );
	endif

	// what the player holds, and the clock
	var pp_left := pp_st.ends - ReadGameClock();
	if( pp_left < 0 )
		pp_left := 0;
	endif
	GFTextLine( pp_gump, 30, 345, 1153, "Time left: " + pp_left + " s" );
	GFTextLine( pp_gump, 160, 345, 1153, "Holding:" );
	var pp_hx := 220;
	var pp_hand := pp_st.hand;
	foreach pp_held in pp_hand
		PP_Pic( pp_gump, pp_hx, 335, PP_BRAIN_ART, pp_held );
		pp_hx := pp_hx + 34;
	endforeach
	if( PP_Bleeding( pp_st ) )
		GFTextLine( pp_gump, 30, 365, 33, "A wound is bleeding: bandage it!" );
	endif

	return pp_gump;

endfunction
