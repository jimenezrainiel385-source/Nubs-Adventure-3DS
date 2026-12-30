# Visual QA Protocol

`tools/visual_qa/compare.py` compares a supplied pair of same-sized images and writes an absolute pixel difference map, normalized mean absolute difference, histogram distance and global luminance SSIM. It marks every result `REVIEW_REQUIRED` because metrics do not prove that the source and port represent the same scene or state.

Example:

```powershell
python tools/visual_qa/compare.py reference.png candidate.png --diff analysis/qa/diff.png --report analysis/qa/report.json
```

Images and reports derived from original game footage must stay outside Git. Current output has no region masks, sprite tracking, animation alignment, automatic black-screen diagnosis, or 3DS dual-screen mapping. A human must establish scene correspondence and inspect the map.
