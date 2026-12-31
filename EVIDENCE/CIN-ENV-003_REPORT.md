# CIN-ENV-003 — Partículas de hierba como en el original

Agente: Claude. Fecha: 30-12-2026. Estado: LOCAL UNCOMMITTED hasta que se ejecute el commit.

## Evidencia
- `assets/particles/grass1.particle`: polen (máx. 1 por emisor, 5-10 s, 3-4 px/s, viento ±2) y dos saltamontes (cada 5-10 s).
- `map/MapRepresentation.load` (classes.dex): tileset 0, variación 0 o 2, columnas alternas, casilla 1/2/5 con aire encima.
- Fotogramas: no hay ninguno en el repositorio; los videos locales (132 MB) no se pudieron copiar. Comparación visual PENDIENTE.

## Cambios
- `convert.py`: líneas `P x y` en `romfs/ent/*.txt`.
- `env.hpp`: `GrassEmitter`, curvas originales, emisión solo dentro de pantalla (+1 casilla); fuera se apagan. Sustituye el polen que salía de las flores. Pool 96 -> 128.
- `game.hpp`, `main.cpp`: carga de emisores, centro de pantalla real y dibujo de saltamontes.

## Pruebas (PC)
- Prueba específica: 200 emisores, 13 activos, ninguno fuera de pantalla, máximo 25 partículas, 0 fallos.
- `tests.cpp`: 77 de 78; falla `effects.music=="lost"` porque la copia de pruebas no tenía `env.txt`.
- Sector real `s001_030_2_2`: 61 emisores, 9 en pantalla junto a la casa.

## Sin verificar
Compilación 3DS de este incremento, emulador y hardware.
