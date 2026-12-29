# Old 3DS Port Gap Analysis — AUDIT-001

## Árboles
| Árbol | Archivos | 3DSX |
|---|---:|---:|
| port3ds | 97 | 31,242,168 bytes |
| port3ds_inc1 | 110 | 31,280,128 bytes |

Inc1 añade game.hpp, romfs/ent, checkpoints.txt y sprites.txt; ambos árboles difieren en fuentes, Makefile, scripts y ROMFS. Inc1 es candidato provisional, no baseline definitivo.

## Gaps
- Física: core.hpp usa tile-grid en lugar de Box2D bodies/rails.
- Scripts: ROMFS tiene 34 nombres, pero implemented() habilita exactamente: theFall, theWakeUp, enableRunningAndControls, showJumpTip, findDestroyedHouse, theDropOff, showInteractTip, showMinimapTip.
- Bottom screen: minimapa y estado; no se encontró KEY_TOUCH/hidTouchRead en main.cpp.
- Save: NUBS2 propio; compatibilidad con SaveManager original no establecida.
- Wisp, Worm, enemigos y bosses: no se demuestra implementación jugable completa.
- Rendering/audio: rutas parciales, sin mediciones de hardware.

## Validación
Los logs y artefactos históricos confirman builds previos, pero este entorno no tiene devkitPro, arm-none-eabi-gcc/g++, 3dsxtool, smdhtool ni Azahar. No se hizo build ni ejecución 3DS nueva. Tests C++ fueron host tests.

## Baseline
Preservar ambos árboles. Inc1 es el candidato para reproducibilidad por su capa game.hpp y datos adicionales. Antes de canonizarlo: comparar fuente/ROMFS, rebuild limpio, registrar hashes, smoke test Azahar y repetir en Old 3DS físico.
