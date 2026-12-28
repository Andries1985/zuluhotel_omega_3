# Code review fix log, patch 3.2.2

Written 2026-12-19. Branch `Patch-3.2.2`. Fixes for all six `/code-review` findings on the uncommitted 3.2.2 work (race townsfolk and the giant tribes).

**Status: edited and put through a static check. Not compiled, not committed, nothing tested in game.** The exact line changes are in `code-review-fixlog-20261219.diff`.

Every edit in a script carries a comment dated 2026-12-19 and marked "(review)".

## 1. Decoration spawnpoints still named the deleted templates (finding 1)
- Files: `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg`, `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg`
- Was: 447 (Sosaria) and 40 (Tokuno) spawnpoints asked for the 44 merchant and townsfolk templates that 3.2.2 deletes (`banker`, `animaltrainer`, `innkeeper`, `mage`, ...). A world decorated from these files would get no shopkeepers, bankers or trainers.
- Now: each packed name is the `human...` template (`S6:banker` -> `S20:humantownsfolkbanker`, `S4:mage` -> `S17:humanmerchantmage`), the length prefix rewritten with it. 0 old names left; no decoration names a deleted giant. `termur` has none; `britannia` is a zip the command does not read.
- **Players:** a rebuilt world has its shopkeepers, bankers and trainers again (as Human ones).

## 2. Bankers were all human men (finding 2)
- Files: `scripts/ai/banker.src`, `scripts/misc/dressme.src`
- Was: `banker.src` never set a gender or the race body, so Elf, Dark Elf and Orc bankers had the human body and every banker used the men's names. Gargoyle bankers got the random "rich" gargish outfit.
- Now: `me.gender := Random(2); TFR_SetBody( me );` before the name, as in the other townsfolk scripts. Gargoyle bankers get the new dressme style "banker": a gargish fancy robe in the Banker set's cloak colour (0x2F1) and a sash in its trousers' colour (0x2), the same on every gargoyle banker (user: "keep the outfit the same across all of them"). The others keep the fixed `Banker` equip set. Gargoyle horns still vary, as hair does.
- **Players:** bankers are men and women, elves have the elven body, and every banker of a race looks alike.

## 3. Begging and the thief's guard call ignored elf and gargoyle townsfolk (finding 3)
- Files: `pkg/std/begging/begging.src`, `pkg/std/snooping/stealing.src`, `pkg/std/stealing/stealing.src`
- Was: only bodies 0x190/0x191 counted: begging said "You must target an NPC!" to an elf or gargoyle townsperson, and those never shouted for the guards on a thief. Begging read "Lady"/"Poor woman" from graphic 0x191.
- Now: any human, elf or gargoyle body (`RB_FamilyOfBody` from `include/racebody`); "Lady" and "Poor woman" from `.gender`.
- **Players:** you can beg from townsfolk of every race, and all of them call the guards on a thief they see.

## 4. Gargoyle persons and peasants re-dressed at every AI start (finding 4)
- Files: `scripts/ai/person.src`
- Was: `DressMe` runs at every AI start and the gargoyle branch was outside the first-spawn check, so a reboot rolled new clothes and horns (and dropped the old outfit into a backpack).
- Now: `first_spawn` is read before the name is set; gargoyles are dressed only then, and on later starts they keep what they wear.
- Left as it is: `scripts/ai/townperson.src` re-dresses every town person at every start, human ones included. That is older than this patch.
- **Players:** gargoyle townsfolk keep their look across restarts.

## 5. The tide line pushed too far, and before the damage (findings 5 and 6)
- Files: `scripts/ai/combat/giantabilities.inc`, `pkg/opt/orcs/strip.src`
- Was: `GiantTideLine` slept 1500 ms itself and then pushed everyone on each wave tile. It woke before `strip.src` checked the tiles, so pushed players often took no water damage; and a player pushed onto a later wave tile was pushed again there (2 tiles became up to 6).
- Now: `strip.src` takes an optional 9th parameter, push tiles. It pushes each mob right after hurting it, away from the caster, once (its `st_done` list), and not when the hit killed it. The tide line passes its push value and no longer sleeps or pushes itself. The other `strip` callers pass 8 values and push nobody.
- **Players:** the Kin of Hydros' wave hits you and then pushes you its listed distance, once.

## Edit-site index

| File | Fix |
|---|---|
| `pkg/opt/decoratefacets/decorations/britannia_alt/spawnpoints.cfg` | 1 |
| `pkg/opt/decoratefacets/decorations/tokuno/spawnpoints.cfg` | 1 |
| `scripts/ai/banker.src` | 2 |
| `scripts/misc/dressme.src` | 2 |
| `pkg/std/begging/begging.src` | 3 |
| `pkg/std/snooping/stealing.src` | 3 |
| `pkg/std/stealing/stealing.src` | 3 |
| `scripts/ai/person.src` | 4 |
| `scripts/ai/combat/giantabilities.inc` | 5 |
| `pkg/opt/orcs/strip.src` | 5 |
