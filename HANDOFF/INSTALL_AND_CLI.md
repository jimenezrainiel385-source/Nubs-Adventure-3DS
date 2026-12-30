# Local Infrastructure Install and CLI

Requirements: Python 3.10+; Pillow is optional except for visual comparisons. FFmpeg/FFprobe are optional and must be installed separately for video probes and frame extraction. The code does not fetch media or install packages.

```powershell
python tools/testing/run.py
python tools/video_reconstruction/query.py inventory --source "C:\Users\jimen\Downloads\Nubs adventure\GAMEPLAYS VIDEOS"
python tools/video_reconstruction/query.py query --video P03 --time 00:12:34
python tools/video_reconstruction/query.py extract --video P03 --time 00:12:34 --output "C:\local-evidence\P03-1234.png"
python tools/view/view.py status
python tools/view/view.py check
python tools/view/view.py serve
python tools/visual_qa/compare.py reference.png candidate.png --diff "C:\local-evidence\diff.png"
```

The inventory and VIEW state default to `analysis/` and are gitignored. Put all derived frames, comparisons and source material outside tracked repository paths. `extract` exits with status 2 if ffmpeg is unavailable.
