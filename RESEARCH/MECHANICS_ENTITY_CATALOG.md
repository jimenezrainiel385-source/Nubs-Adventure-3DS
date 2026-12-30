# MECHANICS & ENTITY CATALOG — MASTER-RECON-001

## 1. Player Character (`Hero`)
- **States observed / verified in `anims.txt` & `core.hpp`:** Idle (flat & left/right slope), Walk (`4` u/s), Run (`7` u/s), Jump (`11` u/s impulse, variable height), MidAir, FallDown1, FallDown2, Fall (lethal drop > `MAXFALL`), Punched/Kicked (scripted).
- **Equipment / Abilities (APK scripts & `Save` struct):** Boomerang (`save.boomerang`), Umbrella (`save.umbrella`), Keys (`normalKeys`, `blueKeys`), Diamonds (`save.money`), Slivers (`46` placements).
- **Death & Respawn:** Black screen + bright white glowing Nubs + soul powder particles (`[P01 — 00:07:23]`, `[P02 — 00:00:03]`).

## 2. Companions & NPCs
- **Wisp / Ally** (`wisp`, 14×14 sheet, `aspawn 2`): Flying glowing companion used in puzzles/carry sequences (`showWispCarry`, `showWispMoveTip`, `showWispDisbandTip`).
- **Lily (Genie)** (`genie*` animations): Appears above ruined house; rebuilds house in stages using diamonds (`[CUT — 00:03:39]`, `[P01 — 00:11:25]`).
- **Wiley (`Dummy`) & Marv (`Dumber`)**: Antagonists appearing in intro (`theFall`), boomerang ambush, `dummyShieldFight`, `heliFight`, and `endBossFight`.
- **Friendly NPCs:** Gunther (`[P01 — 00:09:13]`), Billy (`[P03 — 00:10:03]`), Hank (`[P03 — 00:15:53]`), Jack (`[P10 — 00:06:33]`), Mark (`[CUT — 00:06:15]`), Bob, FourthWall/PAI (`[P03 — 00:21:43]`).

## 3. Enemies & Bosses (APK `e.xml` counts + video evidence)
| Entity Class | Count | Biome(s) / Evidence | Notes |
|---|---:|---|---|
| `MineData` | 314 | Caves, Ruins, Clouds | Contact hazard |
| `SpikesData` | 153 | All | Static lethal hazard |
| `AutoMineData` | 46 | Caves / Ruins | Homing/triggered mine |
| `PoisonSpiderData` | 42 | Outdoor / Caves | Ranged poison projectile (`spitParticle1`) |
| `StomperData` | 37 | Outdoor / Ruins | Vertical stomp enemy |
| `WaspData` | 33 | Outdoor / Clouds | Patrol/charge flying enemy (`waspStart`/`Red`) |
| `Spiker2Data` | 25 | Caves / Ruins | Exploding spiky enemy |
| `DummyShield` (boss) | 1 | `s016_012_1_1` (`[CUT — 00:04:39]`) | Scripted fight + `respawnDummyShieldFight` |
| `Heli` (boss) | 1 | `s025_008_2_1` (`[CUT — 00:06:39]`) | **MINE DEPLOYER 3000** + `respawnHeliFight` |
| `EndBoss` (boss) | 1 | `s007_030_1_2` (`[CUT — 00:10:51]`) | Final aerial boss + `respawnEndBossFight` |
| `Worm` | Scripted | `theFall` (`s001_030_2_2`) + Caves (`[P06 — 00:01:53]`) | Giant segmented creature |

## 4. Puzzles & Interactive Systems
- **Gates:** `VanishDoorData` (163), `TrapDoorData` (37), `KeyGate`, `SignGate`, `SliverGate`, Pay gate (`dialogPayGate`).
- **Traversal:** `PipeData` (68, vertical/horizontal `[P01 — 00:09:57]`, `[P07 — 00:02:03]`), `MovingPlatformData` (39), `MovingCloudLineData` (29), `TeleportSource`/`Destination` (32/32), Hand & Sky Elevators (`[P03 — 00:12:33]`).
- **Riddles / Shard Stands:** 4-colored crystal/shard pedestals (`[P03 — 00:17:33]`, `[P09 — 00:17:03]`, `[P11 — 00:05:33]`, `[P11 — 00:09:13]`).
- **Fluids:** `WaterData` (40), Acid (`[P04 — 00:27:33]`, `[P10 — 00:17:23]`), Lava (`[P04 — 00:08:48]`, `[P05 — 00:11:43]`).
