use uo;
use os;
use util;
use basic;
use cfgfile;
use attributes;

include "include/attributes";
include "include/classes";
include "include/jailcheck";

function get_default_points(skillid)
        var cfg := readconfigfile(":attributes:attributes");

        var default_points := FindConfigElem( cfg, GetAttributeIdBySkillId( skillid ) ).DefaultPoints;
        
        if (!default_points)
                return 0;
        else
                return default_points;

        endif

endfunction


function AwardSkillPoints( who, skillid, points )

  // NPCS don't gain skill
	if( who.IsA(POLCLASS_NPC) )
		return 0;
	// staff don't gain skill
	elseif( who.cmdlevel )
		return 0;
	endif

  	// Get lock/drop/raise status of the skills
	var skills_state_array   := GetObjProperty( who, "SkillsState" );
	if( !skills_state_array )
		skills_state_array := array;
	endif
	
	// Get the lock/drop/raise status of THIS skill
	var skill_state := skills_state_array[skillid+1];
	
	// Skill is set to drop
	if( skill_state == "d" )
		// 2026-10-02: 0.1 per check instead of a whole point. GetBaseSkill/SetBaseSkill work in
		// whole points, so 75.9 used to become 74.0; the tenths accessors keep the fraction.
		// Still every check, pass or fail, and still locked once it reaches zero.
		var base_tenths := GetBaseSkillBaseValue( who, skillid );
		var amount   := 1;
		//amount to drop is more than the skill he has, set skill to 0 and LOCK the skill
		if( amount > base_tenths )
			amount := base_tenths;
			skills_state_array[skillid+1] := "l";
			SetObjProperty( who, "SkillsState", skills_state_array );
		endif
		// Reduce skill points
		SetBaseSkillBaseValue( who, skillid, Cint(base_tenths - amount) );
		return 0;
		
		// Skill is set to locked, just return 0
	elseif( skill_state == "l" )
		return 0;
	endif
	
	//-------- Skill is set to RAISE, do some gain ---------\\
	
	// Check if the player has any skill modifier set, set by admins using .setplayermultipliers. Should never happen...
	points := Cint( points * GetSkillPointsMultiplier( who , skillid ) );
	var special_multipliers := GetObjProperty( who, "SkillMultipliers" );
	if( len(special_multipliers) )
		if( special_multipliers[skillid+1] )
			if( Cint(special_multipliers[skillid+1]) == 9999 )
				points := 0;
			else
				var skill_mult := Cdbl( special_multipliers[skillid+1] );
				points := Cint( points * skill_mult );
			endif
		endif
	endif
	
	// Check if any global mulitpliers are set for this skill, using .setglobalmultipliers. power hour anyone? :P
	var global_multipliers := GetGlobalProperty( "SkillPointsMultiplier" );
	if( len(global_multipliers) )
		if( global_multipliers[skillid+1] )
			if( Cint(global_multipliers[skillid+1]) == 9999 )
				points := 0;
			else
				var mult := Cdbl( global_multipliers[skillid+1] );
				points := Cint( points * mult );
			endif
		endif
	endif
	
	//Bonus for everyone
	points := Cint( points * 1.4 );

	//Bonus for first gen players
	if(who.acct.GetProp("FirstGen"))
		points := Cint( points * 1.1 );
	endif	

	//RPers receive increased skill gain due to no macroing rules.
	if(GetObjProperty(who, "IsRPer"))
		points := Cint( points * 1.5 );
	endif	

	// Powerplayer increased skill gain (classbonus). 2026-10-10: PowerplayerGainMultiplier()
	// (x1.1 at level 2 up to x1.5 at level 6, ZH2.5 1.1.4's curve), keyed on the Powerplayer
	// level itself; was x1.1 / 1.2 / 1.3 at levels 3-5 of GetClasseLevel().
	var pplevel := CInt( GetObjProperty( who, CLASSEID_POWERPLAYER ) );
	if( pplevel )
		points := Cint( points * PowerplayerGainMultiplier( pplevel ) );
	endif

	// Set the skill points
	AwardPoints(who, skillid, points);
	
endfunction

// 2026-10-07: stat affinity now covers every class, not just Warrior and Crafter. This
// maps the attribute id onto the stat key and defers to GetStatPointsMultiplier in
// classes.inc, which already handled affinity (faster) and difficulty (slower) for all
// three stats but had no caller. A character holding two classes follows the higher-level
// one (2026-10-08; it was the first match in list order).
function ClassStatGainMultiplier( who, attributeid )

	var stat;

	case( attributeid )
		ATTRIBUTEID_STRENGTH:
			stat := "str";
			break;
		ATTRIBUTEID_DEXTERITY:
			stat := "dex";
			break;
		ATTRIBUTEID_INTELLIGENCE:
			stat := "int";
			break;
		default:
			return 1.0;
	endcase

	return GetStatPointsMultiplier( who, stat );

endfunction


// 2026-10-08 (from ZH2.5 1.1.4): the class-scaled amount of a stat advance that already fired, never
// below 1. Defensive only: the smallest advance in skillsdef.cfg is 2d2 and the lowest multiplier 0.4,
// so Cint( roll * mult + 0.5 ) is already at least 1. It matters only if a 1dX advance is ever added.
function ClassStatGainAmount( who, attributeid, amount )

	var mult := ClassStatGainMultiplier( who, attributeid );
	if( mult == 1.0 )
		return amount;
	endif

	var scaled := Cint( CDbl( amount ) * mult + 0.5 );
	if( scaled < 1 )
		scaled := 1;
	endif

	return scaled;

endfunction


/***********************************************************************************
**
** function AwardPoints( who, skillid, skillpoints )
**
** Usage:
**	Awards the given raw skillpoints in the skillid and the stats
**	increase specified into CFGFILESPEC_SKILLSDEF for this skillid.
**
** Parameters:
**	who:	     The mobile to whom the skillpoints are awarded. (Mobileref)
**	skillid:     The skillid to add the points to. (integer)
**	skillpoints: The amount of raw skill points to be awarded. (integer)
**
** return:
**	0/1		Weither if the points could be awarded or not.
**
***********************************************************************************/
function AwardPoints( who, skillid, skillpoints )

	if( !who.isA(POLCLASS_MOBILE) )
		var ret := error;
		ret.+errortext := "Invalid parameter type: " + who + " isn't a mobileref.";
		return ret;
	elseif( Cint(skillid) == error )
		var ret := error;
		ret.+errortext := "Invalid parameter type: " + skillid + " isn't an integer.";
		return ret;
	endif
	
	// Make sure that skillid is in its integer form
	skillid := Cint(skillid);
	
	// Find the config element of the skillid.
	var elem := GetSkillConfigElem(skillid);

	// If don't exists then return an error and don't awards the points.
	if( !elem )
		return elem;
	endif
	
	// Award the raw skill points.
	
	AwardRawSkillPoints(who, skillid, skillpoints);

	// Check the strength advancement
	var adv := elem.StrAdv;
	if( adv )
		adv := SplitWords(adv);
		if( RandomInt(1000) < Cdbl(adv[1])*10 )
			AwardRawAttributePoints(who, ATTRIBUTEID_STRENGTH, ClassStatGainAmount( who, ATTRIBUTEID_STRENGTH, RandomDiceRoll(adv[2]) ));
		endif
	endif
	
	// Check the dexterity advancement
	adv := elem.DexAdv;
	if( adv )
		adv := SplitWords(adv);
		if( RandomInt(1000) < Cdbl(adv[1])*10 )
			AwardRawAttributePoints(who, ATTRIBUTEID_DEXTERITY, ClassStatGainAmount( who, ATTRIBUTEID_DEXTERITY, RandomDiceRoll(adv[2]) ));
		endif
	endif
	
	// Check the intelligence advancement
	adv := elem.IntAdv;
	if( adv )
		adv := SplitWords(adv);
		if( RandomInt(1000) < Cdbl(adv[1])*10 )
			AwardRawAttributePoints(who, ATTRIBUTEID_INTELLIGENCE, ClassStatGainAmount( who, ATTRIBUTEID_INTELLIGENCE, RandomDiceRoll(adv[2]) ));
		endif
	endif
	
	return 1;

endfunction

/***********************************************************************************
**
** function AwardRawSkillPoints( who, skillid, rawpoints )
**
** Usage:
**	Awards the given raw points in the skillid.
**
** Parameters:
**	who:	   The mobile to whom the skillpoints are awarded. (Mobileref)
**	skillid:   The skillid to add the points to. (integer)
**	rawpoints: The amount of raw skill points to be awarded. (integer)
**
** return:
**	0/1		Weither if the points could be awarded or not.
**
***********************************************************************************/
function AwardRawSkillPoints( who, skillid, rawpoints )

var skill := GetAttributeIdBySkillId(skillid);

	if(GetObjProperty (who,"IsMage"))
		var classweps := ClassWeapons("IsMage");
		var wepfound := 0;
		foreach wep in classweps
			if(who.weapon.graphic == wep)
				wepfound := 1;
			endif
		endforeach

		if(wepfound)
			if(skill == who.weapon.attribute || skill == ATTRIBUTEID_TACTICS)
				rawpoints := 0;
			endif
		endif
	elseif(GetObjProperty (who,"IsBard"))
		var classweps := ClassWeapons("IsBard");
		var wepfound := 0;
		foreach wep in classweps
			if(who.weapon.graphic == wep)
				wepfound := 1;
			endif
		endforeach

		if(wepfound)
			if(skill == who.weapon.attribute || skill == ATTRIBUTEID_TACTICS)
				rawpoints := 0;
			endif
		endif
	endif

	if (IsInSafeArea(who))
		if (skill == ATTRIBUTEID_ARCHERY or skill == ATTRIBUTEID_PARRY or skill == ATTRIBUTEID_MACEFIGHTING or skill == ATTRIBUTEID_SWORDSMANSHIP or skill == ATTRIBUTEID_FENCING or skill == ATTRIBUTEID_WRESTLING or skill == ATTRIBUTEID_TACTICS or skill == ATTRIBUTEID_MAGICRESISTANCE or skill == ATTRIBUTEID_THROWING)	// 2026-12-14: Throwing added (it trained in safe areas)
			rawpoints := 0;
		elseif (skill == ATTRIBUTEID_MACEFIGHTING + ATTRIBUTEID_HERDING)
			return;
		endif
	endif
	
	//Ocllo Extention 
	if( who.x >= 3562 )
		if( who.x <= 3793 )
			if( who.y >= 2410 )
				if( who.y <= 2729 )
					if (skill == ATTRIBUTEID_ARCHERY or skill == ATTRIBUTEID_PARRY or skill == ATTRIBUTEID_MACEFIGHTING or skill == ATTRIBUTEID_SWORDSMANSHIP or skill == ATTRIBUTEID_FENCING or skill == ATTRIBUTEID_WRESTLING or skill == ATTRIBUTEID_TACTICS or skill == ATTRIBUTEID_MAGICRESISTANCE or skill == ATTRIBUTEID_THROWING)	// 2026-12-14: Throwing added (it trained in safe areas)
					rawpoints := 0;
					endif
				endif
			endif
		endif
	endif

	// 2026-09-23: was the old-map jail box (britannia 5272-5310/1160-1190); Jailcheck
	// (include/jailcheck) knows where the jail is now, so gains stop there again.
	if( Jailcheck(who) )
		rawpoints := 0;
	endif

	//Powerhour
	if(GetGlobalProperty("PHS") || GetObjProperty(who, "#PPHS"))
		rawpoints := Cint( rawpoints * 2 );
	endif

	return AwardRawAttributePoints(who, GetAttributeIdBySkillId(skillid), rawpoints);

endfunction

