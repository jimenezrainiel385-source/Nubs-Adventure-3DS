# Old 3DS Prototype — Source-Level Architecture Audit

**Date:** 2026-12-28  
**Source:** `port3ds_inc1/source/main.cpp`, `game.hpp`, `core.hpp`, ROMFS layout and build log in the supplied ZIP.  
**Method:** Static source inspection. No emulator or hardware execution is claimed.

## 1. What the prototype actually is

The increment is a C++17/libctru/Citro2D/Citro3D application packaged as a `.3dsx`. Its portable game rules are separated into `game.hpp`; terrain and Hero movement are in `core.hpp`; the platform/render/input loop is in `main.cpp`. It is an early playable-foundation prototype, not a complete port.

## 2. Source components

### `core.hpp`
- Loads preprocessed sector tile grids from `sectors.txt`.
- Uses 63×63 tile blocks and tile codes 0–5.
- Implements approximate solid tests for flat and sloped tiles.
- Implements Hero movement with the extracted walk/run/jump/gravity constants.
- Explicitly substitutes tile-grid collision for the original Box2D bodies and rails.

### `game.hpp`
- Parses per-sector entity text files: initial scripts, trigger zones, exits, spawn points and selected pickups.
- Handles new game, continue, respawn, sector travel, visited sectors and save persistence.
- Implements a deliberately restricted list of opening scripts.
- Runs a small command interpreter with waits, jumps, conditions, letterbox, controls, walking, camera, movement, fades, dialogue/tips and animation commands.
- The supported-script list is hard-coded to eight opening scripts. Other scripts remain dormant until their actors/systems exist.

### `main.cpp`
- Creates top and bottom render targets.
- Loads terrain/entity textures and animation metadata.
- Runs the application loop and renders the world, Hero, pickups and script-driven presentation.
- The source search found no touch input polling symbols such as `KEY_TOUCH`, `hidTouchRead` or equivalent touch-coordinate handling. The bottom target exists, but a contextual touchscreen gameplay system is not evidenced in this source.

## 3. Confirmed scope vs gaps

| System | Source-level state | What remains |
|---|---|---|
| Top-screen world rendering | Present | Verify visual fidelity and performance |
| Bottom-screen target | Present | Define and implement actual contextual interaction |
| Hero movement | Approximation present | Compare against original Box2D/rail behaviour |
| Terrain collision | Tile approximation | Entity geometry, rails and exact slopes |
| Sector loading/travel | Partial | All transition types and edge cases |
| Opening scripts | 8 names whitelisted | Full command semantics and campaign scripts |
| Pickups/checkpoints/save | Partial implementation | Compare all original persistence rules |
| Wisp / Ally | Not established as playable | Movement, carry/release, lever interactions |
| Worm | Not established as playable | Full class/AI, terrain interaction, damage |
| Enemies and bosses | Not established | AI, combat, triggers, boss sequences |
| Animation | Metadata and Hero presentation | Full state graph and all character/entity states |
| Audio | OGG decoding path present | Effects, streaming stability, Old 3DS performance |
| Full campaign | Not established | World/event graph and complete content parity |

## 4. Important technical risks

1. **Physics mismatch:** the prototype explicitly uses grid collision. Original code uses Box2D chain shapes, entity geometry and rails. This is a major gameplay-fidelity risk, especially on slopes, moving platforms, curved/rail paths and entity collisions.
2. **Script whitelist:** only the eight named opening scripts are enabled. The existence of extracted script files does not mean they execute in the prototype.
3. **Touchscreen gap:** a bottom render target is not a touch interface. The inspected source does not show touch-coordinate reads or touch-driven game actions.
4. **Content parsing:** the prototype's entity parser consumes a reduced text representation (I/T/X/S/D/K/G records), not the full original entity object model.
5. **Save compatibility:** the prototype defines its own `NUBS2` save format. Compatibility with original save data is not established.
6. **Audio:** a decoder path and build linkage do not establish stable streaming, latency, memory use or frame pacing on Old 3DS.
7. **Build provenance:** logs show compilation/link/package commands, not execution in Azahar or on physical hardware.

## 5. Recommended development sequence

### Gate A — Make the current slice reproducible
- Identify exact source and ROMFS snapshot for the `port3ds_inc1` build.
- Rebuild from a clean directory with documented devkitPro versions.
- Record output hashes and test results.
- Run in emulator; record startup, title flow, new game, continue, one sector transition and save/respawn.

### Gate B — Validate one representative sector
Choose a sector containing ordinary terrain, slopes, a trigger, a transition, pickups and representative entities. Compare:
- player position and collision against the original;
- camera scale and framing;
- tile alignment and alpha;
- animation timing;
- frame time and memory;
- script/event sequence.

### Gate C — Close core gameplay fidelity
Before broad content expansion, replace or justify the collision approximation, then implement original Hero state transitions, Wisp controls/interactions and Worm behaviour from source evidence.

### Gate D — Build the contextual bottom-screen design
Do not add a tab menu. First map actual original gameplay situations where touch can add an action: contextual object manipulation, map interaction, Ally/Wisp carry/release/lever actions and Worm-specific interactions once verified. Physical controls remain primary. Touch actions must be tied to real game states and tested for accidental input.

### Gate E — Campaign parity
Expand script coverage and transition graph, then enemies, mechanisms, bosses, items, checkpoints and ending sequences.

## 6. Evidence and status labels

- **INVESTIGADO:** source or original data inspected.
- **IMPLEMENTADO:** code exists for the system.
- **COMPILADO:** toolchain produced an artifact.
- **EJECUTADO:** program launched in an emulator/device.
- **PROBADO EN EMULADOR:** defined gameplay tests passed in emulator.
- **VERIFICADO EN HARDWARE:** same acceptance tests passed on Old 3DS.

Current source-level findings do not promote any feature to emulator-tested or hardware-verified.

## 7. Current conclusion

`port3ds_inc1` is the stronger candidate for the next reproducibility audit because it contains the additional `game.hpp` gameplay layer and more ROMFS entity data. This is a provisional working choice, not permission to delete `port3ds`. Preserve both until a clean rebuild and source/ROMFS diff establish provenance and regression safety.

**Current status:** source inspection PARTIAL; bottom touchscreen interaction NOT EVIDENCED; full campaign NOT IMPLEMENTED/NOT VERIFIED; emulator and hardware validation NOT ESTABLISHED.
