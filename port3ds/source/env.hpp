// Portable visual environment state for Old Nintendo 3DS:
// clouds, flowers/stones (from e.xml), fixed-pool particles (pollen, chimney smoke, checkpoint motes),
// and checkpoint glow/translucent hero timing. No 3DS headers here (unit-tested on PC).
#pragma once
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

struct Deco {
  int kind = 0;   // 0 = flower (flower1..7), 1 = stone (stone1..3)
  int index = 0;  // 0..6 for flowers, 0..2 for stones
  float x = 0, y = 0;
  float phase = 0; // deterministic sway offset derived from position
};

struct Cloud {
  int variant = 0; // 0 = cloud01, 1 = cloud02, 2 = cloud03
  float x = 0;     // loop position in [0, SPAN)
  float y = 0;     // screen-space baseline Y (top-screen 240px coordinates)
  float speed = 0; // world px/s drift
  float parallax = 0.08f;
  static constexpr float SPAN = 540.f;
};

enum ParticleKind : unsigned char { PK_POLLEN = 0, PK_SMOKE = 1, PK_CHECKPOINT = 2 };

struct EnvParticle {
  bool active = false;
  ParticleKind kind = PK_POLLEN;
  float x = 0, y = 0;   // world tiles
  float vx = 0, vy = 0; // world tiles/s
  float life = 0, maxLife = 1;
  float phase = 0;
  float size = 1;       // world px
};

struct SmokeEmitter {
  float x = 0, y = 0;
  float acc = 0;
};

struct EnvState {
  static constexpr int MAX_PARTICLES = 96;
  static constexpr int MAX_CLOUDS = 6;
  static constexpr int MAX_EMITTERS = 4;

  float time = 0;
  bool dark = false;
  int tileset = 0; // 0 = green outdoor, 3 = cave

  Cloud clouds[MAX_CLOUDS];
  EnvParticle particles[MAX_PARTICLES];
  SmokeEmitter emitters[MAX_EMITTERS];
  int emitterCount = 0;
  int nextSlot = 0;
  unsigned rng = 0x13579BDFu;
  float pollenAcc = 0;
  float cpMoteAcc = 0;
  long long lastCheckpoint = 0;
  bool cpBurstPending = false;
  float cpBurstX = 0, cpBurstY = 0;

  EnvState() { initClouds(); }

  float nextRand() {
    rng = rng * 1664525u + 1013904223u;
    return (rng >> 8) / 16777216.f; // [0, 1)
  }

  void initClouds() {
    // Deterministic cloud distribution matching pixel-art composition without synchronized motion.
    clouds[0] = {2,  40.f, 16.f, 2.2f, 0.04f};
    clouds[1] = {2, 290.f, 26.f, 1.8f, 0.05f};
    clouds[2] = {0,  95.f, 34.f, 3.6f, 0.07f};
    clouds[3] = {1, 340.f, 44.f, 4.4f, 0.08f};
    clouds[4] = {1, 195.f, 56.f, 3.1f, 0.06f};
    clouds[5] = {0, 455.f, 22.f, 2.8f, 0.07f};
  }

  void resetForSector(bool isDark, int ts) {
    dark = isDark;
    tileset = ts;
    emitterCount = 0;
    pollenAcc = 0;
    cpMoteAcc = 0;
    lastCheckpoint = 0;
    cpBurstPending = false;
    for (int i = 0; i < MAX_PARTICLES; i++) particles[i].active = false;
  }

  bool isOutdoor() const { return !dark && tileset != 3; }

  void addSmokeEmitter(float x, float y) {
    for (int i = 0; i < emitterCount; i++) {
      if (fabsf(emitters[i].x - x) < 0.25f && fabsf(emitters[i].y - y) < 0.25f) return;
    }
    if (emitterCount < MAX_EMITTERS) emitters[emitterCount++] = {x, y, 0.f};
  }

  void spawnParticle(ParticleKind kind, float x, float y, float vx, float vy, float life, float size) {
    EnvParticle& p = particles[nextSlot];
    nextSlot = (nextSlot + 1) % MAX_PARTICLES;
    p.active = true;
    p.kind = kind;
    p.x = x; p.y = y;
    p.vx = vx; p.vy = vy;
    p.life = 0; p.maxLife = life > 0.05f ? life : 0.05f;
    p.phase = nextRand() * 6.283185f;
    p.size = size;
  }

  // Matches checkpointSpawn1.particle (burst of 15 glow motes rising softly).
  void triggerCheckpointBurst(float x, float y) {
    for (int i = 0; i < 15; i++) {
      float ox = (nextRand() - 0.5f) * 2.0f;
      float spd = 1.2f + nextRand() * 2.2f;
      float ang = 0.2f + nextRand() * 2.74f;
      spawnParticle(PK_CHECKPOINT, x + ox, y + 0.1f, cosf(ang) * spd * 0.55f, sinf(ang) * spd * 0.65f,
                    1.6f + nextRand() * 1.2f, 5.f);
    }
  }

  int activeParticleCount() const {
    int n = 0;
    for (int i = 0; i < MAX_PARTICLES; i++) if (particles[i].active) n++;
    return n;
  }

  // Flower sway angle in radians (subtle breeze, different phase per flower).
  float flowerAngle(const Deco& d) const {
    return sinf(time * 1.75f + d.phase) * 0.085f;
  }

  // Checkpoint glow opacity pulse (0..1).
  float checkpointGlowAlpha(bool active) const {
    float base = active ? 0.62f : 0.36f;
    float amp = active ? 0.16f : 0.08f;
    return base + amp * sinf(time * 2.4f);
  }

  // Translucent hero representation opacity associated with checkpoint.
  float checkpointHeroAlpha(bool active) const {
    float base = active ? 0.42f : 0.24f;
    float amp = active ? 0.07f : 0.04f;
    return base + amp * sinf(time * 2.1f);
  }

  static float particleAlpha(const EnvParticle& p) {
    float t = p.life / p.maxLife;
    if (t < 0 || t >= 1) return 0;
    if (p.kind == PK_POLLEN) {
      if (t < 0.22f) return (t / 0.22f) * 0.65f;
      if (t > 0.65f) return ((1.f - t) / 0.35f) * 0.65f;
      return 0.65f;
    }
    if (p.kind == PK_SMOKE) {
      if (t < 0.15f) return (t / 0.15f) * 0.48f;
      return (1.f - (t - 0.15f) / 0.85f) * 0.48f;
    }
    // PK_CHECKPOINT
    if (t < 0.10f) return t / 0.10f;
    if (t > 0.68f) return (1.f - t) / 0.32f;
    return 1.0f;
  }

  void step(float dt, const std::vector<Deco>& decos, float camX, float camY,
            bool hasCp, float cpX, float cpY) {
    if (dt <= 0) return;
    time += dt;

    // 1. Slow independent cloud drift (FPS-independent).
    for (int i = 0; i < MAX_CLOUDS; i++) {
      clouds[i].x += clouds[i].speed * dt;
      if (clouds[i].x >= Cloud::SPAN) clouds[i].x -= Cloud::SPAN;
      if (clouds[i].x < 0) clouds[i].x += Cloud::SPAN;
    }

    // 2. Chimney smoke emitters (chimneySmoke1.particle: rises 5..8 px/s, wind +4 px/s).
    for (int i = 0; i < emitterCount; i++) {
      emitters[i].acc += dt;
      if (emitters[i].acc >= 0.22f) {
        emitters[i].acc -= 0.22f;
        float vy = (5.f + nextRand() * 3.f) / 8.f;
        float vx = (nextRand() - 0.5f) * 0.35f;
        spawnParticle(PK_SMOKE, emitters[i].x + (nextRand() - 0.5f) * 0.25f, emitters[i].y,
                      vx, vy, 5.5f + nextRand() * 2.5f, 6.f + nextRand() * 3.f);
      }
    }

    // 3. Pollen sprouting gently from ground flowers (grass1.particle).
    if (isOutdoor() && !decos.empty()) {
      pollenAcc += dt;
      if (pollenAcc >= 0.55f) {
        pollenAcc = 0;
        // Pick a nearby flower around the camera if available.
        int chosen = -1;
        for (int tries = 0; tries < 6; tries++) {
          int idx = (int)(nextRand() * decos.size()) % (int)decos.size();
          const Deco& d = decos[idx];
          if (d.kind != 0) continue;
          if (fabsf(d.x - camX) < 22.f && fabsf(d.y - camY) < 15.f) { chosen = idx; break; }
        }
        if (chosen >= 0) {
          const Deco& d = decos[chosen];
          spawnParticle(PK_POLLEN, d.x + (nextRand() - 0.5f) * 0.8f, d.y + 0.25f,
                        (nextRand() - 0.5f) * 0.25f, 0.38f + nextRand() * 0.18f,
                        4.5f + nextRand() * 3.5f, 1.5f);
        }
      }
    }

    // 4. Soft ambient glow motes rising from checkpoint.
    if (hasCp && fabsf(cpX - camX) < 24.f && fabsf(cpY - camY) < 16.f) {
      cpMoteAcc += dt;
      if (cpMoteAcc >= 0.42f) {
        cpMoteAcc = 0;
        spawnParticle(PK_CHECKPOINT, cpX + (nextRand() - 0.5f) * 2.4f, cpY + 0.15f,
                      (nextRand() - 0.5f) * 0.22f, 0.6f + nextRand() * 0.5f,
                      1.8f + nextRand() * 1.1f, 3.5f + nextRand() * 1.5f);
      }
    }

    // 5. Advance active particles in place (zero allocations).
    for (int i = 0; i < MAX_PARTICLES; i++) {
      EnvParticle& p = particles[i];
      if (!p.active) continue;
      p.life += dt;
      if (p.life >= p.maxLife) { p.active = false; continue; }
      if (p.kind == PK_POLLEN) {
        float sway = sinf(p.life * 2.2f + p.phase) * 0.25f;
        p.x += (p.vx + sway) * dt;
        p.y += p.vy * dt;
      } else if (p.kind == PK_SMOKE) {
        float progress = p.life / p.maxLife;
        float wind = 0.5f * progress; // chimneySmoke1 wind grows over life
        p.x += (p.vx + wind) * dt;
        p.y += p.vy * dt;
      } else {
        // PK_CHECKPOINT: slight upward float and gentle drag
        p.vx *= 1.f - std::min(1.f, dt * 1.5f);
        p.x += p.vx * dt;
        p.y += p.vy * dt;
      }
    }
  }
};
