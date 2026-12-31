# Master Media Reconstruction System — INFRA-002

## Actual pipeline

The local-only pipeline is `tools/video_reconstruction/pipeline.py`. It probes and hashes source files, extracts a 2 FPS 320×240 JPEG stream, uses adjacent grayscale mean absolute pixel difference to flag visual-change candidates, saves 4 FPS 480×360 sequence windows around candidates, deduplicates exact JPEG bytes, generates periodic and candidate contact sheets, and writes an indexed checkpoint after each video.

Default candidate rule: mean absolute luminance difference ≥ `0.16`, with a 4-second cooldown. This is an algorithmic observation only. Candidate records remain `CANDIDATE` and `UNVERIFIED`; no sector, character, or mechanic is inferred automatically. The sequence window is five seconds on either side, with overlapping windows merged.

## Output and recovery

All raw frames, sequence frames, contact sheets, metadata, checkpoints, and query indices belong under gitignored `analysis/master_reconstruction/`. INFRA-002 run output:

- `manifests/video-index-INFRA-002.json`: current FFprobe metadata and source SHA-256 records.
- `infra002/run-20261230/checkpoint.json`: per-video completion, settings, elapsed time, output size, source hash and result counts.
- `infra002/run-20261230/reconstruction-index.json`: source metadata, frame paths/timestamps, candidate events, sequence links and contact sheets.
- `infra002/run-20261230/hash-validation.json`: comparison with the INFRA-001 manifest.
- `infra002/run-20261230/summary.json`: totals and run duration.

Re-run the same command with `--resume`. It skips a video only when its source SHA, pipeline settings, recorded frames and contact sheets match. Interrupted `.partial` extraction folders are disposable pipeline work, not validated evidence; a resume reruns only that video. Source hash or settings changes create a different versioned per-video directory.

## Query

The original `query.py` commands remain supported. Add `--reconstruction-index` to retrieve real frame paths and event/sequence records:

```powershell
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --video P03 --time 00:12:34 --near 2
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --id P01-EV-000001
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --id P01-SQ-00001
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --event visual_change
```

Each frame record carries a stable ID, approximate sample timestamp, local path, SHA-256, resolution, duplicate reference, and evidence state. Timestamps are generated from the configured frame rate and numbered extraction order.

## Existing game reconstruction

The index carries nullable links for sector, entity and mechanic. Do not populate them from visual change alone. Cross-reference candidates with the existing master documents and enter a relation only when the source evidence and timestamp support it. Historic coarse sheets remain untouched.

## Evidence protection

Original videos and all derived images stay outside GitHub. `analysis/` is ignored. Verify `git status` and `git ls-files analysis` before publication. The public branch contains only tools, tests, schemas/metadata policy and documentation.
