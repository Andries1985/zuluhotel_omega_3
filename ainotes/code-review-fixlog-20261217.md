# Code review fix log, patch 3.2.1

Written 2026-12-17. Branch `Patch-3.2.1`. Fixes for the `/code-review` findings 1, 2, 4, 5, 6 and 8. Findings 3 (saved NPCs of deleted templates) and 7 (standing on the hidden gate when it opens) are left as they are, by decision.

**Status: edited and put through a static check. Not compiled, not committed, nothing tested in game.** The exact line changes are in `code-review-fixlog-20261217.diff`, except for the files that are new in this patch (`pkg/opt/raceplaza/`, `raceset.inc`).

Every edit in a script carries a comment dated 2026-12-17.

## 1. Area spawners (findings 1 and 5)

### 1.1 A refill wrote an old copy of the spawner back
- Files: `areaspawnerentrytick.src`, `include/areaspawner.inc`
- Was: the tick loaded the spawner, placed up to 50 creatures (100 ms of sleep per failed try) and saved that copy. Deaths, creatures of other entries and due times saved meanwhile were lost. `set_critical` does not stop other scripts during a sleep.
- Now: it claims and saves the due time first. Each creature is registered on a freshly loaded record (`RegisterAreaSpawnerObject`). It is removed again when the entry is full or gone, the spawner was switched off, or staff changed the timer.
- **Players:** no more areas with too many monsters, or ones that stop refilling.

### 1.2 The same mistake in the other writers
- Files: `include/areaspawnergump.inc`, `include/areaspawner.inc`, `areaspawnerfullrespawn.src`
- Was: both entry editors, the box editor, the list toggle, Full Respawn, the 4 hour sweep and an unlocked chest loaded and saved with other scripts in between.
- Now: the windows load again after the answer and change only what staff changed. Full Respawn works entry by entry and starts the timer of an entry that is still short.

### 1.3 Found while reading the package
- Deleting a spawner or entry with chests started a refill for it: a chest reports itself gone while it is destroyed. The serials now leave the record first.
- An old template error stayed on an entry after it was fixed and could switch the spawner off again. A staff edit, switching on and a full entry now clear it.
- A paused entry that was kicked before its time stopped until the next sweep. It now waits out its timer.
- `AreaSpawnerRealmBounds`: Ter Mur had Ilshenar's size, so boxes south of y 1600 were squeezed onto that row.

### 1.4 Model
- The old and the new refill logic were each run 6,000 times with random deaths, sweeps and restarts, half of them with staff edits. Old: creatures nobody tracked in 1,109 of 3,000 runs without staff edits, 2,402 of 3,000 with them. New: 0. Full Respawn and the windows were checked by reading only.

## 2. Skin colours (findings 2 and 4)

### 2.1 A removed race left its skin behind
- Files: `pkg/opt/zuluitems/raceset.inc`, `adminactions.inc`, `info.src`, `textcmd/admin/raceplaza.src`
- Now: the skin from character creation is kept in `OriginalSkin`, and `RemoveRace` gives it back. Somebody who got their race earlier has none saved and gets 1002.

### 2.2 Resurrection used a wrong list of race colours
- Files: `res.inc`, `resme.src`, `creature_spellcast.inc`
- Was: 1056 for an Orc (the gates give 2212), and no match for "Dark Elf" or a race with an age behind it.
- Now: `color := truecolor`.

### 2.3 Other places that changed a colour wrongly
- `dotempmods.inc`: the end of a form could bring a potion's tint back for good, the end of a tint could leave the form's colour, and a ghost got a skin hue.
- `info.src` (colour edit) and `facewhitener.src` set `color` only, so the change was gone at the next death or dispel.
- `animalsetup.inc`, `sheepsetup.inc`: coloured horses and black sheep lost their colour in a dispel.
- Read and fine: race gates, `.changecolor`, `.res`, dispels, the help menu, Polymorph, colour potions, character creation.

## 3. Race plaza (finding 6)
- `include/placing.inc`: `.raceplaza build` takes the "ready" mark away when a guide or a gate is missing. It stayed from an earlier build.

## 4. Notes (finding 8)
- `.race`, the login reminder, the help menu and `.testbed` changes are in the patch notes, the launcher notes and the developer changelog.
