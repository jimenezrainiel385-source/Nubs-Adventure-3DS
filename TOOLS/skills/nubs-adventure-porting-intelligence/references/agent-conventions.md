# Agent skill conventions checked

These notes record conventions checked against official documentation on 2026-12-29. Agent products and discovery paths can change; recheck documentation when installing into a new version or environment.

- **Codex:** `SKILL.md` entrypoint with `name` and `description`; repository skills are discovered under `.agents/skills/`. Sources: [OpenAI Build skills](https://learn.chatgpt.com/docs/build-skills) and [Codex skill sample](https://github.com/openai/codex/blob/main/codex-rs/skills/src/assets/samples/skill-creator/SKILL.md).
- **Claude Code:** `SKILL.md` with YAML frontmatter and Markdown body; project and personal locations are `.claude/skills/<name>/` and `~/.claude/skills/<name>/`. Source: [Anthropic Claude Code skills](https://code.claude.com/docs/en/skills).
- **Hermes Agent:** skills use `SKILL.md` and progressive disclosure; the primary directory is `~/.hermes/skills/`, with external skill directories supported. Source: [Hermes Skills System](https://github.com/hermes-agent-org/hermes/blob/main/website/docs/user-guide/features/skills.md).

The adapters refer to the one root `SKILL.md` as the authority. They do not copy its technical workflow. Discovery can only be confirmed by placing the package in an installation and asking that agent to list/load it; those runtime checks were not available during this transformation.
