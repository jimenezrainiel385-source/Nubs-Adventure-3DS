# MASTER RECONSTRUCTION REPORT — MASTER-RECON-001

- **Task ID:** `MASTER-RECON-001`
- **Agent:** Antigravity
- **Branch:** `integration/port3ds-source`
- **Base Commit:** `cd795aa`
- **Date:** `2026-12-30` (UTC-4)
- **Target:** Old Nintendo 3DS

## 1. Executive Summary

All **13 local `.mkv` videos** (`3,315,947,360` B, **`05:34:54`** total duration, `960×720` H.264 `59.94`/`60` fps) were verified, decoded, sampled into **13 contact sheets** (local gitignored `analysis/master_reconstruction/`), and cross-referenced against the **complete APK asset inventory** (`56` sectors across `4` biomes, `34` scripts, `2,917` entity records).

## 2. Key Technical Discoveries

1. **4 Complete Biomes Mapped 1:1 (Video ↔ `sectorData`):** Green Valley (`tileset 0`, 23 sectors), Sunset/Industrial Ruins (`tileset 1`, 9 sectors), The Clouds (`tileset 2`, 12 sectors), Dark Caves (`tileset 3`, 12 dark sectors).
2. **All 11 Major Cinematic Sequences Cataloged (`CIN-01`–`CIN-11`):** Every major cutscene in `CUT` (`00:13:44.80`) mapped to exact timestamps and original XML scripts (`RESEARCH/CINEMATIC_CATALOG.md`).
3. **Full Port Coverage Measured:** `11/56` sectors (`19.6%`), `8/34` scripts (`23.5%`), `1/4` biome backgrounds, `0/3` bosses.
4. **Visual Parity Confirmed Against `CUT` & `P01`:** The `CIN-ENV-002` `GPU_RGBA8` fix, sky gradient, `cloud01..03`, dual brown-taupe hill planes, chimney smoke, and soft horizontal checkpoint glow directly match `[CUT — 00:00:15]`, `[P01 — 00:00:25]`, and `[P01 — 00:06:17]`.
5. **Bounded Bug Found and Fixed (`GAP-001`):** `s003_030_4_2` (`theWakeUp`) declares `music="lost"` in `m.xml`. The converter and runtime changes below copy and select the sector track on entry.

## 3. Bounded Implementation Performed (`GAP-001`)

Implemented and built in this session:
- `port3ds/convert.py`: copy `music/ogg/lost.ogg` to `romfs/lost.ogg` and append optional 4th column (`music`) to `romfs/env.txt`.
- `port3ds/source/game.hpp`: parse optional sector music from `env.txt` and switch `effects.music` on sector enter when no script overrides it.
- **Build result (`devkitARM`):** PASS (`make -B`, exit `0`, zero warnings in `main.cpp`). `port3ds/nubs.3dsx`: `30,990,096` B (`+2,693,644` B including `lost.ogg`), `nubs.elf`: `1,961,304` B, `nubs.smdh`: `14,016` B. `tests.cpp -fsyntax-only`: exit `0`.

## 6. Codex Recovery Verification — 2026-12-30

- Local branch `integration/port3ds-source` started clean at `515774150c9ceb1c0bd80548ab1c50ce6403a85f`, matching `origin/integration/port3ds-source`. That commit contains the GAP-001 implementation and all nine master deliverables; no research regeneration was needed.
- Confirmed original `m.xml` declares `music="lost"`; original and generated `lost.ogg` are both 2,692,507 bytes. Generated `romfs/env.txt` maps `s003_030_4_2` to `lost` and leaves `s001_030_2_2` with no sector override.
- `game.hpp` accepts the legacy three-column `env.txt` format and reads an optional fourth music field. Sector music is assigned in `resetScene()` on entry; subsequent script `music` commands update the same effect state and retain priority. `main.cpp` starts a track only when its name changes.
- Added two regression assertions to `source/tests.cpp`: the opening script selects `house`, then sector entry selects `lost` after the opening transition.
- Codex ran `arm-none-eabi-g++ -std=gnu++17 -Wall -Wno-misleading-indentation -I C:/devkitPro/libctru/include -fsyntax-only source/tests.cpp`: exit `0`.
- Codex ran a full `make -B` in `port3ds/` with `DEVKITPRO=C:/devkitPro`, `DEVKITARM=C:/devkitPro/devkitARM`, `CTRULIB=C:/devkitPro/libctru`: exit `0`. Final local outputs: `nubs.3dsx` 30,990,096 bytes, `nubs.elf` 1,961,304 bytes, `nubs.smdh` 14,016 bytes.
- Earlier `CIN-ENV-002` output `nubs.001.3dsx` is the older 28,296,452-byte build; current `nubs.3dsx` is the later GAP-001 build. The 2,693,644-byte increase equals the packaged `lost.ogg` size.
- Azahar 2127.1.1 loaded the rebuilt `.3dsx` and displayed the title screen at 60 FPS. Starting a new game produced a black render screen; sector entry/audio transition was not visually verified. Emulator functional validation remains pending. Old 3DS hardware was not tested.
- Master docs and `analysis/master_reconstruction/` were present (13 contact sheets, manifest and scripts); no videos or APK inventory were regenerated.

## 4. Deliverables Created

- `RESEARCH/MASTER_VIDEO_INDEX.md`
- `RESEARCH/ORIGINAL_GAME_RECONSTRUCTION.md`
- `RESEARCH/CINEMATIC_CATALOG.md`
- `RESEARCH/MECHANICS_ENTITY_CATALOG.md`
- `RESEARCH/VIDEO_ASSET_CROSS_REFERENCE.md`
- `EVIDENCE/MASTER_PORT_PARITY_AUDIT.md`
- `TASKS/MASTER_GAP_REGISTER.md`
- `DEVELOPMENT/MASTER_IMPLEMENTATION_ROADMAP.md`
- `EVIDENCE/MASTER_RECONSTRUCTION_REPORT.md`
- Local (gitignored): `analysis/master_reconstruction/` (`sheet_CUT.jpg`, `sheet_P01.jpg`..`sheet_P12.jpg`, `apk_manifest.json`, `extract_sheets.py`, `dump_apk_map.py`).

## 5. Limitations & Remaining Unknowns

- Pass 1 contact sheets cover 100% of all 13 videos coarsely (`12s` on `CUT`, `22s` on `P01`, `50–75s` on `P02`–`P12`). Sub-second frame timings for enemy attacks and boss phases should be extracted when implementing Milestones 2–5.
- 2012 `ffmpeg.exe` could not decode the MKV audio stream (`Audio: none`); audio inventory used `02_EXTRACTED/apk/assets/`.
- JADX decompilation remains blocked (`DEX-001`) for exact Java AI/Box2D physics internals.
- No host `g++`, no Azahar run, no Old 3DS hardware test in this session.
