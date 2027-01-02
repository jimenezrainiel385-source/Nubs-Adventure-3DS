# Troubleshooting

## Procedure not found

Confirm the input artifact, search full and partial names, aliases, and known addresses, and inspect available inventories/references. A zero-result search does not prove absence.

## Decompilation fails or is incomplete

Confirm architecture and address/body, inspect assembly and references, and check for jump-table recovery warnings. Preserve the actual error and avoid fabricating missing control flow.

## Resource decode fails

Preserve source/hash, inspect headers, compare related files, check likely compression only when supported by evidence, and inspect the consumer code. Use small discriminating experiments; avoid random algorithm guessing.

## Slow/interrupted analysis

Check for an existing auto-analysis/session and resource contention before starting another. Reuse valid prior outputs, narrow scope, preserve partial results, and resume from the last completed operation. Do not increase memory, install tools, or rerun everything without diagnosis.

## No clear path

State the blocking question, what was attempted, the actual outcome, and why it failed. Mark unresolved claims NOT DETERMINED and propose a justified next test or explain what evidence is missing.

## Port builds but a runtime resource is missing

Trace the source asset through conversion, generated output, staging, final RomFS, and the exact runtime lookup. Verify generated files and final package contents rather than trusting the link result or build variables. Check target ordering so packaging waits for converted and copied assets. Use the checklist in [port release validation](release-validation.md).

## Emulator shows a black screen, missing texture, or launch error

Capture the exact on-screen message and test the exact delivered `.3dsx`. Separate graphics initialization, resource lookup, package contents, and rendering failures. Inspect the runtime path against final RomFS contents first; rebuild and rerun after any packaging fix. Do not mark runtime validation passed until the corrected artifact visibly runs.

## Build fails only on a clean build or resource grouping

Check the real tool invocation and output location, Makefile dependency ordering, and source dimensions/atlas constraints. A stale generated file can hide a missing rule. Reproduce from clean outputs and preserve originals while making any optimized derivatives.
