/*
 * 3D maps, light (docs/renderer/light.md): the lights of a frame and the ray tracing.
 *
 * One sample per game pixel: its place in the room comes back from the picture's depth, its surface direction from its
 * neighbours. From there a ray goes to the sun and to every light in reach, over the heights of the room (M3dWorld.top) and
 * through the characters' silhouettes. How narrowly a ray clears an edge makes the shadow's edge soft.
 */
#include "soe_maps3d_light.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define kStep 4.0f               /* map pixels between two looks at the heights */
#define kSofter 7.0f             /* a larger number makes a harder shadow edge */

/* ---- the frame's lights ----------------------------------------------------------------------- */

static M3dLight s_light[kM3dMaxLights];
static int s_lights, s_room = -1;

void M3dLightsBegin(int room)
{
    if (room != s_room) s_lights = 0;
    s_room = room;
    for (int i = 0; i < s_lights; i++) s_light[i].seen = 0, s_light[i].to_r = s_light[i].to_g = s_light[i].to_b = 0;
}

void M3dLightSeen(int id, M3dLightKind kind, float x, float y, float z, float r, float g, float b, float radius)
{
    int i = 0;
    while (i < s_lights && s_light[i].id != id) i++;
    if (i == s_lights) {
        if (s_lights == kM3dMaxLights) {      /* full: the faintest that is going out makes room */
            for (i = 0; i < s_lights && s_light[i].seen; i++) {}
            if (i == s_lights) return;
        } else s_lights++;
        s_light[i] = (M3dLight){ .id = id, .x = x, .y = y, .z = z };
    }
    M3dLight *l = &s_light[i];
    /* A slot used again far away is another light: it did not fly there. */
    const float dx = x - l->x, dy = y - l->y, dz = z - l->z;
    const int jumped = dx * dx + dy * dy + dz * dz > 48 * 48;
    l->vx = jumped ? 0 : dx, l->vy = jumped ? 0 : dy, l->vz = jumped ? 0 : dz;
    l->kind = kind, l->seen = 1, l->age++;
    l->x = x, l->y = y, l->z = z, l->radius = radius;
    l->to_r = r, l->to_g = g, l->to_b = b;
}

void M3dLightsEnd(void)
{
    int n = 0;
    for (int i = 0; i < s_lights; i++) {
        M3dLight l = s_light[i];
        const float k = l.seen ? 0.45f : 0.2f;
        l.r += (l.to_r - l.r) * k, l.g += (l.to_g - l.g) * k, l.b += (l.to_b - l.b) * k;
        if (!l.seen) {                        /* going out: it drifts on as it last moved */
            l.x += l.vx, l.y += l.vy, l.z += l.vz;
            if (l.r + l.g + l.b < 0.03f) continue;
        }
        s_light[n++] = l;
    }
    s_lights = n;
}

int M3dLights(const M3dLight **out) { *out = s_light; return s_lights; }

float M3dShine(uint16_t colour, int warm_only)
{
    const int r = colour & 31, g = colour >> 5 & 31, b = colour >> 10 & 31;
    if (r >= 22 && g >= 7 && r - b >= 11 && r >= g) return 1;                           /* fire, lava */
    if (warm_only) return 0;
    const int most = r > g ? (r > b ? r : b) : (g > b ? g : b), least = r < g ? (r < b ? r : b) : (g < b ? g : b);
    return most >= 26 && most - least >= 11 ? 0.8f : most >= 30 && least >= 27 ? 0.5f : 0;  /* magic; white heat */
}

void M3dLightsOfRoom(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram,
                     int scroll_x, int scroll_y, int extra)
{
    const int reach = 96, x0 = scroll_x - extra - reach, x1 = scroll_x + 256 + extra + reach, y0 = scroll_y - reach, y1 = scroll_y + 224 + reach;
    for (int i = 0; i < w->emitters; i++) {
        const M3dEmitter *e = &w->emitter[i];
        if (e->x1 <= x0 || e->x0 >= x1 || e->y1 <= y0 || e->y0 >= y1) continue;
        const int step = e->liquid ? 4 : 1;
        float n = 0, sx = 0, sy = 0, r = 0, g = 0, b = 0;
        for (int y = e->y0; y < e->y1 && y < w->h; y += step)
            for (int x = e->x0; x < e->x1 && x < w->w; x += step) {
                const int cell = (y >> 4) * w->cells_w + (x >> 4);
                if (!w->moving[cell]) continue;
                int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
                if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
                /* Outdoors only fire: a blue bird is no lamp. Inside a display or a teleporter shines in its own colour. */
                const float s = dot ? M3dShine(cgram[dot], w->outdoors || e->liquid) : 0;
                if (s <= 0) continue;
                const uint16_t c = cgram[dot];
                n += s, sx += s * (float)x, sy += s * (float)y;
                r += s * (float)(c & 31), g += s * (float)(c >> 5 & 31), b += s * (float)(c >> 10 & 31);
            }
        const float dots = n * (float)(step * step);
        if (dots < (e->liquid ? 200 : 6)) continue;
        const float x = sx / n, y = sy / n, k = e->liquid ? fminf(1, dots / 1600) * 0.55f : M3dClamp(sqrtf(dots / 90), 0.5f, 1.3f);
        const int node = ((int)y / kM3dNode) * w->nodes_w + (int)x / kM3dNode;
        const float h = w->cover[node] && !w->apart ? w->high[node] : w->low[node];
        /* A flame hangs in front of its wall; a liquid shines from its surface. */
        if (e->liquid) M3dLightSeen(0x10000 + e->id, kLightLiquid, x, h + 5, y + h, k * r / n / 31, k * g / n / 31, k * b / n / 31, 72);
        else M3dLightSeen(0x20000 + e->id, kLightFlame, x, h + 6, y + h + 9, k * r / n / 31, k * g / n / 31, k * b / n / 31, 104);
    }
}

/* ---- rays ------------------------------------------------------------------------------------- */

typedef struct Point { float x, y, z; } Point;

typedef struct Job {
    const M3dLighting *l;
    const float *depth;
    const uint8_t *id;
    uint32_t *px;
    int w, h, scale, gw, gh;
    Point *at;                   /* per game pixel: its place in the room */
    float *sample_depth, *lit;   /* its depth; r, g, b */
    const M3dLight *light;
    int lights;
} Job;

/* The camera's formula (M3dProject) backwards. */
static Point Place(const M3dCamera *c, float sx, float sy, float depth)
{
    const float full = c->distance > 0 ? c->distance : 4096.0f, toward = full - depth;
    const float s = c->distance > 0 ? c->scale * c->distance / depth : c->scale;
    const float q = c->z + (sy - c->half_h) / s, sum = toward + c->z + 2 * c->level;     /* z - y, z + y */
    return (Point){ c->x + (sx - c->half_w) / s, (sum - q) / 2, (sum + q) / 2 };
}

/* 1 where the way of `far` pixels along unit vector (dx, dy, dz) is free, less the closer something comes to it. */
static float Clear(const M3dWorld *w, Point p, float dx, float dy, float dz, float far)
{
    const float flat = sqrtf(dx * dx + dz * dz);
    float open = 1;
    if (flat < 0.05f) return 1;
    const float step = kStep / flat;
    for (float t = step; t < far; t += step) {
        const float y = p.y + dy * t;
        if (dy > 0 && y > w->tallest && w->outdoors) break;
        const float over = y - M3dWorldTop(w, p.x + dx * t, p.z + dz * t);
        if (over < -1) return 0;
        const float o = (over + 1) * kSofter / t;
        if (o < open) open = o;
    }
    return open < 0 ? 0 : open;
}

/* The characters between a point and a light: each a card through its feet, turned to face the ray. */
static float PastCasters(const M3dLighting *l, Point p, int self, float dx, float dy, float dz, float far)
{
    const float flat = sqrtf(dx * dx + dz * dz);
    if (flat < 0.05f) return 1;
    const float ux = dx / flat, uz = dz / flat;
    for (int i = 0; i < l->casters; i++) {
        const M3dCaster *c = &l->caster[i];
        if (c->id == self) continue;
        const float along = (c->x - p.x) * ux + (c->z - p.z) * uz, t = along / flat;
        if (along < 2 || t >= far - 6) continue;
        const float side = (p.x + dx * t - c->x) * uz - (p.z + dz * t - c->z) * ux;   /* across the ray */
        const float y = p.y + dy * t - c->y;
        if (y < 0 || y > 64 || side < -32 || side > 32) continue;
        const int sx = (int)floorf(c->x + side) - l->scroll_x, sy = (int)floorf(c->z - c->y - y) - l->scroll_y;
        if (sx < c->x0 || sx > c->x1 || sy < c->y0 || sy > c->y1) continue;
        if (l->owner[sy * 256 + sx] == c->id) return 0.25f;
    }
    return 1;
}

static void Places(int band, int bands, void *data)
{
    Job *j = data;
    const int n = j->scale;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x++) {
            const int wx = x * n + n / 2, wy = y * n + n / 2;
            const float d = j->depth[(size_t)wy * (size_t)j->w + (size_t)wx];
            const int i = y * j->gw + x;
            j->sample_depth[i] = d;
            if (d < 1e8f) j->at[i] = Place(j->l->camera, (float)wx + 0.5f, (float)wy + 0.5f, d);
        }
}

static Point Towards(const Job *j, int i, int back, int on)
{
    /* The neighbour on the same surface: the one whose depth is nearer to this one's. */
    const float d = j->sample_depth[i];
    const float a = fabsf(j->sample_depth[back] - d), b = fabsf(j->sample_depth[on] - d);
    const Point p = j->at[i], q = a < b ? j->at[back] : j->at[on];
    const float s = a < b ? -1.0f : 1.0f;
    return (Point){ (q.x - p.x) * s, (q.y - p.y) * s, (q.z - p.z) * s };
}

static void Rays(int band, int bands, void *data)
{
    Job *j = data;
    const M3dLighting *l = j->l;
    const float sx = l->sun_x, sy = l->sun_y, sz = l->sun_z;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x++) {
            const int i = y * j->gw + x, n = j->scale;
            float *lit = j->lit + 3 * i;
            const int id = j->id[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
            lit[0] = lit[1] = lit[2] = 1;
            if (j->sample_depth[i] >= 1e8f || id == kM3dUnlit) continue;
            Point p = j->at[i], nrm = { 0, 0.6f, 0.8f };        /* a character faces us */
            if (id == kM3dRoom) {
                const Point e = Towards(j, i, x > 1 ? i - 2 : i + 2, x < j->gw - 2 ? i + 2 : i - 2);
                const Point s = Towards(j, i, y > 1 ? i - 2 * j->gw : i + 2 * j->gw, y < j->gh - 2 ? i + 2 * j->gw : i - 2 * j->gw);
                nrm = (Point){ s.y * e.z - s.z * e.y, s.z * e.x - s.x * e.z, s.x * e.y - s.y * e.x };
                const float len = sqrtf(nrm.x * nrm.x + nrm.y * nrm.y + nrm.z * nrm.z);
                if (len > 1e-3f) nrm.x /= len, nrm.y /= len, nrm.z /= len;
                else nrm = (Point){ 0, 1, 0 };
            }
            /* Off the surface, or it shades itself. */
            const Point from = { p.x + nrm.x * 3, p.y + nrm.y * 2 + 1, p.z + nrm.z * 5 };
            /* Corners get less of the light that comes from everywhere. */
            float shut = 0;
            for (int k = 0; k < 4; k++) {
                static const float kAround[4][2] = { { 7, 0 }, { -7, 0 }, { 0, 7 }, { 0, -7 } };
                shut += M3dClamp((M3dWorldTop(l->world, from.x + kAround[k][0], from.z + kAround[k][1]) - p.y) / 24, 0, 1);
            }
            const float ambient = l->ambient * (1 - 0.07f * shut);
            float r = ambient, g = ambient, b = ambient;
            if (l->sun > 0) {
                const float facing = nrm.x * sx + nrm.y * sy + nrm.z * sz;
                if (facing > 0) {
                    const float s = l->sun * fminf(1, facing * 1.25f) * Clear(l->world, from, sx, sy, sz, 130) *
                                    PastCasters(l, p, id, sx, sy, sz, 130);
                    r += s, g += s * 0.97f, b += s * 0.88f;
                }
            }
            for (int k = 0; k < j->lights; k++) {
                const M3dLight *a = &j->light[k];
                float dx = a->x - from.x, dy = a->y - from.y, dz = a->z - from.z;
                const float d2 = dx * dx + dy * dy + dz * dz;
                if (d2 >= a->radius * a->radius) continue;
                const float d = sqrtf(d2) + 1e-3f;
                dx /= d, dy /= d, dz /= d;
                /* A little light creeps round: the pictures have no detail to show in full black. */
                const float facing = 0.25f + 0.75f * fmaxf(0, nrm.x * dx + nrm.y * dy + nrm.z * dz);
                const float fade = 1 - d / a->radius, s0 = l->power * facing * fade * fade * 1.9f;
                if (s0 * (a->r + a->g + a->b) < 0.01f) continue;
                const float s = s0 * Clear(l->world, from, dx, dy, dz, d - 7) * PastCasters(l, p, id, dx, dy, dz, d);
                r += s * a->r, g += s * a->g, b += s * a->b;
            }
            /* A face has bright colours already: too much light would wash it out. */
            const float most = r > g ? (r > b ? r : b) : (g > b ? g : b), k = id != kM3dRoom && most > 1.45f ? 1.45f / most : 1;
            lit[0] = r * k, lit[1] = g * k, lit[2] = b * k;
        }
}

static uint32_t Lit(uint32_t c, const float *l, float sheen)
{
    int v[3];
    /* Night ground is drawn nearly black, and black times any light is black: it gives back a little of what is added. */
    for (int k = 0; k < 3; k++) v[k] = (int)((float)(c >> (16 - 8 * k) & 255) * l[k] + (l[k] > 1 ? (l[k] - 1) * sheen : 0));
    /* What is brighter than bright spills into the other colours: hot, not flat. */
    const int spill = ((v[0] > 255 ? v[0] - 255 : 0) + (v[1] > 255 ? v[1] - 255 : 0) + (v[2] > 255 ? v[2] - 255 : 0)) / 4;
    for (int k = 0; k < 3; k++) v[k] = v[k] + spill > 255 ? 255 : v[k] + spill;
    return 0xFF000000u | (uint32_t)v[0] << 16 | (uint32_t)v[1] << 8 | (uint32_t)v[2];
}

static void Apply(int band, int bands, void *data)
{
    Job *j = data;
    const int n = j->scale;
    for (int y = j->gh * band / bands * n; y < j->gh * (band + 1) / bands * n; y++)
        for (int x = 0; x < j->w; x++) {
            const size_t o = (size_t)y * (size_t)j->w + (size_t)x;
            const float d = j->depth[o];
            if (d >= 1e8f || j->id[o] == kM3dUnlit) continue;
            /* An edge crosses the game pixel: take the light of the neighbour this dot belongs to. */
            const int gx = x / n, gy = y / n;
            int best = gy * j->gw + gx;
            float off = fabsf(j->sample_depth[best] - d);
            if (off > 5) {
                const int mx = x % n < n / 2 ? -1 : 1, my = y % n < n / 2 ? -1 : 1;
                const int near[2] = { gx + mx >= 0 && gx + mx < j->gw ? best + mx : best, gy + my >= 0 && gy + my < j->gh ? best + my * j->gw : best };
                for (int k = 0; k < 2; k++) if (fabsf(j->sample_depth[near[k]] - d) < off) off = fabsf(j->sample_depth[near[k]] - d), best = near[k];
            }
            j->px[o] = Lit(j->px[o], j->lit + 3 * best, j->l->sheen);
        }
}

void M3dTrace(const M3dLighting *l, uint32_t *px, const float *depth, const uint8_t *id, int w, int h, int scale)
{
    static Job j;
    static size_t size;
    const size_t n = (size_t)(w / scale) * (size_t)(h / scale);
    if (n > size) {
        free(j.at); free(j.sample_depth); free(j.lit);
        j.at = malloc(n * sizeof *j.at), j.sample_depth = malloc(n * sizeof(float)), j.lit = malloc(n * 3 * sizeof(float));
        size = j.at && j.sample_depth && j.lit ? n : 0;
        if (!size) return;
    }
    j.l = l, j.px = px, j.depth = depth, j.id = id, j.w = w, j.h = h, j.scale = scale, j.gw = w / scale, j.gh = h / scale;
    j.lights = M3dLights(&j.light);
    M3dParallel(Places, &j);
    M3dParallel(Rays, &j);
    M3dParallel(Apply, &j);
}
