# Complete Game Systems Specification — AUDIT-001
Estado: parcial; los cuerpos de métodos aún no se han descompilado.

| Sistema | Evidencia original | Port inc1 | Gap |
|---|---|---|---|
| Hero | clase/firmas DEX; constantes en informe heredado | locomoción y tile collision aproximadas | estados, rail/Box2D y paridad |
| Wisp/Ally | clase, IGrabToken/IGrabbable, tutorial showWispCarry | no se demuestra personaje jugable | vuelo, control, carry/release, joints |
| Worm | clase, estados internos, VertexAdder/InOutChecker | no se demuestra personaje jugable | segmentos, giro, terreno, daño |
| Enemigos | clases y placements | IA completa no demostrada | detección, ataques, hitboxes, muerte |
| Bosses | Heli, DummyShield, EndBoss, Genie | combate completo no demostrado | fases, triggers, vulnerabilidad, victoria |
| Mundo/física | 56 sectores; informes heredados Box2D | tile-grid approximation | fixtures, rails, mecanismos, transiciones |
| Scripts | 34 scripts; parser/executor en DEX | whitelist 8 scripts | semántica de comandos y eventos |
| Save | SaveManager con 56 métodos | formato NUBS2 | formato original y compatibilidad |
| Rendering/audio | 112 OGG, anim metadata, Camera/SoundManager | Citro2D/3D y stb_vorbis | timing, parallax, efectos y mediciones |
| Touch | decisión de adaptación | minimapa sin polling táctil detectado | input contextual aún no implementado |

### Hero
Firmas DEX incluyen acción, movimiento en aire/rail, movimiento vertical, kill, poison, checkpoint, fluid, pipe, rope y update. Walk=4, run=7, jump=11, gravity=-23, jump window=0.17s son valores heredados del code_findings; no elevarlos a spec final sin revisar cuerpos.

### Wisp/Ally
Interfaces internas exponen getGrabbable/getBody/offsets y startBeingGrabbed/stopBeingGrabbed. Script showWispCarry menciona “summon Ally”. Esto apoya relación Ally/Wisp, no especifica física ni estados.

### Worm
La clase expone dirección, daño, body creation y clases internas de estado/contacto. La excavación real sigue sin documentar aquí. No equiparar “Worm” con “Brute” sin prueba directa.

### Script/save
Hay 34 scripts en el catálogo; el DEX tiene parser/repository/manager/executor y clases de comandos. SaveManager tiene métodos de persistencia para coleccionables, gates, switches, riddles, sectores y spawn. Formato original aún desconocido.

### Criterios
Cada sistema necesita: fuente exacta, comportamiento original, port actual, diferencia, requerimiento, aceptación y prueba. Estados separados: INVESTIGADO, IMPLEMENTADO, COMPILADO, EJECUTADO, PROBADO EN EMULADOR, VERIFICADO EN HARDWARE.
