# Evidence and persistent records

## Confidence labels

- **VERIFIED** — directly checked against an artifact, raw result, or reproducible execution.
- **PROBABLE** — supported by multiple independent observations, not yet decisive.
- **HYPOTHESIS** — plausible explanation awaiting a discriminating test.
- **NOT DETERMINED** — available evidence is insufficient.
- **DISCARDED** — contradicted by valid evidence; preserve the reason.

Do not promote a supplied project statement, filename, symbol, or function label to verified behavior without checking its supporting artifact. Preserve contradictory evidence.

## Finding record

For each important technical finding, record:

- Finding ID and date.
- Input artifact path and SHA-256, when applicable.
- Tool and version; exact operation and parameters.
- Raw evidence path.
- Direct observation, kept separate from interpretation.
- Confidence, limitations, and next discriminating test.

Use `unknown` or `NOT DETERMINED` for missing fields. Never fabricate addresses, formats, tool options, or results.

## Durable records

First inspect project records and follow their existing convention. Useful record types include current project state, verified discoveries, unresolved questions, decisions, and environment inventory. Keep raw outputs separate from interpreted notes; use non-colliding names. Preserve history and partial work. Update only what the current task actually established.

## Validation vocabulary

Track **INVESTIGATED**, **IMPLEMENTED**, **COMPILED**, **EXECUTED**, **TESTED IN EMULATOR**, and **VERIFIED ON HARDWARE** independently. Name the exact artifact and environment for each passed state. Emulator evidence cannot establish Old 3DS hardware compatibility.
