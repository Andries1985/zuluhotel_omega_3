///////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////
//  MOONGATES.INC - Places moongates into the world.
//
//  This file is to be included into start.src and the function
//  CreateTeleporters() called from there.
//
//  Author: Ignatius 1999/05/27
//
//  Notes: System moongates are not saved, they are created upon
//  each system startup.
//
//  Modified by Madman Across the Water, 2000/03/14
////////////////////////////////////////////////////////////////////////////
//
//Removed Due to different felucca map
		//{4467,	1283,	5,		"britannia"},		// moonglow
    	//{1336,	1997,	5,		"britannia"},		// britain
    	//{1499,	3771,	5,		"britannia"},		// jhelom
        //{771,	753,	5,		"britannia"},		// yew
    	//{2701,	693,	5,		"britannia"},		// minoc
    	//{1828,	2948,	-20,	"britannia"},		// trinsic
    	//{643,	2067,	5,		"britannia"},		// skara
    	//{3564,	2140,	31,		"britannia"},		// magincia
//
////////////////////////////////////////////////////////////////////////////

use uo;
use os;

// This should be a var variable since other scripts need it
// to cycle the moongates via the index variable.

function CreateMoongates();

    // since the language don't have truely var variables
    // (cross-script) we have to put this into the systemmoongate.src
    // aswell.
	//Must be the same as systemmoongate.src

        var moongates := { 
		{611,	1016,	-8,		"britannia_alt"},	//Winterwyn
		{1675,	2005,	0,		"britannia_alt"},	//Shandalaar
		{2082,	3205,	-8,		"britannia_alt"},	//Kromwell
		{3720,	1476,	20,		"britannia_alt"},	//Faymoor
		{3825,	3338,	0,		"britannia_alt"},	//Hathor
		{4426,	427,	2,		"britannia_alt"},	//Ice Isle
		{2804,	2313,	12,		"britannia_alt"},	//Janacres	
		{1874,	501,	4,		"britannia_alt"},	//Arcanus. 2026-12-29: was 7, you stand at 4 there and the gate never fired
		{5539,	1077,	0,		"britannia_alt"},	//Khaz Darak
		{5277,	1983,	22,		"britannia_alt"},	//Nexus. 2026-12-29: was 25, you stand at 22 there
		{3402,	1204,	25,		"malas"},			// Zento City. 2026-12-28: Tokuno and Ter Mur are on the Malas map
		{3769,	998,	41,		"malas"},			// Isamu-Jima Island
		{2870,	628,	15,		"malas"},			// Homare-Jima Island
		{1015,	527,	-65,	"malas"},			//Luna
		{1997,	1386,	-85,	"malas"},			//Umbra
		{4643,	781,	-38,	"malas"},			//Royal City
		{2264, 	1574,	-28,	"ilshenar"},			//Vitures Gate System
		{973,	643,	-90,	"malas"},			//Grand Arena, 2026-12-24
		{2600,	3096,	1,		"malas"}			//The new land, 2026-12-28
    };


	var moongate;

    syslog( "Creating moongates." );

	foreach gate in moongates
		moongate := CreateItemAtLocation( CInt(gate[1]) , CInt(gate[2]) , CInt(gate[3]) , 0x6201 , 1, gate[4] );

      	moongate.facing := 1;
      	moongate.decayat := 0;
      	moongate.movable := 0;
 
   endforeach
endfunction

