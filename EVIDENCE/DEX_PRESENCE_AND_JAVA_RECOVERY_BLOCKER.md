# DEX Presence and Java Recovery Blocker

**Date:** 2026-12-28  
**Source:** Direct inspection of the supplied `Nubs adventure(2).zip`, including `02_EXTRACTED/apk/classes.dex`, `tools/README.md`, and the extracted tool tree.

## 1. Important finding: the original bytecode is present

The archive does contain the application's Dalvik bytecode:

- Path: `02_EXTRACTED/apk/classes.dex`
- File type: Dalvik DEX version 035
- Size: 2,650,620 bytes
- SHA-256: `725fce14d3121a28c66e0cca2b64e1ad12f49ecfcca0d4fde3f9219aade33d35`

This corrects an overly broad interpretation that the archive lacks the original code artifact. It does **not** mean readable Java source has been recovered: DEX is compiled bytecode and requires a suitable decompiler/disassembler.

## 2. Tooling actually present in the archive

The bundled `tools/` directory contains:
- `nubs_extractor.py`
- `make_bundle.py`
- `build.py`
- `lib.py`
- `test_extractor.py`
- `test_build.py`
- Windows batch launchers and README

No JADX executable/JAR or APKTool distribution was found in the archive. In the current analysis runtime, commands `jadx` and `apktool` are not installed, and Python packages `androguard`, `pyaxmlparser`, and `dexparser` are unavailable. No decompilation was performed in this pass.

## 3. Documentation inconsistency

The bundled `tools/README.md` still contains a 2026-12-26 status section saying the real APK had not yet been processed and that sector/entity/animation/script parsers were future work. The archive's later dated audit outputs and parsed catalogs show that substantial subsequent extraction and parsing did occur.

This README section is stale relative to the delivered archive and should be updated only after its chronology and actual tool runs are reconciled. Do not delete the historical note; mark it as an earlier checkpoint.

## 4. Consequence for reverse engineering

We now have a concrete path to source-level investigation:

1. Preserve the DEX and record its hash (done).
2. Decompile the DEX with a reproducible JADX version/command, preferably against the exact APK and separately against the extracted DEX.
3. Store decompiler version, command line, logs, output tree and hashes.
4. Index classes and methods; map them to existing extracted evidence (Hero, Wisp, Worm, enemy classes, Box2D, scripts, entity constructors, input, save and rendering).
5. Validate decompiled control flow against script/asset evidence. Decompiled Java is a reconstruction, not the original developer's source tree; preserve uncertainty where decompiler output is ambiguous.

## 5. What is and is not established

- DEX artifact exists in the archive: **CONFIRMED**.
- DEX version and SHA-256: **CONFIRMED**.
- Readable Java source is already present in the archive: **NOT ESTABLISHED**.
- JADX/APKTool bundled in archive: **NOT FOUND**.
- Java decompilation completed in this pass: **NO**.
- Complete game behaviour reconstructed: **NO**.

## 6. Next high-value target

Recover the Java class/method graph from `classes.dex`, then focus first on:
- application entry and screen lifecycle;
- world/sector loading and entity factory;
- Hero movement, collision and damage;
- Wisp and Worm state machines and input;
- script parser/interpreter and trigger dispatch;
- enemy/boss AI;
- save/checkpoint/respawn;
- rendering, animation and audio.

Do not start implementing missing systems from guesses while this recovery remains outstanding.
