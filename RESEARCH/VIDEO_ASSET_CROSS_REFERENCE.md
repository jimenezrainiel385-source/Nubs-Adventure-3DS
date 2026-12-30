# VIDEO / ASSET CROSS-REFERENCE — MASTER-RECON-001

| Video Evidence | Scene / Element | Original APK Resource | Port 3DS File / Location | Status | Confidence |
|---|---|---|---|---|---|
| `[CUT — 00:00:15]`, `[P01 — 00:00:25]` | Intro sky gradient | `entities.png` `greenSkyFill` (`549, 65`, `1×128`) | `port3ds/source/main.cpp` | MATCHED | CONFIRMADO |
| `[CUT — 00:00:15]`, `[P01 — 00:00:25]` | Far & near mountain parallax | `entities.png` `greenUpperHills` + `greenLowerHills` + fills | `port3ds/source/main.cpp` | MATCHED (`GPU_RGBA8`) | CONFIRMADO |
| `[CUT — 00:00:15]`, `[P01 — 00:00:25]` | Drifting pixel-art clouds | `entities.png` `cloud01..03` | `port3ds/source/env.hpp`, `main.cpp` | MATCHED (speeds provisional) | CONFIRMADO |
| `[CUT — 00:00:15]`, `[P01 — 00:01:09]` | House chimney smoke | `particles/chimneySmoke1.particle`, `smokeParticle1`, `theFall.xml` | `port3ds/source/env.hpp`, `game.hpp` | MATCHED | CONFIRMADO |
| `[P01 — 00:01:09]` | Flowers & stones | `entities.png` `flower1..7`, `stone1..3`, `e.xml` `FlowerData`/`StoneData` | `port3ds/convert.py`, `env.hpp`, `main.cpp` | MATCHED | CONFIRMADO |
| `[P01 — 00:06:17]`, `[P02 — 00:04:03]` | Checkpoint glow & echo | `entities.png` `checkpointBase`, `lightCheckpoint`, `checkpointSpawn1.particle` | `port3ds/source/env.hpp`, `game.hpp`, `main.cpp` | MATCHED / PROVISIONAL timing | CONFIRMADO (asset) / PROVISIONAL (timing) |
| `[P01 — 00:00:47]`, `[P01 — 00:01:09]` | Music change `house` → `lost` | `music/ogg/house.ogg`, `music/ogg/lost.ogg`, `sectors/*/m.xml` | `port3ds/convert.py`, `game.hpp` | **FIXED IN THIS SESSION** | CONFIRMADO |
| `[P01 — 00:07:23]`, `[P02 — 00:00:03]` | Death flash + soul powder | `particles/deathSoulPowder1.particle`, `soulPowder1.particle` | `port3ds/source/main.cpp` | MISSING (text only) | CONFIRMADO |
| `[P01 — 00:10:41]`, `[P06 — 00:21:08]` | Multi-biome minimap | `minimap/minimap.png` | `port3ds/source/main.cpp` | APPROXIMATED (rects only) | CONFIRMADO |
| `[P02 — 00:09:03]`, `[P04 — 00:03:48]` | Dark cave lighting mask | `entities.png` `lightMaskBig/Medium/Small`, `lightHero`, `lightTorch` | Missing | MISSING | CONFIRMADO |
| `[P03 — 00:12:33]` | Cloud World sky & elevator | `tileset 2`, `cloudBG`, `skyElevator*` | Not converted (11/56 sectors) | MISSING | CONFIRMADO |
| `[P04 — 00:27:33]`, `[P06 — 00:06:28]` | Sunset Ruins sky & acid | `tileset 1`, `eveningUpperHills`, `eveningBGFill`, `acid` | Not converted | MISSING | CONFIRMADO |
| `[CUT — 00:04:39]`, `[CUT — 00:06:39]`, `[CUT — 00:10:51]` | 3 Boss fights | `dummyShieldFight.xml`, `heliFight.xml`, `endBossFight.xml` | Dormant | MISSING | CONFIRMADO |
