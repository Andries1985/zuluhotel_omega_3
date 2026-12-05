# Developer Changelog - v3.1.7

Range: `db8e83f` (develop merge of Patch-3.1.6, PR #123)..Patch-3.1.7 working tree (uncommitted)
Branch: Patch-3.1.7 (from `db8e83f`)
Date: 2026-12-04 to 2026-12-05

---

## Scope Summary

- Total files changed: 50 (3 added, 47 modified, 0 deleted, 0 renamed), the four patch-note documents included.
- Net textual delta (code and config, before the patch notes): +2,339 / -1,084 (`git diff --numstat` plus the untracked `fillwhistle.src`, 67 lines). About 1,500 of those lines are the regenerated `mountdyes.cfg` tier lists (+801 / -702). No binaries changed.
- Sources: all of it is working-tree change on Patch-3.1.7. The Omega Mounts dye mouseover, the vanity shop's Random Mount Dye packs, the Arcomage result board and art re-measure, and the Alchemy Machine / Elven Alchemist's Table fixes were made on 2026-12-04 after the 3.1.6 notes were written and are recorded here for the first time. The rituals work (sections 1-5) and the review fixes (sections 5, 8, 9) are from 2026-12-04/05.
- Largest shifts:
  - `pkg/opt/omegamounts/mountdyes.cfg` (+801 / -702) - generated: `DyeTier` blocks re-exported from `dyerarity.1.txt`, now 1,718 Common, 0 Rare, 1,281 Legendary, 1 left out
  - `pkg/opt/rituals/include/rituals.inc` (+295 / -37) - PerformRitual split, chant/closing failures on the risk rung, disconnect handling, scroll spending, Advanced Theurgy helpers, targeting fixes
  - `pkg/opt/arcomage/include/arcogump.inc` (+147 / -26) - result board, redrawn side panels, keep numbers
  - 16 ritual scripts in `pkg/opt/rituals/rituals/` (+29 to +48 each) - `RitualPrecheck` per ritual
  - `pkg/opt/vanityshop/vanityshop.src` (+73 / -30) - Random Mount Dye packs; tokens taken first with refunds
  - `scripts/include/itemutil.inc` (+64 / -20) - `IsJewel` / `IsEnchantableArmor` / `IsEnchantableClothing` from `enchantableitems.cfg`, cached per script
  - `pkg/opt/rituals/textcmd/test/ritualbag.src` (+53 / -18) - beta ritual kit
- Non-merge commits in range: none; everything is uncommitted.

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified.

| Status | File |
|---|---|
| M | `config/command_synopses.cfg` |
| M | `config/nlootgroup.cfg` |
| A | `patchnotes/developer-changelog-v3.1.7.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.7.md` |
| M | `pkg/items/deed/built/alchemyMachine.cfg` |
| M | `pkg/items/elvenFurniture/config/itemdesc.cfg` |
| M | `pkg/opt/alchemyplus/alchemymachine.src` |
| M | `pkg/opt/arcomage/include/arcogump.inc` |
| M | `pkg/opt/arcomage/include/arcopvp.inc` |
| M | `pkg/opt/arcomage/match.src` |
| M | `pkg/opt/arcomage/pvpmatch.src` |
| M | `pkg/opt/arcomage/pvpseat.src` |
| M | `pkg/opt/omegamounts/include/omegamounts.inc` |
| M | `pkg/opt/omegamounts/mountdye.src` |
| M | `pkg/opt/omegamounts/mountdyes.cfg` |
| M | `pkg/opt/omegamounts/textcmd/admin/omegamountadmin.src` |
| A | `pkg/opt/omegamounts/textcmd/test/fillwhistle.src` |
| M | `pkg/opt/omegamounts/tooltip.src` |
| M | `pkg/opt/rituals/captor/control.src` |
| M | `pkg/opt/rituals/config/itemdesc.cfg` |
| M | `pkg/opt/rituals/include/rituals.inc` |
| M | `pkg/opt/rituals/include/settings.inc` |
| M | `pkg/opt/rituals/rituals/advancedTheurgy.src` |
| M | `pkg/opt/rituals/rituals/attunement.src` |
| M | `pkg/opt/rituals/rituals/createFocus.src` |
| M | `pkg/opt/rituals/rituals/demonstration.src` |
| M | `pkg/opt/rituals/rituals/elementalWard.src` |
| M | `pkg/opt/rituals/rituals/freeMovement.src` |
| M | `pkg/opt/rituals/rituals/manaDimissal.src` |
| M | `pkg/opt/rituals/rituals/manaFlux.src` |
| M | `pkg/opt/rituals/rituals/perilousTheurgy.src` |
| M | `pkg/opt/rituals/rituals/physicalWard.src` |
| M | `pkg/opt/rituals/rituals/planardWard.src` |
| M | `pkg/opt/rituals/rituals/protectiveAura.src` |
| M | `pkg/opt/rituals/rituals/quickHealing.src` |
| M | `pkg/opt/rituals/rituals/racialTheurgy.src` |
| M | `pkg/opt/rituals/rituals/spellBouncing.src` |
| M | `pkg/opt/rituals/rituals/spellWarding.src` |
| M | `pkg/opt/rituals/rituals/venomBane.src` |
| M | `pkg/opt/rituals/rituals/venomMastery.src` |
| M | `pkg/opt/rituals/rituals/vitalInfusion.src` |
| M | `pkg/opt/rituals/scroll/use.src` |
| M | `pkg/opt/rituals/textcmd/test/ritualbag.src` |
| M | `pkg/opt/vanityshop/vanityshop.src` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/std/alchemy/itemdesc.cfg` |
| M | `pkg/systems/combat/config/enchantableitems.cfg` |
| M | `scripts/include/itemutil.inc` |

---

## Detailed Changes By Theme

### 1. Ritual item targeting follows the loot pool's enchantable groups

Files involved:
- `scripts/include/itemutil.inc`
- `pkg/opt/rituals/include/rituals.inc`
- `pkg/opt/rituals/rituals/vitalInfusion.src`
- `pkg/packethooks/megacliloc/itemdata.src`

Notable functional changes:
- `GetRitualItem` called `item.IsJewel()`, `item.IsBoneArmor()`, `item.IsCloth()` and the like as methods. No Item SystemMethod defines them, so each call returned an error, `!error` was true, and every ritual with an item check refused every target. They are now plain functions from `itemutil.inc` (reached through `include/classes`).
- `IsJewel( item )` was a hardcoded graphic list (0x1085-0x108A, 0x1F05-0x1F0A, 0x5015) that missed the ankh pendant (0x3BB5) and the Fellowship medallion (0xA429) and matched NPC natural armour borrowing ring art. It is now `IsInEnchantableGroup( item, 5 )`: an objtype named in Group 5 of `:combat:enchantableitems`, the same list `MagicAllowedandType` (`starteqp.inc`) uses for loot.
- New `IsEnchantableArmor( item )` (Groups 2 and 3, armour and shields) and `IsEnchantableClothing( item )` (Group 4). `IsCloth()` was left alone: it means cloth bolts, and tailoring counts material with it.
- Target types: `jewel` -> `IsJewel`; `armor` -> `IsEnchantableArmor`; `jewelArmor`, `cloth`, `clothJewel`, `wearable` combine them; `weaponArmor` is weapon or `IsEnchantableArmor` (section 3 removed jewels).
- `vitalInfusion.src`: the skill-bonus clash check now calls `IsJewel( item )`; it was `item.IsJewel()` and never fired.
- 2026-12-05 (review fix): `IsInEnchantableGroup` reads `GetEnchantableGroupObjtypes( group )`, a lazily built dictionary (`_enchantable_group_objtypes`, group -> objtype -> 1) filled once per script with `GetObjtypeByName` on each property name. It used to read the config and resolve every name on every call. `itemdata.src` now calls `IsJewel` only when the item isn't already `POLCLASS_EQUIPMENT` (nested, since `||` doesn't short-circuit).

Expected impact:
- Rituals accept exactly the jewels, armour, shields and clothing that can roll magic in loot. Other `IsJewel` callers (identify, tooltips, naming) now follow the same list.
- No visible tooltip change; less work per tooltip.

### 2. More armour and clothing can roll magic; two crafted pieces join loot

Files involved:
- `pkg/systems/combat/config/enchantableitems.cfg`
- `config/nlootgroup.cfg`

Notable functional changes:
- Group 2 (armour): `ChainmailLeggings2` (0x13C3), `FemalePlate` (0x1C04), `Orchelm` (0x1F0B, Orcish Helmet).
- Group 4 (clothing): `checkeredsurcoat` (0x1FFE), `orcmask2`, `bearmask2`, `deermask2`, `tribalmask2`, `voodoomask2`.
- `nlootgroup.cfg`: `Item FemalePlate` in `Group NormalArmor`, `Item checkeredsurcoat` in `Group Clothes`.

Expected impact:
- These pieces can drop magic and be enchanted by rituals; Female Plate and the Checkered Surcoat drop in loot.
- Known and left: 24 names in `enchantableitems.cfg` / `nlootgroup.cfg` match no itemdesc entry (the dragon armour set, the kimono/samurai clothing, the elven clothing and others), so those loot rolls create nothing. Pre-existing.

### 3. Rituals review: the chosen fixes

Files involved:
- `pkg/opt/rituals/include/rituals.inc`, `include/settings.inc`
- `pkg/opt/rituals/captor/control.src`, `scroll/use.src`, `config/itemdesc.cfg`
- `pkg/opt/rituals/rituals/advancedTheurgy.src`, `createFocus.src`, `demonstration.src`
- `pkg/opt/rituals/textcmd/test/ritualbag.src`, `config/command_synopses.cfg`

Notable functional changes:
- Demonstration (155): `captor/control.src` re-checked `CheckRitualEquip` every second for every ritual but Consecration, so the practice circle collapsed for anyone without a consecrated robe and staff. The check is now skipped for 155 (nested `if`, so no "You must wear" spam).
- Advanced Theurgy: `ApplyRitualEffect` built `"Mystical"+name` / `"Swift"+name` (the items are `M<Name>`, `S<Name>`, `Stygian<Name>`; throwing weapons spell out `mystical`/`swift`/`stygian`) and compared the `Enchanted` CProp in lowercase against stored "Mystical"/"Swift"/"Stygian" (case-sensitive). New `RITUAL_TheurgyStage( item )` (first word of `Enchanted`, lowercased, so "Mystical Astral" counts as mystical and plain "Astral"/"Psychic" as unimproved) and `RITUAL_TheurgyNextName( item )` (strips the prefix from the itemdesc `Name`, tries `M`/`Mystical`, `S`/`Swift`, `Stygian`, returns the first that `GetObjtypeByName` resolves). `RITUAL_TheurgyGateInfo` and `RitualIsAlreadyMaxed` (131) use them; the latter now also refuses a weapon with no next form before anything is paid.
- `RitualHasHitscript`: a weapon has a proc only if `HitscriptNumber` > 0 or its hitscript isn't the default `mainhit` / `ctf_mainhit`. Every plain weapon carries `:combat:mainhit`, so Perilous and Racial Theurgy refused all weapons.
- Perilous Theurgy (`weaponArmor`, its only user): no longer accepts jewels; `OnHitScript` is read only from the armour piece that is hit (`hitscriptinc.inc`), so a jewel's Fury never fired. Its Fury stays at a flat `ChanceOfEffect` 10 (decided 2026-12-05).
- Create Focus: `CInt( GetObjProperty( item, "ManaLevel" ))`, so an empty crystal starts from 0 instead of storing 0.
- Purification: new `cursed` target case refuses items without a `Cursed` CProp.
- Speech: new `RITUAL_SpokeWords( spoken, words )` compares lowercased text; used by every chant loop in `rituals.inc` and by `demonstration.src`.
- Scroll spending: `scroll/use.src` no longer subtracts the scroll; it stores the scroll's serial in `#RitualScroll`, and `RITUAL_SpendScroll( mobile )` subtracts it when the chant begins (after the mana floor check, before the crystals are emptied). A scroll no longer in the backpack calls the ritual off. `RITUAL_ClearCasting` also erases `#RitualScroll`. Demonstration spends its scroll after the circle is drawn.
- Chant mistakes (`ProcessRitual`): every `return 0` in the chant loop (wrong words, too slow, hurt, wrong spot or facing, captor gone) now goes through `RITUAL_ChantFailed( mobile, item, gate_info, message )`: red text naming the reason, then `RITUAL_ResolveFailure` on the ritual's rung (1 fizzle, 2 backfire, 3 catastrophic). It used to be destroy + kill, silently, on every ritual.
- Disconnects: the `while( mobile.connected )` loops used to fall through, skipping the rest of the chant (or circle) and still rolling success. `DrawRitualCircle`, `ProcessRitual` (before the mana check, after each line, after the chant), `UndoRitualCircle` and Demonstration's chant now check `mobile.connected` and resolve through `RITUAL_ResolveDisconnect( mobile, item, rung )` (`RITUAL_UndoDisconnected` while closing; a practice circle just tears down).
- Bystanders (`captor/control.src`): the captor killed every other mobile under cmdlevel 4 within 6 tiles and destroyed itself, which collapsed the caster's ritual (item destroyed, caster killed).
- New `RITUAL_BETA_RULES` (`settings.inc`, currently 1; read through a local in `RITUAL_ResolveDisconnect` so the compiler keeps the live branch). Beta: a disconnect fizzles (`RITUAL_EndCircleSurvivingItem`, item returned); a bystander dies but the circle stays, and the caster's own pets (`mobile.master.serial == wizard.serial`) are spared. 0 (live): a disconnect fails on the rung; a bystander's death also destroys the captor (old behaviour). To be set to 0 before the server goes live.
- Mana Dissimal scroll: the review reported it missing; it was not. The key was written `Item 0X1FA3`, which the engine reads (`strtoul( .., 0 )`). Lowercased to `0x1FA3` for consistency only.
- `.ritualbag` (test level) rebuilt as the beta ritual kit: targets the receiver (robe and staff consecrated to them, not to the staff member), bag hue 2173 (the robe's), 4 crystals at 625 charges (`RITUAL_KIT_CRYSTAL_CHARGE`, 4 x 625 covers the 2,500 floor at 0 mana) plus 2 empty, every ritual scroll, every chant book (131-155, DrawCircle, UndoCircle). Synopsis regenerated.

Expected impact:
- Demonstration works without gear; Advanced, Perilous and Racial Theurgy, Create Focus and Purification behave as designed; easy rituals fizzle on mistakes; no ritual is skipped or ruined by a disconnect or a bystander.
- Still open by design: how players obtain scrolls other than Demonstration, the ritual robe and mana crystals, and mana floors (500-2,500) above a player's maximum mana (INT). Testers use `.ritualbag`.

### 4. Ritual checks and choices before the circle; closing-circle mistakes on the rung

Files involved:
- `pkg/opt/rituals/include/rituals.inc`
- `attunement.src`, `elementalWard.src`, `planardWard.src`, `vitalInfusion.src`, `perilousTheurgy.src`, `racialTheurgy.src`, `freeMovement.src`, `manaDimissal.src`, `manaFlux.src`, `venomBane.src`, `physicalWard.src`, `quickHealing.src`, `spellBouncing.src`, `spellWarding.src`, `venomMastery.src`, `protectiveAura.src` (all in `pkg/opt/rituals/rituals/`)

Notable functional changes:
- `PerformRitual( mobile, spell_id )` is now a wrapper over `RitualSelectItem( mobile, spell_id )` (equipment, circle space, target, `RitualIsAlreadyMaxed`, Magery gate; returns the item or 0 with `#Casting` cleared) and `RitualPerform( mobile, spell_id, item )` (recomputes `gate_info`, draws, chants, rolls). The 8 rituals with nothing to ask still call `PerformRitual`.
- The 16 scripts listed call `RitualSelectItem`, then their own `RitualPrecheck( mobile, item )`, then `RitualPerform`, then `ApplyRitualEffect`. A refused or cancelled precheck clears `#Casting` and costs nothing.
  - Choices: Attunement returns a struct `{serial, name}` from the owner target; Elemental Ward and Planard Ward return the protection property (the existing one if bound, else the YesNo choice); Vital Infusion returns "str"/"int"/"dex" after the skill-bonus clash and cap checks; Perilous Theurgy returns the element after the hitscript check. Their `ApplyRitualEffect( mobile, item, choice )` applies the answer.
  - Checks only: Free Movement, Mana Dissimal, Mana Flux, Venom Bane (other immunity + already has it), Physical Ward, Quick Healing (other immunity), Spell Bouncing, Spell Warding, Venom Mastery (other immunity + class level), Protective Aura (`ArBonus` cap 6, not covered by `RitualIsAlreadyMaxed`), Racial Theurgy (hitscript). Their `ApplyRitualEffect( mobile, item )` keeps the same checks as a safety net.
- `UndoRitualCircle( mobile, item, practice, rung := 3 )`: its 8 failure sites call `RITUAL_UndoFailed`, which tears down a practice circle and otherwise uses `RITUAL_ResolveFailure` on the rung. `ProcessRitual` passes `gate_info[3]`. They used to destroy the item and kill the caster on every ritual.

Expected impact:
- Nothing is paid for a ritual that was going to be refused, and no choice prompt can throw away a successful ritual.
- Closing-circle mistakes behave like chant mistakes.

### 5. Code-review fixes in the rituals

Files involved:
- `pkg/opt/rituals/scroll/use.src`
- `pkg/opt/rituals/include/rituals.inc`

Notable functional changes:
- Scroll reuse race: `#Casting` was written by the ritual script when it first ran, so two double-clicks a few ms apart passed `use.src`'s `GetProcess(#Casting)` check and started two rituals; the first one's cancelled target cleared `#RitualScroll` and the second ran without spending the scroll. `use.src` now sets `#Casting` to `script.pid` right after `Start_Script`, and `RITUAL_SpendScroll` refuses a player's ritual with no scroll on record (it used to treat that as nothing to spend).
- Missing north rune in `ProcessRitual`: returned 0, so `RitualPerform` called `DestroyDone( mobile, 1, item )`, destroying the item in the backpack and killing the caster before anything was paid. Now `RITUAL_EndCircleSurvivingItem( mobile, 0, 0 )` and -1.
- Item no longer the caster's: `ProcessRitual` force-moved the chosen item into the circle from wherever it was. It now checks the item is in `EnumerateItemsInContainer( mobile.backpack )` first and calls the ritual off with a message if not.

Expected impact:
- No free rituals from a double-click; a broken circle or a traded item calls the ritual off harmlessly.

### 6. Omega Mounts: dye mouseover shows Collected and live rarity; tier lists regenerated; `.fillwhistle`

Files involved:
- `pkg/opt/omegamounts/tooltip.src`, `include/omegamounts.inc`, `mountdye.src`, `textcmd/admin/omegamountadmin.src`, `mountdyes.cfg`
- `pkg/opt/omegamounts/textcmd/test/fillwhistle.src` (new), `config/command_synopses.cfg`
- `pkg/packethooks/megacliloc/itemdata.src`

Notable functional changes:
- The tooltip script now takes `{ item, viewer }` (`itemdata.src` passes `array{ xObject, who }`). A dye's mouseover adds "Collected" (green) or "Not collected" (yellow) from `OM_LoadHues( viewer.acctname )`, and its rarity line uses `OM_HueRarity( dye.color )` (the hue's current tier in `mountdyes.cfg`) instead of the bottle's own `DyeTier`.
- New `OM_RefreshDyeTooltips( who, hue )` bumps the revision of every same-hue dye in the backpack (recursive) so the client re-asks for the mouseover; called after a dye unlock (`mountdye.src`) and after `.omegamountadmin` adds or removes a hue.
- `mountdyes.cfg` re-exported by `_export_mountdye_tiers.py` from `dyerarity.1.txt`: 1,718 Common, 0 Rare, 1,281 Legendary, 1 left out (was 2,800 / 0 / 100 / 100). `OM_CreateRandomDye` weights tiers by list size, so a Random Mount Dye is Legendary about 43% of the time; confirmed as intended on 2026-12-05.
- `.fillwhistle` (test level): fills the caller's whistle record with random mount kinds in random drop-list hues (any hue 2-3000 if the lists are empty) up to `OM_MAX_MOUNTS`; existing mounts untouched, nothing unlocked on the account; logged to the staff command log.

Expected impact:
- Players see whether a dye's colour is already in their collection; old dyes show a re-tiered hue's new rarity.
- Known and left: each dye mouseover scans the tier lists and opens/unloads the collection datafile. The scans are engine-side and cheap; caching isn't possible because the tooltip runs as a fresh script each time, and storing the tier on the dye would undo the live rarity. Left by decision.

### 7. Vanity shop: Random Mount Dye packs; tokens taken first

Files involved:
- `pkg/opt/vanityshop/vanityshop.src`

Notable functional changes:
- `GetConfigItems`: `0x4000C6` (Random Mount Dye) listed at 1, 5 and 10. `ConfirmItemPurchase`: a create-script item bought in quantity runs its create script once per item (`Run_Script_To_Completion`) and destroys the ones already made if one fails; the temp-bag bundle path is now only for items without a create script.
- 2026-12-05 (review fix): tokens are subtracted right after the count check (checking `SubtractAmount`'s result), before anything is made. A shortfall refunds what was taken and stops. Each of the four creation failure paths calls the new `VanityRefundTokens( who, amount )` (backpack, else at the player's feet with a message). The old subtraction after creation, with no check that it completed, is gone.

Expected impact:
- Random Mount Dyes in 5 and 10 packs; a failed purchase never costs tokens, and dropping tokens mid-purchase can't make items free.

### 8. Arcomage: result on the final board; PvP seats show it; art panels re-measured

Files involved:
- `pkg/opt/arcomage/include/arcogump.inc`, `include/arcopvp.inc`, `match.src`, `pvpmatch.src`, `pvpseat.src`

Notable functional changes:
- Views carry a `result` (`ArcoNewResult( word, color, reason, lines )`); `ArcoSetResult` turns a view into the final board (no play, no Resign, not right-click closable). The classic board draws the result in the log area with an OK button; the art board draws it in the log strip over an alpha region with OK under it. `ArcoShowResultBoard` resends until OK (gives up after 5 closes without OK).
- Solo (`match.src`): `ArcoSoloEnd` attaches the final match and both sides to the outcome; the result shows VICTORY / DEFEAT / DRAW with the reason, gold won and the player's record. `ArcoResultGump` stays as the fallback.
- PvP: `ArcoPvpEnd` attaches the final state to every outcome; `ArcoPvpViewFor` split out of `ArcoPvpBoardFor`; `ArcoPvpSendResult` sends the board and the result to seats and watchers ("<NAME> WINS" for watchers).
- 2026-12-05 (review fix): `pvpseat.src` checked `GetProcess( controller_pid )` before handling the queued event, and the controller exits right after sending results, so seats usually quit without showing them. New `ArcoSeatFinalEvent( ev )` lets a waiting `result` or `quit` through when the controller is gone.
- Art board: side panels 13104/13105 redrawn at 334x394 (right panel moved to x 1322); numbers in two columns (x 140 and 283) via `ARCO_ART_NUM_COL_A/B`; ground line raised 596 -> 576 and each keep/wall number drawn under it on a dark strip (`ArcoArtKeepNumber`); a keep or wall at 0 draws nothing. The hand moved into `ArcoArtHand`.

Expected impact:
- Every game, solo or PvP, ends on the board with the result; watchers see it too.

### 9. Alchemy Machine animated art; Elven Alchemist's Table pieces usable

Files involved:
- `pkg/std/alchemy/itemdesc.cfg`, `pkg/items/deed/built/alchemyMachine.cfg`, `pkg/opt/alchemyplus/alchemymachine.src`
- `pkg/items/elvenFurniture/config/itemdesc.cfg`

Notable functional changes:
- The machine art is south 0x9D83 still / 0x9D84 animated, east 0x9D8E still / 0x9D8F animated. 0x9D84 had been defined as "East". Now 0x9D83 `MachineAlchemySouthStill`, 0x9D84 `MachineAlchemySouth`, new 0x9D8F `MachineAlchemyEast`, all on `:alchemyplus:alchemymachine`. The deed builds 0x9D84 (south) and 0x9D8F (east); 0x9D83 stays defined for machines already placed.
- Elven Alchemist's Table pieces 0x3077-0x307A (placed by the deed) get `Script :alchemy:alchemy_station_use`; they had none.

Expected impact:
- An animated machine in both facings; every table piece opens the Alchemy menu.

---

## Validation Notes

- Range: `git diff --numstat` and `git status --short` against `db8e83f` on 2026-12-05; `fillwhistle.src` untracked (67 lines). Sections 6-9 (other sessions, 2026-12-04) written from their diffs and the comments at the edit sites.
- Compiled by me on 2026-12-05 at the user's request: `scripts/ecompile.exe -b -f -r pkg/opt/rituals` (43 scripts, 0 errors, 2 warnings, both pre-existing unused `what` parameters in `chantbookcalib.src` and `ritualbooks.src`), then `scripts/ecompile.exe -b -A` (1,407 scripts, 0 errors, 290 warnings; none in files changed here). Recompiled the same way after the review fixes: same totals.
- `/code-review` run on 2026-12-05 over the whole working tree: 8 findings, all checked against the code. Fixed: the scroll reuse race, the Arcomage seat result, the missing north rune, the item no longer in the backpack, the vanity shop charge order, the `IsJewel` tooltip cost. Left by decision: Random Mount Dye odds (intended), the dye mouseover cost (see section 6).
- Engine behaviour checked in upstream polserver source: itemdesc keys parsed with `strtoul( .., 0 )` (`itemdesc.cpp`), case-insensitive `GetObjtypeByName`, case-sensitive string `==`.
- Not tested in game. `RITUAL_BETA_RULES` must be set to 0 before the server goes live.
