# EVIDENCE — CIN-ENV-001: Restauración del entorno visual de la primera cinemática

- **Task ID:** `CIN-ENV-001`
- **Agent:** Antigravity
- **Branch:** `integration/port3ds-source`
- **Base Commit:** `e51cdd3` (`Integrate Nubs Adventure 3DS port source`)
- **Date:** `2026-12-30` (UTC-4)
- **Target platform:** Old Nintendo 3DS (`400×240` top, `320×240` bottom, `armv6k`, `libctru`/`citro2d`/`citro3d`)

## 1. Diagnóstico

El prototipo en `port3ds/` solo limpiaba la pantalla superior con un color sólido (`120, 170, 220`) y dibujaba bloques de terreno, pickups, actores y el héroe. Faltaban:
1. Cielo con gradiente original y los dos planos de montañas con parallax.
2. Nubes originales (`cloud01..03`).
3. Flores y piedras decorativas colocadas por `e.xml` (`FlowerData`, `StoneData`), con animación sutil de viento.
4. Partículas ambientales de tierra/polen (`grass1.particle`), humo de chimenea (`chimneySmoke1.particle` pedido por `theFall.xml`) y motas luminosas de checkpoint (`checkpointSpawn1.particle`).
5. Representación visual del checkpoint (`checkpointBase` + `lightCheckpoint`).
6. Silueta translúcida de Nubs asociada al punto de guardado con alpha blending real.

**Nota sobre referencias visuales:** El usuario no adjuntó las 3 capturas mencionadas en el prompt durante esta sesión. Todas las decisiones de arte, paleta, escala y sprites se tomaron directamente de los **recursos originales extraídos** presentes localmente en `C:\Users\jimen\Downloads\Nubs adventure\02_EXTRACTED\apk\assets\`.

## 2. Inventario de assets verificados (no publicados en Git)

| Recurso | Ruta / Coordenadas en atlas | Dimensiones / Formato | Función | Confianza |
|---|---|---|---|---|
| `greenSkyFill` | `entities.png` `xy: 549, 65` | `1×128` RGBA | Gradiente vertical de cielo (`(112,163,189)` → `(192,216,228)`) | CONFIRMADO |
| `greenUpperHills` | `entities.png` `xy: 677, 652` | `256×30` RGBA | Silueta de montañas lejanas | CONFIRMADO |
| `greenUpperHillFill` | `entities.png` `xy: 552, 65` | `1×128` RGBA | Relleno vertical inferior de montañas lejanas | CONFIRMADO |
| `greenLowerHills` | `entities.png` `xy: 2, 962` | `512×60` RGBA | Silueta de montañas cercanas | CONFIRMADO |
| `greenLowerHillFill` | `entities.png` `xy: 546, 65` | `1×128` RGBA | Relleno vertical inferior de montañas cercanas | CONFIRMADO |
| `cloud01`, `cloud02`, `cloud03` | `entities.png` (`740,487`, `39,138`, `980,863`) | `79×25`, `69×21`, `42×10` RGBA | Nubes pixel art | CONFIRMADO |
| `flower1..flower7` | `entities.atlas` | `5–7 × 7–10` RGBA | Flores colocadas por `FlowerData` (`index` 0..6) | CONFIRMADO |
| `stone1..stone3` | `entities.atlas` | `7–15 × 5–7` RGBA | Piedras colocadas por `StoneData` (`index` 0..2) | CONFIRMADO |
| `checkpointBase` | `entities.png` `xy: 708, 260` | `32×16` RGBA | Base luminosa de checkpoint | CONFIRMADO |
| `lightCheckpoint` | `entities.png` `xy: 581, 211` | `50×50` RGBA | Halo de luz de checkpoint | CONFIRMADO |
| `simpleParticle` | `entities.png` `xy: 709, 147` | `1×1` RGBA | Polen (`grass1.particle`, tint `187,194,142`) | CONFIRMADO |
| `smokeParticle1` | `entities.png` `xy: 547, 14` | `8×8` RGBA | Humo de chimenea (`chimneySmoke1.particle`, tint `151,151,151`) | CONFIRMADO |
| `glowParticle1` | `entities.png` `xy: 732, 394` | `5×5` RGBA | Motas y ráfaga de checkpoint (`checkpointSpawn1.particle`) | CONFIRMADO |
| `heroIdle` | `anims.txt` | sprite animado | Representación translúcida de Nubs en checkpoint | PROVISIONAL (pose idle; falta confirmar pose exacta en captura 3) |

**Metadatos de escena confirmados:**
- `sectors/s001_030_2_2/e.xml`: 5 `FlowerData` (incluida `(41.5, 97.0)` junto a la casa), 9 `StoneData`, `DefaultSpawnpointData` en `(41.5, 98.0)`.
- `scripts/theFall.xml`: `<spawnParticle name="chimneySmoke1">` en `(35.5, 102)`.
- `sectors/s003_030_4_2/e.xml`: 31 `FlowerData`, 28 `StoneData`, `CheckpointData` en `(95.0, 38.0)`.
- `sectors/sectorData`: `s005_009_1_1` marcado `dark="true" tileset="3"` (cueva); sectores verdes exteriores `dark="false" tileset="0"`.

## 3. Orden de renderizado implementado (Old 3DS)

1. `0.02f` — Cielo (`greenSkyFill`, solo sectores exteriores).
2. `0.04f` — Nubes lejanas (`cloud03`).
3. `0.05f` / `0.06f` — Relleno y silueta de montañas lejanas (`greenUpperHillFill`, `greenUpperHills`, parallax `0.14x` / `0.06y`).
4. `0.08f` — Nubes intermedias (`cloud01`, `cloud02`).
5. `0.09f` / `0.10f` — Relleno y silueta de montañas cercanas (`greenLowerHillFill`, `greenLowerHills`, parallax `0.28x` / `0.12y`).
6. `0.20f` / `0.22f` — Bloques de terreno `back` y `front`.
7. `0.25f` / `0.26f` — Partículas ambientales de polen y humo de chimenea (pool fijo `MAX_PARTICLES = 96`, sin alloc/free por frame).
8. `0.28f` / `0.32f` — Piedras (`stone1..3`) y flores animadas (`flower1..7`, pivote en la base del tallo, fase distinta por posición).
9. `0.35f` / `0.36f` / `0.38f` / `0.39f` — Base de checkpoint, glow con `C2D_AlphaImageTint`, silueta translúcida `heroIdle` con `C2D_AlphaImageTint` y motas `glowParticle1`.
10. `0.40f`–`0.58f` — Pickups, actores (`Dummy`/`Dumber`), Nubs, capa frontal de la casa, marcador `!`/`?`.
11. `0.60f`–`0.95f` — Fade, letterbox, diálogos, tips y avisos.

La pantalla inferior (`320×240`) no fue modificada. La lógica de guardado y persistencia (`Save`) no fue modificada.

## 4. Archivos modificados

- `port3ds/source/env.hpp` (nuevo): estado portable de nubes, decoración, pool fijo de partículas y curvas de opacidad/oscilación (sin cabeceras 3DS).
- `port3ds/source/game.hpp`: carga de `env.txt`, `F`/`R` en `ent/*.txt`, comando de script `particle`, disparo visual de `triggerCheckpointBurst` al activar checkpoint y `env.step(dt, ...)`.
- `port3ds/source/main.cpp`: renderizado de cielo, montañas en 2 planos, nubes, partículas, piedras, flores animadas, checkpoint luminoso y personaje translúcido con alpha blending real en `citro2d`.
- `port3ds/source/tests.cpp`: pruebas unitarias añadidas para fases distintas de flores, desplazamiento de nubes con `dt`, tope estricto `MAX_PARTICLES`, ráfaga de checkpoint, opacidad de glow/héroe y modo cueva (`dark=true`).
- `port3ds/convert.py`: exportación de sprites ambientales a `sprites.txt`, `env.txt`, entidades `F`/`R` y comando `particle` de `spawnParticle`.
- `port3ds/Makefile`: dependencia `source/env.hpp` añadida a `main.o`.

## 5. Pruebas y estado real por etapa

| Etapa | Estado | Evidencia exacta |
|---|---|---|
| INVESTIGADO | SÍ | Assets originales y metadatos verificados en `02_EXTRACTED/apk/assets/` |
| IMPLEMENTADO | SÍ | 6 elementos implementados en código fuente |
| COMPILADO | SÍ | `make -B` con `devkitARM` (`-march=armv6k -mtune=mpcore -mfloat-abi=hard -O2 -std=gnu++17 -Wall`), salida `0`, cero warnings en `main.cpp`. `port3ds/nubs.3dsx` (`26,198,704` bytes), `nubs.elf` (`1,960,972` bytes), `nubs.smdh` (`14,016` bytes) |
| EJECUTADO (host tests) | NO VERIFICADO | No hay `g++` host en este equipo (`tests.cpp` pasó `-fsyntax-only` con `arm-none-eabi-g++`, exit `0`; solo 3 warnings preexistentes `-Wmisleading-indentation` en líneas previas de `game.hpp`) |
| VALIDACIÓN ROMFS | SÍ | Script Python confirmó `11 sectors`, `30 sprites`, `84 anims`, `entities.bin=2097152B`, `s001_030_2_2: 5 flowers, 9 stones`, `s003_030_4_2: 31 flowers`, `checkpoints: 6`, `particle chimneySmoke1 35.5 102` |
| PROBADO EN EMULADOR | NO | `C:\Program Files\Azahar\azahar.exe` está instalado, pero no se ejecutó automáticamente en esta sesión |
| VERIFICADO EN HARDWARE | NO | Sin prueba en consola Old Nintendo 3DS |

## 6. Instrucciones exactas para probar en Azahar

1. Abrir `C:\Program Files\Azahar\azahar.exe`.
2. Cargar `C:\Users\jimen\Downloads\Nubs-Adventure-3DS\port3ds\nubs.3dsx`.
3. Pulsar `Y` (partida nueva) para iniciar `theFall` en `s001_030_2_2`:
   - Verificar cielo degradado, dos planos de montañas con parallax, nubes desplazándose, flores con balanceo sutil y humo saliendo de la chimenea.
4. Avanzar o pulsar `START` para saltar a `theWakeUp` (`s003_030_4_2`) y caminar hacia la derecha hasta `x ≈ 95`:
   - Verificar base de checkpoint, halo luminoso pulsante, motas ascendentes y silueta translúcida de Nubs.

## 7. Limitaciones y siguiente paso exacto

- Ajustar valores finos de altura (`baseY`: `78.f` lejano, `108.f` cercano) y parallax (`0.14`/`0.28`) una vez que el usuario comparta la captura de Azahar y las capturas de referencia del juego original.
- Confirmar la pose/opacidad exacta de la representación translúcida del checkpoint frente a la Captura 3.
- Ejecutar `source/tests.cpp` en un entorno con `g++` host y medir FPS/RAM en Old Nintendo 3DS real.
