# INFRA-002 — Master Media Reconstruction Pipeline

**Date:** 2026-12-30  
**Branch:** `integration/port3ds-source`  
**Starting commit:** `30b2aed317cb678441f7570927fa02505876a34b`  
**Status:** COMPLETED for pipeline execution and evidence indexing; semantic interpretation/review remains separate.

## A. Dependency state

- Python `3.14.10`; Pillow `13.0.0`.
- FFmpeg and FFprobe `n9.1-69-g8cae55430e-20261230`, static Windows x64 GPL build. Installed in user-local `C:\Users\jimen\AppData\Local\Programs\Nubs-Infra-002\ffmpeg\...\bin`; no global/user PATH was changed.
- Official FFmpeg download page links Windows executable builds from BtbN; the downloaded release was `ffmpeg-n9.1-latest-win64-gpl-9.1.zip` (205,904,225 B), SHA-256 `61CA360D6894E774E4BF8FE414104CFD08A033EF09607DC71C4603DEAE6706FB`.
- OpenCV, NumPy, PySceneDetect and Tesseract were absent. This pipeline does not require them: FFmpeg performs probing/extraction and Pillow computes the sampled-frame change metric and builds sheets.

## B. Source validation and technical metadata

- Verified 13/13 current source SHA-256 values against the preserved INFRA-001 manifest: 13 `MATCH`, 0 `CHANGED`, 0 `NEW`.
- FFprobe processed all 13 files. Total duration: `20,268.753` seconds (`05:37:48.753`). All are Matroska/WebM containers with H.264 video at 960×720, approximately 59.94/60 FPS, and Opus audio at 48 kHz, two channels. Per-file bitrates, exact rational frame rates and stream tags are in the local manifest.
- The old coarse sheets and prior manifests were preserved. INFRA-001 and INFRA-002 manifests are separate files.

## C–G. Real media execution and outputs

All 13 originals (`CUT`, `P01`–`P12`) were processed. This was real FFmpeg decoding/extraction, not a fixture run.

| Video | Sample frames | Change candidates | Sequences | Per-video seconds | Output bytes |
|---|---:|---:|---:|---:|---:|
| CUT | 1,650 | 20 | 15 | 63.95 | 17,597,579 |
| P01 | 1,609 | 19 | 16 | 58.46 | 18,946,120 |
| P02 | 3,278 | 38 | 27 | 123.06 | 38,105,184 |
| P03 | 2,762 | 46 | 29 | 108.40 | 33,344,783 |
| P04 | 4,276 | 80 | 34 | 162.12 | 47,253,444 |
| P05 | 3,922 | 64 | 34 | 147.53 | 42,684,288 |
| P06 | 2,951 | 13 | 9 | 90.73 | 17,019,733 |
| P07 | 3,377 | 99 | 41 | 132.92 | 51,445,446 |
| P08 | 3,815 | 87 | 52 | 197.70 | 52,092,153 |
| P09 | 3,265 | 85 | 42 | 223.56 | 43,914,908 |
| P10 | 3,699 | 97 | 56 | 241.43 | 57,792,848 |
| P11 | 3,086 | 57 | 19 | 175.77 | 34,161,107 |
| P12 | 2,848 | 54 | 38 | 198.59 | 35,710,513 |

- Base samples: 40,538 at 2 FPS, 320×240. Event sequences: 24,881 frame records at 4 FPS, 480×360. Combined index: 65,419 frame records / 65,301 unique stored JPEG paths after exact-byte deduplication.
- 759 visual-change candidates. Detector compares adjacent 2-FPS grayscale frames using normalized mean absolute luminance difference; threshold `0.16`, four-second cooldown. Candidate records are `CANDIDATE` / `UNVERIFIED` and do not assert a semantic event.
- 412 time sequences. Windows extend five seconds either side of candidates; overlapping windows are merged.
- 36 contact sheets: periodic samples (one per minute) and candidate frames, timestamped and split into pages of at most 48 frames.
- Every frame path and contact-sheet path in the index was checked to exist. FFmpeg exit status and Pillow image reads also succeeded for the generated frames/sheets.
- Stored per-video output totals `490,068,106` bytes. Sum of measured per-video processing durations: `1,924.203` seconds (`00:32:04.203`). The full batch invocation, excluding the earlier P01 real-video smoke pass, took `1,879.754` seconds; that smoke pass took `58.463` seconds.

## H. Index and query

Local run directory: `analysis/master_reconstruction/infra002/run-20261230/` (ignored by Git).

- `source-manifest.json`: complete source metadata and hashes.
- `hash-validation.json`: INFRA-001 comparison (13 matches).
- `checkpoint.json`: per-video source/config identity, status, counts, elapsed seconds and output bytes.
- `reconstruction-index.json`: 13 video rows, 65,419 frame records, 759 candidates, 412 sequences and 36 sheets.
- `summary.json` and `progress.jsonl`: run totals and completion events.

Real query verified for P03 at `00:12:34 ± 1s`: it returned five existing frames at 753–755 seconds with stable IDs, paths, hashes and 320×240 resolution. Event and sequence IDs can be retrieved directly with `query.py --id`.

## I–J. Tests, resume and performance

- `python tools/testing/run.py`: **12 tests passed**, and the tracked-file protection scan found no prohibited candidates.
- Real incremental test: P01 first ran as a real-video smoke pass; the full batch then reused its validated checkpoint. A later `--resume` invocation skipped all 13 validated videos without regenerating frames; it completed in 1.64 seconds. The final metadata refresh with `--resume` skipped all 13 again and wrote the full source metadata into the index.
- The runner processes videos sequentially, caps FFmpeg at two threads per process, writes versioned per-video outputs, validates frames before marking completion, and updates atomic checkpoints after each video.

## K. Limits

The visual detector operates at 2 FPS; it can miss changes shorter than the interval. It flags only pixel-change candidates. It does not identify death, transitions, entities, sectors, mechanics, or scripted events. Sequence links to sector/entity/mechanic remain null until evidence review. Frames are not source-rate captures, and generated timestamps derive from sample index/FPS rather than source packet PTS. No emulator or hardware was opened/tested.

## L–N. Files, Git and evidence states

- New/changed tracked paths are the pipeline/query code, pipeline tests, handoff docs, project/task state, shared activity records, skill instructions, and this report. No game source changed.
- Source video, archive, frames, sequences, contact sheets, indexes and manifests remain outside tracked Git files under local `analysis/` or the user-local install directory. `analysis/` is gitignored.
- `INVESTIGADO`: repository, dependencies, sources, and prior manifests.
- `IMPLEMENTADO`: pipeline, probing/hash validation, three extraction levels, change candidates, sequences, contact sheets, query support, resume and VIEW events.
- `COMPILADO`: not applicable to these Python tools; the Old 3DS binary was not rebuilt in INFRA-002.
- `EJECUTADO`: all 13 originals; all 13 completed.
- `PROBADO EN TESTS`: 12/12 unit tests passed; real run and resume were separately verified.
- `VERIFICADO`: output manifests, counts, real query paths, all frame/sheet paths, hash matches, protected-file scan and clean branch state.

## O. Commands

See [INSTALL_AND_CLI.md](../HANDOFF/INSTALL_AND_CLI.md). The shortest resume command is the documented `pipeline.py` invocation with the same manifest, output directory, FFmpeg/FFprobe paths, and `--resume`.
