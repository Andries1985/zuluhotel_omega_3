# Developer Changelog - v3.2.1

Range: `335e104f`..the latest commit on Patch-3.2.1 (`335e104f` = the v3.2.0 merge, PR #134). So far only the patch-notes commit that starts the branch (these four documents).
Branch: Patch-3.2.1
Date: 2026-12-16

---

## Scope Summary

- Total files changed: 4 (2 added, 2 modified, 0 deleted, 0 renamed), all of them patch-note documents. No code, config or data.
- Non-merge commits in range:
  - the patch-notes commit: these four documents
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

---

## Validation Notes

- Diff range: `git diff --name-status 335e104f` on Patch-3.2.1.
- Branch `Patch-3.2.1` was created from `origin/develop` at `335e104f` with a clean working tree.
- No scripts changed, so nothing to compile or deploy. The corrected rule was read from `DecoMove()` in the current code.
