# Nubs' Adventure — Master Technical Reconstruction
**AUDIT-001 · 2026-12-29 · PARCIAL**

## Alcance
Se localizó `Nubs adventure(2).zip` en la biblioteca ChatGPT, se extrajo a una copia de trabajo y se inspeccionaron datos, DEX, catálogos y ambos prototipos. No se modificó el ZIP original.

## Integridad
- ZIP: 186,119,245 bytes; SHA-256 `a83a4e26a62c5548026fe09af3517faa39464e59b6bef4f02e84b2fd3270e869`; `unzip -t` sin errores.
- 2,145 entradas de archivo; 302,616,918 bytes descomprimidos.
- Dos copias del APK: 50,589,701 bytes cada una; SHA-256 idéntico `0fb310760f13986bd8b2481c13468fef6a24dd5bbb8f7597f8c07dd40f726286`.
- DEX 035: 2,650,620 bytes; SHA-256 `725fce14d3121a28c66e0cca2b64e1ad12f49ecfcca0d4fde3f9219aade33d35`, coincide con el hash conocido.
- El ZIP no contiene archivos `.java`; contiene DEX y los hallazgos previos, pero no el árbol de fuente descompilada.

## DEX estructural
Se ejecutó `tools/dex_indexer.py`:
| Tabla | Cantidad |
|---|---:|
| Strings | 18,536 |
| Types | 3,341 |
| Prototypes | 4,797 |
| Fields | 9,472 |
| Methods | 19,527 |
| Classes | 2,781 |
| Methods con code_off | 15,317 |

Clases núcleo: Hero (53 fields/77 methods), Wisp (17/29), Worm (28/53), ScriptParser, ScriptRepository, ScriptManager, ScriptExecutor, World, SectorDataParser, SaveManager (18/56), IngameScreen (17/35). Los offsets no revelan la lógica del método.

## Herramientas y bloqueo
Java 21 está disponible. JADX, JADX GUI, APKTool, baksmali, dexdump, devkitPro, arm-none-eabi-gcc/g++, 3dsxtool, smdhtool y Azahar no están disponibles. No se pudo resolver github.com por DNS; no se descargó ni ejecutó JADX. Descarga oficial: https://github.com/skylot/jadx/releases. No se debe afirmar que la descompilación ocurrió.

## Datos del juego
El informe de extracción incluido registra 1,283 entradas APK extraídas sin fallos; 482 CIM RGBA8888; 433 XML; 112 OGG; 56 directorios de sector; bibliotecas libGDX/Box2D/FreeType. El archivo incluye 56 sectores, 117 conexiones (116 resueltas según el informe), 2,922 registros (2,917 de e.xml + cinco recompensas de índice), 34 scripts y 170 nombres de animación. Los conteos describen datos/catalogación, no paridad funcional.

## Dos prototipos
- `port3ds/`: 97 archivos, 3DSX 31,242,168 bytes.
- `port3ds_inc1/`: 110 archivos, 3DSX 31,280,128 bytes; añade `game.hpp`, `romfs/ent/`, `checkpoints.txt`, `sprites.txt`. Ambos árboles difieren en fuentes, Makefile, scripts y ROMFS.
- `port3ds_inc1` es candidato provisional por mayor capa de juego; no se declara baseline canónico.
- Inc1 usa colisión tile-grid aproximada, un intérprete de ocho scripts y minimapa inferior. No se encontró `KEY_TOUCH` ni `hidTouchRead` en main.cpp.
- Wisp, Worm, enemigos y jefes no están demostrados como sistemas jugables completos.

## Validaciones ejecutadas
- ZIP integrity y hashes: correctos.
- `tools/test_extractor.py`: 3/3.
- `tools/test_build.py`: 5/5.
- `port3ds/source/tests.cpp` compilado y ejecutado en host: PASS.
- `port3ds_inc1/source/tests.cpp` compilado y ejecutado en host: 52/52 checks.
- No son pruebas 3DS. No se hizo build nuevo, ejecución Azahar ni hardware.

## Conclusión y siguientes pasos
AUDIT-001 completa intake, indexación estructural y comparación estática inicial; no reconstruye completamente métodos, sistemas ni campaña. Próximo: compartir DEX/artefactos con otros agentes, obtener JADX 1.5.7 offline/autorizado, descompilar, preservar logs/hash y revisar Hero/AdvancedWalker/Wisp/Worm/script/world/save. Después reconstruir comandos/eventos y hacer build reproducible con devkitPro.
