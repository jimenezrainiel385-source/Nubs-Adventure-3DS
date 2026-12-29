# Campaign & Event Graph — Parcial
Fuente: script_catalog.json, scripts XML, ROMFS y datos de sectores. No es el orden completo de campaña.

## Scripts y transiciones explícitas
| Script | Ubicación | changeSector |
|---|---|---|
| theFall | s001_030_2_2 | (4,30) |
| findDestroyedHouse | s003_030_4_2 | (0,10) |
| endBossFightEnd | sin ubicación literal | (5,10) |
| genieEncounter | s005_010_2_2 | ninguna en catálogo |
| dummyShieldFight | s016_012_1_1 | ninguna en catálogo |
| heliFight | s025_008_2_1 | ninguna en catálogo |
| theWakeUp | s003_030_4_2 | ninguna en catálogo |
| theDropOff | s000_010_1_1 | ninguna en catálogo |
| theBoomerang | s003_010_1_1 | ninguna en catálogo |

Scripts sin placement literal identificado: dialogBob, thinkingBoomerangLever, wonDummyShieldFight, wonHeliFight. Un SID no colocado no significa script inútil: puede ser dinámico.

## Contenido reconocible
theWakeUp (despertar); theFall (Wiley/Marv, secuencia y cambio); theBoomerang (rama de boomerang/dummy); findDestroyedHouse (casa destruida, Wisp y cambio); showWispCarry/Move/DisbandTip (tutoriales Ally/Wisp); showWormMoveTip (tutorial Worm); dummyShieldFight, heliFight, endBossFight y scripts won* (encuentros); theEnd y endBossFightEnd (finales).

## Grafo parcial
- theFall -> sector (4,30)
- findDestroyedHouse -> sector (0,10)
- endBossFightEnd -> sector (5,10)
No se asume orden lineal entre estos nodos. Faltan launchers dinámicos, SIDs, flags, teleports, elevators, exits y callbacks de victoria. Siguiente: descompilar ScriptParser/Manager/Executor y command handlers, enlazar triggers y verificar recorrido real.
