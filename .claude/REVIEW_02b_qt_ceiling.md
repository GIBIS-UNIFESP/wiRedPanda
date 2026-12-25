# Review of `02b-qt-ceiling`: one finding is open

The review read the old line's branch (`archive/2026-12-21/02b-qt-ceiling`); the full text is in git history. Of the
eight findings left on 2026-12-20:

- **DRAG-3** is open: that macOS shows no marker of its own beside the drag's picture on Qt 6.12 has been read in Qt
  6.9.3's source only. It needs a person at a Mac (QC.12).
- COMPLETE-2, the WebAssembly build: run 51324940786, green (QC.2f).
- BUILD-1, the release build: the dry run 51430657893, green on every platform (QC.2g).
- PLAN-2, the fresh distro workflow: run 51324944938, green (QC.2h).
- COMPLETE-1, the binary's minimum on macOS: 14.4, read back by the same dry run (QC.11).
- HIST-1, HIST-2 and PLAN-5, citations of commits off the branch: closed with the branch recreated on 2026-12-23. The
  ledger's header says which hashes are the new branch's and which the old line's, and the baseline was measured again
  on the new commits (QC.6).
