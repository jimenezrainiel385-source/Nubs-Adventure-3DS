#!/usr/bin/env python3
"""Local metadata index and resumable frame extraction for source videos.

Original video bytes and extracted frames belong outside the public repository.
This tool records metadata only and requires ffprobe/ffmpeg for media work.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import subprocess
import sys
from datetime import datetime, timezone
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
DEFAULT_INDEX = REPO / "analysis" / "master_reconstruction" / "manifests" / "video-index.json"
VIDEO_SUFFIXES = {".mkv", ".mp4", ".mov", ".avi", ".webm"}


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def probe(path: Path, ffprobe: str | None) -> dict:
    result = {"duration_seconds": None, "width": None, "height": None,
              "fps": None, "video_codec": None, "audio": None,
              "probe_status": "BLOCKED"}
    if not ffprobe:
        result["probe_note"] = "ffprobe not found; container metadata remains unknown"
        return result
    cmd = [ffprobe, "-v", "error", "-show_entries",
           "format=duration:stream=codec_type,codec_name,width,height,avg_frame_rate",
           "-of", "json", str(path)]
    try:
        data = json.loads(subprocess.run(cmd, check=True, capture_output=True,
                                         text=True).stdout)
        result["probe_status"] = "PROBED"
        result["duration_seconds"] = float(data.get("format", {}).get("duration"))
        streams = data.get("streams", [])
        video = next((s for s in streams if s.get("codec_type") == "video"), {})
        result["width"], result["height"] = video.get("width"), video.get("height")
        result["video_codec"] = video.get("codec_name")
        rate = video.get("avg_frame_rate", "0/1").split("/")
        result["fps"] = float(rate[0]) / float(rate[1]) if len(rate) == 2 and float(rate[1]) else None
        result["audio"] = any(s.get("codec_type") == "audio" for s in streams)
    except (OSError, TypeError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        result["probe_note"] = f"ffprobe failed: {exc}"
    return result


def inventory(source: Path, output: Path) -> dict:
    ffprobe = shutil.which("ffprobe")
    files = sorted(p for p in source.rglob("*") if p.is_file() and p.suffix.lower() in VIDEO_SUFFIXES)
    rows = []
    for path in files:
        item = {"name": path.name, "path": str(path.resolve()), "size_bytes": path.stat().st_size,
                "sha256": sha256(path), "processed": False}
        item.update(probe(path, ffprobe))
        rows.append(item)
    document = {"schema_version": 1, "generated_at": datetime.now(timezone.utc).isoformat(),
                "source_directory": str(source.resolve()), "source_files": len(rows),
                "metadata_only": True, "videos": rows}
    output.parent.mkdir(parents=True, exist_ok=True)
    temp = output.with_suffix(output.suffix + ".tmp")
    temp.write_text(json.dumps(document, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    temp.replace(output)
    return document


def load_index(path: Path) -> list[dict]:
    return json.loads(path.read_text(encoding="utf-8")).get("videos", [])


def timestamp_seconds(value: str) -> float:
    if ":" not in value:
        return float(value)
    parts = [float(x) for x in value.split(":")]
    if len(parts) == 2:
        return parts[0] * 60 + parts[1]
    if len(parts) == 3:
        return parts[0] * 3600 + parts[1] * 60 + parts[2]
    raise ValueError("Timestamp must be seconds, MM:SS, or HH:MM:SS")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    inv = sub.add_parser("inventory", help="hash local videos and probe metadata when ffprobe exists")
    inv.add_argument("--source", type=Path, required=True)
    inv.add_argument("--output", type=Path, default=DEFAULT_INDEX)
    query = sub.add_parser("query", help="find a source video by ID/name and timestamp")
    query.add_argument("--index", type=Path, default=DEFAULT_INDEX)
    query.add_argument("--video")
    query.add_argument("--time")
    query.add_argument("--event", help="search annotations in a JSON event file")
    query.add_argument("--events", type=Path)
    extract = sub.add_parser("extract", help="extract one timestamp outside Git")
    extract.add_argument("--index", type=Path, default=DEFAULT_INDEX)
    extract.add_argument("--video", required=True)
    extract.add_argument("--time", required=True)
    extract.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    if args.command == "inventory":
        result = inventory(args.source, args.output)
        print(json.dumps({"files": result["source_files"], "index": str(args.output),
                          "ffprobe": shutil.which("ffprobe") or "NOT FOUND",
                          "probed": sum(v["probe_status"] == "PROBED" for v in result["videos"])}, indent=2))
        return 0
    if args.command == "query":
        rows = load_index(args.index)
        if args.event:
            if not args.events:
                parser.error("--event requires --events")
            events = json.loads(args.events.read_text(encoding="utf-8"))
            rows = [e for e in events if args.event.casefold() in json.dumps(e).casefold()]
        else:
            if args.video:
                rows = [v for v in rows if args.video.casefold() in v["name"].casefold()]
            if args.time:
                seconds = timestamp_seconds(args.time)
                rows = [{"video": v["name"], "timestamp_seconds": seconds,
                         "source_path": v["path"], "status": "SOURCE_LOCATED; frame not extracted"} for v in rows]
        print(json.dumps(rows, indent=2, ensure_ascii=False))
        return 0
    if args.command == "extract":
        ffmpeg = shutil.which("ffmpeg")
        if not ffmpeg:
            print("BLOCKED: ffmpeg not found; no frame was extracted", file=sys.stderr)
            return 2
        row = next((v for v in load_index(args.index) if args.video.casefold() in v["name"].casefold()), None)
        if not row:
            print("Video not found in index", file=sys.stderr); return 2
        args.output.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([ffmpeg, "-hide_banner", "-loglevel", "error", "-ss", str(timestamp_seconds(args.time)),
                        "-i", row["path"], "-frames:v", "1", "-update", "1", str(args.output)], check=True)
        print(args.output.resolve())
        return 0
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
