# EVIDENCE — CIN-ENV-002: Pulido visual, cámara 2.0, nubes lentas, RGBA8 y máquina de estados de checkpoint

- **Task ID:** `CIN-ENV-002`
- **Agent:** Antigravity
- **Branch:** `integration/port3ds-source`
- **Base Commit:** `10f660a` (`docs: log CIN-ENV-001 in shared agent status and activity log`)
- **Date:** `2026-12-30` (UTC-4)
- **Target platform:** Old Nintendo 3DS (`400×240` top, `320×240` bottom, `armv6k`, `libctru`/`citro2d`/`citro3d`)

> **Nota sobre referencias adjuntas:** Los archivos de capturas de Azahar, referencias originales y el MP4 mencionados en la solicitud no llegaron adjuntos en el mensaje de este turno; tampoco se encontraron en carpetas locales fuera de `02_EXTRACTED/` y `03_GRAPHICS/`. El diagnóstico se realizó sobre el **código fuente real y las texturas/metadatos originales extraídos**. Los parámetros visuales provisionales quedan documentados explícitamente para afinar cuando se comparta el MP4/capturas.

## 1. Diagnóstico exacto de cada problema reportado

### A. Cámara / Zoom (`1.5f` → `2.0f`)
- **Causa:** `port3ds/source/main.cpp` fijaba `const float z = 1.5f;` (266.7×160 world px).
- **Corrección:** Se restauró `EnvState::CAMERA_ZOOM = 2.0f` (200×120 world px = 25×15 tiles, escalado **2× entero** sobre `400×240` para máxima nitidez pixel art sin shimmer). El cálculo de `hw`, `hh` y clamp de sector escala automáticamente con `z`. La pantalla inferior (`320×240`) no se modificó.

### B. Movimiento de nubes demasiado rápido / mecánico
- **Causa:** `env.hpp` usaba velocidades `1.8f..4.4f` world px/s (que a `z = 2.0f` serían `3.6..8.8` px/s en pantalla) con un `SPAN` corto (`540.f`).
- **Corrección (provisional):** Velocidades reducidas 6×–8× a `0.19f..0.68f` world px/s, offsets iniciales irregulares y `SPAN = 720.f` para evitar bucles sincronizados. Determinista, basado en `dt`, sin RNG por frame.

### C. Profundidad / visibilidad del fondo de montañas
- **Causa:** `main.cpp` en CIN-ENV-001 calculaba `yTop = baseY + cy * 8 * pyMul * 0.18f` con un desplazamiento absoluto en tiles que variaba bruscamente entre `s001_030_2_2` (`y ≈ 99`) y `s003_030_4_2` (`y ≈ 26`).
- **Corrección:** Se normalizó la posición vertical respecto a la altura del sector (`normY = clamp(cy / s.rows, 0, 1)`):
  - `greenUpperHills` (`30×z = 60` px): `yTop = floorf(84.f + (normY - 0.5f) * 24.f)` (rango `72..96` px, parallax `0.12f`).
  - `greenLowerHills` (`60×z = 120` px): `yTop = floorf(114.f + (normY - 0.5f) * 40.f)` (rango `94..134` px, parallax `0.24f`).
  - Ambos planos permanecen siempre separados (`22..38` px) y cubren hasta `y = 240` mediante `greenUpperHillFill` y `greenLowerHillFill` en todo sector exterior; se ocultan en cuevas (`dark=true` / `tileset=3`).

### D. Pérdida de color, saturación y bordes duros (CAUSA RAÍZ CONFIRMADA)
- **Causa raíz verificada en `entities.png` y `convert.py`:** `convert.py` codificaba `entities.png` como **`GPU_RGBA5551`** (5 bits RGB y **1 bit de alpha** `a >= 128`).
  - `lightCheckpoint` (`50×50`): `unique_alphas=2`, `range=(0..18)`, `mid=(255,255,255,18)` → ¡quedaba **completamente invisible**!
  - `checkpointBase` (`32×16`): `unique_alphas=75`, `range=(0..255)` → ¡el halo suave se convertía en un **óvalo/barra blanca sólida y dura**!
  - `greenUpperHills` (`256×30`): `unique_alphas=167` → pérdida de suavizado del horizonte.
  - `greenLowerHills` (`512×60`): `unique_alphas=45`.
  - `cloud01` (`79×25`): `unique_alphas=49`.
  - `smokeParticle1` (`8×8`): `unique_alphas=12`.
  - `glowParticle1` (`5×5`): `unique_alphas=6` (halo exterior eliminado).
  - Además, RGB se cuantizaba de 8 bits a 5 bits.
- **Corrección:** `entities.bin` ahora se codifica en **`GPU_RGBA8`** (8 bits RGB + 8 bits Alpha sin pérdida, tiles Morton `8×8` en orden PICA200 little-endian `0xRRGGBBAA` → bytes `A,B,G,R`), manteniendo los bloques de terreno `b*_back`/`b*_front` en `GPU_RGBA5551` para cuidar memoria en Old 3DS (`+2 MB` totales para `entities.bin`: `2 MB → 4 MB`). No se aplicaron filtros artificiales ni shaders.

### E. Checkpoint: apariencia y máquina de estados
- **Causa:** En CIN-ENV-001 se dibujaba el eco translúcido de Nubs de forma incondicional en todo checkpoint incluso antes de activarlo, y el halo aparecía duro por el truncado a `RGBA5551`.
- **Máquina de estados implementada en `env.hpp` (separada de `Save`):**

```mermaid
stateDiagram-v2
    [*] --> CP_UNACTIVATED : Nueva partida / sector sin activar
    [*] --> CP_ACTIVATED : Carga de guardado / respawn (save.spawn == sid)
    CP_UNACTIVATED --> CP_ACTIVATING : Jugador toca trigger de checkpoint
    CP_ACTIVATING --> CP_ACTIVATED : t >= 1.4s (CP_ACTIVATE_DURATION)
```

| Estado | Base (`checkpointBase`) | Luz (`lightCheckpoint`) | Eco `heroIdle` | Motas `glowParticle1` |
|---|---|---|---|---|
| `CP_UNACTIVATED` | Suave (RGBA8) | Latente muy tenue (`0.18 ± 0.05`) | **Oculto (`0.0f`)** | No |
| `CP_ACTIVATING` (`0..1.4s`) | Suave (RGBA8) | Sube a `0.92` y baja a `0.60` | Fade-in desde `0.15s` (`0.0 → 0.42`) | Ráfaga inicial de 15 + emisión |
| `CP_ACTIVATED` | Suave (RGBA8) | Pulso suave (`0.58 ± 0.14`) | Translúcido (`0.38 ± 0.06`) | Emisión ambiental suave |

- La persistencia (`setSpawn` + `write()`) y el respawn no cambiaron.

### F. Anomalía de pose al ser golpeado / pateado (`heroPunched` / `heroKicked`)
- **Inspección de código:** En `scripts/theFall.xml`, `heroPunched` y `heroKicked` se ejecutan junto con `<move>` (`freeMove=true`). Cuando `theFall.xml` usa `<move sid="1" speed="0">`, `convert.py` deja `on=1` (porque no hay atributo `length`), manteniendo `scripted=true` con elevación `8.6f*z` en `main.cpp` mientras Nubs sigue en `heroPunched` hasta que `heroKicked` inicia la caída.
- **Estado:** **NO MODIFICADO ESPECULATIVAMENTE.** Sin las capturas adjuntas ni reproducción en Azahar no se puede confirmar si ese es el mismo defecto reportado; queda aislado como pendiente para verificar visualmente.

## 2. Archivos modificados

- `port3ds/convert.py`: codificación `tex_rgba8` para `entities.bin` (bloques siguen en `RGBA5551`).
- `port3ds/source/env.hpp`: `CAMERA_ZOOM = 2.0f`, nubes lentas/irregulares (`0.19..0.68`, `SPAN = 720.f`), máquina de estados `CheckpointState` y curvas de opacidad.
- `port3ds/source/game.hpp`: `env.syncCheckpointFromSave(save.spawn)` en `enter()` y `env.activateCheckpoint(...)` al activar checkpoint.
- `port3ds/source/main.cpp`: `texture(..., GPU_TEXCOLOR fmt)`, `z = EnvState::CAMERA_ZOOM`, parallax vertical normalizado por sector, checkpoint controlado por `CheckpointState`.
- `port3ds/source/tests.cpp`: pruebas de regresión para `CAMERA_ZOOM == 2.0f`, deriva lenta de nubes, `CP_UNACTIVATED` sin eco, transición `UNACTIVATED → ACTIVATING → ACTIVATED`, no re-disparo y sincronización desde save.

## 3. Pruebas, build y validación

- **Asset `entities.bin`:** regenerado en `GPU_RGBA8` — `4,194,304` bytes (`1024×1024×4`).
- **Compilación Old 3DS (`devkitARM`):** PASS — `make -B` (`-march=armv6k -mtune=mpcore -mfloat-abi=hard -O2 -std=gnu++17 -Wall`), exit `0`, cero warnings en `main.cpp`.
  - `port3ds/nubs.3dsx`: `28,296,452` bytes (`+2,097,748` B respecto a CIN-ENV-001, consistente con `entities.bin` en `GPU_RGBA8`).
  - `port3ds/nubs.elf`: `1,960,988` bytes.
  - `port3ds/nubs.smdh`: `14,016` bytes.
- **Syntax-check `tests.cpp`:** `arm-none-eabi-g++ -fsyntax-only` → exit `0` (solo 3 warnings preexistentes `-Wmisleading-indentation` en `game.hpp`).
- **Host tests ejecutables:** no ejecutados (no hay `g++` host en este equipo).
- **Azahar / Hardware Old 3DS:** **NO VERIFICADO** en esta sesión.

## 4. Rendimiento Old 3DS

- `+2 MB` FCRAM/VRAM para `entities.bin` (`GPU_RGBA5551` → `GPU_RGBA8`), eliminando pérdida de color/alpha sin shaders ni postprocesado.
- Pool de partículas fijo (`MAX_PARTICLES = 96`), cero asignaciones dinámicas por frame.
- 6 nubes fijas con frustum culling.

## 5. Siguiente paso exacto

1. Probar `port3ds/nubs.3dsx` en Azahar (`C:\Program Files\Azahar\azahar.exe`) verificando:
   - `s001_030_2_2` (`theFall`): zoom `2.0`, nubes muy lentas, dos planos de montañas, colores y alpha de humo/flores.
   - `s003_030_4_2` (`x ≈ 95`): checkpoint **sin** eco antes de tocarlo → secuencia de activación al tocarlo → halo suave `RGBA8` + eco persistente tras activar y tras recargar.
2. Si compartes el MP4 del checkpoint y la captura de la pose de caída/golpe, ajustar la duración/opacidad exacta del eco y diagnosticar `heroPunched`/`heroKicked`.
