# Port Release Validation

Use this gate whenever a PORT task produces an installable or runnable 3DS build. Treat it as a risk-based checklist: it catches common integration failures but cannot prove the absence of every defect. Keep evidence for each gate and report anything not run as unverified.

## 1. Preflight and source safety

- Inspect the actual project, current build files, generated outputs, and asset directories before editing. Preserve user originals; work on copies or generated derivatives in the project.
- Confirm the real paths and versions of devkitPro, devkitARM/GCC, libctru, Citro3D/Citro2D, `make`, Tex3DS, `3dsxtool`, and any other tool the build invokes. Check the tool's own help or installed docs when behavior matters. A configured environment variable is not proof that an executable is reachable.
- Record the exact build command, working directory, environment variables, and tool versions. Distinguish sandbox or process-launch failures from project build failures.
- Inspect each source resource: dimensions, alpha, color mode, sequence, and expected in-game role. Never assume filename order equals animation order. Keep optimized derivatives traceable to originals.

## 2. Asset pipeline and runtime-path contract

For every generated asset, trace the full chain:

`original -> conversion input -> generated file -> packaged path -> runtime lookup -> displayed resource`

- Verify conversion commands and their actual output paths. Confirm generated files exist, are non-empty, and are newer than their inputs.
- Check atlas constraints against actual source dimensions and the target GPU limits. Split atlases or resize only when needed for intended presentation; retain original assets. Treat unsupported combinations and atlas-packing errors as real build failures, not reasons to drop assets silently.
- Match runtime paths exactly to package paths, including case and directory layout. If code loads `romfs:/gfx/name.t3x`, prove the final RomFS contains `romfs/gfx/name.t3x` before packaging.
- Make generated assets explicit build dependencies. The packaging target must wait for conversion and staging/copy rules; a successful link is not evidence that resources were included.
- Inspect the final package's RomFS contents or use an equivalent supported listing/extraction check. Compare expected files with actual packaged files. A plausible `.3dsx` size is a useful signal, not sufficient proof by itself.
- If a package reports a missing resource, inspect the lookup string, filesystem initialization, source output location, staging rule, and final archive in that order. Rebuild the package after correcting the first broken link in the chain.

## 3. Reproducible build gate

- Build from a clean state after the final source or asset change. Preserve the complete log and capture warnings as well as errors. Resolve stale timestamps/clock-skew warnings or explain why they do not invalidate the build.
- Verify the expected `.elf`, `.3dsx`, `.smdh` (when requested), and all packaged assets exist, have nonzero sizes, and were produced by the final build. Inspect the ELF architecture and the 3DSX metadata/container with installed tools when available.
- Confirm that the exact file delivered is the exact file tested. Repackaging or a later source edit invalidates earlier execution evidence and requires another build.
- Do not report “compiled” from generated intermediate objects, a partial log, or a prior build. Do not claim warnings are absent unless the final build log supports it.

## 4. Runtime validation gate

Use Azahar or another available emulator for early integration checks, then real Old 3DS hardware for compatibility/performance claims when available. An emulator result is not hardware validation.

At minimum, launch the final `.3dsx` from a cold start and verify:

- startup reaches the expected title/game state and does not stop at an error screen;
- every texture, font, animation, sound, and other required resource appears, including resources loaded later or on another screen;
- the top and bottom screens render correctly and no content is clipped or missing;
- primary controls, release/edge-trigger behavior, pause/resume, retry/restart, and state transitions work;
- representative success and failure paths work, and repeated attempts do not expose stale state or resource lifetime issues;
- no crash, freeze, unbounded allocation, or obvious performance collapse occurs during representative play.

Capture concise screenshots/logs or a test note that identifies the build tested. If the emulator is unavailable or access is denied, say so and do not infer runtime correctness from compilation. On hardware, measure frame time and memory before making Old 3DS stability/performance claims.

## 5. Delivery status language

Report these as separate facts:

- **Source implemented**: code and project files are present.
- **Compiled**: the final clean build completed; identify generated artifacts and warnings.
- **Package verified**: expected resources and metadata are present in the delivered container.
- **Emulator executed**: identify the emulator/build and observed paths.
- **Hardware tested**: identify the console class and actual tests.
- **Gameplay validated**: only claim this after exercising representative mechanics, controls, and outcomes; state coverage and limits.

If a gate is blocked, name the concrete blocker, the checks that did pass, and the next test needed. Do not use “finished”, “stable”, “tested”, or “works on Old 3DS” to cover unverified gates.
