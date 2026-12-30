# SHARED AGENT STATUS

**Last registry update:** 2026-12-30  
**Branch:** `integration/port3ds-source`  
**Meaning:** This is a manually maintained checkpoint registry, not a live presence detector. An agent is only considered active when it has written a current session entry.

| Agent | Role in project | Recorded status | Current task | Last recorded activity | Next action |
|---|---|---|---|---|---|
| ChatGPT | Research, reverse-engineering direction, documentation, repository coordination and audits | IDLE after continuity setup | None | This commit; see common activity log | Pick next research/audit task and register start |
| Claude | Programming and implementation when assigned | IDLE (last recorded checkpoint) | None | Existing Claude checkpoint; no new Claude session claimed | Read shared protocol and await/receive a specific task |
| Codex | No standing assignment in current project protocol | NOT TRACKED | None | No verified session entry | Do not assume work; register only when explicitly assigned |
| Hermes | No standing assignment in current project protocol | NOT TRACKED | None | No verified session entry | Do not assume work; register only when explicitly assigned |
| Antigravity | Old 3DS port implementation, asset verification, build validation | VERIFICACIÓN PENDIENTE | CIN-ENV-002 | 2026-12-30: restored zoom 2.0, slowed clouds, normalized mountain parallax, upgraded `entities.bin` to lossless `GPU_RGBA8`, implemented checkpoint state machine (`UNACTIVATED`/`ACTIVATING`/`ACTIVATED`); compiled `nubs.3dsx` (no Azahar run yet) | Test `port3ds/nubs.3dsx` in Azahar; attach captures/MP4 to tune timing and inspect `heroPunched`/`heroKicked` |

## How to read this file

- `ACTIVE`: agent has started a task and recorded its session.
- `IDLE`: agent explicitly recorded that it has no current task.
- `BLOCKED`: agent recorded a blocker and its impact.
- `NOT TRACKED`: no reliable status has been recorded; this does not mean the agent is unavailable.
- `DONE`: session ended and handoff was published; not a claim that the overall project is finished.

Each agent must update this file when starting, pausing, blocking or ending a session. Do not infer live activity from old entries.
