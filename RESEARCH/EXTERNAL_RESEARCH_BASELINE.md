# EXTERNAL RESEARCH BASELINE — Nubs' Adventure

**Fecha de consulta:** 2026-12-28  
**Responsable:** ChatGPT  
**Estado:** Investigación externa inicial; no sustituye la inspección del juego ejecutándose ni de sus archivos originales.

## 1. Fuentes consultadas

1. Steam, ficha oficial del juego: https://store.steampowered.com/app/401280/
2. IMakeGames, post-mortem del desarrollador: https://www.imake-games.com/nubs-adventure-post-mortem/
3. IMakeGames, press kit: https://imake-games.com/presskit/sheet.php?p=nubs_adventure
4. TouchArcade, reseña: https://toucharcade.com/2015/06/09/nubs-adventure-review/
5. 8 Bit Horse, análisis de mecánicas: https://8bithorse.blogspot.com/2015/11/nubs-adventure.html
6. Download3K, reseña con descripción de regiones: https://www.download3k.com/articles/Game-Review-Get-Ready-for-a-Wonderful-Little-Pixalated-Adventure-with-Nubs-Adventure-01333
7. Gamepressure, ficha y resumen de mecánicas: https://www.gamepressure.com/games/nubs-adventure/ze43c4

## 2. Hechos respaldados por fuentes públicas

### Premisa y estructura general

La premisa pública describe a Nubs intentando reconstruir su hogar después de que los Reds lo destruyen. Para ello explora un mundo extenso, resuelve puzles, supera enemigos y recoge diamantes/cristales. La ficha oficial describe cuatro regiones interconectadas, personajes controlables, jefes, secretos y una banda sonora de nueve pistas.

**Clasificación:** confirmado por material comercial oficial; el detalle narrativo escena por escena sigue pendiente.

### Tres personajes controlables

El desarrollador identifica tres personajes jugables:
- **Nubs:** protagonista de plataformas.
- **Ally:** pequeño wisp capaz de volar.
- **Brute:** gusano gigante que excava por el subsuelo.

El post-mortem del desarrollador explica que estos personajes se diseñaron para explorar tres espacios de movimiento distintos: suelo, aire y subsuelo.

**Clasificación:** confirmado por fuente primaria del desarrollador.

### Mecánicas de Nubs

El post-mortem describe movimiento horizontal directo, salto con altura variable según cuánto tiempo se mantiene el botón, gravedad constante y daño mortal por caídas demasiado altas. Otras reseñas describen el uso de un boomerang como arma, fragilidad ante enemigos y peligros, y limitaciones al permanecer bajo el agua.

**Clasificación:** parcialmente confirmado por fuente primaria y fuentes secundarias. Valores numéricos, umbrales y excepciones aún no verificados.

### Mecánicas de Ally

El post-mortem explica que Ally vuela sin estar sujeto a la gravedad normal. Mantener el botón de salto hace que ascienda; soltarlo permite descender suavemente. Su movimiento tiene inercia/velocidad y tarda en cambiar de dirección. También puede recoger objetos y transportar a Nubs.

**Clasificación:** confirmado por fuente primaria del desarrollador.

### Mecánicas de Brute

El post-mortem explica que Brute se desplaza bajo tierra y puede salir brevemente a la superficie antes de volver a caer por gravedad. El jugador controla principalmente su giro/dirección; el diseño del control fue iterado varias veces durante el desarrollo.

**Clasificación:** confirmado en términos generales por fuente primaria. Controles exactos, límites, salud y reglas por nivel pendientes.

### Mundo y progresión

Las fuentes secundarias describen un mundo no lineal/metroidvania con puertas cerradas, obstáculos, llaves, runas, teletransportadores, checkpoints, coleccionables y rutas que se abren al obtener objetos. Una reseña describe la reconstrucción de la casa por entregas de gemas y un mapa que indica áreas con nuevos caminos disponibles.

**Clasificación:** corroborado por fuentes secundarias; cantidad exacta, reglas completas y secuencia de desbloqueos pendientes de verificación directa.

### Regiones

Una reseña secundaria identifica cuatro entornos como Grass Valley, Dark Caves, Clouds y Away, con diferencias de iluminación, peligros y terreno. La ficha oficial confirma cuatro regiones, pero no enumera sus nombres.

**Clasificación:** nombres provisionales de fuente secundaria. No tratarlos como nomenclatura oficial hasta verificarlos en el juego/archivos.

### Enemigos, jefes y eventos

Las fuentes oficiales promocionales confirman enemigos y jefes. Una reseña describe una pelea de jefe que involucra a Brute y una aeronave pilotada por Wiley y Marv. También menciona enemigos mecánicos y peligros ambientales.

**Clasificación:** existencia de jefes confirmada; identidades, orden, patrones y secuencias concretas pendientes de corroboración primaria.

### Audio

La ficha oficial de Steam declara una banda sonora de nueve pistas.

**Clasificación:** confirmado como dato promocional. Nombres, duración, asignación por región y efectos de sonido pendientes.

## 3. Lo que esta investigación NO establece

Esta investigación pública no permite afirmar:
- La lista completa ni el orden de todos los niveles.
- El mapa íntegro del mundo ni la geometría de cada sala.
- La secuencia completa de acontecimientos desde el arranque hasta los créditos.
- Todas las pantallas de carga, menús, HUD y transiciones.
- Todos los enemigos, jefes, objetos, mecanismos y puzles.
- Los parámetros numéricos exactos de físicas y movimiento.
- Los formatos internos de mapas, escenas y recursos.
- El comportamiento exacto del guardado.
- La correspondencia definitiva entre nombres visibles y nombres internos de clases/archivos.

No se deben rellenar estos vacíos mediante suposiciones.

## 4. Próximas líneas de investigación

1. Obtener y verificar los materiales originales del juego y sus resultados de extracción previos.
2. Construir un inventario reproducible de archivos, mapas, imágenes, animaciones, audio, fuentes y metadatos.
3. Identificar el formato de los mapas y reconstruir el grafo de regiones, sectores y salas.
4. Verificar la lista de niveles y su orden mediante datos internos y recorrido jugable.
5. Crear fichas individuales para Nubs, Ally, Brute, enemigos y jefes.
6. Documentar los sistemas globales: inventario, llaves, gemas, runas, teletransportadores, checkpoints, muerte y guardado.
7. Registrar la secuencia de pantallas desde el arranque hasta el final, con capturas y condiciones de transición.

## 5. Regla de evidencia

Cada dato nuevo debe etiquetarse como:
- **Confirmado — fuente primaria:** juego ejecutándose, archivo original interpretable o documentación del desarrollador.
- **Corroborado — fuente secundaria:** varias fuentes independientes coinciden.
- **Provisional:** una sola fuente secundaria o evidencia incompleta.
- **Inferido:** interpretación razonable aún no verificada.
- **Desconocido:** no hay evidencia suficiente.

Las reseñas sirven para orientar la investigación, no para sustituir la autopsia del juego.

## 6. Conclusión operativa

Ya existe una base pública fiable para entender los pilares del diseño: exploración interconectada, cuatro regiones, tres personajes con espacios de movimiento diferentes, puzles, secretos, jefes y reconstrucción del hogar mediante coleccionables. La siguiente prioridad no es programar ni diseñar la adaptación táctil: es recuperar/inspeccionar los recursos originales y convertir esta visión general en un inventario exhaustivo y verificable.
