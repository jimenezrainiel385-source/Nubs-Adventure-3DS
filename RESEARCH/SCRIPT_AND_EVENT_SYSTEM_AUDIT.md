# Script & Event System Audit — Corrected AUDIT-001

El catálogo contiene 34 scripts. En `port3ds_inc1/source/game.hpp`, `implemented()` habilita exactamente:
1. theFall
2. theWakeUp
3. enableRunningAndControls
4. showJumpTip
5. findDestroyedHouse
6. theDropOff
7. showInteractTip
8. showMinimapTip

Una auditoría previa listó otros ocho nombres; esa lista era incorrecta para esta copia de fuente y queda reemplazada por la anterior.

El DEX contiene ScriptParser, ScriptRepository, ScriptManager, ScriptExecutor y clases `script/objects/`. Sus cuerpos no se descompilaron aquí. Scripts sin placement literal: dialogBob, thinkingBoomerangLever, wonDummyShieldFight, wonHeliFight. SIDs no colocados no implican inutilidad.

Transiciones catalogadas: theFall -> (4,30); findDestroyedHouse -> (0,10); endBossFightEnd -> (5,10). El grafo de campaña sigue incompleto; faltan triggers dinámicos, teleports, elevators, flags, victory callbacks y ejecución real.
