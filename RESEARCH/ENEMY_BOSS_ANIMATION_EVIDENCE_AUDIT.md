# Enemy, Boss and Character Animation Evidence Audit

**Date:** 2026-12-28  
**Sources:** `05_CHARACTERS/character_animation_catalog.json`, `06_ANIMATIONS/animation_analysis.md`, extracted animation XML and the existing `02_RECONSTRUCTION/code_findings.md`.  
**Scope:** Animation/resource evidence and source availability. This document does not claim to reconstruct enemy AI where the original class implementations are not available in the inspected archive.

## 1. Source availability limitation

The archive includes the decompiled-code findings and an animation catalog, but the complete decompiled Java source tree is not present as standalone readable `.java` files in the extracted project paths inspected. The catalogue lists Java source paths for classes, but a path reference is not the class implementation itself.

Therefore the following enemy behaviours cannot currently be asserted from the archive evidence inspected:
- Mine and AutoMine activation, movement, targeting, explosion and reset.
- PoisonSpider and Wasp movement/attack logic.
- Stomper, Spiker, Spiker2, Sparrow and FallingStone state machines.
- EndBoss phases, attack patterns, damage windows and defeat conditions.

The correct next step is to recover/recreate the decompiled source output from the original APK using the included extraction tools and documented JADX process, then inspect each class. Do not infer AI from names or sprite art.

## 2. Character animation catalog

The character animation catalog maps 25 Hero-related Java source paths to 43 animation definitions. It contains no animation definitions for Wisp or Worm in this catalog.

Examples of Hero animation definitions:
- `heroWalk`: 10 frames, 0.11 s/frame, looping.
- `heroRun`: 12 frames, 0.065 s/frame, looping.
- `heroThrowBoomerang`: 2 frames, 0.1 s/frame, non-looping.
- `heroThrowBoomerangWhileRunning`: 3 frames, 0.065 s/frame, non-looping.
- `heroWakeUp`: 8 frames, 0.2 s/frame, non-looping.
- `heroSitUp`: 9 frames, 0.3 s/frame, non-looping.
- `heroSwimForward`: 7 frames, 0.13 s/frame, looping.
- `heroTautRopeMoving`: 7 frames, 0.1 s/frame, looping.
- `heroPullLever`: 6 frames, 0.15 s/frame, non-looping.

The 43 definitions include multiple one-frame pose/lower-body layers and environmental mechanism animations such as sky-elevator grates. Do not interpret 43 definitions as 43 independent full-body actions.

## 3. What animation data establishes

The 171 XML files describe:
- frame count;
- frame duration;
- repeat/loop flag;
- atlas image region identifier;
- frame rectangle progression using offset and width.

The analysis reports 170 unique names because `heroFall` is duplicated. Ten definitions do not map cleanly to the entity atlas (missing region or empty name).

The XML does not encode the full runtime transition graph. State selection and transitions live in Java code. Thus the animation catalog is not a substitute for character/enemy state-machine extraction.

## 4. Implications for 3DS

1. Preserve the original animation frame timing and repeat behaviour unless hardware measurements force a documented compromise.
2. Treat layered Hero animations as coordinated components; do not flatten them without understanding lower-body/upper-body composition.
3. Keep mechanism animations separate from character animation states.
4. Build an animation transition graph from Java state code before implementing the full controller.
5. Do not invent missing Wisp/Worm animation sets from similarly named atlas regions.
6. For enemies, first recover source classes and link each class to its animation XML and atlas regions.

## 5. Required enemy/boss source audit

Once Java source is recovered, inspect each class in this order:
- Mine, AutoMine;
- Spikes, Spiker, Spiker2, Stomper, FallingStone;
- PoisonSpider, Wasp, Sparrow;
- EndBoss and all boss-owned actors;
- Dummy and Dumber;
- Worm and Wisp for playable character state transitions.

For every class record:
- constructor/default properties;
- update loop and state enum;
- movement and targeting;
- collision/body fixtures and filters;
- damage, invulnerability and death;
- animation changes and sounds;
- script/event integration;
- spawn/despawn/reset;
- placed-instance overrides.

## 6. Status

- Hero animation catalog: INVESTIGADO.
- Animation XML format and duplicate/missing mappings: INVESTIGADO.
- Enemy class runtime AI: PENDING SOURCE RECOVERY.
- Boss phase/state machine: PENDING SOURCE RECOVERY.
- Wisp/Worm animation mapping: NOT ESTABLISHED by this catalog.
- Animation transition graph: PENDING Java state inspection.
- Runtime verification: NOT ESTABLISHED.
