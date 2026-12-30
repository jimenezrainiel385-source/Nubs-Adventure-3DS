# CONTRIBUTING — Protocolo de colaboración

## Fuente de verdad

El repositorio y sus commits publicados son el registro duradero del proyecto. Las conversaciones, resúmenes y mensajes de agentes no sustituyen el registro.

## Antes de trabajar

1. Leer `README.md`, `PROJECT_STATUS.md`, `HANDOFF/AGENT_COLLABORATION_PROTOCOL.md` y `HANDOFF/AGENT_STATUS.md`.
2. Leer el último tramo de `HANDOFF/AGENT_ACTIVITY_LOG.md`.
3. Leer el estado y work log del agente que va a trabajar.
4. Consultar `TASKS/` y la evidencia relacionada.
5. Comprobar rama, estado de Git y cambios locales. No sobrescribir ni descartar trabajo ajeno.
6. Registrar inicio, agente, tarea, objetivo y alcance en el registro común.

## Durante el trabajo

- Trabajar sobre la tarea asignada y ampliar artefactos existentes en vez de duplicarlos.
- Mantener separados hechos, inferencias e hipótesis.
- Registrar comandos, fuentes, rutas, resultados y limitaciones.
- No subir APK, assets protegidos, secretos o binarios sin autorización.
- No cambiar decisiones de diseño establecidas sin propuesta y revisión humana.

## Al terminar o interrumpirse

Cada agente debe:
1. Actualizar su `<AGENT>_CURRENT_STATE.md`.
2. Añadir una entrada a su `<AGENT>_WORK_LOG.md` (append-only).
3. Añadir una entrada a `HANDOFF/AGENT_ACTIVITY_LOG.md`.
4. Actualizar `HANDOFF/AGENT_STATUS.md` con estado, tarea, último commit y próximo paso.
5. Actualizar `PROJECT_STATUS.md` si cambió el estado global.
6. Ejecutar pruebas pertinentes y registrar resultados exactos.
7. Hacer commit y push de los cambios seguros.
8. Registrar SHA remoto y enlaces a los archivos cambiados.

## Estados

Tareas: `PENDIENTE`, `EN PROGRESO`, `BLOQUEADO`, `COMPLETADO`, `VERIFICACIÓN PENDIENTE`.

Validación técnica independiente: INVESTIGADO, IMPLEMENTADO, COMPILADO, EJECUTADO, PROBADO EN EMULADOR, VERIFICADO EN HARDWARE. Un estado no implica automáticamente el siguiente.

## Integridad

- Nunca atribuir a otro agente el trabajo propio.
- Nunca declarar una prueba ejecutada si no se ejecutó.
- Nunca declarar un commit publicado sin confirmar el push.
- Si el push falla, preservar el trabajo local y registrar el error.
- No borrar registros históricos; corregir mediante una nueva entrada.
- No declarar una tarea COMPLETADA sin evidencia enlazada.

Consulta el protocolo detallado en `HANDOFF/AGENT_COLLABORATION_PROTOCOL.md`.
