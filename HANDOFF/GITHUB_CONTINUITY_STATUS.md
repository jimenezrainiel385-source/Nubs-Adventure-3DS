# GitHub Continuity Infrastructure — 2026-12-29

## Scope
This file records the state of the repository's remote continuity infrastructure. It does not claim that the local development worktree, original game archive, or all prototype source files are present in GitHub.

## Changes published
- `b38b2d50f3892de43445c9b7021828990e33d633` — watchdog parser accepts the plain Markdown field format used by `HANDOFF/CLAUDE_CURRENT_STATE.md`.
- `8f9a5bf46c1631128a0718f605bc3908896316b3` — added `HANDOFF/CLAUDE_BLOCKERS.md`.
- `1895fd595080ad4454edb06ae381f2b3c42b847f` — added regression tests for idle, completed, missing timestamp, and invalid status cases.
- `a53da70310e39c32588b23acb33de680552140ff` — workflow runs watchdog unit tests on relevant pushes as well as on its schedule/manual dispatch.
- `45c5b69178ec0a005bccc5c262e2a8f777077355` — protocol now requires pushing coherent commits before calling checkpoints durable.
- `a6b5648155fc77f3cf8d01b8d0c3395a9aa26d98` — corrected bold Markdown field parsing after CI exposed a failing regression test.

## Verified facts
- Default branch: `main`.
- Repository is currently **public** according to GitHub repository metadata.
- The current-state file still records Claude as IDLE and AUDIT-001 as performed by ChatGPT. It was not rewritten to attribute these infrastructure edits to Claude.
- Workflow YAML and test source have been published. The workflow is configured for a 15-minute schedule, manual dispatch, and relevant pushes.

## Remaining external prerequisites
- **Verified 2026-12-30:** GitHub Actions run #7 completed successfully on commit `a6b5648155fc77f3cf8d01b8d0c3395a9aa26d98`. All four regression tests passed; the checkpoint freshness step also passed. [Run #7](https://github.com/jimenezrainiel385-source/Nubs-Adventure-3DS/actions/runs/52750390969).
- Any uncommitted or unpushed files on a developer/agent machine.
- Shared access to the 186 MB original archive.
- Presence of the full port source tree and build artifacts in this repository.

## Required operating procedure for every agent
1. Before work: inspect `git status --short`, `git branch --show-current`, `git remote -v`, and `git log -8 --oneline --decorate`. Preserve all existing uncommitted work.
2. Work only on the existing project repository and branch unless the project owner explicitly approves otherwise.
3. After a coherent increment, run relevant tests and record exact commands/results.
4. Commit and push the increment. A local commit alone is not a remote checkpoint.
5. Update the agent-specific current-state and append-only work log with changed paths, evidence, commit SHA, remaining blockers, and exact next action; push those handoff changes too.
6. If push fails, keep local changes intact and record the exact error. Never claim the remote contains work that was not pushed.
7. Never upload original game archives, APKs, copyrighted extracted assets, secrets, or large binaries without an explicit licensing and storage decision.

## External prerequisites requiring owner/environment action
- To make this repository private, the owner must change repository visibility in GitHub Settings. This was intentionally not changed by this maintenance pass.
- The original archive is currently recorded as being in ChatGPT Library, not in this GitHub repository. A shared, approved storage location must be selected and access tested.
- Full source recovery requires the actual local project working tree to be pushed by the machine/agent that has it. GitHub cannot recover uncommitted files from another computer.
