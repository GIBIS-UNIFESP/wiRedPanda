# 02a-qt-floor: restructure plan

Static analysis of the 14 commits on `02a-qt-floor` (range `02-master-fixes..02a-qt-floor`). No builds or tests have been run for this analysis. Each commit's touched files were classified, and the docs commits were compared with their hash citations normalised.

## Current state

| Commit | Files | Kind | Subject |
|---|---|---|---|
| `e3344135a5` | 31 | code, tests, CI, docs | build: raise the Qt floor to 6.8 |
| `0259a6b54d` | 5 | code, tests | build: hide Qt APIs deprecated before 6.8, replacing the setActiveWindow calls |
| `885cb745c1` | 2 | docs | docs: record the Qt floor's commit, aqtinstall first and the Qt ceiling a plan of its own |
| `a4ddb282ba` | 1 | docs | docs: record the Qt floor landed, CI green |
| `98160ccce7` | 1 | docs | docs: record the Qt floor rebased onto plan 2's folds, the hashes re-mapped |
| `1569959db8` | 1 | docs, hash-only | docs: record the Qt floor rebased onto plan 1's rendering baseline, the hashes re-mapped |
| `2374993123` | 2 | docs, measurement | docs: record the Qt floor's rendering baseline |
| `1009940014` | 1 | docs, hash-only | docs: record the Qt floor rebased onto P1.41, the hashes re-mapped |
| `31a86fd926` | 1 | docs, hash-only | docs: record the Qt floor rebased onto P1.42, the hashes re-mapped |
| `1f7e2b1034` | 1 | docs, hash-only | docs: record the Qt floor rebased onto plan 2's dead-macro removal, the hashes re-mapped |
| `1c801010c9` | 1 | docs, hash-only | docs: re-map the hashes in 02a-qt-floor's ledgers after the restack onto P2.104 |
| `1dea945f12` | 1 | docs | docs: re-map the hashes in 02a-qt-floor's ledgers after the restack onto plan 2's P2.106 |
| `3a07c807bc` | 1 | docs, process note | docs: record the restack of 2026-12-10 |
| `2a33f18531` | 1 | docs, process note | docs: record the restack of 2026-12-13 |

Findings:
- Five docs commits change only hex tokens (`1569959db8`, `1009940014`, `31a86fd926`, `1f7e2b1034`, `1c801010c9`).
- Comparing the ledger at `0259a6b54d` with the final ledger: 12 lines added by the docs commits are not in the final ledger. They are superseded intermediate states (status `doing` replaced by `done`, earlier hash citations, and duplicated QF.7 log lines).
- `0259a6b54d` changes lines that `e3344135a5` introduced in `CMakeLists.txt`. `e3344135a5` adds a comment "Stays at 6.2 while three tests call QApplication::setActiveWindow()" and `QT_DISABLE_DEPRECATED_BEFORE=0x060200`. `0259a6b54d` replaces both with "Hides the APIs Qt deprecated before the 6.8 floor" and `0x060800`.
- The ledger's `Commits` column cites only `74b20a4f9` (the pre-restack copy of `e3344135a5`) for QF.1 to QF.6. `0259a6b54d` is not recorded in the ledger at all.
- `e3344135a5` touches no files outside 02a's own scope, apart from the shared `.claude/RELEASE_NOTES.md`, which gains a "Plan 2a, the Qt 6.8 floor" section.

## Decisions

1. **Squash `0259a6b54d` into `e3344135a5`.** The pair is one change. The first commit alone ships a wrong comment and cutoff value.
2. **Split the floor commit into four commits**, in this order:
   1. Tests: the `QVERIFY_THROWS` → `QVERIFY_THROWS_EXCEPTION` rename, the include removals, and the QSKIP removals in `TestThemeManager.cpp`. `Tests/Common/TestUtils.h` loses the wrapper macro in this commit.
   2. Code: `CMakeLists.txt` (floor, lupdate options, translatable-strings target, cutoff), `App/Core/Common.h`, `App/Core/ThemeManager.{h,cpp}`, `App/UI/LanguageManager.cpp`.
   3. Docs and recipes: `BUILD.md`, `BUILD_es.md`, `BUILD_pt_BR.md`, `README*.md`, `CONTRIBUTING.md`, `DEVELOPER_GUIDE.md`, `.devcontainer/` (Dockerfile and README), `.claude/RELEASE_NOTES.md`.
   4. CI: `.github/workflows/build.yml`, `.github/workflows/fresh-deps.yml`. `fresh-deps.yml` reads recipes from `BUILD.md` at run time, so this commit comes after commit 3.
3. **Squash the 12 docs commits into one docs commit**, placed last on the branch, so its hash citations are the final code hashes. The baseline measurement (`2374993123`) can stay separate if it's wanted as its own record.
4. **Keep the restack process notes out of the history.** The two "record the restack" lines go into the final docs commit's log.

## Consequences

- 02a's tip changes, so 02b, 02c, 03, 04 and 05 must be restacked onto the new tip. That churn is accepted.
- The ledger must be updated last. Its `Commits` column cites the commits produced by this restructure.

## Verification required before this is final

The analysis above is static. Each new commit must:
- build on its own, at its own position in the sequence;
- pass the test suite at the point where it lands.

The split commits depend on each other as follows, and that needs confirming by building:
- commit 1 removes the wrapper macro, so every remaining use of `QVERIFY_THROWS(` must be gone by then;
- commit 1's QSKIP removals assume the guards removed in commit 2 are gone; if commit 1 lands first the skips still compile, so the order is safe, but the tests should be checked on each step;
- commit 3 documents recipes that commit 4 depends on.

## Open items

- Whether the baseline measurement stays a separate commit.
- Whether the four-way split is wanted, given the ledger's current rule that the QF rows describe "one commit". If the ledger rule stands, the split is a deliberate departure from it and the ledger should say so.
