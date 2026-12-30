# Master Reconstruction System — INFRA-001

## Existing evidence

`RESEARCH/MASTER_VIDEO_INDEX.md` documents the historic Pass 1 sampling of 13 local MKVs. `analysis/master_reconstruction/` is gitignored and may contain prior contact sheets and extraction scripts. Its presence and historic reports do not establish current frame-level coverage or current media-tool availability.

## Metadata index

Create/update a local SHA-256 inventory:

```powershell
python tools/video_reconstruction/query.py inventory --source "C:\Users\jimen\Downloads\Nubs adventure\GAMEPLAYS VIDEOS"
```

The index is written under gitignored `analysis/master_reconstruction/manifests/`. ffprobe adds duration, dimensions, frame rate, codec and audio facts when available. Without it, those fields remain null and `probe_status` is `BLOCKED`; do not fill them from assumptions. Run `query --index ... --video P03 --time 00:12:34` to locate a source. To extract a frame when ffmpeg is installed, provide `extract --video P03 --time 00:12:34 --output <path outside Git>`.

Extraction is resumable by timestamp and output path but does not yet implement scene/event detection, adaptive sequences, deduplication, or contact sheet generation. Event query accepts an explicitly authored JSON array and never treats pixel change as semantic identification.

## Evidence rules

Keep algorithmic observations distinct from human descriptions. Label state `INVESTIGATED`, `IMPLEMENTED`, `COMPILED`, `EXECUTED`, `PROBADO EN TESTS`, `PROBADO EN EMULADOR`, and `VERIFICADO EN HARDWARE` independently. Original videos and derived frames stay outside GitHub.
