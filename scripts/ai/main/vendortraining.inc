// 2026-12-23: "vendor train" of the merchants and the animal trainers. It used to be pasted into both scripts.
// The script needs its own "var me" and "const MAX_SKILLS".
use npc;
use basic;
use os;
use uo;
use cfgfile;

include "include/attributes";
include ":mdgumps:gumps";
include ":mdgumps:gumps_ex";

// Used to inform a player if and how much a NPC can train a player
function MerchantTrain( me, who, text )

	var skillcfg := ReadConfigFile( ":attributes:uoskills" ); // Link to the skills cfg file 'pol\config\skills.cfg'

	// Get what the player says and divide it into words
	var words := SplitWords( text );

	// The third word is the skill we are looking for
	var skill := words[3];

	var elem, i;
	var skillstotrain := {};
	// Player said 'Vendor Train', list what we can train
	if( !skill )
		var trainable := "";
		// For each of the available skills
		for( i := 0 ; i <= MAX_SKILLS ; i := i+1 )
			// acquire the skills attributes.
			elem := FindConfigElem( skillcfg, i );
			// if the NPC has the skill
			if( GetBaseSkillBaseValue(me, i) )
				// if the NPC's skill is greater then the PC's
				if ((GetBaseSkillBaseValue(me, i)/3) > GetBaseSkillBaseValue(who, i))
					// Add the skill to the string, and increment total train.
					trainable  := trainable + GetAttributeIdBySkillId( i ) + ", ";
					skillstotrain.append( i );
				endif
			endif
		endfor

		// If there where skills that the PC can be trained in, list them, else say so.
		if (len(trainable) > 1)
			say( "I can train thee in the following skills:" );
			say(trainable);

			TrainGump(who, skillstotrain);
		else
			say("I can not train thee.");
		endif

	// Player said 'Vendor Train skillname' - The old way, where the npc will then tell you the price
	else
		// The player wishes to train in a skill
		skill := lower(skill);
		// for each of the available skills
		for( i := 0 ; i <= MAX_SKILLS ; i := i+1 )
			// Acquire skill attributes
			elem := FindConfigElem( skillcfg, i );
			// Test to see if this skill is the one the player is referring to.
			if( lower(GetAttributeIdBySkillId( i )) == skill )
				// Acquire the NPC's value at this skill.
				var NPC_level := (GetBaseSkillBaseValue(me, i) / 3);
				// Test to see if there is a skill value <Redundant check>
				if( NPC_level != 0 )
					// Get PC's skill
					var PC_level := GetBaseSkillBaseValue( who, i );
					// if the pc's skill is greater then the NPC's we can do nothing
					// 2026-12-21 (review): an equal skill has nothing left to teach either
					if( PC_level >= NPC_level )
						say("I cannot teach you anymore.");
						return;
					else
						// Determine the cost for training the PC, and inform the PC of the cost
						var trainmaxcost := GoldForSkillGain(NPC_level, PC_level, i);
						say( "I will train thee " + lower(GetAttributeIdBySkillId( i )) + " for " + trainmaxcost + " gold.");
						// 2026-12-21 (review): gold handed over is always refused, so open the training window for this skill
						skillstotrain.append( i );
						TrainGump( who, skillstotrain );
						return;
					endif
				endif
			endif
		endfor

		// All else, The player named an unknown skill.
		say("I know not of that skill.");
	endif
endfunction

function GoldForSkillGain( NPC_Skill, PC_Skill, skillid )
	skillid := skillid;
	var maxskill := NPC_Skill - PC_Skill;
	return maxskill; // Cost equals ten times the difference.
endfunction

///////////////////////////////////////////////////////////////////////////////////
// Toadstool
//
// TrainGump() - Let's make it more user friendly
//
////////////////////////////////////////////////////////////////////////////////////////
function TrainGump(who, skills)

	SetObjProperty(who, "#TrainGump", {GetPid(), ReadGameClock()} );

	var ysize := 120 + (skills.size()*40);

	if (ysize <= 160) // 1
		ysize := ysize + 45;
	elseif (ysize <= 200) // 2
		ysize := ysize + 30;
	elseif (ysize <= 240) // 3
		ysize := ysize + 25;
	endif

	var gump := GFCreateGump( 15, 15, 350, ysize);
	GFResizePic(gump, 15, 15, 3500, 350, ysize);
	GFHTMLArea(gump, 50, 25, 280, 40, "<BASEFONT SIZE=20><CENTER><u>"+me.name+"</u> can train you in the following skills..." , 0,0 );

	GFTextLine(gump, 30, 70, 55, "Skill Name:");
	GFTextLine(gump, 190, 70, 55, "Train Points:");
	GFTextLine(gump, 285, 70, 55, "Train Max:");
	var y := 95;
	var skillamt := 0;
	var skillamtdec := 0;

	foreach skill in skills
		GFTextLine(gump, 30, y, 69, GetAttributeIdBySkillId(skill));
		GFCheckBox(gump, 305, y, 2714, 2715, 0, skill+1000);
		GFTextEntry(gump, 185, y, 25, 20, 0, "0.0", skill+2000);
		skillamt := CDbl(CDbl((GetBaseSKillBaseValue(me, skill)/3.0)/10.0) - CDbl(GetBaseSKillBaseValue(who, skill) / 10.0));
		skillamtdec := CStr(skillamt - CInt(skillamt));
		if (CDbl(skillamtdec) > 0)
			skillamtdec := skillamtdec[2]+""+skillamtdec[3];
		else
			skillamtdec := ".0";
		endif
		GFTextLine(gump, 220, y, 0, "/ "+CInt(skillamt)+""+skillamtdec);
		y := y + 25;
	endforeach

	GFAddbutton(gump, 270, ysize-75, 2128, 2129, 1, 10);
	GFAddbutton(gump, 54, ysize-75, 2119, 2120, 1, 0);

	GFHTMLArea(gump, 46, ysize-50, 290, 60, "<BASEFONT COLOR=DARKGRAY><CENTER>The cost per .1 skill point is 1 gold piece. You can either enter a skill level to train to, or check the box to train as high as you can." , 0,0 );
	var data := GFSendGump(who, gump);

	// Check if 30 secs has passed
	if ( GetObjProperty(who, "#TrainGump")[2]+30 < ReadGameClock() )
		return 0;
	elseif (Distance(me, who) > 10)
		SendSysMessage(who, "You have moved too far away from "+me.name);
		return 0;
	endif

	// Cancel/or gump closed
	if (data[0] != 10)
		return 0;
	endif

	var msgsent := 0;
	var trained := 0;
	var skillgained := 0;

	foreach key in (data.keys) // 2026-12-22: no brackets: a window's answer has no keys() method, so the loop never ran

	// It's train as much as we can. NOTE: This is only here if box is ticked
	if (key > 999 && key < 1999)
		
		skillgained := TrainMax(who, key-1000, trained);

		if (skillgained < 1)
			return 0; // This means player ran out of gold, stop it
		endif

	// It's text entry train. NOTE: This is ALWAYS here, 0.0 is shown if not used
	elseif (key > 1999)
		
		skillgained := TrainEntry(who, key-2000, data, trained);
		
	endif

	if (msgsent == 0 && skillgained)
		say("Let me show you how it's done.");  
		SendSysmessage( who, "Your skill increases." ); // Note increase
		msgsent := 1;
	endif

	skillgained := 0;
	trained := trained + 1;

	endforeach

endfunction

function TrainMax(who, skill, trained)

	var skillamt := GetBaseSKillBaseValue(me, skill)/3 - GetBaseSKillBaseValue(who, skill);

	if (who.spendgold(skillamt))
		SetBaseSkillBaseValue( who, skill, GetBaseSKillBaseValue(who, skill)+skillamt);
	else
		var goldamt := 0;
		// Not enough gold for full skill, try less
		foreach item in EnumerateItemsInContainer(who.backpack)
			if (item.objtype == 0xeed)
				goldamt := goldamt + item.amount;
			endif
		endforeach

		if (goldamt > 1 && goldamt <= skillamt)
			if (who.spendgold(goldamt))
				SetBaseSkillBaseValue( who, skill, GetBaseSKillBaseValue(who, skill)+goldamt);
			else
				return 0; // SHOULD never hit here
			endif
		elseif (!goldamt && trained > 0)
			Say("You don't have enough gold to train anymore");
			return 0;
		elseif (!goldamt)
			Say("You don't have enough gold!");
			return 0;
		else
			return 0;
			//broadcast("woah copernicus! Check the vendors skill training!", 3, 53);
		endif
	endif

	return 1;

endfunction

function TrainEntry(who, skill, data, trained)

	trained := trained;
	// lols, add 2000 again
	var skillamt := CDbl(GFExtractData(data, skill+2000));

	var maxskillamt := CDbl(GetBaseSKillBaseValue(me, skill)/3 - GetBaseSKillBaseValue(who, skill))/10;
	if (skillamt > maxskillamt)
		skillamt := maxskillamt;
	endif

	// players didn't enter skill
	if (skillamt < 1)
		return 0;
	endif

	if (who.spendgold(CInt(skillamt*10)))
		SetBaseSkillBaseValue( who, skill, GetBaseSKillBaseValue(who, skill)+CInt(skillamt*10)); // 2026-09-23: the typed level is a double; the setter wants whole tenths
		return 1;
	else
		Say("You don't have enough gold to train.");
	endif

	return 0;

endfunction
