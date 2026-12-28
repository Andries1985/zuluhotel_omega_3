// rectrained.inc -- the class level somebody has from training alone (2026-12-26). .showclasse counts skill from gear too; the record book
// doesn't (user's pick), so the two can differ.
use uo;
use os;

include "include/classes";

// Whole points per skill without gear, in the order IsFromThatClasse reads them: skill id + 1.
function Rec_TrainedSkills( who )

	var rc_values := array{};
	var rc_i;
	for( rc_i := 0; rc_i <= SKILLID__HIGHEST; rc_i := rc_i + 1 )
		var rc_tenths := GetBaseSkillBaseValue( who, rc_i );
		if( rc_tenths )
			rc_values[rc_i + 1] := CInt( rc_tenths / 10 );
		else
			rc_values[rc_i + 1] := 0;	// also the skill numbers this shard doesn't use, which give an error
		endif
	endfor
	return rc_values;

endfunction

// The free side skills per class are the ones AssignClasse gives (scripts/include/classes.inc).
function Rec_TrainedLevel( who, rc_classe, rc_values )

	var rc_skills := GetClasseSkills( rc_classe );
	var rc_level := 0;
	case( rc_classe )
		CLASSEID_RANGER:	rc_level := IsFromThatClasse( who, rc_skills, 1, 0, 0, 0, 0, rc_values );
		CLASSEID_CRAFTER:	rc_level := IsFromThatClasse( who, rc_skills, 0, 1, 1, 0, 0, rc_values );
		CLASSEID_THIEF:		rc_level := IsFromThatClasse( who, rc_skills, 0, 0, 0, 1, 1, rc_values );
		default:		rc_level := IsFromThatClasse( who, rc_skills, 0, 0, 0, 0, 0, rc_values );
	endcase
	return CInt( rc_level );

endfunction
