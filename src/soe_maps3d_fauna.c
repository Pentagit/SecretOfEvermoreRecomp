/*
 * 3D maps, small animals (docs/renderer/weather.md): ants on a trail, and what flies or crawls: butterflies and bees at the flowers, beetles, dragonflies over
 * the water, moths round a flame, gnats over the swamp. They keep out of everyone's way and out of the rain, and nobody can touch them.
 */
#include "soe_maps3d_weather.h"
#include "soe_maps3d_props.h"
#include "soe_maps3d_water.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kTrails = 2, kAnts = 20, kPath = 160, kWindow = 96 /* nodes a trail is looked for in */, kInsects = 16, kGnats = 14, kSwarms = 2 };

typedef struct Ant { float at, speed, off, scared, side; int back, load, rest; } Ant;
typedef struct Trail { int points; float x[kPath], row[kPath]; Ant ant[kAnts]; } Trail;
typedef enum { kButterfly, kBee, kBeetle, kDragonfly, kMoth, kInsectKinds } Kind;
typedef struct Insect { Kind kind; int live, wait, hue; float x, y, z, vx, vy, vz, to_x, to_y, to_z, beat, seed; } Insect;

static Trail s_trail[kTrails];
static Insect s_insect[kInsects];
static struct { int live; float x, y, z, at[kGnats][3]; } s_swarm[kSwarms];
static int s_room = -1, s_next_trail;
static const M3dWorld *s_world;

static float Between(float a, float b) { return a + (b - a) * M3dChance(); }
static int NodeAt(const M3dWorld *w, float x, float row) { return x < 0 || row < 0 || (int)x >= w->w || (int)row >= w->h ? -1 : (int)row / kM3dNode * w->nodes_w + (int)x / kM3dNode; }
static float HeightAt(const M3dWorld *w, float x, float row) { const int i = NodeAt(w, x, row); return i < 0 ? 0 : w->low[i]; }

/* ---- ants ---- */

static int Bare(const M3dWorld *w, int i)
{
    float across, down;
    return w->walk[i] && !w->cover[i] && w->ground[i] != kM3dLiquid && w->ground[i] != kM3dVoid && w->ground[i] != kM3dStairs &&
           !M3dWaterSlope((float)(i % w->nodes_w * kM3dNode + 2), (float)(i / w->nodes_w * kM3dNode + 2), &across, &down);
}

/* The shortest way over open ground between two places in view, smoothed. */
static void Lay(const M3dWorld *w, const M3dCamera *c, Trail *t)
{
    static int16_t from[kWindow * kWindow];
    static uint16_t todo[kWindow * kWindow];
    const int x0 = (int)c->x / kM3dNode - kWindow / 2, y0 = (int)c->z / kM3dNode - kWindow / 2, wide = (int)(c->half_w / c->scale) / kM3dNode - 2, tall = 112 / kM3dNode - 3;
#define NODE(k) ((y0 + (k) / kWindow) * w->nodes_w + x0 + (k) % kWindow)
#define IN(k) (x0 + (k) % kWindow > 0 && y0 + (k) / kWindow > 0 && x0 + (k) % kWindow < w->nodes_w - 1 && y0 + (k) / kWindow < w->nodes_h - 1)
    int start = -1;
    t->points = 0;
    for (int n = 0; n < 40 && start < 0; n++) {
        const int k = (kWindow / 2 + (int)Between(-(float)tall, (float)tall)) * kWindow + kWindow / 2 + (int)Between(-(float)wide, (float)wide);
        if (k >= 0 && k < kWindow * kWindow && IN(k) && Bare(w, NODE(k))) start = k;
    }
    if (start < 0) return;
    for (int i = 0; i < kWindow * kWindow; i++) from[i] = -1;
    int head = 0, tail = 0, end = start;
    const int goal = (int)Between(30, 62);
    from[start] = (int16_t)start, todo[tail++] = (uint16_t)start;
    while (head < tail) {
        static const int kStep[4] = { 1, -1, kWindow, -kWindow };
        const int k = todo[head++], turn = (int)Between(0, 3.99f);
        end = k;
        if (abs(k % kWindow - start % kWindow) + abs(k / kWindow - start / kWindow) >= goal) break;
        for (int d = 0; d < 4; d++) {
            const int o = k + kStep[(d + turn) & 3];
            if (o < 0 || o >= kWindow * kWindow || abs(o % kWindow - k % kWindow) > 1 || from[o] >= 0 || !IN(o) || !Bare(w, NODE(o))) continue;
            from[o] = (int16_t)k, todo[tail++] = (uint16_t)o;
        }
    }
    int n = 0;
    for (int k = end; n < kPath; k = from[k]) {
        t->x[n] = (float)((x0 + k % kWindow) * kM3dNode) + 2, t->row[n++] = (float)((y0 + k / kWindow) * kM3dNode) + 2;
        if (k == start) break;
    }
#undef NODE
#undef IN
    if (n < 14) return;
    for (int pass = 0; pass < 10; pass++)
        for (int i = 1; i + 1 < n; i++) t->x[i] = (t->x[i - 1] + 2 * t->x[i] + t->x[i + 1]) / 4, t->row[i] = (t->row[i - 1] + 2 * t->row[i] + t->row[i + 1]) / 4;
    for (int i = 1; i + 1 < n; i++) t->x[i] += 1.6f * sinf((float)i * 0.5f), t->row[i] += 1.2f * sinf((float)i * 0.37f + 1);
    t->points = n;
    for (int i = 0; i < kAnts; i++)
        t->ant[i] = (Ant){ .at = Between(0, (float)(n - 1)), .speed = Between(0.045f, 0.075f), .off = Between(-0.7f, 0.7f), .back = i & 1, .load = i % 4 == 1, .side = M3dChance() < 0.5f ? -1 : 1 };
}

static int AntsLive(const M3dSky *k)
{
    return k->wish.ants && k->rain < 0.2f && k->snow < 0.1f && k->sand < 0.5f && (k->place == kPlaceJungle || k->place == kPlaceVillage || k->place == kPlaceTown || k->place == kPlaceDesert || k->place == kPlaceSwamp);
}

static void Ants(const M3dSky *k, const M3dWorld *w, const M3dCamera *c, const M3dWalker *walker, int walkers)
{
    if (!AntsLive(k)) { s_trail[0].points = s_trail[1].points = 0; return; }
    for (int i = 0; i < kTrails; i++) {
        Trail *t = &s_trail[i];
        int seen = 0;
        for (int p = 0; p < t->points; p += 4) seen |= fabsf(t->x[p] - c->x) < c->half_w / c->scale + 30 && fabsf(t->row[p] - c->z) < 150;
        if (!seen && s_next_trail <= 0) Lay(w, c, t), s_next_trail = 45;      /* one search at a time */
        for (int a = 0; a < kAnts && t->points; a++) {
            Ant *n = &t->ant[a];
            const int p = (int)n->at;
            const float x = t->x[p], row = t->row[p];
            for (int q = 0; q < walkers; q++) {
                const float dx = x - walker[q].x, dz = row - walker[q].z;
                if (dx * dx + dz * dz < 15 * 15 && fabsf(walker[q].vx) + fabsf(walker[q].vz) > 0.1f) n->scared = fminf(1, n->scared + 0.2f);
            }
            n->scared *= 0.985f;
            if (n->rest > 0) { n->rest--; continue; }
            if (M3dChance() < 0.004f) n->rest = (int)Between(8, 40);
            n->at += (n->back ? -1 : 1) * n->speed * (1 + 2.2f * n->scared);
            if (n->at <= 0 || n->at >= (float)(t->points - 1)) n->at = M3dClamp(n->at, 0, (float)(t->points - 1)), n->back = n->at <= 0 ? 0 : 1, n->load = n->back && M3dChance() < 0.45f;
        }
    }
    s_next_trail--;
}

/* ---- what flies ---- */

/* A flower, or any place on the ground, in view. */
static int Perch(const M3dWorld *w, const M3dCamera *c, int flower, float *x, float *y, float *z)
{
    const float wide = c->half_w / c->scale;
    for (int n = 0; n < 12; n++) {
        float fx, row, ground;
        if (flower && M3dFlower((int)(M3dChance() * 4096), &fx, &row, &ground)) {
            if (fabsf(fx - c->x) > wide || fabsf(row - c->z) > 118) continue;
            *x = fx, *y = ground + 7, *z = row + ground + 2;
            return 1;
        }
        if (flower && n < 11) continue;
        fx = c->x + Between(-wide, wide), row = c->z + Between(-105, 105);
        const int i = NodeAt(w, fx, row);
        if (i < 0 || (flower && !w->walk[i])) continue;
        *x = fx, *y = M3dLands(w, fx, row + w->low[i]) + 1, *z = row + w->low[i];
        return !flower;
    }
    return 0;
}

static int Wanted(const M3dSky *k, Kind kind)
{
    if (!k->wish.insects || k->rain > 0.2f || k->snow > 0.05f || k->sand > 0.4f) return 0;
    const int day = k->night < 0.5f;
    switch (kind) {
    case kButterfly: return !day ? 0 : k->place == kPlaceJungle || k->place == kPlaceVillage ? 4 : k->place == kPlaceTown || k->place == kPlaceCoast || k->place == kPlaceDome ? 2 : 0;
    case kBee: return !day ? 0 : k->place == kPlaceJungle || k->place == kPlaceVillage ? 3 : k->place == kPlaceDome ? 2 : 0;
    case kBeetle: return k->place == kPlaceJungle || k->place == kPlaceVillage || k->place == kPlaceForest || k->place == kPlaceDesert ? 2 : 0;
    case kDragonfly: return day && (k->place == kPlaceSwamp || k->place == kPlaceCoast) ? 3 : 0;
    case kMoth: return (!day && k->open) || k->place == kPlaceHall || k->place == kPlaceForest ? 3 : 0;
    default: return 0;
    }
}

/* Where to go next; 0: nothing here is for it. */
static int Aim(const M3dWorld *w, const M3dCamera *c, Insect *i)
{
    if (i->kind == kButterfly || i->kind == kBee) return Perch(w, c, 1, &i->to_x, &i->to_y, &i->to_z) || (i->kind == kButterfly && Perch(w, c, 0, &i->to_x, &i->to_y, &i->to_z) && (i->to_y += Between(8, 26), 1));
    if (i->kind == kMoth) {
        const M3dLight *l;
        const int n = M3dLights(&l);
        for (int k = 0, o = (int)(M3dChance() * 8); k < n; k++) if (l[(k + o) % n].kind == kLightFlame) { i->to_x = l[(k + o) % n].x, i->to_y = l[(k + o) % n].y + 6, i->to_z = l[(k + o) % n].z + 2; return 1; }
        return 0;
    }
    if (i->kind == kDragonfly) {
        for (int n = 0; n < 30; n++) {
            const float x = c->x + Between(-1, 1) * c->half_w / c->scale, row = c->z + Between(-110, 110);
            float across, down;
            if (M3dWaterSlope(x, row, &across, &down)) { i->to_x = x, i->to_y = HeightAt(w, x, row) + Between(8, 20), i->to_z = row + HeightAt(w, x, row); return 1; }
        }
        return 0;
    }
    /* A beetle goes a little further over open ground. */
    for (int n = 0; n < 12; n++) {
        const float x = i->live ? i->x + Between(-34, 34) : c->x + Between(-1, 1) * c->half_w / c->scale, row = i->live ? i->z - i->y + Between(-24, 24) : c->z + Between(-100, 100);
        const int at = NodeAt(w, x, row);
        if (at >= 0 && Bare(w, at)) { i->to_x = x, i->to_y = w->low[at], i->to_z = row + w->low[at]; return 1; }
    }
    return 0;
}

static void Insects(const M3dSky *k, const M3dWorld *w, const M3dCamera *c, const M3dWalker *walker, int walkers)
{
    int slot = 0;
    for (int kind = 0; kind < kInsectKinds; kind++)
        for (int n = Wanted(k, (Kind)kind); n > 0 && slot < kInsects; n--, slot++) {
            Insect *i = &s_insect[slot];
            if (!i->live || i->kind != (Kind)kind) {
                if (M3dChance() > 0.05f) { i->live = 0; continue; }
                *i = (Insect){ .kind = (Kind)kind, .hue = (int)(M3dChance() * 5), .seed = Between(0, 6.28f) };
                if (!Aim(w, c, i)) continue;
                i->live = 1, i->x = i->to_x, i->y = i->to_y, i->z = i->to_z;
            }
            if (fabsf(i->x - c->x) > c->half_w / c->scale + 60 || fabsf(i->z - i->y - c->z) > 180) { i->live = 0; continue; }
            const float dx = i->to_x - i->x, dy = i->to_y - i->y, dz = i->to_z - i->z, far = sqrtf(dx * dx + dy * dy + dz * dz) + 1e-3f, t = (float)k->time;
            static const struct { float fast, turn, sway; int stay; } kWay[kInsectKinds] = { { 0.55f, 0.05f, 0.30f, 120 }, { 1.0f, 0.10f, 0.22f, 80 }, { 0.10f, 0.2f, 0, 160 }, { 2.4f, 0.12f, 0.05f, 90 }, { 0.8f, 0.045f, 0.35f, 0 } };
            for (int q = 0; q < walkers && i->wait > 6; q++)
                if (fabsf(walker[q].x - i->x) < 16 && fabsf(walker[q].z - (i->z - i->y)) < 14 && fabsf(walker[q].vx) + fabsf(walker[q].vz) > 0.1f) i->wait = 1;      /* up and away */
            if (i->wait > 0) { i->wait--; i->vx *= 0.8f, i->vy *= 0.8f, i->vz *= 0.8f; if (!i->wait && !Aim(w, c, i)) i->live = 0; }
            else if (far < (kind == kBeetle ? 1.0f : 2.5f) && kind != kMoth) i->wait = (int)((float)kWay[kind].stay * Between(0.4f, 1.5f)) + 1;
            else {
                const float go = kWay[kind].fast * fminf(1, far / 12 + 0.25f), bend = kWay[kind].turn;
                i->vx += (dx / far * go - i->vx) * bend + kWay[kind].sway * 0.35f * sinf(t * 0.11f + i->seed * 3), i->vz += (dz / far * go - i->vz) * bend + kWay[kind].sway * 0.2f * sinf(t * 0.083f + i->seed);
                i->vy += (dy / far * go - i->vy) * bend + kWay[kind].sway * 0.28f * sinf(t * 0.19f + i->seed * 5);
                if (kind == kMoth) i->vx += -dz / far * 0.05f, i->vz += dx / far * 0.05f;      /* round and round */
            }
            i->x += i->vx, i->y += i->vy, i->z += i->vz;
            const float ground = kind == kBeetle ? HeightAt(w, i->x, i->z - i->y) : 0;
            if (kind == kBeetle) i->z += ground - i->y, i->y = ground;
            i->beat += kind == kButterfly ? (i->wait ? 0.07f : 0.34f) : kind == kMoth ? 0.8f : 1.9f;
        }
    for (; slot < kInsects; slot++) s_insect[slot].live = 0;
    const int swarms = k->wish.insects && k->rain < 0.2f && (k->place == kPlaceSwamp || k->place == kPlaceBog) ? kSwarms : 0;
    for (int i = 0; i < kSwarms; i++) {
        if (i >= swarms) { s_swarm[i].live = 0; continue; }
        if (!s_swarm[i].live || fabsf(s_swarm[i].x - c->x) > 230 || fabsf(s_swarm[i].z - s_swarm[i].y - c->z) > 170) {
            s_swarm[i].live = Perch(w, c, 0, &s_swarm[i].x, &s_swarm[i].y, &s_swarm[i].z), s_swarm[i].y += 24;
            memset(s_swarm[i].at, 0, sizeof s_swarm[i].at);
        }
        for (int g = 0; g < kGnats; g++) for (int a = 0; a < 3; a++) s_swarm[i].at[g][a] = s_swarm[i].at[g][a] * 0.95f + Between(-1.5f, 1.5f);
    }
}

void M3dFaunaStep(const M3dSky *k, const M3dWorld *w, const M3dCamera *c, const M3dWalker *walker, int walkers)
{
    if (s_room != k->room) memset(s_trail, 0, sizeof s_trail), memset(s_insect, 0, sizeof s_insect), memset(s_swarm, 0, sizeof s_swarm), s_room = k->room, s_next_trail = 10;
    s_world = k->busy && w->low && w->walk && w->level ? w : NULL;
    if (!s_world) return;
    Ants(k, w, c, walker, walkers);
    Insects(k, w, c, walker, walkers);
}

/* ---- the drawing ---- */

/* A dot of an animal, as large as a third of a game pixel where the window has that many. (dx, dy) in such dots from its middle. */
static void Dot(const M3dCanvas *v, float sx, float sy, float d, int dx, int dy, const float rgb[3], float part)
{
    const int n = v->n >= 3 ? 1 : 0;
    M3dDab(v, (int)floorf(sx) + (n ? dx : dx / 2), (int)floorf(sy) + (n ? dy : dy / 2), d - 2, rgb, part);
}

static void DrawAnts(const M3dCanvas *v, const Trail *t, const float light[3])
{
    static const float kRed[3] = { 158, 74, 38 }, kBlack[3] = { 34, 22, 16 }, kLeaf[3] = { 150, 200, 84 };
    for (int a = 0; a < kAnts && t->points; a++) {
        const Ant *n = &t->ant[a];
        const int p = (int)n->at < t->points - 1 ? (int)n->at : t->points - 2;
        const float part = n->at - (float)p, tx = t->x[p + 1] - t->x[p], tz = t->row[p + 1] - t->row[p], len = sqrtf(tx * tx + tz * tz) + 1e-3f, way = n->back ? -1 : 1;
        /* Two lanes; whoever is scared leaves the trail to one side and comes back. */
        const float off = n->off + way * 0.8f + n->side * 7 * n->scared, x = t->x[p] + tx * part - tz / len * off, row = t->row[p] + tz * part + tx / len * off, y = HeightAt(s_world, x, row);
        float sx, sy, d;
        M3dProject(v->c, x, y, row + y, &sx, &sy, &d);
        if (sx < 2 || sy < 2 || sx >= (float)v->w - 2 || sy >= (float)v->h - 2) continue;
        /* Red ants where the ground is dark, black ones where it is bright. */
        const uint32_t under = v->px[(size_t)sy * (size_t)v->w + (size_t)sx];
        const int dark = (under >> 16 & 255) + (under >> 8 & 255) + (under & 255) < 210;
        float body[3], leaf[3], shade[3] = { 0, 0, 0 };
        for (int c = 0; c < 3; c++) body[c] = (dark ? kRed[c] : kBlack[c]) * light[c], leaf[c] = kLeaf[c] * light[c];
        const float ux = way * tx / len, uy = way * tz / len;
        const int step = ((int)(n->at * 9) & 1) != 0;
        for (int s = -1; s <= 1; s++) {
            const float cx = (float)s * 1.9f * ux, cy = (float)s * 1.9f * uy;
            const int ix = (int)floorf(cx + 0.5f), iy = (int)floorf(cy + 0.5f);
            Dot(v, sx, sy, d, ix, iy + 1, shade, 0.35f), Dot(v, sx, sy, d, ix, iy, body, 1);
            if (s < 0) Dot(v, sx, sy, d, ix + (fabsf(ux) > 0.5f ? 0 : 1), iy - (fabsf(ux) > 0.5f ? 1 : 0), body, 1);       /* the hind part is thick */
            if (v->n >= 3) for (int q = -1; q <= 1; q += 2) {
                const float lx = cx - uy * 2 * (float)q + ux * (step == (q > 0) ? 0.8f : -0.8f), ly = cy + ux * 2 * (float)q + uy * (step == (q > 0) ? 0.8f : -0.8f);
                Dot(v, sx, sy, d, (int)floorf(lx + 0.5f), (int)floorf(ly + 0.5f), body, 0.6f);
            }
        }
        if (n->load && n->back) for (int q = 0; q < 5; q++) Dot(v, sx, sy, d, (int)(ux * 4) + q % 3 - 1, (int)(uy * 4) - 1 - q / 3, leaf, 1);
    }
}

static void DrawInsect(const M3dCanvas *v, const Insect *i, const float light[3])
{
    static const float kWing[5][3] = { { 250, 196, 60 }, { 96, 190, 250 }, { 250, 122, 50 }, { 244, 240, 226 }, { 210, 120, 236 } }, kEdge[3] = { 40, 28, 30 }, kYellow[3] = { 250, 200, 40 },
                       kShell[5][3] = { { 200, 40, 30 }, { 40, 120, 90 }, { 190, 130, 30 }, { 60, 60, 130 }, { 150, 40, 60 } }, kTeal[3] = { 40, 190, 200 }, kGauze[3] = { 220, 236, 244 }, kPale[3] = { 226, 214, 186 };
    float sx, sy, d, lit[5][3];
    M3dProject(v->c, i->x, i->y, i->z, &sx, &sy, &d);
    for (int c = 0; c < 3; c++) lit[0][c] = kWing[i->hue][c] * light[c], lit[1][c] = kEdge[c] * light[c], lit[2][c] = kYellow[c] * light[c], lit[3][c] = (i->kind == kDragonfly ? kTeal[c] : i->kind == kMoth ? kPale[c] : kShell[i->hue][c]) * light[c], lit[4][c] = kGauze[c] * light[c];
    /* Its shadow on the ground says how high it flies. */
    const float ground = M3dLands(s_world, i->x, i->z), dark[3] = { 0, 0, 0 };
    if (i->kind != kBeetle && i->y - ground < 60) M3dPuff(v, i->x, ground, i->z, i->kind == kButterfly ? 2.2f : 1.3f, dark, 0.35f);
    const int right = i->vx >= 0 ? 1 : -1;
    switch (i->kind) {
    case kButterfly: {
        /* Two pairs of wings that close over its back: seen from above they get narrow. */
        const float open = 0.25f + 0.75f * fabsf(cosf(i->beat));
        for (int y = -5; y <= 4; y++)
            for (int x = -6; x <= 6; x++) {
                const float u = fabsf((float)x) / open, big = (u - 3.0f) * (u - 3.0f) / 10 + ((float)y + 2) * ((float)y + 2) / 8, small = (u - 2.2f) * (u - 2.2f) / 5.5f + ((float)y - 2) * ((float)y - 2) / 4;
                const float in = fminf(big, small);
                if (x && in < 1) Dot(v, sx, sy, d, x, y, in > 0.62f ? lit[1] : lit[0], 1);
            }
        for (int y = -3; y <= 3; y++) Dot(v, sx, sy, d, 0, y, lit[1], 1);
        break;
    }
    case kBee:
        for (int x = -2; x <= 2; x++) for (int y = 0; y < 3; y++) if (abs(x) < 2 || y == 1) Dot(v, sx, sy, d, x * right, y, x & 1 ? lit[1] : lit[2], 1);
        for (int q = 0; q < 4; q++) Dot(v, sx, sy, d, (q & 1) - 1 + ((int)i->beat & 1), -1 - (q >> 1), lit[4], 0.6f);
        break;
    case kBeetle:
        for (int y = -2; y <= 2; y++) for (int x = -3; x <= 3; x++) if (x * x * 4 + y * y * 9 <= 40) Dot(v, sx, sy, d, x, y - 1, y == 0 && !(x & 1) ? lit[1] : lit[3], 1);
        for (int y = -1; y <= 0; y++) Dot(v, sx, sy, d, right * 4, y - 1, lit[1], 1);
        for (int x = -3; x <= 3; x += 3) Dot(v, sx, sy, d, x + (i->wait ? 0 : (int)(i->beat) & 1), 2, lit[1], 0.9f);
        Dot(v, sx, sy, d, 1, -3, lit[4], 0.7f);
        break;
    case kDragonfly:
        for (int x = -6; x <= 3; x++) Dot(v, sx, sy, d, x * right, x < -2 ? 1 : 0, x > 1 ? lit[1] : lit[3], 1);
        for (int q = 1; q <= 5; q++) for (int f = 0; f < 2; f++) Dot(v, sx, sy, d, right * (f ? -1 : 1) + (f ? -q / 3 : q / 3), ((int)i->beat & 1 ? -q : q / 2 + 1), lit[4], 0.55f), Dot(v, sx, sy, d, right * (f ? -1 : 1) + (f ? -q / 3 : q / 3), -q, lit[4], 0.35f);
        break;
    default:
        for (int q = -2; q <= 2; q++) Dot(v, sx, sy, d, q, (int)i->beat & 1 ? -abs(q) : abs(q) / 2, lit[3], abs(q) == 2 ? 0.6f : 1);
        Dot(v, sx, sy, d, 0, 1, lit[1], 0.8f);
        break;
    }
}

void M3dFaunaDraw(const M3dCanvas *v)
{
    const M3dSky *k = v->sky;
    if (!s_world || !k->busy) return;
    float light[3];
    for (int c = 0; c < 3; c++) light[c] = M3dClamp(k->level[c], 0.30f, 1.15f) * k->fade;
    for (int i = 0; i < kTrails; i++) DrawAnts(v, &s_trail[i], light);
    for (int i = 0; i < kInsects; i++) if (s_insect[i].live) DrawInsect(v, &s_insect[i], light);
    for (int i = 0; i < kSwarms; i++) for (int g = 0; g < kGnats && s_swarm[i].live; g++) {
        const float dark[3] = { 24 * light[0], 26 * light[1], 22 * light[2] };
        float sx, sy, d;
        M3dProject(v->c, s_swarm[i].x + s_swarm[i].at[g][0] * 1.6f, s_swarm[i].y + s_swarm[i].at[g][1], s_swarm[i].z + s_swarm[i].at[g][2], &sx, &sy, &d);
        for (int q = 0; q < (v->n > 1 ? 2 : 1); q++) M3dDab(v, (int)sx + q, (int)sy, d - 2, dark, 0.85f);
    }
}
