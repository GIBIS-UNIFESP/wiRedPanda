# 03-element-types: pending items

## Findings

13. **`ElementHandler::KeyedProperty` and `keyedProperties()` are not yet in the table commit.** The struct is in `MCP/Server/Handlers/ElementHandler.h` from the test commit (`40b7b0d5da`), while the table commit (`41ec4d35ea`) still defines it in its `.cpp`. Move the struct and the declaration of `keyedProperties()` into the table commit, so the header is consistent there. This needs a history rewrite of 03, 04 and 05.

15. **`Element::setParam` asserts on a wrong-kind value in debug.** The `Q_ASSERT_X` at `Element.cpp:~155-158` stops a debug build where release changes nothing. Pending: a debug run with one deliberate wrong-kind call, and a check that no caller in `App/` or `MCP/` sends a wrong kind. The static grep finds none.

23. **Release notes.** The guide stays. The release-notes section of plan 3 (69 lines, names plan IDs, "not yet confirmed by ear") is to be moved out or trimmed when the release is cut. Pending: the claim "files saved by this version open in the previous release" needs a ledger row or a correction before the release notes state it.

## Open items

- **Run-only mutation claims, by commit** (each needs a debug build and one deliberate break): `0f9a84d5bb` ("shown to fail"), `4304a11fbc` (`testShownSlotWithTwoDriversOnAnInput`), `406d0f0876` (audio tests), `5069007228` (node tests), `19b6fd8e9c` (repaint tests), `ac755cb7ac` (clock tests), `4c60a008d1` (nine mutations), `07fe098f5c` (four mutations), `8b6fcadb74` (thirteen mutations), `cf2a2d5c86` (mutation claims), `36aa56ab0b` (repaint test), `291a5251b6` (port-Active assumption).
- **Per-commit build:** each commit of 03, 04 and 05 needs a build and its scoped tests. The exec is the user's to run.

## Cleanup (needs approval)

- Backup refs: `refs/backup/03-element-types-*`, `refs/backup/04-ics-and-format-*`, `refs/backup/05-semantics-*`, and `refs/backup/05-semantics-before-6bec-fix` with `refs/backup/02-master-fixes-before-6bec-fix`.
- Scratch worktrees `/var/tmp/wiredpanda-scratch/r03` and `r04`, and the archives under `/var/tmp/wiredpanda-scratch/`.
- The exec worktree `/var/tmp/wiredpanda-exec` stays.

## Not committed

This file is in the working tree and is not committed. Commit it when asked.
