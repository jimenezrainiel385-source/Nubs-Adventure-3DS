# MASTER INDEX

## Propósito

Índice central de conocimiento.

## Qué debe contener

Mantener el mapa de afirmaciones, decisiones, nivel de confianza, fuente primaria y documento canónico. Antes de crear contenido, buscar aquí.

## Estado inicial

Estado inicial: índice creado; no hay hallazgos heredados elevados a confirmados.

## Mapa temático

| Área | Documento canónico | Contenido esperado |
|---|---|---|
| Visión y fidelidad | [GAME_BIBLE.md](GAME_BIBLE.md) | Identidad, pilares, contenido que preservar y decisiones. |
| Mecánicas | [GAMEPLAY_SYSTEMS.md](GAMEPLAY_SYSTEMS.md) | Movimiento, física, combate, puzles, interacción y progresión. |
| Mundo | [WORLD_AND_LEVELS.md](WORLD_AND_LEVELS.md) | Estructura, sectores, niveles, rutas, secretos y escenas. |
| Entidades | [CHARACTERS_AND_ENEMIES.md](CHARACTERS_AND_ENEMIES.md) | Personajes, aliados, enemigos, jefes y comportamientos. |
| Recursos | [ASSET_CATALOG.md](ASSET_CATALOG.md) | Inventario de sprites, audio, mapas, fuentes y metadatos. |
| Ingeniería inversa | [TECHNICAL_ANALYSIS.md](TECHNICAL_ANALYSIS.md) | Formatos, motor, datos extraídos y análisis reproducible. |
| Doble pantalla | [TOUCHSCREEN_DESIGN.md](TOUCHSCREEN_DESIGN.md) | Uso contextual de pantalla superior/inferior y controles. |

## Registro maestro de afirmaciones

| ID | Afirmación / tema | Estado | Documento | Evidencia |
|---|---|---|---|---|
| KN-001 | El original utiliza libGDX y Box2D | Reportado previamente; evidencia pendiente | [TECHNICAL_ANALYSIS.md](TECHNICAL_ANALYSIS.md) | Pendiente de localizar |
| KN-002 | Se reportaron 1.143 entradas extraídas del bundle APK | Reportado previamente; evidencia pendiente | [ASSET_CATALOG.md](ASSET_CATALOG.md) | Pendiente de localizar |
| KN-003 | Existen datos de sectores, bloques y propiedades de movimiento | Reportado previamente; evidencia pendiente | [TECHNICAL_ANALYSIS.md](TECHNICAL_ANALYSIS.md) | Pendiente de localizar |
| KN-004 | Se encontraron referencias a Nubs, Wisp y Worm | Reportado previamente; interpretación pendiente | [CHARACTERS_AND_ENEMIES.md](CHARACTERS_AND_ENEMIES.md) | Pendiente de localizar |

## Decisiones de plataforma y diseño

Las decisiones vigentes están en `PROJECT_STATUS.md` y desarrolladas en `DEVELOPMENT/ARCHITECTURE.md` y `TOUCHSCREEN_DESIGN.md`. No duplicar su texto como fuente independiente.

## Cómo añadir conocimiento

Asignar ID estable (`KN-###`), enlazar la fuente exacta y el documento canónico, indicar clasificación y fecha. Actualizar este índice al añadir o cambiar una conclusión. Si el hallazgo no tiene evidencia, marcarlo como reportado/provisional, no confirmado.

## Cómo actualizar este documento

Actualizar únicamente con información trazable. Mantener IDs estables, enlazar evidencias y reflejar cambios en `MASTER_INDEX.md` y `PROJECT_STATUS.md` cuando afecten al estado general.

## Referencias relacionadas

GAME_BIBLE.md, GAMEPLAY_SYSTEMS.md, WORLD_AND_LEVELS.md, CHARACTERS_AND_ENEMIES.md, ASSET_CATALOG.md, TECHNICAL_ANALYSIS.md, TOUCHSCREEN_DESIGN.md, EVIDENCE/FILE_REFERENCES.md
