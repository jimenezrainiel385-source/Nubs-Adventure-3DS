# Claude Blockers

This file tracks blockers that prevent Claude from completing assigned work.

## Current blockers

### BLK-001 — Shared original archive access
- **Status:** OPEN
- **Impact:** Claude cannot independently inspect the original 186 MB archive and its source assets from this repository.
- **Evidence:** `EVIDENCE/MASTER_EVIDENCE_INDEX.md`; archive is currently recorded as stored in ChatGPT Library, not GitHub.
- **Next action:** Establish an approved shared storage location and verify access and licensing before transferring any original game data.

### BLK-002 — JADX availability
- **Status:** OPEN
- **Impact:** DEX method decompilation and call-graph recovery cannot proceed.
- **Evidence:** `EVIDENCE/VALIDATION_LOG.md`, VAL-011.
- **Next action:** Obtain an authorized JADX 1.5.7 distribution through an available offline or approved source, then record its version and hash.

### BLK-003 — Old 3DS build environment
- **Status:** OPEN
- **Impact:** A clean target build and emulator validation are not currently established.
- **Evidence:** `EVIDENCE/VALIDATION_LOG.md`, VAL-010.
- **Next action:** Verify devkitPro/devkitARM and Azahar availability before scheduling target validation.

## Maintenance
Do not silently delete blockers. Mark each RESOLVED with the date, resolution, and supporting evidence. Update this file whenever a blocker is added, materially changes, or is resolved.
