# Hermes adapter

**Authoritative instructions:** [`../SKILL.md`](../SKILL.md). This adapter contains discovery and session-handling notes only; it is not a second workflow.

- Hermes uses `SKILL.md` skills with `name` and `description` metadata and supports additional external skill directories. Its documented primary directory is `~/.hermes/skills/`. Install or point Hermes at this package directory according to the actual installation's external-directory configuration; keep the core and relative references together.
- Invoke through Hermes skill discovery or its slash command. Read the shared core first and load references progressively.
- Inspect repository instructions, README, project documentation, source, build configuration, and evidence/state records before acting. Preserve state and reuse only results with matching provenance.
- Toolsets vary. Check actual available toolsets before using them; do not assume terminal, web, REA, Ghidra, compiler, emulator, or hardware access. State unavailable capabilities.
- Report evidence-backed changes and each validation state separately.

Convention checked against Hermes Agent’s current Skills System documentation (linked in `../references/agent-conventions.md`). No Hermes installation/runtime was available here, so discovery was not runtime-tested.
