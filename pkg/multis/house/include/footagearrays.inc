// 2026-12-14: these used to place the invisible ban tiles as well; only the
// house area is left. See walkOn.src and banwatch.src.
use uo;

function smallhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 2);
  box1.append(y - 2);
  box1.append(z + 5);
  box1.append(x + 2);
  box1.append(y + 2);
  box1.append(z + 25);
  boxarray[1] := box1;
  return boxarray;
endfunction

function gardenshedarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 2);
  box1.append(y - 2);
  box1.append(z + 5);
  box1.append(x + 2);
  box1.append(y + 2);
  box1.append(z + 25);
  boxarray[1] := box1;
  return boxarray;
endfunction

function smallstoneworkshoparray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 2);
  box1.append(y - 2);
  box1.append(z + 7);
  box1.append(x + 2);
  box1.append(y + 2);
  box1.append(z + 27);
  boxarray[1] := box1;
  return boxarray;
endfunction

function smallmarbleworkshoparray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 2);
  box1.append(y - 2);
  // Marble workshop uses multiple usable floor elevations.
  box1.append(z - 2);
  box1.append(x + 2);
  box1.append(y + 2);
  box1.append(z + 60);
  boxarray[1] := box1;
  return boxarray;
endfunction

function largehousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x + 6);
  box1.append(y + 5);
  box1.append(z + 27);
  boxarray[1] := box1;
  return boxarray;
endfunction

function largepatioarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x + 6);
  box1.append(y + 5);
  box1.append(z + 27);
  boxarray[1] := box1;
  return boxarray;
endfunction

function largemarblepatioarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x + 6);
  box1.append(y + 5);
  box1.append(z + 27);
  boxarray[1] := box1;
  return boxarray;
endfunction

function smalltowerarray(x, y, z)
  // Small Stone Tower (multi 0x98) is a 7x7 footprint, ~2 stories tall.
  // Sign is on the south face at (x-1, y+4); the door sits at (x+1, y+3)
  // with steps directly south at (x+1, y+4). Place ban tiles directly in
  // front of the door and one tile to each side of the door.
  var boxarray := {};
  var box1 := {};
  box1.append(x - 3);
  box1.append(y - 3);
  box1.append(z + 7);
  box1.append(x + 3);
  box1.append(y + 3);
  box1.append(z + 47);
  boxarray[1] := box1;
  return boxarray;
endfunction

function twostoryarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x    );
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[1] := box1;
  box1 := {};
  box1.append(x    );
  box1.append(y    );
  box1.append(z + 7);
  box1.append(x + 5);
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[2] := box1;
  return boxarray;
endfunction

function twostoryvillaarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x    );
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[1] := box1;
  box1 := {};
  box1.append(x    );
  box1.append(y    );
  box1.append(z + 7);
  box1.append(x + 5);
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[2] := box1;
  return boxarray;
endfunction

function sandstonepatioarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 4);
  box1.append(y - 4);
  box1.append(z + 2);
  box1.append(x + 6);
  box1.append(y + 4);
  box1.append(z + 60);
  boxarray[1] := box1;
  return boxarray;
endfunction

function logcabinarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 7);
  box1.append(x    );
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[1] := box1;
  box1 := {};
  box1.append(x    );
  box1.append(y    );
  box1.append(z + 7);
  box1.append(x + 5);
  box1.append(y + 5);
  box1.append(z + 47);
  boxarray[2] := box1;
  return boxarray;
endfunction

function bigtowerarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 6);
  box1.append(y - 6);
  box1.append(z + 6);
  box1.append(x + 7);
  box1.append(y + 5);
  box1.append(z + 65);
  boxarray[1] := box1;
  box1 := {};
  box1.append(x - 10);
  box1.append(y - 6);
  box1.append(z + 66);
  box1.append(x + 11);
  box1.append(y + 5);
  box1.append(z + 86);
  boxarray[2] := box1;
  return boxarray;
endfunction

function castlearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 14);
  box1.append(y - 14);
  box1.append(z     );
  box1.append(x + 14);
  box1.append(y + 14);
  box1.append(z + 47);
  boxarray[1] := box1;
  return boxarray;
endfunction

function gothicfortressarray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 15);
  box1.append(y - 15);
  box1.append(z     );
  box1.append(x + 15);
  box1.append(y + 16);
  box1.append(z + 67);
  boxarray[1] := box1;
  return boxarray;
endfunction

function keeparray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x - 10);
  box1.append(y - 10);
  box1.append(z     );
  box1.append(x + 11);
  box1.append(y + 11);
  box1.append(z + 47);
  boxarray[1] := box1;
  return boxarray;
endfunction

// ---------------------------------------------------------------------------
// Footage arrays for the patch 3.0.5 multis (2026-08-04).
// ---------------------------------------------------------------------------

function multi147ehousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1480housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1481housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1482housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1483housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1484housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1485housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1486housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1487housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1488housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1489housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148ahousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148bhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148chousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148dhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148ehousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi148fhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1490housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1491housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1492housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1493housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1494housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1495housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1496housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1497housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1498housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi1499housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi149ahousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi149bhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi149dhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi149ehousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-11));
  box1.append(y + (-11));
  box1.append(z - 8);
  box1.append(x + (12));
  box1.append(y + (13));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi149fhousearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi14a0housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction

function multi14a1housearray(x, y, z)
  var boxarray := {};
  var box1 := {};
  box1.append(x + (-15));
  box1.append(y + (-15));
  box1.append(z - 8);
  box1.append(x + (15));
  box1.append(y + (16));
  box1.append(z + 80);
  boxarray[1] := box1;
  return boxarray;
endfunction
