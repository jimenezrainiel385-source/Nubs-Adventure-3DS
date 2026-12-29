# Nintendo 3DS Old target

The target is **Old Nintendo 3DS**. Keep it distinct from New 3DS and New 2DS XL. Verify exact hardware/API limits from authoritative or installed documentation when a decision depends on them; do not rely on remembered figures. Measure memory and frame time on target hardware before making performance claims.

Recorded tools include devkitPro/devkitARM, libctru, Citro3D, and `3dsxtool`; Azahar is useful for early tests. Emulator success is not hardware validation. Inspect texture formats, memory budgets, resolution, audio, storage, input, and CPU/GPU cost as the design develops.

Consider a modular C++ engine with resource, animation, rendering, physics, combat, entity, audio, stage, UI, and input layers. Keep PC extraction/visualization/prototypes separate from the final runtime. Avoid dependencies without a demonstrated benefit. Do not declare viable or impossible without representative measured evidence.
