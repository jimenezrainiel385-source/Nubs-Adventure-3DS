# Codex adapter

**Authoritative instructions:** [`../SKILL.md`](../SKILL.md). This adapter contains discovery and session-handling notes only; it is not a second workflow.

- Codex skills require `SKILL.md` with `name` and `description`. Repository skills are discovered under `.agents/skills/` from the current directory upward. To install this skill in the Nubs repository, place the whole directory at `.agents/skills/nubs-adventure-porting-intelligence/` (or another supported Codex scope). Keep this shared `SKILL.md` and its relative references together.
- Start by inspecting repository instructions, README, project documentation, source, build configuration, and state/evidence records. Respect local `AGENTS.md` instructions.
- Read the shared core, then only the references needed for the task. Preserve existing project state and raw evidence; do not duplicate finished work when its provenance still matches.
- Use only integrations and tools visible in this Codex session. Check available schemas/help before operations. Report unsupported tools as unavailable and proceed only where evidence permits.
- Report changed paths and lifecycle evidence separately. Do not claim a run, build, emulator check, or hardware check unless performed.

Convention checked against the current OpenAI “Build skills” documentation (linked in `../references/agent-conventions.md`). This package was not installed into a Nubs repository because that repository was not available in the inspected workspace.
