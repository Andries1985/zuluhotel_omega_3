# New recipes, clothes and the crafting window, 2026-12-24

Picks came from the Crafting plan page; approved with "engage". Backup: `D:\Claude Backups\2026-12-24 repo before new recipes and crafting window`. The full diff is next to this file (without the new `pkg/systems/crafting/previewpieces.cfg`).

## Built
- **Weapon recipes:** 53, each with its own skill and amount. 44 are new, the nine elven ones changed from 75. No-Dachi and Tetsubo are skill 150. Skull weapons also take bones, whips take hides.
- **Clothes and armour recipes:** 108. 104 of them moved from the test clothing in `pkg/opt/alryc` to `pkg/systems/combat` (28 metal) and `pkg/std/tailoring` (76 leather and cloth), with the numbers of their family. Virtue, Dark Dragon, Chaos Reaver, event pieces and element cloaks stay test clothing: no recipe, no loot.
- **Rules:** class armour lists, metal/wood/leather lists, hats and helms for Fortify, guild uniform list, enchantable list.
- **Loot:** 70 armour names in NormalArmor, 34 in Clothes. The nine shields are listed three times so they stay about as common (19% of armour picks, 18% before; they would have dropped to 7%). Every other older armour piece comes up about a third as often as before.
- **Bulk orders:** the woodland set, leaf, hide and Elven Cloak are kept out, next to the nine elven weapons. An order for No-Dachi or Tetsubo never asks for exceptional.
- **Crafting window:** A to Z (smelting stays in ore order); material first in Carpentry and Tinkering; the spot is remembered per craft and the window reopens after crafting; the backpack is used first when it holds enough for one item; the preview shows every piece of a multi-piece item.
- **Smithing with a second material:** only bone armour gets the undead ward; a failure takes the same share of the second material as of the ingots and names it; the woodland set needs a Soulforge.
- **Repair** goes by picture or by item type (Tekagi could not be repaired).

## Tested on a copy of the shard
- All scripts compile, 0 errors.
- 108 of 108 pieces put on through the client by a man and by a woman. Nine classes tried on plate, chain, ring, studded, leather, cloth and a shield: every answer matches the class lists.
- 161 of 161 recipes crafted through the window with the right cost (4 were free by the Master Craftsman perk).
- Window: sorting, material lists, Back, reopening, moving away, backpack first with an Omega Cache (four cases), 21 multi-piece previews drawn and looked at.
- Soulforge refusal, skull weapon without the ward, failed whip, six repairs, two fortified hats, bulk order pools, loot groups (every name makes an item).
- New Zulu, exceptional (quality 3.6), level 6 warrior with 150 in all stats against a troll shaman: No-Dachi 267 a blow, 209 a second; Tetsubo 383 and 185; Halberd 344 and 172; War Hammer 249 and 179.

## Seen, not changed
- At recipe skill 150 an exceptional comes out about 1 time in 100 without skill gear, in any ingot. With New Zulu ingots this holds for every recipe at skill 100 or more.

## Added later that day: furniture deeds
On the owner's word. Backup: `D:\Claude Backups\2026-12-24 repo before furniture deeds and notes`. Drawn from the client art before and after, not placed in game.

| Deed | Was | Now |
|---|---|---|
| `smallTable` East, `yewStyleTablePieces` East, `shadowBanner` South | the two halves in each other's place | swapped |
| `rusticBench` South | the halves side by side along x | along y, 0x0E52 at 0 1 |

`bambooTable` South was on the first list by mistake. Its pieces are in the right order; the client's picture of the middle piece (0x11DB) sits a few pixels off. Not changed.
