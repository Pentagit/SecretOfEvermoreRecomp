/*
 * 3D maps, smoke (docs/renderer/smoke.md): each fire has a small upright pane of air in which smoke flows. Per frame: hot smoke is put in at
 * the bottom, heat drives it up, the flow carries itself and the smoke along, its small whirls are kept alive, and a few rounds of
 * pressure keep the air from piling up. A pane is 48 x 96 game pixels.
 */
#include "soe_maps3d_smoke.h"

#include <math.h>
#include <string.h>

#include "soe_maps3d_light.h"
#include "soe_maps3d_props.h"

enum { kW = 48, kH = 96, kPlumes = 10, kMaxFires = 40, kRounds = 10 };
#define AT(x, y) ((y) * kW + (x))

typedef struct Plume {
    int id, age;                 /* id 0: free */
    float x, z, ground, wide, strength;
    int burns;
    float u[kW * kH], v[kW * kH], smoke[kW * kH], heat[kW * kH];      /* v: upwards; row 0 is the bottom */
} Plume;

static Plume s_plume[kPlumes];
static int s_room = -1;
static unsigned s_time;
typedef struct Step { const M3dStir *stir; int stirs; } Step;

static uint32_t Mix(uint32_t h) { h = (h ^ h >> 13) * 1274126177u; return h ^ h >> 16; }
/* Smooth noise along the time, -1 to 1. */
static float Wander(float t, uint32_t seed)
{
    const float f = floorf(t), k = t - f, s = k * k * (3 - 2 * k);
    const float a = (float)(Mix((uint32_t)(int)f * 374761393u + seed * 668265263u) & 0xFFFF), b = (float)(Mix((uint32_t)((int)f + 1) * 374761393u + seed * 668265263u) & 0xFFFF);
    return (a + (b - a) * s) / 32767.5f - 1;
}

/* The field at a place between four cells; nothing beyond the edges. */
static float Look(const float *f, float x, float y)
{
    x = M3dClamp(x, 0, kW - 1.001f), y = M3dClamp(y, 0, kH - 1.001f);
    const int ix = (int)x, iy = (int)y, i = AT(ix, iy);
    const float a = x - (float)ix, b = y - (float)iy;
    return (f[i] * (1 - a) + f[i + 1] * a) * (1 - b) + (f[i + kW] * (1 - a) + f[i + kW + 1] * a) * b;
}

static void Flow(Plume *p, const Step *s)
{
    float a[kW * kH], b[kW * kH], c[kW * kH], d[kW * kH];
    const float t = (float)s_time, seed = (float)(p->id & 0xFF);
    /* The embers breathe: where smoke comes from and how much of it wanders. */
    const float middle = kW / 2.0f + 0.35f * p->wide * Wander(t / 45 + seed, 1), much = p->strength * (0.75f + 0.45f * Wander(t / 22 + seed, 2));
    for (int y = 1; y < 6; y++)
        for (int x = 1; x < kW - 1; x++) {
            const float r = ((float)x - middle) / p->wide, in = 1 - r * r;
            if (in <= 0) continue;
            const float grain = 0.6f + 0.4f * Wander(t / 14 + seed, (uint32_t)(3 + x / 4));
            p->smoke[AT(x, y)] += 0.085f * much * in * grain, p->heat[AT(x, y)] += 0.075f * in * grain;
        }
    const float wind = 0.10f + 0.16f * Wander(t / 260, 40) + 0.08f * Wander(t / 70 + seed, 41);
    /* Whirls: how much the flow turns here, and a push round where it turns most. */
    memset(a, 0, sizeof a);
    for (int y = 1; y < kH - 1; y++) for (int x = 1; x < kW - 1; x++) { const int i = AT(x, y); a[i] = (p->v[i + 1] - p->v[i - 1] - p->u[i + kW] + p->u[i - kW]) / 2; }
    for (int y = 2; y < kH - 2; y++)
        for (int x = 2; x < kW - 2; x++) {
            const int i = AT(x, y);
            const float gx = (fabsf(a[i + 1]) - fabsf(a[i - 1])) / 2, gy = (fabsf(a[i + kW]) - fabsf(a[i - kW])) / 2, len = 1 / (sqrtf(gx * gx + gy * gy) + 1e-4f);
            p->u[i] += 0.22f * gy * len * a[i] + (wind * (0.2f + (float)y / kH) - p->u[i]) * 0.012f;
            p->v[i] += -0.22f * gx * len * a[i] + 0.055f * fminf(p->heat[i], 1.5f) - 0.004f * p->smoke[i];
        }
    /* Whoever walks through takes some of it along. */
    for (int k = 0; k < s->stirs; k++) {
        const float at = s->stir[k].x - p->x + kW / 2.0f;
        if (at < -8 || at > kW + 8 || fabsf(s->stir[k].z - p->z) > 14 || fabsf(s->stir[k].vx) < 0.05f) continue;
        for (int y = 1; y < 34; y++) for (int x = 1; x < kW - 1; x++) { const float r = ((float)x - at) / 9; if (r * r < 1) p->u[AT(x, y)] += (s->stir[k].vx * 0.8f - p->u[AT(x, y)]) * 0.35f * (1 - r * r); }
    }
    /* Pressure. */
    memset(b, 0, sizeof b), memset(c, 0, sizeof c);
    for (int y = 1; y < kH - 1; y++) for (int x = 1; x < kW - 1; x++) { const int i = AT(x, y); b[i] = (p->u[i + 1] - p->u[i - 1] + p->v[i + kW] - p->v[i - kW]) / 2; }
    for (int n = 0; n < kRounds; n++)
        for (int y = 1; y < kH - 1; y++) for (int x = 1; x < kW - 1; x++) { const int i = AT(x, y); c[i] = (c[i - 1] + c[i + 1] + c[i - kW] + c[i + kW] - b[i]) / 4; }
    for (int y = 1; y < kH - 1; y++) for (int x = 1; x < kW - 1; x++) { const int i = AT(x, y); p->u[i] -= (c[i + 1] - c[i - 1]) / 2, p->v[i] -= (c[i + kW] - c[i - kW]) / 2; }
    /* Everything moves on with the flow, thins out and cools down. */
    for (int y = 0; y < kH; y++)
        for (int x = 0; x < kW; x++) {
            const int i = AT(x, y);
            const float fx = (float)x - p->u[i], fy = (float)y - p->v[i], edge = fminf(1, fminf((float)fmin(x, kW - 1 - x), (float)(kH - 1 - y)) / 5);
            a[i] = Look(p->u, fx, fy) * 0.995f, b[i] = Look(p->v, fx, fy) * 0.992f;
            c[i] = Look(p->smoke, fx, fy) * 0.990f * (0.9f + 0.1f * edge), d[i] = Look(p->heat, fx, fy) * 0.968f;
        }
    memcpy(p->u, a, sizeof a), memcpy(p->v, b, sizeof b), memcpy(p->smoke, c, sizeof c), memcpy(p->heat, d, sizeof d);
    for (int x = 0; x < kW; x++) p->v[x] = fmaxf(0, p->v[x]);
    p->age++;
}

static void FlowBand(int band, int bands, void *data)
{
    for (int i = band; i < kPlumes; i += bands) if (s_plume[i].id) Flow(&s_plume[i], data);
}

/* The fire pits and hearths, then every other warm flame: a torch smokes too, a thin thread of it. A candle is too small. */
static int Fires(M3dHearth *out)
{
    const M3dHearth *h;
    const M3dLight *l;
    int n = 0, pits;
    for (int i = 0, all = M3dHearths(&h); i < all && n < kMaxFires; i++) out[n++] = h[i];
    pits = n;
    for (int i = 0, all = M3dLights(&l); i < all && n < kMaxFires; i++) {
        if (l[i].kind != kLightFlame || l[i].age < 20 || l[i].r < 0.5f || l[i].r < 1.6f * l[i].b) continue;
        const float ground = l[i].y + 5, row = l[i].z - ground;
        int known = 0;
        for (int k = 0; k < pits; k++) known |= fabsf(h[k].x - l[i].x) < 40 && fabsf(h[k].row + h[k].ground - l[i].z) < 44;
        if (!known) out[n++] = (M3dHearth){ l[i].id, l[i].x, row, ground, 2.6f, 0.40f, 1 };
    }
    return n;
}

void M3dSmokeStep(int room, const M3dCamera *c, const M3dStir *stir, int stirs)
{
    static M3dHearth h[kMaxFires];
    const int n = Fires(h);
    if (room != s_room) memset(s_plume, 0, sizeof s_plume), s_room = room;
    s_time++;
    /* A plume whose fire is far off the screen is forgotten; one that comes near starts anew, small. */
    const float reach = c->half_w / c->scale + 60, below = c->half_h / c->scale + 110;
    for (int i = 0; i < kPlumes; i++) {
        int kept = 0;
        for (int k = 0; k < n; k++) if (h[k].id == s_plume[i].id && fabsf(h[k].x - c->x) < reach && fabsf(h[k].row - c->z) < below)
            kept = 1, s_plume[i].ground = h[k].ground, s_plume[i].z = h[k].row + h[k].ground;
        if (!kept) s_plume[i].id = 0;
    }
    for (int k = 0; k < n; k++) {
        int slot = -1, known = fabsf(h[k].x - c->x) >= reach || fabsf(h[k].row - c->z) >= below;
        for (int i = 0; i < kPlumes; i++) { known |= s_plume[i].id == h[k].id; if (!s_plume[i].id) slot = i; }
        if (known || slot < 0) continue;
        memset(&s_plume[slot], 0, sizeof *s_plume);
        s_plume[slot].id = h[k].id, s_plume[slot].x = h[k].x, s_plume[slot].z = h[k].row + h[k].ground, s_plume[slot].ground = h[k].ground;
        s_plume[slot].wide = h[k].wide, s_plume[slot].strength = h[k].strength, s_plume[slot].burns = h[k].burns;
    }
    Step s = { stir, stirs };
    M3dParallel(FlowBand, &s);
}

/* The light on a plume at a height: grey, and the colours of the fires around. */
static void LightOn(const Plume *p, float up, float bright, float power, float out[3])
{
    const M3dLight *l;
    const int n = M3dLights(&l);
    const float y = p->ground + up;
    out[0] = out[1] = out[2] = bright;
    for (int i = 0; i < n; i++) {
        if (l[i].kind == kLightWindow || l[i].kind == kLightWell) continue;
        const float dx = l[i].x - p->x, dy = l[i].y - y, dz = l[i].z - p->z, d = sqrtf(dx * dx + dy * dy + dz * dz), near = 1 - d / l[i].radius;
        if (near <= 0) continue;
        const float k = power * near * near * 0.9f;
        out[0] += k * l[i].r, out[1] += k * l[i].g, out[2] += k * l[i].b;
    }
}

typedef struct Drawing { uint32_t *px; const float *depth; int w, h, n; const M3dCamera *c; float bright, power; } Drawing;

static void DrawBand(int band, int bands, void *data)
{
    const Drawing *j = data;
    const M3dCamera *c = j->c;
    const int n = j->n, gw = j->w / n, gh = j->h / n;
    for (int y = gh * band / bands; y < gh * (band + 1) / bands; y++)
        for (int i = 0; i < kPlumes; i++) {
            const Plume *p = &s_plume[i];
            if (!p->id) continue;
            /* Which height of the upright pane this row of the picture shows: M3dProject backwards for a known z. */
            const float k = ((float)(y * n) + (float)n / 2 - c->half_h) / c->scale, full = c->distance;
            const float h = full > 0 ? (full * (p->z - c->z) - k * (full - p->z + 2 * c->level + c->z)) / (full - k) : p->z - c->z - k;
            const float up = h - p->ground, toward = h + p->z - 2 * c->level - c->z, d = (full > 0 ? full : 4096) - toward;
            if (up < 0 || up >= kH - 1 || d < 1) continue;
            const float s = c->scale * (full > 0 ? full / d : 1), left = c->half_w + s * (p->x - kW / 2.0f - c->x);
            float light[3];
            LightOn(p, up, j->bright, j->power, light);
            const int x0 = (int)fmaxf(0, left / (float)n), x1 = (int)fminf((float)gw, (left + s * kW) / (float)n + 1);
            for (int x = x0; x < x1; x++) {
                const float at = ((float)(x * n) + (float)n / 2 - left) / s;
                if (at < 0 || at >= kW - 1) continue;
                const float much = Look(p->smoke, at, up);
                if (much < 0.012f) continue;
                /* Thick smoke shades itself a little. */
                const float a = 0.72f * (1 - expf(-2.6f * much)), body = 235 * (1 - 0.25f * a);
                const uint32_t part = (uint32_t)(a * 256), r = (uint32_t)M3dClamp(body * light[0], 0, 255), g = (uint32_t)M3dClamp(body * light[1], 0, 255), b = (uint32_t)M3dClamp(body * 0.98f * light[2], 0, 255);
                for (int v = y * n; v < y * n + n; v++)
                    for (int o = v * j->w + x * n; o < v * j->w + x * n + n; o++) {
                        if (j->depth[o] < d - 2) continue;
                        const uint32_t was = j->px[o];
                        j->px[o] = 0xFF000000u | ((was >> 16 & 255) * (256 - part) + r * part) >> 8 << 16 | ((was >> 8 & 255) * (256 - part) + g * part) >> 8 << 8 | ((was & 255) * (256 - part) + b * part) >> 8;
                    }
            }
        }
}

void M3dSmokeDraw(uint32_t *px, const float *depth, int w, int h, int scale, const M3dCamera *c, float bright, float power)
{
    int any = 0;
    for (int i = 0; i < kPlumes; i++) any |= s_plume[i].id;
    Drawing d = { px, depth, w, h, scale, c, bright, power };
    if (any) M3dParallel(DrawBand, &d);
}
