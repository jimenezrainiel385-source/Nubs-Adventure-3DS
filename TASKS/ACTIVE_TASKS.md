# ACTIVE TASKS

## Propósito

Mantener fichas completas de tareas pendientes, en progreso, bloqueadas o a la espera de verificación.

## Formato obligatorio de tarea

- **ID único:**
- **Objetivo:**
- **Responsable:**
- **Estado:** uno de los cinco estados permitidos.
- **Dependencias:**
- **Evidencias:**
- **Hallazgos:**
- **Pendientes:**
- **Próximo paso:**
- **Última actualización:**

## DOC-001 — Inicialización de infraestructura documental

- **Objetivo:** crear el repositorio documental, estructura, reglas y primer commit; confirmar publicación privada.
- **Responsable:** ChatGPT (preparación documental); propietario del repositorio para cualquier paso de autenticación que falte.
- **Estado:** VERIFICACIÓN PENDIENTE.
- **Dependencias:** ninguna.
- **Evidencias:** comprobación de Git disponible; consulta de repositorios accesibles en GitHub; validaciones de estructura y enlaces pendientes de registrar tras ejecución.
- **Hallazgos:** Git 2.47.3 está disponible en el entorno de ejecución. El conector GitHub devuelve dos repositorios accesibles del usuario y ninguno se llama NUBS-ADVENTURE-3DS; no expone una acción para crear repositorios. No hay GitHub CLI instalado.
- **Pendientes:** validar archivos/enlaces; commit local; crear repo privado desde GitHub; conectar remoto, push y verificar privacidad/commit remoto.
- **Próximo paso:** completar validación y commit local; después el propietario crea el repositorio privado y proporciona un entorno con acceso push o ejecuta los comandos indicados.
- **Última actualización:** 2026-12-28.

## RES-001 — Localizar evidencias previas

- **Objetivo:** encontrar referencias, logs, manifiestos y artefactos existentes de los análisis previos, sin repetir la extracción del APK.
- **Responsable:** Por asignar.
- **Estado:** PENDIENTE.
- **Dependencias:** DOC-001.
- **Evidencias:** ninguna incorporada.
- **Hallazgos:** antecedentes resumidos en `RESEARCH/TECHNICAL_ANALYSIS.md` y `RESEARCH/ASSET_CATALOG.md`.
- **Pendientes:** localizar rutas, hashes, logs, comandos, versiones y resultados originales.
- **Próximo paso:** registrar referencias exactas en `EVIDENCE/FILE_REFERENCES.md`.
- **Última actualización:** 2026-12-28.

## RES-002 — Verificar antecedentes técnicos heredados

- **Objetivo:** comprobar afirmaciones técnicas usando artefactos existentes y evidencia reproducible, sin nueva extracción si no es imprescindible.
- **Responsable:** Por asignar.
- **Estado:** PENDIENTE.
- **Dependencias:** RES-001.
- **Evidencias:** ninguna incorporada.
- **Hallazgos:** ninguno nuevo.
- **Pendientes:** validar motor, física, estructuras de mapas, escalas, parámetros y entidades.
- **Próximo paso:** elegir una afirmación prioritaria y documentar fuente/método.
- **Última actualización:** 2026-12-28.

## Cómo actualizar

Mover tareas completadas a `COMPLETED_TASKS.md` conservando su ficha completa. No eliminar tareas; mantener trazabilidad. Sin evidencia, no usar `COMPLETADO`.

## Referencias

`TASK_BOARD.md` · `COMPLETED_TASKS.md` · `EVIDENCE/FILE_REFERENCES.md` · `HANDOFF/CURRENT_STATE.md`.
