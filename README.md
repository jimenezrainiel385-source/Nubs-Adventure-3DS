# Nubs’ Adventure — Nintendo 3DS Old

Repositorio central de coordinación, investigación documentada y desarrollo de la adaptación de **Nubs’ Adventure** a Nintendo 3DS Old. Este repositorio es la fuente de verdad del proyecto; las conversaciones con agentes son contexto temporal, no registro oficial.

## Estado actual

- **Estado:** infraestructura documental inicial; no se declara avance de port.
- **Fase:** 1 — Autopsia completa del juego original (investigación pendiente de consolidación y verificación).
- **Último avance confirmado en este repositorio:** creación de la estructura documental y sus reglas. No equivale a un avance técnico del juego.
- **Bloqueos:** falta incorporar y verificar las evidencias originales que respaldan los antecedentes técnicos previos.
- **Siguiente paso:** revisar los materiales fuente ya disponibles y registrar cada hallazgo con su evidencia, sin repetir extracciones innecesarias.

Consulta [`PROJECT_STATUS.md`](PROJECT_STATUS.md) para el estado canónico y [`RESEARCH/MASTER_INDEX.md`](RESEARCH/MASTER_INDEX.md) para navegar el conocimiento.

## Principios no negociables

- Prioridad absoluta a **Old Nintendo 3DS**.
- Preservar la experiencia, contenido e identidad artística originales; no modernizar ni rediseñar el juego.
- Pantalla superior: juego principal, 400 × 240. Pantalla inferior: 320 × 240, táctil y contextual.
- Los controles físicos siguen siendo el método principal. El táctil debe resolver interacciones reales y justificadas; nunca convertirse en un menú de pestañas.
- Compilar no significa ejecutar, probar ni verificar. Emulador y hardware real se registran por separado.
- Las inferencias se etiquetan como inferencias hasta contar con evidencia.

## Mapa del repositorio

| Ruta | Función |
|---|---|
| `PROJECT_STATUS.md` | Estado oficial y próximo paso. |
| `CONTRIBUTING.md` | Protocolo obligatorio para agentes y colaboradores. |
| `RESEARCH/` | Conocimiento del juego original, sistemas, mundo, personajes, recursos, análisis técnico y táctil. |
| `TASKS/` | Registro y seguimiento de trabajo. |
| `HANDOFF/` | Continuidad entre Claude, Codex, ChatGPT y colaboradores. |
| `EVIDENCE/` | Trazabilidad de fuentes y validaciones. |
| `DEVELOPMENT/` | Arquitectura objetivo y fases de desarrollo. |

## Estados de evidencia y validación

Cada afirmación importante debe distinguir entre **confirmado**, **provisional**, **inferido**, **en conflicto** o **desconocido**. Para entregables técnicos se registran por separado: INVESTIGADO, IMPLEMENTADO, COMPILADO, EJECUTADO, PROBADO EN EMULADOR y VERIFICADO EN HARDWARE.

## Colaboración con IA

Antes de actuar, leer `CONTRIBUTING.md`, `PROJECT_STATUS.md`, `HANDOFF/CURRENT_STATE.md` y la tarea pertinente. Al terminar, actualizar los documentos afectados y el handoff del agente. No se aceptan declaraciones de finalización sin evidencia verificable.

## Alcance de esta inicialización

Este repositorio empieza como infraestructura documental. Los antecedentes técnicos incluidos se registran como **reportados previamente, pendientes de verificación de evidencia**. Esta inicialización no investiga el videojuego, no inspecciona ni extrae el APK, no implementa mecánicas y no contiene código del port.
