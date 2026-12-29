# ROADMAP — Fases del proyecto

## Propósito

Definir la secuencia de trabajo desde el conocimiento del original hasta una adaptación completa, manteniendo investigación rigurosa y una ruta hacia resultados jugables.

## Fases

### 1. Autopsia completa del juego original — FASE ACTUAL

- Consolidar investigaciones y artefactos existentes.
- Documentar motor, datos, formatos, físicas, sistemas, niveles, entidades y recursos.
- Verificar hallazgos sin repetir extracción innecesaria.
- Entregable: documentación trazable suficiente para especificar la adaptación.

### 2. Base técnica jugable en 3DS

- Configurar toolchain y runtime objetivo Old 3DS.
- Probar render, entrada, audio, carga de recursos, escena y guardado de forma incremental.
- Obtener un primer resultado jugable visible, no solo infraestructura.
- Validar en emulador y hardware por separado.

### 3. Vertical slice

- Seleccionar una sección representativa del juego original.
- Integrar movimiento, colisiones, arte, audio, cámara y una interacción real.
- Comparar fidelidad y rendimiento con el original.

### 4. Implementación de sistemas

- Completar sistemas jugables, entidades, puzles, objetos, progreso y guardado.
- Integrar pantalla táctil solo donde esté justificada.

### 5. Mundo y campaña

- Incorporar niveles, rutas, enemigos, jefes, eventos y contenido completo.
- Verificar continuidad y progresión.

### 6. Optimización y finalización

- Optimizar memoria, rendimiento, cargas y estabilidad.
- Pruebas regresivas, emulador, hardware y empaquetado final.
- Confirmar integridad del contenido y documentación de limitaciones.

## Puertas de salida

Ninguna fase se cierra por calendario o por afirmación de un agente. Definir criterios verificables, evidencias y aprobación. Compilar no equivale a ejecutar; emular no equivale a probar en hardware real.

## Estado inicial

Fase 1 activa. No se declara ninguna fase completada.

## Cómo actualizar

Registrar tareas vinculadas, criterios de salida, dependencias, riesgos y evidencias. Actualizar `PROJECT_STATUS.md` cuando cambie la fase.

## Referencias

`PROJECT_STATUS.md` · `TASKS/TASK_BOARD.md` · `DEVELOPMENT/ARCHITECTURE.md` · `EVIDENCE/VALIDATION_LOG.md`.
