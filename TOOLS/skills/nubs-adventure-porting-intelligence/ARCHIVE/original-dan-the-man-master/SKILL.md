---
name: dan-the-man-master
description: Investigate, extract, reconstruct, and assess a faithful Nintendo 3DS Old port of Dan the Man Classic Android 1.14.16 using reproducible binary and resource evidence.
metadata:
  short-description: Reverse engineer Dan the Man Classic
---

# Dan the Man Master

Use this skill for the Dan the Man Classic Android 1.14.16 reverse-engineering and reconstruction project. It covers four modes: **INVESTIGATE**, **EXTRACT**, **RECONSTRUCT**, and **PORT**. Infer the mode from the request; state a mode switch when it materially changes the work. Do not treat Plus or later game versions as the target.

## Start with project state

Before substantial work, inspect the project files and existing research outputs. Read the relevant references below and reuse valid results. Do not repeat an analysis unless its input, tool version, parameters, or prior result makes repetition necessary. For a first invocation or a missing state record, write a concise initial-state report from available files and the project facts in the references; label facts supplied in this skill as recorded context until independently checked against artifacts.

## Evidence rules

Label material claims **VERIFIED**, **PROBABLE**, **HYPOTHESIS**, **NOT DETERMINED**, or **DISCARDED**. Keep observation separate from interpretation. Never invent pseudocode, offsets, formats, call relationships, tool options, or capabilities. A function name alone does not prove behavior; extraction does not prove interpretation; emulator success does not prove hardware compatibility. Preserve originals and work on copies. Record provenance, hashes, tool/version, operation, raw result location, interpretation, limitations, and next check for important findings. See [evidence and records](references/evidence-and-records.md).

## Investigation workflow

1. Inventory the actual inputs and existing outputs. Verify the expected artifact and hash before drawing conclusions.
2. Check the installed integrations and their real help/schema/documentation before invoking unfamiliar operations. Prefer a connected REA/Ghidra integration when actually available; otherwise use an installed CLI or local scripts after confirming supported options.
3. Form a narrow question, search names/aliases/addresses/strings/references, and inspect only relevant procedures. Save raw outputs to files and summarize them in Markdown; avoid copying large JSON into chat.
4. Follow references only when the underlying evidence supports the link. Inspect assembly and cross-references when decompilation is incomplete, including Ghidra AArch64 jump-table issues.
5. Update persistent state and report evidence, interpretation, limitations, and the next useful experiment.

Do not assume an integration exists in a given ChatGPT/Codex session. Do not install tools or run a broad analysis without a demonstrated need. When an integration fails, capture the real error, identify the failing component, and perform one targeted diagnostic before choosing an alternative. Keep partial results resumable.

## Current priority

Continue the animation investigation from `BundleAnimation::LoadInternal` (0xe6d880), `BundleAnimationWorkerJob::Begin` (0xe6e088), and `AnimDataFile::LoadAnimDataFile`. Establish relationships using current artifact evidence. The recorded discoveries are in [verified discoveries](references/verified-discoveries.md); their status in this skill is historical project context, not a substitute for checking the current input.

## References

- Project identity, artifacts, environment, and boundaries: [project context](references/project-context.md)
- Recorded function findings: [verified discoveries](references/verified-discoveries.md)
- Evidence status and durable records: [evidence and records](references/evidence-and-records.md)
- Investigation, extraction, reconstruction, and mode gates: [methodology](references/methodology.md)
- Resource format investigation: [resource formats](references/resource-formats.md)
- 3DS Old constraints and port viability: [Nintendo 3DS](references/nintendo-3ds.md)
- Failure handling: [troubleshooting](references/troubleshooting.md)
- Port production and release checks: [port release validation](references/release-validation.md)
- Reusable report shapes: files in `templates/`

Only load the references needed for the current task. Add new technical references when repeat work demonstrates a stable, useful body of knowledge. Do not create scripts or claim automation has been implemented until its interface and behavior are confirmed in the actual environment.


