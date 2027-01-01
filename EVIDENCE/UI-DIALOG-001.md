# UI-DIALOG-001: diálogos en la pantalla inferior (2026-12-31)

## Archivos
- `port3ds/source/dialog.hpp` (nuevo): paginado, revelado, estado del botón A y distribución 320x240.
- `game.hpp`: usa `Dialog`; carga `text_es.txt` y `avatars.txt`.
- `main.cpp`: `drawDialog` en la pantalla inferior; se quitó el cuadro de la superior.
- `convert.py`: conserva `avatar` y `avatarRight`; genera `tex/ui.bin`, `ui_font.txt`, `avatars.txt`.
- `source/tests_dialog.cpp` (nuevo), `Makefile`.

## Decisiones
- Fuente: Press Start 2P rasterizada en `convert.py` a 10,67 px de avance (medida del mockup) en una textura propia;
  no se usó `mkbcfnt`. El suavizado es el necesario para ese tamaño no entero.
- Retratos: regiones `avatar*` del atlas `entities`, sin copiarlas; escala entera (14 en Wiley), volteados a la derecha
  como `hud/Dialog.java`. `avatarBob` no existe en el atlas: sin retrato.
- Comportamiento (hud/Dialog.java): A durante el revelado completa el texto (indicador al 35 %) y no avanza.
  `autoContinueAfter` cuenta desde que el texto está completo.
- Revelado a 60 caracteres/s: INFERIDO (un carácter por cuadro).

## Estados
- PROBADO en host: 78/78 existentes; 4338/4338 de diálogo (108 intervenciones, con ASan/UBSan).
- `main.cpp`: revisión sintáctica ARM contra libctru/citro2d sin errores.
- Vista previa generada en host desde `ui.bin`, `entities.bin` y las medidas de `dialog.hpp` (no es captura de consola).
- NO compilado a 3dsx, NO ejecutado en Azahar, NO verificado en hardware. Sin uso de RAE ni AniSys.

## Pendiente
- Sonido original `text` cada 5 caracteres.
- Avance por toque (el original lo admite).
- Compilar con `port3ds\compilar.bat` y comprobar en Azahar: orientación de la textura, transparencias y memoria.
