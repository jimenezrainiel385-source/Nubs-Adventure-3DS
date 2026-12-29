# FULL PROJECT ARCHIVE AUDIT — Initial Intake

**Date:** 2026-12-28  
**Source archive:** `Nubs adventure(2).zip` (user-provided conversation attachment)  
**Scope:** Static inventory and inspection of included audit metadata. No source files were modified and no cleanup was performed.

## 1. Archive integrity and inventory

The ZIP directory was readable and extracted successfully in the working environment.

- ZIP entries: 2,145 files (directory entries excluded from this count).
- Uncompressed file payload: 302,616,918 bytes.
- Compressed payload: 185,581,133 bytes.
- Included original APK: 50,589,701 bytes.
- The archive contains both `00_ORIGINAL/Nubs'+Adventure_1.6_APKPure.apk` and a second APK at the project root. These appear to be duplicate placements by name/size; byte-for-byte hash comparison should be performed before treating either as redundant.

Top-level areas found:
- `00_ORIGINAL/`
- `01_AUDIT/`
- `02_EXTRACTED/`
- `02_RECONSTRUCTION/`
- `03_GRAPHICS/`
- `03_WORLD/`
- `04_ENTITIES/`
- `04_WORLD/`
- `05_CHARACTERS/`
- `05_AUDIO/`
- `06_ANIMATIONS/`
- `09_3DS/`
- `tools/`
- `viewer/`
- `port3ds/`
- `port3ds_inc1/`
- `PHASE_2_FINAL_REPORT.md`

File extensions counted across the archive include 721 PNG, 482 CIM, 433 XML, 114 OGG, 102 PARTICLE, 89 TXT, 88 BIN, 16 JSON, 10 PROPERTIES, 9 SO, 8 PY, 6 GLSL, plus source, build and documentation formats. These are archive-level counts, not necessarily unique semantic assets.

## 2. Existing extraction audit — now directly inspected

The included `01_AUDIT/project_audit.md`, `run_summary.json` and `extraction.log` report:

- APK entries: 1,283.
- Extracted successfully: 1,283; failures: 0.
- CIM decoded: 482; failures: 0; all reported RGBA8888.
- XML parsed: 433; errors: 0.
- OGG parsed: 112; failures: none.
- Sector directories containing `e.xml`: 56.
- Native libraries include libGDX, libGDX Box2D and libGDX FreeType for armeabi, armeabi-v7a and x86.
- APK SHA-256 recorded in the audit: `0fb310760f13986bd8b2481c13468fef6a24dd5bbb8f7597f8c07dd40f726286`.

The report itself explicitly notes that CIM colour and byte order still require visual verification. Therefore “482 decoded” is not equivalent to complete visual validation.

**Important count reconciliation:** the extraction report says 1,283 APK entries. The ZIP has 2,145 files total because it also includes derived graphics/world data, two port trees, tools, reports and other project materials. Do not confuse these counts.

## 3. Existing research and reconstruction outputs

The archive already contains substantial derived work:
- `02_RECONSTRUCTION/`: code findings, visual asset report, Spanish localization JSON, validation JSON, visual asset catalog JSON and 15 preview images.
- `03_WORLD/`: world manifest, entity placements, sector connections, world reconstruction report, overview image, 56 sector images and 56 grid images.
- `04_ENTITIES/`: entity catalog and script catalog.
- `04_WORLD/`: XML file inventory and XML schema summary.
- `05_CHARACTERS/`: character systems and character animation catalog.
- `05_AUDIO/`: audio catalog CSV.
- `06_ANIMATIONS/`: animation catalog, animation strips and animation analysis.
- `09_3DS/`: minimap proposal, rebuilt minimap and Old 3DS technical assessment.
- `viewer/`: HTML viewer and large `data.js` payload.
- `tools/`: extractor, build/bundle scripts, libraries and tests.

These are valuable existing results. They must be inspected and reconciled with the GitHub documentation before any re-extraction or deletion.

## 4. Two 3DS implementation trees

Both `port3ds/` and `port3ds_inc1/` contain compiled artifacts and source, but they are not identical.

Observed differences:
- `port3ds/source/` includes `main.cpp`, `core.hpp`, `tests.cpp`, `stb_vorbis.c`, `vorbis.c`.
- `port3ds_inc1/source/` additionally includes `game.hpp`.
- `port3ds_inc1/romfs/` includes `sprites.txt`, `checkpoints.txt` and an `ent/` directory with 11 files.
- Both trees contain `nubs.3dsx`, `nubs.elf`, `nubs.smdh`, object files, Makefile, build script/log, texture data, scripts, music and text.
- Their 3DSX sizes differ: 31,280,128 bytes in `port3ds_inc1` and 31,242,168 bytes in `port3ds`.

No tree can yet be declared canonical based only on these differences. Both must be compared at source, ROMFS and build-log level, then each build should be tied to its exact source snapshot and test evidence.

## 5. Immediate risks and unresolved questions

1. Duplicate APK placement: compare hashes before considering removal.
2. The two port trees are divergent; neither should be deleted or merged blindly.
3. Existing build artifacts are large but may be useful historical evidence. Preserve until reproducibility is established.
4. `03_GRAPHICS/png/assets/` appears in the directory listing but has no files in this archive; determine whether it is an empty placeholder or an incomplete output path.
5. The viewer's `data.js` is large (846,239 bytes); determine whether it is generated and whether its source/generator is preserved.
6. The archive includes only one APK version (1.6) by the visible project naming; version provenance should be documented.
7. The previous GitHub baseline documents have not yet incorporated the detailed archive inventory and existing reconstruction outputs.

## 6. Safe next steps

1. Hash both APK copies and verify identity.
2. Read `PHASE_2_FINAL_REPORT.md`, world reconstruction report, code findings, character systems, animation analysis, Old 3DS assessment, tool README and both build logs.
3. Parse the existing JSON/CSV catalogs and reconcile their counts against extracted files.
4. Compare the two port trees recursively, including source, ROMFS, Makefiles and build logs.
5. Verify the 56 sector/grid images and map connections against `world_manifest.json` and `sector_connections.json`.
6. Only after these steps, propose a canonical layout and a deletion/move plan. No deletion is authorized by this audit.

## 7. Current status

**Archive intake and initial inventory: COMPLETED.**  
**Content-level audit: IN PROGRESS.**  
**Canonical port selection: NOT DETERMINED.**  
**Cleanup/deletion: NOT STARTED.**  
**Original APK and all extracted content: PRESERVE.**
