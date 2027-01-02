# Troubleshooting

## Procedure or symbol not found

Confirm the input artifact and inventory, search full and partial names, aliases, strings, and references. A zero-result search does not prove absence.

## Decompilation fails or is incomplete

Confirm architecture and address/body, inspect assembly and references, and preserve the actual error or warning. Do not fabricate missing control flow.

## Resource decode fails

Preserve source and hash, inspect headers, compare related files, check compression only when supported by evidence, and inspect consumer code. Use small discriminating experiments rather than random algorithm guessing.

## Slow or interrupted analysis

Check for existing analysis sessions and resource contention. Reuse valid prior outputs, narrow scope, preserve partial results, and resume from the last valid operation. Do not install tools or rerun everything without diagnosis.

## Project context is missing

State the exact missing repository/documentation paths and what was searched. Mark dependent facts NOT DETERMINED. Continue only with tasks that do not rely on those facts; do not construct substitute game lore or mechanics.

## Port builds but a runtime resource is missing

Trace the source asset through conversion, generated output, staging, final RomFS, and the exact runtime lookup. Verify package contents, target ordering, and the delivered artifact. Use [release validation](release-validation.md).

## Emulator shows a black screen, missing texture, or launch error

Capture the exact message and test the exact delivered artifact. Separate graphics initialization, resource lookup, package contents, and rendering failures. Verify runtime paths against packaged paths before treating the issue as a rendering defect.
