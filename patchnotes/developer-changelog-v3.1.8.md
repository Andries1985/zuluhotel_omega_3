# Developer Changelog - v3.1.8

Range: `73c83d9`..`284c714` plus the patch-notes commit (Patch-3.1.8; `73c83d9` = the v3.1.7 merge). Covers all of 3.1.8: `ecaa05b`, `64da6df` and `284c714`.
Branch: Patch-3.1.8
Date: 2026-12-09

---

## Scope Summary

- Total files changed: 107 (16 added, 91 modified, 0 deleted, 0 renamed), the four patch-note documents included.
- Net textual delta (code, config and docs, before the patch notes): +57,367 / -28,432 (`git diff --shortstat 73c83d9 284c714`). No binaries changed.
- Largest shifts:
  - `config/npcdesc.cfg` (+36,950 / -27,183) - karma/fame fields on every template, the Ratkin and Elementals sections rebuilt, 28 retyped templates moved, 15 elemental templates and ratman4-11 deleted
  - `pkg/systems/crafting/previewart.cfg` (+8,124, new) - generated crafting preview art bounds
  - `pkg/systems/combat/config/itemdesc.cfg` (+2,322 / -11) - Ratkin (0x38800-0x38827) and Elemental (0x38828-0x3885C) NPC weapons
  - `config/nlootgroup.cfg` (+1,962 / -25) - Ratkin loot groups 400-447 + pools, Elemental groups 1500-1574
  - `pkg/std/snooping/stealme.cfg` (+1,490 / -420) - Ratkin and Elemental snoop packs
  - `pkg/systems/combat/config/swingactions.cfg` (+931, new) and `config/animxlate.cfg` (+686) - per-body swing actions
- Non-merge commits in range:
  - `ecaa05b` Patch 3.1.8: NPC combat rework, bard NPCs, karma/fame port, ratkin support
  - `64da6df` Preview in crafting menu
  - `284c714` Patch 3.1.8: Ratkin and Elementals reworks, NPC stat damage, combat test log, swing actions, karma/fame curve
  - the patch-notes commit (this file, patch notes, launcher notes)

---

## Complete File Inventory (Exhaustive)

Legend: `A` added, `M` modified.

| Status | File |
|---|---|
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/animxlate.cfg` |
| M | `config/command_synopses.cfg` |
| M | `config/corpses.cfg` |
| M | `config/equip.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/npcdesc.cfg` |
| A | `patchnotes/developer-changelog-v3.1.8.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| A | `patchnotes/patch-v3.1.8.md` |
| A | `pkg/opt/alryc/textcmd/test/bodycolors.src` |
| A | `pkg/opt/alryc/textcmd/test/combatlog.src` |
| A | `pkg/opt/alryc/textcmd/test/createnpcf.src` |
| A | `pkg/opt/alryc/textcmd/test/testarena.src` |
| A | `pkg/opt/alryc/textcmd/test/testprotroll.src` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/opt/areaspawner/include/areaspawnergump.inc` |
| M | `pkg/opt/champspawns/config/spawns.cfg` |
| M | `pkg/opt/holybook/summonguardian.src` |
| M | `pkg/opt/karmafame/karmafame.inc` |
| M | `pkg/opt/lootlottery/include/lootlottery.inc` |
| M | `pkg/opt/quests/ai/sutek.src` |
| A | `pkg/opt/songbook/config/npcsongs.cfg` |
| M | `pkg/opt/songbook/frightai.src` |
| M | `pkg/opt/songbook/songofair.src` |
| M | `pkg/opt/songbook/songofcloaking.src` |
| M | `pkg/opt/songbook/songofdefense.src` |
| M | `pkg/opt/songbook/songofdismissal.src` |
| M | `pkg/opt/songbook/songofearth.src` |
| M | `pkg/opt/songbook/songoffire.src` |
| M | `pkg/opt/songbook/songoffright.src` |
| M | `pkg/opt/songbook/songofglory.src` |
| M | `pkg/opt/songbook/songofhaste.src` |
| M | `pkg/opt/songbook/songoflife.src` |
| M | `pkg/opt/songbook/songoflight.src` |
| M | `pkg/opt/songbook/songofremedy.src` |
| M | `pkg/opt/songbook/songofsalvation.src` |
| M | `pkg/opt/songbook/songofsirens.src` |
| M | `pkg/opt/songbook/songofwater.src` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/opt/spawnpoint/include/customnpc.inc` |
| M | `pkg/opt/spawnpoint/textcmd/admin/newmobedit.src` |
| M | `pkg/packethooks/megacliloc/mobiledata.src` |
| M | `pkg/std/blacksmithy/blacksmithgump.inc` |
| M | `pkg/std/healing/healing.src` |
| M | `pkg/std/snooping/stealitems.cfg` |
| M | `pkg/std/snooping/stealme.cfg` |
| M | `pkg/std/spells/paralyze.src` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/settings.cfg` |
| A | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/combat/paralyzehit.src` |
| M | `pkg/systems/combat/paralyzeonhit.src` |
| M | `pkg/systems/combat/spellonhit.src` |
| M | `pkg/systems/combat/spellstrikescript.src` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| A | `pkg/systems/crafting/previewart.cfg` |
| A | `pythonscripts/_gen_craft_preview_art_cfg.py` |
| A | `scripts/ai/alchemistkillpcs.src` |
| M | `scripts/ai/animaltrainer.src` |
| M | `scripts/ai/archerkillpcs.src` |
| M | `scripts/ai/bardkillpcs.src` |
| M | `scripts/ai/bardok.src` |
| M | `scripts/ai/chaosmultikillpcs.src` |
| M | `scripts/ai/chaosspellkillpcs.src` |
| A | `scripts/ai/combat/bardcombatevent.inc` |
| M | `scripts/ai/combat/chaosfight.inc` |
| M | `scripts/ai/combat/dgangercombatevent.inc` |
| M | `scripts/ai/combat/doppelcombatevent.inc` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/combat/healercombatevent.inc` |
| M | `scripts/ai/combat/spellcombatevent.inc` |
| M | `scripts/ai/formationleader.src` |
| M | `scripts/ai/goodcaster.src` |
| M | `scripts/ai/main/npcinfo.inc` |
| M | `scripts/ai/main/setup.inc` |
| M | `scripts/ai/newbiemultikillpcs.src` |
| M | `scripts/ai/rikktor.src` |
| M | `scripts/ai/setup/animalsetup.inc` |
| M | `scripts/ai/setup/archersetup.inc` |
| M | `scripts/ai/setup/killpcssetup.inc` |
| M | `scripts/ai/setup/modsetup.inc` |
| M | `scripts/ai/setup/setup.inc` |
| M | `scripts/ai/setup/spellsetup.inc` |
| M | `scripts/ai/soulwhisperer.src` |
| M | `scripts/ai/spellkillpcs.src` |
| M | `scripts/ai/sum.src` |
| M | `scripts/ai/tamed.src` |
| M | `scripts/include/bard.inc` |
| A | `scripts/include/combatlog.inc` |
| M | `scripts/include/damages.inc` |
| M | `scripts/include/dismount.inc` |
| M | `scripts/include/npccast.inc` |
| A | `scripts/include/npcrollprops.inc` |
| A | `scripts/include/npcspawncolor.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/spelldata.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/misc/chrdeath.src` |
| M | `scripts/misc/death.src` |
| M | `scripts/misc/rise.src` |

---

## Detailed Changes By Theme

### 1. Crafting detail gump: item preview panel

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`

Notable functional changes:
- `CraftMenu_ShowDetailGump`: gump widened 530 -> 670. Title bar and bottom button panel widened to 650; the text panel (10..520) is unchanged; new panel at 525,37 (135x280) with a centred "PREVIEW" header. Alpha region and centred title follow the new width. No button or text moved.
- New `CraftMenu_GetPreviewArt( element, objtype )`, called once per gump session: the crafted objtype is `ResultObjtype` when set, else the recipe key. Graphic = `GetItemDescriptor( made ).Graphic`, else `made` itself when <= 0xFFFF; returns 0 (no picture) when neither resolves. Base hue = the recipe's `Color` if set, else the itemdesc `Color`. Returns `{ graphic, made, hue, x, y }`.
- Placement: looks the graphic up in `:crafting:previewart` and centres the visible pixels on 592,186 (`CRAFTMENU_PREVIEW_CX/CY`): `x = CX - X - W/2`, `y = CY - Y - H/2`. A graphic with no entry is drawn at 540,70 (`CRAFTMENU_PREVIEW_DEFAULT_X/Y`).
- Drawn with `GFTilePic` (TilePicHue). Item hues need no -1 shift there, unlike GumpPicHued.
- Recipe schema comment gains an optional `Color` field (preview hue override). No recipe sets it today.

Expected impact:
- Every craft on the shared menu (carpentry, blacksmithy, bowcraft, tailoring, tinkering, alchemy, Alchemy Plus, crafterboost refinement) shows the crafted item on its recipe page. Tile art can't be scaled, so it draws at its normal size; the largest crafted art (85 px wide, 188 px tall) fits the panel.

### 2. Preview hue follows the picked material

Files involved:
- `pkg/systems/crafting/include/craftmenu.inc`

Notable functional changes:
- New `CraftMenu_PreviewMaterialHue( skill_id, element, made, slot1Request, slot2Request )`, evaluated on every redraw so a Pick changes the picture immediately. A return of 0 keeps the base hue from `CraftMenu_GetPreviewArt`. It mirrors each craft's make code:
  - Carpentry (`carpentry.src` `result_color`): slot 2 gold ingot -> `CRAFTMENU_GOLD_HUE` (0x0033, = `GOLD_COLOR`); slot 2 coloured -> its colour; else slot 1's colour.
  - Tinkering (`ApplyMaterialProperties` on `namingResource`): slot 2 when the recipe has `Material2Type`, else slot 1; gold ingot in either -> gold.
  - Bowcraft (`CraftLogRecipe` `logs_color`): `MaterialType` Log only. An uncoloured log on a recipe with a second slot uses the reagent fallback (0x6050 -> 2733, 0xb201 -> 1152, 0x1403 -> 1078). Ammo returns 0.
  - Blacksmithy (`ApplyMaterialProperties`): `Category` Smelting returns 0 (the ingot keeps its own hue); gold ingot -> gold; else slot 1's colour. Crafterboost refinement passes `SKILLID_BLACKSMITHY` and lands here too.
  - Tailoring: slot 1's colour.
  - Alchemy and anything else: 0.

Expected impact:
- The picture's colour matches the item the chosen materials make.
- Known and left: crafterboost refinement does not tint for gold ingots (`refinement_gump.src` uses the ingot's own colour, 0), but the Blacksmithy rule previews gold.

### 3. Generated art-bounds table and its generator

Files involved:
- `pythonscripts/_gen_craft_preview_art_cfg.py` (new)
- `pkg/systems/crafting/previewart.cfg` (new, generated)
- `.claude/skills/escript-gotchas/SKILL.md`, `.claude/subagent-briefing.md`

Notable functional changes:
- A TilePic draws the whole art bitmap from its top-left corner, and crafted art has empty padding (mostly at the bottom), so centring needs each graphic's visible-pixel box. The server can't read art, so the generator builds `PreviewArt 0x<graphic> { X Y W H }` blocks.
- Reads the client's `artLegacyMUL.uop` (default `D:\Zuluhotel2\Zuluhotel Omega\`, overridable as the first argument), not the server's `mul/` copy, which is older. UOP index parsed directly; entries found by the lookup3 `hashlittle2` of `build/artlegacymul/%08d.tga` (0x4000 + graphic); zlib entries handled. Bounds come from the RLE row runs.
- Graphics come from the recipe blocks (blocks with a `Category`) of the 8 cfgs in `RECIPE_CFGS`, resolved the same way as `CraftMenu_GetPreviewArt` (ResultObjtype, then the itemdesc `Graphic` from every `itemdesc.cfg`, then the objtype itself).
- Run once on 2026-12-09: 1,015 entries, no graphic without art. Output is CRLF.
- Gotchas skill (new craftable checklist) and subagent briefing: re-run the generator after adding a recipe; never hand-edit `previewart.cfg`.

Expected impact:
- No player-visible effect on its own; it centres the preview. A recipe added without a re-run still shows its picture, at the fixed top-left spot.

### 4. NPC combat core (ecaa05b)

Files involved:
- `pkg/systems/combat/hooks/omegaattack.inc`, `pkg/systems/combat/include/hitscriptinc.inc`, `pkg/systems/combat/config/settings.cfg`
- `scripts/include/damages.inc`, `scripts/include/npccast.inc`, `scripts/include/starteqp.inc`, `scripts/include/spelldata.inc`
- `scripts/ai/combat/spellcombatevent.inc`, `scripts/ai/combat/healercombatevent.inc`, `scripts/ai/combat/fight.inc`, `scripts/ai/combat/chaosfight.inc`, `scripts/ai/main/setup.inc`, `scripts/ai/setup/setup.inc`, `scripts/ai/setup/spellsetup.inc` and the caster AIs (`spellkillpcs`, `chaosspellkillpcs`, `goodcaster`, `bardok`, `chaosmultikillpcs`, `newbiemultikillpcs`, `rikktor`, `formationleader`, `sum`)
- `pkg/systems/combat/spellonhit.src`, `pkg/systems/combat/spellstrikescript.src`, `pkg/std/blacksmithy/blacksmithgump.inc`
- `pkg/opt/lootlottery/include/lootlottery.inc`, `pkg/opt/spawnpoint/include/customnpc.inc`, `pkg/opt/spawnpoint/textcmd/admin/newmobedit.src`, `pkg/packethooks/megacliloc/mobiledata.src`

Notable functional changes:
- Hit chance (omegaattack.inc): the Mage/Bard class-skill rule now applies to players only; NPCs with `CProp IsMage` / `IsBard` use their weapon skill (IsMage bosses were stuck at the 10% floor; ZH2.5 373d236).
- New opt-in `CProp StatDamage i1`: `NpcStatDamageMultiplier(who, "melee"|"ranged"|"spell")` in damages.inc; melee x(1+STR x StrMelee)(1+DEX x DexMelee), archery x(1+DEX x DexRanged), spells x(1+INT x IntSpell). Constants in combat `settings.cfg` Elem `NpcStatDamage` (0.0005 / 0.0002 / 0.0005 / 0.0005). Called from the hitscriptinc.inc NPC branches and CalcSpellDamage.
- `cast_pct` / `num_casts` wired in npccast.inc + spellcombatevent.inc: one check every 2 s, `#CastsThisFight` counted per fight and cleared in `post_combat()`; `spell reflect` only casts when listed; `CasterKeepsDistance()` keeps a caster back while it has casts left.
- Bone armour: blacksmithgump.inc set `OnHitScript "Undead"` and `ProtectedType ":combat:raceresistonhit"` swapped; fixed.
- Thief gate in spellonhit.src / spellstrikescript.src matches the hit pipeline (Mage/Bard players only, NPCs never gated).
- `MagicItemLevel` / `MagicItemChance` accept ranges (`50-60`), lists and dice, rolled per kill (starteqp.inc, lootlottery.inc, spawnpoint editors, megacliloc mobile data).

Expected impact:
- Casters cast at a steady rate; NPC stat damage is available per template; fixed bone armour zone hits.

### 5. Bard NPCs (ecaa05b)

Files involved:
- `scripts/ai/bardkillpcs.src` (rewritten), `scripts/ai/combat/bardcombatevent.inc` (new), `scripts/include/bard.inc`, `pkg/opt/songbook/config/npcsongs.cfg` (new), 15 song scripts in `pkg/opt/songbook/`, `pkg/opt/songbook/frightai.src`

Notable functional changes:
- Song timer with `song_pct` / `song_delay` / `num_songs`; priority picks via NpcSmartBoost / NpcSmartAoE; stamina costs 10/15/20 by song tier with a 10-point reserve; hover 2-3 tiles; rally (Provocation) and dazzle (Peacemaking drops the target's war mode).
- NPC song power from Musicianship on a steep curve (`npcsongs.cfg` Elem NpcSongs: Exponent 2.5, Max values, MusicianshipPerLevel 30, BuffDuration 300); `GetNpcBardLevel` has no floor; NPC buffs last 5 minutes.
- Sirens duration and the fright AI loop fixed; a bard with nothing worth singing fights instead of hovering.

Expected impact:
- NPC bards buff, heal and rally their allies and can calm players.

### 6. AI: archers, alchemist, anger sounds (ecaa05b)

Files involved:
- `scripts/ai/archerkillpcs.src`, `scripts/ai/alchemistkillpcs.src` (new), `scripts/ai/main/npcinfo.inc`, `scripts/ai/tamed.src`, `scripts/ai/animaltrainer.src`

Notable functional changes:
- `HasBow()` accepts any equipped Archery weapon; ammo = the bow's itemdesc `ProjectileType`; `NonConsumingProjectile` needs none; stowed weapons recorded in `#StowedWeapons` / `#StowedAt` and `RedrawBow()` re-equips the bow 2 s after the target leaves melee range.
- New `alchemistkillpcs`: throws explosion potions while kiting, then fights with its own weapon.
- `PlayAngerSound` (npcinfo.inc) from `Fight()` with the template `AngerSound`; flee counter reset.

Expected impact:
- Kiting archers, a potion-throwing NPC type, anger cries.

### 7. Karma and fame (ecaa05b + 284c714)

Files involved:
- `pkg/opt/karmafame/karmafame.inc`, `scripts/ai/setup/modsetup.inc`, `config/npcdesc.cfg` (every template), `pkg/opt/areaspawner/include/areaspawner.inc`

Notable functional changes:
- ZH2.5 template karma/fame port: `NpcTemplateKarmaFame(tmpl)` reads `alignment` / `Karma` / `Fame` / `KarmaLoss` / `FameLoss` (a `:pkg:name` template is looked up as `name`); modsetup.inc copies them to the Karma/Fame CProps on every AI start.
- 284c714: every template's Karma/Fame from its MagicItemLevel by the curve 500/900/1300/2000/3000/4250/6000/8000/11000/15000; slow zone `KF_SLOW_ZONE := 8000`: an NPC kill that would raise karma (or fame) at 8000+ pays 1 point (delta 50, AwardKarma divides by 50). Positive karma only, on purpose; losses are never slowed (comment added after review).

Expected impact:
- Kill rewards follow monster strength; the top of the karma/fame range is a long climb.

### 8. Omega Mounts and loot cleanup (ecaa05b)

Files involved:
- `scripts/ai/tamed.src`, `scripts/include/dismount.inc`, `config/npcdesc.cfg`, `config/nlootgroup.cfg`

Notable functional changes:
- `DonatorMount` CProp renamed `OmegaMount` (tamed.src moves an old flag over once); Omega Mounts refuse the stable; donatorhorse / donatorostard templates removed.
- Junk pool: 16 dead item names fixed, 30 everyday items added.

Expected impact:
- Renamed mounts, no stabling; junk loot always creates an item.

### 9. Ratkin rework (284c714; randname and LootOnRisen in ecaa05b)

Files involved:
- `config/npcdesc.cfg` (Slayer Type sRatkin, 9 categories), `config/equip.cfg` (Ratkin section), `pkg/systems/combat/config/itemdesc.cfg` (RATKIN NPC WEAPONS 0x38800-0x38826 + RatKingShroud 0x38827), `config/nlootgroup.cfg` (groups 400-447, Circle1-4Scrolls, Instruments, Circle25-27Songs, RatkinJunk/RatkinJunk2), `pkg/opt/spawnpoint/config/groups.cfg` (400-408), `pkg/opt/areaspawner/config/areagroups.cfg` (400-408), `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/std/snooping/stealitems.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `scripts/include/randname.inc`, `scripts/misc/death.src`, `scripts/misc/rise.src`

Notable functional changes:
- Ratkin designer output: regular rungs 1-3 (fighters, archers, mage, bards), elder rungs (stats/armour/karma doubled, silver), lesser bosses, bosses (hornedrat, kappa -> kapparat), super boss theratking rising into hornedratascended; ratman4-11 deleted, ratman_lord -> ratmanlord everywhere; `CProp StatDamage i1` on the designed rats.
- `CProp LootOnRisen`: death.src gives the first corpse noloot and destroys its gear; rise.src leaves the risen NPC lootable so it rolls its own group.
- randname.inc: bodies 274/275/288/1282/1310/1827 take `<random>`; `PreservePrefix` keeps text before `<random>`.
- Snooping: elder snoop/steal/provoke/peacemake/entice 40/60/80, lesser bosses 90; 49 ratkin packs; 7 alias pools in stealitems.cfg (gems, reagents, platemailarmor, clothes, weapon, ores1, tools) so no pack line points at a missing pool.

Expected impact:
- A full rat ladder; the Rat King and Kappa pay out only from their risen form.

### 10. Combat test log (.combatlog)

Files involved:
- `scripts/include/combatlog.inc` (new), `pkg/opt/alryc/textcmd/test/combatlog.src` (new)
- Hooks: `pkg/systems/combat/include/hitscriptinc.inc`, `scripts/include/damages.inc`, `scripts/include/npccast.inc`, `scripts/ai/combat/bardcombatevent.inc`, `pkg/std/healing/healing.src`, `pkg/opt/songbook/songoflife.src`, `pkg/std/spells/paralyze.src`, `pkg/systems/combat/paralyzehit.src`, `pkg/systems/combat/paralyzeonhit.src`, `scripts/misc/death.src`, `scripts/misc/chrdeath.src`
- `pkg/opt/areaspawner/include/areaspawnergump.inc` (local `realms` -> `realm_list`, it clashed with polsys.em `Realms()` once damages.inc pulled polsys in)

Notable functional changes:
- `CLogOn()` gates CLOG lines (console + log/pol.log) for fights with a player: SWING, MELEE (base, shield, AR absorb, raw), DMG, CAST, HEAL, EFFECT (paralyze, with "already paralyzed" notes using `CanMod(x, "p")`), DEATH, PC snapshot.
- healing.src: `CheckSkill` result held in `heal_ok` so the heal can be logged once.
- Review fix: the switch is the non-saved global `#CombatLog`, so a restart turns it off.

Expected impact:
- Staff test tool; no direct gameplay change.

### 11. Swing animations per body, hunger and cast rate

Files involved:
- `pkg/systems/combat/config/swingactions.cfg` (new), `pkg/systems/combat/hooks/omegaattack.inc`, `config/animxlate.cfg`, `scripts/ai/main/setup.inc`, `scripts/ai/setup/setup.inc`, `scripts/ai/setup/spellsetup.inc`

Notable functional changes:
- `OmegaSwingAction(attacker, anim)`: a random attack per swing from actions 4-6 (Monster) or 5-6 (Animal/Sea) per animxlate.cfg; a body listed in swingactions.cfg (`SwingBody <graphic>` with `Action` lines, built from the client anim files) only picks those; table cached in `g_swing_body_actions`. animxlate.cfg Monster/Animal/Sea lists extended (+686 lines), 284c714 adds 0x2c1, 0x2d0, 0x33d, 0x340, 0x599 and SwingBody 705/720/829/832/1433.
- Hunger hit chance: no penalty at hunger 0-5, 5% per level above (famished 15 = -50%).
- Default `cast_pct` 50 (the old fixed rate) for templates without one.

Expected impact:
- No more empty swing animations; mild hunger is free.

### 12. Spawn hues (colorlist) and rise handling

Files involved:
- `scripts/include/npcspawncolor.inc` (new), `scripts/ai/setup/setup.inc`, `spellsetup.inc`, `killpcssetup.inc`, `archersetup.inc`, `animalsetup.inc`, `config/npcdesc.cfg` (header), `scripts/misc/rise.src`, `scripts/include/damages.inc`

Notable functional changes:
- `ApplySpawnHue(mob, npcelem)`: new template key `colorlist` (one hue from the list) beats `colorrange`; colorrange can now roll its top value; truecolor is set with the colour.
- `CProp RiseLeavesLoot` (Tainted shrines): rise.src leaves the corpse and its loot in place instead of moving them into the risen Lord.
- `CProp SlainOnlyBy <DMGID mask>`: in `ApplyTheDamage` a lethal blow whose `attack_type` has none of the mask's bits leaves the NPC at 1 HP; `SlainOnlyByHint()` prints "*It clings on... only X can end it*" at most every 10 s (`#SlainHint`), with a generic text for masks outside the six elements (review fix). `.kill` (mobile.kill()) is unaffected. Header doc line in npcdesc.cfg.

Expected impact:
- Bosses spawn in varied hues; Tainted shrines need their opposing element and keep their loot.

### 13. Elementals rework (Elementals designer)

Files involved:
- `config/npcdesc.cfg`, `config/equip.cfg`, `config/nlootgroup.cfg`, `config/corpses.cfg`, `config/animxlate.cfg`, `pkg/systems/combat/config/itemdesc.cfg`, `pkg/systems/combat/config/swingactions.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`, `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/std/snooping/stealme.cfg`, `pkg/std/treasuremap/guardians.cfg`, `pkg/opt/champspawns/config/spawns.cfg`
- `pkg/opt/holybook/summonguardian.src`, `scripts/ai/sum.src`, `pkg/opt/quests/ai/sutek.src`, `scripts/ai/soulwhisperer.src`

Notable functional changes:
- npcdesc Slayer Type sElemental rebuilt in 14 categories (rungs 1-3, Ancient Lords, harder low/medium/high, tier 8 lesser bosses, bosses, super bosses, Lights, Shades, Shadows, summon-only); the Uncategorized "Elementals" sub-section removed. 15 templates deleted: bloodelemental, shadowelemental, shadowelemental2, hyperion, buran, stomp, stamp, behemoth, terramental, fireelemental2, waterelemental2, airelemental2, acid_elemental, blood_elemental2, agapite_elemental. crystal_elemental2 renamed crystalelemental2. 28 retyped templates moved: 19 golems + bladespirit, twistedanimation, magusbane, magehunter into Animated (new "Golems" category), darkrider + vortexsorcerer into Human, babyblue into Giantkin, quagmire + quagmires into Plant Boss's. Shrines rewritten in place; new evilstygianshrine, evilholyshrine. New split templates holywispsummon, infernalwispsummon, umbralflickerminion, phoenixreborn, emberphoenixreborn.
- Stats: STR/DEX/INT ladders (+-10%, wisps +-20%) with `CProp StatDamage i1` on 68 cards; DEX set per card for a swing time per rung (2.4 s rung 1 -> 1.3 s supers, casters x1.2, fast cards x0.8); weapon dice re-tuned to a melee damage curve 5/12/22/26/34/44/55/70/90/115 a second (casters 60%). Protections as dice strings rolled per spawn (section 14). HP, mana, stamina as designed; bosses/supers HP ordered (bedrock and worldpillar highest).
- 53 new NPC weapons 0x38828-0x3885C (ELEMENTAL NPC WEAPONS section after RatKingShroud): element hit sounds, `<element>FuryScript` with `ChanceOfEffect` 35/45 on bosses/supers, `spellstrikescript` procs (`HitWithSpell` 57 Earthquake on AncientEarthMace 15%, 83 Shifting Earth on Bedrock/World-Pillar 35/45%), `poisonhit` with `Poisonlvl` on the poison ladder; evil shrines get their own weapons 0x38855-0x3885C (their old sets balron1/behemoth/poisonelemental are shared by 20+ NPCs). Radiantwispweapon 0x77dc Damage edited in place.
- Gear: Elemental section in equip.cfg (casters Armor5/7/10/15, melee Armor20/30/40/50 on the harder rungs); the orphaned bloodelemental set removed.
- Loot: own loot group per card in 1500-1574 (section at the end of nlootgroup.cfg); phoenix/emberphoenix use LootOnRisen (loot on the reborn); shadow groups' `NormalWeapon` typo fixed to `NormalWeapons`; deleted names stripped from loot-group comments.
- Spawns: spawnpoint groups 34/35/36/77 switched off, 1500-1512 added after group 36; area groups 1500-1512 replace the old Elemental block; deleted templates purged from every spawnpoint group (also the non-elemental ones), retyped cards added to their new area groups (1100/1101/1102, 202, 1400, 504; bladespirit and vortexsorcerer none).
- Snoop packs (Elementals section at the end of stealme.cfg) from the card notes; old elemental and deleted packs removed. Carving (section at the end of corpses.cfg): earth ore ladders, boss/super element reagents, super rare gems + New Zulu ore; vortex1, efreet, snowelemental, iceelemental, shimmeringeffusion and snowelementallord stay `nocorpse` with no carving; emberphoenix keeps its corpse (rise needs it) but is not carvable.
- Treasure-map guardians: stamp -> wardenofoldskies, stomp -> bedrock, behemoth -> unquenched, terramental -> magmalord, hyperion/buran -> worldpillar (Group 6 duplicate dropped, renumbered to num 25), bloodelemental -> primordialpoisonelemental. Champion spawn 3: bloodelemental removed (the golems stay in level 2 for now: removing them empties the level).
- Scripts: summonguardian.src summons holywispsummon (players and NPCs whose template alignment is good, `:pkg:` prefix stripped by `IsGoodNpcTemplate`) or infernalwispsummon; sum.src calls umbralflickerminion; sutek.src / soulwhisperer.src titan pools replace hyperion + buran with worldpillar.

Expected impact:
- See the patch notes: a five-element ladder from rung 1 to super boss with its own loot, sounds, snoop packs and carving.

### 14. Setup roll for dice-string protections

Files involved:
- `scripts/include/npcrollprops.inc` (new), `scripts/ai/setup/modsetup.inc`, `pkg/opt/alryc/textcmd/test/testprotroll.src` (new), `config/command_synopses.cfg`

Notable functional changes:
- `RollTemplateCProps(mob)` on every AI start: each of Fire/Water/Air/Earth/Necro/Holy/PhysicalProtection, PermPoisonImmunity and Permmr that still holds a string (template `s1d21+99`) becomes `RandomDiceStr` of it; an integer is never rolled again, so it rolls once per NPC.
- `.testprotroll`: spawns a frozen NPC of every template with a dice-string protection, waits 5 s, checks every value is an integer inside its dice range, removes them; `keep` / `check` / `clear` for a restart test (GProp `ProtRollTestNPCs`, CProp `ProtRollTest`).

Expected impact:
- Elemental resistances vary per spawn.

### 15. Caster self-heal by max HP

Files involved:
- `scripts/ai/combat/spellcombatevent.inc`, `healercombatevent.inc`, `dgangercombatevent.inc`, `doppelcombatevent.inc`

Notable functional changes:
- Greater Heal on itself at `GetHP(me) < GetMaxHP(me)/2` instead of `GetStrength(me)/2` (6 sites); doppelganger shape change at `GetMaxHP(me)/5` and refill to `GetMaxHP(me)`.

Expected impact:
- Same as before for templates whose STR equals their HP; NPCs with STR below their HP heal at half health instead of near death.

### 16. Staff test commands

Files involved:
- `pkg/opt/alryc/textcmd/test/createnpcf.src`, `testarena.src`, `bodycolors.src` (new), `config/command_synopses.cfg`

Notable functional changes:
- `.createnpcf <template>` spawns a frozen NPC; `.testarena` builds a fenced test pen with its own area spawner (`.testarena remove`); `.bodycolors` previews a hue range on a body.

Expected impact:
- Staff tools only.

---

## Validation Notes

- Range: `git diff --name-status 73c83d9 284c714`, `git diff --shortstat` and `--numstat` on 2026-12-09, plus `git show --stat` per commit; the four patch-note documents are added in the patch-notes commit.
- Compiled on 2026-12-09 at the user's request: full `scripts\ecompile.exe -b`: 0 errors, 26 warnings (all older unused-variable warnings in versebook, bulkorders and similar). The changed scripts force-compiled one by one: 0 errors; their only warnings come from older include code (unused `opponent` / `msg` parameters).
- Elemental configs written by a run-once generator from the Elementals designer state (saved design v9 + page migrations); every template, gear set, loot group, spawn member, snoop pack and corpse entry cross-checked to resolve. Remaining dangling references (polar, efreeti, sphoenix and a few others) predate this patch.
- Not tested in game. Open: the champion spawn level 2 golems, the titan bodies 1427/1431/1432 swing actions (await an in-game `.action` test), the missing `taintedanimation` / `golem` equip sets (older).
