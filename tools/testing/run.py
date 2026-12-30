#!/usr/bin/env python3
"""Run repository Python tests and a conservative tracked-file protection scan."""
from __future__ import annotations
import argparse, json, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
GIT = ["git"]
if sys.platform == "win32" and Path(r"C:\Program Files\Git\cmd\git.exe").exists():
    GIT = [r"C:\Program Files\Git\cmd\git.exe"]
FORBIDDEN_SUFFIXES = {".apk", ".aab", ".obb", ".mkv", ".mp4", ".mov", ".wav", ".ogg", ".mp3", ".flac", ".3dsx", ".elf", ".cim"}

def audit() -> list[str]:
    result = subprocess.run(GIT + ["ls-files", "-z"], cwd=ROOT, capture_output=True, check=True)
    paths = [p.decode("utf-8", "replace") for p in result.stdout.split(b"\0") if p]
    return [p for p in paths if Path(p).suffix.lower() in FORBIDDEN_SUFFIXES]

def main() -> int:
    p=argparse.ArgumentParser(description=__doc__); p.add_argument("--skip-audit",action="store_true"); args=p.parse_args()
    test = subprocess.run([sys.executable,"-m","unittest","discover","-s","tests","-p","*_test.py","-v"],cwd=ROOT)
    if test.returncode: return test.returncode
    if not args.skip_audit:
        bad=audit(); print(json.dumps({"tracked_prohibited_candidates":bad},indent=2))
        if bad: print("FAIL: inspect the listed tracked files before publishing",file=sys.stderr); return 1
    return 0
if __name__=="__main__": raise SystemExit(main())
