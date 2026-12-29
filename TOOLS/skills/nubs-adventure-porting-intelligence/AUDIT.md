# Transformation audit

## Source inspected

Installed source: `C:\Users\jimen\.codex\skills\dan-the-man-master`.

The complete source was recursively inventoried and every file's contents were read before transformation. The actual source contained 13 files: the requested `SKILL.md`, seven named references plus `release-validation.md`, and four templates. The brief's expected inventory omitted `release-validation.md`; it was preserved and generalized into the active skill.

Original files and SHA-256 digests are recorded in [`ARCHIVE/original-inventory.sha256`](ARCHIVE/original-inventory.sha256). Exact source copies are in [`ARCHIVE/original-dan-the-man-master/`](ARCHIVE/original-dan-the-man-master/).

## Original inventory and dependency audit

The source entrypoint linked to every reference below and mentioned the templates directory. It had no scripts or external file dependencies. Internal Markdown links resolved within the source tree.

| Original file | Contents and dependencies |
| --- | --- |
| `SKILL.md` | Project identity, startup workflow, evidence rules, four modes, source-specific current priority, and links to all references/templates. |
| `references/evidence-and-records.md` | Confidence labels, finding fields, durable record conventions; no internal links. |
| `references/methodology.md` | Investigation, extraction, reconstruction, port gates, automation, and viability; links to `release-validation.md`. |
| `references/nintendo-3ds.md` | Target constraints and candidate architecture/tools; no internal links. |
| `references/project-context.md` | Source game/package/library identity, historical environment/tool claims, and boundaries; no internal links. |
| `references/release-validation.md` | Asset pipeline, reproducible build, runtime checks, and delivery vocabulary; no internal links. |
| `references/resource-formats.md` | Format investigation and source-specific examples; no internal links. |
| `references/troubleshooting.md` | Binary, resource, analysis, port, and emulator failure handling; links to `release-validation.md`. |
| `references/verified-discoveries.md` | Historical functions, addresses, interpretations, and tool limitation; no internal links. |
| `templates/experiment-report.md` | Question, hypothesis, inputs, operation, result, conclusion, next experiment; no internal links. |
| `templates/function-analysis.md` | Function identity, artifact, raw evidence, observations, interpretation, limitations; no internal links. |
| `templates/investigation-report.md` | Investigation metadata, observations, confidence, limitations, next test; no internal links. |
| `templates/milestone-report.md` | Milestone scope, results, evidence, risks, decision, next milestone; no internal links. |

## Decisions

- Retained and generalized evidence confidence, provenance, investigation/extraction/reconstruction/port methods, troubleshooting, resource-format validation, report templates, and release gates.
- Removed the source project's identity, binary/package identifiers, addresses, resource names, historical findings, tool paths, and environment claims from active files. None were carried into Nubs project facts.
- Added only the Nubs identity and constraints explicitly supplied in the user's brief. Repository-specific mechanics, assets, build state, and documentation remain unasserted until inspected.
- Created one authoritative shared core and three concise discovery/session adapters. Each adapter points to the same root `SKILL.md`.
- Added no scripts because no source automation was demonstrated to be reusable and verified.

## Project and Git blockers

No Nubs repository or Nubs documentation was found in the accessible `C:\Users\jimen\Documents\Codex` workspace. The current working directory and its parent are not Git repositories. Therefore the requested Nubs documentation audit, project-owned placement, dedicated Git branch, and commit could not be performed. The resulting skill is a reviewable standalone deliverable, and active instructions explicitly require repository inspection before project-specific work.

## Validation

- Source archive was copied and hashes were recorded before active transformation.
- Markdown links and referenced files were checked locally after writing.
- Active files were scanned for source-project names and distinctive identifiers; archival source is excluded from that scan by design.
- Project-specific claim scan found no invented game mechanics or repository-derived facts; documented constraints come from the user brief.
- All three adapters identify `../SKILL.md` as the sole authority.
- Codex, Claude Code, and Hermes conventions were checked against their published documentation; runtime discovery/loading could not be tested because those agent runtimes and the Nubs repository were unavailable.
