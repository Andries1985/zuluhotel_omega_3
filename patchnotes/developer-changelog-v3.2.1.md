# Developer Changelog - v3.2.1

Range: `335e104f`..the latest commit on Patch-3.2.1 (`335e104f` = the v3.2.0 merge, PR #134). So far the patch-notes commit that starts the branch, plus the Item Identification change (section 2).
Branch: Patch-3.2.1
Date: 2026-12-16

---

## Scope Summary

- Total files changed: 5 (2 added, 3 modified, 0 deleted, 0 renamed): four patch-note documents and one script include. No config or data.
- Non-merge commits in range:
  - `c157aa2`: these four documents
  - the Item Identification commit: `itemid.inc` and these four documents
- Merge commits: none.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| A | `patchnotes/patch-v3.2.1.md` |
| A | `patchnotes/developer-changelog-v3.2.1.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |
| M | `pkg/std/itemid/itemid.inc` |

---

## Detailed Changes By Theme

### 1. Correction to the 3.2.0 notes: how low the decorating panel goes

Files involved:
- none in code; the behaviour is in `pkg/items/interiordecoratortool/decoratorpanel.inc` and is unchanged since v3.2.0

Notable functional changes:
- `patch-v3.2.0.md` ("Lower down to 5 below") and section 2 of `developer-changelog-v3.2.0.md` ("Lower down to z -5") describe the first version of the panel. `DecoMove()` was changed on 2026-12-14, before 3.2.0 was merged, and the notes were not.
- The rule in the code: the lowest height is the player's own `z`. In a custom house it is never below the ground floor (`house.z + DECO_FLOOR_Z`), also when the player stands on the front steps. Below that the panel answers "You can't lower that any further."
- The upper limit in the 3.2.0 notes is right: the player's `z` + 20 (`DECO_UP_LIMIT`).
- The 3.2.0 documents are left as they were published.

Expected impact:
- No player-visible change. Only the description is corrected.

### 2. Item Identification: stand-in skills for Paladin, Bladesinger and Mystic Archer

Files involved:
- `pkg/std/itemid/itemid.inc`

Notable functional changes:
- `ItemIDClassSkillId()` returns `SKILLID_EVALINT` for Paladin and Mystic Archer and `SKILLID_ANATOMY` for Bladesinger. All three fell through to `SKILLID_ITEMID`, which is in none of their class skill lists; level 6 needs 100% of the skill points in class skills, so they could never reach the 100 needed for a container.
- The class now comes from `GetPrimaryClasseId()` (highest level, ties in `GetClasseIds()` order). It was an if-chain that took the first held class in the order Bard, Warrior, Thief, Crafter, Ranger. Only characters holding more than one class can see a difference.
- The three callers are unchanged and follow along: the 10 second wait in `itemid.src`, the container gate in `SelectItemToID()` (100 skill and 100 Intelligence) and the roll in `ItemID()`.
- As for the other stand-in classes, the roll awards 0 points. These three classes no longer gain Item ID by identifying.
- Unchanged: Bard, Warrior, Thief, Crafter and Ranger keep their skills; Mage, Powerplayer and characters without a class stay on Item ID.

Expected impact:
- A level 6 Paladin, Bladesinger or Mystic Archer identifies a whole corpse with 100 Intelligence.

---

## Validation Notes

- Diff range: `git diff --name-status 335e104f` on Patch-3.2.1.
- Branch `Patch-3.2.1` was created from `origin/develop` at `335e104f` with a clean working tree.
- Section 1: the corrected rule was read from `DecoMove()` in the current code.
- Section 2: `itemid.inc` is included by `pkg/std/itemid/itemid.src` and `pkg/packethooks/megacliloc/itemdata.src`, so both need a recompile. Not compiled and not tested in game yet.
