# Claude Current State

> Claude must update this file at session start, after each meaningful milestone, before long operations, and before ending a session.

- **Status:** IDLE
- **Last checkpoint (UTC):** 2026-12-28T00:00:00Z
- **Session ID:** NONE
- **Current task ID:** NONE
- **Current objective:** NONE
- **Last completed task:** Project intake
- **Last completed commit:** See Git history
- **Current activity:** No active Claude task recorded.
- **Files currently being modified:** None recorded.
- **Last successful test/build:** NOT RECORDED
- **Uncommitted changes:** NOT KNOWN — inspect `git status --short`.
- **Blockers:** See `CLAUDE_BLOCKERS.md`.
- **Exact next action:** Read project status and task files, then record a task before implementation.

## Checkpoint notes

Every update must replace the placeholder values above with real values. Use UTC ISO-8601 timestamps. Status must be one of:
- `IDLE`
- `IN_PROGRESS`
- `BLOCKED`
- `COMPLETED`

Never leave `IN_PROGRESS` while Claude is not actively working. Before stopping, change status to `IDLE`, `BLOCKED` or `COMPLETED` and explain why.
