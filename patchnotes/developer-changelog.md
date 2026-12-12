# Developer Changelog - v3.2.0

Range: `84ec44e`..the final 3.2.0 commit on Patch-3.2.0 (`84ec44e` = the v3.1.9 merge, PR #130). Covers `9f35a3f` (code, committed on Patch-3.1.9 and merged into develop as PR #131, `829fd77`) and the patch-notes commit that starts Patch-3.2.0 (these four documents).
Branch: Patch-3.2.0
Date: 2026-12-12

---

## Scope Summary

- Total files changed: 5 (3 added, 2 modified, 0 deleted, 0 renamed), the four patch-note documents included. Code commit `9f35a3f`: 1 file, +2 / -1 (`git show --shortstat 9f35a3f`).
- Largest shifts:
  - `pkg/multis/house/config/settings.cfg` (+2 / -1) - `MaxHousesPerAccount` 2 -> 50 for the beta
- Non-merge commits in range:
  - `9f35a3f` Beta: raise the per-account house limit from 2 to 50 for testing
  - the patch-notes commit: these four documents
- Merge commits: `829fd77` (PR #131, Patch-3.1.9 into develop) carries no changes of its own.

---

## Complete File Inventory (Exhaustive)

Legend: A = added, M = modified, D = deleted, R = renamed.

| Status | File |
|---|---|
| M | `pkg/multis/house/config/settings.cfg` |
| A | `patchnotes/patch-v3.2.0.md` |
| A | `patchnotes/developer-changelog-v3.2.0.md` |
| M | `patchnotes/developer-changelog.md` |
| M | `patchnotes/launchernotes.md` |

---

## Detailed Changes By Theme

### 1. Beta house limit

Files involved:
- `pkg/multis/house/config/settings.cfg`

Notable functional changes:
- `Elem Settings` `MaxHousesPerAccount` goes from 2 to 50, with a dated comment saying it returns to 2 before going live.
- The value is read by `get_max_houses_per_account()` (`pkg/multis/house/include/multihouse_settings.inc`), which still falls back to 2 when the setting is missing. One per-account count covers multi (deed) houses, static housing and custom housing, so the 50 applies to all three together.
- No code changed; the house sign's "You own X of Y houses" line shows the new cap.

Expected impact:
- An account can own up to 50 houses during the beta.
- End-of-beta flip: set `MaxHousesPerAccount` back to 2 before the shard goes live.

---

## Validation Notes

- Diff range: `git diff --name-status 84ec44e 829fd77` for the code (1 file); the four notes documents added in the patch-notes commit.
- Branch `Patch-3.2.0` was created from `origin/develop` at `829fd77` with a clean working tree.
- No scripts changed, so nothing to compile. The server reads the setting from the config file; restart it (or unload the cached config) before testing.
- Not tested in game. Check owed: place a third house on one account (allowed), and the sign's house count reads "of 50".
