/*
 * 3D maps, snow (docs/renderer/weather.md): where it can lie, how thick, and who walked through it. It stays on what is level: ground, steps, broad tops,
 * and in flecks on leaves and thatch. It falls off walls and melts round whatever burns or smokes. Like the sand it is a height per map pixel, and
 * the light (soe_maps3d_light.c) asks for its slope: that is what makes a bank of snow look thick and a footprint deep.
 */
#include "soe_maps3d_weather.h"
#include "soe_maps3d_lava.h"
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kMaxWho = 48, kMaxHot = 64, kStride = 9 };
#define kThick 4.5f              /* pixels of snow on level ground */
#define kFire 34.0f              /* so far from its middle a flame keeps the ground bare, */
#define kPitFire 56.0f           /* a burning fire pit, */
#define kPitCold 41.0f           /* and one that only smokes: its ring of stones is warm */

typedef struct Hot { int id; float x, y, z, reach; } Hot;

static struct {
    int room, w, h, nodes_w, nodes_h, on;
    unsigned measured;
    float *holds;                /* per node: 0 none stays, 1 as much as falls */
    float *leaf;                 /* per node: the same for leaves, where only what is painted bright bears any */
    float *dent;                 /* per pixel: trodden in (below 0) or pushed up */
    Hot hot[kMaxHot];
    int hots, turn;
    struct { float x, row, gone; int known, side; } who[kMaxWho];
} s = { .room = -1 };

static void Forget(void)
{
    free(s.holds), free(s.leaf), free(s.dent);
    memset(&s, 0, sizeof s);
    s.room = -1;
}

/* The height of what one sees at a node. */
static float Seen(const M3dWorld *w, int i) { return w->cover[i] && !w->apart ? w->high[i] : w->low[i]; }

/* Nothing falls off or rises within `reach` nodes: the top of something broad, no strip in a wall. */
static int Broad(const M3dWorld *w, int x, int y, int reach)
{
    const float h = Seen(w, y * w->nodes_w + x);
    for (int v = y - reach; v <= y + reach; v++)
        for (int u = x - reach; u <= x + reach; u++)
            if (u >= 0 && v >= 0 && u < w->nodes_w && v < w->nodes_h && fabsf(Seen(w, v * w->nodes_w + u) - h) > 2.5f) return 0;
    return 1;
}

/* How level the ground is at a node: the upward part of its normal. */
static float Level(const M3dWorld *w, int x, int y)
{
    const int x0 = x ? x - 1 : x, x1 = x + 1 < w->nodes_w ? x + 1 : x, y0 = y ? y - 1 : y, y1 = y + 1 < w->nodes_h ? y + 1 : y, gw = w->nodes_w;
    const float wide = (float)((x1 - x0) * kM3dNode), tall = (float)((y1 - y0) * kM3dNode);
    const float across = (Seen(w, y * gw + x1) - Seen(w, y * gw + x0)) / wide, down = (Seen(w, y1 * gw + x) - Seen(w, y0 * gw + x)) / tall, up = 1 + down;
    return up <= 0 ? 0 : up / sqrtf(across * across + up * up + down * down);
}

static void Blur(float *f, float *next, int w, int h)
{
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            float sum = 0, all = 0;
            for (int v = -1; v <= 1; v++)
                for (int u = -1; u <= 1; u++)
                    if (x + u >= 0 && y + v >= 0 && x + u < w && y + v < h) { const float k = u && v ? 1 : u || v ? 2 : 4; sum += k * f[(y + v) * w + x + u], all += k; }
            next[y * w + x] = sum / all;
        }
    memcpy(f, next, (size_t)w * (size_t)h * sizeof *f);
}

static void Find(const M3dSky *k, const M3dWorld *w)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    if (s.room != k->room || s.w != w->w || s.h != w->h) {
        Forget();
        s.w = w->w, s.h = w->h, s.nodes_w = gw, s.nodes_h = gh;
        s.holds = malloc((size_t)n * sizeof *s.holds), s.leaf = malloc((size_t)n * sizeof *s.leaf), s.dent = calloc((size_t)s.w * (size_t)s.h, sizeof *s.dent);
    }
    float *next = malloc((size_t)n * sizeof *next);
    if (!s.holds || !s.leaf || !s.dent || !next) { free(next); Forget(); return; }
    s.room = k->room, s.measured = w->measured;
    for (int x = 0; x < gw; x++) {
        int top = 0, end = 0;        /* the rows of leaves this one belongs to: most lies on the upper ones */
        for (int y = 0; y < gh; y++) {
            const int i = y * gw + x, is = w->cover[i] && !w->apart ? w->over[i] : w->ground[i];
            const float level = Level(w, x, y);
            s.holds[i] = s.leaf[i] = 0;
            /* The ground a tree stands on; the tree itself is drawn apart from it. */
            if (M3dTreeAt((y >> 2) * w->cells_w + (x >> 2))) { s.holds[i] = M3dSmoothstep((level - 0.66f) / 0.2f); continue; }
            if (is == kM3dCanopy || is == kM3dFoliage) {
                if (y >= end) for (top = y, end = y + 1; end < gh; end++) { const int o = end * gw + x, too = w->cover[o] && !w->apart ? w->over[o] : w->ground[o]; if (too != kM3dCanopy && too != kM3dFoliage) break; }
                s.leaf[i] = is == kM3dCanopy ? 1 - 0.65f * M3dClamp((float)(y - top) / (float)(end - top > 12 ? end - top : 12), 0, 1) : 0.7f;
                continue;
            }
            if (is == kM3dLiquid || is == kM3dVoid || is == kM3dGlow || is == kM3dCreature || w->marks[i] & (kM3dShining | kM3dBeam) || M3dWorldShines(w, (float)(x * kM3dNode), (float)(y * kM3dNode))) continue;
            /* On a wall's top and on what stands there it lies in flecks: the drawing has to stay readable, and its height is often a guess. */
            if (is == kM3dWall) s.leaf[i] = Broad(w, x, y, 2) ? 1 : 0;
            else if (w->cover[i] && !w->apart && w->high[i] > w->low[i] + 8) s.leaf[i] = Broad(w, x, y, 1) ? 1 : 0.5f;      /* a statue over ground one walks on */
            else if (w->walk[i] || is == kM3dFloor || is == kM3dStairs) s.holds[i] = M3dSmoothstep((level - 0.66f) / 0.2f);
            else s.leaf[i] = Broad(w, x, y, 1) ? 1 : 0.6f * M3dSmoothstep((level - 0.80f) / 0.15f);
        }
    }
    Blur(s.holds, next, gw, gh), Blur(s.leaf, next, gw, gh);
    /* Its edge draws back from a wall instead of climbing it. */
    for (int i = 0; i < n; i++) s.holds[i] = M3dSmoothstep((s.holds[i] - 0.30f) / 0.6f);
    free(next);
    s.hots = 0;
}

static void Heat(int id, float x, float y, float z, float reach)
{
    int i = 0;
    while (i < s.hots && s.hot[i].id != id) i++;
    if (i == kMaxHot) return;
    if (i == s.hots) s.hots++;
    s.hot[i] = (Hot){ id, x, y, z, reach };
}

/* What burned here once keeps its place bare, also while its light is off the screen or between two frames of a flame. */
static void FindHeat(void)
{
    const M3dHearth *h;
    const M3dLight *l;
    for (int i = 0, n = M3dHearths(&h); i < n; i++) Heat(h[i].id, h[i].x, h[i].ground, h[i].row + h[i].ground, h[i].id >> 20 == 1 ? (h[i].burns ? kPitFire : kPitCold) : kFire);
    for (int i = 0, n = M3dLights(&l); i < n; i++)
        if ((l[i].kind == kLightFlame || l[i].kind == kLightLiquid) && l[i].age > 4 && l[i].r > 1.3f * l[i].b) Heat(l[i].id, l[i].x, l[i].y, l[i].z, kFire);
}

void M3dSnowStep(const M3dSky *k, const M3dWorld *w)
{
    s.on = 0;
    if (!k->busy || !k->open || k->white <= 0.01f || !w->ground || !w->low || !w->marks) { if (s.room >= 0 && k->white <= 0.01f) Forget(); return; }
    if (s.room != k->room || s.measured != w->measured) Find(k, w);
    if (s.room < 0) return;
    s.on = 1;
    FindHeat();
    /* What falls fills the prints, in a minute or two; after the snow they stay. */
    const float keep = powf(1 - 0.00022f * k->snow, 16);
    s.turn = (s.turn + 1) & 15;
    for (int y = s.turn; k->snow > 0.05f && y < s.h; y += 16) for (int x = 0; x < s.w; x++) s.dent[y * s.w + x] *= keep;
}

/* A field of the nodes between their middles. */
static float Node(const float *f, float x, float row)
{
    const float fx = M3dClamp(x / kM3dNode - 0.5f, 0, (float)s.nodes_w - 1.001f), fy = M3dClamp(row / kM3dNode - 0.5f, 0, (float)s.nodes_h - 1.001f);
    const int ix = (int)fx, iy = (int)fy, i = iy * s.nodes_w + ix;
    const float u = fx - (float)ix, v = fy - (float)iy;
    return (f[i] * (1 - u) + f[i + 1] * u) * (1 - v) + (f[i + s.nodes_w] * (1 - u) + f[i + s.nodes_w + 1] * u) * v;
}

/* 0 cold, 1 too warm for snow. */
static float Warm(float x, float y, float z)
{
    float most = -1;
    for (int i = 0; i < s.hots; i++) {
        const Hot *h = &s.hot[i];
        const float dx = x - h->x, dy = (y - h->y) * 0.7f, dz = (z - h->z) * 1.25f, d2 = dx * dx + dy * dy + dz * dz;
        if (d2 < h->reach * h->reach * 1.3f) most = fmaxf(most, 1 - sqrtf(d2) / h->reach);
    }
    /* The edge of what melted is no circle. */
    if (most > 0) most += 0.20f * M3dDrift(x * 1.1f + 20, z * 1.4f) + 0.10f * M3dDrift(x * 3.1f, z * 3.7f + 50);
    return fmaxf(M3dSmoothstep((most - 0.02f) / 0.24f), M3dSmoothstep((M3dLavaHeat(x, y, z) - 0.05f) / 0.2f));
}

/* How much of it there is on ground that holds so well: about 1 where it lies deep, 0 and less where there is none. */
static float Deep(float holds, float white, float drift) { return 1.15f * white * holds + 0.20f * drift - 0.24f; }

int M3dSnowAt(const M3dWorld *w, float x, float y, float z, float up, float bright, M3dSnow *out)
{
    const float row = z - y, white = M3dSkyNow()->white;
    *out = (M3dSnow){ 0 };
    if (!s.on || x < 1 || row < 1 || x >= (float)(s.w - 1) || row >= (float)(s.h - 1)) return 0;
    const float warm = Warm(x, y, z);
    out->thaw = warm * white;
    if (warm >= 1) return 1;
    const float wide = 0.75f * M3dDrift(x * 0.35f, row * 0.5f), drift = wide + 0.35f * M3dDrift(x * 1.3f, row * 1.7f);
    const int i = (int)row / kM3dNode * s.nodes_w + (int)x / kM3dNode;
    /* A body of its own (a hut, a gourd, a bush): the sheets know nothing of it. */
    const int body = fabsf(y - Seen(w, i)) > 6 && fabsf(y - w->low[i]) > 6;
    float leaf = body ? (w->apart ? 0.55f : 1.35f) * M3dSmoothstep((up - 0.35f) / 0.4f) : Node(s.leaf, x, row);
    /* A tree is an upright picture: nothing in it is level, but its crown bears snow, the most on top. */
    const int cell = ((int)row >> 4) * w->cells_w + ((int)x >> 4);
    const int tree = up < 0.6f && M3dTreeAt(cell);
    if (tree) {
        int over = 0;
        while (over < 4 && cell - (over + 1) * w->cells_w >= 0 && M3dTreeAt(cell - (over + 1) * w->cells_w)) over++;
        leaf = 1 - 0.2f * ((float)over + (float)((int)row & 15) / 16);
    }
    if (leaf > 0.02f || tree) {
        /* On leaves and straw it lies on what stands out and catches the light. */
        const float much = M3dSmoothstep((white * leaf * (1 - warm) * 0.52f + 2.4f * bright + 0.14f * drift - 0.34f) / 0.32f);
        out->much = 0.92f * much;
        if (body || tree || out->much > 0.02f) return 1;
    }
    const float holds = Node(s.holds, x, row) * (1 - warm), deep = Deep(holds, white, drift);
    if (deep <= 0) return 1;
    /* Less under a crown. */
    const float shut = 0.45f * M3dClamp((M3dWorldAt(w, w->crown, x, z) - y - 6) / 12, 0, 1);
    out->much = fmaxf(out->much, 0.97f * M3dSmoothstep((deep - shut) / 0.20f) * M3dSmoothstep((up - 0.45f) / 0.2f));
    const float *d = &s.dent[(int)row * s.w + (int)x], part = kThick * M3dClamp((deep - shut) * 2, 0, 1);
    /* The bank's own slope towards its edge, then the feet. */
#define H(dx, dr) (kThick * M3dClamp(Deep(Node(s.holds, x + (dx), row + (dr)) * (1 - warm), white, 0.75f * M3dDrift((x + (dx)) * 0.35f, (row + (dr)) * 0.5f)), 0, 1))
    const float here = kThick * M3dClamp(Deep(holds, white, wide), 0, 1);
    out->across = (H(2, 0) - here) / 2 + part * 0.22f * (d[1] - d[-1]), out->down = (H(0, 2) - here) / 2 + part * 0.22f * (d[s.w] - d[-s.w]);
#undef H
    out->trodden = M3dClamp(-*d, 0, 1);
    return 1;
}

/* A foot: its hollow is as deep as the snow, with steep sides, and a low rim round it. */
static void Print(float x, float y, float ux, float uy, float half, float broad)
{
    const int reach = (int)(half * 2) + 1;
    for (int j = -reach; j <= reach; j++)
        for (int i = -reach; i <= reach; i++) {
            const int px = (int)floorf(x) + i, py = (int)floorf(y) + j;
            if (px < 1 || py < 1 || px >= s.w - 1 || py >= s.h - 1) continue;
            const float dx = (float)px + 0.5f - x, dy = (float)py + 0.5f - y, a = (dx * ux + dy * uy) / half, b = (dx * uy - dy * ux) / broad, r = sqrtf(a * a + b * b);
            float *h = &s.dent[py * s.w + px];
            if (r < 1.15f) *h = fminf(*h, -M3dClamp((1.15f - r) * 2.4f, 0, 1));
            else if (r < 1.9f && *h > -0.05f) *h = fmaxf(*h, 0.32f * (1.9f - r) / 0.75f);
        }
}

void M3dSnowTread(const M3dWorld *w, int who, float x, float row, int paws)
{
    if (!s.on || who < 0 || who >= kMaxWho || w->w != s.w || w->h != s.h || x < 1 || row < 1 || x >= (float)(s.w - 1) || row >= (float)(s.h - 1)) { if (who >= 0 && who < kMaxWho) s.who[who].known = 0; return; }
    const float dx = x - s.who[who].x, dy = row - s.who[who].row, far = sqrtf(dx * dx + dy * dy);
    if (s.who[who].known && far > 0.1f && far < 24) {
        s.who[who].gone += far;
        if (s.who[who].gone >= (paws ? 7 : kStride) && Node(s.holds, x, row) > 0.2f) {
            const float ux = dx / far, uy = dy / far, side = s.who[who].side ? 1 : -1;
            s.who[who].gone = 0, s.who[who].side ^= 1;
            if (paws) for (int q = 0; q < 2; q++) Print(x - uy * side * 2.2f - ux * 9 * (float)q, row + ux * side * 2.2f - uy * 9 * (float)q, ux, uy, 1.7f, 1.5f);
            else Print(x - uy * side * 2.8f, row + ux * side * 2.8f, ux, uy, 3.2f, 2.0f);
        }
    }
    s.who[who].x = x, s.who[who].row = row, s.who[who].known = 1;
}
