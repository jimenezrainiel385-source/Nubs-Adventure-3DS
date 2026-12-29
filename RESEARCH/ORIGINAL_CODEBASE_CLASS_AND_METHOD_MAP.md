# Original Codebase Class & Method Map
Fuente: DEX 035, indexación estructural; no descompilación.

## Conteos
2,781 clases; 19,527 métodos; 15,317 con code_off; 9,472 fields; 4,797 prototypes. DEX SHA-256: `725fce14d3121a28c66e0cca2b64e1ad12f49ecfcca0d4fde3f9219aade33d35`.

## Clases núcleo
| Clase | Superclase | Fields | Methods |
|---|---|---:|---:|
| entities.hero.Hero | AdvancedWalker | 53 | 77 |
| entities.Wisp | MyEntity | 17 | 29 |
| entities.worm.Worm | MyEntity | 28 | 53 |
| script.ScriptParser | Object | 1 | 2 |
| script.ScriptRepository | Object | 5 | 5 |
| script.ScriptManager | Object | 7 | 10 |
| script.ScriptExecutor | Object | 6 | 5 |
| world.World | Object | 5 | 8 |
| world.SectorDataParser | Object | 0 | 2 |
| persistence.player.SaveManager | Object | 18 | 56 |
| ingame.IngameScreen | AbstractIngameScreen | 17 | 35 |

## Firmas de interés
- Hero: `actionA/B`, `moveXInAir`, `moveXOnRail`, `moveY`, `kill`, `poison`, `setCheckpoint`, `setFluid`, `setPipe`, `setTautRope`, `update`.
- Wisp: `actionA/B`, `createBody`, `changeTo`, `left/right`, `onControlStart/End`, `update`; interfaces internas `IGrabToken` y `IGrabbable`.
- Worm: `getDirection`, `hurt`, `createBody`, `actionA/B`, `VertexAdder`, `InOutChecker`, varias clases internas StateMachine.
- Script: Parser.read, Repository.get/reload/setup, Manager.setScript/update, Executor.update/flush.
- World: generate, extractSectorData, getSectorData, sectorExists; SectorDataParser.read.
- SaveManager: métodos de diamantes, items, llaves, gates, riddles, switches, beamers, scripts, casa, sectores, spawn, load/save y porcentaje.

## Clases adicionales
Enemigos: AutoMine, FallingStone, Mine, PoisonSpider, PoisonSpiderBall, Sparrow, Spiker, Spiker2, Spikes, Stomper, Wasp, WaspSting, Whirler, WhirlerSpike.
Boss: DumberShield, DummyShield, EndBoss, EndBossMine, EndBossScripted, GenieScripted, GenieWalking, HeroWisp, Heli, HeliAutoMine, HeliMine.
DEX contiene 31 factories y 66 clases bajo script/objects.

Los nombres/firmas no demuestran comportamiento. Prioridad de decompilación: Hero/AdvancedWalker, Wisp/Worm, ScriptParser/Executor/Manager y handlers, World/SectorDataParser/IngameScreen, SaveManager, factories, enemigos y jefes.
