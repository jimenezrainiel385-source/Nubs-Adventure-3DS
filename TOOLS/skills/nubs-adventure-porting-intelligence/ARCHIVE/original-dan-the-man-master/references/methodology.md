# Methodology and mode gates

## INVESTIGATE

Inventory original files, libraries, architectures, hashes, resources, tool versions, and prior work. For binary questions use the available REA/Ghidra capabilities to search procedures, symbols, strings, references, call paths, structures, virtual tables, parameters, and indirect calls. Narrow each query to a question. Save raw outputs and link them from concise notes. Check assembly when decompilation is incomplete.

## EXTRACT

Work into a separate destination, preserving source bytes. Identify the consumer/reader in code where possible. Establish headers, offsets, lengths, endian order, tables, compression, checksums, and references from observations. Compare multiple samples. Build a decoder only after there is a falsifiable format model and validation corpus; report exactly what has and has not been validated.

## RECONSTRUCT

Prefer original sprites, atlases, animation data, and configuration over manual redrawing. Establish frame/resource references, sequence, timing, transitions, and rendering from evidence. Use original-game video/captures to measure motion, attacks, collisions, and transitions when available. Compare repeatable captures. Extraction alone is not a reconstructed animation.

## PORT

Do not start a full port until critical resources and systems are understood enough to make an architecture and scope decision. For release builds, use [port release validation](release-validation.md) as a required production gate: prove asset conversion, packaging paths, runtime loading, controls, and artifact identity separately. Compilation alone is not runtime validation. Assess Android-specific dependencies, rendering, memory, threads, audio, physics, input, and content. A C++/devkitPro/libctru/Citro3D engine is a candidate architecture, not a proven requirement. PC tools/prototypes may support resource inspection and behavior comparisons. Godot/Unity can be considered for prototyping, not assumed to export to Old 3DS.

## Automation

First discover actual connected tools in the current session. Prefer available MCP integration when it covers the task, otherwise confirmed CLI capabilities, then local scripting. Query real `--help`, schema, or installed documentation before using unknown REA options. Avoid giant exports, repeated queries, and whole-program decompilation without a specific need. Cache outputs only with artifact hash, tool version, parameters, and validity checks. Limit query scope and make work resumable. If PowerShell cannot reach WSL, diagnose the actual integration boundary before proposing a bridge. Do not claim a reusable automation pipeline exists until implemented and exercised against the real interface.

## Viability evidence

The viability report must address relevant resource inventory, reproducible extraction and interpretation, at least one original animation reconstructed, a representative stage, essential engine behavior, Android dependencies, Old 3DS budgets, risks, and remaining work. Neither successful Ghidra decompilation nor an emulator hello-world is sufficient evidence of viability.

