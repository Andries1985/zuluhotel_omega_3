# Class test fixes, patch 3.2.3

Written 2026-12-24. Branch `Patch-3.2.3`. The faults found in the Ranger, Powerplayer and Bard test round; the owner said to fix them all.

**Status: in the working tree, not committed.** All scripts compiled in a copy: 0 errors, the same 4 old warnings. **Played on a test shard with scripted players 2026-12-24: every row below passed.** Not looked at in the real client. Backup from before: `D:\Claude Backups\2026-12-24 repo before class fault fixes`. Exact lines: `class-test-fixlog-20261224.diff` (against that backup, so other work in the same files is not in it).

| Test | File | Was | Now |
|---|---|---|---|
| R38 | `scripts/ai/tamed.src` | after "all guard" on somebody, the pet stood still and gave up at 15 tiles | it walks with them (the three `following` lines of ZH2.5) |
| R36 | `scripts/ai/tamed.src` | after "come", the pet went back to whoever it followed before | it stays with its owner, also when "come" is said in a fight (`comecalled`). ZH2.5 has the same slip |
| R66 | `pkg/std/cooking/` | wine, green tea and the pitcher of cider: no ingredient opened the cooking menu | green tea leaves open it; grapes and apples ask "Eat it" or "Cook with it" at a fire or oven with the rest of the recipe in the pack |
| R125 | `pkg/std/training/archery_butte.src` | only the bow, crossbow and heavy crossbow could shoot at a butte | every Archery weapon, with its own ammunition; one that never runs out needs none |
| B36 | `pkg/opt/songbook/songofsalvation.src` | the health check came before the wind-up | after it, as in the other songs |
| B64 | `pkg/opt/versebook/include/versefunctions.inc` | a dead Bard got the stamina or pain message | "Death silences your music." |
| B69 | `pkg/opt/versebook/explode_corpse.src` | Corpse Distention hurt its own Bard | the Bard is left out; everybody else is hurt as before |
| - | `scripts/include/spelldata.inc` | a scroll was used up when a weapon in hand refused the spell | the hands are checked while the scroll can still be kept (`HandsBlockCasting`) |
| - | `scripts/include/spelldata.inc` | "25.083333333333332 minutes" | "25.1 minutes" |
| - | `pkg/std/fishing/magicfish.src` | "You cast dex fish on yourself" | agility, cunning, strength, bless |
| - | `scripts/ai/animaltrainer.src` | "stable" was heard from 1 tile, small letters only | 3 tiles, any letters; buying, selling and training stay at 1 tile |

Also from the ZH2.5 comparison of `tamed.src`: a pet that heard an "all ..." order gave it to itself twice, and a dragon named the one it followed before instead of the new one.

**Tamed casters, from ZH2.5 patch 1.1.6 (the owner said yes).** They wait 2 seconds between spells (`tamed.src`, `Fight()` tests `#lastbreath`) and pay mana for the special boss spells (`scripts/include/npccast.inc`, `PaysForSpecialSpells()` and `NpcSpecialSpellManaID()`). Only the Phoenix, Phoenix Reborn and Water Dragon have such spells. Measured: a tamed Water Dragon cast 9 times in 60 seconds, shortest gap 2.8 seconds, 85 mana for the special spell, no spell without mana. A wild one still casts it for free.

**Found by the test.** `Run_Script()` hands an array over as ONE parameter. `cooking.src` declares two, so the first version of "Cook with it" never ended and filled the server's memory. `cooking.src` unpacks the array now.

**Seen, not changed.** Two lines in the server console, both harmless and older than this round: `tamed.src` `GetHP()` on an empty target, when several pets hear "all guard" or somebody cancels the cursor, and `deflate_corpse.src` after the corpse has blown up. The bows that never run out are for monsters; a player cannot wear one, so that part of the butte is not tested.
