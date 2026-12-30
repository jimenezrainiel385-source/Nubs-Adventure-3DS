# INFRA-001 — Local Observability and QA Infrastructure

**Date:** 2026-12-30
**Branch:** `integration/port3ds-source`
**Published commit:** `4f0ff21454698388d12b3f2d5092a19978079c32` (remote branch confirmed at this SHA; handoff closeout follows)
**Target:** Old Nintendo 3DS project; this task did not change game source.

## Initial state

- Checkout was clean at `0dc741ff7fbd01039c87fadd2ff110ade6a27d22`, matching `origin/integration/port3ds-source`.
- Existing project docs describe the shared agent protocol and an earlier coarse video pass. The older contact sheets and video claims were not regenerated in this session.
- Thirteen `.mkv` sources were present in `C:\Users\jimen\Downloads\Nubs adventure\GAMEPLAYS VIDEOS`.
- Python 3.14.10 and Pillow were available. FFmpeg/FFprobe, OpenCV, NumPy, SceneDetect and Tesseract were not detected by PATH/import checks.

## Implemented

- `tools/video_reconstruction/query.py`: hashes source files; probes stream metadata if ffprobe exists; locates a source by name/timestamp; can extract a still if ffmpeg exists. Metadata index defaults under ignored `analysis/`.
- `tools/view/view.py`: local status CLI, registration/event CLI, read-only HTTP dashboard and metadata-based conflict warnings. Agent records are per-agent atomic JSON; event records use unique files. It is cooperative and does not monitor processes.
- `tools/visual_qa/compare.py`: same-sized RGB pair comparison with absolute difference map, normalized MAE, histogram L1 and global luminance SSIM. Every result is marked `REVIEW_REQUIRED`.
- `tools/testing/run.py`: standard-library unittest runner and conservative scan of tracked files for media/build suffixes.
- Four controlled fixture tests; integration/Old 3DS infrastructure workflow and CLI/handoff documents.
- Updated shared skill with discovery and use directions for the new repository tools. This is a local shared-skill change outside the Git repository and is not part of the repository commit.

## Video inventory

The inventory command processed 13/13 files and hashed 3,315,947,360 bytes. Exact per-file names, paths, sizes, and SHA-256 values are in the local ignored file `analysis/master_reconstruction/manifests/video-index.json`. FFprobe was unavailable, so 0/13 stream metadata records were probed; duration, dimensions, FPS, codecs, and audio remain unknown in this new manifest. No frames, events, sequences, or contact sheets were generated in this session.

## Validation

- `python tools/testing/run.py`: **9 tests passed**, no tracked prohibited candidates found. A controlled fixture verified duplicate active file ownership is reported.
- Old 3DS build: `make -B` passed after setting `DEVKITPRO=C:/devkitPro`, `DEVKITARM=C:/devkitPro/devkitARM`, and `CTRULIB=C:/devkitPro/libctru`. Outputs: `nubs.3dsx` 30,990,096 B; `nubs.elf` 1,961,304 B; `nubs.smdh` 14,016 B. Outputs are ignored build artifacts.
- A first build attempt using backslash environment paths failed to locate `3ds.h`; the corrected forward-slash invocation passed.
- Azahar was not opened per the task constraint. No new emulator or hardware verification occurred.
- No actual original-vs-port image pair was available for Visual QA; only a tiny generated test fixture was compared.

## Multi-agent access and limitations

VIEW records only submitted information. No Claude or Hermes session was active or registered, and access to this Windows evidence folder was not verified for either agent. The workflow cannot infer their access from the shared skill. Event semantics, adaptive frame sequences, contact sheets, black-screen detection, region masks, and sector reconstruction matrices remain unimplemented or unverified.

## Status vocabulary

| Deliverable | State |
|---|---|
| Repo, tools and source-video directory inspected | INVESTIGATED |
| Metadata index/query, VIEW, comparison and test runner | IMPLEMENTED |
| Python infrastructure tests | PROBADO EN TESTS |
| Old 3DS build | COMPILADO |
| New media extraction | NOT EXECUTED (ffmpeg unavailable) |
| Emulator | NOT PROBADO EN EMULADOR (prohibited by task) |
| Old 3DS hardware | NOT VERIFIED EN HARDWARE |

## Commands

See [INSTALL_AND_CLI.md](../HANDOFF/INSTALL_AND_CLI.md), [VIEW_SYSTEM.md](../HANDOFF/VIEW_SYSTEM.md), [MASTER_RECONSTRUCTION_SYSTEM.md](../HANDOFF/MASTER_RECONSTRUCTION_SYSTEM.md), and [VISUAL_QA_PROTOCOL.md](../HANDOFF/VISUAL_QA_PROTOCOL.md).
