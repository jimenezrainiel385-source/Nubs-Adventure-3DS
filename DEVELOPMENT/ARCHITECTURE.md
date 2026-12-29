# DEVELOPMENT ARCHITECTURE

## Propósito

Definir las restricciones y áreas de arquitectura para la adaptación a Old 3DS. No es una implementación ni una decisión final sobre cada subsistema.

## Objetivo de plataforma

**Old Nintendo 3DS primero.** Toda propuesta debe respetar sus límites de CPU, memoria, GPU, almacenamiento y entrada. No asumir que una solución viable en New 3DS funcionará en Old 3DS.

## Tecnologías contempladas

- C/C++.
- devkitPro y devkitARM.
- libctru.
- citro2d y citro3d.

Estas tecnologías son candidatas/stack contemplado; este documento no afirma que el proyecto ya esté configurado o compilado con ellas.

## Subsistemas a diseñar

1. Render 2D y composición de ambas pantallas.
2. Texturas, atlas, formatos y memoria.
3. Animación y temporización.
4. Física, colisiones y cámara.
5. Entrada física y táctil contextual.
6. Audio y mezcla.
7. Carga de recursos y streaming.
8. Escenas, eventos y transiciones.
9. Mapas, entidades, enemigos y puzles.
10. Guardado y persistencia.
11. Gestión de memoria y rendimiento.

## Principios

- Mantener equivalencia de comportamiento con el original.
- Evitar introducir dependencias o sistemas que excedan recursos del Old 3DS.
- Diseñar la pantalla inferior como extensión contextual, no menú de pestañas.
- Separar datos originales, herramientas de conversión y runtime.
- Crear pruebas pequeñas y visibles que conduzcan pronto a una base jugable.
- Registrar por separado investigado, implementado, compilado, ejecutado, emulador y hardware.

## Estado inicial

Arquitectura conceptual. No existe en este repositorio código del port, build configurado ni subsistema implementado.

## Cómo actualizar

Registrar decisión, alternativas, motivo, impacto en Old 3DS, dependencias y evidencia. Marcar explícitamente decisiones tentativas. Cambios de arquitectura deben enlazar tarea y revisión.

## Referencias

`PROJECT_STATUS.md` · `RESEARCH/TECHNICAL_ANALYSIS.md` · `RESEARCH/GAMEPLAY_SYSTEMS.md` · `RESEARCH/TOUCHSCREEN_DESIGN.md` · `ROADMAP.md`.
