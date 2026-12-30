"""Regression tests for tools/checkpoint_watchdog.py."""
from __future__ import annotations

import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "tools" / "checkpoint_watchdog.py"


class CheckpointWatchdogTests(unittest.TestCase):
    def run_watchdog(self, content: str) -> subprocess.CompletedProcess[str]:
        with tempfile.TemporaryDirectory() as directory:
            state = Path(directory) / "state.md"
            state.write_text(content, encoding="utf-8")
            return subprocess.run(
                [sys.executable, str(SCRIPT), "--state-file", str(state)],
                text=True,
                capture_output=True,
                check=False,
            )

    def test_plain_idle_state_is_healthy(self) -> None:
        result = self.run_watchdog("- Status: IDLE\n- Last checkpoint: 2026-12-29 AUDIT-001\n")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("status is IDLE", result.stdout)

    def test_bold_completed_state_is_healthy(self) -> None:
        result = self.run_watchdog("- **Status:** COMPLETED\n")
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)

    def test_in_progress_without_timestamp_alerts(self) -> None:
        result = self.run_watchdog("- Status: IN_PROGRESS\n")
        self.assertEqual(result.returncode, 2)
        self.assertIn("timestamp is missing", result.stdout)

    def test_invalid_status_alerts(self) -> None:
        result = self.run_watchdog("- Status: UNKNOWN\n")
        self.assertEqual(result.returncode, 2)
        self.assertIn("invalid or missing status", result.stdout)


if __name__ == "__main__":
    unittest.main()
