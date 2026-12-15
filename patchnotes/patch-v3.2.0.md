# Patch Notes - v3.2.0
**Zuluhotel Omega 3 | Beta Shard**

**Date: December 12, 2026**

---

## What Changed

**Patch 3.2.0 raises the house limit for the beta, so testers can try out more houses at once, lets you open your house sign from anywhere in the house, adds a decorating panel for every house type, rebuilds the gazers as a full monster family, and fixes a batch of spells and skills.**

---

## Beta House Limit Raised to 50

During the beta, each account can own up to **50 houses** instead of 2. The limit counts deed houses, custom houses and static houses together.

### Player Impact

- You can place up to 50 houses per account while the beta lasts.
- The limit goes back to 2 houses per account when the shard goes live.

---

## House Sign From Anywhere and a Decorating Panel

Managing and decorating a house no longer means running back and forth. You can open your house sign from any room, the sign no longer stops you using items, and one decorating panel now works in every kind of house.

### Player Impact

- New `.house` command: stand anywhere inside a house and it opens that house's sign, just as if you had walked up and double-clicked it.
- The house sign and House Management menus no longer stop you from using items. With either one open you can use your decorator, open chests and so on. Opening a sign again closes the copy you already had open.
- New decorating panel, opened with `.decorate` or by double-clicking an interior decorator, in deed, custom and static houses. Target a locked-down item once, then use the 8 arrows, Raise, Lower and Turn as often as you like. "Pick another item" switches to a different item without closing the panel, and you can keep using items while it is open.
- Owners, co-owners, and friends or guild ranks with lockdown permission can decorate.
- The panel only works on items locked down or secured in the house you are standing in. Lock down, release and secure stay on the house sign. It no longer moves players, pets, doors or other parts of the house.
- Items can't be moved out of the house: not past the walls, and not above the top floor. Items that were pushed out before stay where they are; ask a GM to bring them back.
- Raise goes up to 20 steps above your feet, Lower down to 5 below.
- Beds, looms and other furniture made of several pieces move as one piece (and can't be turned).
- House teleporters can't be moved, so a teleporter pair keeps working.
- In static houses, `.decorate` no longer locks down or secures items, and no longer moves items that aren't locked down: lock the item down from the house sign first.

---

## Turning Furniture

Turning furniture now works the same way everywhere, and many more decorations can be turned.

### Player Impact

- The panel's Turn button and the `.flip` command now turn the same items as double-clicking furniture, plus chests, boxes, crates, bookcases, armoires and dressers.
- Newly turnable: potion kegs, bulletin boards, silverware, scales, spiderwebs, easels, stretched hides, archery buttes, decorative weapons and shields, beef and sheep carcasses, scarecrows, animal head trophies, fish trophies and lobster cages.
- `.flip` no longer swaps some items into the wrong thing (for example, studded haidate armour no longer turns into mail haidate).
- `.flip` is for items you can move. For locked-down items, use the decorating panel.

---

## Gazers Reworked

The gazers are rebuilt as a family of 14 monsters, from beginner to super boss. Every one of them has a paralysing gaze.

### Player Impact

- **Beginner (30 to 90 hit points):** the Gazer, the Wandering Eye and the Gazer Larva (once the Corrupted Gazer).
- **Tier 3 (144 to 264):** the Green Gazer, the Frigid Eye and the Seeker.
- **Tier 5 (945 to 1,430):** the Elder Gazer and the Large Gazer.
- **Tier 7 (1,530 to 2,310):** the Eye Tyrant and the Massive Gazer.
- **Lesser boss:** the Gazer Prince (2,160 to 2,640).
- **Boss:** the Eye Tyrant Matriarch (7,500 to 8,999).
- **Super boss:** the Keeper of Hidden Lore (12,000 to 13,499).
- **The gaze:** every gazer can fix its gaze on a player within 8 tiles in its line of sight and hold them in place for 1 to 4 seconds; the stronger the gazer, the longer and the more often. **Free Action does not stop it.** After a gaze wears off, no gazer can gaze at you again for 20 seconds, so a pack can't keep you locked down. Gazers never gaze in safe areas, and never at pets or hidden players.
- **Weapons wear on gazers:** when you miss a gazer in melee, 1 miss in 10 costs your weapon 1 point of durability. It never takes a weapon below 2.
- **Armour or magic:** the gazers that cast spells have little armour but resist magic well. The ones that fight in melee are heavily armoured but easy to hurt with spells. Each gazer shrugs off some elements and is weak to others: the Green Gazer is immune to Earth, the Frigid Eye to Water and the Eye Tyrant to Air.
- **The Gazer Prince** calls two Seeker Thralls to its side the first time it fights.
- **The Eye Tyrant Matriarch** opens one of her seven eyes each time she casts: sleep (her gaze), mana drain, an energy beam, a storm that strikes every player near her, lightning, thunder that strikes everyone around her, and a holy bolt. She never opens the same eye twice in a row. She is weak to Holy.
- **The Keeper of Hidden Lore** turns one spell back on its caster every 30 seconds, and its hits drain your mana. It is weak to Earth.
- **Elder Gazers replace the old Beholders** in the dungeons. They are much stronger than the Beholders were (tier 5).
- No gazer can be tamed. Each gazer has its own loot, and gazers can now be snooped and stolen from.

---

## Spell and Skill Fixes

Several spells and skills now do what earlier patch notes promised, and a few loopholes are closed.

### Player Impact

- **Scrolls:** a Magery, Holy, Earth or Necromancy scroll is only used up when the spell actually starts. If the spell refuses (a Paladin's forbidden spell, Recall in a no-recall area, a class or circle limit), you keep the scroll.
- **Dragon Skin** now also protects members of your guild, as well as your party and pets.
- **Inscription:** the Half-Resources Power Hour now halves the blank scrolls, logs and cloth for runebooks and Bulk Order Books. Mana is not halved, and a spell scroll still needs one blank scroll.
- **Telekinesis** now works on loose items in a house while you stand in that house. It still can't lift items in a house from outside, and never lifts locked-down or secured items.
- **Night sight and blinding:** Owl Sight, Light of Day and Song of Light now protect you from blinding for up to 60 minutes instead of a couple of minutes. The time grows with Magery (Musicianship for the song) and with your Mystic Archer, Paladin or Bard/Bladesinger level, and never runs longer than the night sight itself. Darkness and the Cloak of Darkness end the protection along with the night sight.
- **Wands:** any damage while you use a wand now interrupts it. Before, it only did if you had more than 70 mana.
- **Throwing** no longer trains in safe areas or around Ocllo, like the other combat skills.
- **No raising special monsters:** Veterinary, Animate Dead and the revive potion refuse the corpses of paragons, bosses of every rank, champions, untamable creatures, summons and creatures that rise by themselves. Control Undead and Spellbind refuse them too.
- **Snooping:** ratmen, elementals, slimes and gazers can now be snooped and stolen from (ratmen and elementals as patch 3.1.8 promised). Other monsters still can't. Summoned creatures can never be snooped, including the ones monsters call to their side.
- **Lowering monster armour:** Decaying Ray and other effects that change armour now work on monsters with natural armour, such as elementals, gazers and the Dark Lancer. Before, those monsters ignored them.
- **Characters with two classes:** your spell-circle limit now comes from your stronger class, as gear and stat growth already did. Songs now use the higher of your Bard and Bladesinger levels; before, any Bard level won, so a level 4 Bladesinger who also counted as a level 1 Bard sang at level 1.
- **Song of Fright** no longer scares paragons (they never flee) or lesser bosses, and it uses each creature's own difficulty, so paragons and specially set creatures are judged correctly.
- **Correction to the 3.1.5 champfire notes:** at exactly 100% protection in the rolled element, champfire does no damage and heals nothing. Only protection above 100% heals you, by the share above 100% (120% heals a fifth of the hit).

---

## Summary

- **House limit:** up to 50 houses per account during the beta; back to 2 at launch.
- **House sign:** `.house` opens your house sign from anywhere inside the house, and the sign no longer stops you using items.
- **Decorating panel:** `.decorate` or the interior decorator, in every house type: pick an item once, then move, raise, lower and turn it; only your own locked-down items, never out of the house.
- **Turning furniture:** `.flip` and the panel turn the same items as double-clicking furniture, with many more decorations added.
- **Gazers:** 14 gazers from beginner to super boss, each with a paralysing gaze that Free Action can't stop; missing them in melee can wear your weapon; Elder Gazers replace the dungeon Beholders.
- **Spell and skill fixes:** refused scrolls are kept, Dragon Skin covers your guild, Inscription gets the Half-Resources Power Hour, Telekinesis works inside your own house, night-sight spells guard against blinding for up to an hour, any damage interrupts a wand, Throwing no longer trains in safe areas, special monsters can't be raised, ratmen, elementals, slimes and gazers can be snooped (summons never), armour-lowering effects work on armoured monsters, two-class characters get their stronger class's circle limit and song level, Song of Fright spares paragons, and the champfire 100% note is corrected.

Thanks for playing Zuluhotel Omega 3.
