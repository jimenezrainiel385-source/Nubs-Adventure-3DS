# VALIDATION LOG

## Propósito

Registrar comprobaciones reproducibles y distinguir documentación, compilación, ejecución, emulación y hardware físico.

## Estados técnicos separados

- **INVESTIGADO:** análisis y fuentes documentados.
- **IMPLEMENTADO:** cambio de código integrado.
- **COMPILADO:** herramienta de build terminó satisfactoriamente; no demuestra ejecución.
- **EJECUTADO:** programa arrancó y realizó el flujo probado.
- **PROBADO EN EMULADOR:** resultado observado en emulador identificado.
- **VERIFICADO EN HARDWARE:** resultado observado en una consola física identificada.

Cada resultado incluye entorno, versión, pasos, resultado esperado/real, evidencia y responsable. No inferir un estado a partir de otro.

## Registro inicial

| ID | Fecha | Objeto | Estado validado | Entorno/método | Resultado | Evidencia |
|---|---|---|---|---|---|---|
| VAL-000 | 2026-12-28 | Disponibilidad de Git en entorno de trabajo | Herramienta disponible | `git --version` | Git 2.47.3 | Salida de entorno; aún no es validación del proyecto |
| VAL-001 | 2026-12-28 | Acceso GitHub | Consulta de repositorios | Conector GitHub | Se listaron 2 repositorios accesibles; no se encontró NUBS-ADVENTURE-3DS | Resultado de sesión; no demuestra permiso de creación |

## Plantilla de validación

**ID:** VAL-### · **Fecha:** · **Responsable:** · **Commit/build:** · **Componente:** · **Estado:** · **Entorno/dispositivo:** · **Versiones:** · **Pasos:** · **Esperado:** · **Observado:** · **Resultado:** · **Evidencias:** · **Limitaciones:**

## Cómo actualizar

Añadir entradas inmutables; corregir mediante nueva entrada que referencia la anterior. Adjuntar logs/capturas/rutas cuando sea posible. Registrar fallos y pruebas parciales.

## Referencias

`PROJECT_STATUS.md` · `DEVELOPMENT/ROADMAP.md` · `TASKS/TASK_BOARD.md` · `EVIDENCE/FILE_REFERENCES.md`.
