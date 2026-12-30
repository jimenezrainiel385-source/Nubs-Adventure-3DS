# ORIGINAL GAME RECONSTRUCTION — MASTER-RECON-001

> **SPOILER WARNING:** This internal technical document describes biomes, companions, boss encounters, and ending sequences verified from local APK data and gameplay footage.

## 1. World & Biome Structure (56 Sectors, 4 Tilesets)

Confirmed by matching `sectors/sectorData` (`mapInfo.tileset`), `sectors/*/m.xml`, and contact sheets across `P01`–`P12`:

| Tileset | Biome Name (observed) | Sectors | Dark | Visual Signature | Video Evidence |
|---:|---|---:|---:|---|---|
| `0` | Green Valley / Outdoor | 23 | 0 | Pale-blue sky gradient (`greenSkyFill`), `cloud01..03`, 2 warm brown-taupe parallax hill planes (`greenUpperHills`, `greenLowerHills`), green grass terrain, flowers, stones, water pools, blue/gold pipes | `[P01 — 00:00:25]`, `[P02 — 00:03:03]`, `[P07 — 00:01:03]` |
| `1` | Sunset / Industrial Ruins | 9 | 0 | Orange-amber sky gradient, dark slate blocks, green acid pools, moving gears, vanishing blocks, blue/gold pipes | `[P04 — 00:27:33]`, `[P06 — 00:06:28]`, `[P08 — 00:15:13]` |
| `2` | The Clouds | 12 | 0 | Deep starry indigo/purple sky, fluffy lavender-white cloud platforms, sky elevators, floating gold platforms | `[P03 — 00:12:33]`, `[P09 — 00:09:03]`, `[P11 — 00:20:13]` |
| `3` | Dark Caves | 12 | 12 | Pitch black darkness with radial soft light mask around Nubs/torches, lava pools, red-rimmed rock, cave worms | `[P02 — 00:09:03]`, `[P04 — 00:03:48]`, `[P11 — 00:01:53]` |

## 2. Core Data Counts (from `02_EXTRACTED/apk/assets/`)

- **Sectors:** `56` (`m.xml` + `e.xml`)
- **Scripts:** `34` XML files in `scripts/`
- **Total entity records in `e.xml`:** `2,917`
- **Music metadata in `m.xml`:** `lost` (outdoor default after intro) and `end`; scripts also invoke `house`, `boss`, and `title`.
- **Top entity classes:**
  - Environment/deco: `FlowerData` (387), `StoneData` (353), `WalkingCritterData` (159), `TorchData` (125), `MockingBirdData` (56), `WaterData` (40)
  - Traversal/progression: `VanishDoorData` (163), `SectorChangerData` (93), `CheckpointData` (91), `PipeData` (68), `DiamondData` (54), `SliverData` (46), `MovingPlatformData` (39), `TrapDoorData` (37), `TeleportSourceData`/`DestinationData` (32/32), `ConnectionData` (30), `MovingCloudLineData` (29)
  - Hazards/enemies: `MineData` (314), `SpikesData` (153), `AutoMineData` (46), `PoisonSpiderData` (42), `StomperData` (37), `WaspData` (33), `Spiker2Data` (25)

## 3. Environment & Visual Systems (Verified Against `CUT` & `P01`)

- **Sky & Clouds:** `greenSkyFill` sits behind drifting `cloud01..03` positioned across the blue sky and lightly overlapping the top edge of `greenUpperHills` (`[CUT — 00:00:15]`, `[P01 — 00:00:25]`).
- **Two Parallax Mountain Planes:** `greenUpperHills` (lighter grey-taupe) sits clearly above `greenLowerHills` (darker brown-tan), both filled cleanly behind the playable terrain with soft `RGBA8` alpha crests.
- **Ground & Smoke Particles:** `grass1.particle` (pollen/grasshoppers), `chimneySmoke1.particle` (soft grey puffs rising with wind drift at Nubs' house `[CUT — 00:00:15]`).
- **Lighting (Dark Caves):** Circular radial light masks (`lightMaskBig`/`Medium`/`Small`, `lightHero`, `lightTorch`, `lightWisp`) carve visibility out of darkness (`[P02 — 00:09:03]`, `[P04 — 00:05:03]`).
- **Original Minimap:** Full-screen overlay showing color-coded sector rectangles (green = outdoor, orange = sunset ruins, purple = clouds, dark = caves, bright white = current sector) with area names (`[P01 — 00:10:41]`, `[P06 — 00:21:08]`, `[P09 — 00:25:03]`).

## 4. Checkpoint, Death & Respawn

- **Checkpoint:** Soft white glowing horizontal bar (`checkpointBase`) with faint ambient aura (`lightCheckpoint`, alpha `0..18`), observed across outdoor, cave, and cloud areas (`[P01 — 00:06:17]`, `[P02 — 00:04:03]`).
- **Death Sequence:** Sudden cut to pitch black with Nubs glowing bright white in the center emitting `deathSoulPowder1` / `soulPowder1` particles before respawning at the last checkpoint (`[P01 — 00:07:23]`, `[P02 — 00:00:03]`, `[P04 — 00:02:33]`, `[P07 — 00:19:03]`, `[P12 — 00:15:03]`).
- **Persistence:** Exact `Save` schema already reconstructed in `port3ds/source/game.hpp` (sector block, spawn SID, house state, diamonds, boomerang, umbrella, keys, scripts, items, gates, switches, beamers, riddles, signs, visited sectors).

## 5. Audio Inventory

Confirmed from `sectors/*/m.xml` and `scripts/*.xml` (original `.ogg` files stay local, not committed):
- `house` (`theFall`)
- `lost` (`s003_030_4_2` and main outdoor exploration)
- `boss` (`dummyShieldFight`, `heliFight`, respawn scripts)
- `end` (`dialogGenie` / `s007_030_1_2`)
- `title` (`theEnd`)
- SFX: `doorOpen`, `doorClose`, `houseFight`, `nubsKickedOutOfHouse`, `nubsKicked`, `wormInitialEmerge`, `wormCatch`, `notification`, plus hero/enemy/environment SFX inside `02_EXTRACTED/apk/assets/sounds/ogg/`.
