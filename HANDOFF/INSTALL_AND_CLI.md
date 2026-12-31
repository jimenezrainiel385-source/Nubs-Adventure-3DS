# Local Infrastructure Install and CLI

## Dependencies

Python 3.10+ and Pillow are used by the pipeline. FFmpeg and FFprobe are required for real video processing. PySceneDetect, OpenCV, NumPy and Tesseract are not required by this implementation: sampling/demuxing uses FFmpeg and the small-frame difference metric/contact sheets use Pillow.

FFmpeg was installed locally for INFRA-002 at `C:\Users\jimen\AppData\Local\Programs\Nubs-Infra-002\ffmpeg\ffmpeg-n9.1-latest-win64-gpl-9.1\bin`. No system or user PATH was changed. Version: `n9.1-69-g8cae55430e-20261230`. Archive SHA-256: `61CA360D6894E774E4BF8FE414104CFD08A033EF09607DC71C4603DEAE6706FB`.

## Rebuild inventory and compare hashes

```powershell
$ff = 'C:\Users\jimen\AppData\Local\Programs\Nubs-Infra-002\ffmpeg\ffmpeg-n9.1-latest-win64-gpl-9.1\bin'
python tools/video_reconstruction/query.py inventory --source 'C:\Users\jimen\Downloads\Nubs adventure\GAMEPLAYS VIDEOS' --output analysis/master_reconstruction/manifests/video-index-INFRA-002.json --ffprobe (Join-Path $ff 'ffprobe.exe')
python tools/video_reconstruction/query.py validate --previous analysis/master_reconstruction/manifests/video-index-INFRA-001.json --current analysis/master_reconstruction/manifests/video-index-INFRA-002.json --output analysis/master_reconstruction/infra002/run-20261230/hash-validation.json
```

## Run or resume all videos

```powershell
$ff = 'C:\Users\jimen\AppData\Local\Programs\Nubs-Infra-002\ffmpeg\ffmpeg-n9.1-latest-win64-gpl-9.1\bin'
python tools/video_reconstruction/pipeline.py --source 'C:\Users\jimen\Downloads\Nubs adventure\GAMEPLAYS VIDEOS' --manifest analysis/master_reconstruction/manifests/video-index-INFRA-002.json --previous-manifest analysis/master_reconstruction/manifests/video-index-INFRA-001.json --out analysis/master_reconstruction/infra002/run-20261230 --ffmpeg (Join-Path $ff 'ffmpeg.exe') --ffprobe (Join-Path $ff 'ffprobe.exe') --resume
```

Useful options: `--sample-fps`, `--sample-width`, `--periodic-interval`, `--change-threshold`, `--event-cooldown`, `--sequence-window`, `--sequence-fps`, and `--sequence-width`. `--only-video P07` runs a real-video subset; use `--resume` with the same output root to reuse validated checkpoints.

## Query and other tools

```powershell
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --video P03 --time 00:12:34 --near 2
python tools/video_reconstruction/query.py query --reconstruction-index analysis/master_reconstruction/infra002/run-20261230/reconstruction-index.json --id P01-SQ-00001
python tools/testing/run.py
python tools/view/view.py status
python tools/view/view.py check
python tools/view/view.py serve
```

All analysis outputs must stay under ignored `analysis/` or another explicitly local directory. Do not add videos, extracted frames or contact sheets to Git.
