# Old 3DS Implementation Master Plan

## Gate 0 — recuperar código original (P0)
Obtener JADX 1.5.7 de forma autorizada/offline; registrar hash/versión; descompilar DEX; preservar logs; inspeccionar Hero/AdvancedWalker/Wisp/Worm, ScriptParser/Executor, World/SectorDataParser, SaveManager, factories, enemigos y jefes. No implementar desde suposiciones.

## Gate 1 — baseline 3DS reproducible (P0)
Mantener ambos árboles; inc1 como candidato. Instalar devkitPro/devkitARM/libctru/Citro2D/Citro3D; build limpio; comparar hashes; ejecutar title/new/continue/movimiento/transición/save/respawn en Azahar.

## Gate 2 — Hero y física (P1)
Recuperar state machine y fixtures Box2D; comparar movimiento, salto, slopes, rails, fluidos, daño, muerte y respawn; sustituir/justificar cada aproximación.

## Gate 3 — script/event engine (P1)
Documentar gramática y todos los comandos; enlazar SIDs/triggers; implementar handlers, flags y side effects; pruebas por comando/branch.

## Gate 4 — Wisp, Worm, mecanismos, enemigos y bosses (P2)
Implementar desde código original: control, summon/disband, carry/grab, worm movement/terrain, mecanismos, IA y fases de boss.

## Gate 5 — save y campaña (P2)
Comparar SaveManager con NUBS2; resolver 56 sectores, conexiones, teleports, exits, branches y scripts dinámicos.

## Gate 6 — pantalla táctil contextual (P3)
Mapa de zonas descubiertas y acciones justificadas por mecánicas verificadas; controles físicos primarios; pruebas de precisión/cancelación/toques accidentales. Nada de menú de pestañas.

## Gate 7 — optimización Old 3DS (P3)
Medir RAM, textura, frame time, audio y streaming en hardware; no inventar métricas ni cerrar por compile-only.

**Próxima tarea exacta:** DEX-001, conseguir JADX y descompilar el DEX validado.
