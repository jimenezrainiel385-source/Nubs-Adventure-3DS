# Entity Catalogue Audit — 77 Data Classes

**Date:** 2026-12-28  
**Source:** `04_ENTITIES/entity_catalog.json` in the supplied project archive.  
**Method:** Programmatic aggregation of the full JSON catalogue and static review of class names, source paths, properties, sectors, animation names and atlas regions. This is not a runtime behaviour audit.

## 1. Verified catalogue totals

- 77 catalogue entries/classes.
- 2,922 total records when summing every `count` value.
- The phase report separately states 2,917 records from sector `e.xml` plus five rewards from the sector index. This reconciles exactly to 2,922.
- Catalogue counts represent extracted data records/placements, not necessarily unique live runtime objects or distinct gameplay instances.

## 2. Distribution by broad category

The following grouping is derived from Java package/class names. It is an organizational classification, not an official game taxonomy.

| Group | Records |
|---|---:|
| Decoration | 979 |
| Mechanisms, objects and other interactables | 847 |
| Enemies and hazards | 693 |
| Spawn and sector-transition objects | 235 |
| Fluids and environmental zones | 99 |
| Triggers and connections | 42 |
| Riddle/puzzle components | 14 |
| NPCs | 6 |
| Sector-index rewards | 5 |
| Dummy actors | 2 |
| **Total** | **2,922** |

## 3. Highest-count classes

| Class | Records | Source path |
|---|---:|---|
| Flower | 387 | `entities/deco/Flower.java` |
| Stone | 353 | `entities/deco/Stone.java` |
| Mine | 314 | `entities/enemies/Mine.java` |
| VanishDoor | 163 | `entities/VanishDoor.java` |
| WalkingCritter | 159 | `entities/deco/WalkingCritter.java` |
| Spikes | 153 | `entities/enemies/Spikes.java` |
| Torch | 125 | `entities/Torch.java` |
| SectorChanger | 93 | `entities/spawn/SectorChanger.java` |
| Checkpoint | 91 | `entities/spawn/Checkpoint.java` |
| Pipe | 68 | `entities/Pipe.java` |
| MockingBird | 56 | `entities/deco/MockingBird.java` |
| Diamond | 54 | `entities/Diamond.java` |
| AutoMine | 46 | `entities/enemies/AutoMine.java` |
| Sliver | 46 | `entities/Sliver.java` |
| PoisonSpider | 42 | `entities/enemies/PoisonSpider.java` |
| Water | 40 | `entities/fluids/Water.java` |
| MovingPlatform | 39 | `entities/MovingPlatform.java` |

## 4. Enemy and hazard classes present

The catalogue identifies these enemy/hazard data classes:
- Mine (314), AutoMine (46), Spikes (153), PoisonSpider (42), Stomper (37), Wasp (33), Spiker2 (25), Spiker (22), Sparrow (15), FallingStone (6).
- EndBoss is present once.
- Dummy and Dumber are present once each.
- Worm is not represented here as an ordinary sector entity class; its class/data is associated with spawn/script systems and must be traced separately.

This proves that corresponding data classes and placements are catalogued. It does **not** establish each enemy's complete AI, attack timing, damage model, collision geometry, defeat conditions or exact player-counterplay.

## 5. Mechanisms and traversal objects present

Notable classes and counts:
- VanishDoor 163; Pipe 68; MovingPlatform 39; TrapDoor 37; TeleportDestination 32; TeleportSource 32.
- MovingCloudLine 29; SectorLeaver 24; HandElevator 21; TautRope 22; HangingRope 12.
- Boulder 12; PullSwitch 12; Drawbridge 10; WormHole 8; Beamer 8; BeamerConsole 8.
- SignGate 8; PressurePlate 7; TransportBox 6; WispNest 6; Lever 5; KeyGate 5; Riddle 5; ShardStand 5; SkyElevatorBasket 3; SkyElevatorMain 3; PayGate 2; SliverGate 9; ManualGate 14.

These names strongly indicate a broad range of traversal and puzzle machinery. Exact conditions, linked mechanisms and state transitions require inspection of their Java classes and placed properties.

## 6. Collectibles, progression and world decoration

- Diamond: 54 records, with values One, Two, Five and Ten; temporary and facing properties also occur.
- Sliver: 46.
- Key: 4.
- Shard: 4; ShardStand: 5.
- Sign: 4.
- Flowers: 387; Stones: 353; WalkingCritters: 159; MockingBirds: 56; Girder: 1.
- Torches: 125.

The count of a class does not reveal total collectible value, whether an object is optional, or whether it persists after death. Those require per-instance properties and save/event code.

## 7. NPC and narrative actors

The catalogue contains:
- Gunther, Genie, Jack, Billy, Hank and Markus: one record each.
- Dummy and Dumber: one each.
- House: one record.
- EndBoss: one record.

Character identity, dialogue ownership and story role must be matched to script/dialogue references. Class names alone are not enough to establish the complete narrative.

## 8. Critical limitation of the existing catalogue

The JSON records class counts, sectors, selected property values, source class names, animation identifiers and atlas regions. It does not provide:
- Full Java class implementations or state machines.
- All per-instance nested property values in a normalized form.
- Physics shapes/polygons and collision filters.
- AI update logic, attack patterns or damage rules.
- Complete interaction links between paired mechanisms.
- Runtime spawn/despawn conditions and script/event launch paths.

Consequently, this document is an inventory and investigation map, not a completed gameplay encyclopedia.

## 9. Next source-review priorities

1. Review all ten enemy/hazard Java classes and the EndBoss implementation; record state machines, movement, attacks, hitboxes and damage.
2. Review traversal/mechanism classes in groups: gates/doors, platforms/elevators/ropes, teleporters/sector transitions, switches/pressure plates/beamers.
3. Trace Worm and Wisp classes, spawn calls and script control paths.
4. Resolve every riddle/shard class and puzzle dependency.
5. Extract per-instance values from all 56 sector entity files and link object pairs.
6. Build an entity-to-animation-to-atlas-to-script relationship table.

## 10. Status

- Full 77-entry JSON catalogue read: INVESTIGADO.
- Record totals reconciled (2,917 + 5 = 2,922): INVESTIGADO.
- Broad category distribution: DERIVED FROM CLASS/PACKAGE NAMES.
- Enemy/mechanism runtime behaviour: PENDING SOURCE-LEVEL CLASS AUDIT.
- Full AI and collision fidelity: NOT ESTABLISHED.
- Runtime verification: NOT ESTABLISHED.
