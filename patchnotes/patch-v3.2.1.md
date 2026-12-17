# Patch Notes - v3.2.1
**Zuluhotel Omega 3 | Beta Shard**

**Date: December 16, 2026**

---

## What Changed

**This patch gives new characters a proper starting area and gives every race its own strengths. Orcs, goblins, kobolds and minotaurs return as 20 clans with 267 monsters and abilities of their own. Monsters now notice who is hitting them, the reworked ones drop different coins, and spawn timers hold.**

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

---

## Coins From Reworked Monsters

Ratkin, Elementals, Slimes, Gazers, Broodkin and the orc clans now drop coins that fit their strength. 100 copper is 1 silver, and 100 silver is 1 gold. Bankers convert coins for you.

### Player Impact

| Monster | Before | Now |
|---|---|---|
| **Tier 1** | about 75 to 150 copper | usually 22,500 to 34,000 copper (2 to 3 gold) |
| **Tier 2** | mostly 50 silver | about 45,000 copper (4.5 gold) |
| **Tier 3** | mostly about 195 gold | usually about 9,750 silver (97 gold) |
| **Tier 4** | mostly about 255 gold | usually about 12,800 silver (128 gold) |
| **Tier 5 and up** | gold | half as much gold |
| **Lesser bosses, bosses, super bosses** | gold | half as much gold |

- Very large piles are split into stacks of up to 60,000 coins. A full stack still weighs only 1 stone.
- Paragons still multiply the coins, copper and silver included.
- Stealing from these monsters follows the same change: copper from tiers 1 and 2, silver from tiers 3 and 4, and half the gold from the rest.
- Stolen silver and copper now stack with your other coins and never count as stolen goods, the same as gold.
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
- Orcs, goblins, kobolds and minotaurs have pens of their own.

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
- **Monsters fight back:** they can turn on whoever hits them, run once when nearly dead, and casters heal themselves. Bosses never run.
- **Coins:** reworked monsters drop copper at tiers 1 and 2, silver at tiers 3 and 4, and gold from tier 5 and from every boss, about half as much gold as before. Stealing follows along.
- **Spawn timers:** long timers hold through restarts, areas no longer overfill, some areas can refill in groups, and tamed pets no longer delay a spawn.
- **Test bed:** a new layout, a list to pick any monster from, coloured portals, and no more teleport sound.
- **Houses:** bans work everywhere, custom houses nobody visits for a year decay, and goods from given up houses show in `.escrow`.
- **Smaller changes:** skin colours stay right after a resurrection or a form, Broodkin cracks disappear, three elementals show their attacks, and the Barber Vendor upgrade is gone.
- **Item Identification:** Paladins and Mystic Archers identify with Evaluating Intelligence, Bladesingers with Anatomy, whole corpses included.
- **Decorating panel:** Lower stops at the floor you stand on, not 5 steps below it. The 3.2.0 notes had this wrong.

Thanks for playing Zuluhotel Omega 3.
