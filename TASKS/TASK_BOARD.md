# TASK BOARD

## Propósito

Vista resumida de todas las tareas. La ficha detallada y su historial viven en `ACTIVE_TASKS.md` o `COMPLETED_TASKS.md`.

## Estados permitidos

`PENDIENTE` · `EN PROGRESO` · `BLOQUEADO` · `COMPLETADO` · `VERIFICACIÓN PENDIENTE`.

## Tablero inicial

| ID | Tarea | Responsable | Estado | Dependencias | Evidencia |
|---|---|---|---|---|---|
| DOC-001 | Inicializar infraestructura documental y reglas de colaboración | ChatGPT (asistencia de inicialización) | VERIFICACIÓN PENDIENTE | Ninguna | Validación local y commit inicial pendientes de completar |
| RES-001 | Localizar y vincular evidencias de investigación técnica previa | Por asignar | PENDIENTE | DOC-001 | Ninguna |
| RES-002 | Verificar antecedentes técnicos heredados sin repetir extracción | Por asignar | PENDIENTE | RES-001 | Ninguna |

No se registran tareas de juego como completadas. Las tareas anteriores son trabajo documental futuro/actual, no afirmaciones de ingeniería del port.

## Cómo actualizar

Actualizar este tablero cuando cambie el estado, responsable o dependencia. La ficha detallada debe contener todos los campos obligatorios. Mantener aquí solo el resumen.

## Referencias

`ACTIVE_TASKS.md` · `COMPLETED_TASKS.md` · `PROJECT_STATUS.md` · `EVIDENCE/VALIDATION_LOG.md`.
