# Claude adapter

**Authoritative instructions:** [`../SKILL.md`](../SKILL.md). This adapter contains discovery and session-handling notes only; it is not a second workflow.

- Claude Code project skills use `.claude/skills/<skill-name>/SKILL.md`; personal skills use `~/.claude/skills/<skill-name>/SKILL.md`. Install the whole directory at the project location to share it with the repository, keeping the core and relative references together.
- The shared entrypoint uses standard YAML `name` and `description` frontmatter. Load linked references progressively as the task needs them.
- Inspect repository instructions, README, project documentation, source, build configuration, and state/evidence records before work. Preserve existing project state and avoid duplicating completed work whose inputs and evidence remain valid.
- Use only tools actually available in the current Claude Code environment. Check command help or tool documentation before unfamiliar operations. If a capability is missing, state that and continue only with work supported by available evidence.
- Report changes and the separate implementation/build/execution/emulator/hardware states with evidence.

Convention checked against Anthropic’s current Claude Code skills documentation (linked in `../references/agent-conventions.md`). No Claude Code installation/runtime was available here, so discovery was not runtime-tested.
