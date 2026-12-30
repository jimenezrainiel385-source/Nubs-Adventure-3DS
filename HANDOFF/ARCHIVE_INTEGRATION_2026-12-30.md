# Integración selectiva del archivo de trabajo — 2026-12-30

## Fuente revisada

Nubs adventure(3).zip (217,441,949 bytes; 2,329 entradas). Contiene APK original, recursos extraídos, código del port, datos ROMFS, herramientas, logs y binarios generados.

## Política de integración

El repositorio es público. Se excluyen APK, recursos gráficos, texturas, audio, mapas/datos derivados del juego, ROMFS generado, ejecutables, objetos, logs y código Java decompilado. El repositorio solo debe recibir código propio, herramientas autorizadas y documentación.

## Validación

- Inventario del ZIP: completado.
- source/tests.cpp compiló con g++ -std=gnu++17 en el entorno de integración.
- Pruebas ejecutables: no corridas; requieren datos locales en ROMFS.
- Build devkitPro, Azahar y hardware Old 3DS: no verificados.

La importación no demuestra paridad con el juego original ni implementación de la campaña completa.
