# Script and Event System Audit — Archive Evidence

**Date:** 2026-12-28  
**Sources:** `04_ENTITIES/script_catalog.json`, `port3ds_inc1/romfs/scripts/*.txt`, `port3ds_inc1/source/game.hpp`, `PHASE_2_FINAL_REPORT.md`.  
**Method:** Direct static inspection of the supplied archive. No original-game runtime test is claimed.

## 1. Script inventory

The extraction catalog contains 34 distinct script names. The prototype ROMFS contains text script files for the 34 named entries. This is important: script text being present in ROMFS does not mean the prototype executes it.

The catalog associates scripts with sectors and records command types, dialogue IDs, animation names and sector-change targets. Four scripts have no literal placement in the extracted catalog:
- `dialogBob`
- `thinkingBoomerangLever`
- `wonDummyShieldFight`
- `wonHeliFight`

Other scripts have unplaced SIDs even when the script itself has a placed sector. An unplaced SID is not automatically an unused script; it may be a dynamic or code-triggered instance. Launch conditions need tracing in the original code.

## 2. Prototype execution whitelist

The `implemented(name)` function in `game.hpp` whitelists only these eight script names:
- `theWakeUp`
- `theDropOff`
- `theFall`
- `theBoomerang`
- `findDestroyedHouse`
- `genieEncounter`
- `showWispCarry`
- `endBossFight`

All other script files may exist in ROMFS but are rejected by the prototype's script runner. Therefore the current implementation does not execute the complete extracted event/script catalogue.

## 3. Campaign/event sequence evidence from script contents

The following is a **script-derived sequence**, not a verified complete campaign order:

1. **`theWakeUp`** — opening wake-up sequence: Nubs sleeps, wakes, sits up, then receives a movement tip.
2. **`theDropOff`** — scripted fall/descent with camera and animation control; returns control to the player.
3. **`theFall`** — encounter sequence with Wiley and Marv; Nubs is struck and falls, then the script changes sector to coordinates (4,30).
4. **`theBoomerang`** — conditional encounter/sequence depending on whether the boomerang flag is already set; introduces Wiley and a boomerang-related event.
5. **`thinkingBoomerangLever`** — scripted observation and movement toward a lever, ending with a throw-boomerang tip. It is present in ROMFS but not in the prototype whitelist and has no literal placement in the catalog.
6. **`findDestroyedHouse`** — Nubs reaches a destroyed house, has a scripted emotional reaction, meets Ally, then a transition sends the script to sector (0,10).
7. **`showWispCarry`** — tutorial sequence involving carrying Nubs and contextual control prompts; script text explicitly calls the companion “Ally”.
8. **`genieEncounter`** — extended scripted encounter with Lily/Genie, movement choreography and dialogue.
9. **`dummyShieldFight` / `wonDummyShieldFight`** — combat/cinematic sequence involving dummy/dumber actors and a shield; victory follow-up is separate and currently not whitelisted.
10. **`heliFight` / `wonHeliFight`** — helicopter boss sequence with Marv, Worm spawn and follow-up victory script; the victory script is not whitelisted.
11. **`endBossFight` / `endBossFightEnd`** — end-boss sequence and subsequent dialogue/sector transition. The latter script is not whitelisted.
12. **`theEnd`** — end sequence with Lily and multiple dialogue beats. It exists in ROMFS but is not whitelisted.

This list is an index of notable script contents, not a claim that these events occur in this exact order in a normal playthrough. Branches, optional encounters, flags, and unplaced triggers may alter the sequence.

## 4. Runtime behaviour currently supported by the prototype

The script interpreter in `game.hpp` handles a reduced command language including:
- timed waits and program-counter jumps;
- simple conditions for boomerang, diamond count, item and sign;
- letterbox and control enable/disable flags;
- scripted directional input;
- camera lock/free and zoom;
- player positioning and free movement;
- fade, hide, animation and tip;
- dialogue line display;
- sector travel.

The interpreter does not currently implement the full command vocabulary found in the source catalogue. Commands visible in original scripts but absent from the reduced interpreter include examples such as spawn operations, sound/music, event dispatch, achievements, particles, camera shake, checkpoint activation, complex dialog questions, object interactions and boss-specific controls. Some scripts therefore cannot be faithfully executed even if added to the whitelist.

## 5. Key mismatch: tutorial scripts versus actual character systems

The source contains specific tutorial scripts:
- `showWispCarry`: scripted Ally carry sequence and prompts such as `summon_Ally`.
- `showWispMoveTip`: prompts for ascend, move and pick up Nubs.
- `showWispDisbandTip`: drop Nubs and return to hive.
- `showWormMoveTip`: turn and return to hole to disband.

These scripts establish intended player-facing tutorial concepts, but do not by themselves reveal the complete Wisp/Worm control implementation. The prototype currently has no demonstrated playable Ally/Wisp or Worm system. The source evidence supports “Ally is associated with Wisp” via the script wording; it does not support renaming Worm as Brute.

## 6. Event graph work still required

To reconstruct the actual event graph:
1. Trace every script trigger entity and its SID/sector to its source script.
2. Trace code references to scripts and dynamically constructed script names.
3. Resolve flags and conditions, including diamonds, signs, house-built, boomerang and boss outcomes.
4. Map every `changeSector`/sector command, exit, teleporter, sky elevator and spawn/respawn path.
5. Determine how victory scripts are invoked after boss state changes.
6. Match each script's referenced dialogue and animation to the original content.
7. Verify branches in the original game, not solely from static script text.

## 7. Implementation priority

**P0 — Interpreter correctness:** document and test the existing command parser; avoid silently accepting unsupported commands.  
**P1 — Trigger/event linkage:** reconstruct the full trigger-to-script graph and dynamic launch paths.  
**P2 — Core character interactions:** implement Wisp and Worm from original source evidence, including their controls and tutorial states.  
**P3 — Boss/event completeness:** implement spawn, event, sound, camera, checkpoint and boss commands needed by the actual scripts.  
**P4 — Full campaign:** enable scripts only after their commands and dependencies are implemented and tested.

## 8. Status

- 34 script definitions catalogued: INVESTIGADO.
- 34 ROMFS script text files present: INVESTIGADO.
- 8 scripts whitelisted in prototype: INVESTIGADO.
- Full script vocabulary implemented: NOT ESTABLISHED; source comparison shows clear gaps.
- Full event graph and playthrough order: PENDING.
- Boss victory follow-up execution: NOT IMPLEMENTED in current whitelist.
- Runtime verification: NOT ESTABLISHED.
