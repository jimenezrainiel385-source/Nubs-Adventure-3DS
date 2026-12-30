# AUDIT-IDENTITY-001: identidad del repositorio (2026-12-30)

Método: lectura de archivos y de los objetos de Git. No se ejecutó ningún comando en Windows.

## Git (CONFIRMADO)
- Rama `integration/port3ds-source`; remoto `origin` correcto.
- HEAD local (log) y remoto: `30b2aed317cb678441f7570927fa02505876a34b`.
- SIN CONFIRMAR EN GIT: `port3ds/source/main.cpp`, `port3ds/source/game.hpp`, `port3ds/convert.py` (modificados) y
  `port3ds/source/camera.hpp` (nuevo, incluido por `game.hpp`). No sobrescribir ni hacer checkout.
- Contenido: GAP-014 (casa quemada en todos los sectores), GAP-015 (`houseBurning`), GAP-017 (cámara con
  seguimiento y flag `instant`). Autor no registrado en los documentos revisados.
- `core.hpp`, `actors.hpp`, `effects.hpp`, `env.hpp`, `tests.cpp`: iguales al índice. No se comparó el resto del árbol.

## Pruebas (PROBADO en host Linux, no en 3DS)
`tests.cpp` con el código actual y ROMFS regenerado con el `convert.py` actual, usando datos originales de una
copia anterior y audios ficticios: **78/78**.

## Compilaciones
| Archivo | Bytes | Fecha (-04:00) | SHA-256 |
|---|---|---|---|
| `port3ds/Ver/nubs.001.3dsx` | 26.99 MB | no consultada | `c5798f2481e5377f5893db686426293699a17d39ddde525c55db5f76a1b70164` |
| `port3ds/Ver/nubs.002.3dsx` | 37904432 | 16:53:46 | no calculado (excede la transferencia) |
| `port3ds/nubs.3dsx` | 37904432 | 17:28:48 | no calculado |

- `camera.hpp` y `main.cpp` se modificaron a las 16:53:08: ambas compilaciones grandes son posteriores
  (INFERIDO que incluyen los cambios). Igualdad de tamaño no prueba que sean idénticas.
- `build.log` muestra compilación y empaquetado sin errores (COMPILADO). Ejecución: no verificada aquí.

## Documentación desfasada
`PROJECT_STATUS.md` indica 26/53 y sin build devkitPro; no refleja el estado actual.

## Pendiente
- Verificación `GAP001-EMU-VERIFY` (pantalla negra en Azahar al iniciar partida): sigue abierta en `ACTIVE_TASKS.md`.
- Auditoría visual: reutilizar `analysis/master_reconstruction/infra002/` (13 vídeos ya procesados).
