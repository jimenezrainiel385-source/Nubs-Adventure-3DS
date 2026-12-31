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
  float speed = 0; // world px/s drift (provisional: very slow, irregular per cloud)
  float parallax = 0.05f;
  static constexpr float SPAN = 720.f;
};

enum ParticleKind : unsigned char { PK_POLLEN = 0, PK_SMOKE = 1, PK_CHECKPOINT = 2, PK_DUST = 3, PK_HOPPER = 4 };

enum CheckpointState : unsigned char {
  CP_UNACTIVATED = 0, // First encounter: dormant base, NO ghost echo
  CP_ACTIVATING  = 1, // Triggered: light swell, glow burst, ghost echo fades in
  CP_ACTIVATED   = 2  // Persisted/loaded/respawned: soft glow + translucent echo
};

struct EnvParticle {
  bool active = false;
  ParticleKind kind = PK_POLLEN;
  float x = 0, y = 0;   // world tiles
  float vx = 0, vy = 0; // world tiles/s
  float life = 0, maxLife = 1;
  float phase = 0;
  float size = 1;       // world px
};

struct GrassEmitter {
  float x = 0, y = 0, wait = 0;
  float hop[2] = {0, 0};
  bool seen = false;
};

struct SmokeEmitter {
  float x = 0, y = 0;
  float acc = 0;
};

struct EnvState {
  static constexpr float CAMERA_ZOOM = 2.0f; // Old 3DS 400x240: crisp 2x integer pixel scale (200x120 world px)
  static constexpr int MAX_PARTICLES = 128;
  std::vector<GrassEmitter> grass;
  static constexpr int MAX_CLOUDS = 6;
  static constexpr int MAX_EMITTERS = 4;
  static constexpr float CP_ACTIVATE_DURATION = 1.4f;

  float time = 0;
  bool dark = false;
  int tileset = 0; // 0 = green outdoor, 3 = cave

  Cloud clouds[MAX_CLOUDS];
  EnvParticle particles[MAX_PARTICLES];
  SmokeEmitter emitters[MAX_EMITTERS];
  int emitterCount = 0;
  int nextSlot = 0;
  unsigned rng = 0x13579BDFu;
  float cpMoteAcc = 0;

  // Checkpoint visual state machine (separate from Save persistence).
  CheckpointState cpState = CP_UNACTIVATED;
  long long cpSid = 0;
  float cpAnimT = 0;

  EnvState() { initClouds(); }

  float nextRand() {
    rng = rng * 1664525u + 1013904223u;
    return (rng >> 8) / 16777216.f; // [0, 1)
  }

  void initClouds() {
    // Provisional slow, non-synchronized cloud drift (dt-driven, seeded positions, no per-frame RNG).
    clouds[0] = {2,  48.f, 12.f, 0.24f, 0.03f};
    clouds[1] = {2, 412.f, 22.f, 0.19f, 0.04f};
    clouds[2] = {0, 127.f, 30.f, 0.52f, 0.06f};
    clouds[3] = {1, 518.f, 40.f, 0.68f, 0.07f};
    clouds[4] = {1, 289.f, 52.f, 0.41f, 0.05f};
    clouds[5] = {0, 641.f, 18.f, 0.34f, 0.05f};
  }

  void resetForSector(bool isDark, int ts) {
    dark = isDark;
    tileset = ts;
    emitterCount = 0;
    cpMoteAcc = 0;
    cpState = CP_UNACTIVATED;
    cpSid = 0;
    cpAnimT = 0;
    for (int i = 0; i < MAX_PARTICLES; i++) particles[i].active = false;
  }

  void syncCheckpointFromSave(long long savedSpawn) {
    if (savedSpawn != 0) {
      cpSid = savedSpawn;
      cpState = CP_ACTIVATED;
      cpAnimT = CP_ACTIVATE_DURATION;
    } else {
      cpSid = 0;
      cpState = CP_UNACTIVATED;
      cpAnimT = 0;
    }
  }

  void activateCheckpoint(long long sid, float x, float y) {
    if (cpSid == sid && cpState != CP_UNACTIVATED) return;
    cpSid = sid;
    cpState = CP_ACTIVATING;
    cpAnimT = 0;
    triggerCheckpointBurst(x, y);
  }

  CheckpointState checkpointStateFor(long long sid) const {
    if (sid != 0 && sid == cpSid) return cpState;
    return CP_UNACTIVATED;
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

  // jumpDust1.particle: 2 motes, 1.0..1.5 s, 30..35 px/s, 100..160 deg, gravity -15.
  // When it is emitted (takeoff and landing, at the feet) is inferred, not taken from the Java.
  void triggerDust(float x, float y) {
    for (int i = 0; i < 2; i++) {
      float ang = (100.f + nextRand() * 60.f) * 0.0174533f;
      float spd = (30.f + nextRand() * 5.f) / 8.f;
      spawnParticle(PK_DUST, x, y, cosf(ang) * spd, sinf(ang) * spd, 1.f + nextRand() * 0.5f, 1.f);
    }
  }

  // grass1.particle (pollen + two tiny grasshoppers) on grass surface tiles, as placed by MapRepresentation.load.
  // Only emitters inside the screen run; the others cost one comparison and keep nothing alive.
  static constexpr float VIEW_X = 13.5f, VIEW_Y = 8.5f; // half screen in tiles (12.5 x 7.5) plus one tile
  static bool inView(float x, float y, float camX, float camY) { return fabsf(x - camX) < VIEW_X && fabsf(y - camY) < VIEW_Y; }
  void addGrass(float x, float y) { grass.push_back({x, y, 0, {0, 0}, false}); }

  void stepGrass(float dt, float camX, float camY) {
    for (auto& g : grass) {
      if (!inView(g.x, g.y, camX, camY)) { g.seen = false; continue; }
      bool entering = !g.seen;
      if (entering) { g.seen = true; g.hop[0] = 5.f + nextRand() * 5.f; g.hop[1] = 5.f + nextRand() * 5.f; }
      else g.wait -= dt;
      if (entering || g.wait <= 0) { // at most one pollen per emitter, 5..10 s, then about 1 s of pause
        float life = 5.f + nextRand() * 5.f, age = entering ? nextRand() * life : 0;
        float ang = (45.f + nextRand() * 90.f) * 0.0174533f, spd = (3.f + nextRand()) / 8.f;
        float x = g.x + nextRand() - 0.5f;
        spawnParticle(PK_POLLEN, x + cosf(ang) * spd * age, g.y + sinf(ang) * spd * age, cosf(ang) * spd, sinf(ang) * spd, life, 1.f);
        particles[(nextSlot + MAX_PARTICLES - 1) % MAX_PARTICLES].life = age;
        g.wait = life - age + nextRand();
      }
      for (int side = 0; side < 2; side++) {
        g.hop[side] -= dt;
        if (g.hop[side] > 0) continue;
        g.hop[side] = 5.f + nextRand() * 5.f;
        float high = side ? 100.f + nextRand() * 50.f : 30.f + nextRand() * 50.f;
        spawnParticle(PK_HOPPER, g.x + nextRand() - 0.5f, g.y, 20.f + nextRand() * 5.f, high, 1.5f, 1.f);
        particles[(nextSlot + MAX_PARTICLES - 1) % MAX_PARTICLES].phase = (float)side;
      }
    }
  }

  // Piecewise linear timeline, as libGDX particle values use.
  static float curve(float t, const float* at, const float* v, int n) {
    for (int i = 1; i < n; i++) if (t <= at[i]) return v[i - 1] + (v[i] - v[i - 1]) * (t - at[i - 1]) / (at[i] - at[i - 1]);
    return v[n - 1];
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

  // Checkpoint glow opacity pulse (0..1) driven by state machine.
  float checkpointGlowAlpha(CheckpointState st) const {
    if (st == CP_UNACTIVATED) return 0.18f + 0.05f * sinf(time * 1.4f);
    if (st == CP_ACTIVATING) {
      float p = std::min(1.f, cpAnimT / CP_ACTIVATE_DURATION);
      if (p < 0.35f) return 0.20f + (p / 0.35f) * 0.72f;
      return 0.92f - ((p - 0.35f) / 0.65f) * 0.32f;
    }
    return 0.58f + 0.14f * sinf(time * 2.2f);
  }

  // Translucent hero echo opacity: hidden until activation begins, fades in smoothly.
  float checkpointHeroAlpha(CheckpointState st) const {
    if (st == CP_UNACTIVATED) return 0.0f;
    if (st == CP_ACTIVATING) {
      if (cpAnimT < 0.15f) return 0.0f;
      float p = std::min(1.f, (cpAnimT - 0.15f) / (CP_ACTIVATE_DURATION - 0.15f));
      return p * 0.42f;
    }
    return 0.38f + 0.06f * sinf(time * 2.0f);
  }

  static float particleAlpha(const EnvParticle& p) {
    float t = p.life / p.maxLife;
    if (t < 0 || t >= 1) return 0;
    if (p.kind == PK_POLLEN) { // Transparency of the "pollen" emitter
      static const float at[] = {0, 0.226f, 0.644f, 1}, v[] = {0, 0.509f, 0.456f, 0};
      return curve(t, at, v, 4);
    }
    if (p.kind == PK_HOPPER) return 1.f - t;
    if (p.kind == PK_SMOKE) {
      if (t < 0.15f) return (t / 0.15f) * 0.48f;
      return (1.f - (t - 0.15f) / 0.85f) * 0.48f;
    }
    if (p.kind == PK_DUST) {
      if (t < 0.2f) return t / 0.2f;
      if (t < 0.89f) return (0.89f - t) / 0.69f;
      return 0;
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

    // 0. Advance checkpoint activation transition.
    if (cpState == CP_ACTIVATING) {
      cpAnimT += dt;
      if (cpAnimT >= CP_ACTIVATE_DURATION) { cpAnimT = CP_ACTIVATE_DURATION; cpState = CP_ACTIVATED; }
    }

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

    // 3. Pollen and grasshoppers from the grass surface on screen (grass1.particle).
    if (isOutdoor()) stepGrass(dt, camX, camY);
    (void)decos;

    // 4. Soft ambient glow motes rising only from activated/activating checkpoints.
    if (hasCp && cpState != CP_UNACTIVATED && fabsf(cpX - camX) < 24.f && fabsf(cpY - camY) < 16.f) {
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
      if ((p.kind == PK_POLLEN || p.kind == PK_HOPPER) && !inView(p.x, p.y, camX, camY)) { p.active = false; continue; }
      if (p.kind == PK_POLLEN) { // velocity plus a wind that swings between -2 and +2 px/s
        static const float at[] = {0, .084f, .142f, .244f, .342f, .401f, .497f, .597f, .653f, .750f, .852f, .902f, 1};
        static const float wv[] = {0, .191f, .809f, 1, .815f, .169f, 0, .169f, .831f, 1, .826f, .163f, 0};
        float wind = (-2.f + 4.f * curve(p.life / p.maxLife, at, wv, 13)) / 8.f;
        p.x += (p.vx + wind) * dt;
        p.y += p.vy * dt;
      } else if (p.kind == PK_HOPPER) { // vx = top speed (px/s), vy = start angle: it arcs down
        float t = p.life / p.maxLife, low = p.phase > 0.5f ? 270.f : -90.f;
        static const float at[] = {0, 0.329f, 1}, sv[] = {1, 0.469f, 0};
        float ang = (low + (p.vy - low) * (1.f - t)) * 0.0174533f;
        float spd = (10.f + (p.vx - 10.f) * curve(t, at, sv, 3)) / 8.f;
        p.x += cosf(ang) * spd * dt;
        p.y += sinf(ang) * spd * dt;
      } else if (p.kind == PK_SMOKE) {
        float progress = p.life / p.maxLife;
        float wind = 0.5f * progress; // chimneySmoke1 wind grows over life
        p.x += (p.vx + wind) * dt;
        p.y += p.vy * dt;
      } else if (p.kind == PK_DUST) {
        float t = p.life / p.maxLife; // velocity curve 1 -> 0.22 at 34% -> 0
        float k = t < 0.342f ? 1.f - 0.776f * (t / 0.342f) : 0.224f * (1.f - t) / 0.658f;
        p.x += p.vx * k * dt;
        p.y += (p.vy * k - 15.f / 8.f * p.life) * dt;
      } else {
        // PK_CHECKPOINT: slight upward float and gentle drag
        p.vx *= 1.f - std::min(1.f, dt * 1.5f);
        p.x += p.vx * dt;
        p.y += p.vy * dt;
      }
    }
  }
};
