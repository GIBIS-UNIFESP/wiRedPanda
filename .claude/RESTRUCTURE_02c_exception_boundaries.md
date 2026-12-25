# 02c-exception-boundaries: pending items

## Findings


## Open items

- **`.claude/REVIEW_02c_exception_boundaries.md`, checked against this branch (2026-12-21):**
  - COMMANDS-4 is closed (its live part, the stale Undo and Redo actions, is fixed at `1b6ed259d3`; the push-drop
    premise is stale). Still live at the 05 tip: IC-4 (`ICLoader.cpp:160` records and `IC.cpp:92` serializes each
    instance's bytes; measured in `IC4_BYTES_OPTIONS.md`; plan 5's P5.21 and P5.11 take it); IC-5 is decided (EB.22:
    paste and clone keep the carried files, so no code change) but for a file edited after the copy (EB.22a).
  - Hash-only: PLAN-1, PLAN-2, PLAN-3, HIST-5, HIST-6, HIST-7.
