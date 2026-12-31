# SHARED AGENT STATUS

**Last registry update:** 2026-12-30  
**Branch:** `integration/port3ds-source`  
**Meaning:** This is a manually maintained checkpoint registry, not a live presence detector. An agent is only considered active when it has written a current session entry.

| Agent | Role in project | Recorded status | Current task | Last recorded activity | Next action |
|---|---|---|---|---|---|
| ChatGPT | Research, reverse-engineering direction, documentation, repository coordination and audits | IDLE after continuity setup | None | This commit; see common activity log | Pick next research/audit task and register start |
| Claude | Programming and implementation when assigned | DONE (session ended) | CIN-ENV-003 grass particles; GAP-014..017 | 2026-12-30: local changes, see EVIDENCE/CIN-ENV-003_REPORT.md | Compile, compare with original video, commit |
| Codex | Repository coordination, infrastructure and bounded build/test audit | DONE — INFRA-001 (partial scope; media processing blocked) | Added local metadata/query, VIEW, visual comparison, runner, CI and handoffs; inventoried 13 video hashes; tests/build pass | 2026-12-30; published at `4f0ff21454698388d12b3f2d5092a19978079c32` | Enable approved FFmpeg/FFprobe before stream probing and adaptive extraction; keep GAP-001 functional verification pending |
| Hermes | No standing assignment in current project protocol | NOT TRACKED | None | No verified session entry | Do not assume work; register only when explicitly assigned |
| Antigravity | Old 3DS port implementation, asset verification, build validation | DONE (session ended) | MASTER-RECON-001 | 2026-12-30: inventoried & analyzed Pass 1 of all 13 videos (5h34m), mapped 56 sectors/34 scripts/2,917 entities, published parity audit/gap register/roadmap, fixed `GAP-001` (`lost.ogg` sector music) | Resume from `TASKS/MASTER_GAP_REGISTER.md` (Milestone 2: hazards, death flash, boomerang) and Azahar test of `port3ds/nubs.3dsx` |

## How to read this file

- `ACTIVE`: agent has started a task and recorded its session.
- `IDLE`: agent explicitly recorded that it has no current task.
- `BLOCKED`: agent recorded a blocker and its impact.
- `NOT TRACKED`: no reliable status has been recorded; this does not mean the agent is unavailable.
- `DONE`: session ended and handoff was published; not a claim that the overall project is finished.

Each agent must update this file when starting, pausing, blocking or ending a session. Do not infer live activity from old entries.
