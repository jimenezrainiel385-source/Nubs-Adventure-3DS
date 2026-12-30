# MASTER PORT PARITY AUDIT — MASTER-RECON-001

Comparison of the original Nubs' Adventure (verified from APK data + 13 videos) against `port3ds/` on branch `integration/port3ds-source`.

| System | Status | Original Behavior (Evidence) | Current `port3ds` Behavior | Key Gap |
|---|---|---|---|---|
| Player movement & basic physics | **APPROXIMATED** | Box2D bodies & rails (`core.hpp` note) | Tile-grid collision & slope approximation; `WALK=4`, `RUN=7`, `JUMP=11`, `GRAV=-23` | Edge/rail/fluid physics differ; no boomerang/umbrella |
| Camera & zoom | **MATCHED** | Pixel-art 2× framing on 3DS top screen | `EnvState::CAMERA_ZOOM = 2.0f`, sector clamp, whole-pixel rounding, hit/shake | Fine-tuning vertical offset on boss/tall sectors |
| Sector loading & coverage | **PARTIALLY IMPLEMENTED** | `56` sectors across `4` tilesets | `11/56` sectors converted (`convert.py` filter `x<=7 && (7<=y<=13 || y==30)`) | Missing 45 sectors (Sunset Ruins, Cloud World, Caves) |
| Scripts / events | **PARTIALLY IMPLEMENTED** | `34` XML scripts | `8/34` whitelisted in `game.hpp` (`implemented()`) | Missing 26 scripts (bosses, genie, NPCs, tips, ending) |
| Outdoor backgrounds & parallax | **MATCHED** | `greenSkyFill`, `cloud01..03`, `greenUpperHills`/`greenLowerHills` + fills | Restored with `GPU_RGBA8` lossless alpha/color, normalized vertical parallax, cave masking | Sunset (`evening*`) & Cloud (`cloudBG`) backgrounds missing |
| Flowers, stones & particles | **PARTIALLY IMPLEMENTED** | `FlowerData` (387), `StoneData` (353), `grass1`, `chimneySmoke1`, `burn*`, `heroCry1` | Flowers/stones, pollen, chimney smoke & checkpoint motes implemented | Burn/cry particles in `findDestroyedHouse` missing |
| Checkpoints & save/respawn | **PARTIALLY IMPLEMENTED** | Soft `checkpointBase` + `lightCheckpoint` + state machine + death soul flash | State machine (`UNACTIVATED`/`ACTIVATING`/`ACTIVATED`), `Save` round-trip, `GPU_RGBA8` | Death screen is text only (`"A: reaparecer"`); needs soul-flash effect |
| Companions (Wisp/Ally, Lily) | **PARTIALLY IMPLEMENTED** | Wisp carry/move/disband puzzles; Lily rebuilds house | Wisp scripted flight (`aspawn 2`) in intro only | Interactive Wisp & Lily house-rebuild missing |
| Enemies & bosses | **MISSING** | Mines (314), Spikes (153), AutoMines, Spiders, Stompers, Wasps, Spiker2, Worm, 3 bosses | Not implemented | All combat/hazard gameplay missing |
| Puzzles & traversal | **MISSING** | Pipes (68), VanishDoors (163), MovingPlatforms (39), Teleports (32), Elevators, 4-shard stands | Not implemented | Required for progression past intro stretch |
| Audio (music & SFX) | **PARTIALLY IMPLEMENTED** | Sector `m.xml` music (`lost`, `end`) + script music (`house`, `boss`, `title`) + 112 OGG | Plays `house.ogg` + 8 intro SFX; **bug:** `lost.ogg` never copied or triggered on sector enter | **FIXED IN THIS SESSION** (`lost.ogg` + `env.txt` music column) |
| Dual-screen & minimap UI | **APPROXIMATED** | Multi-biome color-coded minimap (`[P01 — 00:10:41]`, `[P06 — 00:21:08]`) | Simple green rects on bottom `320×240` screen; no touch polling (`KEY_TOUCH`) | Expand contextual bottom minimap + biome colors |
| Performance / Old 3DS | **PARTIALLY IMPLEMENTED** | Smooth 60fps target | `GPU_RGBA8` `entities.bin` (4 MB), fixed particle pool (`96`), zero per-frame alloc | Hardware FPS/RAM profiling not yet measured |
