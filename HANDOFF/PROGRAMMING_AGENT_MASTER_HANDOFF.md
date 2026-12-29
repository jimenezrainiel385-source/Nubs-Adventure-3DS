# Programming Agent Master Handoff — AUDIT-001

## Estado
Archivo fuente `Nubs adventure(2).zip` (186 MB) está en biblioteca ChatGPT, no en GitHub. Antes de continuar, confirmar acceso compartido a DEX/assets/prototipos.

## Completado
- ZIP íntegro; APK duplicado y DEX hasheados.
- Indexación DEX: 2,781 clases, 19,527 métodos, 15,317 code items.
- Inspección de ambos árboles y corrección de whitelist de inc1.
- Tests Python 3/3 + 5/5; C++ host tests port3ds PASS e inc1 52/52.
- Bottom screen sin touch polling encontrado.

## No completado
No JADX, no decompilación, no call graphs, no IA de enemigos/bosses, no grafo completo de campaña, no build 3DS, no emulador ni hardware.

## Reglas
No inferir comportamiento de nombres de clases; no borrar ni fusionar prototipos; no subir APK/assets protegidos sin revisar licencia; Old 3DS primero; táctil contextual, no pestañas; separar build/ejecución/emulador/hardware.

## Próxima acción
Obtener JADX 1.5.7 offline/autorizado; ejecutar `jadx -d <output> --no-res classes.dex`; preservar versión/hash/log/output; inspeccionar Hero, AdvancedWalker, Wisp, Worm y script engine.
