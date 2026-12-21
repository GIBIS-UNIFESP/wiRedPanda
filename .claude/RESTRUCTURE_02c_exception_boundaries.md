# 02c-exception-boundaries: pending items

## Findings

1. **Two commits do not build on their own.** `a34c293f2a` (save writes the bytes an IC holds when its file is gone) and `34e27b965b` (sub-circuit drop) use `PANDACEPTION_WITH_CONTEXT`. Read at their parents, the includes and members they need are present, but a per-commit compile has not run. The rules leave a per-source compile to CI's Build workflow. Pending: a CI result, or your approval for a local per-commit compile.

20. **Release-notes behaviour list.** Blocked on your approval (EB.23).

## Open items

- **EB.21 (COMMANDS-5):** `abandon()` asserts on a record that a drop left diverged from the scene. Blocked on your decision.
- **EB.22 (IC-5):** the `files` entry travels with paste and clone drags as well as undo snapshots. `SerializationContext.h` now says so, but no ledger records the decision. Blocked on your ruling: keep paste and clone reading the carried files, or restrict them to undo and redo snapshots.
- **`.claude/REVIEW_02c_exception_boundaries.md`, checked against this branch (2026-12-21):**
  - Still live at the 05 tip: COMMANDS-4 (`Scene::pushCommand()` still pushes without a check, `App/Scene/Scene.cpp:716`); IC-4 (`ICLoader.cpp:160` records and `IC.cpp:92` serializes each instance's bytes; needs the heaptrack run the review names); IC-5 (see EB.22).
  - Hash-only, deferred to the final stale-hash sweep (needs approval): PLAN-1, PLAN-2, PLAN-3, HIST-5, HIST-6, HIST-7.
