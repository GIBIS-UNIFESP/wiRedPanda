# 02c-exception-boundaries: pending items

## Findings

20. **Release-notes behaviour list.** Blocked on your approval (EB.23).

## Open items

- **`.claude/REVIEW_02c_exception_boundaries.md`, checked against this branch (2026-12-21):**
  - COMMANDS-4 is closed (its live part, the stale Undo and Redo actions, is fixed at `1b6ed259d3`; the push-drop premise is stale). Still live at the 05 tip: IC-4 (`ICLoader.cpp:160` records and `IC.cpp:92` serializes each instance's bytes; the review asks for a heaptrack run, which is not installed here); IC-5 is decided (EB.22: paste and clone keep the carried files, so no code change).
  - Hash-only: PLAN-1, PLAN-2, PLAN-3, HIST-5, HIST-6, HIST-7.
