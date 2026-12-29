# Character Systems Audit — Hero, Wisp and Worm

**Date:** 2026-12-28  
**Sources:** `02_RECONSTRUCTION/code_findings.md`, `05_CHARACTERS/character_systems.md`, extracted scripts and character-related asset metadata in the supplied archive.  
**Evidence standard:** VERIFIED means present in decompiled source/data; it does not mean observed in a running game. Calculated values and identity assumptions are labelled separately.

## 1. Identity and naming

| In-game identity | Internal type | Status |
|---|---|---|
| Nubs | `entities/hero/Hero` | INFERRED mapping; protagonist control and game text support it |
| Ally | `entities/Wisp` | VERIFIED by `showWispCarry` text (“summon Ally”) |
| Worm | `entities/worm/Worm` | VERIFIED internal spawn type |
| Brute | No confirmed class mapping | UNCONFIRMED; the name is not found in inspected text, scripts or code |

Do not label Worm as Brute without new primary evidence.

## 2. Hero — movement and boomerang

Verified in decompiled code:
- Walk speed: 4 units/s.
- Run speed: 7 units/s.
- Jump: vertical velocity 11 while held, for up to 0.17 s; minimum jump timer 0.1 s.
- Gravity: -23.
- Death threshold: fall exceeding 20 units.
- Physics body: 0.88 × 1.79 units; density 160.
- Boomerang targeting system constructed with `TargetingSystem(PI/2, 19)`.
- Throw state lasts 0.2 s.
- One physics unit equals one tile, reported as 8 art pixels.

The 3.7–4.5 tile jump apex is a calculation, not a measured original-game result. It ignores Box2D solver effects and should not be treated as a definitive jump-height specification.

## 3. Wisp — verified player-control hooks

Verified in decompiled code:
- Horizontal force: `200 * dt`.
- Vertical lift force: `320 * dt`.
- Gravity scale: 0.5.
- Linear damping: 2.9 at creation and after scripted movement; 0.9 when player-controlled.
- Circular body radius: 0.1; density 10.
- Action B grabs/releases an object using a revolute joint, or flips a lever.
- Script tutorials refer to summoning Ally, ascending, moving, picking up Nubs, dropping Nubs and returning to the hive.

These findings establish more than a passive companion: Wisp has a player-control mode and a contextual object/lever action. Exact control mapping, input timing, interaction range, carry constraints and complete state transitions still require method-level inspection and gameplay verification.

Asset notes:
- Wisp sprite region `whisp` is reported as 14×14 with one frame.
- `wispHero*` animations are associated with the final boss `HeroWisp`, not proof of a full player Wisp animation set.

## 4. Worm — constants known, behaviour unresolved

Verified constants in the existing code findings:
- SPEED: 30.75.
- TURN_SPEED: 11.
- Five body parts.
- Maximum health: 10.

Still unknown from the inspected evidence:
- Whether/how the player controls Worm.
- Digging and terrain destruction algorithm.
- Body-segment collision and damage.
- Turn constraints and movement states.
- Health/damage sources and defeat/despawn behaviour.
- Relation, if any, to a named character “Brute”.

The class path `entities/worm/Worm.java` is identified by the existing decompilation report, but the full method-level contents were not included in the readable text inspected for this audit. Do not fill these gaps by guessing from the constants.

## 5. Original physics and implications for 3DS

The original uses Box2D with variable timestep `world.step(dt, 1, 1)`. Hero and Wisp use different body shapes and forces. A single generic movement controller in the port would erase meaningful differences.

For a faithful port:
- Keep character-specific movement and physics profiles.
- Preserve Wisp's grab/release/lever action as a contextual interaction, not a generic menu command.
- Keep the physical controls primary for Hero movement and jump.
- Design bottom-screen actions only where the original state makes them meaningful; test whether touch can complement Wisp interaction without replacing its original physical action.
- Do not design Worm's touchscreen mechanics until its original control and excavation behaviour are confirmed.

## 6. Immediate source-research tasks

1. Retrieve and inspect the full decompiled `Hero.java`, `Wisp.java`, `Worm.java` and relevant control/input classes from the extraction/decompilation output. The current archive's visible reconstruction notes summarize selected findings but do not include these full class listings as standalone Java files.
2. Trace player input routing for Hero and Wisp, including context-sensitive action B.
3. Trace Wisp joint creation, attachment anchor, object filters, release conditions and lever handling.
4. Inspect Worm's update, body segment, terrain and collision methods.
5. Trace spawn/despawn and script commands `spawnWisp`, `spawnWorm`, `spawnHeroWisp`.
6. Verify character switching/availability in the original game and map the relevant tutorial scripts to actual state transitions.
7. Build a 3DS character acceptance matrix with measured movement, jump, grab/release, lever, damage and respawn tests.

## 7. Status

- Hero movement constants: INVESTIGADO in decompiled source; not measured in live game.
- Wisp forces and B action: INVESTIGADO in decompiled source; full state machine pending.
- Worm constants: INVESTIGADO in decompiled source; behaviour pending.
- Ally = Wisp: VERIFIED by script text.
- Brute = Worm: NOT VERIFIED; do not assume.
- Original gameplay timing and feel: NOT MEASURED.
- 3DS character parity: NOT ESTABLISHED.
