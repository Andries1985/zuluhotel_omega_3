// shrinepieces.inc - shared data and storage for the shrine lords (2026-12-10).
//
// Nine piece sets: eight pentagrams (one per lord) and the Water lord's
// Aquaria shells. Progress is account-wide: the account prop "ShrinePieces"
// is a dictionary of set key -> 0..511, bit (n-1) set when piece n is held.
// The old per-character CProps (pent1, apent1, hpent1, stygianpent1, shell1,
// ...) are no longer read.
//
// Used by :shrinelords:ai/shrinelord and :shrinelords:shrinewindow.

use uo;
use os;
use basic;

const SHRINE_PROP         := "ShrinePieces";
const SHRINE_FULL          := 511;	// all nine bits
const SHRINE_RANGE         := 4;	// tiles from the lord for the window buttons
const SHRINE_HUE_MISSING   := 1109;	// dark grey: piece not held and not in the pack
const SHRINE_HUE_INPACK    := 946;	// mid grey: piece in the backpack, not handed in yet
const SHRINE_WINDOW_PIDPROP := "#ShrineWindowPid";

// The set keys a lord template takes, in window row order.
function ShrineLordSets( template )
	template := Lower( CStr( template ) );
	// a package-qualified template name (":pkg:name") keys on the last part
	var parts := SplitWords( template, ":" );
	if( parts.size() > 1 )
		template := parts[parts.size()];
	endif

	case( template )
		"waterlordshrine":	return array{ "water", "shell" };
		"earthshrine":		return array{ "earth" };
		"airshrine":		return array{ "air" };
		"fireshrine":		return array{ "fire" };
		"shadowshrine":		return array{ "shadow" };
		"poisonshrine":		return array{ "poison" };
		"holyshrine":		return array{ "holy" };
		"stygianshrine":	return array{ "stygian" };
	endcase
	return array{};
endfunction

// Everything about one set. Built on each call (no file-scope tables).
//   objtypes  piece n's objtype at index n
//   hue       pentagram colour (shells use shellhues, one per shell)
//   prize     the old prize window text and items, unchanged
function ShrineSetData( setkey )
	var leather_tile := 5073;
	var plate_tile := 5142;

	case( setkey )
		"water":
			return struct{ key := "water", title := "Water Pentagram", noun := "piece", shells := 0, hue := 1555,
				objtypes := array{ 0x7587, 0x7588, 0x7589, 0x758a, 0x758b, 0x758c, 0x758d, 0x758e, 0x758f },
				prizetitle := "Welcome to the Water Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 5125, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Water Element War Fork is an ancient Weapon", "used by only the Kings finest Worriors",
					"The Magic Leather Armor was created in an alchemic disaster", "the armor was peeled of the corps of an alchemist thousands", "of years ago",
					"The Platemail was created when the Water Lord attacked", "a royal guard the plate was like no other, it seemed", "to have been blessed by this vicious attack" },
				weapon := 0x759c, leather := array{ 0x7595, 0x7596, 0x7597, 0x7598, 0x7599, 0x75a0 },
				plate := array{ 0x7591, 0x7592, 0x7594, 0x759a, 0x759b, 0x7593 },
				chant := "Vas An Water Do Air Vas Water Mani Corp Water An Vas Water", prizehue := 0, stygian := 0 };

		"shell":
			// The shell set gives the Water prizes, unhued (2026-12-10: was 1174 from water.src; it painted the new pre-coloured art solid gold).
			var shellset := ShrineSetData( "water" );
			shellset.key := "shell";
			shellset.title := "Aquaria Shells";
			shellset.noun := "shell";
			shellset.shells := 1;
			shellset.objtypes := array{ 0x80ae, 0x80be, 0x80ce, 0x80de, 0x80ee, 0x81ae, 0x81be, 0x81ce, 0x81de };
			shellset.+shellgraphics := array{ 0xfc4, 0xfc5, 0xfc6, 0xfc7, 0xfc8, 0xfc9, 0xfca, 0xfcb, 0xfcc };
			shellset.+shellhues := array{ 0x504, 0xb07, 0x606, 0x505, 0x8fb, 0xac3, 0xab8, 0xab0, 0xac0 };
			shellset.+shellheights := array{ 40, 26, 26, 23, 29, 35, 40, 26, 15 };
			return shellset;

		"earth":
			return struct{ key := "earth", title := "Earth Pentagram", noun := "piece", shells := 0, hue := 1134,
				objtypes := array{ 0xf056, 0xf057, 0xf058, 0xf059, 0xf060, 0xf061, 0xf062, 0xf063, 0xf064 },
				prizetitle := "Welcome to the Earth Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 5176, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Earth Element War Hammer is an ancient Weapon", "used by only the strongest Worriors chosen by their Kings",
					"The Magic Leather Armor was create by an ancient alchemist", "trying to overcome his Lord", " ",
					"The Platemail was forged by an ancient Earth Lord to be wear", "by the knights protector", " " },
				weapon := 0xf055, leather := array{ 0xf049, 0xf050, 0xf051, 0xf052, 0xf053, 0xf054 },
				plate := array{ 0xf042, 0xf043, 0xf044, 0xf045, 0xf046, 0xf047 },
				chant := "Vas An Earth Do Air Vas Earth Mani Corp Earth An Vas Earth", prizehue := 0, stygian := 0 };

		"air":
			return struct{ key := "air", title := "Air Pentagram", noun := "piece", shells := 0, hue := 1346,
				objtypes := array{ 0xf065, 0xf066, 0xf067, 0xf068, 0xf069, 0xf070, 0xf071, 0xf072, 0xf073 },
				prizetitle := "Welcome to the Air Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 5042, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Air Element Bow is the finest Weapon", "made with the help of the Water Elemental Lord",
					"The Magic Leather Armor was created to improve the aim", "of anyone who wears it", " ",
					"The Platemail was created when knights", "noticed the great ability of the Leather Magic Armor", "but its lack of protection didnt please them" },
				weapon := 0xf074, leather := array{ 0xf081, 0xf082, 0xf083, 0xf084, 0xf085, 0xf086 },
				plate := array{ 0xf075, 0xf076, 0xf077, 0xf078, 0xf079, 0xf080 },
				chant := "Vas An Air Do Air Vas Air Mani Corp Air An Vas Air", prizehue := 0, stygian := 0 };

		"fire":
			return struct{ key := "fire", title := "Fire Pentagram", noun := "piece", shells := 0, hue := 2750,
				objtypes := array{ 0xf087, 0xf088, 0xf089, 0xf090, 0xf091, 0xf092, 0xf093, 0xf094, 0xf095 },
				prizetitle := "Welcome to the Fire Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 5118, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Fire Element Katana was enchanted by the Great Fire Lord", "to inflict even more damage to his foes",
					"The Magic Leather Armor was made so humans could fight", "in the hazardous fire Lands", "many years ago",
					"Even though the leather armor protect the soldiers from the fire", "Strong Knights also needed protection against the enemys strikes", " " },
				weapon := 0xf096, leather := array{ 0xf103, 0xf104, 0xf105, 0xf106, 0xf107, 0xf108 },
				plate := array{ 0xf097, 0xf098, 0xf099, 0xf100, 0xf101, 0xf102 },
				chant := "Vas An Fire Do Air Vas Fire Mani Corp Fire An Vas Fire", prizehue := 0, stygian := 0 };

		"shadow":
			return struct{ key := "shadow", title := "Shadow Pentagram", noun := "piece", shells := 0, hue := 2732,
				objtypes := array{ 0xf109, 0xf110, 0xf111, 0xf112, 0xf113, 0xf114, 0xf115, 0xf116, 0xf117 },
				prizetitle := "Welcome to the Shadow Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 3719, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Shadow Element Pitchfork is a Weapon", "created by the Evil Shadow Lord, to corrupt the souls",
					"The Magic Leather Armor was created by the Evil shadow Lord", "to protect his army from the Humans", " ",
					"The Platemail was created to protect the bests and strong", "warriors from Sahdow Lord Army", " " },
				weapon := 0xf118, leather := array{ 0xf125, 0xf126, 0xf127, 0xf128, 0xf129, 0xf130 },
				plate := array{ 0xf119, 0xf120, 0xf121, 0xf122, 0xf123, 0xf124 },
				chant := "Vas An Shadow Do Air Vas Shadow Mani Corp Shadow An Vas Shadow", prizehue := 0, stygian := 0 };

		"poison":
			return struct{ key := "poison", title := "Poison Pentagram", noun := "piece", shells := 0, hue := 264,
				objtypes := array{ 0xf131, 0xf132, 0xf133, 0xf134, 0xf135, 0xf136, 0xf137, 0xf138, 0xf139 },
				prizetitle := "Welcome to the Poison Element Prize Choosing", weaponlabel := "Weapon",
				weapontile := 5121, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Poison Element Kryss is an Weapon", "created to be the best assassin wepon of ever",
					"The Magic Leather Armor was created to protect", "the Lords from the assassins with poison strikes", " ",
					"The Platemail was created when the Warriors find out", "the power of the Leather, and wanted the protection", "without loosing their physical protection" },
				weapon := 0xf140, leather := array{ 0xf147, 0xf148, 0xf149, 0xf150, 0xf151, 0xf152 },
				plate := array{ 0xf141, 0xf142, 0xf143, 0xf144, 0xf145, 0xf146 },
				chant := "Vas An Poison Do Air Vas Poison Mani Corp Poison An Vas Poison", prizehue := 0, stygian := 0 };

		"holy":
			return struct{ key := "holy", title := "Holy Pentagram", noun := "piece", shells := 0, hue := 1153,
				objtypes := array{ 0x357, 0x359, 0x35b, 0x35d, 0x35f, 0x361, 0x363, 0x364, 0x365 },
				prizetitle := "Welcome to the Holy Element Prize Choosing", weaponlabel := "Shield",
				weapontile := 7028, leathertile := leather_tile, platetile := plate_tile,
				desc := array{ "The Holy Element Shield is an ancient Guard", "used by only the purest Paladins chosen by the Gods",
					"The Magic Leather Armor was created by the Gods", "trying to vanquish underworld", " ",
					"The Platemail was forged by the Gods to be worn", "by those mortals deemed worthy of acting for them", " " },
				weapon := 0x33d, leather := array{ 0x34b, 0x34d, 0x34f, 0x351, 0x353, 0x355 },
				plate := array{ 0x33f, 0x341, 0x343, 0x345, 0x347, 0x349 },
				chant := "Vas An Santo Do Air Vas Santo Mani Corp Santo An Vas Santo", prizehue := 0, stygian := 0 };

		"stygian":
			// One prize: a reward bag of random loot (stygianshrine.src MakeWeapon, unchanged).
			return struct{ key := "stygian", title := "Stygian Pentagram", noun := "piece", shells := 0, hue := 2752,
				objtypes := array{ 0x366, 0x367, 0x368, 0x369, 0x36a, 0x36b, 0x36c, 0x36d, 0x36e },
				prizetitle := "Welcome to the Stygian Prize Choosing", weaponlabel := "Random Stygian Item",
				weapontile := 5121, leathertile := 0, platetile := 0,
				desc := array{ "The shrine will grant a Stygian Weapon", "or Robe, if the gods so choose.", " ", " ", " ", " ", " ", " " },
				weapon := 0, leather := array{}, plate := array{},
				chant := "Vas An Santo Do Air Vas Santo Mani Corp Santo An Vas Santo", prizehue := 0, stygian := 1 };
	endcase

	return 0;
endfunction

// Bit for piece n (1..9).
function ShrineBit( n )
	var bits := array{ 1, 2, 4, 8, 16, 32, 64, 128, 256 };
	return bits[n];
endfunction

function ShrineHasPiece( mask, n )
	return ( CInt( mask ) & ShrineBit( n ) ) != 0;
endfunction

function ShrineCountPieces( mask )
	var count := 0;
	var n;
	for( n := 1; n <= 9; n += 1 )
		if( ShrineHasPiece( mask, n ) )
			count += 1;
		endif
	endfor
	return count;
endfunction

// The account's mask for one set (0 when nothing is stored).
function ShrineGetMask( who, setkey )
	var acct := who.acct;
	if( !acct )
		return 0;
	endif
	var store := acct.GetProp( SHRINE_PROP );
	if( TypeOf( store ) != "Dictionary" )
		return 0;
	endif
	if( !store.exists( setkey ) )
		return 0;
	endif
	return CInt( store[setkey] );
endfunction

function ShrineSetMask( who, setkey, mask )
	var acct := who.acct;
	if( !acct )
		return 0;
	endif
	var store := acct.GetProp( SHRINE_PROP );
	if( TypeOf( store ) != "Dictionary" )
		store := dictionary{};
	endif
	store[setkey] := CInt( mask );
	return acct.SetProp( SHRINE_PROP, store );
endfunction

// Piece number (1..9) of an item for a set, 0 if it is not one of its pieces.
function ShrinePieceNumber( shrineset, item )
	var objtypes := shrineset.objtypes;
	foreach ot in objtypes
		if( item.objtype == ot )
			return _ot_iter;
		endif
	endforeach
	return 0;
endfunction

// The set's pieces in the backpack, bags inside it included (locked ones skipped).
//   items[n]   the first stack found of piece n, or 0
//   counts[n]  how many of piece n are in the pack (stack amounts added up)
function ShrineFindPackPieces( who, shrineset )
	var found := struct{ items := array{ 0, 0, 0, 0, 0, 0, 0, 0, 0 }, counts := array{ 0, 0, 0, 0, 0, 0, 0, 0, 0 } };
	if( !who.backpack )
		return found;
	endif

	var contents := EnumerateItemsInContainer( who.backpack );
	foreach item in contents
		var n := ShrinePieceNumber( shrineset, item );
		if( n )
			found.counts[n] := found.counts[n] + CInt( item.amount );
			if( !found.items[n] )
				found.items[n] := item;
			endif
		endif
	endforeach
	return found;
endfunction

// Hands in one of each piece the account still needs from the backpack.
// Each piece is used up before its bit is set, all in one critical block.
// Returns how many pieces were taken.
function ShrineHandIn( who, setkey )
	var shrineset := ShrineSetData( setkey );
	if( !shrineset )
		return 0;
	endif

	Set_Critical( 1 );
	var mask := ShrineGetMask( who, setkey );
	var found := ShrineFindPackPieces( who, shrineset );
	var taken := 0;
	var n;
	for( n := 1; n <= 9; n += 1 )
		if( !ShrineHasPiece( mask, n ) )
			var item := found.items[n];
			if( item )
				var used := 0;
				if( item.amount > 1 )
					used := SubtractAmount( item, 1 );
				else
					used := DestroyItem( item );
				endif
				if( used )
					mask := mask | ShrineBit( n );
					taken += 1;
				endif
			endif
		endif
	endfor
	if( taken )
		ShrineSetMask( who, setkey, mask );
	endif
	Set_Critical( 0 );

	return taken;
endfunction

// Takes the full set for a prize: 1 if all nine were held and are now cleared.
function ShrineTakeFullSet( who, setkey )
	Set_Critical( 1 );
	if( ShrineGetMask( who, setkey ) != SHRINE_FULL )
		Set_Critical( 0 );
		return 0;
	endif
	ShrineSetMask( who, setkey, 0 );
	Set_Critical( 0 );
	return 1;
endfunction

// Hook: runs once each time a full set is turned into a prize, after the set
// is cleared. Empty for now; the parked Osiredon rare-boss roll (shell sets)
// goes here.
function ShrineSetCompleted( who, setkey )
	return ( who && setkey );
endfunction
