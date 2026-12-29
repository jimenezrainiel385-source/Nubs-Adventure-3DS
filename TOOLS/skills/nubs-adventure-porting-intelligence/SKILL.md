---
name: nubs-adventure-porting-intelligence
description: Evidence-led investigation and faithful Old Nintendo 3DS porting support for Nubs' Adventure. Use for repository orientation, reverse engineering, resource extraction, animation reconstruction, port implementation, and validation.
---

# Nubs' Adventure — Old Nintendo 3DS Port

This is the single shared core for Codex, Claude, and Hermes. Read the matching adapter in `adapters/` only when needed. The adapter explains discovery; this file and its references define the workflow and evidence rules.

## Project boundaries

- Target the **Old Nintendo 3DS**. Keep Old and New hardware claims distinct.
- Preserve the original game experience and visual identity. Do not redesign it.
- Physical controls remain primary during gameplay. The bottom touchscreen is contextual and interactive; it must not become a forced tab menu or mobile-style touch control scheme.
- Keep user-facing reports spoiler-light. Avoid revealing story or late-game details unless the user asks.
- Do not invent game facts. Treat the user's repository and its documentation as authoritative project context, then verify claims against current files and artifacts.
- Prefer visible, executable progress. Describe exactly what exists and what evidence demonstrates it.

## Start from current project state

1. Locate the actual repository root and inspect its `AGENTS.md`, README, project instructions, source tree, build configuration, docs, issue/state logs, and generated outputs relevant to the request.
2. Find the authoritative Nubs project documentation from the repository itself. Record exact paths. If the repository or required documentation is unavailable, do not fill gaps with guesses: continue only with work that does not depend on it and report what is blocked.
3. Inspect existing state and evidence before repeating work. Reuse a result only when its input identity, tool/version, parameters, and validity still match.
4. Check available integrations, CLIs, and their actual schemas/help before relying on them. Tools vary by agent environment.
5. Preserve originals and work on copies or generated derivatives. Do not edit game source for a documentation-only task.

## Evidence and status

Use the confidence labels **VERIFIED**, **PROBABLE**, **HYPOTHESIS**, **NOT DETERMINED**, and **DISCARDED**. Keep direct observation separate from interpretation. See [evidence records](references/evidence-and-records.md).

Report these lifecycle states separately: **INVESTIGATED**, **IMPLEMENTED**, **COMPILED**, **EXECUTED**, **TESTED IN EMULATOR**, and **VERIFIED ON HARDWARE**. A build does not prove execution, and emulator success does not establish Old 3DS compatibility. Never claim an action without its corresponding evidence.

For technical findings, preserve an ID, date, input artifact and SHA-256 where applicable, tool/version, exact operation and parameters, raw evidence location, observation, interpretation, confidence, limitations, and next discriminating test. Missing data stays unknown.

## Work modes

- **INVESTIGATE:** inventory artifacts and prior work; ask a narrow question; capture raw evidence; distinguish observation from explanation.
- **EXTRACT:** preserve source bytes; establish format properties from consumer behavior and multiple samples; validate outputs against known structure/content.
- **RECONSTRUCT:** use original resources and repeatable captures where available; establish frame order, timing, references, and behavior from evidence.
- **PORT:** make scope and architecture decisions from verified project context. Trace resources through conversion, packaging, lookup, and display. Measure target performance on hardware before making hardware claims.

Read [methodology](references/methodology.md), [resource formats](references/resource-formats.md), [Old 3DS validation](references/nintendo-3ds.md), and [troubleshooting](references/troubleshooting.md) as the task requires. For runnable builds, apply [release validation](references/release-validation.md). Use the report templates when they fit; do not create empty or decorative records.

## State continuity

Before work, inspect existing project state files and their history. Update the repository's established records when appropriate. If no record convention exists and durable tracking is necessary, propose or create concise `project-state.md`, `verified-discoveries.md`, `unresolved-questions.md`, and `decision-log.md` at a location appropriate to the repository. Never claim persistence unless a file was written. Do not duplicate the repository inside this skill.

## Reporting

Give the user a concise result with changed files, evidence, validation actually performed, limitations/blockers, and next useful test. Avoid spoilers. Never imply compilation, execution, emulator testing, or hardware validation from source edits alone.
