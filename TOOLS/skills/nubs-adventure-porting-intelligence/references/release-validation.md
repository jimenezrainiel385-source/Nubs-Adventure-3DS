# Port release validation

Use this gate whenever a PORT task produces a runnable or installable 3DS build. Keep evidence for each gate and report anything not run as unverified.

## Preflight and asset pipeline

- Inspect the actual project, build files, generated outputs, and asset directories before editing. Preserve originals.
- Confirm paths, versions, and help/documentation for tools the build invokes. Environment variables do not prove executables are reachable.
- Record build command, working directory, environment, and versions. Separate launcher/sandbox errors from build errors.
- For every generated asset, trace `original -> conversion input -> generated file -> packaged path -> runtime lookup -> displayed resource`.
- Verify generated outputs, case-sensitive runtime paths, packaging dependencies, and final RomFS contents. A plausible package size does not prove assets were included.

## Reproducible build

- Build from a clean state after the final change. Preserve the complete log and warnings.
- Verify expected ELF, 3DSX, SMDH when requested, metadata, and packaged assets exist, are non-empty, and came from the final build.
- Confirm the delivered file is the file tested. A later edit or repack invalidates earlier execution evidence.
- Do not report compiled from intermediate objects, partial logs, or a prior build.

## Runtime checks

Use an available emulator for early checks and Old 3DS hardware for hardware claims. Cold-launch the final artifact and inspect startup, required resources, both screens, physical controls, pause/resume/retry/state transitions, representative paths, crashes/freezes, and obvious performance failures. The touchscreen must remain contextual and interactive. Capture concise evidence tied to the tested build. Measure memory and frame time on hardware before making stability/performance claims.

## Status language

Report source implementation, compilation, package verification, emulator execution, hardware testing, and gameplay validation as separate facts. State coverage and limits. If blocked, name the blocker, passed checks, and next test. Never use “works on Old 3DS” to cover unverified gates.
