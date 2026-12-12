// plaguelord.inc -- the Plague Beast Lord's side of its puzzle (2026-12-11).
//
// Run from the Lord's own AI through scripts/ai/combat/npcabilities.inc (CProp PlaguePuzzle i1), so the
// global `me` is the Lord. PlagueLordTick() is called every fight turn, every hit taken and every idle turn.
//
//   - Free Action follows its health: off under 25% HP, back on above it.
//   - Paralysed while it has no Free Action: it hardens (frozen, invulnerable, pale) for 2 minutes and this
//     script stays in PlagueLordHardenedLoop, so the AI does nothing else.
//   - Hardened and nobody cuts it open in time: it softens and fights on.
//   - Cut open (pkg/opt/plaguebeast/puzzle.src): the loop is the puzzle's clock. It reads the deadlines the
//     puzzle script keeps on the Lord, gives the 15-second warning, and ends the puzzle when time runs out
//     or a wound bleeds out. Solved or failed, the Lord dies here, by its own script, with its normal loot.
//
// CProps on the Lord: Hardened (game clock when the hardening ends), HardenedColor, PuzzleState (the puzzle,
// see plaguepuzzle.inc), PuzzleResult ("solved" / "failed"), PuzzleTest (staff test: harden at once),
// "#PuzzleOpener" / "#PuzzlePid" / "#PuzzleEnd" / "#PuzzleBleed" / "#PuzzleWarned" (one opened puzzle).

use uo;
use os;
use npc;
use vitals;

include "include/attributes";
include "include/combatlog";

const PBL_FREE_PERCENT   := 25;		// Free Action drops under this share of max HP
const PBL_HARDEN_SECONDS := 120;
const PBL_WARN_SECONDS   := 15;
const PBL_HARD_HUE       := 0x480;

function PlagueLordTick()

	var pl_maxhp := GetMaxHp( me );
	if( pl_maxhp < 1 )
		return 0;
	endif

	if( GetObjProperty( me, "Hardened" ) )
		// hardened before this AI start (a restart of the script or of the server): pick the wait up again
		PlagueLordHardenedLoop();
		return 1;
	endif

	var pl_weak := ( GetHp( me ) * 100 / pl_maxhp ) < PBL_FREE_PERCENT;
	if( pl_weak )
		if( GetObjProperty( me, "FreeAction" ) )
			EraseObjProperty( me, "FreeAction" );
			PrintTextAbove( me, "*" + me.name + "'s flesh loses its hold*" );
		endif
	else
		if( !GetObjProperty( me, "FreeAction" ) )
			SetObjProperty( me, "FreeAction", 1 );
		endif
	endif

	var pl_harden := 0;
	if( pl_weak and me.paralyzed )
		pl_harden := 1;
	endif
	if( GetObjProperty( me, "PuzzleTest" ) )
		pl_harden := 1;
	endif
	if( pl_harden )
		PlagueLordHarden();
		PlagueLordHardenedLoop();
		return 1;
	endif
	return 0;

endfunction

function PlagueLordHarden()

	EraseObjProperty( me, "PuzzleTest" );
	EraseObjProperty( me, "PuzzleState" );
	EraseObjProperty( me, "PuzzleResult" );
	SetObjProperty( me, "Hardened", ReadGameClock() + PBL_HARDEN_SECONDS );
	SetObjProperty( me, "HardenedColor", me.color );
	me.color := PBL_HARD_HUE;
	me.frozen := 1;
	GrantPrivilege( me, "invul" );
	me.enable( "invul" );
	SetWarMode( 0 );
	SetOpponent( 0 );
	PrintTextAbove( me, "* The plague beast's amorphous flesh hardens and becomes immobilized *" );
	if( CLogOn() )
		CLogPrint( "PUZZLE " + CLogTag( me ) + " hardens for " + PBL_HARDEN_SECONDS + "s" );
	endif

endfunction

// Everything hardening changed, put back.
function PlagueLordRelease()

	var pl_color := GetObjProperty( me, "HardenedColor" );
	if( TypeOf( pl_color ) == "Integer" )
		me.color := pl_color;
	endif
	me.frozen := 0;
	me.disable( "invul" );
	RevokePrivilege( me, "invul" );
	EraseObjProperty( me, "Hardened" );
	EraseObjProperty( me, "HardenedColor" );
	EraseObjProperty( me, "PuzzleState" );
	EraseObjProperty( me, "#PuzzleOpener" );
	EraseObjProperty( me, "#PuzzlePid" );
	EraseObjProperty( me, "#PuzzleEnd" );
	EraseObjProperty( me, "#PuzzleBleed" );
	EraseObjProperty( me, "#PuzzleWarned" );

endfunction

// The wait while hardened. Returns when the Lord softens; never returns when it dissolves (it dies).
function PlagueLordHardenedLoop()

	while( 1 )
		Sleep( 1 );
		// nothing reaches it while it is hardened; keep the event queue empty
		while( wait_for_event( 0 ) )
		endwhile
		SetWarMode( 0 );

		var pl_result := GetObjProperty( me, "PuzzleResult" );
		if( pl_result )
			PlagueLordDissolve( pl_result );
			return 1;
		endif

		var pl_clock := ReadGameClock();
		var pl_opener_serial := CInt( GetObjProperty( me, "#PuzzleOpener" ) );
		if( pl_opener_serial )
			var pl_end := CInt( GetObjProperty( me, "#PuzzleEnd" ) );
			var pl_bleed := CInt( GetObjProperty( me, "#PuzzleBleed" ) );
			if( !GetObjProperty( me, "#PuzzleWarned" ) )
				if( pl_end - pl_clock <= PBL_WARN_SECONDS )
					SetObjProperty( me, "#PuzzleWarned", 1 );
					PrintTextAbove( me, "* The plague beast begins to bubble and dissolve! *" );
				endif
			endif
			var pl_over := 0;
			if( pl_end and pl_clock >= pl_end )	// 2026-12-11 (review): no deadline yet is not "time is up"
				pl_over := 1;
			endif
			if( pl_bleed )
				if( pl_clock >= pl_bleed )
					pl_over := 1;
				endif
			endif
			if( pl_over )
				SetObjProperty( me, "PuzzleResult", "failed" );
				// wake the puzzle window if it is up, so its script sees the result
				var pl_opener := SystemFindObjectBySerial( pl_opener_serial );
				var pl_pid := CInt( GetObjProperty( me, "#PuzzlePid" ) );
				if( pl_opener and pl_pid )
					CloseGump( pl_opener, pl_pid, 0 );
				endif
			endif
		elseif( pl_clock >= CInt( GetObjProperty( me, "Hardened" ) ) )
			PlagueLordRelease();
			PrintTextAbove( me, "*The plague beast's flesh softens and it stirs again*" );
			if( CLogOn() )
				CLogPrint( "PUZZLE " + CLogTag( me ) + " softens: nobody cut it open" );
			endif
			// 2026-12-11 (review): hardening cleared its opponent, so the fight loop it returned into only
			// followed the old target and never swung until something hit it. A fresh AI start looks around
			// and attacks.
			RestartScript( me );
			return 0;
		endif
	endwhile

endfunction

// The end of the puzzle either way: it dissolves and dies with its normal loot. Whoever cut it open gets
// the kill (the corpse's loot roll, karma and any paragon chest follow from that).
function PlagueLordDissolve( pl_result )

	var pl_opener_serial := CInt( GetObjProperty( me, "#PuzzleOpener" ) );
	var pl_opener := 0;
	if( pl_opener_serial )
		pl_opener := SystemFindObjectBySerial( pl_opener_serial, SYSFIND_SEARCH_OFFLINE_MOBILES );
	endif
	PlagueLordRelease();
	EraseObjProperty( me, "PuzzleResult" );
	if( pl_opener )
		SetObjProperty( me, "KilledBy", pl_opener.name );
		SetObjProperty( me, "KilledBySerial", pl_opener.serial );
	endif
	if( pl_result == "solved" )
		PrintTextAbove( me, "*With its core gone, the plague beast dissolves into a pile of goo*" );
	else
		PrintTextAbove( me, "*The plague beast dissolves into a puddle of goo*" );
	endif
	if( CLogOn() )
		CLogPrint( "PUZZLE " + CLogTag( me ) + " dissolves: " + pl_result );
	endif
	PlaySoundEffect( me, 0x166 );
	me.kill(); // 2026-12-12: was ApplyRawDamage(hp+n), a no-op above 65535 hp

endfunction
