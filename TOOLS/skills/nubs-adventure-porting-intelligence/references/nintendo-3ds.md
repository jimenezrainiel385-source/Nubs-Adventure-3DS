# Old Nintendo 3DS target

The primary target is **Old Nintendo 3DS**. Keep it distinct from New Nintendo 3DS and New Nintendo 2DS XL. Verify exact hardware/API limits from authoritative or installed documentation when a decision depends on them; do not rely on remembered figures. Measure frame time, memory, and behavior on target hardware before making performance or compatibility claims.

Inspect texture formats, memory, resolution, audio, storage, controls, CPU/GPU cost, and toolchain support as the design develops. Treat devkitPro, devkitARM, libctru, Citro3D, Tex3DS, 3dsxtool, and emulators as candidates to check in the current environment, not guaranteed dependencies.

Physical controls are primary for gameplay. The bottom touchscreen is contextual and interactive; do not force a tab menu or add mobile-style touch controls. Preserve the original visual identity and experience. Any proposed adaptation must be justified by verified project behavior and target constraints.

An emulator is useful for early integration checks. Emulator success is not hardware validation. Do not call the port viable or impossible without representative measured evidence.
