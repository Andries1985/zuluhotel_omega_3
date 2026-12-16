# Patch Notes - v3.2.0
**Zuluhotel Omega 3 | Beta Shard**

**Date: December 12, 2026**

---

## What Changed

**Patch 3.2.0 raises the house limit for the beta, so testers can try out more houses at once, lets you open your house sign from anywhere in the house, adds a decorating panel for every house type, rebuilds the gazers as a full monster family, gives ratkin and elementals new defences, merges Terathans, Ophidians, Solen and Nagas into the new Broodkin family, lets you take sides in their wars, opens a test bed where you can try all the new monsters, repairs custom and static houses, fixes a batch of spells and skills, rebalances slayer and crafted weapons, brings back dragon armour and the samurai and elven clothes, makes containers and crafting menus easier to use, and adds paintings you can change on the wall.**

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
- `.flip` is for items you can move that you carry or that lie within 3 tiles of you. For locked-down items, use the decorating panel.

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
- **Armour or magic:** the gazers that cast spells have little armour but resist magic well. The ones that fight in melee are heavily armoured but easy to hurt with spells. Each gazer shrugs off some elements and is weak to others. Seven are healed by the element they are built around: the Gazer Larva to Necro, the Green Gazer and the Large Gazer to Earth, the Frigid Eye to Water, the Seeker and the Eye Tyrant to Air, and the Massive Gazer to Fire.
- **The Gazer Prince** calls two Seeker Thralls to its side the first time it fights.
- **The Eye Tyrant Matriarch** opens one of her seven eyes each time she casts: sleep (her gaze), mana drain, an energy beam, a storm that strikes every player near her, lightning, thunder that strikes everyone around her, and a holy bolt. She never opens the same eye twice in a row. She is weak to Holy.
- **The Keeper of Hidden Lore** turns one spell back on its caster every 30 seconds, and its hits drain your mana. It is weak to Earth.
- **Elder Gazers replace the old Beholders** in the dungeons. They are much stronger than the Beholders were (tier 5).
- No gazer can be tamed. Each gazer has its own loot, and gazers can now be snooped and stolen from.

---

## Ratkin and Elementals: Armour and Magic Defence

50 ratkin and 63 elementals now defend themselves according to what they are, and no two spawns are quite the same.

### Player Impact

- **Every elemental is strongest to its own element.** It never hurts them, it heals them: burning a Fire Elemental with fire gives it health back. How much differs per spawn: up to 30% of the spell's damage on normal elementals, up to 50% on lesser bosses and up to all of it on bosses and super bosses. The same goes for Necro on the poison elementals and shadows, Holy on the wisps of light, and Fire on the Infernal and Inferno Wisps.
- **Plague ratkin** (the Ratkin mages, warlocks and sorcerers) are healed by Necro. So are the Plague Herald, both Horned Rats and the Rat King, and Water heals the Kappa and its rat form.
- **Every ratkin and elemental has a weak spot.** Try other elements until one bites: stone grounds an Air Elemental, water douses a Fire Elemental, and fire suits most ratkin fur.
- **Armour or magic:** monsters that are hard to hurt with weapons have an element that gets through, and the ones that shrug off most spells have little armour.
- **Each spawn rolls its own** armour, Magic Resistance and protection against each element, so two monsters of the same kind can differ. Ratkin in scavenged gear differ the most.
- **Bosses are tougher against weapons:** ratkin bosses now block about 11% to 50% of weapon damage, elemental bosses about 25% to 50%.
- The evil shrines, the Golden Wisp and summoned elementals are unchanged.

---

## Broodkin: Terathans, Ophidians, Solen and Nagas

Terathans and Ophidians are now one monster family for slayer weapons: the **Broodkin**. It has four peoples, about 100 monsters from beginner to super boss, and two wars.

### Player Impact

- **Slayer weapons:** a Broodkin Slayer does double damage to all four peoples. Terathan and Ophidian slayer weapons and armour you already own count as Broodkin, so they now work on many more monsters. Pyrite weapons slay Broodkin.
- **Terathans** guard their hive, which burns easily. The void has corrupted some of them, black with points of light like a night sky: they drain mana and fear holy damage. The worst of them is the Insect Lord. The Matriarch now leads the hive alone.
- **Ophidians** are soldiers who suffer from cold, and priests who use holy magic, are healed by it and fear necro magic. New ranks include the Enforcer, the Archmage, the Champion of Balance, the Great Hierophant and an Alchemist who throws explosion potions from a distance.
- **Solen** come in two hives. The red hive uses necro magic, the black hive uses the elements. Ant Lions and Myrmidexes serve the black hive, Chulas the red.
- **Nagas** now include the snakemen, from young Snakemen that beginners can fight up to the Naga Lord and the Naga Queen. All true nagas can cross water.
- **Rivals fight on sight:** red and black Solen attack each other, and so do Terathans and Ophidians. If they can see you, they go for you first. A monster killed only by its rivals leaves no loot.
- **Every people has a dangerous archer or thrower:** the Vortex Naga, the Gorgon Huntress, the Solen Bombardier, the Terathan Void Spitter and the Ophidian Alchemist.
- **Defences** work as for the ratkin and elementals: rolled per spawn, with a weak spot on every monster. Monsters with an element of their own are healed by it.
- **Names:** some of these monsters, and most ratmen, have a title or a personal name that differs per spawn.
- **Broodkin can be snooped**, and almost all of them can be carved.
- **Gazers burst into swarms:** when a normal gazer dies, two Insect Swarms come out of its corpse and attack. They are gone after 20 seconds and drop nothing.
- Tracking shows Broodkin instead of Terathan and Ophidian. Mosquitos no longer appear.
- **The bosses fight in their own ways.** A few hints: smash a Solen queen's eggs before they hatch, run towards the Ophidian Queen when she lifts her relic, stop hitting the Justicar while you are being judged, look away when Medusa lifts her eyes, and cut your friends out of the Terathan Matriarch's webs.

---

## The Broodkin Wars

Two wars run through the Broodkin: the Red Hive against the Black Hive, and the Ophidians against the Terathans. You can take a side.

### Player Impact

- **Four envoys in Shandalaar** give quests: the Envoy of the Red Queen, the Envoy of the Black Queen, the Ophidian Delphi, and the Naturalist, who speaks for the Terathans. Say "quest" to one of them. Each has four quests, and most can be repeated.
- **Standing:** every side has an opinion of you, from -1000 to 1000. Quests raise it with one side and cost half as much with its rival. Kills move it a little too, but kills alone never take you past 299.
- **300:** harder quests open.
- **700:** you are a friend. Everything on that side leaves you alone, bosses included. If you strike one of them, the whole side turns on you for two minutes. You can't be a friend of both rivals.
- **1000:** that side's last quest, and the title Champion of the Red Hive, the Black Hive, the Ophidians or the Terathans. A Skill Title Master can put it on or take it off.
- **Below -300,** that side's envoy won't talk to you.
- Killing Terathans touched by the void never costs you standing with the Terathans.
- **Quest journal:** it now has pages, with your active quests first and the finished ones after them, so a long list no longer runs off the window.
- `.standing` shows where you stand, and so does saying "standing" to an envoy.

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
- **Refused wands and song scrolls:** if the spell refuses, for example in an anti-magic area, the wand keeps its charge. A song scroll you use while already casting is no longer lost. Neither makes your next spell free any more.
- **Throwing** no longer trains in safe areas or around Ocllo, like the other combat skills.
- **No raising special monsters:** Veterinary, Animate Dead and the revive potion refuse the corpses of paragons, bosses of every rank, champions, untamable creatures, summons and creatures that rise by themselves. Control Undead and Spellbind refuse them too.
- **Snooping:** ratmen, elementals, slimes and gazers can now be snooped and stolen from (ratmen and elementals as patch 3.1.8 promised). Other monsters still can't. Summoned creatures can never be snooped, including the ones monsters call to their side.
- **Lowering monster armour:** Decaying Ray and other effects that change armour now work on monsters with natural armour, such as elementals, gazers and the Dark Lancer. Before, those monsters ignored them.
- **Characters with two classes:** your spell-circle limit now comes from your stronger class, as gear and stat growth already did. Songs now use the higher of your Bard and Bladesinger levels; before, any Bard level won, so a level 4 Bladesinger who also counted as a level 1 Bard sang at level 1.
- **Song of Fright** no longer scares paragons (they never flee) or lesser bosses, and it uses each creature's own difficulty, so paragons and specially set creatures are judged correctly.
- **Correction to the 3.1.5 champfire notes:** at exactly 100% protection in the rolled element, champfire does no damage and heals nothing. Only protection above 100% heals you, by the share above 100% (120% heals a fifth of the hit).

---

## Weapon Balance: Slayers and Crafted Weapons

Slayer weapons no longer cut through armour, and six ores that gave a weapon nothing special now have a purpose.

### Player Impact

- **Slayer weapons no longer ignore armour or shields.** They used to do so against everything, players included, not only the creatures they slay. They still do double damage to those creatures, but armour now lowers the hit as it does for any other weapon: by about 20% at 80 armour, 30% at 180 and 45% at 400.
- This covers slayer weapons you already own, the crafted ones (Pyrite, Doom and the other ores that slay), the Bardiche of Lynx, the War Mace of Erik, Daemon's Bane and the Kryss of Obliteration. Weapons that say "Pierces armor" still do.
- **New: Bane weapons, only from the forge.** A weapon made from one of these ores does 1.5 times damage to monsters that belong to its element, the ones that element heals or can't hurt:
  - Ice Rock: fire
  - Orichalcum: water
  - Black Dwarf: air
  - Peachblue: earth
  - Silver Rock: necro
  - Dark Pagan: holy
- The weapon's tooltip shows its Bane. It works on monsters only, never on players, and only on weapons smithed from now on.
- If a weapon is both a slayer and a Bane of the same monster, the better bonus counts, not both.

---

## Dragon Armour, Samurai and Elven Clothes

Gear from the live shard that was missing on the beta is back, and you can make it yourself.

### Player Impact

- **Dragon armour:** helm, breastplate, sleeves, gloves and legs. It protects like platemail (25 armour), lasts much longer, slows you down less and needs 100 strength. Classes that can't wear platemail can't wear it either.
- **Samurai clothes:** male and female kimono, kamishimo, hakama-shita, hakama, tattsuke-hakama, obi and jin-baori.
- **Elven clothes:** glasses, two robes, shirts for men and women, pants and boots. The checkered shirt is back too.
- **All of it can be crafted.** Dragon armour is smithed from ingots under "Armor - Dragon" (skill 84 to 100). The clothes are in Tailoring under "Samurai Clothes", "Elven Clothes" and "Shirts" (skill 35 to 75).
- They also drop as loot. Monsters could already pick them before, but then nothing dropped.
- All the clothes can be ordered as guild uniforms.

---

## Platemail Legs and Short Spears

Needs the newest client files from the launcher.

### Player Impact

- **Platemail legs** go over your pants again, so you can wear them together with ringmail, leather or other leggings. Dragon legs and the water, earth, air and fire legs use that same place, so you wear one of them at a time.
- **Short spears** are one-handed again, throwing short spears too, so you can carry a shield with them.

---

## Custom Houses

Designing your own house works the way it looks, and the bill is right.

### Player Impact

- **Doors:** after you finish a design, every door is locked to your house key. Before, each commit left the doors open to everybody.
- **Teleporter tiles:** the symbol tiles in the design tool now work. Two tiles with the same symbol lead to each other; with three or more you go round them in turn.
- **The bill:** you no longer pay for the tiles that came with your plot. A tile you add still costs 500 gold, and tearing the house down pays back half of the house and the tiles you paid for.
- **Sizes and prices:** the size menu builds exactly what it says, at the price it shows. From 14 tiles wide, every label was one size off.
- **More to build with:** the Jungle and Shadowguard sets show up, and 14 doors that could not be opened now can (Japanese, gargish and ruined doors).
- **The design tool:** floor tiles can't land on the outer border any more, pieces on the front steps can be removed, and only real design pieces can be placed. You always end up outside when the tool closes.
- You can't customize a house with a player vendor in it. Sign, decorating panel and design tool can't be open at the same time.
- The sign shows the house's condition, as on the other houses.

---

## Building and Bans

### Player Impact

- **Where you can build:** deed houses and custom houses follow the same rules. Not in cities or dungeons, not on roads, dirt or farmland, and no further than 50 tiles from where you stand.
- **Bans work in every kind of house.** Somebody you ban is put outside at once, also when they teleport or log in inside. The invisible ban tiles are gone.
- A house with a player vendor in it can't be made private or torn down.

---

## Static Houses

The houses that stand ready for sale in the towns.

### Player Impact

- **Lock Down, Release, Secure and Unsecure** on the house sign work. Before, they always answered "Canceled."
- **Lockdowns and secures are counted.** A house that is over its limit keeps what it has, but can't add more.
- **Giving up a house:** static houses can't be transferred, only given up. The house goes back up for sale, and everything inside goes to your escrow. The same happens when a house decays.
- **Escrow:** `.escrow` shows the packages of every character on your account and puts them in your backpack or bank. Goods from a house are kept for one year, goods from a vendor for good.
- **Looking before you buy:** the doors of a house stay open while it is for sale.
- **Friends** with permissions can open House Management and see what they are allowed to do.
- If something in the house is being used while you give it up, it stays closed until that is packed too.

---

## The Monster Test Bed

A place to try out the new monsters in peace, open during the beta.

### Player Impact

- `.testbed` takes you to the main center, beside the moongates. Outside the test bed, stand still for 5 seconds first.
- Every monster has its own pen behind a low fence. You can shoot and cast over it, and so can the monster.
- The moongates lead to the families and from there to each pen. The rune in front of a pen takes you in, the one inside takes you out.
- In the middle of each area you find a healer, a banker and shops.
- `.testbed <monster>` goes straight to a pen, and `.testbed leave` takes you to Shandalaar.
- A monster is back 5 minutes after it dies. Loot, fame and paragons work as everywhere else, and **so does dying: your things stay on your corpse in the pen.**

---

## Safer Furniture and House Transfers

Turning furniture back into a deed no longer costs you anything, and a sold house is really sold.

### Player Impact

- Releasing furniture that came from a deed no longer destroys what is inside it. Empty it first; the game tells you if you forget.
- `.redeed` works with a full backpack in mind: if the deed or the contents don't fit, nothing happens and nothing is lost. Locked boxes and keys inside are no longer destroyed.
- The deed remembers the maker, quality, name and colour, also when you release the furniture from the house sign. Dyed carpets keep their colour.
- A deed is no longer used up when one of its pieces can't be placed.
- **Transferring a house needs a yes:** the other player is asked first and has a minute to accept. Nobody can fill your house limit any more with houses you don't want.
- A guild house can't be transferred until the guild has chosen another house. Before, the old owner kept access to the new owner's chests.
- The Warfork of Astral Storms can't strike players in safe or no-PK areas any more.

---

## Containers and Crafting Menus

Sorting your bags is quicker, and the crafting menus remember where you were.

### Player Impact

- You can now take 3 items per second out of backpacks, bags, chests and bookcases, the same rate as corpses. Before, it was 1 per second, and sorting your own backpack kept refusing to pick items up.
- **Back** in a crafting menu returns you to the category and page you were looking at, instead of the first category. This works in every craft that uses the new menu: Alchemy, Alchemy Plus, Blacksmithy, Bowcraft, Carpentry, Refinement, Tailoring and Tinkering.
- **Crafting menus open faster** when you work beside a full Omega Cache.
- Balrog and Daemon hides in your Omega Cache are counted once in the Tailoring menu. They used to count double, so it could list things you did not have enough hides for.
- If you turned off crafting from the Omega Cache with `.cache autodraw`, the menus now count only what is in your backpack.
- **Carpentry:** the Decorative Acorn is now under "Log: Miscellaneous Items". It was the only item left in "Ingot: Large Statues", so that category is gone.
- **Rose Rug** deeds can be placed again, including the ones you already have.

---

## Anniversary Paintings

A new wall decoration with 20 pictures to choose from, and you can change your mind at any time.

### Player Impact

- The **Anniversary Painting Deed** costs 10 Omega Tokens in the vanity shop (Misc page), or 360 points as a Bulk Order reward. It can't be crafted.
- Use the deed in your house to hang the painting, facing south or east.
- The **Large Anniversary Painting Deed** hangs one wide picture, four tiles long, for the same price. Its picture can't be changed.
- Double-click the hung painting to see all 20 pictures, and click one to show it. Change it as often as you like.
- The owner, co-owners, and friends or guild ranks with lockdown permission can change the picture.
- `.redeed` turns it back into a deed that remembers the picture you chose.

---

## Things That Ended Up on the Wrong Map

A few scripts sent things to an old, unused copy of the world. They now stay on the map you are on.

### Player Impact

- **Player vendors** told to follow you now catch up to you when you get far ahead. Before, the vendor could vanish with all its stock.
- **PvP arena:** logging out during a duel now leaves you at the arena's exit instead of on the old map.
- **Static houses:** saying "reveal thyself" finds hidden players again.
- **Static houses:** when one is demolished or decays, player vendors inside now close and send their stock and gold to their owner's bank.
- The ground effects of Dual Planar, Earth Fury and Water Fury hits, the Warfork, and monsters' Gust of Air are visible again. Damage is unchanged.

---

## Shops Restocked

NPC vendors were missing a lot of goods. Their shops now match the live shard much more closely.

### Player Impact

- **Farmer:** sells all 12 kinds of seeds, so you can start farming.
- **Alchemist:** sells the lesser healing, cure, poison, explosion, strength and agility potions, Nightsight, and the alchemist's handbook.
- **Provisioner and innkeeper:** sell bandages, keys, key rings, and dice and cups. The provisioner also sells sextants, spyglasses, treasure digging tools and the bag renamer.
- **Blacksmith and weaponsmith:** sell Smithy's Hammers, shovels, and butcher and skinning knives. The blacksmith no longer sells armor, bandages, glass or clay; the armorer still sells armor, plus nose helms and a second kite shield.
- **Carpenter and tinker:** the carpenter sells saws, scissors, tinker's tools and pickaxes. The tinker sells carpentry tools, pickaxes and Smithy's Hammers.
- **Baker, butcher, waiter and waitress:** more food, drinks and kitchen tools, including the cook book.
- **Beekeeper:** sells beehives, honey, dipping sticks and candles.
- **Scribe:** sells reagents, Magic Burins, Sigil Viewers and more blank books.
- **Spellbook seller:** had nothing for sale. Now sells spellbooks, blank books and reagents.
- **Others:** leather boots at the cobbler, tanner and provisioner, studded sleeves at the tanner, jester and wizard hats at the tailor, gold necklaces at the jeweler, pen and ink at the mapmaker, and trash can deeds at the architect.
- **Sledge hammers** now work like a Smithy's Hammer: double-click one near a forge and an anvil to open the smithing menu. Tinkers can make them.
- **Barbers** are gone. Use `.hairshop` for hair, beards and colours.
- **Healers** stay at their post. They used to end up a little further away after every restart.

---

## Summary

- **House limit:** up to 50 houses per account during the beta; back to 2 at launch.
- **House sign:** `.house` opens your house sign from anywhere inside the house, and the sign no longer stops you using items.
- **Decorating panel:** `.decorate` or the interior decorator, in every house type: pick an item once, then move, raise, lower and turn it; only your own locked-down items, never out of the house.
- **Turning furniture:** `.flip` and the panel turn the same items as double-clicking furniture, with many more decorations added.
- **Gazers:** 14 gazers from beginner to super boss, each with a paralysing gaze that Free Action can't stop; missing them in melee can wear your weapon; Elder Gazers replace the dungeon Beholders.
- **Ratkin and elementals:** armour and magic defences follow what each monster is and are rolled per spawn; elementals are healed by their own element, and each monster has a weak spot.
- **Broodkin:** Terathans, Ophidians, Solen and Nagas are one slayer family with about 100 monsters, old Terathan and Ophidian slayers work on all of them, and rival sides fight each other on sight.
- **The Broodkin wars:** quests from four envoys in Shandalaar, a standing with each side, safety from your friends and a champion's title.
- **Spell and skill fixes:** refused scrolls are kept, Dragon Skin covers your guild, Inscription gets the Half-Resources Power Hour, Telekinesis works inside your own house, night-sight spells guard against blinding for up to an hour, any damage interrupts a wand, Throwing no longer trains in safe areas, special monsters can't be raised, ratmen, elementals, slimes and gazers can be snooped (summons never), armour-lowering effects work on armoured monsters, two-class characters get their stronger class's circle limit and song level, Song of Fright spares paragons, and the champfire 100% note is corrected.
- **Weapon balance:** slayer weapons keep their double damage but no longer ignore armour; weapons smithed from Ice Rock, Orichalcum, Black Dwarf, Peachblue, Silver Rock or Dark Pagan do 1.5 times damage to monsters of one element.
- **Dragon armour, samurai and elven clothes:** back from the live shard, as loot and as crafting recipes.
- **Platemail legs and short spears:** the legs go over your pants again, and short spears are one-handed.
- **Custom houses:** doors lock after every design, teleporter tiles work, the first design is billed correctly, sizes match their labels, and more doors and wall sets.
- **Building and bans:** one set of rules for where you can build, and bans that work in every kind of house.
- **Static houses:** the sign's lock and secure buttons work, limits count, and giving up a house sends your things to `.escrow`.
- **Monster test bed:** `.testbed` takes you to a fenced pen for every new monster.
- **Furniture and house transfers:** releasing or redeeding furniture never destroys its contents, deeds keep maker, quality and colour, and a guild house can't be sold while the guild uses it.
- **Containers and crafting menus:** take 3 items per second out of containers, crafting menus open faster beside a full Omega Cache, Back returns to the category and page you were on, the Decorative Acorn moved to "Log: Miscellaneous Items", and Rose Rug deeds work.
- **Anniversary Paintings:** a wall painting with 20 pictures to switch between, for 10 Omega Tokens or 360 Bulk Order points.
- **Wrong-map fixes:** following vendors, arena logouts, static house vendors and "reveal thyself", and several missing hit effects.
- **Shops restocked:** seeds, potions, tools, food, keys and more are back at the vendors, bandages moved to the provisioner and innkeeper, and barbers are replaced by `.hairshop`.

Thanks for playing Zuluhotel Omega 3.
