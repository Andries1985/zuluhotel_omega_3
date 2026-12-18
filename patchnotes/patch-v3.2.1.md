# Patch Notes - v3.2.1
**Zuluhotel Omega 3 | Beta Shard**

**Date: December 16, 2026**

---

## What Changed

**This patch gives new characters a proper starting area and gives every race its own strengths. Orcs, goblins, kobolds and minotaurs return as 20 clans with 267 monsters, and trolls as ten tribes with 104, all with abilities of their own. The orcs have a stronghold of their own to raid, and Malas fills with monsters for new characters. Monsters now notice who is hitting them, the reworked ones drop different coins, and spawn timers hold.**

---

## A New Place to Start: the Race Plaza

New characters now wake up in the Race Plaza instead of the old room with race gates. It is a large open area with a meadow in the middle and eight squares around it: one built like the home city of each race, and one for roleplayers. It is always daylight there.

### Player Impact

- The **Shade of Nagash** waits beside you when you arrive. He explains the shard, the classes and what a race means, and can point you to the right square.
- Every race has its own guide, with a story and questions you can ask. Say hello, or double-click them.
- When you have decided, the guide opens a gate for you. Walk through it to get your race, and you arrive in its home city:

| Race | Guide | Home city |
|---|---|---|
| Human | Rowan Cantabrigian | Shandalaar |
| Elf | Ilarion | Sanctuary |
| Dark Elf | Sethriel, Who Stayed | Nexus |
| Dwarf | Hrokk Shaksson | Khaz Darak |
| Goblin | Vexnik the Ninth | Mountain Town |
| Orc | Morlub | Hathor |
| Barbarian | Halvra Icerock | Winterwyn |

- **No race yet, and no longer in the plaza?** Type `.race` and stand still for 30 seconds to go back there. It does not work in jail, while dead or in a fight, and not once you have a race. You are reminded at login.
- "My character is physically stuck" in the help menu takes you to the middle of the plaza as long as you have no race. `.race` does the same at once if you are stuck inside the plaza.
- You cannot use `.testbed` to leave the plaza before you have chosen a race.
- You choose once, so take your time. Every race has its own strengths, listed in the next section. Ask a guide what their people can do.
- Roleplayers can step through the roleplayers' gate first. You join, pick your starting class, and then choose a race like everyone else.
- The plaza is a safe area: no fighting, spells, recalling, marking or looting.
- The **Omega** race can no longer be chosen.
- Existing characters keep their race.

---

## What Your Race Can Do

Every race now gets a one-time stat boost, a bit more health, mana or stamina, faster recovery, and one ability. The abilities only work against monsters, never against players.

### Player Impact

| Race | Stats, once | Extra, always | Recovers faster |
|---|---|---|---|
| Barbarian | +10 Strength | health | stamina 20% |
| Dark Elf | +10 Intelligence | mana | mana 20% |
| Dwarf | +10 Strength | health | health 20% |
| Elf | +5 Dexterity, +5 Intelligence | mana and stamina | mana 20% |
| Goblin | +10 Dexterity | stamina | stamina 20% |
| Human | +5 Dexterity, +5 Intelligence | mana and stamina | mana 10%, stamina 10% |
| Orc | +10 Strength | health | health 20% |

| Race | Ability | What it does |
|---|---|---|
| Barbarian | **First Blood** | Your hit does 25% more damage to a monster at full health. |
| Dark Elf | **Hex** (`.racial`) | Pick a monster within 10 tiles. It does 15% less damage for 30 seconds, or 5% less if it is a boss. |
| Dwarf | **Master Craftsman** | Every craft has a 2% chance to use no materials. |
| Elf | **Nature's Blessing** | When a monster takes you or your pet below 30% health, you get 10% of your health back and your pets near you get 25% of theirs. |
| Goblin | **Slippery** | The first weapon hit a monster lands on you misses. |
| Human | **Rally** (`.racial`) | You and your party within 10 tiles do 10% more damage to monsters for 15 seconds. |
| Orc | **War Cry** (`.racial`) | Every monster in sight within 8 tiles turns on you and stays on you for 15 seconds, bosses for 8. Some ignore it. |

- **Double-click the virtue symbol on your paperdoll** to open your race book. It explains everything your race can do.
- Hex, Nature's Blessing, Slippery, Rally and War Cry can be used once every 5 minutes. A monster can be hexed, and a player rallied, only once every 5 minutes, whoever does it.
- The stat boost never takes you past your normal cap.
- The extra is 12% of your trained stat, or 6% for Elves and Humans. At 130 Strength that is 16 more health. Stats from items and spells don't count for it.
- **Already have a race?** You get its stat boost the next time you log in.

---

## The Orc Clans

Orcs, goblins, kobolds and minotaurs have been rebuilt from the ground up: 267 monsters in 20 clans, from tier 1 raiders to four super bosses. Every clan has its own colour, its own way of fighting and its own chief. Hold your mouse over one to see its clan.

### Player Impact

| Race | Clans, with their tiers | Super boss |
|---|---|---|
| **Orcs** | Bloodspike (1 to 3), Mirefang (2 to 4), Whitepelt (3 to 5), Sandjaw (4 to 6), Fangbreaker (4 to 6), Gravechant (5 to 7), Redmask (5 to 7), Pitforge (6 to 8), Marrowmaw (6 to 8) | Urgoth, King Above Clans |
| **Goblins** | Gutterknife (3 to 5), Sootfinger (4 to 6), Howlpack (5 to 7), Rotcap (6 to 8) | Mother Grizzle |
| **Kobolds** | Deepdelve (1 to 3), Rattletrap (2 to 4), Ridge Riders (3 to 5), Wyrmsworn (4 to 6) | The Scaled Voice |
| **Minotaurs** | Mazewarden (5 to 7), Bronzehorn (6 to 8), Bloodmad (6 to 8) | Asterion, First of the Minotaurs |

- **You can meet them all in the test bed now** (`.testbed`). Some already live in the old dungeons. The clans move into the world as staff place them.
- **They work together.** Horns and whistles call help, captains give orders, banners and drums make a whole camp stronger, and wounded scouts run for their friends. It often pays to take out the one who leads.
- **They warn you.** Charges, slams, breath, falling rocks and powder kegs all show a sign a moment before they hit. Step away in time and they miss.
- **Some things can now be attacked:** banners, powder kegs, fire bowls and closing walls break after a few swings, whatever weapon you use.
- **They have weak spots.** A lit campfire keeps the Whitepelt cold off you, fire burns away moss and ice, cold puts out what is red hot, and some guards are only soft from behind.
- **The dead don't always stay down.** Some Gravechant orcs rise again as bones unless you carve the corpse. Bones drop nothing.
- Chiefs and bosses have fights of their own, with duels, masks, copies and helpers. Finding out how they work is up to you.
- Their coins follow the new rules below. Thieves can snoop and steal from them like the other reworked monsters.
- Cutting up their bodies gives orc hides or plain hides, meat, bones and vials of blood. Stronger ones give more.

---

## The Troll Tribes

Trolls have been rebuilt as ten tribes from the old troll tales of Britannia: 104 monsters, from tier 3 up to four super bosses. Every tribe has its own colour, its own way of fighting and its own chief. Hold your mouse over one to see its tribe.

### Player Impact

| Tribe | Tiers | Chief | Super boss |
|---|---|---|---|
| **Longtooth Tribe** | 3 to 5 | Lashka Longtooth (lesser boss) | |
| **Bridgewardens** | 3 to 5 | Old Toller of the Paws Bridge (lesser boss) | |
| **Stonecasters** | 3 to 5 | Blogrum, Keeper of the Game (lesser boss) | |
| **Gutgnaw Exiles** | 4 to 6 | Garr the Unforgiven | |
| **Chainmen** | 4 to 6 | Grodd the Chainmaster | |
| **Brigant's Crew** | 4 to 6 | Captain Bilgemaw | |
| **Redhoard** | 5 to 7 | Rubyjaw | Rawstag the Hoarder |
| **Rimebreath** | 5 to 7 | Skadra Rimebreath | The Frozen Mother |
| **Strongarm** | 6 to 8 | Sethrak Strongarm | Thunderhide, Strongest on Two Legs |
| **The Wakened** | 6 to 8 | Torva, Voice of the Sleeper | Meltzar the Sleeper |

- **Troll blood.** Every troll heals itself, in a fight too. Fire stops it for 15 seconds, and fire hurts trolls more than anything else. Bring fire.
- **They are tough.** Trolls have more health than orcs of the same tier. To make up for it, ordinary trolls of tiers 5 to 8 and the three lesser bosses find magic items at their full tier more often. Their coins are the same as the orcs'.
- **You can meet them all in the test bed now** (`.testbed`). Some trolls still live in the old dungeons and the wild. The tribes move into the world as staff place them.
- **They work together.** Shouts, orders and horns call the rest of the camp, and bodyguards take blows meant for their chief. The Bridgewardens shout for a toll, but never take anything.
- **The Stonecasters play a game.** When a marker hits you, you are "it" for a while, and every thrower nearby turns on you.
- **The cold of the Rimebreath:** a lit campfire within 3 tiles keeps their freezing air off you, Water protection softens it, and Free Action stops their breath from holding you.
- **Some chiefs call for help.** Whatever a chief calls drops nothing and leaves when the chief dies. Some of those helpers are worth killing first.
- Chiefs and super bosses have fights of their own. Finding out how they work is up to you.
- **The Finntroll and the Omega Troll are gone.** The four super bosses take their place, and the treasure map guardian that used to be the Finntroll is now Rubyjaw.
- Thieves can snoop and steal from them. Cutting up their bodies gives hides, meat, bones and vials of blood.

---

## Bonecrusher Stronghold

### Player Impact

- **A new orc dungeon to raid.** Bonecrusher Stronghold has four levels, and each one tells you its name when you walk in:
  - **Caves:** rivers, rope bridges and blood pools, held by the Marrowmaw bone-eaters.
  - **Warforge:** barracks, a mess hall and forges, held by the Pitforge smiths and Forgemaster Drozh. The Orc Brute waits in the arena pit.
  - **Bone Pit:** a waterfall cave where the Marrowmaw feast around Great Grummuk at the bone altar.
  - **Throne of Urgoth:** the best of both clans guard Urgoth, King Above Clans, in the hall below his throne.
- **The way in:** a moongate in the Zento plaza, in the row of gates below the Testbed gate, takes you to the caves, and a gate there takes you back. Moongates join the levels: the Warforge leads to the other three.
- **Tough fights:** the orcs here are tier 6 to 8, the bosses tier 8 and Urgoth a super boss.
- **As crowded as the tougher dungeons on the live shard.** Fallen orcs come back one at a time, every 15 or 30 minutes depending on how strong they are. The bosses come back after an hour and a half, Urgoth after two hours.

---

## Malas: a Land for New Characters

### Player Impact

- **Malas is full of monsters now**, made for characters fresh out of the Race Plaza: easy ones close to Luna and Umbra, tougher ones the further you go.
- **Close to the towns:** slimes and ratkin in the Crystal Fens, young gazers in the Crystal Cave and the Corrupted Forest, kobolds at the Umbra camp, and ratkin holding the five orc outposts.
- **Further out:** Ophidians and Nagas in the eastern fens, Terathans in the Living Forest, the Bloodspike orcs in the Malas Orc Fort, Red Solen in the Dry Highlands, the Mirefang swamp orcs around Gravewater Lake, Black Solen east of Umbra, and kobold bands in the brigand camps.
- **The far places:** trolls guard the Bridge of the Divide and fight in the Coliseum, elementals haunt the Forgotten Pyramid and the Grimswind Ruins, wisps float over the White Stone Platform, and goblins and kobold wolf riders hold the far camps.
- **The Isle of the Divide** can be reached at last: a moongate on the Crystal Fens shore takes you across, and a healer waits beside the gate on the island.
- The dungeons of Malas are not part of this yet.

---

## Monsters Fight Back

Until now a monster in a fight never noticed who was hitting it. It stayed on its first target until that one died, hid or got away. That is fixed for every monster on the shard.

### Player Impact

- **Monsters can turn on you.** Every hit has a 1 in 6 chance to make a monster go for whoever hit it. Strong damage dealers will no longer stay unnoticed behind a tank.
- **Weak monsters run.** Below 10% health a monster runs away once, then comes back and fights to the end. Bosses of every rank and paragons never run.
- **Casters heal themselves** when they are hit below half health, at most once every 10 seconds.
- **Slimes split** when they are struck, unless fire has just burned them. The copies drop nothing and don't split again. Slimes that fear fire now run from it, and the strong solens leave pools of acid when hit.
- **Tainted Shrines** now count as bosses: they show as one, stand their ground, and need 125 Tracking to be found.
- Monsters that throw explosives from a bow no longer keep running from you for the rest of their life once you have scared them.
- Monsters with a magic mirror have it up from the start of a fight. The first one used to come late.
- **Reworked monsters recover at a steady rate by tier:** weak ones get their health and stamina back slowly, strong ones faster, and casters regain mana the same way. Bosses keep their own rates.

---

## Coins From Reworked Monsters

Ratkin, Elementals, Slimes, Gazers, Broodkin, the orc clans and the troll tribes now drop coins that fit their strength. 100 copper is 1 silver, and 100 silver is 1 gold. Bankers convert coins for you.

### Player Impact

| Monster | Before | Now |
|---|---|---|
| **Tier 1** | about 75 to 150 copper | usually 22,500 to 34,000 copper (2 to 3 gold) |
| **Tier 2** | mostly 50 silver | about 45,000 copper (4.5 gold) |
| **Tier 3** | mostly about 195 gold | usually about 9,750 silver (97 gold) |
| **Tier 4** | mostly about 255 gold | usually about 14,000 silver (140 gold) |
| **Tier 5** | about 500 gold | about 180 gold |
| **Tier 6** | about 610 gold | about 200 gold |
| **Tier 7** | about 720 gold | about 250 gold |
| **Tier 8** | about 900 gold | about 310 gold |
| **Lesser bosses** | gold | about a third of the gold they used to drop |
| **Bosses** | about 2,750 gold | about 940 gold |
| **Super bosses** | about 5,250 gold | about 1,900 gold |

- Very large piles are split into stacks of up to 60,000 coins. A full stack still weighs only 1 stone.
- Paragons still multiply the coins, copper and silver included.
- Stealing from these monsters follows the same change: copper from tiers 1 and 2, silver from tiers 3 and 4, and about a third of the old gold from the rest.
- Stolen silver and copper now stack with your other coins and never count as stolen goods, the same as gold.
- **Treasure sells for less.** Pentagram pieces and the GM armour and weapons now sell to vendors for a third of what they used to. How often they drop has not changed.
- Magic items and other loot have not changed.

---

## Spawn Timers

### Player Impact

- **Long timers now hold.** In areas that use the newer area spawners, a monster or boss on a long timer could come back much too early, after a server restart or at a check every 4 hours. It now waits out the rest of its timer.
- **Areas keep count of their monsters.** Some areas could fill up with more monsters than intended, or stop refilling for hours. Both are fixed.
- **Some areas can refill in groups.** Staff can now set how many monsters come back at a time, so you may see two or three return together with a longer break in between.
- **Tamed pets no longer delay a spawn.** When a pet died, the timer of the place where it was tamed could start over. The timer now only counts from the moment you tame it. Pets tamed before this patch can still cause it once.

---

## Monster Test Bed

### Player Impact

- The test bed (`.testbed`) has a new layout: pens stand side by side, 112 in a square, with a booth in front of each one. Only the monster in that pen can see you there.
- All monster families now have a moongate in the main center, close to where you arrive. Step in to walk past the pens, or **double-click it to pick a monster from a list**.
- The name of a monster shows above its pen when you walk by.
- Bosses stand in rows of their own with empty space between them.
- The healer, the bank and the shops are in the main center only.
- **Every family has a portal in its own colour**, and a white ring always leads back to the main center.
- Travelling inside the test bed no longer makes a sound.
- Orcs, goblins, kobolds and minotaurs have pens of their own, and so do the troll tribes.
- **`.testbed` opens a window** with every monster family. Go takes you to a family, and its list shows every pen with Go and Respawn. Double-clicking any moongate of the test bed opens the same window.
- **You can respawn a pen yourself** once its monster is dead and waiting for its timer.

---

## Named Places

### Player Impact

- **More than 200 places have a name now.** Dungeons, caves, camps, shrines, towers and ruins all over Britannia, Ilshenar, Malas and Ter Mur tell you when you walk in, for example "You have entered Tartarus."
- **A named place inside a town keeps the town's rules.** A place like the Grand Arena in Luna or a spot inside the Corrupted Forest no longer drops the guards and other rules of the area around it.
- The Tokuno dungeons are now named one by one instead of as one big area.
- **Smaller places win.** Where two places overlap, you always see the smaller one, so a camp, mine or room inside a bigger area shows its own name.
- **Luna, Umbra, Royal City, Holy City, the Gargoyle Palace and the Shrine of Singularity** now tell you their name when you walk in.
- **Stonemoor and Stonemoor Mine, the Shandalaar, Winterwyn and Faymoor mines, Ley-Forge Sanctum, Nexus Suburbs and two more mines** count as towns now. No houses can be placed there.
- **Aetherfall Mine**, behind the teleporter on the island by Aetherfall Bridge, has a name now, and so has the **Shandalaar Bank Basement**.
- **Janacres and Janacres Town** now cover the right part of town each, the **Isle of Dreams** covers the whole island, and the three levels of the **Deep-Forge Bastion** are named Lvl1, Lvl2 and Lvl3.
- Staff can go to every one of these places by name with `.go`.

---

## Houses

### Player Impact

- **Bans work everywhere.** In the ready-made houses a ban did nothing, and in other houses somebody who got in without walking through the door could stay. Both are put out within a few seconds now.
- **Custom houses now decay.** The timer existed, but never ran. A custom house falls when no owner or co-owner visits it for a year. Every house that stands today starts with a full year.
- **Goods from a given up house:** if you gave up one of the ready-made houses, or it decayed, the goods packed up from it never showed in `.escrow`. They do now, earlier ones included.
- **Buying a foundation:** you are asked to pay before it is placed. Logging out at that question used to leave an ownerless foundation standing for good.
- **Design tool:** floor tiles can go on the row of the front steps, and you can remove them again. This needs an up to date TazUO.
- **Design tool:** spells, runebooks and runes are refused while it is open. Leaving the house that way left you hidden or stuck. If something else moves you out, the tool now closes properly.

---

## Smaller Changes

### Player Impact

- **Broodkin:** the cracks left by a burrowing monster always disappear after a few seconds. Some used to stay on the ground until the next restart.
- **Elementals:** Memory of the Deep, World Pillar and First Breath now show their attack when they hit you.
- **Skin colour:** orcs keep their own green when they are resurrected; it used to change to a different one. A potion's skin tint no longer stays on for good when it overlaps with Polymorph or another form, and someone whose race is removed by staff gets their own skin back.
- **Omega Mounts:** choosing "None" as the colour gives the mount its own colour back. The white Polar Bear used to turn plain until you called it again.
- **Barber:** the Barber Vendor is gone from the town stone upgrades. Use `.hairshop` for hair and beards.
- **Roleplayer stone:** joining no longer says you were sent to Randorin. It never moved you.
- **Roleplayers in the race plaza:** after joining at the ivy wall, your race gate now takes you to Randorin, the roleplayers' city, whatever race you choose. The guide says so too.
- **Roleplayer stone and your race:** choosing a starting class there no longer takes away your race's stat boost.
- **Begging** gives less for your skill and more for your Bard levels: at 150 skill about 5,000 gold an hour without Bard levels, and about 2,000 more an hour for every Bard level.
- **Vendors:** a vendor whose stock was lost rebuilds it after 30 seconds instead of standing empty, and a newly placed vendor no longer starts with the stock of a vendor that stood there before.
- **Healers:** monsters that heal others could heal themselves every 5 seconds. Now it is at most once every 10 seconds, like every other caster.
- **Fur capes** can be enchanted.
- **Hooded shrouds** are a real item now, so the shrouds in some gift boxes and on the race plaza guide work as they should.
- A few old monsters that nothing spawned any more were removed.

---

## Item Identification: Paladins, Bladesingers and Mystic Archers

- Paladins and Mystic Archers now identify items with Evaluating Intelligence, and Bladesingers with Anatomy. Before, these three classes needed Item Identification, which is not one of their class skills, so a level 6 character could not identify a corpse at all.
- If you count as more than one class, the class with your highest level decides which skill is used.

### Player Impact

- With 100 in that skill and 100 Intelligence you can target a corpse or a bag and identify everything in it at once, with no wait between items.
- Use the Item Identification skill as usual. Your class skill is what counts for the roll.
- At 100 skill nearly every try works, and at 150 it almost never fails.
- Identifying does not train Evaluating Intelligence or Anatomy.
- If you have points in Item Identification on one of these three classes, they no longer help you identify.
- Single-class characters of every other class: nothing changes.
- For everyone: pointing the skill at a person or creature now says "That's not an item!". It used to say "You can't reach that."

---

## Correction to the 3.2.0 Notes: Decorating Panel

The 3.2.0 notes said the decorating panel (`.decorate` or an interior decorator) lowers an item to 5 steps below your feet. That was wrong.

### Player Impact

- **Lower** stops at the floor you are standing on. To put something lower, stand on the lower floor or step first.
- In a custom house, Lower also never goes below the ground floor, even if you stand on the front steps.
- **Raise** works as the notes said: up to 20 steps above your feet.
- Nothing about the panel itself changes in this patch.

---

## Summary

- **Race Plaza:** new characters start in a new area, meet a guide for every race and walk through a gate to that race's home city. The Omega race can no longer be chosen. `.race` brings you back there if you have no race yet.
- **Races:** every race has a stat boost, a little extra health, mana or stamina, faster recovery and one ability against monsters. Double-click the virtue symbol to read about yours.
- **Orc clans:** 267 orcs, goblins, kobolds and minotaurs in 20 clans, with new abilities, chiefs and four super bosses. They are in the test bed now.
- **Bonecrusher Stronghold:** a four-level orc dungeon of tiers 6 to 8 with four bosses and Urgoth, King Above Clans, through a new moongate in the Zento plaza.
- **Troll tribes:** 104 trolls in ten tribes, with troll blood that fire stops, new abilities, chiefs and four super bosses in place of the Finntroll and the Omega Troll. They are in the test bed now.
- **Malas:** about 1,350 monsters for new characters, easy near Luna and Umbra and tougher further out, and a moongate with a healer to the Isle of the Divide.
- **Monsters fight back:** they can turn on whoever hits them, run once when nearly dead, and casters heal themselves. Bosses never run.
- **Coins:** reworked monsters drop copper at tiers 1 and 2, silver at tiers 3 and 4, and gold from tier 5 and from every boss, about a third of the gold they used to drop. Stealing follows along, and pentagrams and GM armour and weapons sell for a third.
- **Spawn timers:** long timers hold through restarts, areas no longer overfill, some areas can refill in groups, and tamed pets no longer delay a spawn.
- **Test bed:** a new layout, a window to travel to any pen and respawn it, coloured portals, and no more teleport sound.
- **Houses:** bans work everywhere, custom houses nobody visits for a year decay, and goods from given up houses show in `.escrow`.
- **Named places:** more than 200 dungeons, camps, shrines and other places across four lands tell you their name when you walk in, a place inside a town keeps the town's rules, and Stonemoor and eight mines and halls now count as towns.
- **Smaller changes:** skin colours stay right after a resurrection or a form, Broodkin cracks disappear, three elementals show their attacks, the Barber Vendor upgrade is gone, roleplayers arrive in Randorin, begging pays for Bard levels, and vendors keep their stock.
- **Item Identification:** Paladins and Mystic Archers identify with Evaluating Intelligence, Bladesingers with Anatomy, whole corpses included.
- **Decorating panel:** Lower stops at the floor you stand on, not 5 steps below it. The 3.2.0 notes had this wrong.

Thanks for playing Zuluhotel Omega 3.
