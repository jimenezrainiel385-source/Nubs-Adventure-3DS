# TECHNICAL ANALYSIS

## Propósito

Registro técnico del análisis del juego original.

## Qué debe contener

Centralizar arquitectura original, motor, formatos, escalas, físicas, estructura de datos y métodos de inspección con trazabilidad reproducible.

## Estado inicial

Estado inicial: antecedentes heredados registrados como reportados, no confirmados. Esta inicialización no inspeccionó ni extrajo APK.

## Antecedentes heredados — requieren verificación

| ID | Dato reportado | Estado actual | Evidencia necesaria |
|---|---|---|---|
| TA-001 | Motor libGDX | Reportado previamente | Archivo/manifiesto/dependencia y versión |
| TA-002 | Uso de Box2D | Reportado previamente | Clases/dependencias o referencias reproducibles |
| TA-003 | 1.143 entradas de bundle extraídas | Reportado previamente | Log y manifiesto del extractor |
| TA-004 | Sectores formados por bloques de 63×63 | Reportado previamente | Archivo de datos y parser/lectura |
| TA-005 | 1 tile = 8 píxeles de arte | Reportado previamente | Definición y validación visual |
| TA-006 | Parámetros de gravedad y movimiento | Reportado previamente | Símbolos/código, unidades y contexto |
| TA-007 | Referencias a Nubs, Wisp y Worm | Reportado previamente | Clases/recursos y correlación con juego |

## Reglas de análisis

- No repetir extracción si los artefactos y logs previos pueden recuperarse.
- Registrar versión de herramientas, comandos, entorno, rutas y hashes.
- Distinguir dato literal, interpretación y resultado observado.
- Anotar limitaciones de decompilación, símbolos, escalas y unidades.
- No trasladar automáticamente arquitectura libGDX/Box2D a la arquitectura 3DS.

## Ficha de hallazgo técnico

**ID:** TA-### · **Pregunta:** · **Fuente/archivo:** · **Ubicación/símbolo:** · **Método:** · **Herramientas/versiones:** · **Resultado literal:** · **Interpretación:** · **Confianza:** · **Reproducción:** · **Evidencia:** · **Impacto 3DS:**

## Cómo actualizar

Una entrada por hallazgo. Enlazar artefacto y validación. Si cambia una conclusión, conservar el antecedente y explicar por qué se revisó.

## Referencias

`MASTER_INDEX.md` · `GAMEPLAY_SYSTEMS.md` · `ASSET_CATALOG.md` · `DEVELOPMENT/ARCHITECTURE.md` · `EVIDENCE/FILE_REFERENCES.md` · `EVIDENCE/VALIDATION_LOG.md`.

## Cómo actualizar este documento

Actualizar únicamente con información trazable. Mantener IDs estables, enlazar evidencias y reflejar cambios en `MASTER_INDEX.md` y `PROJECT_STATUS.md` cuando afecten al estado general.

## Referencias relacionadas

MASTER_INDEX.md, GAMEPLAY_SYSTEMS.md, ASSET_CATALOG.md, DEVELOPMENT/ARCHITECTURE.md, EVIDENCE/FILE_REFERENCES.md
