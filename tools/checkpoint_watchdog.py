#!/usr/bin/env python3
"""Check whether Claude's remote GitHub checkpoint is stale.

Accepts both plain and bold Markdown field labels.

Exit codes:
  0: no alert (idle/completed/recent checkpoint)
  2: stale in-progress checkpoint or malformed state
"""
from __future__ import annotations

import argparse
import re
import sys
from datetime import datetime, timezone
from pathlib import Path

STATE_PATH = Path("HANDOFF/CLAUDE_CURRENT_STATE.md")


def read_field(text: str, field: str) -> str | None:
    # Accept "- Status: VALUE" and "- **Status:** VALUE".
    label = re.escape(field)
    pattern = rf"^\s*-\s*(?:\*\*{label}:\*\*|{label}:)\s*(.*?)\s*$"
    match = re.search(pattern, text, re.M | re.I)
    return match.group(1).strip() if match else None


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--max-age-minutes", type=int, default=45)
    parser.add_argument("--state-file", type=Path, default=STATE_PATH)
    args = parser.parse_args()

    if not args.state_file.exists():
        print(f"ALERT: checkpoint file missing: {args.state_file}")
        return 2

    text = args.state_file.read_text(encoding="utf-8")
    status = read_field(text, "Status")
    timestamp = read_field(text, "Last checkpoint (UTC)")

    if status not in {"IDLE", "IN_PROGRESS", "BLOCKED", "COMPLETED"}:
        print(f"ALERT: invalid or missing status: {status!r}")
        return 2

    if status != "IN_PROGRESS":
        print(f"OK: status is {status}; no active-work heartbeat expected.")
        return 0

    if not timestamp:
        print("ALERT: IN_PROGRESS but checkpoint timestamp is missing.")
        return 2

    try:
        checkpoint = datetime.fromisoformat(timestamp.replace("Z", "+00:00"))
        if checkpoint.tzinfo is None:
            raise ValueError("timestamp has no timezone")
        age = (datetime.now(timezone.utc) - checkpoint.astimezone(timezone.utc)).total_seconds() / 60
    except ValueError as exc:
        print(f"ALERT: invalid checkpoint timestamp: {exc}")
        return 2

    if age > args.max_age_minutes:
        print(f"ALERT: checkpoint is {age:.1f} minutes old (limit {args.max_age_minutes}); Claude may have stopped or failed to checkpoint.")
        return 2

    print(f"OK: checkpoint is {age:.1f} minutes old.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
