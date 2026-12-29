# Agent skill conventions checked

These notes record conventions checked against official documentation on 2026-12-29. Agent products and discovery paths can change; recheck documentation when installing into a new version or environment.

- **Codex:** `SKILL.md` entrypoint with `name` and `description`; repository skills are discovered under `.agents/skills/`. For this repository's canonical copy under `TOOLS/skills/`, copy the complete skill folder to `.agents/skills/nubs-adventure-porting-intelligence/` in a Codex working checkout, or install it in a supported user scope. Source: [OpenAI Build skills](https://learn.chatgpt.com/docs/build-skills).
- **Claude Desktop:** custom Skills can be uploaded as a ZIP through the Skills/Plugins interface. Code execution must be enabled. This is distinct from Claude Code's local `.claude/skills/` convention. Sources: [Use skills in Claude](https://support.claude.com/en/articles/12512180-use-skills-in-claude) and [How to create custom skills](https://support.claude.com/en/articles/12512198-how-to-create-custom-skills).
- **Claude Code:** `SKILL.md` with YAML frontmatter and Markdown body; project and personal locations are `.claude/skills/<name>/` and `~/.claude/skills/<name>/`. Source: [Anthropic Claude Code skills](https://code.claude.com/docs/en/skills).
- **Hermes Agent:** skills use `SKILL.md` and progressive disclosure; the primary directory is `~/.hermes/skills/`, with external skill directories supported through `skills.external_dirs` in `~/.hermes/config.yaml`. Source: [Hermes Skills System](https://github.com/NousResearch/hermes/blob/main/apps/docs/content/en/user-guide/features/skills.md).

The adapters refer to the one root `SKILL.md` as the authority. They do not copy its technical workflow. Discovery can only be confirmed by placing/uploading the package in an installation and asking that agent to list/load it; those runtime checks remain pending.
