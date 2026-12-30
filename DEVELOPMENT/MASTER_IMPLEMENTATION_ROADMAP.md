# MASTER IMPLEMENTATION ROADMAP — MASTER-RECON-001

Dependency-aware sequence toward full faithful **Old Nintendo 3DS** parity.

## Milestone 1 — Core Intro Polish & Audio Continuity *(Current)*
- **Status:** Implemented (`CIN-ENV-001`, `CIN-ENV-002`, and `GAP-001` `lost.ogg` sector music switch).
- **Validation:** Build `nubs.3dsx` with `devkitARM`, verify in Azahar (`s001_030_2_2` + `s003_030_4_2` checkpoint), inspect `heroPunched`/`heroKicked` pose (`GAP-013`).

## Milestone 2 — Hazards, Death/Respawn & Equipment Foundation
- **Gaps:** `GAP-002`, `GAP-003`, `GAP-006`.
- **Order:** (1) `Spikes`/`Mine`/`Water`/`Acid`/`Lava` collisions → (2) original death flash + `deathSoulPowder1` → (3) `Boomerang` & `Umbrella`.
- **Recommended role:** Claude / Codex implementation; ChatGPT DEX/behavior verification (once JADX is available).

## Milestone 3 — Full World Expansion & Biome Rendering
- **Gaps:** `GAP-004`, `GAP-010`, `GAP-012`.
- **Order:** (1) Expand `convert.py` to all 56 sectors with streaming/LRU check for Old 3DS RAM → (2) Sunset Ruins (`tileset 1`), Starry Clouds (`tileset 2`), Dark Cave radial light mask (`tileset 3`) → (3) biome-colored contextual bottom minimap.
- **Recommended role:** Claude (streaming/data) + Antigravity (rendering/Old 3DS GPU).

## Milestone 4 — Traversal Mechanisms & Companion Gameplay
- **Gaps:** `GAP-005`, `GAP-007`.
- **Order:** `Pipe` → `MovingPlatform`/`MovingCloudLine` → `Teleport` → `Hand`/`Sky` elevators → interactive `Wisp/Ally` puzzles.
- **Recommended role:** Claude.

## Milestone 5 — Enemies, Bosses & Full Campaign Closure
- **Gaps:** `GAP-008`, `GAP-009`, `GAP-011`.
- **Order:** Standard enemies (`PoisonSpider`, `Stomper`, `Wasp`, `Spiker2`, `AutoMine`) → `dummyShieldFight` → `heliFight` → `genieEncounter` / house rebuild loop → `endBossFight` → `theEnd`.
- **Recommended role:** Claude / Codex + Human Azahar/Old 3DS playtesting.

## Milestone 6 — Old 3DS Hardware Certification
- Full 60fps/frame-time check on real **Old Nintendo 3DS** hardware, audio streaming cost (`L` toggle check), save corruption resilience, ROMFS footprint optimization.
