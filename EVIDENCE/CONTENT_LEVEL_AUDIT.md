# Archive Audit — Content-Level Findings

**Date:** 2026-12-28  
**Basis:** Direct inspection of the supplied `Nubs adventure(2).zip`, including reports, JSON catalogs, build logs and source files.  
**This is a source/archive audit, not an execution or hardware test.**

## 1. Existing Phase 2 reconstruction

The included `PHASE_2_FINAL_REPORT.md` reports:
- 56 reconstructed sectors.
- 2,917 entities total: 2,917? The validation JSON distinguishes 2,922 catalog entities from 2,917 `e.xml` entities; the phase report says 2,917 plus 5 rewards from the index.
- 77 entity classes.
- 116 of 117 sector connections resolved.
- 160 of 170 animations with valid frames.
- 34 distinct script commands/tags out of 65.
- 169 dialogue IDs, all with Spanish text.
- 5/5 automatic tests passed.

The validation JSON records 2,922 entities total, 2,917 from `e.xml`, zero without positions, and zero missing Spanish dialogue strings. Keep the distinction between these counts explicit.

## 2. World reconstruction findings

Directly inspected `03_WORLD/world_manifest.json` and `sector_connections.json`:
- The manifest contains exactly 56 sectors.
- Each sector has tile dimensions consistent with its block dimensions (63 tiles per block).
- 117 directed connection records exist; the world report says 116 resolve and one remains unresolved.
- Sector names and metadata include coordinates, block width/height, tileset, initial script, music and solid-code counts.
- The world overview is not a complete game map: it omits the isolated sector at coordinates (190,200), parallax backgrounds and entity sprites.
- Teleporters, sky elevators and script-driven `changeSector` transitions are not represented in the sector-connection list.
- 99 entity positions lie outside their sector grid; the report interprets many as exits, entrances, pipes and death zones, but this remains an inference.
- 98 block-coordinate pairs with images are not assigned to a sector; purpose unknown.

**Implication:** the 56-sector manifest is a strong spatial base, but it is not yet a complete campaign/route graph. The missing transition types and unresolved connection must be investigated before declaring the world fully reconstructed.

## 3. Entity and script catalog

The entity catalog is keyed by Java data-class names and records counts, sectors, property values, source classes, animations and atlas regions. The script catalog records command frequencies, dialogue IDs, animations, sector changes and placement.

The phase report flags unresolved semantics:
- 34 distinct commands/tags have been catalogued from 65 encountered labels, but not all command behaviour is documented.
- Four scripts/events have no literal identified placement: `dialogBob`, `thinkingBoomerangLever`, `wonDummyShieldFight`, `wonHeliFight`. Their launch conditions remain unknown.
- Resource references built dynamically and nested per-instance properties are not fully represented.
- Enemy/mechanism behaviour and entity collision polygons remain incomplete.

The existence of a catalog entry is not proof that its runtime behaviour has been reconstructed.

## 4. Character identity correction

The files contain an important naming ambiguity:
- `Hero` is the class associated with the protagonist Nubs; the identity mapping is marked inferred in the character report.
- `Wisp` is verified as Ally by the `showWispCarry` script text (“summon Ally”).
- `Worm` is a verified spawn type/class, but the mapping to a character named “Brute” is explicitly unsupported: “Brute” does not appear in the inspected text, scripts or code. Treat “Brute = Worm” as unconfirmed and do not use it as a fact.

Worm excavation/destruction behaviour is still not analysed in the included report.

## 5. Original game technical findings

The included decompiled-code findings mark these as VERIFIED by source inspection, not by live gameplay:
- Java + libGDX + Box2D.
- Physics gravity (0, -23), variable timestep via `world.step(dt, 1, 1)`.
- One physics unit equals one tile, reported as 8 art pixels.
- Sector blocks are 63×63 tiles.
- Tile codes 2 and 5 are floor slopes; 3 and 4 are ceiling slopes. Collision also includes entity geometry, so the tile grid alone is incomplete.
- Hero walk speed 4, run speed 7, jump velocity 11 held up to 0.17 seconds, body 0.88×1.79 units, death after a fall exceeding 20 units.
- Wisp forces and gravity scale are documented in `02_RECONSTRUCTION/code_findings.md`.
- Worm constants include speed 30.75, turn speed 11, five body parts and max health 10. These constants do not establish its complete behaviour.

The jump apex figure (3.7–4.5 tiles) is calculated/inferred, not measured in the original game.

## 6. Animation and asset limitations

- Animation analysis lists 171 XML files and 170 names; `heroFall` is duplicated.
- 10 definitions do not map cleanly to the atlas (missing region or empty name).
- XML describes frame rectangles/timing/repeat, but state transitions are in Java and are not yet extracted.
- 482 CIM files were decoded as RGBA8888 with exact expected byte lengths, but the archive reports that visual colour/byte-order validation is still required.
- Old 3DS assessment records 143 used blocks, two 504×504 pixel layers per block (512×512 texture), 457,967 non-empty 8×8 tiles and 132,230 distinct tile values. These are analysis measurements, not runtime performance results.
- A sector has at most 174 placed entities in the inspected data.
- Audio catalog/assessment reports 112 OGG files, approximately 39 minutes, 98 mono and 14 stereo.

## 7. Old 3DS implementation audit

Both port trees contain C++ source, ROMFS data and compiled outputs. The logs show compiler/linker/package commands completed, but do not contain evidence of execution on a 3DS or emulator.

### What `port3ds_inc1` source visibly implements

- Citro2D/Citro3D screen setup and top/bottom render targets.
- ROMFS texture loading and a texture cache capped at 12 entries.
- Top-screen world rendering using terrain block textures and entity atlas regions.
- Title flow with new game / continue.
- A Hero movement approximation using tile-grid collision.
- Sector loading and transitions based on extracted sector data.
- Pickup handling for diamonds, keys and signs.
- Basic checkpoint/save handling.
- A small script interpreter supporting commands such as sleep, conditional jumps, controls, walking, camera, zoom, position, movement, fade, hide, animation, tip, dialogue and sector transition.
- OGG music decoding via stb_vorbis and NDSP queueing.
- Spanish text loading.

### What this does not prove

- It does not prove full game parity or full campaign implementation.
- It does not prove the original Box2D behaviour: the source itself labels tile-grid collision as an approximation.
- It does not prove complete Wisp/Worm gameplay, enemy AI, boss fights, all mechanisms, all script commands or all entity collision geometry.
- The bottom screen is created as a render target, but the inspected `main.cpp` excerpt does not establish a finished contextual touchscreen interaction system.
- Music decoding is implemented, but performance on Old 3DS is explicitly unmeasured.
- Build logs show successful command sequences, not a verified playable result.

### Build log comparison

Both `port3ds/build.log` and `port3ds_inc1/build.log` show compilation of `main.cpp` and `vorbis.c`, linking to `nubs.elf`, SMDH creation and `nubs.3dsx` packaging. The first log has several misleading-indentation warnings; the increment log suppresses that warning. This difference alone is not a quality or completeness verdict.

The increment source includes `game.hpp`; its `main.cpp` references it. Do not delete either tree until source, ROMFS, build scripts and outputs are diffed and a reproducible canonical build is established.

## 8. Priority work queue

1. **Campaign graph:** resolve the 117 sector transitions, then add teleporter, elevator and script-driven transitions.
2. **Script semantics:** document every command's exact parameters and runtime effects; locate unplaced scripts/events.
3. **Character systems:** analyse the full Worm implementation and establish character identity mapping from original evidence; inspect Wisp interaction states.
4. **Enemy/mechanism systems:** extract state machines, damage/collision geometry, triggers and boss sequences.
5. **Animation state graph:** map code-driven state transitions to XML animation definitions and atlas frames.
6. **3DS parity matrix:** map each original system to implemented / partial / absent / unverified in both port trees.
7. **Hardware validation plan:** define test scenes and measurable acceptance criteria for Old 3DS; do not equate compilation with validation.

## 9. Status

- Archive intake: COMPLETED.
- Existing report/catalog inspection: COMPLETED for the files listed in this audit.
- Port source inspection: PARTIAL; the full source tree still needs systematic diff and function-level review.
- Campaign reconstruction: PARTIAL.
- Runtime/emulator/hardware verification: NOT ESTABLISHED by the inspected logs.
- Cleanup: NOT STARTED; preserve all original and derived data.
