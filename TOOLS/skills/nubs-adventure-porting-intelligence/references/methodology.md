# Porting and investigation methodology

## INVESTIGATE

Inventory actual inputs, resources, architecture, hashes, tool versions, and prior work. Define one narrow question. Search relevant symbols, strings, references, call paths, structures, and resource consumers with tools confirmed in the current environment. Save raw output and summarize it. Inspect lower-level evidence when decompilation or metadata is incomplete.

## EXTRACT

Work in a separate destination and preserve source bytes. Treat extensions and readable strings as clues. Establish headers, offsets, lengths, endian order, tables, compression, checksums, and cross-references from observations and consumer code. Compare multiple samples. Build a decoder only after a falsifiable format model exists; validate output against known data and record malformed or unknown regions.

## RECONSTRUCT

Prefer original sprites, atlases, animation data, and configuration over redrawing. Establish resource references, frame sequence, timing, transitions, and rendering from evidence. Use repeatable captures of the original game when available. Extraction alone is not animation reconstruction.

## PORT

Use repository evidence to identify behavior and architecture. Assess rendering, memory, threading, audio, physics, input, content, and platform dependencies. Keep extraction/visualization tools separate from the runtime. Do not assume an engine or toolchain before inspecting the project and confirming installed capabilities. Establish scope and a representative vertical slice before claiming feasibility.

## Automation and tool limits

Discover actual integrations and installed tools in the current agent environment. Check real help, schemas, or installed documentation before unfamiliar operations. Do not assume REA, Ghidra, emulator, compiler, WSL, or hardware access exists. If a tool is unavailable, report the unavailable capability and continue with supported evidence sources. Keep work resumable and avoid broad analysis without a demonstrated need.

## Viability evidence

A viability assessment should cover representative resources, repeatable extraction and interpretation, an original animation reconstructed, a representative stage or equivalent slice, essential engine behavior, dependencies, Old 3DS budgets, risks, and remaining work. A successful analysis or emulator hello-world alone is not proof of viability.
