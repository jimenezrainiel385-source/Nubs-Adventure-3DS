# World Manifest and Campaign Entry Audit

**Date:** 2026-12-28  
**Source:** Direct parsing of `03_WORLD/world_manifest.json` and `03_WORLD/sector_connections.json` in the user-provided full project archive.  
**Scope:** Sector metadata and explicit transition records only. This does not establish a complete playthrough route.

## 1. Manifest totals

- 56 sector records.
- Sum of per-sector entity counts: 2,922.
- 99 entity placements flagged out of bounds by the reconstruction report.
- 117 directed transition records:
  - 93 `SectorChangerData`
  - 24 `SectorLeaverData`
- One transition record has a null destination.
- Tileset distribution: tileset 0 = 23 sectors; tileset 1 = 9; tileset 2 = 12; tileset 3 = 12.
- 12 sectors have `dark=true`.

All 56 manifest records have `sizeOk=true`; tile columns and rows agree with width/height × 63.

## 2. Explicit initial scripts

Only four sectors declare a non-empty `initialScript`:

| Sector | Initial script | Music |
|---|---|---|
| `s000_010_1_1` | `theDropOff` | none declared |
| `s001_030_2_2` | `theFall` | none declared |
| `s003_030_4_2` | `theWakeUp` | `lost` |
| `s007_030_1_2` | `endBossFight` | `end` |

This is valuable entry-point evidence, but does not establish that every other script is triggered by sector entry. Many are likely attached to trigger entities or launched dynamically; those paths must be traced.

## 3. Explicit sector music metadata

Only two sectors have non-empty music identifiers in the manifest:
- `s003_030_4_2`: `lost`
- `s007_030_1_2`: `end`

This is a manifest-level observation. Music may also be changed by scripts or code; the script catalogue includes `playMusic` commands. Do not infer that other sectors are silent.

## 4. Transition interpretation

The graph contains ordinary directional sector changers and sector leavers. It is not a complete travel graph because:
- One destination is null.
- The previous world report identifies teleporter, sky-elevator and script-driven transitions not represented by this list.
- Duplicate-looking directional records occur in the raw data and should be preserved until their distinct trigger positions/instance IDs are understood.
- A directed record is not automatically proof of a symmetric reverse route.
- The graph has no campaign ordering semantics; it records spatial/trigger transitions.

## 5. Key spatial findings

The manifest coordinates show that sectors span multiple spatial bands, including the start/early areas around y=8–16, several sectors around y=18–21, and special script-driven sectors at y=30. These coordinates are internal world layout, not player-facing level numbers or region names.

The starting sector `s000_010_1_1` points to `theDropOff`. The wake-up scene is declared in `s003_030_4_2`; the fall sequence in `s001_030_2_2`; the end-boss script in `s007_030_1_2`. These are verified manifest associations, not a complete narrative order.

## 6. Immediate next actions

1. Join each `SectorChangerData` and `SectorLeaverData` record to its originating entity instance and preserve the source position/ID.
2. Resolve the null destination and duplicate-looking edges.
3. Add teleporter source/destination pairs, sky elevator states, and script `changeSector` destinations to a separate transition layer.
4. Trace every script trigger SID and dynamic script launch in Java.
5. Reconstruct route branches and gating conditions from flags, inventory and boss outcomes.
6. Validate the resulting graph against a recorded original-game playthrough.

## 7. Status

- 56 sector manifest records: INVESTIGADO.
- Sector dimensions: VALIDATED against 63-tile block dimensions.
- 117 explicit transition records: INVESTIGADO.
- Four initial-script assignments: INVESTIGADO.
- Two explicit music assignments: INVESTIGADO.
- Full travel graph: NOT COMPLETE.
- Complete campaign order: NOT ESTABLISHED.
- Original-game runtime verification: NOT PERFORMED.
