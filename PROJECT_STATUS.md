# PROJECT STATUS — Nubs’ Adventure 3DS

**Última actualización:** 2026-12-30  
**Rama de referencia:** `integration/port3ds-source`  
**Estado global:** código del prototipo integrado; build limpio Old 3DS pasado en INFRA-001; validación funcional pendiente.

**Infraestructura INFRA-001:** herramientas locales de metadatos de vídeo, registro VIEW cooperativo, comparación de imágenes y runner de pruebas añadidos en `tools/`. El inventario SHA-256 local abarca 13 fuentes; FFprobe no estuvo disponible, por lo que los metadatos audiovisuales no se reprobaron. 8 pruebas Python y un build Old 3DS pasaron. Informe: `EVIDENCE/INFRA-001_REPORT.md`.

## Estado técnico comprobado

- El árbol `port3ds/` está presente en esta rama.
- El código incluye fuentes C/C++, Makefile, conversor y pruebas.
- Se compiló `source/tests.cpp` en host Linux con g++17.
- La ejecución de la suite con el ROMFS histórico disponible produjo **26/53 comprobaciones correctas**.
- No se ha demostrado que ese ROMFS histórico corresponda exactamente a la versión de código integrada. Por tanto, los 27 fallos no se clasifican todavía como defectos confirmados del port.
- No hay evidencia disponible aquí de build limpio con devkitPro, ejecución en Azahar ni verificación en hardware Old 3DS.
- El código inspeccionado utiliza aproximación de colisiones por tile-grid; no es una reproducción de Box2D original.
- La pantalla inferior muestra un mapa; la interacción táctil contextual real no está implementada de forma demostrada.

## Estados por entregable

| Entregable | Estado |
|---|---|
| Fuente del prototipo integrada en esta rama | IMPLEMENTADO / PUBLICADO |
| Compilación host de tests.cpp | COMPILADO |
| Suite con ROMFS histórico | EJECUTADO — 26/53; compatibilidad de datos sin confirmar |
| Build devkitPro para Old 3DS | NO VERIFICADO |
| Ejecución en Azahar | NO VERIFICADO |
| Hardware Old 3DS | NO VERIFICADO |
| Paridad con el juego original | NO VERIFICADO |

## Investigación original

Los antecedentes de APK/DEX, scripts, escenas y recursos requieren trazabilidad contra el archivo original y sus evidencias. No asumir que las cifras y conclusiones heredadas de informes previos equivalen a reconstrucción completa.

## Bloqueos y próximos pasos

1. Identificar el ROMFS correcto para la versión de código integrada o regenerarlo desde los recursos locales autorizados.
2. Corregir el harness para detectar ausencia/incompatibilidad de recursos con un error explícito, no un crash opaco.
3. Separar pruebas unitarias sin assets de pruebas de integración dependientes del ROMFS.
4. Ejecutar build limpio con devkitPro y registrar el comando/salida.
5. Ejecutar smoke test en Azahar; después planificar verificación en hardware.
6. Mantener investigación de escenas, eventos, niveles y sistemas originales con evidencia.

## Reglas permanentes

Old 3DS primero. Preservar juego original. Controles físicos primarios. Pantalla inferior contextual, nunca menú de pestañas. No declarar ejecución por compilación. No declarar paridad sin pruebas.
