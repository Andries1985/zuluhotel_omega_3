// clans.inc -- the orc clans (2026-12-17), the troll tribes (2026-12-18) and the giant tribes (2026-12-19). Every template of the type carries CProp Clan with one of these words.
// The name is shown under the monster's name on mouse-over (pkg/packethooks/megacliloc/mobiledata.src).

use uo;

// struct{ name, colour, race }, or 0.
function OrcClan( cl_word )

	case( CStr( cl_word ) )
		"bloodspike":	return struct{ "name" := "Bloodspike Clan", "colour" := "#E8744F", "race" := "orc" };
		"mirefang":	return struct{ "name" := "Mirefang Clan", "colour" := "#9DBB5C", "race" := "orc" };
		"whitepelt":	return struct{ "name" := "Whitepelt Clan", "colour" := "#BCD3EE", "race" := "orc" };
		"sandjaw":	return struct{ "name" := "Sandjaw Clan", "colour" := "#DCB878", "race" := "orc" };
		"fangbreaker":	return struct{ "name" := "Fangbreaker Clan", "colour" := "#E2625A", "race" := "orc" };
		"gravechant":	return struct{ "name" := "Gravechant Clan", "colour" := "#B79AD6", "race" := "orc" };
		"redmask":	return struct{ "name" := "Redmask Clan", "colour" := "#F0863F", "race" := "orc" };
		"pitforge":	return struct{ "name" := "Pitforge Clan", "colour" := "#9DB0C2", "race" := "orc" };
		"marrowmaw":	return struct{ "name" := "Marrowmaw Clan", "colour" := "#D8C9A0", "race" := "orc" };
		"orcking":	return struct{ "name" := "King of All Clans", "colour" := "#F3E2B3", "race" := "orc" };
		"gutterknife":	return struct{ "name" := "Gutterknife Tribe", "colour" := "#9FB3BD", "race" := "goblin" };
		"sootfinger":	return struct{ "name" := "Sootfinger Tribe", "colour" := "#5FC6B8", "race" := "goblin" };
		"howlpack":	return struct{ "name" := "Howlpack Tribe", "colour" := "#D8D2C6", "race" := "goblin" };
		"rotcap":	return struct{ "name" := "Rotcap Tribe", "colour" := "#A5BD62", "race" := "goblin" };
		"goblinmother":	return struct{ "name" := "Mother of All Goblins", "colour" := "#F3E2B3", "race" := "goblin" };
		"deepdelve":	return struct{ "name" := "Deepdelve Warren", "colour" := "#C79A6B", "race" := "kobold" };
		"rattletrap":	return struct{ "name" := "Rattletrap Warren", "colour" := "#E6CF55", "race" := "kobold" };
		"ridgeriders":	return struct{ "name" := "Ridge Riders", "colour" := "#CF9A6C", "race" := "kobold" };
		"wyrmsworn":	return struct{ "name" := "Wyrmsworn Warren", "colour" := "#E2625A", "race" := "kobold" };
		"koboldvoice":	return struct{ "name" := "Voice of the Warrens", "colour" := "#F3E2B3", "race" := "kobold" };
		"mazewarden":	return struct{ "name" := "Mazewarden Herd", "colour" := "#D39B70", "race" := "minotaur" };
		"bronzehorn":	return struct{ "name" := "Bronzehorn Herd", "colour" := "#C2B394", "race" := "minotaur" };
		"bloodmad":	return struct{ "name" := "Bloodmad Herd", "colour" := "#E88280", "race" := "minotaur" };
		"asterion":	return struct{ "name" := "First of the Minotaurs", "colour" := "#F3E2B3", "race" := "minotaur" };
		// 2026-12-18: the troll tribes (Trolls designer)
		"longtooth":	return struct{ "name" := "Longtooth Tribe", "colour" := "#C9C2B2", "race" := "troll" };
		"bridgewardens":	return struct{ "name" := "Bridgewardens", "colour" := "#8FBD6A", "race" := "troll" };
		"stonecasters":	return struct{ "name" := "Stonecasters", "colour" := "#C9B98A", "race" := "troll" };
		"gutgnaw":	return struct{ "name" := "Gutgnaw Exiles", "colour" := "#D79A86", "race" := "troll" };
		"chainmen":	return struct{ "name" := "Chainmen", "colour" := "#8F98A8", "race" := "troll" };
		"brigantscrew":	return struct{ "name" := "Brigant's Crew", "colour" := "#5FB09A", "race" := "troll" };
		"redhoard":	return struct{ "name" := "Redhoard", "colour" := "#E06A5A", "race" := "troll" };
		"rimebreath":	return struct{ "name" := "Rimebreath", "colour" := "#BCD3EE", "race" := "troll" };
		"strongarm":	return struct{ "name" := "Strongarm", "colour" := "#B0A08A", "race" := "troll" };
		"wakened":	return struct{ "name" := "The Wakened", "colour" := "#C58ADF", "race" := "troll" };
		// 2026-12-19: the giant tribes (Giantkin designer)
		"stoneflank":	return struct{ "name" := "Stoneflank's Host", "colour" := "#B9A88E", "race" := "giant" };
		"bonecrusher":	return struct{ "name" := "Bonecrusher Ogres", "colour" := "#D8CFB0", "race" := "giant" };
		"lithos":	return struct{ "name" := "Kin of Lithos", "colour" := "#9C9C98", "race" := "giant" };
		"everwinter":	return struct{ "name" := "Everwinter Yeti", "colour" := "#E6EEFA", "race" := "giant" };
		"valley":	return struct{ "name" := "Valley Cyclopes", "colour" := "#9DAA6A", "race" := "giant" };
		"ironheart":	return struct{ "name" := "Ironheart Clan", "colour" := "#C0804A", "race" := "giant" };
		"hydros":	return struct{ "name" := "Kin of Hydros", "colour" := "#5F98D0", "race" := "giant" };
		"stratos":	return struct{ "name" := "Kin of Stratos", "colour" := "#A8CDF0", "race" := "giant" };
		"stormcrown":	return struct{ "name" := "Stormcrown Titans", "colour" := "#939BBC", "race" := "giant" };
		"pyros":	return struct{ "name" := "Kin of Pyros", "colour" := "#E08339", "race" := "giant" };
	endcase
	return 0;

endfunction
