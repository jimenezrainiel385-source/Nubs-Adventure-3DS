# Validation Log — AUDIT-001

| ID | Comprobación | Resultado |
|---|---|---|
| VAL-001 | unzip -t | ZIP íntegro |
| VAL-002 | APK duplicate SHA-256 | Ambas copias idénticas |
| VAL-003 | DEX SHA-256 | Coincide con hash conocido |
| VAL-004 | dex_indexer.py | 2,781 classes; 19,527 methods; 15,317 code_off |
| VAL-005 | tools/test_extractor.py | 3/3 |
| VAL-006 | tools/test_build.py | 5/5 |
| VAL-007 | port3ds host tests | PASS |
| VAL-008 | port3ds_inc1 host tests | 52/52 |
| VAL-009 | touch polling source search | KEY_TOUCH/hidTouchRead no encontrados |
| VAL-010 | 3DS build/emulator | BLOQUEADO: no devkitPro/Azahar |
| VAL-011 | JADX | BLOQUEADO: ausente; DNS github.com falla |

Los tests C++ fueron compilados/ejecutados en host, no en 3DS. No se afirma emulador ni hardware.
