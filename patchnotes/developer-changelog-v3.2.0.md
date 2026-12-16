# Developer Changelog - v3.2.0

Range: `84ec44e`..the final 3.2.0 commit on Patch-3.2.0 (`84ec44e` = the v3.1.9 merge, PR #130). Covers `9f35a3f` (code, committed on Patch-3.1.9 and merged into develop as PR #131, `829fd77`), the patch-notes commit that starts Patch-3.2.0 (`655d6cd`, these four documents), the interior decorator / RotateTo commit (`988d1b8`), the house sign / decorating panel commit (`211391f`), the gazers commit (`8f3f11c`: the spell and skill fixes found while updating the class test sheets, the gazers rework and the fixes from its code review), the commit `40d3ac3` and the ones after it: the custom and static house repairs, the Broodkin, the monster test bed, the live clothing, the character import, the container rate / crafting menu fixes, the Anniversary Painting, the wrong-map fixes, and the NPC vendor stock.
Branch: Patch-3.2.0
Date: 2026-12-12

---

## Scope Summary

- Total files changed: 252 (70 added, 182 modified, 0 deleted, 0 renamed), the four patch-note documents included.
  - Code commit `9f35a3f`: 1 file, +2 / -1 (`git show --shortstat 9f35a3f`).
  - Interior decorator / RotateTo commit `988d1b8`: 11 code and config files, +432 / -1084, plus the four notes documents.
  - House sign / decorating panel commit `211391f`: 9 code and config files (3 added), +359 / -682, plus the four notes documents.
  - Spell and skill fixes, gazers rework and review fixes: 57 script and config files (3 added), +2499 / -621, plus the four notes documents.
  - Container rate and crafting menu fixes: 4 script and config files, +63 / -11.
  - Crafting menu speed: 2 script files, +133 / -99.
  - Anniversary Painting: 5 new files, plus `rewards.cfg` and the deed `itemdesc.cfg`.
  - Ratkin and Elementals defence profiles: 2 config files, +946 / -563.
  - Slayer armour change and Bane ores: 5 script and config files, +52 / -2.
  - Broodkin abilities, envoys, quests and standing: 38 files (20 added).
  - Live clothing and dragon armour: 10 files (3 added).
  - Character import script: 1 new file.
  - Broodkin rework, part one: 36 script and config files (4 added). The configs were written by a script from the Broodkin designer.
- Largest shifts:
  - `config/npcdesc.cfg` (+935 / -484) - defence values of 113 Ratkin and Elementals templates, own-element rule on 8 gazers
  - `config/npcdesc.cfg` (+883 / -384) - the `sBeholder` section rebuilt: 14 gazer templates
  - `pkg/systems/combat/config/itemdesc.cfg` (+271 / -2) - 13 gazer weapons, `GazerWeapon` rebalanced
  - `config/nlootgroup.cfg` (+189 / -0) and `pkg/std/snooping/stealme.cfg` (+169 / -57) - own loot and snoop pack per gazer
  - `scripts/include/gazereyes.inc` (+105, new), `scripts/include/gazergaze.inc` (+97, new), `scripts/ai/combat/npcabilities.inc` (+96) - the gazer abilities
  - `pkg/items/containers/commands/player/flip.src` (+20 / -908) - the hardcoded graphic table is replaced by the itemdesc `RotateTo` lookup
  - `pkg/std/decorations/itemdesc.cfg` (+201 / -1) - `RotateTo` on 7 blocks, 26 new blocks for unlisted facings (the -1 is the old last line, which had no newline)
  - `pkg/multis/staticHousing/commands/player/decorate.src` (+8 / -445) - the static-only panel is replaced by the shared decorating panel
  - `pkg/items/interiordecoratortool/decoratorpanel.inc` (+285, new) - the shared decorating panel with all the decorator safety rules
  - `pkg/items/interiordecoratortool/interiordecorator.src` (+143 / -175 in `988d1b8`, then +8 / -235) - exploit fixes and flip by `RotateTo`, then reduced to opening the panel
  - `pkg/items/decorativeShields/config/itemdesc.cfg` (+22 / -0), `pkg/std/tinkering/itemdesc.cfg` (+19 / -0), `pkg/items/decorativeWeapons/config/itemdesc.cfg` (+10 / -0) - `RotateTo` pairs and cycles
  - `pkg/multis/house/config/settings.cfg` (+2 / -1) - `MaxHousesPerAccount` 2 -> 50 for the beta
- Non-merge commits in range:
  - `9f35a3f` Beta: raise the per-account house limit from 2 to 50 for testing
  - `655d6cd` Patch 3.2.0: patch notes for the beta house limit
  - `988d1b8` Interior decorator exploit fixes; .flip and the decorator turn items by RotateTo
  - `211391f` .house command, sign gumps no longer block item use, one decorating panel for every house type
  - `8f3f11c` Spell and skill fixes (scrolls, Dragon Skin, Inscription power hour, Telekinesis, night-sight guard, wands, Throwing, raising special monsters, snooping), gazers rework with defence profile, code-review fixes
  - `40d3ac3` Broodkin, monster test bed, house repairs, full review fixes
  - `7a1a781` Healers stay within 5 tiles of their spawnpoint
  - `6a0252d` Test bed: monsters are back after 5 minutes
  - `0ed1404`, `fbaa13e`, `a4323b9` Script to import a live character into a beta save
  - `679c345` Live clothing and dragon armour, the import script's colours, notes
  - The last commit: crafting menu speed, these notes
- Merge commits: `829fd77` (PR #131, Patch-3.1.9 into develop) carries no changes of its own.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| M | `pkg/multis/house/config/settings.cfg` |
| M | `pkg/items/interiordecoratortool/interiordecorator.src` |
| M | `pkg/items/containers/commands/player/flip.src` |
| M | `config/command_synopses.cfg` |
| M | `config/itemdesc.cfg` |
| M | `pkg/items/decorativeShields/config/itemdesc.cfg` |
| M | `pkg/items/decorativeWeapons/config/itemdesc.cfg` |
| M | `pkg/opt/alchemyplus/itemdesc.cfg` |
| M | `pkg/std/decorations/itemdesc.cfg` |
| M | `pkg/std/fishing/itemdesc.cfg` |
| M | `pkg/std/tinkering/itemdesc.cfg` |
| M | `pkg/std/training/itemdesc.cfg` |
| A | `pkg/items/interiordecoratortool/decoratorpanel.inc` |
| A | `pkg/multis/house/commands/player/house.src` |
| A | `scripts/include/housesigngump.inc` |
| M | `pkg/multis/staticHousing/commands/player/decorate.src` |
| M | `pkg/multis/house/multiSign/use.src` |
| M | `pkg/multis/customhousing/sign.src` |
| M | `pkg/multis/staticHousing/sign/use.src` |
| M | `pkg/std/snooping/snooping.src` |
| M | `pkg/std/spells/scroll.src` |
| M | `pkg/opt/holybook/holyscroll.src` |
| M | `pkg/opt/earth/druidscroll.src` |
| M | `pkg/opt/necro/necroscroll.src` |
| M | `scripts/include/spelldata.inc` |
| A | `scripts/include/corpseraise.inc` |
| M | `pkg/std/veterinary/vet.src` |
| M | `pkg/opt/necro/animatedead.src` |
| M | `pkg/opt/alchemyplus/newpotions.src` |
| M | `pkg/opt/necro/controlundead.src` |
| M | `pkg/opt/necro/spellbind.src` |
| M | `pkg/opt/MagicWands/magicwands.src` |
| M | `pkg/opt/versebook/include/versefunctions.inc` |
| M | `pkg/opt/versebook/Dragon_Skin.src` |
| M | `pkg/std/inscription/inscription.src` |
| M | `pkg/std/spells/telekinesis.src` |
| M | `pkg/opt/earth/owlsight.src` |
| M | `pkg/opt/holybook/lightofday.src` |
| M | `pkg/opt/songbook/songoflight.src` |
| M | `scripts/include/skillpoints.inc` |
| M | `scripts/include/classes.inc` |
| M | `pkg/opt/songbook/songofair.src` |
| M | `pkg/opt/songbook/songofbeckon.src` |
| M | `pkg/opt/songbook/songofcloaking.src` |
| M | `pkg/opt/songbook/songofdefense.src` |
| M | `pkg/opt/songbook/songofdismissal.src` |
| M | `pkg/opt/songbook/songofearth.src` |
| M | `pkg/opt/songbook/songoffire.src` |
| M | `pkg/opt/songbook/songoffright.src` |
| M | `pkg/opt/songbook/songofglory.src` |
| M | `pkg/opt/songbook/songofhaste.src` |
| M | `pkg/opt/songbook/songoflife.src` |
| M | `pkg/opt/songbook/songofremedy.src` |
| M | `pkg/opt/songbook/songofsalvation.src` |
| M | `pkg/opt/songbook/songofsirens.src` |
| M | `pkg/opt/songbook/songofwater.src` |
| M | `pkg/opt/necro/darkcloak.src` |
| M | `pkg/opt/necro/darkness.src` |
| M | `pkg/systems/combat/blindingonhit.src` |
| M | `pkg/systems/combat/blindingscript.src` |
| M | `config/npcdesc.cfg` |
| M | `config/equip.cfg` |
| M | `config/nlootgroup.cfg` |
| M | `config/corpses.cfg` |
| M | `config/animxlate.cfg` |
| M | `pkg/systems/combat/config/itemdesc.cfg` |
| M | `pkg/systems/combat/config/swingactions.cfg` |
| M | `pkg/opt/areaspawner/config/areagroups.cfg` |
| M | `pkg/opt/spawnpoint/config/groups.cfg` |
| M | `pkg/std/snooping/stealme.cfg` |
| A | `scripts/include/gazergaze.inc` |
| A | `scripts/include/gazereyes.inc` |
| M | `scripts/ai/combat/npcabilities.inc` |
| M | `scripts/include/npccast.inc` |
| M | `pkg/systems/combat/hooks/omegaattack.inc` |
| M | `pkg/systems/combat/include/hitscriptinc.inc` |
| M | `pkg/systems/combat/mainhit.src` |
| M | `pkg/items/containers/include/canRemove.inc` |
| M | `pkg/systems/crafting/include/craftmenu.inc` |
| M | `pkg/opt/omegacache/omegacache.inc` |
| M | `pkg/std/carpentry/carpentry.cfg` |
| M | `pkg/items/deed/config/itemdesc.cfg` |
| A | `pkg/items/anniversaryPainting/pkg.cfg` |
| A | `pkg/items/anniversaryPainting/config/itemdesc.cfg` |
| A | `pkg/items/anniversaryPainting/use.src` |
| A | `pkg/items/deed/built/anniversaryPainting.cfg` |
| A | `pkg/items/deed/built/largeAnniversaryPainting.cfg` |
| M | `pkg/items/deed/commands/player/redeed.src` |
| M | `pkg/items/deed/deed/use.src` |
| M | `pkg/std/bulkorders/rewards.cfg` |
| M | `pkg/systems/playervendor/playermerchant.src` |
| M | `scripts/misc/logoff.src` |
| M | `scripts/include/housing.inc` |
| M | `pkg/multis/staticHousing/sign/control.src` |
| M | `pkg/multis/staticHousing/sign/destroy.src` |
| M | `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src` |
| M | `pkg/multis/boat/multi/listener.src` |
| M | `pkg/systems/combat/dualplanaronhit.src` |
| M | `pkg/systems/combat/earthFuryOnHit.src` |
| M | `pkg/systems/combat/earthFuryScript.src` |
| M | `pkg/systems/combat/waterFuryOnHit.src` |
| M | `pkg/systems/combat/waterFuryScript.src` |
| M | `pkg/opt/GMItems/warfork_usescript.src` |
| M | `scripts/include/npccastspells.inc` |
| M | `config/mrcspawn.cfg` |
| M | `pkg/items/lighting/config/itemdesc.cfg` |
| M | `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg` |
| M | `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` |
| M | `pkg/opt/spawnpoint/spawnpointmanager.src` |
| A | `patchnotes/patch-v3.2.0.md` |
| A | `patchnotes/developer-changelog-v3.2.0.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/systems/combat/slayerscript.src` |
| M | `pkg/systems/crafting/include/craftingfunctions.inc` |
| M | `pkg/packethooks/megacliloc/itemdata.src` |
| M | `pkg/std/blacksmithy/blacksmithy.cfg` |
| M | `config/names.cfg` |
| M | `pkg/systems/combat/config/hitscriptdesc.cfg` |
| M | `pkg/systems/combat/config/onhitscriptdesc.cfg` |
| M | `pkg/opt/areaspawner/include/areaspawner.inc` |
| M | `pkg/std/treasuremap/guardians.cfg` |
| M | `pkg/std/tracking/tracking.src` |
| M | `pkg/opt/rituals/rituals/racialTheurgy.src` |
| M | `pkg/systems/combat/raceresistonhit.src` |
| M | `scripts/ai/main/killpcsloop.inc` |
| M | `scripts/ai/main/dumbkillpcsloop.inc` |
| M | `scripts/ai/combat/healercombatevent.inc` |
| M | `scripts/ai/combat/spidercombatevent.inc` |
| M | `scripts/ai/setup/modsetup.inc` |
| M | `scripts/include/randname.inc` |
| M | `scripts/include/randname_util.inc` |
| M | `scripts/include/starteqp.inc` |
| M | `scripts/misc/death.src` |
| A | `pkg/systems/combat/coilhit.src` |
| A | `scripts/ai/main/feud.inc` |
| A | `scripts/ai/setup/nameoption.inc` |
| A | `scripts/misc/deathswarm.src` |
| M | `scripts/ai/combat/fight.inc` |
| M | `scripts/ai/titlemaster1.src` |
| M | `scripts/ai/daves_healer.src` |
| M | `scripts/include/anchors.inc` |
| M | `pkg/opt/guilds/include/guildconstants.inc` |
| M | `pkg/std/tailoring/itemdesc.cfg` |
| M | `pkg/std/tailoring/tailoring.cfg` |
| M | `pkg/std/tailoring/tailoringfunctions.inc` |
| M | `scripts/include/itemutil.inc` |
| A | `pkg/opt/alryc/config/itemdesc.cfg` |
| A | `pkg/opt/alryc/config/testclothing.cfg` |
| A | `pkg/opt/alryc/textcmd/test/testclothing.src` |
| A | `pythonscripts/_import_character_bundle.py` |
| M | `scripts/include/damages.inc` |
| M | `scripts/misc/chrdeath.src` |
| M | `pkg/opt/quests/config/quests.cfg` |
| M | `pkg/opt/quests/include/queststate.inc` |
| M | `pkg/opt/quests/include/questnpcgump.inc` |
| A | `pkg/opt/broodkin/pkg.cfg` |
| A | `pkg/opt/broodkin/itemdesc.cfg` |
| A | `pkg/opt/broodkin/egg.src` |
| A | `pkg/opt/broodkin/eggsmash.src` |
| A | `pkg/opt/broodkin/web.src` |
| A | `pkg/opt/broodkin/webcut.src` |
| A | `pkg/opt/broodkin/cavein.src` |
| A | `pkg/opt/broodkin/rift.src` |
| A | `pkg/opt/broodkin/brooddeath.src` |
| A | `pkg/opt/quests/neststudy.src` |
| A | `pkg/opt/quests/config/itemdesc.cfg` |
| A | `pkg/opt/quests/questlogs/BroodkinQuests.md` |
| M | `pkg/opt/quests/include/questmapgump.inc` |
| M | `pkg/opt/quests/include/questdebuggump.inc` |
| M | `pkg/opt/quests/include/questjournal.inc` |
| M | `pkg/opt/quests/textcmd/gm/questmap.src` |
| M | `pkg/opt/quests/textcmd/test/queststate.src` |
| A | `pkg/opt/quests/textcmd/gm/questkill.src` |
| A | `pkg/opt/quests/textcmd/gm/setstanding.src` |
| A | `pkg/opt/quests/ai/broodkinenvoy.src` |
| A | `pkg/opt/quests/textcmd/player/standing.src` |
| A | `pkg/opt/quests/include/queststanding.inc` |
| A | `pkg/opt/quests/include/questtemplatekill.inc` |
| A | `scripts/ai/combat/broodabilities.inc` |
| A | `scripts/include/brooddamage.inc` |
| M | `pkg/items/deed/include/carpet.inc` |
| M | `pkg/multis/customhousing/include/house.inc` |
| A | `pkg/multis/customhousing/include/housefixtures.inc` |
| M | `pkg/multis/customhousing/scripts/customhousedeed.src` |
| A | `pkg/multis/house/banwatch.src` |
| M | `pkg/multis/house/include/multihouse_settings.inc` |
| A | `pkg/multis/house/include/transferconsent.inc` |
| M | `pkg/multis/house/multiDeed/changeOwner.src` |
| M | `pkg/multis/house/multiDeed/use.src` |
| M | `pkg/multis/house/multiSign/control.src` |
| M | `pkg/multis/staticHousing/commands/gm/staticDeed.src` |
| A | `pkg/multis/staticHousing/include/housepanel.inc` |
| A | `pkg/multis/staticHousing/include/housereset.inc` |
| M | `pkg/multis/staticHousing/lockunlock.src` |
| M | `pkg/opt/earth/bookofearth.src` |
| M | `pkg/opt/holybook/holybook.src` |
| M | `pkg/opt/necro/codexdamnorum.src` |
| M | `pkg/opt/songbook/songbook.src` |
| M | `pkg/opt/songbook/songscroll.src` |
| M | `pkg/systems/playervendor/include/escrow.inc` |
| M | `scripts/ai/combat/spellcombatevent.inc` |
| A | `scripts/include/furnituredeed.inc` |
| M | `scripts/misc/customhousecommit.src` |
| A | `ainotes/code-review-fixlog-20261215.md` |
| A | `ainotes/code-review-fixlog-20261215.diff` |
| M | `.claude/skills/escript-gotchas/SKILL.md` |
| M | `.claude/subagent-briefing.md` |
| M | `config/golocs_by_id.cfg` |
| M | `pkg/items/deed/carpetDeed/use.src` |
| M | `pkg/items/doors/config/itemdesc.cfg` |
| A | `pkg/multis/customhousing/config/designfloors.cfg` |
| A | `pkg/multis/customhousing/config/designpieces.cfg` |
| M | `pkg/multis/customhousing/config/itemdesc.cfg` |
| M | `pkg/multis/customhousing/decaywatcher.src` |
| A | `pkg/multis/customhousing/designhooks.src` |
| M | `pkg/multis/customhousing/signcontrol.src` |
| M | `pkg/multis/customhousing/syshook/closecustomhouse.src` |
| A | `pkg/multis/customhousing/teleporterwalk.src` |
| A | `pkg/multis/customhousing/uopacket.cfg` |
| M | `pkg/multis/house/include/footagearrays.inc` |
| A | `pkg/multis/house/include/placement.inc` |
| M | `pkg/multis/house/multiSign/method.src` |
| M | `pkg/multis/house/walkOn.src` |
| A | `pkg/multis/staticHousing/commands/gm/housefinder.src` |
| A | `pkg/multis/staticHousing/config/housetiles.cfg` |
| M | `pkg/multis/staticHousing/config/itemdesc.cfg` |
| M | `pkg/multis/staticHousing/config/settings.cfg` |
| A | `pkg/multis/staticHousing/include/housefinder.inc` |
| M | `pkg/multis/staticHousing/include/staticHousing.inc` |
| M | `pkg/multis/staticHousing/logon.src` |
| M | `pkg/multis/staticHousing/securecontainer/staticSecureCont.src` |
| M | `pkg/multis/staticHousing/transferdeed/staticTransferDeed.src` |
| M | `pkg/opt/areas/areas.cfg` |
| A | `pkg/opt/testbed/gate.src` |
| A | `pkg/opt/testbed/include/testbed.inc` |
| A | `pkg/opt/testbed/include/testbedbuild.inc` |
| A | `pkg/opt/testbed/itemdesc.cfg` |
| A | `pkg/opt/testbed/keeper.src` |
| A | `pkg/opt/testbed/pkg.cfg` |
| A | `pkg/opt/testbed/start.src` |
| A | `pkg/opt/testbed/textcmd/player/testbed.src` |
| M | `pkg/opt/warriorforhire/include/wfhescrow.inc` |
| M | `pkg/systems/playervendor/commands/player/escrow.src` |
| M | `pkg/systems/playervendor/commands/test/pmescrowtest.src` |
| A | `pkg/systems/playervendor/escrowsweep.src` |
| A | `pkg/systems/playervendor/start.src` |
| M | `regions/regions.cfg` |
| A | `scripts/include/housedesign.inc` |
| A | `scripts/include/housevendors.inc` |
| M | `scripts/misc/logon.src` |
| M | `scripts/misc/runalways.src` |

---

## Detailed Changes By Theme

### 1. Beta house limit

Files involved:
- `pkg/multis/house/config/settings.cfg`

Notable functional changes:
- `Elem Settings` `MaxHousesPerAccount` goes from 2 to 50, with a dated comment saying it returns to 2 before going live.
- The value is read by `get_max_houses_per_account()` (`pkg/multis/house/include/multihouse_settings.inc`), which still falls back to 2 when the setting is missing. One per-account count covers multi (deed) houses, static housing and custom housing, so the 50 applies to all three together.
- No code changed; the house sign's "You own X of Y houses" line shows the new cap.

Expected impact:
- An account can own up to 50 houses during the beta.
- End-of-beta flip: set `MaxHousesPerAccount` back to 2 before the shard goes live.

### 2. One decorating panel: exploit fixes, every house type

Files involved:
- `pkg/items/interiordecoratortool/decoratorpanel.inc` (new)
- `pkg/items/interiordecoratortool/interiordecorator.src`
- `pkg/multis/staticHousing/commands/player/decorate.src`
- `config/command_synopses.cfg`

Notable functional changes:
- The exploit fixes went into `interiordecorator.src` first (`988d1b8`). The second commit moved them into the shared panel, `DecoratorPanel(who)` in `decoratorpanel.inc`. The interior decorator now `Detach()`es and opens that panel, and `.decorate` opens the same panel. The old mode menu, the `Manipulation` CProp and the static-only `.decorate` code are gone. Its first-use bug (a new decorator always said "Must set decorator first." because the default mode lived only in a local variable) went with the mode menu.
- The panel: target one item (`DecoPickItem`, which reserves it with `ReserveItem`), then a gump with 8 arrows, Raise, Lower, Turn (only when `DecoRotateTo` finds a `RotateTo`) and "Pick another item", plus the item's description (plain `GFTextLine`, since item names can be player-set) and its z. Each press re-runs `DecoFindHouse` and `DecoItemAllowed`, so the panel stops if the player leaves the house or loses permission, or the item is released or destroyed.
- Who: `DecoFindHouse` takes the house the player stands in (`GetHouseSign`, deed, custom and static houses) and requires `hsign.HasHousePermission(who, "lockdown")`: owners, co-owners, and friends or guild ranks with lockdown permission. This is the rule `.decorate` used in static houses; the old tool allowed owners and co-owners only (`IsCoOwnerOrOwner`). Staff (cmdlevel 2+) skip the house checks.
- Mobiles: `movable` is an Item-only member (engine `uoscrobj.cpp`, `Item::get_script_member_id` `MBR_MOVABLE`), so a mobile read an error, passed the old tool's `theTarget.movable == 1` test, and was moved by `MoveObjectToLocation(..., MOVEOBJECT_FORCELOCATION)`. A co-owner could push players, pets and NPCs into walls or up to 20 z. `DecoItemAllowed` requires `IsA(POLCLASS_ITEM)` with no `.container`, for staff too.
- Fixtures: the old tool accepted any non-movable item inside the footage, including house doors (nudging one out of its doorway opened the house), the sign and single pieces of deed addons. `DecoIsHouseLockdown` requires a `lockeddown`, `secure` or `secured` CProp, which every house system sets. A movable item is refused with "Lock that item down first, then decorate it."
- Destination: only the item's starting spot was tested with `IsObjectInsideHouse`. An item at the edge could be pushed one tile past the walls, or one z step above the top of the footage box (`thing[6]`). After that the decorator refused it ("That isn't in something you own!") and so did the sign's release (`multiSign/control.src`, "That is not in your house."), leaving a permanent unmovable item outside the house and a lockdown slot that never came back. `DecoMove` builds the new position of every part as a `struct{x, y, z, realm}` and refuses with "That would put the item outside your house." if any part fails `hsign.IsObjectInsideHouse`.
- Multi-part addons: `DecoGetParts` returns the item plus every part in its `OtherItems` list; all parts are checked, then moved together inside `set_critical`. Such items can't be turned.
- House teleporters: refused when the target has an `Othertele` CProp. Each teleporter stores its partner's spot as fixed `DestX`/`DestY`/`DestZ` (`multiSign/use.src` `2097-2107`, `houseTeleporterKit.src` `120-130`), so moving one left its partner sending players to the old spot. Staff too.
- Heights: Raise up to the player's z +20, Lower down to z -5 (the decorator's limits; static `.decorate` used +15 and 0). Moves use the item's own realm.
- Dropped from static `.decorate`: lock / release / secure buttons (the static sign has all four, `sign/use.src` `HandleLockUnlockOption`), moving items that aren't locked down, putting an item from the backpack on the floor, the destination LOS check, and the hardcoded bed/loom objtype list (`IsLockedDownMovableItem`; deed addons are covered by `OtherItems`). Its Rotate button read a `:furniture:rotate` config that doesn't exist, so it never showed; Turn uses `RotateTo` now.
- `.decorate`'s `// Synopsis:` is updated; `config/command_synopses.cfg` regenerated.

Expected impact:
- One panel for decorating in deed, custom and static houses; the item is picked once and stays selected.
- Co-owners can no longer move people, doors or other house fixtures, split deed addons, break teleporter pairs, or push lockdowns out of the house.
- Items already pushed out by the old tool are not moved back. A GM can bring one back with the panel (staff skip the house checks) or `.move`.

### 3. One RotateTo list for .flip, the decorator and double-click rotate

Files involved:
- `pkg/items/interiordecoratortool/interiordecorator.src` (now `decoratorpanel.inc`)
- `pkg/items/containers/commands/player/flip.src`
- `config/command_synopses.cfg`
- `config/itemdesc.cfg`, `pkg/items/decorativeShields/config/itemdesc.cfg`, `pkg/items/decorativeWeapons/config/itemdesc.cfg`, `pkg/opt/alchemyplus/itemdesc.cfg`, `pkg/std/decorations/itemdesc.cfg`, `pkg/std/fishing/itemdesc.cfg`, `pkg/std/tinkering/itemdesc.cfg`, `pkg/std/training/itemdesc.cfg`

Notable functional changes:
- The decorator's Flip (now the panel's `DecoTurn`) and `.flip` both drop their hardcoded `case` tables and do what `:itemutils:rotate/rotate` does: `GetItemDescInfo(item.graphic).RotateTo` (`include ":itemutils:itemdesc"`), set the graphic, or "That item cannot be reoriented." when there is none.
- `.flip` keeps its "movable only" rule. It now refuses anything that is not an item (`IsA(POLCLASS_ITEM)`) and tells the player to use an interior decorator for locked-down items. It gained a `// Synopsis:` line, so `config/command_synopses.cfg` now lists `Command flip` (regenerated with `pythonscripts/_gen_command_synopses_cfg.py`).
- Audit of `.flip`'s 236 entries against `RotateTo`: 128 had none.
  - About 50 were wrong graphics for this client and are dropped: 0x278B/0x278C (Studded/Mail Haidate, listed as "stocking"), 0x2850/0x2854 and 0x2851/0x2855 (tokuno sword displays and miso, listed as "jack-o-lantern"; the sword displays already had correct `RotateTo`), 0x2866/0x2867 (wooden wall, "broom"), 0x2882/0x2883 (wooden floor, "ghost cutout"), 0x28A0-0x28A9 (cloth frame wall, poles, goza mats, "wine rack"), 0x2968-0x297B (wooden floors, "paintings").
  - Left out on purpose: 0x10FC/0x110F (stone face; these objtypes are the `flametrap2`/`flametrap3` traps), the curtains 0x12DB-0x12ED (`.flip`'s chain mixed open, closed and sash graphics with several one-way entries), and 0x0B3C (the small-table cycle 0xB34-0xB3A already closes without it).
  - `RotateTo` added to existing blocks: potion keg 0x1AD6/0x1AD7 (alchemyplus), bulletin board 0x1E5E/0x1E5F (config), silverware 0x09D4/0x09D5 and scales 0x1851 (tinkering), spiderweb 0x0EE3/0x0EE4, easels 0x0F66/0x0F68, stretched hides 0x1069/0x107C and scales 0x1852 (decorations), archery butte 0x100A/0x100B (training), decorative weapons 0x155C-0x1563 and 0x1569/0x156A, decorative shields 0x156C-0x1581 in pairs, fish trophy 0x1E62/0x1E69 and lobster cage 0x44CF/0x44D0 (fishing).
  - New blocks (no itemdesc entry before), each just `Name`, `Desc` and `RotateTo`. In `pkg/std/decorations/itemdesc.cfg`: easels 0x0F65/0x0F67/0x0F69/0x0F6A, stretched hides 0x106A/0x106B/0x107A/0x107B, beef carcass 0x1871/0x1872, sheep carcass 0x1873/0x1874, scarecrow 0x1E34/0x1E35, trophies 0x1E60-0x1E6D except 0x1E62/0x1E69. In `pkg/std/tinkering/itemdesc.cfg`: silverware 0x09BD/0x09BE. 0x0EC6 dress form gets `RotateTo 0x0EC7`, and a new 0x0EC7 block (the carpentry dress-form deed builds that graphic) points back.
  - Cycles: silverware 0x09BD -> 0x09D4 -> 0x09BE -> 0x09D5 (POLMD's order); easels 0x0F65 -> 0x0F67 -> 0x0F69 and 0x0F66 -> 0x0F68 -> 0x0F6A; decorative bows and halberds cycle through 4 facings; trophies pair 0x1E60+n with 0x1E67+n.
  - Checked before adding: no new objtype or `Name` already existed anywhere in an itemdesc. Christmas gifts, event bags and the fishing net create trophies by objtype; the new blocks have no `Desc` change from tiledata ("trophy"), so those items look the same.
- After the change: 455 `RotateTo` entries. Every chain closes into a cycle, none is one-way, and no custom objtype with its own `Graphic` relies on a graphic that has no entry.
- Cycle order changes compared with the old tables: four-facing chairs and thrones step in `RotateTo` order, and the bookcase pairs match differently. This has no effect beyond the order.

Expected impact:
- `.flip`, the panel's Turn and double-click rotate turn the same set of items.
- `.flip` no longer turns items into unrelated graphics (haidate, floors, walls).
- The new decorations above can be turned.

### 4. .house command, and sign gumps no longer block item use

Files involved:
- `pkg/multis/house/commands/player/house.src` (new)
- `scripts/include/housesigngump.inc` (new)
- `pkg/multis/house/multiSign/use.src`, `pkg/multis/customhousing/sign.src`, `pkg/multis/staticHousing/sign/use.src`
- `config/command_synopses.cfg`

Notable functional changes:
- `.house` (player): `GetHouseSign(who)` finds the house the player stands in, and `UseItem(hsign, who)` runs the sign's use script as a double-click would. `UseItem` has no range or LOS check (engine `uomod.cpp` `mf_UseItem`), and text commands run unattached (`textcmd.cpp`), so the usual "already doing something else" check doesn't stop it. All permission checks stay inside the sign scripts. Outside a house: "You must be inside a house to use this."
- Sign scripts used to stay attached to the player (itemdesc `RequiresAttention` defaults to 1), and while a script is attached the engine refuses every other `RequiresAttention` double-click with "I am already doing something else." So with the sign or the looping House Management gump open, the player could not use the decorator or other tools. New `HouseSign_TakeOverGump(who)` `Detach()`es, then closes a sign gump the player already has open (from any house) and stops its script: the previous script's pid and name are kept in the `#HouseSignGump` CProp on the player; if that process still exists under the same name, `CloseGump(who, pid)` then `proc.kill()`. So two copies of the sign or House Management loop never run at once.
- Called first thing in the deed sign (`Mulit_House_sign`) and custom sign (`use_house_sign`) programs. The static sign already had a bare `Detach()` after its purchase handling; that call is replaced by `HouseSign_TakeOverGump(who)` (after `who`/`sign` are unpacked from the array form).
- No House Management "Decorate" button (not wanted); the panel is opened with `.decorate` or the interior decorator.

Expected impact:
- Players can open their house sign from any room with `.house`.
- With the sign or House Management gump open, players can still use items, such as the decorator or chests.
- Opening a second sign gump closes the first.

---

### 5. Spell and skill fixes from the class test sheet review

Found on 2026-12-14 while bringing the ten class test sheets up to 3.2.0; each was an open question on the Staff Test Master and was decided by the owner.

Files involved:
- Scrolls: `pkg/std/spells/scroll.src`, `pkg/opt/holybook/holyscroll.src`, `pkg/opt/earth/druidscroll.src`, `pkg/opt/necro/necroscroll.src`, `scripts/include/spelldata.inc` (`ScrollSpellReachedCast`)
- Raising and binding: `scripts/include/corpseraise.inc` (new, `CannotBeRaisedOrBound`), `pkg/std/veterinary/vet.src`, `pkg/opt/necro/animatedead.src`, `pkg/opt/alchemyplus/newpotions.src`, `pkg/opt/necro/controlundead.src`, `pkg/opt/necro/spellbind.src`
- Wands: `pkg/opt/MagicWands/magicwands.src`
- Dragon Skin: `pkg/opt/versebook/include/versefunctions.inc` (`SmartSongBoost`), `pkg/opt/versebook/Dragon_Skin.src`
- Inscription: `pkg/std/inscription/inscription.src` (`InscriptionPowerHourCost`)
- Telekinesis: `pkg/std/spells/telekinesis.src`
- Night-sight guard: `scripts/include/spelldata.inc` (`NightSightGuardSeconds`, `NightSightGuarded`, `NightSightGuardEnd`), `pkg/opt/earth/owlsight.src`, `pkg/opt/holybook/lightofday.src`, `pkg/opt/songbook/songoflight.src`, `pkg/systems/combat/blindingonhit.src`, `pkg/systems/combat/blindingscript.src`, `pkg/opt/necro/darkcloak.src`, `pkg/opt/necro/darkness.src`
- Throwing: `scripts/include/skillpoints.inc`
- Snooping: `pkg/std/snooping/snooping.src`
- Two classes: `scripts/include/classes.inc` (`GetMaxCircle`), the 16 `pkg/opt/songbook/songof*.src` scripts
- Song of Fright: `pkg/opt/songbook/songoffright.src`

Notable functional changes:
- Scrolls: `TryToCast` erases the `CastingOpts` CProp the moment it reads it (spelldata.inc about line 1290), so a spell script that ends with the CProp still set refused before casting. `ScrollSpellReachedCast(who, spell_process)` waits until the CProp is gone (returns 1) or the spell process has ended (`GetProcess(pid)` fails, returns 0). The four scroll scripts now call `SubtractAmount` only on 1; on 0 the scroll is kept and `#Casting` / `CastingOpts` are cleared. Before, `scroll.src` always subtracted after `Start_Script`, and the holy, druid and necro scripts subtracted before starting the spell. The 3.1.9 Paladin forbidden-spell refusals (`blade_spirit.src:36` and 16 others) run before `TryToCast`, so the Paladin keeps the scroll. Song scrolls do not use `TryToCast` and are unchanged.
- Raising: `CannotBeRaisedOrBound(thing)` is 1 for a paragon (`ParagonInfo`) or any of the CProps `untamable`, `Boss`, `SuperBoss`, `LesserBoss`, `Champion`, `QuestGiverTag`, `summoned`, `rise`, `LootOnRisen`, `FinalDeath`, `SlainOnlyBy`. A corpse carries its NPC's CProps, so the same test works on the corpse. Veterinary `ResAnimal` ("This creature can not be resurrected."), Animate Dead (was Boss/SuperBoss only) and the Alchemy Plus revive potion refuse such corpses; Control Undead and Spellbind (both were Boss/SuperBoss plus `untamable`) refuse such creatures. Before, `vet.src` had no paragon or untamable check, so a paragon animal corpse could be resurrected as the vet's pet.
- Wands: the interrupt in `magicwands.src` needed `smana > 70` (the mana at the start of the cast); any HP loss now interrupts. Message typo "Your were" fixed.
- Dragon Skin: `SmartSongBoost(who, person, include_guild := 0)`; with 1, a player in the bard's guild (`guildid`, truthiness checked first) is accepted like a party member, faction and war-colour checks included. Only Dragon Skin passes 1; Lesser Healing, Life Balance and Shadows are unchanged.
- Inscription: `InscriptionPowerHourCost` halves (rounded up) during PHC or `#PPHC`: the runebook's blank scrolls and the Bulk Order Book's blank scrolls, logs and cloth, after the Mage discount. Mana and the single blank scroll of a spell scroll are not changed.
- Telekinesis: the house refusal (3.1.9) applied even to a caster standing in the same house. Now `FindHouseAtSpot` (or `.multi`) is compared for the item and the caster; the same house is allowed, as the `pickupitem` hook allows picking up loose items there, unless the item is unmovable or carries `lockeddown`, `secure` or `secured` ("That is fixed in place."). Other houses: "You cannot use that on items inside a house you are not standing in."
- Night-sight guard: the blinding guard `#PermNightSight` was erased after `Sleep(skill)` seconds while night sight lasts skill x 70 (spells) or x 100 (song) seconds. `NightSightGuardSeconds(skill, bonus, duration)` = 3600 x skill/150 x bonus/2.5, capped at 3600 and at the night-sight duration, never below the old skill seconds. Bonus: `ClasseBonus` for Mystic Archer (Owl Sight) and Paladin (Light of Day), `ClasseBonusByLevel(spec)` for Bard/Bladesinger (Song of Light). The CProp now holds the guard's end time; a recast only raises it, and the cleanup erases only its own value. Owl Sight and Light of Day now `Detach()` before the long sleep.
- Night-sight guard end (code review): the blinding scripts only tested whether `#PermNightSight` was set, so a guard whose spell script died (script reload) stayed on. `NightSightGuarded(who)` compares the stored end time with `ReadGameClock()` and erases a guard that has run out; both blinding scripts use it. `NightSightGuardEnd(who)` erases the guard; the Cloak of Darkness and Darkness call it where they take night sight away.
- Scrolls (code review): the unused `spelldelay` local in `scroll.src` is removed.
- Throwing: `ATTRIBUTEID_THROWING` added to the safe-area and Ocllo no-gain lists in `AwardPoints`.
- Snooping: `SNOOPABLE_MONSTER_TYPES` (`Ratkin`, `Elemental`, `Slime`, `Beholder`); an NPC whose script is not a merchant kind is let through when its CProp `Type` is in the list. The leading `s` in npcdesc `sRatkin` is the packed-string marker, so `GetObjProperty` returns the bare word (the first version compared against `sRatkin` and never matched; found in code review). The rest get "You can't snoop this creature." `isaplayer()` already refused `summoned`; it now also refuses `LeaderSerial`, the mark on creatures a monster ability calls up (Lesser Paroxysmus, Seeker Thralls).
- Two classes: `GetMaxCircle` returned the limit of the first held class in `GetClasseIds()` order (Bard, Bladesinger, Crafter, Mage, Mystic Archer, Paladin...). It now uses `GetPrimaryClasseId` (highest level, ties in list order), like gear and stat growth since 3.1.4. Each song script took `IsBard` whenever it was set, else `IsBladesinger`; `spec` is now the higher of the two. Peacemaking range and Enticement range/duration still scale with the Bard level only (kept by decision, 2026-10-03).
- Song of Fright: read only the template `peacemake`; now an instance `peacemake` (`GetNpcDifficultyOverride`, as in `peacemaking.src`) wins and 0 means immune, and `LesserBoss` and paragons (`ParagonInfo`) are skipped like `Boss`/`SuperBoss`. The paragon `peacemake` bump from `MakeParagon` no longer matters for Fright, since paragons are skipped.
- Champfire (no code change): `ApplyElementalDamageNoResist` (spelldata.inc about line 205) damages below 100% protection and heals `dmg x (prot/100 - 1)` at 100% or more, so exactly 100% blocks and heals 0. The 3.1.5 notes said "100% or more heals you"; the 3.2.0 player notes carry the correction.

Expected impact:
- Players keep a scroll when its spell refuses before casting.
- Paragons and bosses can no longer be turned into pets or undead minions through a corpse.
- Bards' Dragon Skin reaches guild mates; Inscription crafters get the Power Hour discount; night-sight casters get a useful blinding guard.

---

### 6. Gazers rework

The Beholders designer (14 cards) and its defence profile, put into the repo on 2026-12-14.

Files involved:
- Templates and gear: `config/npcdesc.cfg`, `config/equip.cfg`, `pkg/systems/combat/config/itemdesc.cfg`
- Loot, carving, snooping: `config/nlootgroup.cfg`, `config/corpses.cfg`, `pkg/std/snooping/stealme.cfg`
- Spawns: `pkg/opt/areaspawner/config/areagroups.cfg`, `pkg/opt/spawnpoint/config/groups.cfg`
- Animation: `config/animxlate.cfg`, `pkg/systems/combat/config/swingactions.cfg`
- Abilities: `scripts/include/gazergaze.inc` (new), `scripts/include/gazereyes.inc` (new), `scripts/ai/combat/npcabilities.inc`, `scripts/include/npccast.inc`
- Combat: `pkg/systems/combat/hooks/omegaattack.inc`, `pkg/systems/combat/include/hitscriptinc.inc`

Notable functional changes:
- Templates: `corruptedgazer` -> `gazerlarva`, `gazer2` -> `wanderingeye`, `beholder` -> `eldergazer`, `beholder2` -> `eyetyrant` (gear sets renamed with them). New: `gazerprince` (lesser boss), `eyetyrantmatriarch` (boss), `keeperofhiddenlore` (super boss), `seekerthrall`. `gazerlarge` moves here from Animals and `seeker` from Daemon. The old template names no longer exist for `.createnpc`.
- Defence profile: each card has an `AR` key, a `MagicResistance` and six `*Protection` CProps, most of them dice rolled per spawn. `PhysicalProtection` and the armour items in the gear sets are gone.
- Weapons: objtypes 0x38872-0x3887E are new; `GazerWeapon` (0x7710) is edited in place. The Keeper's weapon uses `:combat:manadrainscript`.
- Groups: loot 700-712; spawnpoint 700-703 and 706-708 (205 commented out); areaspawner 700-708. `eldergazer` (tier 5) takes the place of `beholder` (tier 2) in shared dungeon spawn groups, and `gazerlarge` leaves animal group 204.
- AI: the stock `killpcs` / `spellkillpcs`. The abilities are CProps read by `npcabilities.inc`: `GazeEvery` / `GazeMin` / `GazeMax`, `Thralls`, `ReflectEvery` and `Eyes`.
- Gaze (`gazergaze.inc`): a player within 8 tiles in line of sight is paralysed for 1 to 4 seconds, every 120 s (beginner) down to 30 s (bosses). Free Action does not block it. `#GazedUntil` on the player stops every gazer from gazing at them until 20 s after the paralysis. Staff, hidden and dead players and safe areas are skipped.
- Matriarch (`gazereyes.inc`): `cast_offensive_spell` hands over to `GazerEyeCast` when the caster has the `Eyes` CProp, which opens one of seven eyes per cast. Never the same eye twice in a row (`#LastEye`); the two mass eyes share a 10 s cooldown (`#NextMassEye`).
- Prince: calls two `seekerthrall` the first time it fights (`ThrallsCalled`); they carry `LeaderSerial`.
- Keeper: gets spell reflection (`mr` 99) again 30 s after the last one was used.
- Weapon wear: `GazerMissWear` in the melee miss branch. A player who misses a `Beholder` has a 1 in 10 chance to lose 1 durability on the weapon, never below 2. Intrinsic and newbie weapons are skipped.
- Temporary AR on NPCs: the engine's `NPC::ar()` returns the template `AR` and ignores `ar_mod`, so Protection, Song of Defense or Decaying Ray did nothing on such an NPC. `RecalcPhysicalDmg` now adds `NpcTemplateArMod(defender)`, floored so the AR never goes below 0. This also reaches the 12 elementals and the darklancer, which already had an `AR` key.

Expected impact:
- A full gazer ladder from beginner to super boss, with casters weak to weapons and melee gazers weak to spells.
- Dungeons that held Beholders are harder.
- Still placeholders: the names and colours of the Gazer Prince and the Matriarch.

---

### 7. Container take rate, crafting menu Back, Decorative Acorn, Rose Rug deed

Files involved:
- `pkg/items/containers/include/canRemove.inc`
- `pkg/systems/crafting/include/craftmenu.inc`
- `pkg/opt/omegacache/omegacache.inc`
- `pkg/std/carpentry/carpentry.cfg`
- `pkg/items/deed/config/itemdesc.cfg`

Notable functional changes:
- `Anti_Fast_Loot` (called by `container/canRemove` and `bookshelf/canRemove`, so also by the backpack) allowed 1 player lift per second. Now `FAST_LOOT_MAX_PER_SECOND` = 3 per clock second, as `antiloot.inc` does for corpses. `#Looting` on the mobile changes from a number to `{ clock second, count }`. `#FastLooting` still bypasses the limit. Script moves were already exempt. ZH2.5 has no limit on containers, only on corpses.
- `CraftMenu_ShowCategoryGump` always opened on category 1, page 1, so Back from the detail gump lost the player's place. Picking a recipe now stores its category and page in `craftmenu_last_cat` / `craftmenu_last_page` (script globals, so a new crafting session starts at the top), and the next call opens there. The client always opens a gump on page 1, so `CraftMenu_GumpPage` swaps that page's number with the first page's. No caller changed.
- Crafting menu speed (2026-12-16; the beta logs of 10 to 16 December had about 390 runaway warnings from crafting scripts, some 70% of them in this loop). The family totals asked `GetStoredAmountByObjtype` for every objtype, and each call read the whole Omega Cache: about 110 reads to open Tinkering. New `GetStoredTotals` (`omegacache.inc`) adds up every objtype in one pass, minus leases. `CraftMenu_LoadStock` keeps that and one pass over the backpack for the length of a gump build; the totals, the default picks and the material picker look amounts up there. The recipe page drops it after every click. Make Max and the crafting loops still count live.
- `CraftMenu_HideObjtypeCandidates` listed 0x702F and 0x7030 twice (also inside `UOBJ_HIDES_START` to `UOBJ_HIDES_END`), so Balrog and Daemon hides in the cache counted double.
- `CraftMenu_GetCachedAccess` returns no cache when `omegacache_no_autodraw` is set. The family totals counted it anyway and listed recipes that could not be made.
- `carpentry.cfg` 0x2D4A (Decorative Acorn): Category `Ingot: Large Statues` -> `Log: Miscellaneous Items`. It was the only recipe left there after the statues moved to Tinkering, and it is made from logs.
- Deed 0xDEED00C (Rose Rug): `BuildCFG` `:deed:built/rose` -> `:deed:built/roseRug`. The old file never existed. A script checked every deed's `BuildCFG`: the only other one missing was 0xDEED048 (section 8).

Expected impact:
- Normal sorting in a bag is no longer refused; lifting more than 3 items within one second still is.
- Back keeps the player's place in all eight crafts on the shared menu.
- Those menus open faster beside a full Omega Cache, and list only what can be made.
- Existing and new Rose Rug deeds can be placed.

### 8. Ratkin and Elementals defence profiles

The defence profile the gazers got in section 6, applied to 50 Ratkin and 63 Elementals on 2026-12-14.

Files involved:
- `config/npcdesc.cfg`, `config/equip.cfg`

Notable functional changes:
- Each template has an `AR` key, a `MagicResistance` and six `*Protection` CProps, nearly all dice rolled per spawn. `PhysicalProtection` is gone. No script change: every AI these templates use already runs `RollTemplateCProps` (`ai/setup/modsetup.inc`), and `NpcTemplateArMod` covers temporary AR.
- The values follow what the monster is, not its tier. Caps: AR 250 (bosses 500), protection 100 on normal monsters, Magic Resistance 150.
- Elementals: the own element rolls 100 to 130 on normal monsters, 100 to 150 on lesser bosses and 100 to 200 on bosses and super bosses; the part above 100 heals. The other five stop at 95, so the own element is the highest on every possible roll. Own element outside Fire, Water, Air and Earth: Necro for the poison family, shadows, Black Wisp and Umbral Flicker; Holy for the Wisp and the Holy, Mountain and Radiant Wisps; Fire for the Infernal and Inferno Wisps; Air for the Pixie; Earth for the Dryad.
- Same rule for the Ratkin and Gazers that are built around one element. Necro: `ratmage`, `ratmanwarlock`, `ratmansorcerer` and their elder versions, `ratmanplagueherald`, `hornedrat`, `hornedratascended`, `theratking`, `gazerlarva`. Water: `kappa`, `kapparat`, `frostgazer`. Earth: `greengazer`, `gazerlarge`. Air: `seeker`, `seekerthrall`, `eyetyrant`. Fire: `massivegazer`.
- Every card has an element that averages below 50. No normal monster blocks both 20% or more of weapon damage and 40% or more of its weakest element.
- Gear: the `ArmorNN` lines are removed from 79 sets; shields (for Parry) and `RatKingShroud` stay. New sets `hornedrat` and `kapparat`, because `balron1` and `rat` are shared with other monsters.
- Unchanged: the evil shrines, `goldenwisp`, the shrine lords, all summons, `vortex` and `humuc`.

Expected impact:
- Own-element spells never damage elementals and heal them by a rolled share of the damage.
- Casters have to find the weak element; ratkin now resist some magic, where they resisted none.

---

### 9. Anniversary Painting

Files involved:
- `pkg/items/anniversaryPainting/` (new package: `pkg.cfg`, `config/itemdesc.cfg`, `use.src`)
- `pkg/items/deed/built/anniversaryPainting.cfg` and `largeAnniversaryPainting.cfg` (new), `pkg/items/deed/config/itemdesc.cfg`
- `pkg/items/deed/commands/player/redeed.src`, `pkg/items/deed/deed/use.src`
- `pkg/std/bulkorders/rewards.cfg`

Notable functional changes:
- Deed 0xDEED048 (`15thAnniversaryPainting`, unfinished here and in ModernDistro: blank `BuildCFG`, not handed out anywhere) is now `AnniversaryPaintingDeed`, with `BuildCFG :deed:built/anniversaryPainting`, `VanityCost 10` and `VanityCategory Misc`. No crafting recipe.
- `rewards.cfg`: `AnniversaryPainting`, 360 points (10 tokens x 36).
- The deed places 0xAED9 (south) or 0xAEDA (east). `use.src` shows the 20 pictures for that facing and sets `painting.graphic`; the objtype never changes, so the facing is kept. Permission comes from `DecoFindHouse` and `DecoItemAllowed` in `:interiordecorator:decoratorpanel`, checked before the menu opens and again on every click. The script detaches, reserves the painting, and the items set `RequiresAttention 0`.
- The four-piece painting in the same art (0xAEF7-0xAEFE) has its own deed, 0xDEED1EA `LargeAnniversaryPaintingDeed`, at the same token and point price. It is an ordinary multi-piece deed with no use script.
- `.redeed` stores the chosen picture on the deed as `PaintingPicture` (the south graphic) and `deed/use.src` puts it back for the facing chosen. Release on the house sign makes a plain deed, so the picture is lost there.

Expected impact:
- A new token and Bulk Order point sink that players can restyle in place.

---

### 10. Calls that left out the realm (old britannia map)

A script checked all 2,929 calls to engine functions whose realm defaults to `britannia`, the unused old map. These are the ones that could affect play.

Files involved:
- `pkg/systems/playervendor/playermerchant.src`
- `scripts/misc/logoff.src`
- `scripts/include/housing.inc`
- `pkg/multis/staticHousing/sign/control.src`
- `pkg/multis/staticHousing/sign/destroy.src`
- `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src`
- `pkg/multis/boat/multi/listener.src`
- `pkg/systems/combat/dualplanaronhit.src`
- `pkg/systems/combat/earthFuryOnHit.src`
- `pkg/systems/combat/earthFuryScript.src`
- `pkg/systems/combat/waterFuryOnHit.src`
- `pkg/systems/combat/waterFuryScript.src`
- `pkg/opt/GMItems/warfork_usescript.src`
- `scripts/include/npccastspells.inc`

Notable functional changes:
- `playermerchant.src` `Follow`: the catch-up teleport (owner more than 20 tiles away) passes `mmaster.realm`.
- `logoff.src`: a player who leaves during a PvP arena duel goes to 754,1479,-28 ilshenar, the exit `pvp.src` uses; was 5507,1653 britannia.
- `housing.inc` `GetHouseMobiles`: passes `hsign.realm`. It always came back empty, so `reveal` in static houses found nobody and the demolish paths never reached their vendor code.
- That vendor code killed the NPC, which wipes its stock through `zapstorageareas` in `death.src`. New `CloseVendorsInHouse(hsign)` sends each vendor (human, elf, gargoyle) the `pm_force_fire` event instead, so it runs `HandleMerchantClosure` and pays the owner's bank or escrow. Used by `demolish`, `destroy.src` and `removeStaticDeed.src`.
- Static house `reveal` skips anyone with a cmdlevel.
- Realm added to `PlayStationaryEffect` in `dualplanaronhit` (9 calls), Earth and Water Fury (hit and on-hit), and `SpecialGustOfAir`. In `warfork_usescript.src` the realm sat in the explode slot, so the call failed.
- `listener.src`: sea creature height read from the boat's realm.
- The carpet deed (`carpet.inc`) had the same fault and is fixed with the house deed fixes.
- Left alone: staff `.home`, the champion reject pads, the serpent pillars, and scripts nothing uses (`chaoseffects.inc`, `timedmoongate.src`, `mainloopraider.inc`, `loot.inc`, `creature_spellcast.inc`, `pvp2vs2.src`, `deathvortex.src`, the disabled trash barrel command).

Expected impact:
- Following vendors, arena leavers and static house vendors no longer disappear to a map nobody can reach.

---

### 11. NPC vendor stock compared with ZH2.5

Files involved:
- `config/mrcspawn.cfg`
- `pkg/items/lighting/config/itemdesc.cfg`
- `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`
- `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg`
- `pkg/opt/spawnpoint/spawnpointmanager.src`
- `config/npcdesc.cfg` (a comment on the `barber` template)
- `pkg/std/tinkering/itemdesc.cfg`

Notable functional changes:
- `mrcspawn.cfg` came from ModernDistro on 2025-12-29 and held 74 item names that don't exist here. `SpawnItem` skips those without an error. 21 now point at the real item (`NorseHelm` -> `NoseHelm`, `LesserHeal` -> `LightHealPotion` and so on); the rest are removed: 33 gem names, 9 `decweap`, `statue1-5`, `bust`, `TinkersToolKit`, `wedgeOfCheese`, `CocoaPulp`, `board`. `sledgehammer` is removed too.
- `Leather` listed `LeatherSleeves` twice; the second is now `StuddedSleeves`.
- New product groups: `IronOnly`, `Seeds`, `BakerTools`, `KeysAndDice`, `TravelTools`, `CarpenterBasics`, `TinkerWoodTools`, `ScribeTools`, `BlankBooks`, `TableDrinks`. Goods for a single vendor go there when its existing group is shared. New merchant type `SpellbookSalesman`.
- `Blacksmith` drops `Armor`, `Ingots` and `Bandages` for `IronOnly`. It still buys armor from players. `Bandages` (buy and sell) moves to `Provisioner` and `Innkeeper`.
- `ShortCandle`, `FatCandle` and `CandleLit` get the ZH2.5 prices; they had none.
- Sledge Hammer (0x0fb4, tinker-made) gets `Script :blacksmithy:make_blacksmith_items`, the Smithy's Hammer script. It was decoration with no use.
- Barber retired: 6 spawn points removed from the `decoratefacets` files, and `RemoveRetiredPoints` in `spawnpointmanager.src` removes the points and barbers already in a world at startup. The template stays, because the engine refuses to load a world that holds an NPC without one.
- Not brought back, by choice: town maps, decorative weapons, the miner's weapons, raw meats at the inn.

Expected impact:
- Farming, cooking and other basics can be bought again. A vendor already in the world refreshes at its next hourly restock.

### 12. Slayer weapons stop piercing, Bane ores

Files involved:
- `pkg/systems/combat/slayerscript.src`
- `pkg/systems/combat/include/hitscriptinc.inc`
- `pkg/systems/crafting/include/craftingfunctions.inc`
- `pkg/packethooks/megacliloc/itemdata.src`
- `pkg/std/blacksmithy/blacksmithy.cfg`

Notable functional changes:
- `slayerscript.src` no longer passes `piercing = 1` to `RecalcDmg`. That flag skipped `GetShieldAbsorption`, `ArAbsorptionCalc` and `CheckEquipmentDamage` on every hit, whatever the target's `Type`, in PvP too. The script now does the same as `mainhit`. The multiplier itself is unchanged (`GetSlayMultiplier` in `RecalcPhysicalDmg`: x2, x1.5 for `Human` against players).
- It applies to every item with that hit script: loot slayers, ores with a `SlayType` (`ApplyMaterialProperties` sets the script), and the fixed items 0x7581, 0x7586, 0xda14 and 0xda16. `piercingscript` and `voidscript` still pierce.
- New ore key `Bane <element>` in `blacksmithy.cfg`: Ice Rock Fire, Orichalcum Water, Black Dwarf Air, Peachblue Earth, Silver Rock Necro, Dark Pagan Holy. `ApplyMaterialProperties` copies it to the weapon as CProp `Bane`; armour ignores it.
- New `GetBaneMultiplier( weapon, defender )` in `hitscriptinc.inc`: x1.5 (`BANE_MULTIPLIER`) when the defender is an NPC with `<element>Protection` of 100 or more, its own element under the defence-profile rule. `RecalcPhysicalDmg` uses the higher of the slayer and Bane multipliers, so they never stack. Astral weapons don't use it.
- Tooltip line "Bane of <element> creatures: 1.5x damage".

Expected impact:
- Slayers lose what the target's armour blocks: 20% at AR 80, 30% at AR 180, 45% at AR 400.
- On 2026-12-15, 306 of 1,550 NPC templates had 100 or more protection in at least one element: Necro 124, Fire 90, Earth 84, Water 53, Air 52, Holy 21.

### 13. Broodkin rework, part one

Files involved:
- `config/npcdesc.cfg`
- `config/equip.cfg`
- `config/nlootgroup.cfg`
- `config/corpses.cfg`
- `config/names.cfg`
- `config/animxlate.cfg`
- `pkg/systems/combat/config/itemdesc.cfg`
- `pkg/systems/combat/config/swingactions.cfg`
- `pkg/systems/combat/config/hitscriptdesc.cfg`
- `pkg/systems/combat/config/onhitscriptdesc.cfg`
- `pkg/opt/spawnpoint/config/groups.cfg`
- `pkg/opt/areaspawner/config/areagroups.cfg`
- `pkg/opt/areaspawner/include/areaspawner.inc`
- `pkg/std/snooping/stealme.cfg`
- `pkg/std/snooping/snooping.src`
- `pkg/std/treasuremap/guardians.cfg`
- `pkg/std/tracking/tracking.src`
- `pkg/std/blacksmithy/blacksmithy.cfg`
- `pkg/opt/rituals/rituals/racialTheurgy.src`
- `pkg/packethooks/megacliloc/itemdata.src`
- `pkg/systems/combat/include/hitscriptinc.inc`
- `pkg/systems/combat/raceresistonhit.src`
- `scripts/ai/main/killpcsloop.inc`
- `scripts/ai/main/dumbkillpcsloop.inc`
- `scripts/ai/combat/healercombatevent.inc`
- `scripts/ai/combat/spidercombatevent.inc`
- `scripts/ai/combat/npcabilities.inc`
- `scripts/ai/setup/modsetup.inc`
- `scripts/include/randname.inc`
- `scripts/include/randname_util.inc`
- `scripts/include/starteqp.inc`
- `scripts/misc/death.src`
- `pkg/systems/combat/coilhit.src` (new)
- `scripts/ai/main/feud.inc` (new)
- `scripts/ai/setup/nameoption.inc` (new)
- `scripts/misc/deathswarm.src` (new)

Notable functional changes:
- `sTerathan` and `sOphidian` are one type, `sBroodkin`: 17 slayer types become 16. `CurrentSlayType` (`hitscriptinc.inc`) maps the old words on existing weapons (`SlayType`) and armour (`ProtectedType`). Enchantments 25 and 26 both give Broodkin, so it drops as often as the two did together. The `WhoKnows` slayer rolls 1 of 16.
- `npcdesc.cfg`: 109 Broodkin templates in four families (48 rebuilt, `insect_lord` as `insectlord`, 60 new) plus 4 retired ones. 18 moved in from other types. The retired `mosquitos`, `terathaneldermatriarch`, `red_solen_queen` and `insect_lord` are in no group; they stay because the engine refuses to load a world that holds an NPC without a template.
- 80 new NPC weapons, 0x3887F to 0x388CE; 15 older ones rebuilt under their old objtypes. Loot groups 900 to 1000, one per monster that drops loot.
- Area and spawnpoint groups 900-908 Terathan, 910-918 Ophidian, 920-928 Red Solen, 930-938 Naga, 940-948 Black Solen. The old groups 1000-1004 (area) and 63, 64, 76, 207, 208 (spawnpoint) are gone or switched off. The moved monsters left spawnpoint groups 204, 214 and 215 and area groups 600, 601, 804 and 1702; the mixed dungeon groups 67, 70, 75 and 111 to 113 keep theirs.
- Treasure guardian `creature36` is the Terathan Matriarch. `creature39`, the Solen Destroyer, is a tier 7 monster now, no longer a boss.
- New CProp `Feud` and `ai/main/feud.inc`: `redsolen` against `blacksolen`, `terathan` against `ophidian`. `killpcsloop.inc` and `dumbkillpcsloop.inc` attack a rival that comes into range when no player or pet is in sight. `get_help` no longer calls rivals, or bystanders into a feud. Healers skip rivals.
- `death.src`: a corpse with `Feud`, no player on its `Hitlist` and a rival as killer gets `noloot` and no paragon chest. CProp `DeathSwarm` (10 gazers) starts `misc/deathswarm`.
- `NameOption` lines (`ai/setup/nameoption.inc`): one is picked per NPC at its first start. `names.cfg` list 13 holds snake names for six snakeman and naga bodies.
- CProp `ThrallTemplate`: `Thralls` can call a template other than `seekerthrall`.
- New hit script `coilhit`: `ChanceOfEffect` % of hits hold the target for 2 seconds for 1.5 times damage; Free Action blocks it.
- Swing entries for bodies 728, 1293, 1644 and 1645.

Expected impact:
- The abilities, the envoys and the standing follow in theme 13.

### 14. Broodkin abilities, envoys, quests and standing

Files involved:
- `config/npcdesc.cfg`
- `config/command_synopses.cfg`
- `scripts/ai/combat/npcabilities.inc`
- `scripts/ai/combat/fight.inc`
- `scripts/ai/main/feud.inc`
- `scripts/ai/titlemaster1.src`
- `scripts/include/damages.inc`
- `scripts/misc/death.src`
- `scripts/misc/chrdeath.src`
- `pkg/opt/quests/config/quests.cfg`
- `pkg/opt/quests/include/queststate.inc`
- `pkg/opt/quests/include/questnpcgump.inc`
- `pkg/opt/areaspawner/include/areaspawner.inc`
- `pkg/opt/broodkin/pkg.cfg` (new)
- `pkg/opt/broodkin/itemdesc.cfg` (new)
- `pkg/opt/broodkin/egg.src` (new)
- `pkg/opt/broodkin/eggsmash.src` (new)
- `pkg/opt/broodkin/web.src` (new)
- `pkg/opt/broodkin/webcut.src` (new)
- `pkg/opt/broodkin/cavein.src` (new)
- `pkg/opt/broodkin/rift.src` (new)
- `pkg/opt/broodkin/brooddeath.src` (new)
- `pkg/opt/quests/neststudy.src` (new)
- `pkg/opt/quests/config/itemdesc.cfg` (new)
- `pkg/opt/quests/questlogs/BroodkinQuests.md` (new)
- `pkg/opt/quests/include/questmapgump.inc`
- `pkg/opt/quests/include/questdebuggump.inc`
- `pkg/opt/quests/include/questjournal.inc`
- `pkg/opt/quests/textcmd/gm/questmap.src`
- `pkg/opt/quests/textcmd/test/queststate.src`
- `pkg/opt/quests/textcmd/gm/questkill.src` (new)
- `pkg/opt/quests/textcmd/gm/setstanding.src` (new)
- `pkg/opt/quests/ai/broodkinenvoy.src` (new)
- `pkg/opt/quests/textcmd/player/standing.src` (new)
- `pkg/opt/quests/include/queststanding.inc` (new)
- `pkg/opt/quests/include/questtemplatekill.inc` (new)
- `scripts/ai/combat/broodabilities.inc` (new)
- `scripts/include/brooddamage.inc` (new)

Notable functional changes:
- CProp `Tricks` on a template is a comma separated list of abilities. `ai/combat/broodabilities.inc` runs them from the ticks in `npcabilities.inc`; its header documents all 34. 51 templates carry one or more, 28 of them only `panics` (Solen run from the Hivebreaker).
- `ApplyTheDamage` calls `BroodDamageDealt` for NPC attackers and `BroodDamageTaken` for defenders with CProp `BroodHook` (`include/brooddamage.inc`): immunity and half damage while helpers live, the Knight-Errant's 40% share, the damage tally, Judgement and Balance.
- New package `broodkin`: Solen eggs (0x4000D2), the Matriarch's web (0x4000D3), cracked ground (0x4000D4), the rift and cave-in scripts, and `brooddeath`, which `death.src` starts for every Broodkin corpse and `chrdeath.src` for a player. None of those three items are saved.
- Standing: dictionary CProp `FeudStanding` on the player, one number per side (`quests`, `include/queststanding.inc`). `FeudFriend` in `feud.inc` makes `Fight()` return for a player at 700 or more. The hit list starts a two-minute grudge for the whole side. Ability targets skip friends as well.
- Kill credit: 1, or 5 from tier 5 and 50 from tier 8. Monsters called up by another one (`LeaderSerial`) count for quests only.
- Everything about the quests and the standing is in the `quests` package; `broodkin` holds the fight abilities. `questlogs/BroodkinQuests.md` describes it.
- Quest package: `StandingSide`, `MinStanding`, `StandingReward`, `BringItem` / `BringAmount` / `BringText`, and the objective kinds `KillTemplate` and `Event`. Quests 200 to 207 and 210 to 217.
- Staff helpers: `.questmap` and `.queststate` have pages (48 quests ran off the screen), open at a given quest id and know `BringItem`, `MinStanding` and the new `PlaceObjtype`; `.queststate` shows the four standings. New `.questkill` and `.setstanding`. The quest journal shows items to bring and has pages: 3 active or 17 finished quests each.
- Four envoy templates (`envoyredsolen`, `envoyblacksolen`, `ophidiandelphi`, `naturalist`) with one AI, `:quests:ai/broodkinenvoy`. Staff place them, and the Terathan nests (0x4000D6, `.create terathannest`) for quest 213.
- Champion titles are kept in CProp `FeudTitles` and offered by the Skill Title Master.
- 36 ratman templates have `NameOption` titles. A paragon's tag and a name set in the area spawner are kept.

Expected impact:
- Nothing to find in the world until staff place the four envoys and at least three nests.

### 15. Review fixes

Files involved:
- `config/equip.cfg`
- `pkg/items/containers/commands/player/flip.src`
- `pkg/items/deed/commands/player/redeed.src`
- `pkg/items/deed/deed/use.src`
- `pkg/items/deed/include/carpet.inc`
- `pkg/multis/customhousing/include/house.inc`
- `pkg/multis/customhousing/include/housefixtures.inc`
- `pkg/multis/customhousing/scripts/customhousedeed.src`
- `pkg/multis/house/banwatch.src`
- `pkg/multis/house/include/multihouse_settings.inc`
- `pkg/multis/house/include/transferconsent.inc` (new)
- `pkg/multis/house/multiDeed/changeOwner.src`
- `pkg/multis/house/multiDeed/use.src`
- `pkg/multis/house/multiSign/control.src`
- `pkg/multis/house/multiSign/use.src`
- `pkg/multis/staticHousing/commands/gm/removeStaticDeed.src`
- `pkg/multis/staticHousing/commands/gm/staticDeed.src`
- `pkg/multis/staticHousing/include/housepanel.inc`
- `pkg/multis/staticHousing/include/housereset.inc`
- `pkg/multis/staticHousing/lockunlock.src`
- `pkg/multis/staticHousing/sign/control.src`
- `pkg/multis/staticHousing/sign/destroy.src`
- `pkg/multis/staticHousing/sign/use.src`
- `pkg/opt/GMItems/warfork_usescript.src`
- `pkg/opt/MagicWands/magicwands.src`
- `pkg/opt/broodkin/brooddeath.src`
- `pkg/opt/broodkin/cavein.src`
- `pkg/opt/broodkin/egg.src`
- `pkg/opt/broodkin/eggsmash.src`
- `pkg/opt/broodkin/rift.src`
- `pkg/opt/broodkin/webcut.src`
- `pkg/opt/earth/bookofearth.src`
- `pkg/opt/holybook/holybook.src`
- `pkg/opt/necro/codexdamnorum.src`
- `pkg/opt/quests/config/quests.cfg`
- `pkg/opt/quests/include/queststanding.inc`
- `pkg/opt/songbook/songbook.src`
- `pkg/opt/songbook/songscroll.src`
- `pkg/opt/spawnpoint/spawnpointmanager.src`
- `pkg/std/spells/scroll.src`
- `pkg/std/treasuremap/guardians.cfg`
- `pkg/systems/playervendor/include/escrow.inc`
- `scripts/ai/combat/broodabilities.inc`
- `scripts/ai/combat/spellcombatevent.inc`
- `scripts/ai/setup/nameoption.inc`
- `scripts/include/brooddamage.inc`
- `scripts/include/furnituredeed.inc` (new)
- `scripts/include/housesigngump.inc`
- `scripts/include/housing.inc`
- `scripts/misc/customhousecommit.src`
- `scripts/misc/death.src`

Notable functional changes:
- The whole patch was reviewed. Every fix, with what it did before and why, is in `ainotes/code-review-fixlog-20261215.md`; the exact changes are in the `.diff` next to it.
- `include/furnituredeed` `FurnitureToDeed( who, item, empty_it )` replaces six copies of "furniture back into its deed". Use it for any new release path.
- `:house:transferconsent` `NewOwnerAccepts( oldowner, newowner, sign )`: the sign transfer of classic and custom houses asks the new owner first, for 60 seconds. A house deed in a trade is not asked about.
- `:house:multihouse_settings` `IsActiveGuildHouseMulti( house )`: refuses a transfer of a guild house.
- `STH_ReturnToMarket( sign, why, last_try := 0 )` runs for one script at a time (`#EmptyingBy`) and leaves `Emptying` set while something can't be packed; `sign/control.src` tries again.
- Rule for new scripts: `who.weapon` is never empty. Somebody unarmed returns the one `fists` object the whole server shares. Read gear with `GetEquipmentByLayer` before writing to it.

Expected impact:
- No config or data migration. `TurnBase`, `BroodDug` (NPC) and `BroodFast` (weapon) are new saved CProps.

### 16. Custom houses

Notable functional changes:
- `include/housefixtures` sets up doors (`LockID`, locked) and the teleporter tiles 0x181D-0x1828 (`DestX` and so on, `teleporterwalk.src`). The engine calls the `CloseCustomHouse` hook on close and disconnect but not on a commit, so `customhousecommit.src` calls it too.
- Billing starts from the tiles of the foundation (`customhouse_baseparts`), counted from the house itself. The refund leaves them out.
- `include/housedesign`: the design tool, the house sign and the decorating panel exclude each other. `CustomizingHouse` on the player survives a crash; `logon.src` moves them out of the house.
- `designhooks.src` + `uopacket.cfg` hook four subcommands of packet 0xD7. Add (0x06), whole staircase (0x0D, a multi id) and Roof (0x13) refuse anything that is not in `config/designpieces.cfg`; Add also keeps floor tiles (`config/designfloors.cfg`) off the border; Erase (0x05) works on the steps row.
- `designpieces.cfg` (2,638 pieces, 431 roofs and 74 staircases) and `designfloors.cfg` are made from the client's own lists. Make them again when the client's `walls`, `doors`, `floors`, `misc`, `stairs`, `teleprts` or `roof` lists change, or new pieces are refused.
- Size menus, types and prices come from one list in `customhousedeed.src`. Tile set flags now include Time of Legends.

Expected impact:
- A changed client can no longer build with arbitrary pictures. Scripts see custom house tiles as scenery, so a fake tree or forge could be used.

### 17. Building rules and bans

Notable functional changes:
- `:house:placement` `GetHousePlacementBlock( who, housetype, where )` is the one check for classic and custom deeds. The old farmland and road checks compared `Hex()` text with numbers and never blocked.
- `banwatch.src`, started by `runalways.src`, checks banned players every 3 seconds, only for signs with a ban list. `walkOn.src` finds the sign through the multi and works for every house type. Ban tiles are no longer made; old ones are removed when their sign loads. Keep their itemdesc entries: a saved item without one stops the server from loading.
- `include/housevendors`: all three player vendor templates are recognised.

### 18. Static houses and escrow

Notable functional changes:
- `.staticdeed` is rebuilt on a house finder (`include/housefinder.inc`, `housepanel.inc`, `config/housetiles.cfg`): one click finds all levels of a building. `.housefinder` shows the same without saving.
- `include/housereset.inc`: `STH_ReturnToMarket` empties a house into escrow and puts it up for sale. Used by giving up, decay, `.removestaticdeed` and the destroy script. Transfer deeds are gone.
- `STH_RecountLimits` works out the free lockdowns and secures from what is really fixed in place.
- Escrow functions are shared (`:playervendor:include/escrow`) by vendors, hirelings and houses. House packages expire after a year (`escrowsweep.src`). A storage root item is filed under its name: never rename one.

### 19. Monster test bed

Notable functional changes:
- The first full run through it found three small faults, fixed: `mainhit.src` and `Resisted` (`spelldata.inc`) printed a script error when the attacker had died in the middle of a swing or a spell (no damage before or after), and the Solen egg was called "an Solen egg".
- New package `testbed` and player command `.testbed`. Staff: `.testbed build <family>`, `remove <family>`, `respawn`, `list`. Families are the label prefixes in `areagroups.cfg`, plus `broodkin`, `solen` and `gazers`.
- It uses the empty `britannia` map: squares of 226 x 226 tiles with 49 tiles of void between them, 24 pens and a center to a square. The map files are not changed. Everything placed carries CProp `TestBed`.
- A monster is back 5 minutes after its death (`TB_RESPAWN_MINUTES`). Each pen keeps the time it was built with: remove and build a family to change it.
- `keeper.src` runs every 3 seconds, only in squares with a player: a monster outside its pen goes back in, and gate names show up close by.
- `areas.cfg` has 99 new areas on `britannia` ("Test Bed Main Center", "Test Bed 1", "Test Bed 1 Center" and so on) and `regions.cfg` the same as regions of type City, so no houses. `golocs_by_id.cfg` is generated from both.
- A package's `start.src` runs to its end before anybody can log in. A loop in it stops the whole server from starting; launch a separate script from it.
- Healers everywhere, not only in the test bed: `daves_healer.src` anchored at the spot it stood on when its script started, so every restart moved its post. `AnchorToSpawnpoint( me, leash, leash_psub )` (`include/anchors`) anchors at the spawnpoint (CProp `Anchor`) and puts a strayed healer back; the leash is 5 tiles. Merchants and animal trainers went back to their spawnpoint already.

Expected impact:
- **Staff have to do two things:** build the families, and set the rules with `.areas britannia`. Suggested: the main center and the "Center" areas Safe, No Looting and No Marking; the numbered squares No PK, No Looting and No Marking. Never make a numbered square Safe: monsters don't fight back in a safe area.
- To close it for players, mark "Test Bed Main Center" Forbidden.

### 20. Live clothing and dragon armour

Files involved:
- Items: `pkg/std/tailoring/itemdesc.cfg` (18 pieces), `pkg/systems/combat/config/itemdesc.cfg` (5 dragon pieces)
- Recipes: `pkg/std/tailoring/tailoring.cfg`, `pkg/std/blacksmithy/blacksmithy.cfg`
- Lists: `scripts/include/itemutil.inc`, `pkg/std/tailoring/tailoringfunctions.inc`, `pkg/opt/guilds/include/guildconstants.inc`
- Try-on: `pkg/opt/alryc/config/itemdesc.cfg`, `pkg/opt/alryc/config/testclothing.cfg`, `pkg/opt/alryc/textcmd/test/testclothing.src` (all new)

Notable functional changes:
- 23 pieces of the live shard (ZH2.5) that had no itemdesc here, with the objtype, name and stats of live: dragon armour 0x2641, 0x2643, 0x2645, 0x2647, 0x2657; samurai clothes 0x2782, 0x2783, 0x27E4, 0x279A to 0x279C, 0x27A0, 0x27A1; elven clothes 0x3172 to 0x317A; checkered shirt 0x25EA.
- `nlootgroup.cfg` (`NormalArmor`, `Clothes`) already named them, so a pick on one dropped nothing. No loot change was needed.
- New recipes. Dragon armour has the ingots and skill of live (category "Armor - Dragon"). The clothes were loot only on live; they cost a bit more cloth and skill than the plain piece of the same slot (categories "Samurai Clothes", "Elven Clothes", "Shirts").
- Dragon armour counts as platemail in `GetPlatemailArmorGraphics` (class limits) and is in `IsMetalEquipment`. `IsHat` knows the elven glasses, `IsHelm` the dragon helm. The clothes are in the guild uniform list `CLOTHING`.
- `.testclothing` (Developer): a chest at your feet with every piece in named bags. Besides the 23 it holds 144 wearable pictures the client has but no item used, defined in `pkg/opt/alryc`. Those are for trying on only: no loot, no recipe, not sold, placeholder AR and hit points, and no class limits yet.

Expected impact:
- The armour and clothes loot groups give something on every pick.

### 21. Platemail legs and short spears (tiledata, not in the repo)

Notable functional changes:
- The client's `tiledata.mul` of 2026-12-15 puts platemail legs (0x1411, 0x141A) on layer 24 instead of 4, and short spears (0x1402, 0x1403) on layer 1 instead of 2, as on live. All items with these pictures follow.
- No script changed. `ShortSpear` already said `TwoHanded 0`, and the scripts that look at leg armour handle both layers.
- `mul/` and `config/tiles.cfg` are not in git. Every server needs the new `tiledata.mul` in `mul`, then `uoconvert tiles` and `tiles.cfg` copied to `config`. No realm has to be rebuilt.

Expected impact:
- A character wearing platemail legs and elemental legs finds one of the two in the backpack after the change.
- Dragon leggings are on layer 24 here, on live on 4: they can't be worn together with platemail legs.

### 22. Character import from live

Files involved:
- `pythonscripts/_import_character_bundle.py` (new)

Notable functional changes:
- Puts one character from a ZH2.5 save, extracted with that repo's `_extract_character_bundle.py`, into a stopped server's `pcs.txt`, `pcequip.txt` and `accounts.txt`. Dry run unless `--write` is given; the three files are copied first. `--prepare` saves a converted character as a package that needs neither repo.
- Items are matched by itemdesc name. What ZH3 does not have is left out and listed. Runebooks, keys, talismans and guild uniforms stay behind.
- Colours are translated by comparing the two clients' `hues.mul`: 1,156 numbers look different in the ZH3 client.
- `britannia` becomes `britannia_alt`. Timers and links to things that stay on live are erased. Serials already in use are replaced.
- `--raise-skills Tactics,Throwing` gives a live Thief the two class skills that differ here, with their cap. `--leave-out` leaves containers behind by serial.

Expected impact:
- No player-visible effect by itself. It is a staff tool, run by hand.

### 23. Before this patch goes on the beta server

- **The server does not start while a saved NPC's template or script is gone** ("Error loading NPCs"). A rehearsal with the beta save of 2026-12-04 found 86 monsters of 20 renamed or removed templates (old ratmen, beholders, gazers, elementals and others) and 8 shrine lords with the script names from before 3.1.8. Take those monsters out of `npcs.txt` and `npcequip.txt`, with everything they carry, and set the shrine lords' `Script` to `:shrinelords:ai/shrinelord`. With the 3.1.8 step `_remove_old_admin_datafiles.py` also done, that save started.
- Update `tiledata.mul` and `tiles.cfg` (section 21).
- Build the test bed families and set the area rules (section 19). Place the envoys and nests (section 14).

---

## Validation Notes

- Diff range: `git diff --name-status 84ec44e 829fd77` for the house limit (1 file); the four notes documents added in `655d6cd`; `git diff --numstat` of the working tree before each of the two later commits (11 files, then 9).
- Branch `Patch-3.2.0` was created from `origin/develop` at `829fd77` with a clean working tree.
- The house limit changed no scripts. For `988d1b8`, `interiordecorator.src` and `flip.src` compiled with `scripts\ecompile.exe -b -r`: 0 errors, 0 warnings. For the panel commit, a forced full compile (`scripts\ecompile.exe -b -r -f`, 1436 scripts) gave 0 errors and 4 warnings, all the known `townsfolk.inc` `HALT_THRESHOLD` warning, reported once for each of the 4 scripts that include it. The `RotateTo` audit was a script that read every `itemdesc.cfg` and followed each chain. The server reads the setting from the config file; restart it (or unload the cached config) before testing.
- Spell and skill fixes: `scripts\ecompile.exe -b -r` compiled 418 scripts, then 468 after the two-class and Fright changes, each time with 0 errors and 0 warnings.
- Gazers and review fixes: a forced full compile (`scripts\ecompile.exe -A -b -f -w`) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings.
- Ratkin and Elementals: config only. A script read `npcdesc.cfg` and `equip.cfg` back against the previous commit: only the 113 Ratkin and Elementals templates and the 8 gazers changed.
- Container rate, crafting menu fixes, Anniversary Painting, wrong-map fixes and the spawn point clean-up: a forced full compile on 2026-12-15 (`scripts\ecompile.exe -A -b -f -w`, 1425 scripts) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings. A script resolved every `mrcspawn.cfg` name against the itemdesc files: all exist.
- Slayer, Bane and Broodkin changes: a forced full compile on 2026-12-15 (`scripts\ecompile.exe -A -b -f -w`, 1442 scripts) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings. A script also checked every gear set, weapon, loot group and spawn name the new templates use, and looked for name clashes in the 468 scripts that include one of the new files. Every quest target, quest giver and ability word was matched against the templates.
- Review fixes: a forced full compile on 2026-12-15 (1442 scripts) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings. Config files were checked block by block with scripts.
- Live clothing, character import: a forced full compile on 2026-12-16 (1447 scripts) gave 0 errors and only the 4 known `HALT_THRESHOLD` warnings. A script checked that each of the 23 pieces is defined once and has one recipe, and that every loot name has an item. Three don't, all older than this patch: `ArtisansHammerofSignus` and `MassShuriken` (`GMWeapon`) and `Questtoken`; a pick on one drops nothing.
- Character import: 16 live characters were imported into a copy of the server, logged in, saved and compared. No item or class level was lost. Seen in the real client for the first ones.
- Platemail legs and short spears: confirmed in the real client on 2026-12-15.
- Crafting menu speed (2026-12-16): read against the engine source only. Not compiled and not tested in game yet.
- Not tested in game, unless it says so. Checks owed:
  - Crafting menus beside a full Omega Cache: every menu shows the right amounts; pick another material, then Make Now and Make Max; without plain material the recipe starts on the one you have most of; 5 Balrog hides in the cache count as 5; with the cache turned off by `.cache autodraw` only the backpack counts.
  - Live clothing: `.testclothing`, put on one piece of each bag as a man and as a woman. Smith a dragon breastplate and sew a kimono and elven boots. Order a guild uniform of a new piece.
  - Test bed: run in a copy of the server with an empty world and a test client on 2026-12-15. Building ratkin, gazers and broodkin, travel, pads, gates, line of sight over the fence both ways, a fight, dying, an escaped monster going back, the respawn timer (10 minutes then, 5 now), `respawn`, removing, and a save and restart all worked. 22 monsters with abilities (21 bosses and specials of the Broodkin and the Eye Tyrant Matriarch) were each fought for about half a minute without a script error left. Still owed in the real client: how it looks, and shooting over the fence.
  - Custom house design check: run in the same server copy on 2026-12-15 with a test client. A wall, a floor, a staircase and a roof piece went in; a forge, a tree, a floor tile on the border, two foreign multis and a forge sent as a roof were refused, and the design kept none of them. Erase and commit worked.
  - Custom house: place one piece from every menu of the design tool (walls, doors, floors, stairs, roofs, misc, teleporters). None may be refused.
  - Furniture: release and `.redeed` a chest with things in it, a locked chest, a dyed carpet and an Anniversary Painting, in all three house types; `.redeed` with a full backpack (refused, nothing lost).
  - Static house: lock down, release, secure and unsecure from the sign. Give a house up while somebody uses a chest in it (it stays closed and goes on sale later). Keep the sign window open on a second character meanwhile (it closes).
  - Custom house: buy an 11x7 foundation, open the design tool and commit without a change (no charge). Add one tile (500 gold).
  - Transfer a guild house (refused) and a normal one, from the sign (answer yes, answer no, and let the minute pass) and with the deed.
  - Scrolls: double-click two attack scrolls quickly (the second is refused). A wand in an anti-magic area (charge kept, and the next book spell costs reagents).
  - Quest 205: hand in 200 iron ore. Strike a fire egg with a water weapon (it bursts and hurts the queen).
  - Broodkin: spawn area groups 920 and 940 near each other while hidden (the hives fight; a Solen killed by the rival drops nothing); appear (they come for you). Kill one a rival had wounded (it drops loot).
  - Broodkin: spawn three Nagini (names differ) and five Solen Workers. Hit an Insect Lord with an old Terathan Slayer (double damage, tooltip says Broodkin).
  - Broodkin abilities: each boss once. Solen queens: an egg hatches after 10 seconds, smash one first. Matriarch: cut a webbed friend out. Hierophant: no damage while a serpent lives. Justicar: half of the judged player's damage comes back. Broodlord: half damage while a broodling lives. Destroyer: comes back up after digging in, also when its target leaves.
  - Wars: place the four envoys, say "quest" and "standing". Do one quest of each kind (kill, bring items, eggs, nests, the Avenger's arms) and check `.standing` on both sides. Use `.questkill` to skip the grind and `.setstanding redsolen 700`: that side ignores you, strike one and they all attack, two minutes later they stop.
  - Broodkin: kill a Gazer (two swarms, gone after 20 seconds, no loot). Kill a Seeker Thrall (none).
  - Broodkin: `.action 4` and `.action 5` on bodies 728, 1293, 1644 and 1645.
  - Slayer weapon: hit an armoured monster of another type with it and with the same plain weapon (same damage now); hit the slain type (double).
  - Bane: smith a Dark Pagan weapon (tooltip "Bane of holy creatures"), hit a monster with 100 or more holy protection and one without. Smith an Iron weapon (no Bane line) and Dark Pagan armour (no Bane).
  - Ratkin and Elementals: hit a Fire Elemental with fire (no damage, it heals a little) and the Cinder Lord with fire (heals). Spawn five Ratman Cleavers and check with `.info` that armour and protections differ and are whole numbers.
  - Containers: sort a backpack by hand at normal speed (no refusals); a fourth lift within a second is refused.
  - Crafting menu: in Tailoring and Carpentry, open a recipe on page 2 or later of a late category and press Back (same category and page; the page arrows still go to the right pages).
  - Vendors: open the farmer, alchemist, provisioner, innkeeper, blacksmith and spellbook seller. Buy one restored item from each.
  - Sledge Hammer: double-click it near a forge and anvil (smithing menu opens), and away from them (refused).
  - Barbers: after a restart the log says "Removed N retired barber spawnpoints." and the barbers are gone.
  - Vendor: tell one to follow, get more than 20 tiles ahead (it appears beside you).
  - Arena: log out mid-duel, log back in (Ilshenar, arena exit).
  - Static house with a stocked vendor and gold in it: demolish the house (the stock and a cheque are in the owner's bank). Hide inside and say "reveal thyself" (revealed; hidden staff are not).
  - Hit effects of Dual Planar, Earth Fury and Water Fury show on the ground.
  - Rose Rug: place one facing South and one facing East.
  - Anniversary Painting: buy the deed for 10 tokens and redeem one for 360 points. Hang one each way, change the picture several times, move it with the decorating panel, then `.redeed` it and hang it facing the other way (same picture). A visitor without permission is refused. The picture is still there after a restart.
  - Large Anniversary Painting: hang one each way and check that the four pieces line up; move it with the decorating panel (all four move).
  - House limit: place a third house on one account (allowed), and the sign's house count reads "of 50".
  - Panel (`.decorate` and the interior decorator) in a deed, a custom and a static house: target a player, a door, a movable item and a house teleporter (all refused). Walk a lockdown to the wall and raise it to the top floor (refused one step short of leaving). Move a bed (both halves move). Turn a chest and a chair. Pick another item. Walk out of the house and press an arrow (panel stops). A friend with lockdown permission can decorate; one without cannot.
  - `.flip`: turn a movable chest, a scarecrow and an animal trophy; a locked-down item is refused with the decorator hint.
  - `.house`: opens the sign from a back room in each house type; outside a house it refuses.
  - Sign gumps: with the sign open, and with House Management open, double-click the interior decorator (it opens). Open the sign a second time (the first gump closes). Lock down an item from House Management while the panel is open.
  - Scrolls: as a Paladin, use a Blade Spirit scroll (refused, scroll kept); use a Recall scroll in a no-recall area (kept); a normal scroll cast is used up once.
  - Raising: try Veterinary, Animate Dead and the revive potion on a paragon corpse and a boss corpse (all refused); Spellbind and Control Undead on a paragon (refused).
  - Wands: take damage while using a wand with low mana (interrupted, "You were interrupted while casting!").
  - Dragon Skin: a guild mate outside the party is protected.
  - Inscription: with `.setph` half resources, a runebook and a Bulk Order Book cost half the scrolls, logs and cloth.
  - Telekinesis: inside your house a loose item comes to you, a locked-down one is refused; from outside the house it is refused.
  - Night sight: cast Owl Sight at Magery 150 as a level 6 Mystic Archer; get hit by a blinding weapon after 30 minutes (still protected). Have a necromancer cast Darkness on you, then get hit again (can be blinded).
  - Throwing: throw at a monster in a safe area (no Throwing gain).
  - Snooping: snoop a ratman, an elemental, a slime and a gazer (packs open); an orc, a split-off slime and a Seeker Thrall are refused.
  - Two classes: a Crafter 5 who is also a Bladesinger 1 can cast circle 7; a Bladesinger 4 / Bard 1 gets a level 4 Haste.
  - Fright: a paragon and a lesser boss never flee; an ordinary monster still can.
  - Gazers: spawn each of the 14 (stats, gear and loot). The gaze holds a player wearing Free Action, and a second gazer can't gaze again for 20 s. Body 1642 (the Keeper) plays a swing; check with `.action`.
  - Gazer bosses: the Prince calls two thralls once; the Matriarch changes eyes; the Keeper reflects a spell, then again 30 s later.
  - Weapon wear: miss a gazer in melee until the weapon loses durability.
  - Temporary AR: Decaying Ray on an earth elemental raises weapon damage against it.
