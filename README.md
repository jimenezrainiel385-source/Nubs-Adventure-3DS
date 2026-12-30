# Nubs’ Adventure — Nintendo 3DS Old

Repositorio central de coordinación, investigación y desarrollo de la adaptación de **Nubs’ Adventure** a Nintendo 3DS Old. El repositorio es el registro duradero compartido; las conversaciones son contexto temporal.

## Estado actual

- **Estado:** port3ds integrado en esta rama; verificación funcional y de plataforma pendiente.
- **Rama de integración:** `integration/port3ds-source`.
- **Código:** `port3ds/`.
- **Estado canónico:** [PROJECT_STATUS.md](PROJECT_STATUS.md).
- **Registro de agentes:** [HANDOFF/AGENT_STATUS.md](HANDOFF/AGENT_STATUS.md).
- **Historial común:** [HANDOFF/AGENT_ACTIVITY_LOG.md](HANDOFF/AGENT_ACTIVITY_LOG.md).
- **Protocolo obligatorio:** [HANDOFF/AGENT_COLLABORATION_PROTOCOL.md](HANDOFF/AGENT_COLLABORATION_PROTOCOL.md).

## Principios no negociables

- Prioridad absoluta a **Old Nintendo 3DS**.
- Preservar experiencia, contenido e identidad artística originales; no modernizar ni rediseñar el juego.
- Pantalla superior: juego principal, 400 × 240. Pantalla inferior: 320 × 240, táctil y contextual.
- Los controles físicos siguen siendo primarios. El táctil debe resolver interacciones reales y justificadas; nunca un menú de pestañas.
- Compilar no significa ejecutar, probar ni verificar. Emulador y hardware real se registran por separado.
- Las inferencias se etiquetan como inferencias hasta contar con evidencia.

## Mapa del repositorio

| Ruta | Función |
|---|---|
| `PROJECT_STATUS.md` | Estado oficial y próximo paso. |
| `CONTRIBUTING.md` | Reglas generales de contribución. |
| `HANDOFF/AGENT_STATUS.md` | Quién está trabajando, estado, tarea y último checkpoint. |
| `HANDOFF/AGENT_ACTIVITY_LOG.md` | Historial cronológico compartido de todos los agentes. |
| `HANDOFF/AGENT_COLLABORATION_PROTOCOL.md` | Protocolo de inicio, ejecución, cierre y recuperación. |
| `HANDOFF/<AGENT>_CURRENT_STATE.md` | Estado detallado individual de cada agente. |
| `HANDOFF/<AGENT>_WORK_LOG.md` | Registro append-only individual. |
| `RESEARCH/` | Investigación del juego original. |
| `TASKS/` | Tareas y seguimiento. |
| `EVIDENCE/` | Fuentes y validaciones. |
| `DEVELOPMENT/` | Arquitectura y fases. |
| `port3ds/` | Código fuente del port integrado. |

## Infraestructura de reconstrucción y QA

La entrega INFRA-001 está descrita en [EVIDENCE/INFRA-001_REPORT.md](EVIDENCE/INFRA-001_REPORT.md). VIEW es un registro cooperativo local, no un monitor automático. El índice guarda hashes localmente; los vídeos y sus derivados no se publican. Los comandos están en [HANDOFF/INSTALL_AND_CLI.md](HANDOFF/INSTALL_AND_CLI.md).

## Estados de evidencia y validación

Clasificar afirmaciones como **confirmado**, **provisional**, **inferido**, **en conflicto** o **desconocido**. Para entregables técnicos registrar por separado: INVESTIGADO, IMPLEMENTADO, COMPILADO, EJECUTADO, PROBADO EN EMULADOR y VERIFICADO EN HARDWARE.

## Regla de colaboración

Toda IA que trabaje en el proyecto debe leer el protocolo común y el estado actual antes de actuar. Al terminar, debe registrar qué hizo, qué archivos tocó, pruebas y resultados, limitaciones, commit SHA y ubicación exacta. Debe publicar el commit y actualizar el registro común. No se permite atribuir trabajo a otro agente ni declarar tareas terminadas sin evidencia.

## Almacenamiento y licencias

No subir APK original, archivos del juego, recursos extraídos protegidos, secretos ni binarios generados sin autorización y revisión de licencia. Mantenerlos localmente o en almacenamiento compartido autorizado; registrar referencias y hashes cuando proceda.
