# Claude adapter

**Authoritative instructions:** [`../SKILL.md`](../SKILL.md). This adapter contains discovery and session-handling notes only; it is not a second workflow.

## Claude Desktop (Windows and macOS)

Claude Desktop supports custom Skills through its Skills/Plugins interface; this is separate from Claude Code's filesystem-based `.claude/skills/` discovery.

1. Create a ZIP whose top-level content is the complete `nubs-adventure-porting-intelligence/` skill folder. Keep `SKILL.md`, `references/`, `templates/`, and the other supporting directories together so relative links remain valid.
2. In Claude Desktop, open **Customize** or **Plugins**, go to **Skills**, choose **Create skill** / **Add**, then **Upload a skill** (the exact label may vary by UI rollout).
3. Upload the ZIP and ensure the skill is enabled. If the interface instead offers **Upload plugin**, follow the current Claude Help Center flow for uploading a custom skill package.
4. Start a fresh conversation and ask Claude to identify and load `nubs-adventure-porting-intelligence`. Verify it can read the core and a linked reference; do not treat upload alone as proof of successful invocation.

Custom Skills require code execution to be enabled in Claude. Availability and labels can vary by plan and rollout; consult the current official help pages linked in `../references/agent-conventions.md`.

## Claude Code

- Claude Code project skills use `.claude/skills/<skill-name>/SKILL.md`; personal skills use `~/.claude/skills/<skill-name>/SKILL.md`. Install the whole directory at the project location to share it with the repository, keeping the core and relative references together.
- The shared entrypoint uses standard YAML `name` and `description` frontmatter. Load linked references progressively as the task needs them.

## Session handling

- Inspect repository instructions, README, project documentation, source, build configuration, and state/evidence records before work. Preserve existing project state and avoid duplicating completed work whose inputs and evidence remain valid.
- Use only tools actually available in the current Claude environment. Check command help or tool documentation before unfamiliar operations. If a capability is missing, state that and continue only with work supported by available evidence.
- Report changes and the separate implementation/build/execution/emulator/hardware states with evidence.

Claude Desktop upload and Claude Code filesystem discovery are different installation paths. Neither has been runtime-tested for this package yet.
