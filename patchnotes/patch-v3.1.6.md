# Patch Notes - v3.1.6
**Zuluhotel Omega 3 | Beta Shard**

**Date: December 4, 2026**

---

## What Changed

Patch 3.1.6 so far gives the elemental armour a new look, lets staff grant houses extra Omega Cache slots, fixes house transfers refilling a house's storage limits, adds a `.cachecount` command so client scripts can check what's in your Omega Cache, and replaces the vanity mount stones with the Omega Mount Whistle and collectable Mount Dyes. Alchemy now uses the same crafting menu as Blacksmithy, with a new Alchemy Machine, and the Half-Resources Power Hour now works the same in every crafting menu, potions included. The vanity shop is sorted into categories and sells the Gothic Rose Castle deed. A round of bug fixes covers vanity shop bundles, the Runic Atlas, Orichalcum, bag balls, hunger, the Ornate and Skull Axes and item identification. Arcomage now plays on an illustrated board with artwork for every card. More will be added before release.

---

## Elemental Armour - New Look

- The Water, Earth, Fire and Air Element armour sets now have their own artwork instead of reusing plain platemail. This covers the breastplate, legs, helm, gorget, arms and gloves of each set.
- The War Fork of the Water Element and the War Hammer of the Earth Element have new artwork too.
- Water, Earth and Fire pieces take their colour from the new artwork rather than a hue. Air pieces keep their light hue.
- The Water Pentagram pieces have a new colour that matches the water armour.
- Stats are unchanged: armour rating, coverage, damage and speed are the same as before.

### Player Impact

- New elemental armour and weapons look like their element at a glance.
- Pieces you already own keep their old look for now. Only pieces made from now on use the new artwork.

---

## Houses - Extra Omega Cache Slots

- Staff can now grant a house extra Omega Cache slots. Ask staff if your house needs one.
- A granted slot belongs to the house where it stands. If the house is redeeded or demolished, the extra slot is lost.

### Player Impact

- Houses can hold more Omega Caches than their size normally allows when staff grant it.

---

## Houses - Transfers Keep Their Limits

- Taking ownership of a house with its deed no longer resets its lockdown, secure container and Omega Cache counts to full. Everything the old owner placed stays, and so do the counts.
- If the house for a deed can't be found, the transfer now stops with a message to page a GM, instead of half-completing.

### Player Impact

- A house you take over shows its real number of free lockdowns, secures and cache slots, not a fresh full allowance.

---

## Omega Cache - `.cachecount` for Client Scripts

- New command: `.cachecount <objtype> [objtype ...]` reports how many of up to 5 items are stored in your Omega Cache. Objtypes can be hex (`0x6011`) or decimal.
- It prints one journal line per item, in the order you gave them, for example `[OCCOUNT] 0x6011 12000 Iron Ingot`. The number never has commas, and the item name at the end lets you check you asked for the right thing.
- It counts only what's in the cache, not your backpack, and leaves out anything a craft in progress has reserved.
- `none` in place of the number means no cache is in reach. You need to be inside the house, within 8 tiles of the cache, and an owner, co-owner or friend with view access.
- `bad` means that objtype isn't a real item. Asking for more than 5 gives `[OCCOUNT] error max 5`.

### Player Impact

- TazUO Legion scripts, or anything else that reads your journal, can check your cache stock before crafting.

---

## Omega Mounts - The Omega Mount Whistle

- Vanity mounts no longer come as stones. Buy an **Omega Mount Whistle** from the vanity shop for 1 Omega Token. The first time you use it, it asks before binding to that character, so you can buy one for a friend without claiming it by accident. It stays with you when you die. Each character can have one working whistle.
- Buying a mount from the vanity shop now gives you a **mount certificate**, named after the mount (for example "Storm Wolf Omega Mount"). Double-click it and target your whistle to add the mount. Certificates can be traded or gifted until they're used.
- One whistle holds up to 50 mounts, including several of the same kind, each with its own colour.
- Double-click the whistle to ride your default mount, or to dismiss the mount you have out. Only one mount can be out at a time, and dismissing is always free.
- `.omegamount` opens the whistle menu: ride any mount, pick your default, change a mount's colour, or retire a mount you no longer want (it asks first, and a retired mount is gone for good).
- Hover over your whistle to see who it's bound to, your default mount, how many mounts it holds and its rebirth charges.
- `.omegamount 3` rides mount #3. If another mount is out, it's dismissed first; type the command again to ride #3.
- The whistle must be in the top level of your backpack for double-clicking and for `.omegamount`.
- Lost your whistle? `.omegamount transfer` gives you a new one with all your mounts for 1 Omega Token. The old whistle stops working and is destroyed.
- Mounts can still die. A new whistle starts with 3 rebirth charges, shared by all its mounts (up to 10). Use a Rebirth Potion on the whistle to add one. Riding a mount that died uses one charge.
- The whistle can be recoloured with Omega Dye but not with dye tubs. Your mount's colour no longer comes from the item you summon it with.
- The Llama mount is now simply "a Llama".

### Player Impact

- All your vanity mounts live on one whistle, and you can't end up with two mounts out or a mount you can't put away.
- Old mount stones and the old donator mount stones no longer work. This is a beta shard, so they are not converted.

---

## Mount Dyes and the Mount Dye Station

- **Mount Dyes** are a new item, each in its own colour, named with its hue number (for example "Mount Dye - Hue 1153"). Hover over one to see the colour's name and its rarity: Common, Rare or Legendary. Each rarity has its own bottle. Dyes don't stack, and they can be traded. For now you can buy a **Random Mount Dye** in the vanity shop (Mounts page) for 1 Omega Token: it gives you a Mount Dye in a random colour. Where they drop will be announced.
- Use a Mount Dye on a **Mount Dye Station** to unlock its colour for your whole account, so every character can use it. One dye is used up. A colour you already have is refused, and you keep the dye.
- Standing near a Mount Dye Station, open `.omegamount` and press Hue on a mount. You'll see the colours your account has unlocked as colour swatches, 100 to a page, plus the mount's natural colour, with a preview. The **Missing Dyes** button shows every colour you haven't unlocked yet, previewed on your mount, so you can see what to hunt for. Each change costs 5,000 gold from your backpack.
- The Mount Dye Station is a house item, bought from the bulk order rewards shop for 1,800 points. It can't be dyed.
- Mount colours are no longer sold in the vanity shop.

### Player Impact

- Mount colours are something to collect, and once unlocked they're yours on every character.

---

## Mounts and Pets - Feeding and Hunger

- Your mount now gets hungry at the same pace you do. You'll see "Your mount could use a bite to eat", then "getting pretty hungry", then "growing faint with hunger".
- When it's famished, it eats from your backpack if you carry food it likes (veggies, or meat for meat-eaters). If you have none, it throws you off, and now and then it runs off for good.
- Feeding your pet now works, and it eats one piece. The rest of the stack comes back to you.
- Pack horses and pack llamas keep the food you drop on them in their pack, unless they're hungry.
- Omega Mounts never get hungry.

### Player Impact

- Carry some veggies for your mount on long trips, or you'll end up on foot.

---

## Christmas Presents

- One present per character per day.
- Characters must be at least 2 days old to receive a present.
- When you're on cooldown, Santa tells you how long is left.
- Christmas decorations can now go up in towns on the current map. Staff record a town's decorations once, and the same layout goes back up each year without doubling pieces that are already standing.

### Player Impact

- Presents are back on a daily cooldown, with a much shorter wait for new characters than before.

---

## Alchemy - New Crafting Menus

- Alchemy now uses the same crafting menu as Blacksmithy and Tinkering. Pick a category and a potion, see what it needs and how much you have, then choose Make Now, Make Number or Make Max. You no longer target an ingredient first.
- There are two menus:
  - **Alchemy** (healing, cure, refresh, strength, agility, poison, explosion and nightsight potions): open it with a Mortar and Pestle, or at an Elven Alchemist's Table.
  - **Alchemy Plus** (Phandel's Intellect, Mego Invulnerability, Homeric Might, Tamla, Grand Mage Refresh, Invisibility, Dispel, Transmutation, Totem, Elixir and Rebirth): open it with a heating stand's "Brew a Potion", or at the new Alchemy Machine.
- The menus use ingredients from the top level of your backpack and from your Omega Cache. Reagents and bottles inside a bag in your backpack are not counted.
- Mages see their reduced ingredient amounts in the menu and still brew Level 1-5 potions. Totem and Elixir only appear for mages.
- Potion ingredients such as Greater Heal and Tamla accept the plain potion or any Level 1-5 version, and you can choose which one to use. A Level 1-5 Tamla still counts as two plain Tamlas toward a Rebirth Potion, and the menu now counts it that way too.
- The heating stand's "Brew a Potion" works again; it used to close without doing anything. The heating stand must be in your backpack, and some Alchemy Plus recipes need a Mortar and Pestle in your pack there too.
- The heating stand's Brew / Toggle Light menu now shows a potion and a lit stand instead of blank pictures, and hovering shows the option's name.
- **Alchemy Machine:** a new house item for Alchemy Plus. It counts as your Mortar and Pestle, so stay within 2 tiles of it while you brew. Several players can use the same machine. Carpenters can make the deed with Carpentry 115 and Magery 100, from 40 logs and 200 ingots (Ingot: Mage Furniture).
- Thieves now get the normal Alchemy menu at the Elven Alchemist's Table. Poisons are still brewed with a Toxin Flask.
- The Elven Alchemist's Table deed now needs Carpentry 100 instead of 125.
- Recipes, skill requirements, ingredient amounts and what you get are unchanged.

### Player Impact

- One menu style for every craft, and no more hunting for the right ingredient to click.
- Keep reagents and empty bottles loose in your backpack or in your Omega Cache when brewing.

---

## Crafting - Half-Resources Power Hour

- During a Half-Resources Power Hour, every potion now costs half its ingredients (rounded up), Alchemy and Alchemy Plus alike, for everyone. Before, only mages got the discount in Alchemy, and Alchemy Plus never had it.
- Every crafting menu now shows the Power Hour amounts: the ingredient counts on a recipe are halved, with a "Power Hour: half materials" note, and the recipe list includes anything you can afford at half cost.
- Make Max now offers exactly what you can make. During Power Hour it used to offer potions you couldn't finish, and the batch stopped part way with "You no longer have the materials for that."
- Smelting is still not halved.

### Player Impact

- Power Hour is worth the same in every craft, and the menu tells you the real cost.

---

## Glassblowing Table

- The Glassblowing Table can now be crafted. Carpenters make the deed with Carpentry 73 and Tinkering 62, from 50 logs and 40 ingots (Log: Tinker Furniture). Place it facing south or east.
- Double-click it to open the Tinkering menu. It lights up while you craft and still turns on and off by hand.

### Player Impact

- A new Tinkering station for houses; until now only staff could place one.

---

## Vanity Shop - Categories, Bundles and the Gothic Rose Castle

- Buying a 5x or 10x bundle from the vanity shop now gives you every item. It used to give you only one.
- The shop window is wider, so long names fit. The Refinement Generator shows a picture again instead of a blank "UNUSED" tile, and Companion's Second Wind is now a white scroll instead of a ball bag.
- The shop is now sorted into categories: Mounts, Houses, Crafting, Scrolls & Books and Misc. Pick a category, then an item; the Categories button takes you back.
- The **Deed to Gothic Rose Castle** is now sold in the shop for 100 Omega Tokens, on the new Houses page.
- A **Random Mount Dye** (Mounts page, 1 Omega Token) gives you a Mount Dye in a random colour; see Mount Dyes above.

### Player Impact

- Bundles deliver what you paid for.
- Find what you want by category instead of scrolling one long list.

---

## Runic Atlas

- The Runic Atlas is now blessed, like the runebook, so it stays with you when you die. Atlases you already own are blessed too.

### Player Impact

- You won't lose your Runic Atlas on death.

---

## Orichalcum Crafting

- Items crafted from Orichalcum ingots are now named Orichalcum. They used to be named Copper. Items already crafted keep their name.

### Player Impact

- Your Orichalcum gear shows the right material.

---

## Bag Balls

- Small and large bag balls can be moved again once they're in your backpack.

### Player Impact

- Crafted bag balls are usable containers instead of being stuck in your pack.

---

## Hunger - Eating Automatically

- When you're famished, you now eat cooked food from your backpack automatically, as earlier patch notes promised. It never actually happened before.
- If you have no food at that moment, you'll try again every hour until you eat.

### Player Impact

- Carry some cooked food and hunger looks after itself.

---

## Ornate Axe and Skull Axe

- The Ornate Axe and Skull Axe can now drop as magic weapons with rolled bonuses, like every other axe. Before, they only ever dropped plain or as Mystical, Swift or Stygian with no bonus.
- Magic ones are marked unidentified like other magic loot.
- Axes that have already dropped are unchanged.

### Player Impact

- Ornate and Skull Axes are worth checking in loot, and Item Identification on a body picks them up.

---

## Item Identification

- Using Item Identification on a body now also identifies Mystical, Swift and Stygian weapons, including throwing weapons. Before, it skipped them and you had to identify each one by hand.
- Mystical, Swift and Stygian throwing weapons now have proper names, such as "Swift Throwing Sai", instead of the plain weapon's name or a broken one after identifying.

### Player Impact

- One Item Identification on a body covers all the magic weapons on it.

---

## Merchants and Other Fixes

- The Shady merchant sells Random Ancient Tomes and Transcendence Scrolls for gold again.
- The Provisioner sells Fireworks again.
- The Scribe now sells the Demonstration Ritual scroll (5,000 gold).
- Skill bonuses on new clothing and jewelry are always for skills you can actually use.
- Crafting menus open with less lag, especially Blacksmithy and Carpentry.
- A house deed placed on uneven ground finds a nearby spot more often.

### Player Impact

- More items for sale, no more useless skill bonuses on new loot, and smoother crafting.

---

## Arcomage - Illustrated Board

- Arcomage now plays on a full illustrated board, with a castle backdrop and its own artwork for every one of the 102 cards.
- Your tower and wall, and your opponent's, are built up piece by piece. A tower starts as a floor with its roof on, and gains a section each time it gets another fifth of the way to the winning height. Walls work the same way, in smaller steps. Damage takes sections off again, and the roof comes off last.
- Each player's numbers (tower, wall, mines, gems, grove, herbs, barracks and recruits) are shown on their panel at the side.
- The last card played sits in the middle of the board, with who played it. A discarded card shows greyed out.
- A card's cost is in the square at its bottom-right. Cards you can't afford are greyed out, show their cost in red and have no Play button. Cards that can't be discarded have no Discard button.
- The game log sits in the middle, under the last card played.
- The board is large, about 1670 x 940, so it needs a big game window. `.arcomage classic` switches you to the old text board, and `.arcomage art` switches back. Your choice is saved on your character and applies to games against NPCs, against players and when watching.
- You need the latest client files from the launcher to see the artwork.

### Player Impact

- You can follow an Arcomage game at a glance: the cards, the towers and walls, and the last play are all drawn on the board.
- Players on small screens can keep the old text board with `.arcomage classic`.

---

## Summary

- Water, Earth, Fire and Air Element armour, the Water War Fork and the Earth War Hammer have new artwork; stats are unchanged, and pieces you already own keep the old look for now.
- Staff can grant a house extra Omega Cache slots; they stay with the placed house.
- House transfers by deed keep the house's real lockdown, secure and cache counts instead of refilling them.
- New `.cachecount` command prints your Omega Cache stock of up to 5 items to the journal, one line each, for client scripts.
- Vanity mounts now live on one Omega Mount Whistle per character (1 token): buy mounts as certificates, ride or dismiss with a double-click or `.omegamount`, one mount out at a time, rebirth charges shared on the whistle, retire mounts you no longer want, `.omegamount transfer` for a lost whistle.
- New Mount Dyes unlock their colour for your whole account at a Mount Dye Station (1,800 bulk order points); changing a mount's colour there costs 5,000 gold. Colours show as swatches, Missing Dyes shows the ones you don't have yet, and a Random Mount Dye costs 1 token in the vanity shop.
- Mounts get hungry at the same pace as their riders and throw you off when famished and unfed; feeding pets works and uses one piece; Omega Mounts never get hungry.
- Christmas presents: one per character per day, for characters at least 2 days old. Christmas decorations can go up in towns on the current map.
- Alchemy and Alchemy Plus use the same crafting menu as Blacksmithy; the heating stand's Brew a Potion works again; new craftable Alchemy Machine for Alchemy Plus; Thieves get the normal Alchemy menu at the Elven Alchemist's Table, whose deed now needs Carpentry 100.
- Half-Resources Power Hour halves potion ingredients for everyone, and every crafting menu shows the halved amounts and a Make Max you can really make.
- The Glassblowing Table (Tinkering station) can be crafted with Carpentry.
- Vanity shop 5x and 10x bundles give every item.
- The vanity shop is sorted into categories, sells the Gothic Rose Castle deed (100 tokens) and a Random Mount Dye (1 token).
- The Runic Atlas is blessed and stays with you on death.
- Orichalcum crafts are named Orichalcum, not Copper.
- Bag balls can be moved.
- Famished characters eat from their backpack automatically, retrying every hour.
- Ornate and Skull Axes can drop as magic weapons with bonuses.
- Item Identification on a body also identifies Mystical, Swift and Stygian weapons, and throwing weapons get proper names.
- The Shady merchant (tomes and Transcendence Scrolls), the Provisioner (Fireworks) and the Scribe (Demonstration Ritual scroll) stock their missing goods; new clothing and jewelry skill bonuses are only for usable skills; crafting menus open with less lag.
- Arcomage plays on an illustrated board with artwork for every card, towers and walls built up piece by piece, and the last card played in the middle; `.arcomage classic` keeps the old text board.

Thanks for playing Zuluhotel Omega 3.
