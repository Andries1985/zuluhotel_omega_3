# Fix log: items from the live review, applied to beta (2026-12-24)

120 items the owner picked. Compiled and tested on a separate copy of the shard on 2026-12-24 (whole repo: 1611 scripts,
0 errors); see "Test result" at the end. The companion `.diff` compares with the
working tree as it was just before this round (it was already full of other uncommitted work), not with git.
Item numbers belong to the owner's private list.

## Spawns and monsters
- E05, H47, L96, L97 `spawnpoint/checkpoint.src`: 100 tries for a spot, then the point is switched off with a message; the number limit is counted per real spawn; hours logic rewritten.
- L102 spawn triggers clean up their tiles. L93 a champion altar finds its own creatures again after a restart.
- L16, L142, L143, L149, H48: summon shout, Soul Whisperer (finds hidden players, keeps its name), just resurrected players left alone, ammunition only at the first start.
- H41, M106, L146, M108, M109, M111 pets and totems. **Players:** a pet obeys an explicit kill order on its owner.
- L132 a hireling runs the right way. L138 a staff shrink doll stores the creature's own type.
- L163, L164, L89, L158 castle guards fight, townsfolk dress once and speak, Legendary title is tested per skill.

## Combat and spells
- L15 **Players:** a hit or damage spell interrupts every player spell; a poison tick does not. Recall and Gate keep their own rule.
- L208 `.reducephysical` works like `.reducepoison`: the number set, else 0.5, for player blows on players (pets included).
- M02, M03, L01, L05, M10, M25, L25, M36, M21, M101 on-hit scripts, Mass Dispel, area songs, holds after a restart, Song of Cloaking, summoning in houses, guild war damage.
- M150, M153 taking off one of two charged items keeps the protection; a hireling loses the protection of an item it takes off.
- E15, M123, H22, H23, L166 packet hooks tidied. **Players:** [RPer]s and others can heal, trade and invite each other.

## Items, crafting, vendors
- H09 goods made in the half-cost hour carry `HalfCost` and give back half. H14, L44 player vendors top up a stack and stay visible. N01, M49 merchants pay for what they took.
- L56, L80, L92, L105, L129, L130, L134, L43, N02 a full pack no longer loses things. H17, M64, M94, M95, L109 potions, kegs and totems.
- H31, L61, L70, M72, L77, L216, L223, L226, L35, L231, L117, L106 (Savage Kin Paint removed).
- M74 **Players:** fruit grows back (one per 225 or 450 s, also over a restart); an axe cuts a planted tree or a whole grapevine down after one question, by anybody; scissors only pick. `regrow.src` and `treedeath.src` deleted, `felltree.src` new. Banana trees now reach their full size.
- L125, L139, L199 RPer start: Paladin, Mystic Archer and Bladesinger bags (from ZH2.5) at the stone and in `.fixstartgear`; the hammer has its bonus; the bags have food.

## Guilds, towns, houses
- H19, L177, L179, M76 guild windows run from one loop; one question for a recruit; uniforms.
- M83, M84, L85, L87 polls end on time; a deleted character leaves the town; the election watcher starts with the server.
- L29 deed houses recount their free lockdowns and secures at start (`house/include/recount.inc`, shared with static houses). L34, L37, H27 house teleporters and redeed.

## Staff commands and server
- H20, L06, M135, M138, M140, M142, M143, M146, M147, L183, L188, L195, L196, L198, L200, L206, L211, L212, L215, N03 staff commands. `.cwstone` removed.
- E07 every server start moves the staff logs to `log/staff/<date>_<time>_<account>.log`. The panel's Staff Log then shows only the days since the last start. L137 the first line of a new staff account is kept.
- E16 the loot file stays in memory: use `.unloadcfg` after an edit. E03, E08, E14, E17, L54, L169, L233, M151 speed and small fixes.

## Fixed while testing
- E07 the staff log copy (`logbackup.src`, `start.src`) lacked the file permission in `config/fileaccess.cfg`.
- `packethook.src`, `uopacket.cfg`: the server now keeps the kind of the last cursor it sent, for the target check. Dropping an item on a person no longer logs a script error.
- `ai/menogguard.src`: a castle guard's warning counts for two minutes, then he warns again.
- L134 `loot/lootgump.src`: hair and beard on a corpse are not counted as items left behind and no longer bring the window back.
- `guilds.src`: one unused variable.

## Added after the test
- `.info`: the gender button follows the same rank rule as the name buttons. Not compiled, not tested.

## Test result
Every item was tried in the game on the copy and works, except the points below. The full-pack cases were tested with a
limited backpack (packs normally have no limit here).
- Read only: L16, and the failure branch of L146.
- Partly: M36 (two cloaked players fine, the end of the song over an own hiding not shown), M21 (static house and house fine, castle courtyard not tried), L132 (the hireling fights normally, the sidestep for a target it can't reach was not provoked), L106 (removal only).
