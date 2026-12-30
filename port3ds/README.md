# port3ds â€” Old Nintendo 3DS

This directory contains the current C++ port prototype and its local asset converter.

## Public repository policy

The original APK and extracted game assets are not included. Do not commit ROMFS data,
textures, audio, maps, animation atlases, extracted XML/Java, or generated binaries.
The `.gitignore` at repository root excludes common generated and original-asset paths.

## Local build

1. Keep the original archive and extracted assets outside Git.
2. Extract the APK locally into the sibling path `02_EXTRACTED/apk/`.
3. Install devkitPro, devkitARM, libctru, citro2d, citro3d, Python and Pillow.
4. Run `compilar.bat` from this directory.

The converter writes generated files into `romfs/`. Those files are local build inputs,
not source-controlled project content.

## Status

This is an incomplete prototype. Its tile-grid collision model is an approximation,
not the original Box2D implementation. A successful compile does not establish gameplay
parity, emulator validation, or Old 3DS hardware verification.
