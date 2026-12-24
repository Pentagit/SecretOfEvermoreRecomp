/*
 * 3D maps, motes (docs/renderer/weather.md): rain and its splashes, snow, blown grains, spores, fireflies, bubbles, vapour, sparks, a bolt of lightning.
 * Each has a place in the room, so things stand before and behind it; a few throw light. Fixed numbers of each, nothing is allocated.
 */
#include "soe_maps3d_weather.h"
#include "soe_maps3d_water.h"

#include <math.h>
#include <string.h>

enum { kDrops = 640, kFlakes = 420, kGrains = 260, kSpores = 70, kFlies = 26, kSplashes = 120, kBubbles = 10, kPuffs = 18, kSparks = 72, kJoints = 14,
       kFlyLights = 5, kFlyLight = 0xB0000, kSparkLight = 0xB1000, kBoltLight = 0xB2000, kEnoughLights = 17 };

typedef struct Mote { float x, y, z, vx, vy, vz, age, life, seed; } Mote;
typedef struct Splash { float x, y, z; int age, wet; } Splash;

static Mote s_drop[kDrops], s_flake[kFlakes], s_grain[kGrains], s_spore[kSpores], s_fly[kFlies], s_bubble[kBubbles], s_puff[kPuffs], s_spark[kSparks];
static Splash s_splash[kSplashes];
static int s_splashes, s_room = -1;
static struct { int live, joints; float x[kJoints], y[kJoints], z[kJoints]; } s_bolt;
static struct { int next, live; float x, y, z, to_x, to_y, to_z; } s_arc;
static uint32_t s_seed = 77;

float M3dChance(void) { s_seed = s_seed * 1664525u + 1013904223u; return (float)(s_seed >> 8) / 16777216.0f; }
static float Between(float a, float b) { return a + (b - a) * M3dChance(); }

float M3dLands(const M3dWorld *w, float x, float z)
{
    const float top = fmaxf(M3dWorldTop(w, x, z), M3dWorldAt(w, w->crown, x, z));
    return top > 0 ? top : fminf(0, w->level ? M3dWorldAt(w, w->level, x, z) : 0);
}

/* ---- where they are ---- */

typedef struct View { float x, row, wide, tall; } View;      /* the middle of the picture on the map, half its size */
static View ViewOf(const M3dCamera *c) { return (View){ c->x, c->z, c->half_w / c->scale + 26, c->half_h / c->scale + 30 }; }
static int Inside(const View *v, float x, float row, float more) { return fabsf(x - v->x) < v->wide + more && fabsf(row - v->row) < v->tall + more; }

/* A place on the ground in view. */
static void Ground(const M3dWorld *w, const View *v, float *x, float *y, float *z)
{
    *x = v->x + Between(-1, 1) * v->wide;
    const float row = v->row + Between(-1, 1) * v->tall;
    const int in = *x >= 0 && row >= 0 && (int)*x < w->w && (int)row < w->h;
    *y = in ? w->low[(int)row / kM3dNode * w->nodes_w + (int)*x / kM3dNode] : 0;
    *z = row + *y;
}

static void Splashes(void)
{
    int n = 0;
    for (int i = 0; i < s_splashes; i++) if (++s_splash[i].age < 11) s_splash[n++] = s_splash[i];
    s_splashes = n;
}

/* A drop is let go high above the place it will hit: a roof, a crown, the ground, the water. */
static void Rain(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int want = (int)(kDrops * k->rain);
    for (int i = 0; i < kDrops; i++) {
        Mote *m = &s_drop[i];
        if (m->life <= 0) {
            if (i >= want || M3dChance() > 0.2f) continue;
            float x = v->x + Between(-1, 1) * v->wide, z = v->row + Between(-1, 1.25f) * v->tall;
            const float to = M3dLands(w, x, z), fall = Between(8.5f, 11);
            z += to;                              /* the row it is seen in decides, not the ground's depth */
            const float at = M3dLands(w, x, z);
            m->vy = -fall, m->vx = k->wind * 1.5f, m->life = Between(60, 230) / fall, m->seed = at;
            m->y = at + m->life * fall, m->x = x - m->vx * m->life, m->z = z, m->age = 0;
            continue;
        }
        m->x += m->vx, m->y += m->vy, m->life--;
        if (m->life > 0) continue;
        m->life = 0;
        if (!Inside(v, m->x, m->z - m->seed, 0)) continue;
        const int water = M3dWaterDrop(m->x, m->z - m->seed, Between(0.5f, 1.1f));
        if (s_splashes < kSplashes && !(water && M3dChance() < 0.6f)) s_splash[s_splashes++] = (Splash){ m->x, m->seed, m->z, 0, water };
    }
}

static void Snow(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int want = (int)(kFlakes * k->snow);
    const float t = (float)k->time;
    for (int i = 0; i < kFlakes; i++) {
        Mote *m = &s_flake[i];
        if (m->life <= 0) {
            if (i >= want) continue;
            float gx, gy, gz;
            Ground(w, v, &gx, &gy, &gz);
            const int fresh = m->age == 0;         /* the first ones are on their way already */
            m->x = gx, m->z = gz, m->y = gy + Between(fresh ? 0 : 70, 150), m->vy = -Between(0.45f, 1.05f), m->seed = Between(0, 6.28f), m->life = 1, m->age = 1;
            continue;
        }
        m->x += k->wind * 0.55f + 0.35f * sinf(t * 0.03f + m->seed), m->z += 0.22f * sinf(t * 0.021f + m->seed * 2), m->y += m->vy;
        if (m->x > v->x + v->wide + 20) m->x -= 2 * v->wide + 30;
        if (m->y < M3dLands(w, m->x, m->z) || !Inside(v, m->x, m->z - m->y, 60)) m->life = 0;
    }
}

static void Grains(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int want = (int)(kGrains * fmaxf(0, k->sand * 1.15f - 0.08f));
    for (int i = 0; i < kGrains; i++) {
        Mote *m = &s_grain[i];
        if (m->life <= 0) {
            if (i >= want) continue;
            Ground(w, v, &m->x, &m->y, &m->z);
            m->seed = M3dChance(), m->y += 1 + 46 * m->seed * m->seed, m->vx = k->wind * Between(0.7f, 1.35f) * (0.75f + 0.5f * m->seed), m->vz = Between(-0.25f, 0.35f);
            m->life = Between(16, 60), m->age = 0;
            continue;
        }
        m->x += m->vx, m->z += m->vz, m->y += 0.35f * sinf((m->age + 40 * m->seed) * 0.22f), m->age++, m->life--;
        if (m->y < M3dLands(w, m->x, m->z)) m->life = 0;
    }
}

/* What hangs in still air: pollen between the leaves, spores over the bog, dust of light over the machines. */
static void Spores(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int leaves = (k->place == kPlaceJungle || k->place == kPlaceVillage) && k->wish.beams && k->cover < 0.5f && k->night < 0.5f;
    const int bog = (k->place == kPlaceBog && k->wish.bog) || (k->place == kPlaceSwamp && k->wish.swamp), dome = (k->place == kPlaceDome || k->place == kPlaceStation) && k->wish.machines;
    const int want = leaves ? 34 : bog ? 40 : dome ? (k->place == kPlaceDome ? 60 : 26) : 0;
    const float t = (float)k->time, up = k->place == kPlaceStation ? 0.22f : 0.03f;
    for (int i = 0; i < kSpores; i++) {
        Mote *m = &s_spore[i];
        if (m->life <= 0) {
            if (i >= want) continue;
            Ground(w, v, &m->x, &m->y, &m->z);
            m->y += Between(3, 60), m->seed = Between(0, 6.28f), m->life = Between(240, 700), m->age = 0;
            continue;
        }
        m->x += 0.10f * sinf(t * 0.013f + m->seed) + 0.12f * k->wind, m->z += 0.07f * sinf(t * 0.017f + 2 * m->seed), m->y += up * (0.6f + 0.6f * sinf(t * 0.02f + 3 * m->seed));
        m->age++, m->life--;
        if (!Inside(v, m->x, m->z - m->y, 20)) m->life = 0;
    }
}

/* Where fireflies are at home, and how many: many at night, a few where it is always dim. */
static int FliesWanted(const M3dSky *k)
{
    if (!k->wish.fireflies || k->rain > 0.3f || k->snow > 0.1f) return 0;
    switch (k->place) {
    case kPlaceSwamp: return 14 + (int)(12 * k->night);
    case kPlaceForest: return 12 + (int)(8 * k->night);
    case kPlaceBog: return 6 + (int)(6 * k->night);
    case kPlaceJungle: return k->night > 0.2f ? 22 : 0;
    case kPlaceVillage: return k->night > 0.2f ? 14 : 0;
    case kPlaceTown: case kPlaceCoast: return k->night > 0.5f ? 9 : 0;
    default: return 0;
    }
}

static const float kFlyGlow[3] = { 214, 255, 96 };

static float Blink(const Mote *m) { const float s = sinf(m->age * 0.035f + m->seed * 9); return M3dClamp(s * 1.6f + 0.25f, 0, 1) * M3dClamp(m->age / 60, 0, 1) * M3dClamp(m->life / 60, 0, 1); }

static void Flies(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int want = FliesWanted(k);
    const M3dLight *all;
    int lights = 0, room = M3dLights(&all) < kEnoughLights;
    for (int i = 0; i < kFlies; i++) {
        Mote *m = &s_fly[i];
        if (m->life <= 0) {
            if (i >= want) continue;
            Ground(w, v, &m->x, &m->y, &m->z);
            m->y = M3dLands(w, m->x, m->z) + Between(6, 22), m->seed = Between(0, 6.28f), m->life = Between(400, 1200), m->age = m->vx = m->vy = m->vz = 0;
            continue;
        }
        const float ground = M3dLands(w, m->x, m->z);
        m->vx = (m->vx + Between(-0.05f, 0.05f)) * 0.965f, m->vz = (m->vz + Between(-0.04f, 0.04f)) * 0.965f;
        m->vy = (m->vy + Between(-0.03f, 0.03f) + (ground + 15 - m->y) * 0.0009f) * 0.95f;
        m->x += m->vx, m->y = fmaxf(ground + 2, m->y + m->vy), m->z += m->vz, m->age++, m->life--;
        if (!Inside(v, m->x, m->z - m->y, 40)) { m->life = 0; continue; }
        const float on = Blink(m) * (k->night > 0.5f ? 1 : 0.7f);
        if (on > 0.05f && room && lights < kFlyLights && ++lights) M3dLightSeen(kFlyLight + i, kLightAura, m->x, m->y, m->z, 0.55f * on, 0.72f * on, 0.18f * on, 46);
    }
}

/* Gas that comes up through the swamp and the tar: a dome that swells and bursts into a ring. */
static void Bubbles(const M3dSky *k, const M3dWorld *w, const View *v)
{
    const int want = k->place == kPlaceSwamp && k->wish.swamp ? 6 : k->place == kPlaceBog && k->wish.bog ? kBubbles : 0;
    for (int i = 0; i < kBubbles; i++) {
        Mote *m = &s_bubble[i];
        if (m->life <= 0) {
            float x, y, z, across, down;
            if (i >= want || M3dChance() > 0.02f) continue;
            Ground(w, v, &x, &y, &z);
            if (!M3dWaterSlope(x, z - y, &across, &down)) continue;
            *m = (Mote){ .x = x, .y = y, .z = z, .life = Between(50, 110), .seed = Between(1.6f, k->place == kPlaceBog ? 5 : 3) };
            continue;
        }
        m->age++;
        if (--m->life <= 0) (void)M3dWaterDrop(m->x, m->z - m->y, 1.5f), m->life = 0;
    }
}

/* Cold vapour out of the floor of the machines. */
static void Vapour(const M3dSky *k, const M3dWorld *w, const View *v)
{
    static float x, y, z;
    static int blows;
    if (k->place != kPlaceStation || !k->wish.machines) blows = -400;
    else if (blows < -260 && M3dChance() < 0.01f) {
        Ground(w, v, &x, &y, &z);
        const int row = (int)(z - y), node = x >= 0 && row >= 0 && (int)x < w->w && row < w->h ? row / kM3dNode * w->nodes_w + (int)x / kM3dNode : -1;
        if (node >= 0 && w->walk[node] && !w->cover[node]) blows = 110;
    }
    blows--;
    for (int i = 0; i < kPuffs; i++) {
        Mote *m = &s_puff[i];
        if (m->life > 0) { m->x += m->vx, m->y += m->vy, m->z += m->vz, m->vy *= 0.975f, m->vx = m->vx * 0.98f + 0.002f, m->age++, m->life--; continue; }
        if (blows > 0 && M3dChance() < 0.10f) *m = (Mote){ .x = x + Between(-2, 2), .y = y + 1, .z = z, .vx = Between(-0.12f, 0.12f), .vy = Between(0.7f, 1.1f), .life = 75, .seed = Between(0.7f, 1.2f) };
    }
}

/* A fault in the machines: an arc between two places, sparks that fall and jump, and their light. */
static void Sparks(const M3dSky *k, const M3dWorld *w, const View *v)
{
    if (k->place != kPlaceStation || !k->wish.machines) s_arc.live = 0;
    else if (s_arc.live > 0) s_arc.live--;
    else if (--s_arc.next <= 0) {
        float x, y, z;
        Ground(w, v, &x, &y, &z);
        const int row = (int)(z - y), node = x >= 8 && row >= 8 && (int)x < w->w - 8 && row < w->h - 8 ? row / kM3dNode * w->nodes_w + (int)x / kM3dNode : -1;
        const int on = node >= 0 && !w->walk[node] && w->ground[node] != kM3dVoid && y > w->level[node] - 8 && Inside(v, x, z - y, -40);
        s_arc.next = on ? (int)Between(150, 420) : 4;
        if (on) {
            s_arc.live = 13, s_arc.x = x, s_arc.y = y + 6, s_arc.z = z + 3, s_arc.to_x = x + Between(-26, 26), s_arc.to_y = y + Between(8, 26), s_arc.to_z = z + 3;
            for (int i = 0, n = 0; i < kSparks && n < 20; i++) if (s_spark[i].life <= 0 && ++n)
                s_spark[i] = (Mote){ .x = x, .y = y + 6, .z = z + 3, .vx = Between(-1.5f, 1.5f), .vy = Between(0.2f, 2.3f), .vz = Between(0, 1.3f), .life = Between(24, 62) };
        }
    }
    if (s_arc.live > 0) { const float on = (float)s_arc.live / 13 * Between(0.5f, 1); M3dLightSeen(kSparkLight, kLightEffect, s_arc.x, s_arc.y + 4, s_arc.z + 6, 0.7f * on, 1.1f * on, 1.6f * on, 110); }
    for (int i = 0; i < kSparks; i++) {
        Mote *m = &s_spark[i];
        if (m->life <= 0) continue;
        m->vy -= 0.13f, m->x += m->vx, m->y += m->vy, m->z += m->vz, m->life--, m->age++;
        const float ground = w->level ? M3dWorldAt(w, w->level, m->x, m->z) : 0;
        if (m->y < ground) m->y = ground, m->vy = -m->vy * 0.42f, m->vx *= 0.7f, m->vz *= 0.7f;
    }
}

/* A strike one sees: it comes down on the highest of some places. */
static void Bolt(const M3dSky *k, const M3dWorld *w, const View *v)
{
    static float was;
    const int struck = k->open && k->wish.thunder == kThunderFull && k->flash > was + 0.25f && k->flash > 0.58f && s_bolt.live <= 0;
    was = k->flash;
    if (struck) {
        float best = -1e6f, x = 0, y = 0, z = 0;
        for (int i = 0; i < 24; i++) {
            float gx, gy, gz;
            Ground(w, v, &gx, &gy, &gz);
            const float top = M3dLands(w, gx, gz), row = gz - top;
            if (!Inside(v, gx, row, -34) || row > v->row + 10 || top < best) continue;
            best = top, x = gx, y = top, z = gz;
        }
        if (best > -1e5f) {
            s_bolt.live = 12, s_bolt.joints = kJoints;
            for (int i = 0; i < kJoints; i++) {
                const float up = (float)i / (kJoints - 1), off = i ? 26 * up : 0;
                s_bolt.x[i] = x + Between(-1, 1) * (4 + 8 * up) * (i ? 1 : 0) + k->flash_x * off, s_bolt.y[i] = y + 250 * up, s_bolt.z[i] = z;
            }
        }
    }
    if (s_bolt.live > 0) {
        const float on = (float)s_bolt.live-- / 12;
        M3dLightSeen(kBoltLight, kLightEffect, s_bolt.x[0], s_bolt.y[0] + 14, s_bolt.z[0] + 6, 1.5f * on, 1.8f * on, 2.3f * on, 190);
    }
}

void M3dMotesStep(const M3dSky *k, const M3dWorld *w, const M3dCamera *c)
{
    const View v = ViewOf(c);
    if (s_room != k->room) {
        memset(s_drop, 0, sizeof s_drop), memset(s_flake, 0, sizeof s_flake), memset(s_grain, 0, sizeof s_grain), memset(s_spore, 0, sizeof s_spore), memset(s_fly, 0, sizeof s_fly);
        memset(s_bubble, 0, sizeof s_bubble), memset(s_puff, 0, sizeof s_puff), memset(s_spark, 0, sizeof s_spark);
        s_splashes = s_bolt.live = s_arc.live = 0, s_arc.next = 120, s_room = k->room;
    }
    if (!k->busy || !w->low || !w->level) return;
    Splashes();
    Rain(k, w, &v), Snow(k, w, &v), Grains(k, w, &v), Spores(k, w, &v), Flies(k, w, &v), Bubbles(k, w, &v), Vapour(k, w, &v), Sparks(k, w, &v), Bolt(k, w, &v);
}

/* ---- the drawing ---- */

static uint32_t Mixed(uint32_t was, const float rgb[3], float part)
{
    uint32_t out = 0xFF000000u;
    for (int c = 0; c < 3; c++) { const float a = (float)(was >> (16 - 8 * c) & 255); out |= (uint32_t)M3dClamp(a + (rgb[c] - a) * part, 0, 255) << (16 - 8 * c); }
    return out;
}

void M3dDab(const M3dCanvas *v, int x, int y, float d, const float rgb[3], float part)
{
    if (x < 0 || y < 0 || x >= v->w || y >= v->h) return;
    const size_t o = (size_t)y * (size_t)v->w + (size_t)x;
    if (v->depth[o] >= d - 2) v->px[o] = Mixed(v->px[o], rgb, part);
}

/* A round soft spot: 1 mixes, 0 adds. */
static void Spot(const M3dCanvas *v, float x, float y, float z, float radius, const float rgb[3], float much, int mix)
{
    float sx, sy, d;
    M3dProject(v->c, x, y, z, &sx, &sy, &d);
    const float r = fmaxf(0.7f, radius * (float)v->n), r2 = 1 / (r * r);
    for (int py = (int)fmaxf(0, sy - r); py <= sy + r && py < v->h; py++)
        for (int px = (int)fmaxf(0, sx - r); px <= sx + r && px < v->w; px++) {
            const float dx = (float)px + 0.5f - sx, dy = (float)py + 0.5f - sy, in = 1 - (dx * dx + dy * dy) * r2;
            const size_t o = (size_t)py * (size_t)v->w + (size_t)px;
            if (in <= 0 || v->depth[o] < d - 4) continue;
            const float k = in * in * much;
            if (mix) { v->px[o] = Mixed(v->px[o], rgb, k); continue; }
            uint32_t out = 0xFF000000u;
            for (int c = 0; c < 3; c++) out |= (uint32_t)fminf(255, (float)(v->px[o] >> (16 - 8 * c) & 255) + rgb[c] * k) << (16 - 8 * c);
            v->px[o] = out;
        }
}
void M3dGlow(const M3dCanvas *v, float x, float y, float z, float radius, const float rgb[3], float much) { Spot(v, x, y, z, radius, rgb, much, 0); }
void M3dPuff(const M3dCanvas *v, float x, float y, float z, float radius, const float rgb[3], float part) { Spot(v, x, y, z, radius, rgb, part, 1); }

/* From one place in the room to another. thick: dots of the window. The end is stronger than the start. */
static void Line(const M3dCanvas *v, const float a[3], const float b[3], const float rgb[3], float part, int thick)
{
    float ax, ay, ad, bx, by, bd;
    M3dProject(v->c, a[0], a[1], a[2], &ax, &ay, &ad);
    M3dProject(v->c, b[0], b[1], b[2], &bx, &by, &bd);
    const int n = (int)fmaxf(fabsf(bx - ax), fabsf(by - ay)) + 1;
    if (n > 2000) return;
    for (int i = 0; i <= n; i++) {
        const float t = (float)i / (float)n;
        for (int k = 0; k < thick; k++) M3dDab(v, (int)(ax + (bx - ax) * t) + k, (int)(ay + (by - ay) * t), ad + (bd - ad) * t, rgb, part * (0.35f + 0.65f * t));
    }
}

void M3dMotesDraw(const M3dCanvas *v)
{
    const M3dSky *k = v->sky;
    const float fade = k->fade, sky = fminf(1.15f, 0.25f + 0.75f * k->level[1]) * fade;
    if (!k->busy) return;
    const float rain[3] = { 176 * sky, 196 * sky, 222 * sky }, snow[3] = { 236 * sky, 242 * sky, 252 * sky }, sand[3] = { 226 * sky, 190 * sky, 132 * sky };
    for (int i = 0; i < s_splashes; i++) {
        /* A ring that widens on the ground, and two drops that jump. */
        const Splash *s = &s_splash[i];
        const float t = (float)s->age / 11, r = 0.8f + (s->wet ? 4.5f : 2.6f) * t;
        for (int a = 0; a < 14; a++) {
            const float way = (float)a * 0.4488f;
            float sx, sy, d;
            M3dProject(v->c, s->x + r * cosf(way), s->y, s->z + r * 0.7f * sinf(way), &sx, &sy, &d);
            M3dDab(v, (int)sx, (int)sy, d - 3, rain, 0.42f * (1 - t));
        }
        for (int a = -1; a <= 1 && !s->wet; a += 2) {
            float sx, sy, d;
            M3dProject(v->c, s->x + (float)a * 2.4f * t, s->y + 11 * t * (1 - t), s->z + 1, &sx, &sy, &d);
            for (int q = 0; q < (v->n > 1 ? 4 : 1); q++) M3dDab(v, (int)sx + (q & 1), (int)sy + (q >> 1), d - 3, rain, 0.6f * (1 - t));
        }
    }
    for (int i = 0; i < kDrops; i++) {
        const Mote *m = &s_drop[i];
        if (m->life <= 0) continue;
        const float a[3] = { m->x - m->vx * 1.5f, m->y - m->vy * 1.5f, m->z }, b[3] = { m->x, m->y, m->z };
        Line(v, a, b, rain, i & 3 ? 0.34f : 0.55f, i & 7 || v->n < 3 ? 1 : 2);
    }
    for (int i = 0; i < kFlakes; i++) {
        const Mote *m = &s_flake[i];
        if (m->life > 0) M3dPuff(v, m->x, m->y, m->z, 0.55f + 0.20f * sinf(m->seed * 5) + 0.3f * M3dClamp(m->y / 90, 0, 1), snow, 0.95f);
    }
    for (int i = 0; i < kGrains; i++) {
        const Mote *m = &s_grain[i];
        if (m->life <= 0) continue;
        const float a[3] = { m->x - m->vx * 1.6f, m->y, m->z - m->vz }, b[3] = { m->x, m->y, m->z };
        Line(v, a, b, sand, 0.42f * M3dClamp(m->life / 12, 0, 1), 1);
    }
    for (int i = 0; i < kSpores; i++) {
        static const float kLeaf[3] = { 250, 236, 150 }, kBog[3] = { 176, 190, 110 }, kCold[3] = { 90, 210, 255 }, kDome[3] = { 150, 255, 190 };
        const Mote *m = &s_spore[i];
        if (m->life <= 0) continue;
        const float on = M3dClamp(m->age / 60, 0, 1) * M3dClamp(m->life / 60, 0, 1) * fade * (0.55f + 0.45f * sinf((float)k->time * 0.03f + m->seed * 7));
        const float *rgb = k->place == kPlaceDome ? kDome : k->place == kPlaceStation ? kCold : k->place == kPlaceSwamp || k->place == kPlaceBog ? kBog : kLeaf;
        M3dGlow(v, m->x, m->y, m->z, 0.9f, rgb, 0.75f * on * (k->place == kPlaceStation || k->place == kPlaceDome ? 1 : sky));
    }
    for (int i = 0; i < kFlies; i++) {
        static const float kCore[3] = { 250, 255, 190 };
        const Mote *m = &s_fly[i];
        const float on = m->life > 0 ? Blink(m) * fade : 0;
        if (on <= 0.02f) continue;
        M3dGlow(v, m->x, m->y, m->z, 6.5f, kFlyGlow, 0.34f * on), M3dGlow(v, m->x, m->y, m->z, 2.2f, kFlyGlow, 0.8f * on), M3dPuff(v, m->x, m->y, m->z, 0.8f, kCore, on);
    }
    for (int i = 0; i < kBubbles; i++) {
        const Mote *m = &s_bubble[i];
        if (m->life <= 0 || m->age < 2) continue;
        const float r = m->seed * M3dSmoothstep(m->age / 40), body[3] = { (k->place == kPlaceBog ? 34 : 70) * sky, (k->place == kPlaceBog ? 32 : 110) * sky, (k->place == kPlaceBog ? 36 : 66) * sky }, shine[3] = { 235 * sky, 240 * sky, 235 * sky };
        M3dPuff(v, m->x, m->y + r * 0.4f, m->z + 1, r, body, 0.75f), M3dPuff(v, m->x - r * 0.3f, m->y + r * 0.8f, m->z + 2, fmaxf(0.45f, r * 0.28f), shine, 0.8f);
    }
    for (int i = 0; i < kPuffs; i++) {
        const Mote *m = &s_puff[i];
        const float rgb[3] = { 150 * fade, 184 * fade, 216 * fade };
        if (m->life > 0) M3dPuff(v, m->x, m->y, m->z, (2 + m->age * 0.16f) * m->seed, rgb, 0.30f * M3dClamp(m->life / 50, 0, 1));
    }
    for (int i = 0; i < kSparks; i++) {
        const Mote *m = &s_spark[i];
        if (m->life <= 0) continue;
        const float hot = M3dClamp(m->life / 34, 0, 1), rgb[3] = { 255 * fade, (150 + 100 * hot) * fade, (70 + 185 * hot) * fade };
        const float a[3] = { m->x - m->vx, m->y - m->vy, m->z - m->vz }, b[3] = { m->x, m->y, m->z };
        Line(v, a, b, rgb, 0.25f + 0.75f * hot, v->n > 1 ? 2 : 1);
    }
    if (s_arc.live > 5) {
        const float rgb[3] = { 190 * fade, 235 * fade, 255 * fade };
        float a[3] = { s_arc.x, s_arc.y, s_arc.z };
        for (int i = 1; i <= 6; i++) {
            const float t = (float)i / 6, off = i < 6 ? 5 : 0, b[3] = { s_arc.x + (s_arc.to_x - s_arc.x) * t + Between(-off, off), s_arc.y + (s_arc.to_y - s_arc.y) * t + Between(-off, off), s_arc.z };
            Line(v, a, b, rgb, 0.95f, v->n > 1 ? 2 : 1);
            memcpy(a, b, sizeof a);
        }
        M3dGlow(v, s_arc.x, s_arc.y, s_arc.z, 14, rgb, 0.4f);
    }
    if (s_bolt.live > 4) {
        const float on = (float)(s_bolt.live - 4) / 8 * fade, rgb[3] = { 235, 245, 255 }, halo[3] = { 110, 150, 255 };
        for (int i = 0; i + 1 < s_bolt.joints; i++) {
            const float a[3] = { s_bolt.x[i + 1], s_bolt.y[i + 1], s_bolt.z[i + 1] }, b[3] = { s_bolt.x[i], s_bolt.y[i], s_bolt.z[i] };
            for (int q = 0; q < 5; q++) M3dGlow(v, a[0] + (b[0] - a[0]) * (float)q / 5, a[1] + (b[1] - a[1]) * (float)q / 5, a[2], 7, halo, 0.22f * on);
            Line(v, a, b, rgb, on, v->n > 1 ? 3 : 1);
        }
    }
}
