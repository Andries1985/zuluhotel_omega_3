// Gump helpers shared by .adminpanel and .npcpanel (2026-12-10; moved out of adminpanel.src unchanged).
// A panel is a stack of screen states (PnlState); each screen draws one gump, returns "back", "stay",
// "close" or a new state. Lists send PNL_PER_PAGE rows a page, one page at a time.
// Preview (.adminpanelas / .npcpanelas, level 5): the panel as staff level N sees it. Buttons and
// screens follow level N; nothing runs (PnlPreviewStop refuses with a message).
use uo;
use os;
use basic;

include ":staff:include/staff";
include ":adminpanel:include/panelpick";
include ":mdgumps:gumps";
include ":mdgumps:gumps_ex";
include ":mdgumps:requestGump";

const PNL_PER_PAGE := 20;
const PNL_BTN_BACK  := 9000;
const PNL_BTN_NEXT  := 9001;
const PNL_BTN_PREV  := 9002;
const PNL_BTN_CLOSE := 9003;   // 2026-12-10 review: 0 is not a usable id (GFAddButton replaces it with the next automatic one)
const PNL_HUE_TITLE := 43;
const PNL_HUE_HEAD := 67;
const PNL_HUE_TEXT := 0;
const PNL_HUE_DIM := 900;
const PNL_HUE_STAFF := 51;
const PNL_HUE_GREY := 2401;
const PNL_HUE_BAD := 33;
const PNL_HUE_GOOD := 68;

// Literal only: this runs at the start of every including script.
var pnl_view_as := 0;

function PnlState(screen, arg := 0)
	var st := struct;
	st.+screen := screen;
	st.+arg := arg;
	st.+page := 1;
	st.+tab := 1;
	st.+rows := 0;
	st.+logged := 0;
	return st;
endfunction

function PnlGump(width, height, title)
	var gump := GFCreateGump(40, 40, width, height);
	GFResizePic(gump, 0, 0, 350, width, height);
	GFResizePic(gump, 10, 10, 9350, width - 20, height - 20);
	GFTextLine(gump, 20, 18, PNL_HUE_TITLE, title);
	if(pnl_view_as)
		GFTextLine(gump, 20, height - 22, PNL_HUE_BAD, "PREVIEW as " + PnlLevelName(pnl_view_as) + " (level " + pnl_view_as + "): nothing runs");
	endif
	return gump;
endfunction

// The level the panel works to: the previewed one, or the staff member's own.
function PnlLevel(who)
	if(pnl_view_as)
		return pnl_view_as;
	endif
	return CInt(who.cmdlevel);
endfunction

function PnlLevelName(lvl)
	case(CInt(lvl))
		1: return "Counselor";
		2: return "Seer";
		3: return "Game Master";
		4: return "Admin";
		5: return "Test";
	endcase
	return "Player";
endfunction

// 1 (and a message) when in preview, so a caller stops before doing anything.
function PnlPreviewStop(who, what)
	if(!pnl_view_as)
		return 0;
	endif
	SendSysMessage(who, "Preview as " + PnlLevelName(pnl_view_as) + ": " + what + " would run here (nothing done).", 3, 53);
	return 1;
endfunction

// One command-log line the first time a screen of account data is shown (not on every redraw).
function PnlLogView(who, byref cur, what)
	if(cur.logged)
		return;
	endif
	cur.logged := 1;
	var note := "Viewed";
	if(pnl_view_as)
		note := "Viewed (preview as level " + pnl_view_as + ")";
	endif
	LogCommand(who, AP_RunningScriptName(), what, note);
endfunction

// Prev / Next / Back along the bottom. `total_pages` 1 hides the paging.
function PnlFooter(byref gump, y, page, total_pages, with_back := 1)
	if(with_back)
		GFAddButton(gump, 20, y, 4014, 4016, GF_CLOSE_BTN, PNL_BTN_BACK);
		GFTextLine(gump, 55, y, PNL_HUE_DIM, "Back");
	endif
	if(total_pages > 1)
		GFTextLine(gump, 160, y, PNL_HUE_DIM, "Page " + page + " of " + total_pages);
		if(page > 1)
			GFAddButton(gump, 280, y, 4014, 4015, GF_CLOSE_BTN, PNL_BTN_PREV);
			GFTextLine(gump, 315, y, PNL_HUE_HEAD, "Prev");
		endif
		if(page < total_pages)
			GFAddButton(gump, 380, y, 4005, 4006, GF_CLOSE_BTN, PNL_BTN_NEXT);
			GFTextLine(gump, 415, y, PNL_HUE_HEAD, "Next");
		endif
	endif
endfunction

// The pressed button (0 when closed).
function PnlSend(who, byref gump)
	var input := GFSendGump(who, gump);
	if(!input)
		return 0;
	endif
	return CInt(input[0]);
endfunction

function PnlTotalPages(count)
	if(count < 1)
		return 1;
	endif
	return CInt((count - 1) / PNL_PER_PAGE) + 1;
endfunction

// Handles Back/Prev/Next for a paged screen. Returns "back", "stay", "close" or 0 (not a paging button).
function PnlPaging(btn, byref cur, total_pages)
	if(!btn)
		return "close";
	elseif(btn == PNL_BTN_BACK)
		return "back";
	elseif(btn == PNL_BTN_NEXT)
		if(cur.page < total_pages)
			cur.page := cur.page + 1;
		endif
		return "stay";
	elseif(btn == PNL_BTN_PREV)
		if(cur.page > 1)
			cur.page := cur.page - 1;
		endif
		return "stay";
	endif
	return 0;
endfunction

// 1 if `who` may see account data (and says so when not).
function PnlMaySee(who, lvl)
	if(PnlLevel(who) >= lvl)
		return 1;
	endif
	SendSysMessage(who, "That needs staff level " + lvl + ".");
	return 0;
endfunction

function PnlAsk(who, question, pre := "")
	var answer := RequestGump(who, question, "", pre, CANCEL_BTN_ON);
	if(answer == error || !answer)
		return "";
	endif
	return CStr(answer);
endfunction

// Small chooser for the buttons that cover several commands. Returns the picked option or "".
function PnlChoose(who, title, options)
	var gump := PnlGump(360, 90 + options.size() * 26, title);
	var y := 50;
	var i;
	for(i := 1; i <= options.size(); i := i + 1)
		GFAddButton(gump, 20, y + 2, 2117, 2118, GF_CLOSE_BTN, i);
		GFTextLine(gump, 45, y, PNL_HUE_TEXT, options[i]);
		y := y + 26;
	endfor
	var btn := PnlSend(who, gump);
	if(btn < 1 || btn > options.size())
		return "";
	endif
	return options[btn];
endfunction
