# Code review fix log, patch 3.2.2

Written 2026-12-21. Branch `Patch-3.2.2`. Fixes for the five `/code-review` findings on the uncommitted 3.2.2 work (Undead, Wildlife, Predators and Mounts builds), then three from a second review of the committed 3.2.2 commits (7eda2bc..5a8169b).

**Status: edited and compiled in a scratch copy of the repo (1,517 scripts, 0 errors, the 4 old warnings). Committed 2026-12-23 in `0449868`. Boss fights tested on a throwaway copy of the shard, see the end.** The exact line changes are in `code-review-fixlog-20261221.diff`.

Every edit in a script carries a comment dated 2026-12-21 and marked "(review)".

## 1. Spawn lines with a trailing note never spawned (finding 1)
- Files: `pkg/opt/spawnpoint/config/groups.cfg` (24 lines), `pkg/opt/areaspawner/config/areagroups.cfg` (3 lines)
- Was: renamed spawn lines carried their note on the same line, `spawn vampiress	// 2026-12-21: was Vampire1`. The cfg reader only skips a line whose first word starts with `//` or `#` (clib `cfgfile.cpp`), so the whole rest of the line, note included, was the template name and `CreateNpcFromTemplate` failed. Hit: vampiress, vampirefledgling, rabbit, swampboar, iceskeleton, brineserpent, highlandox, albinobat, goldencobra, and the 2026-12-19 ironheartwarrior, argoth, ignarr, laststormcrown, hydrael.
- Now: each note sits on its own line above its spawn line, same indentation (an indented `//` line is skipped: the reader trims leading whitespace first). No spawn line in either file has a trailing note.
- New rule (user, 2026-12-21): no trailing comments on cfg value lines.
- **Players:** those spawn slots spawn their monsters again.

## 2. Undead Horse and Undead Llama rolled taming up to 155 (finding 2)
- Files: `config/npcdesc.cfg` (`undeadllama`, `undeadhorse`)
- Was: `CProp tamableAt s1d11+144`, a 145-155 roll; above 150 nobody can tame it ("You have no chance of taming this creature!").
- Now: `s1d11+139`, 140-150. No other template can roll above 150.
- **Players:** a 150 tamer can tame every Undead Horse and Llama.

## 3. A boss could stay frozen and hidden after a restart (finding 3)
- Files: `pkg/opt/orcs/bloodmist.src`, `pkg/opt/orcs/unseen.src`, `pkg/opt/orcs/hibernate.src`, `scripts/ai/setup/modsetup.inc`
- Was: the Eldest's blood mist and the Nightstalker's fade set `.frozen` and `.hidden`, the Great Ursa's hibernation `.frozen`, and only the same script cleared them after its sleep. Those flags are saved with the NPC; a shutdown or restart inside those seconds left the boss frozen (and hidden) for good.
- Now: each script sets a saved CProp `AbilityHeld` before it freezes and erases it when it lets go. `modsetup.inc`, which runs at every AI start, clears frozen and hidden and erases the mark on any NPC that still carries it.
- **Players:** a restart can no longer leave one of these three bosses stuck where nobody can reach it.

## 4. The area spawner's custom NPC editor read rolled values as 1 (finding 4)
- Files: `pkg/opt/areaspawner/include/areaspawner.inc`
- Was: the scratch NPC is read right after `CreateNpcFromTemplate`, before its AI rolls the dice-string CProps. `CInt("1d16+29")` is 1, and that override beat the template field: snoop and steal (new on the mounts), and the protections before them, showed and saved as 1.
- Now: `RollTemplateCProps( scratch )` runs first, as `ai/setup/modsetup.inc` would (new include `include/npcrollprops`).
- **Staff:** the custom NPC editor shows real rolled values, and saving no longer writes 1s.

## 5. Anyone beside Horance closed the Well of Souls (finding 5)
- Files: `pkg/opt/orcs/wellofsouls.src`, `scripts/ai/combat/undeadabilities.inc`
- Was: the Well opened on Horance's own tile and closed if any player or pet stood within 1 tile, so a melee fighter or pet at his side closed it every time and it never drained anyone.
- Now: the Well opens 3 tiles from Horance, on a walkable spot he can see (new function `WellOfSoulsSpot`; his own spot only if none is free). Only a player on it (within 1 tile) closes it; pets do not. His shout says "beside it".
- **Players:** someone has to step away to the Well to close it; otherwise it drains everyone near Horance.

## 6. A Ter Mur teleporter left players standing halfway (second review, committed 3.2.2 work)
- Files: `scripts/include/teleporters.inc`
- Was: the teleporter at 1042,1047 sent players to 1238,1151, which is itself a teleporter (on to 1140,951). Before this patch the second one fired at once; the new 800 ms `#Teleported` guard in `dungtele.src` stops that, so the trip ended on the second teleporter.
- Now: it sends straight to 1140,951,-42, where the old chain ended. 1140,951 is not a teleporter.
- **Players:** the Ter Mur trip from 1042,1047 ends where it always did.

## 7. An awake Mimic attacked players every other monster leaves alone (second review)
- Files: `scripts/ai/mimickillpcs.src`
- Was: `MimicAwake`'s own event loop fought any player who came near or hit it, without the checks `main_AI_loop` (`ai/main/killpcsloop.inc`) makes.
- Now: the same checks: a player under `ResProtection` (just resurrected) is left alone until it runs out, `NPCAttack` NPCs and feud rivals (`FeudMayAttack`) count as for any killpcs monster, and it does not answer an attack while it stands in a safe area.
- **Players:** a Mimic that killed you does not jump you again the moment you are resurrected beside it.

## 8. A boss phase was lost when nobody was in reach (second review)
- Files: `scripts/ai/combat/orcabilities.inc`
- Was: `BroodStage` spends the 75/50/25% stage before the ability runs. The Kin of Pyros' burning ground, the predator super bosses' cocoon and the plant bosses' spore bloom do nothing when no player is in reach, so a fight from range lost that phase for good.
- Now: those three spend the stage only when a player is in reach (burning ground and spore bloom: their own range, default 10; cocoon: 10). The orc words runshelp and trail (live since 3.2.1) and heart rot (no roots to rot) are left as they are.
- **Players:** fighting these bosses from range no longer skips their phases; the phase fires as soon as someone comes in reach.

## 9. The Fallen Angel's "Stand still!" shared its word with the Ophidian Justicar (found by the full-review session)
- Files: `config/npcdesc.cfg` (fallenangel), `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/daemonabilities.inc`, `pkg/opt/orcs/judgement.src` (comment)
- Was: the new daemon ability used the word `judgement`, already a Broodkin word, so one name meant two abilities.
- Now: the daemon word is `standstill`. The other eight new daemon words were checked: no clash.
- **Players:** the Fallen Angel only does his own ability.

## 10. Virtuebane's Valor burned players who were moving (found in the boss test)
- File: `pkg/opt/orcs/virtuebane.src`
- Was: it compared a player's tile with the one 2 seconds earlier, so stepping away and back counted as standing still.
- Now: it looks every half second; any step in between counts. Standing still for 2 seconds burns as before.
- **Players:** moving always saves you, whichever way you move.

## 11. Console errors when a monster dies while its spell is on the way (user, 2026-12-22)
- Files: `scripts/include/attributes.inc`, `pkg/opt/necro/sorcerersbane.src`, `pkg/opt/holybook/angelicaura.src`, `pkg/opt/necro/liche.src`, `pkg/std/spells/mindblast.src`, `pkg/std/spells/teleport.src`
- Was: `GetEffectiveSkill` gave an error for a mobile that is gone, and about 28 spell scripts did sums with it: "Operator / not supported for Error and Integer".
- Now: it gives 0 for a mobile that is gone. Five spells that also read the dead caster's mana, stats or place stop there. No spell does more or less than before.
- Tested on the throwaway shard: 64 spell scripts that monsters use, the caster killed 0, 5, 40, 300, 700 and 1300 ms after the cast. Same harm done as before the fix, no console errors from a spell. The monster-only "mass" and summoning spells run from another file and were not in this test.
- Three more messages of the same kind were seen in this test; fixed in 12.

## 12. The same console errors in the fight loop, curses and poison (user, 2026-12-22)
- Files: `scripts/ai/combat/fight.inc`, `pkg/opt/summoning/processtempmod.src`, `pkg/opt/summoning/processpoisonmod.src`, `scripts/ai/main/vortexloopkill.inc`
- Was: a monster whose target vanished during its step, a curse or poison on something that had just died, and a vortex looking at a creature that had just gone all did sums with a creature that was not there.
- Now: the fight ends there, the curse does nothing, the poison stops, the vortex skips it.
- Tested on the throwaway shard: the old code prints all three errors, the new code none. On a living player a curse still wears off and poison still hurts and can be cured.

## 13. The same console errors in the weapon hit scripts (user, 2026-12-22)
- Files: `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/manadrainscript.src`, `pkg/systems/combat/lifedrainscript.src`, `pkg/systems/combat/voidscript.src`
- Was: a monster that died in the middle of its swing was gone when its hit script did the damage sums: "Operator * not supported for Error and Double". The mana drain script also added a weapon bonus that most weapons don't have, to a number it never used.
- Now: `RecalcDmg` and `DealDamage` do nothing when the attacker or the target is gone, the three draining scripts stop before they drain, and the unused sum is out.
- Tested on the throwaway shard: 33 hit scripts, each with a living attacker and with one that is gone. The old code printed 28 errors, the new code none; a living attacker does the same damage as before.

## 14. One more spot in the weapon damage sum (found in the gargoyle test, 2026-12-22)
- Was: a fighter that died between the class bonuses and the "Global changes" part of `CalcPhysicalDamage()` left one sum with a missing number, and the console printed an error. Seen once in 420 fights.
- Now: `CalcPhysicalDamage()` checks both fighters again before that part and the hit does nothing.

## 15. Ice plates did not freeze over again when the next fight opened with fire (found in the gargoyle test, 2026-12-22)
- Was: `plates` (seven old monsters, eleven gargoyles) gives the armour back after 30 seconds without fire, but a new fire hit was counted first and restarted the 30 seconds. A monster left alone and then burned kept its lost plates off.
- Now: `OrcPlateFalls()` runs the 30-second check before it counts the hit.
- Tested on the shard copy: after 40 seconds alone and one fire hit, 4 plates lost before the fix, 1 after it (a Bulwark and an Armoured Skeleton).

## 16. Four findings of the last code review (user, 2026-12-22)

**Two bankers answered one command.** `scripts/ai/banker.src`, `IsNearestBanker()`
- Was: a banker only looked at bankers with the same template. The bankers have a template for every race now, so a human and a dwarf banker side by side both carried out "withdraw 5000 gold".
- Now: it looks at every NPC with the banker script.
- Players: one banker answers, and the gold is moved once.

**A disarmed trap stayed armed.** `pkg/std/traps/include/traps.inc`, `RemoveTrap()`
- Was: "all" was given to `Erase()`, which only takes a number, so nothing was removed. Remove Trap and `.cleartraps` said it worked.
- Now: "all" empties the list.

**The second of two traps went off again.** `pkg/std/traps/include/traps.inc`, `RunTraps()`; `pkg/items/containers/container/use.src`, `pkg/items/containers/backPack/use.src`
- Was: used traps were removed one by one by their number in a copy of the list. After the first one the numbers were wrong.
- Now: the traps that are left are stored once, with the new `StoreTrapList()`. The two use scripts no longer call `RemoveTrap()` themselves; now that it works, it would also have taken traps with uses left.

**Orders for Empty Bottles refused every bottle.** `pkg/std/bulkorders/bulkorder_matching.inc`, `BOD_TryFill()`
- Was: crafted bottles record no material, so that they stack with bought ones, and the order refused anything without a material.
- Now: glassware that can't be exceptional counts as glass. Bought bottles fill the order too, as they did before this patch; nothing tells them apart. Other glassware without a material is still refused.

- Tested on the throwaway shard: three bankers of different races moved 5,000 gold once and answered once; three traps on one bag went off as often as they should and were gone after that; a disarmed bag set nothing off; bottles filled an order, an unmarked pitcher and mug did not.

## 17. Holes in the area rules (user, 2026-12-22)
- Files: `scripts/include/damages.inc`, `scripts/include/spelldata.inc`, `scripts/include/areas.inc`, `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/` (`poisonhit`, `lifedrainscript`, `manadrainscript`, `staminadrainscript`, `voidscript`, `blackrockscript`, `critstaminahit`, `blindingscript`), `scripts/items/walkon_*field.src`, `pkg/opt/versebook/include/versefunctions.inc`, `pkg/packethooks/packethook/packethook.src`, `scripts/ai/tamed.src`, `pkg/opt/loot/antiloot.inc`
- Was (1): the spell code and the target hook tested only the No-PK flag. A player in a safe area can't be hurt but could cast Magery at people outside.
- Was (2): every test stopped at "the attacker is an NPC", so a pet or energy vortex that followed its target into a No-PK area kept hitting.
- Was (3): `IsInACity`, `IsInAProtectedCity` and `IsInArea` were lists of old Britannia boxes, tested without the realm. The new cities were never found, and spots of other maps on the same coordinates were.
- Now: one rule, `PvpBlockedByArea()`, for blows, spells, fields, verses and weapon effects; it looks up a pet's owner. Pets stop the fight. Cities come from regions.cfg, guarded ones from the Guarded tick.
- **Players:** protected in No-PK and safe areas from pets, summons and casters inside a safe area. Looting an innocent's corpse is refused in guarded cities.
- Status: compiled in a copy, played on a throwaway shard (spells, pet, vortex, wild monster, flags). Looting, beehives and rituals not played.

## 18. Stunned bosses, broken charges and second partners (review of the new monster code, 2026-12-22)
- Files: `scripts/ai/combat/dragonabilities.inc`, `fight.inc`, `chaosfight.inc`, `npcabilities.inc`, `orcabilities.inc`, `predatorabilities.inc`, `scripts/include/orchurt.inc`, `pkg/opt/orcs/barrels.src`, `hibernate.src`, `include/strikes.inc`
- Was: (a) the Endless Coil and the Dragoon General looked for their partner within 20 tiles and made a second one when the first was lured away. (b) A charge (139 templates) or Lord Cain's joust broken off by a paralyse or freeze ended without a target; the monster stood there. (c) The Orb Tyrant, Draxinar and the Rogue King while stunned, and the Great Ursa asleep, went on hitting: frozen doesn't stop blows on this shard.
- Now: (a) the partner is remembered by serial and brought back from more than 14 tiles away. (b) The fight loop gives the target back after the abilities. (c) While `#Dazed` runs the monster has no opponent and uses no ability; an event wakes its script at once.
- **Players:** a stun really gives a pause, luring a partner away doesn't make a third enemy, and paralysing a charging monster doesn't switch it off.
- Tested on a throwaway shard with scripted players, with a control run of the old fight loop; not seen in the real client.
- Same 20-tile search elsewhere: see 19.

## 19. The same for four groups of helpers (user, 2026-12-22)
- Files: `scripts/ai/combat/broodabilities.inc`, `orcabilities.inc`, `dragonabilities.inc`
- Was: `BroodHelpers()` looks 20 tiles around the boss. Yarra's wolf, the Serpents of Order and Chaos, the clan champions and the voice copies counted as dead when led further, so the boss lost its protection; copies out of range were not removed when their time was up.
- Now: `BroodKept()` remembers them by serial and `BroodFetch()` brings back whoever is more than 14 tiles away. `DragonPartner()` uses `BroodFetch()` too. The counts of ordinary summons (bones, sneaks, brats, broodlings, treants, beasts) keep `BroodHelpers()`.
- **Players:** helpers that protect a boss have to be killed, not led away.
- Tested on a throwaway shard, with a control run of the old search; the Endless Coil and the Dragoon General again too.

## 20. Yarra could die while her wolf lived (user, 2026-12-23)
- Files: `scripts/include/orcdamage.inc` (OrcHpFloor), `scripts/ai/combat/orcabilities.inc` (OrcWolfChief)
- Was: her protection was a 4 second timer, renewed on her turns in a fight. A long chase (up to 8 seconds between two turns) or a break in the fight let it run out, and the next blow killed her. A 10 second timer held in a chase, not in a break.
- Now: `#HpFloorBy` holds the wolf's serial; while that wolf lives she keeps her last hit point. It is erased when the wolf is gone.
- **Players:** the wolf has to be killed first, always.
- Tested on a throwaway shard: 6 fights with a 30,000 blow four times a second.

## 21. The same for the Dragoon General (user, 2026-12-23)
- Files: `scripts/ai/combat/dragonabilities.inc` (DragonRider), a comment in `scripts/include/orcdamage.inc`
- Was: the same 4 second timer. After a 20 second break one blow of 500 killed him with his dragon alive; he should fall and get up again.
- Now: `#HpFloorBy` holds his dragon's serial, erased when the dragon falls.
- **Players:** the dragon has to fall too, always.
- Tested on a throwaway shard: six fights (standing, chasing, a 20 second break) and the whole fight once; Yarra again too.

## 22. Final review before the PR (2026-12-23)
A quick review of the whole patch, and every script line outside the monster code changed since the full review read again. Approved by the user: 1 to 3, 5 and the small ones. Compiled in a copy of the repo: 1,569 scripts, 0 errors, the 4 old warnings.
- **Boss props never moved** (`barrels.src`, `elorbit.src`, `heelshadow.src`, `minecarts.src`): the items are `Movable 0` and the move had no `MOVEITEM_IGNOREMOVABLE`. Now it has. Tested.
- **Spider Matron took a quarter while the light was out** (`orcdamage.inc`): serial 0 means nobody carries it; everybody hurts her in full then. Tested.
- **Ingots from melted coins sold for 20 times the coins** (`pkg/std/mining/itemdesc.cfg`): `VendorBuysFor` removed from the gold, silver and copper ingot. Tested. **Players:** merchants don't buy them any more.
- **House friends can delete a secure**: left as it is, that is correct (user).
- **A raised pack animal lost its load** (`vet.src`, `DropCorpseLoad`): the load goes on the ground. Tested. **Players:** see the patch notes.
- **Pack animals from the stable or raised by a vet lost their load when they died** (`animaltrainer.src`, `vet.src`, `tamed.src`): they were marked noloot, and everything in a noloot corpse is destroyed. Pack animals don't get the mark any more, and lose it if they have it (user's choice; a first fix in `death.src`, `dd61e55`, was taken out again). None of them has a loot group. Older than 3.2.2. Compiled, not run in game (user: no test needed). **Players:** see the patch notes.
- **A killed summon lost its load** (`NPCBackpacks.inc`, `MoveBackpackToCorpse`): the realm was 0, so the move failed. Compiled, not run in game.
- **Town treasury** (`tstone.src`, `gettowngold.src`): read and written in one critical step. Not run in game.
- **Custom house over its new limit** (`signcontrol.src`): the free slots may go below 0. Not run in game.
- **Changed spawner line kept its old monsters** (`areaspawnergump.inc`): they are removed. Tested.
- **Half-typed box saved** (`areaspawnerwindow.inc`): refused with a message. Not run in game.
- **Fletching Machine refused the same logs twice** (`carpentry.src`): one lease for both lots. Not run in game.

## 23. House reports from players (2026-12-23)
Four reports, approved by the user, and one fault found while testing them. Compiled in a copy of the repo: 1,569 scripts, 0 errors, the 4 old warnings. Tested on a copy of the server unless it says otherwise.
- **Co-owners got no answer from the sign** (`multiSign/use.src`): transfer, demolish and the master key say that only the owner can do it. The same for giving up a static house (not run in game).
- **A banned player could be made a friend or co-owner** (all three signs, `HouseSign_MayBeListed`): refused. The static sign is not run in game.
- **Vendors could be banned** (`multiSign/use.src`, `customhousing/sign.src`): only players can. Old lists repair themselves (`CleanBanList` in `method.src`).
- **Demolishing left the decorations loose** (`furnituredeed.inc`, `FurnitureDemolish`): each becomes its deed again. A house that decays leaves the deed on the spot (custom house decay not run in game).
- **Demolishing a custom house released nothing and left the keys** (`customhousing/sign.src`): the sign was destroyed before its properties were read. It goes last now. Older than 3.2.2.

## Boss test, 2026-12-21/22 (throwaway copy of the shard, not the live world)
- Copy: `D:\Claude Scratchpad\shard-322b`, all fixes of 2026-12-21 in it except the later loot groups for 21 ordinary monsters. 1,521 scripts compiled, 0 errors.
- 135 bosses of the reworked types fought for 85 seconds each, 24 of them again for 118 seconds with an improved test. 133 died and left loot, none stayed frozen, hidden or held for good. Quagmire and Triwolf split into three copies at half health, as they always have; the copies were not fought.
- Counter tests passed: rifts, Compassion, Valor (after fix 10), Humility, doom chain, veil tear, stand still, air bubble, brambles, the naughty list, the Well of Souls, saved mid-ability and restarted, whistle mounts refuse a player's swing.
- Not tested: real players with real gear (testers had 1,500 health and were healed all the time), difficulty, how the effects look in the client.
- Script errors seen: a spell whose monster caster dies mid-cast prints "Operator / not supported" (spelldata.inc CalcSpellDamage, Resisted, dotempmods.inc SpellPoisonLevel, paralyze.src). No damage is done; console noise only. Fixed, see 11.

## Left as it is (user, 2026-12-21)
- Characters who picked Elf, Dark Elf or Orc before 3.2.2 keep the human body (no backfill at logon).

## Edit-site index

| File | Fix |
|---|---|
| `pkg/opt/spawnpoint/config/groups.cfg` | 1 |
| `pkg/opt/areaspawner/config/areagroups.cfg` | 1 |
| `config/npcdesc.cfg` | 2 |
| `pkg/opt/orcs/bloodmist.src` | 3 |
| `pkg/opt/orcs/unseen.src` | 3 |
| `pkg/opt/orcs/hibernate.src` | 3 |
| `scripts/ai/setup/modsetup.inc` | 3 |
| `pkg/opt/areaspawner/include/areaspawner.inc` | 4 |
| `pkg/opt/orcs/wellofsouls.src` | 5 |
| `scripts/ai/combat/undeadabilities.inc` | 5 |
| `scripts/include/teleporters.inc` | 6 |
| `scripts/ai/mimickillpcs.src` | 7 |
| `scripts/ai/combat/orcabilities.inc` | 8 |
| `config/npcdesc.cfg`, `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/daemonabilities.inc`, `pkg/opt/orcs/judgement.src` | 9 |
| `pkg/opt/orcs/virtuebane.src` | 10 |
| `scripts/include/attributes.inc`, `pkg/opt/necro/sorcerersbane.src`, `pkg/opt/holybook/angelicaura.src`, `pkg/opt/necro/liche.src`, `pkg/std/spells/mindblast.src`, `pkg/std/spells/teleport.src` | 11 |
| `scripts/ai/combat/fight.inc`, `pkg/opt/summoning/processtempmod.src`, `pkg/opt/summoning/processpoisonmod.src`, `scripts/ai/main/vortexloopkill.inc` | 12 |
| `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/manadrainscript.src`, `pkg/systems/combat/lifedrainscript.src`, `pkg/systems/combat/voidscript.src` | 13 |
| `pkg/systems/combat/include/hitscriptinc.inc` | 14 |
| `scripts/ai/combat/orcabilities.inc` | 15 |
| `scripts/ai/banker.src`, `pkg/std/traps/include/traps.inc`, `pkg/items/containers/container/use.src`, `pkg/items/containers/backPack/use.src`, `pkg/std/bulkorders/bulkorder_matching.inc` | 16 |
| `scripts/include/damages.inc`, `scripts/include/spelldata.inc`, `scripts/include/areas.inc`, `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/poisonhit.src`, `pkg/systems/combat/lifedrainscript.src`, `pkg/systems/combat/manadrainscript.src`, `pkg/systems/combat/staminadrainscript.src`, `pkg/systems/combat/voidscript.src`, `pkg/systems/combat/blackrockscript.src`, `pkg/systems/combat/critstaminahit.src`, `pkg/systems/combat/blindingscript.src`, `pkg/packethooks/packethook/packethook.src`, `pkg/opt/loot/antiloot.inc`, `scripts/ai/tamed.src`, `scripts/items/walkon_efield.src`, `scripts/items/walkon_firefield.src`, `scripts/items/walkon_parafield.src`, `scripts/items/walkon_pfield.src`, `pkg/opt/versebook/include/versefunctions.inc` | 17 |
| `scripts/ai/combat/chaosfight.inc`, `scripts/ai/combat/dragonabilities.inc`, `scripts/ai/combat/fight.inc`, `scripts/ai/combat/npcabilities.inc`, `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/predatorabilities.inc`, `scripts/include/orchurt.inc`, `pkg/opt/orcs/barrels.src`, `pkg/opt/orcs/hibernate.src`, `pkg/opt/orcs/include/strikes.inc` | 18 |
| `scripts/ai/combat/broodabilities.inc`, `scripts/ai/combat/orcabilities.inc`, `scripts/ai/combat/dragonabilities.inc` | 19 |
| `scripts/include/orcdamage.inc`, `scripts/ai/combat/orcabilities.inc` | 20 |
| `scripts/ai/combat/dragonabilities.inc`, `scripts/include/orcdamage.inc` | 21 |
| `pkg/opt/orcs/barrels.src`, `pkg/opt/orcs/elorbit.src`, `pkg/opt/orcs/heelshadow.src`, `pkg/opt/orcs/minecarts.src`, `scripts/include/orcdamage.inc`, `pkg/std/mining/itemdesc.cfg`, `pkg/std/veterinary/vet.src`, `scripts/ai/animaltrainer.src`, `scripts/ai/tamed.src`, `pkg/mobiles/npcs/include/NPCBackpacks.inc`, `pkg/opt/townstones/tstone.src`, `pkg/opt/townstones/textcmd/admin/gettowngold.src`, `pkg/multis/customhousing/signcontrol.src`, `pkg/opt/areaspawner/include/areaspawnergump.inc`, `pkg/opt/areaspawner/include/areaspawnerwindow.inc`, `pkg/std/carpentry/carpentry.src` | 22 |
| `pkg/multis/house/multiSign/use.src`, `pkg/multis/house/multiSign/control.src`, `pkg/multis/house/multiSign/method.src`, `pkg/multis/customhousing/sign.src`, `pkg/multis/customhousing/include/house.inc`, `pkg/multis/staticHousing/sign/use.src`, `scripts/include/furnituredeed.inc`, `scripts/include/housesigngump.inc` | 23 |
