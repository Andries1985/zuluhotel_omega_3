// questtemplatekill.inc -- objectives that count kills of given monsters, wherever they were met (2026-12-15, Broodkin wars).
// quests.cfg: ObjKind<n> KillTemplate, ObjTemplates<n> a list of npcdesc template names. QP_ProcessTemplateKill is called by
// :broodkin:brooddeath for the killer (a pet's kill counts for its master). Tagged boss kills (questdeath.inc) are separate.
// QP_ProcessEvent does the same for other countable things: ObjKind<n> Event, ObjEvent<n> a word (":broodkin:eggsmash" sends
// "egg_redsolen" / "egg_blacksolen", the Terathan nests "terathannest").

use uo;
use os;
use basic;
use cfgfile;

include "include/npcdesc";	// 2026-12-25: NpcDescElem, an NPC from any npcdesc.cfg
include ":quests:queststate";
include ":quests:queststanding";

const QUESTPKG_AVENGER_ARMS := 0x4000D5;	// config/itemdesc.cfg, quest 211

function QP_ProcessTemplateKill( who, template )

	return QP_CountMatching( who, "KillTemplate", "ObjTemplates", Lower( CStr( template ) ) );

endfunction

function QP_ProcessEvent( who, eventword )

	return QP_CountMatching( who, "Event", "ObjEvent", Lower( CStr( eventword ) ) );

endfunction

function QP_CountMatching( who, kind, field, word )

	if( !who )
		return 0;
	endif
	if( who.isA( POLCLASS_NPC ) )
		return 0;
	endif
	var counted := 0;
	foreach questid in ( QP_GetActiveQuestIds( who ) )
		var elem := QP_GetQuestElem( questid );
		if( !elem.errortext )
			var total := QP_GetObjectiveCount( elem );
			var i;
			for( i := 1; i <= total; i := i + 1 )
				if( GetConfigString( elem, "ObjKind" + i ) == kind )
					if( word in SplitWords( Lower( CStr( GetConfigString( elem, field + i ) ) ) ) )
						counted := counted + QP_AdvanceObjective( who, questid, i );
					endif
				endif
			endfor
		endif
	endforeach
	return counted;

endfunction

// A Broodkin died (called by :broodkin:brooddeath): standing and quest progress for its killer, a pet's kill for its master.
// fk_helper: called up by another monster (LeaderSerial). It counts for the quests, not for the standing.
function QP_CreditFeudKill( fk_serial, fk_template, fk_side, fk_helper )

	fk_serial := CInt( fk_serial );
	if( !fk_serial )
		return 0;
	endif
	var fk_killer := SystemFindObjectBySerial( fk_serial );
	if( !fk_killer )
		return 0;
	endif
	if( fk_killer.isA( POLCLASS_NPC ) )
		fk_killer := SystemFindObjectBySerial( CInt( GetObjProperty( fk_killer, "master" ) ) );
		if( !fk_killer )
			return 0;
		endif
	endif
	if( fk_killer.isA( POLCLASS_NPC ) )
		return 0;
	endif

	if( fk_side != "" and !fk_helper )
		var fk_elem := NpcDescElem( fk_template );
		var fk_worth := 1;
		if( fk_elem )
			if( CInt( GetConfigString( fk_elem, "MagicItemLevel" ) ) >= 8 )
				fk_worth := 50;
			elseif( CInt( GetConfigString( fk_elem, "MagicItemLevel" ) ) >= 5 )
				fk_worth := 5;
			endif
		endif
		FeudKillStanding( fk_killer, fk_side, fk_template, fk_worth );
	endif

	// the Ophidian Delphi wants an Avenger's arms (quest 211): only while the quest is running, and one pair
	if( fk_template == "terathanavenger" )
		if( QP_IsQuestActive( fk_killer, 211 ) and !QP_FindTurnInItem( fk_killer, 211, QUESTPKG_AVENGER_ARMS ) )
			var fk_arms := CreateItemInBackpack( fk_killer, QUESTPKG_AVENGER_ARMS, 1 );
			if( fk_arms )
				SetObjProperty( fk_arms, "QuestId", 211 );
				SendSysMessage( fk_killer, "You take the arms of the Terathan Avenger.", 3, 73 );
			else
				SendSysMessage( fk_killer, "Your pack is full: you could not take the Avenger's arms.", 3, 37 );
			endif
		endif
	endif

	QP_ProcessTemplateKill( fk_killer, fk_template );
	return 1;

endfunction
