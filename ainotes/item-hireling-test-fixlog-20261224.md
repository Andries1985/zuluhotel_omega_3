# Economy, magic item and hireling test fixes, patch 3.2.3

Written 2026-12-24. Branch `Patch-3.2.3`. The nine faults from the economy, magic items, hirelings and pets test round, plus the mines in `.playerruntowns` on the owner's word.

**Status: in the working tree, not committed.** The changed scripts compiled in a copy, 0 errors, 0 warnings. Every row was played on a test shard with scripted players and passed. Not looked at in the real client. Backup from before: `D:\Claude Backups\2026-12-24 repo before economy items hirelings fixes`. Exact lines: `item-hireling-test-fixlog-20261224.diff` (against that backup; `pkg/systems/combat/config/itemdesc.cfg` also carries other work of the same day, only the wand's line is in the diff).

| Test | File | Was | Now |
|---|---|---|---|
| IT022 | `rituals.inc` | the staff was looked for in the left hand only, and the young oak staff is held in the right: no player could do a ritual except Consecration | both hands are looked at |
| IT025, IT031 | `rituals.inc`, `demonstration.src` | a step without `Xmod` or `Ymod` in `rituals.cfg` stopped the script, so no ritual could be finished, practice included (a number plus a missing value is an error since the September core) | `CInt()` makes a missing value 0 |
| IT016 | `sunshine/itemdesc.cfg`, `combat/config/itemdesc.cfg` | Silver Bow and Wand of Wonders had `Damage 1`, and the core refuses a plain number: they could not be created | bow 4d4+6 like an ordinary bow, wand 1d1 |
| IT016 | `sunshine/silverhit.src` | `RecalcDmg()` was called without the armour, so the bow never did any damage | hits like an ordinary bow, 30 more against `SilverVulnerability` (no monster has it) |
| EL067 | `scripts/ai/merchant.src` | "sell all" and "sell bag" bought staff-made items | refused, like in the sell window |
| EL018 | `config/npcdesc.cfg` | 16 good creatures cost nothing when killed | kirin -250 karma, -100 fame; unicorn, heavenly ostard and heavenly frenzied ostard -2000, -800. The other 12 (horses, dogs, capybara, boura, rainbow ostard) are neutral: no karma either way |
| HP011 | `warriorforhire/warrior.src` | after "stop" a warrior looked at his master's health every 4 minutes | every 5 seconds, from the spot where he stands |
| HP056 | `begging.src`, `snooping.src`, `migratevendorstorage.src` | elf and gargoyle player vendors were not known as vendors | `IsPlayerVendorNpc()` |
| EL077 | `commCrystal.src` | an 11th receiver was accepted, and the count was one low | 10 at most, and the right count |
| EL078 | `artifact.inc` | a strange box with an empty artifact store gave a script error | "Hmm, the box was empty." |
| EL015 | `townstones/tstone.inc` | `.playerruntowns` listed every mine, because mines are cities for the guards | cities with "mine" or "mining" in the name are left out |

**Added later that day, on the owner's word:** `.playerruntowns` also leaves out the test beds, Race Plaza, Prison of Alcatraz, the bank of Shandalaar and the four places of The Dark Brotherhood (`TownCanBeRun()` in `tstone.inc`). Compiled in a copy, not played.

**Tests on the shard, 2026-12-24** (scripts in `D:\Claude Scratchpad\class3-test\t`: `rt1.py` to `rt5.py`, `h13.py`)

| What | Result |
|---|---|
| Robe and staff check, six cases, as a player | right message each time, scroll kept |
| All rituals and the practice one, as a player with robe and staff worn | every one runs to its end; successes, fizzles, a backfire and catastrophes seen |
| Practice: wrong words, tile, direction, too slow | right message each time, nothing lost |
| Mana crystals: same one twice, empty, no crystal | right message each time |
| Sell window, sell all, sell bag with a staff-made item | refused in all three |
| Eleven receivers | 10 linked, the 11th refused, "linked to 10 receivers" |
| Twelve creatures killed from 500 karma, 500 fame | unicorn, kirin and both heavenly ostards cost karma and fame; the eight neutral ones cost none |
| Warrior: fresh, following, after "stop", guarding, poison | heals or cures in all five |
| Begging and snooping: three vendors and a warrior | refused in all eight |
| Silver Bow against an orc | dead after two arrows, the same as with an ordinary bow |
| Warrior renamed by his master and by a stranger | the master can (letters and spaces only), a stranger can't; he then answers to the new name |
| Belongings of a dead warrior, pack with 1,200 things in it | all of it for 20,000 gold; a backpack has no limit here, so a partial return can't happen |

## Added later that day: looting and elven weapons

On the owner's word. Compiled in a copy, 0 errors. **Not played yet.** Backup from before: `D:\Claude Backups\2026-12-24 repo before rper looting and elven recipes`. The lines are at the end of the `.diff`.

| What | File | Was | Now |
|---|---|---|---|
| Looting | `pkg/opt/loot/antiloot.inc` | an RPer could loot a non-RPer; only the other way round was refused | refused both ways, "Only RPers may loot each other." |
| Elven weapons | `blacksmithy.cfg`, `blacksmithgump.inc` | only from loot | nine recipes under "Weapons - Elven", Blacksmithy 75, 9 to 20 ingots, an anvil and a Soulforge within 2 tiles |
| Soulforge check | `craftingfunctions.inc` | `NearASoulforge()` did not know the standalone Soulforge 0x2DB0 | it does |
| Bulk orders | `bulkorders.cfg` | - | the nine are left out |

The menu only checks for a forge and an anvil when it opens; the Soulforge is checked when the player makes the item, like the crystal items of Carpentry. The nine can also be repaired with the smithing menu now, magic ones included, because that asks for a recipe with the same picture.
