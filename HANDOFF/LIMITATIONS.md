# Infrastructure Limitations — INFRA-002

- FFmpeg processed every video at 2 FPS (320×240), so changes that begin and end between samples can be missed. Sequence windows use 4 FPS (480×360) around detected candidates, not continuous source-rate extraction.
- The mean absolute luminance threshold flags visual changes; it cannot distinguish camera/scrolling, lighting, transitions, death, sector changes or mechanics. All 759 detections remain candidates, unreviewed semantically.
- Sequence windows can include unrelated nearby action because overlapping ±5-second windows are merged. They are evidence slices, not labeled gameplay events.
- Timestamp values use sampled output index / configured FPS; they are consistent query coordinates for the generated frames but are not frame-accurate source PTS metadata.
- Exact JPEG-byte deduplication removed 118 duplicate stored frame copies while keeping per-timestamp records. Near-duplicates are not deduplicated.
- No OCR, entity recognition, sector classification or automatic links to the master game reconstruction were performed. Relation fields remain null pending review.
- PySceneDetect, OpenCV, NumPy and Tesseract are absent. They are not runtime dependencies for this version; FFmpeg 9.1 and Pillow 13.0.0 provide the implemented processing.
- VIEW tracks only submitted pipeline runs and is not cross-machine process monitoring. Claude/Hermes access to local protected evidence was not checked.
- Visual comparison remains fixture-tested only; no port capture was available. Azahar remained closed and no hardware test was performed.
- The 490,068,106-byte evidence run, manifests with local paths, and all derivatives remain in ignored local `analysis/`, not GitHub.
