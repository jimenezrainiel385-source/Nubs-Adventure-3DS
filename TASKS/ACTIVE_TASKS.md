# Active Tasks — AUDIT-001

## INFRA-001
- Estado: IMPLEMENTACIÓN PARCIAL; ver `EVIDENCE/INFRA-001_REPORT.md`.
- Hecho: inventario SHA-256 local de 13 vídeos; CLI de metadatos/consulta; VIEW cooperativo; QA de pares de imágenes; runner de tests/scan; documentación y workflow CI.
- Límite: FFmpeg/FFprobe no disponibles; no se generaron nuevos frames, eventos, secuencias ni hojas. Claude/Hermes no fueron registrados ni se verificó su acceso a los medios locales.
- Validación: 9 tests Python pasan; build Old 3DS compila; no se abrió Azahar.
- Pendiente: dotar el entorno de FFmpeg/FFprobe autorizado para completar inventario de streams y procesamiento adaptativo.

## DEX-001
- Objetivo: recuperar código Java aproximado y call graph.
- Estado: BLOQUEADO.
- Evidencia: DEX hash validado; 2,781 classes/19,527 methods; no Java en ZIP.
- Pendiente: JADX 1.5.7 offline/autorizado; preservar logs/output; inspeccionar Hero/Wisp/Worm/scripts.
- Próximo paso: obtener binario y descompilar.

## PORT-001
- Estado: VERIFICACIÓN PENDIENTE.
- Hallazgo: inc1 candidato provisional; ambos árboles divergentes; host tests pasan.
- Pendiente: build limpio, smoke test Azahar y hardware.

## EVT-001
- Estado: PENDIENTE.
- Hallazgo: 34 scripts; placements y transiciones parciales.
- Pendiente: mapear triggers/SIDs/flags/dynamic launchers.

## SHARE-001
- Estado: PENDIENTE.
- ZIP 186 MB está en biblioteca ChatGPT, no GitHub.
- Próximo paso: decidir almacenamiento compartido y permisos.

## GAP001-EMU-VERIFY
- Objetivo: resolver la pantalla negra observada al iniciar una partida en Azahar y verificar el cambio de música por transición de sector (`house` → `lost`) en el artefacto reconstruido exacto.
- Estado: VERIFICACIÓN PENDIENTE.
- Evidencia: `EVIDENCE/MASTER_RECONSTRUCTION_REPORT.md`, sección “Codex Recovery Verification”; el `.3dsx` cargó en Azahar 2127.1.1 y mostró título, pero al iniciar partida renderizó negro.
- Criterio de aceptación: obtener una ejecución visible y repetible desde `s001_030_2_2` hasta `s003_030_4_2`; confirmar el cambio de pista y que la música del guion conserva prioridad. No iniciar GAP-002 hasta resolver esto o delimitarlo por separado.
