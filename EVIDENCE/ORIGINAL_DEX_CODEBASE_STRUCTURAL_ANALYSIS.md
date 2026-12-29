# Original DEX Codebase Reconstruction — Structural Analysis

**Date:** 2026-12-28  
**Input:** `02_EXTRACTED/apk/classes.dex` from the supplied full archive.  
**DEX SHA-256:** `725fce14d3121a28c66e0cca2b64e1ad12f49ecfcca0d4fde3f9219aade33d35`  
**Method:** Parsed DEX header, string/type/prototype/field/method tables, class definitions and class_data_item structures. This is bytecode metadata extraction, not Java decompilation. Method bodies have not yet been decompiled.

## 1. This is now a real application code map

The DEX contains:
- 18,536 string identifiers
- 3,341 type identifiers
- 19,527 method identifiers
- 2,781 class definitions

Package-level counts from the class definitions show a substantial original game codebase, separate from bundled libGDX and Android framework classes:

| Package | Classes |
|---|---:|
| `entities` | 303 |
| `mapeditor/modes` | 205 |
| `entities/enemies` | 142 |
| `entities/hero` | 127 |
| `entities/boss/end` | 79 |
| `script/objects` | 66 |
| `utils` | 54 |
| `menu` | 42 |
| `ingame` | 39 |
| `entities/boss/heli` | 45 |
| `entities/npcs` | 34 |
| `entities/fluids` | 33 |
| `entities/factories` | 31 |
| `entities/deco` | 29 |
| `entities/worm` | 25 |
| `map` | 20 |
| `entities/boss/dummyShield` | 19 |
| `persistence/sectors` | 18 |
| `entities/trigger` | 17 |
| `bg` | 17 |
| `entities/spawn` | 23 |

The package counts above are code structure, not counts of in-game enemy instances.

## 2. Main playable character: Hero

The actual class is `entities.hero.Hero`, extending `entities.advancedWalker.AdvancedWalker`. Its declared methods include:
- Movement: `left`, `right`, `moveXInAir`, `moveXOnRail`, `moveY`, `update`.
- State and health: `isDead`, `isDying`, `kill`, `poison`, `forceRespawn`, `resetApex`.
- Actions/inventory: `actionA`, `actionB`, `canThrowBoomerang`, `addDiamond`, `addItem`, `addKey`, `addSign`, `addActionToken`.
- World interactions: `setCheckpoint`, `setFluid`, `setPipe`, `setHangingRope`, `setTautRope`, `setSkyElevatorBasket`, `setSkyElevatorMain`, `setArrivingBeamer`.
- Camera/audio context: `getCameraStyle`, `getMusicChoice`, `getZoomMultiplicator`, `getZoomOffset`, `getTimeScale`.

Separate Hero state classes exist for dying, entering/leaving sectors, beamer travel, hand elevators, hanging ropes, manual gates, pipes, pull switches, sky elevators (basket and main), NPC dialogue, swimming, switches, taut ropes, teleportation and trance/grab behaviour.

This confirms the original game models many interactions as distinct character states, not just generic movement flags.

## 3. Wisp and Worm are real independent gameplay entities

- `entities.Wisp` extends `MyEntity` and implements control-facing methods: `actionA`, `actionB`, `left`, `right`, `onControlStart`, `onControlEnd`, plus `changeTo`, `canAct`, `kill` and `update`.
- `entities.worm.Worm` extends `MyEntity`; methods include `actionA`, `actionB`, `left`, `right`, `changeTo`, `changeToSoul`, `hurt`, `getDirection`, `setFluid`, `update`.
- `entities.WispNest` and `entities.WormHole` are separate world entities.
- Factories `WispFactory`, `WormFactory`, `WispNestFactory` and `WormHoleFactory` are present.
- A separate `entities.boss.end.HeroWisp` class exists; do not conflate it with the ordinary `entities.Wisp`.

This corrects the earlier limitation: the original DEX contains the real Wisp and Worm classes. The exact state transitions and physics still require method-body analysis.

## 4. Enemy and boss architecture

Enemy package classes include:
- `Mine`, `AutoMine`, `PoisonSpider`, `PoisonSpiderBall`, `Sparrow`, `Spiker`, `Spiker2`, `Spikes`, `Stomper`, `Wasp`, `WaspSting`, `Whirler`, `WhirlerSpike`, `FallingStone`.

Boss packages are distinct:
- `entities.boss.heli`: `Heli`, `HeliMine`, `HeliAutoMine`.
- `entities.boss.dummyShield`: `DummyShield`, `DumberShield` and their state/representation/helper classes.
- `entities.boss.end`: `EndBoss`, `EndBossMine`, `EndBossScripted`, `GenieScripted`, `GenieWalking`, `HeroWisp`.

The DEX therefore has dedicated implementations for multiple enemy and boss families. Their AI is not yet reconstructed by this structural pass.

## 5. Script engine: the full command model is much larger than the prototype

Core classes:
- `script.ScriptParser.read`
- `script.ScriptRepository.setup/get/reload`
- `script.ScriptManager.setScript/update/addScriptable/removeScriptable/isScriptActive`
- `script.ScriptExecutor.update/flush`

The DEX defines at least the following script object classes (66 in `script/objects`):
- Flow/control: `ConditionalSO`, `ControlSO`, `DisableControlsSO`, `EnableControlsSO`, `SetControlSO`, `SleepSO`, `SleepUntilPositionSO`, `BreakpointSO`, `FFToBreakpointSO`, `FinishScriptSO`.
- Dialogue: `DialogSO`, `DialogQuestionSO`, `EndDialogSO`, `SpeechBubbleSO`, `ControlTipSO`.
- Camera/presentation: `CameraCalmSO`, `CameraFreezeSO`, `CameraHitSO`, `CameraPositionSO`, `CameraShakeSO`, `CameraZoomSO`, `FadeSO`, `SetLetterboxSO`, `HighlightSO`, `ShowMarkSO`, `PlayAnimationSO`.
- Audio/time: `PlayMusicSO`, `PlaySoundSO`, `TimeScaleSO`.
- World/state: `ChangeSectorSO`, `ActivateCheckpointSO`, `SaveSO`, `HideSO`, `RemoveSO`, `PositionSO`, `SetZSO`, `MovementTypeSO`, `EventSO`, `AchievementSO`.
- Spawn: `SpawnBoomerangItemSO`, `SpawnBoomerangSO`, `SpawnDumberSO`, `SpawnDumberShieldSO`, `SpawnDummySO`, `SpawnDummyShieldSO`, `SpawnEndBossSO`, `SpawnHeliSO`, `SpawnHeroWispSO`, `SpawnItemSO`, `SpawnParticleSO`, `SpawnWispSO`, `SpawnWormSO`.
- Conditions: `BoomerangFoundConditionSO`, `BuyIAPConditionSO`, `DialogQuestionConditionSO`, `DiamondsCollectedConditionSO`, `HouseBuiltCheckSO`, `ItemFoundConditionSO`, `SignFoundConditionSO`.

This is direct evidence that the original script system has typed operations for spawning actors, checkpoint activation, saving, achievements, music/sound, camera effects, branching conditions, dialogue questions, time scaling and companion/boss control. The prototype's reduced interpreter is therefore materially incomplete.

## 6. Save system is a first-class subsystem

The DEX contains:
- `persistence.player.SaveManager`
- `SavegameContainer`
- `SavegameParser`
- `SavegameSerializer`

The SaveManager method surface includes persistence for collected diamonds/items/keys/signs, enabled beamers, finished scripts, house construction, opened key/sign/sliver gates, solved riddles, switched pull switches, visited sectors, money and spawn/checkpoint positions. It also exposes percentage completion and numerous state queries.

This proves these state categories are represented in the original save subsystem. Exact serialization format and compatibility with the 3DS prototype still need comparison.

## 7. World and sector loading

The DEX includes:
- `world.World.generate/extractSectorData/getSectorData/getSectorList/sectorExists`
- `world.SectorDataParser.read`
- `world.SectorDataSerializer.write`
- `persistence.sectors.SectorParser.parse`
- `EntityParser.read`, `MapParser.read/createMap`, `BGParser.read`, `CameraParser.read`
- Matching serializers for sectors, entities, maps, backgrounds and camera data.

This gives us the actual original class entry points for reconstructing world generation and persistence, instead of relying only on reconstructed JSON.

## 8. What this analysis does not claim

- This is structural extraction from DEX tables, not a complete JADX Java decompilation.
- Method names and signatures establish architecture and capabilities, not exact algorithms, timing or state transitions.
- The presence of a class does not prove it appears in a particular campaign segment.
- No original-game runtime test was performed.
- No Old 3DS performance conclusion follows from the class inventory.

## 9. Next technical work, in order

1. Decompile method bodies for `Hero`, `Wisp`, `Worm`, `ScriptManager`, `ScriptExecutor`, `ScriptParser`, `SaveManager`, `World` and the entity factories.
2. Recover enum values and state transition graphs for Hero, Wisp, Worm, enemies and bosses.
3. Map each script-object type to its parser fields and runtime executor behaviour.
4. Trace factory class-name resolution from sector XML into entity construction.
5. Compare these original implementations against `port3ds_inc1` and mark every omission or approximation.

**Status:** Original DEX parsed; class/method architecture mapped; Java method-body recovery still pending.
