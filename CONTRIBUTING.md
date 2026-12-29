# CONTRIBUTING — Protocolo de colaboración

## Propósito

Establecer un flujo compartido y auditable para Claude, Codex, ChatGPT y colaboradores humanos. El repositorio prevalece sobre la memoria de cualquier conversación.

## Reglas obligatorias

1. Consultar el repositorio antes de iniciar cualquier tarea.
2. No repetir investigaciones que ya estén documentadas y respaldadas.
3. Si hay información incompleta, ampliar el trabajo existente.
4. No presentar inferencias como hechos confirmados.
5. Documentar fuentes y evidencias.
6. Cada agente debe identificar sus contribuciones.
7. No sobrescribir trabajo ajeno sin revisar los cambios.
8. Actualizar el estado y el registro de continuidad al finalizar cada sesión.
9. Si una tarea se interrumpe, guardar el último punto alcanzado y los próximos pasos.
10. Los conflictos entre hallazgos deben quedar registrados para revisión.

## Inicio de una sesión

1. Leer `PROJECT_STATUS.md` y `HANDOFF/CURRENT_STATE.md`.
2. Leer `TASKS/TASK_BOARD.md` y la ficha completa de la tarea asignada.
3. Consultar el índice y los documentos de investigación relacionados.
4. Revisar evidencias existentes antes de repetir cualquier análisis.
5. Declarar agente, tarea, alcance y archivos que probablemente se modificarán.

## Durante el trabajo

- Trabajar sobre la tarea y los documentos existentes; ampliar en vez de duplicar.
- Mantener separadas observación, interpretación e hipótesis.
- Registrar fuente, ubicación exacta, fecha de consulta, método y limitaciones.
- No incorporar binarios, APK ni material de terceros sin revisar necesidad, licencia y política de almacenamiento.
- No cambiar decisiones de diseño establecidas sin una propuesta explícita y revisión.
- No modificar ni eliminar contribuciones ajenas sin revisar el historial y explicar el motivo.

## Estados de tarea

Usar exactamente: `PENDIENTE`, `EN PROGRESO`, `BLOQUEADO`, `COMPLETADO`, `VERIFICACIÓN PENDIENTE`.

`COMPLETADO` requiere objetivo satisfecho y evidencia enlazada. Si el trabajo está implementado o compilado, pero falta comprobarlo, usar `VERIFICACIÓN PENDIENTE`. Registrar por separado INVESTIGADO, IMPLEMENTADO, COMPILADO, EJECUTADO, PROBADO EN EMULADOR y VERIFICADO EN HARDWARE.

## Plantilla de evidencia

Cada hallazgo relevante debe indicar: ID de evidencia, afirmación, clasificación (confirmado/provisional/inferido/en conflicto/desconocido), fuente y ubicación, método, fecha, autor/agente, reproducibilidad, limitaciones y documentos afectados.

## Cierre y handoff

Actualizar `PROJECT_STATUS.md` si cambia el estado; el tablero y la ficha de tarea; `EVIDENCE/VALIDATION_LOG.md` cuando haya validaciones; y el handoff individual más `HANDOFF/CURRENT_STATE.md`. Informar qué se consultó, qué se hizo, resultados, evidencias, trabajo incompleto y siguiente acción concreta.

## Conflictos y revisión

No borrar versiones discordantes. Añadir una entrada a `EVIDENCE/FILE_REFERENCES.md` o al documento pertinente, describir ambas afirmaciones y sus evidencias, y abrir una tarea de resolución. Los cambios de decisiones del proyecto requieren justificación y revisión humana.

## Cómo actualizar este protocolo

Cambios propuestos mediante commit o pull request con motivación y compatibilidad entre agentes. No relajar reglas de evidencia sin aprobación explícita.

## Estado inicial

Protocolo establecido para el repositorio inicial. No hay contribuciones técnicas aceptadas todavía.

## Referencias

`PROJECT_STATUS.md` · `TASKS/ACTIVE_TASKS.md` · `HANDOFF/CURRENT_STATE.md` · `EVIDENCE/FILE_REFERENCES.md`.
