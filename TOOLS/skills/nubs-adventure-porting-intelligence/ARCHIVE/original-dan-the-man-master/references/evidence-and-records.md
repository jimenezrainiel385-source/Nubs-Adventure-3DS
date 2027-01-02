# Evidence and persistent records

## Confidence labels

- **VERIFIED**: directly checked against an artifact, raw tool result, or reproducible execution.
- **PROBABLE**: supported by multiple independent observations, not yet confirmed decisively.
- **HYPOTHESIS**: plausible explanation awaiting a discriminating test.
- **NOT DETERMINED**: available evidence is insufficient.
- **DISCARDED**: a valid observation contradicts the claim; preserve why it was rejected.

Never silently promote a supplied context statement or a function label to verified behavior. Record contradictory evidence rather than overwriting it.

## Finding record

For each significant claim, capture: ID; date; status; source path and SHA-256; address when relevant; tool and version; exact operation/parameters; raw evidence path; concise observation; separate interpretation; confidence; limitations; next discriminating check. Record missing fields as unknown rather than fabricating them.

## Durable project files

Maintain `project-state.md` (current phase, inputs, work completed, next task), `verified-discoveries.md` (findings and their evidence), `unresolved-questions.md`, `decision-log.md`, and `environment-inventory.md` where the project maintains them. First inspect for existing files and retain history. Keep raw outputs separate from interpreted reports; use timestamped or otherwise non-colliding names. Save partial results and resume from the last valid operation.

Each important investigation report should include summary, evidence, interpretation, limitations, and next objective. Do not claim that persistence was updated unless a file was actually written.
