/*
 * 3D maps, terraces (docs/renderer/terraces.md): rooms whose floors lie on different heights with cliffs between them, although the game
 * has no stairs there. Lines of soe_maps3d_rough.inc say where a ramp is, how high a floor lies and how tall the cliffs are; which
 * ground belongs to which floor follows from where one can walk.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kOver = 10 /* nodes: so far a cliff's top goes on behind its edge */, kPatch = 160 /* nodes */ };
#define kSteepSide 3.0f          /* pixels up per pixel at a cliff's sides; its front is upright, its back unseen */
#define kLeaves 0.2f             /* bushes at a cliff's foot belong to the floor */
#define kBump 4.0f                /* a tuft of grass, where it is all leaves */
#define kUnknown 1e6f

float M3dCliffs(int room)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughCliff) return l->v;
    return 0;
}

int M3dGrassKinds(int room)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughGrass) return l->v;
    return 0;
}

static int IsRamp(const M3dRough *l) { return l->kind == kRoughRamp || l->kind == kRoughRampEast || l->kind == kRoughRampWest; }

/* The ramp a node lies on, or NULL. */
static const M3dRough *RampAt(int room, int x, int y)
{
    int next = 0;
    const int px = x * kM3dNode + 2, py = y * kM3dNode + 2;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (IsRamp(l) && px >= l->x0 && px < l->x1 && py >= l->y0 && py < l->y1) return l;
    return NULL;
}

/* How high a place lies above the ramp's low end; beyond its ends the end itself. */
static float Along(const M3dRough *l, int x, int y)
{
    const float px = (float)(x * kM3dNode + 2), py = (float)(y * kM3dNode + 2);
    const float t = l->kind == kRoughRamp ? ((float)l->y1 - py) / (float)(l->y1 - l->y0) : l->kind == kRoughRampEast ? (px - (float)l->x0) / (float)(l->x1 - l->x0) : ((float)l->x1 - px) / (float)(l->x1 - l->x0);
    return M3dClamp(t, 0, 1) * (float)l->v;
}

/* BG1 over walked ground, and whoever is here walks behind it: the rim of a higher floor, the top of a rock. The collision word says so: bit 12 is
 * off (drawn behind BG1), or bit 6 is on (open to those who come from another plane). */
int M3dBehindRim(const M3dWorld *w, int i)
{
    const int cell = (i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2);
    return w->cover[i] && (w->collision[cell] & 0x1040) != 0x1000;
}

/* One floor and all it leads to by ramps, from a node whose height is known. Gives its nodes, and whether a rim borders on it. */
static int Flood(M3dWorld *w, const M3dRough **ramp, int start, float level, uint8_t *seen, int *todo, int *rimmed)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    int end = 1;
    *rimmed = 0;
    todo[0] = start, seen[start] = 1, w->level[start] = level;
    for (int k = 0; k < end; k++) {
        const int i = todo[k], x = i % gw, y = i / gw;
        static const int kWay[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
        for (int d = 0; d < 4; d++) {
            const int nx = x + kWay[d][0], ny = y + kWay[d][1], n = ny * gw + nx;
            if (nx < 0 || ny < 0 || nx >= gw || ny >= gh) continue;
            if (w->walk[n] && M3dBehindRim(w, n) && !ramp[n]) { *rimmed = 1; continue; }
            if (seen[n] || !w->walk[n]) continue;
            const M3dRough *r = ramp[i] ? ramp[i] : ramp[n];
            /* A ramp is entered at its ends. */
            if (ramp[i] != ramp[n] && r && (r->kind == kRoughRamp ? kWay[d][0] : kWay[d][1])) continue;
            w->level[n] = w->level[i] + (r ? Along(r, nx, ny) - Along(r, x, y) : 0);
            seen[n] = 1, todo[end++] = n;
        }
    }
    return end;
}

/* The cells of plants. Some of a plant is bright green; the jungle's darkness is green through and through. Earth and rock have a tinge at most. */
static void FindLeaves(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *leaves)
{
    enum { kSome = 2 };
    const int cw = w->cells_w, cells = cw * w->cells_h;
    for (int cell = 0; cell < cells; cell++) {
        int bright = 0, dark = 0;
        for (int k = 0; k < 64; k++) {
            const int x = k % 8 * 2 + (k >> 3 & 1), y = k / 8 * 2;
            int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
            const int c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
            bright += g >= 12 && g > r && g - b >= 6, dark += g >= 2 * r && g > b;
        }
        leaves[cell] = bright >= 10 || dark >= 32 ? 1 : bright >= 3 || dark >= 12 ? kSome : 0;
    }
    for (int more = 1; more;) {
        more = 0;
        for (int c = 0; c < cells; c++) {
            if (leaves[c] != kSome) continue;
            const int x = c % cw;
            if ((x && leaves[c - 1] == 1) || (x + 1 < cw && leaves[c + 1] == 1) || (c >= cw && leaves[c - cw] == 1) || (c + cw < cells && leaves[c + cw] == 1)) leaves[c] = 1, more = 1;
        }
    }
    for (int c = 0; c < cells; c++) leaves[c] = leaves[c] == 1;
}

/* Whether a plant grows within `far` cells of a node. */
static int Green(const M3dWorld *w, const uint8_t *leaves, int node, int far)
{
    const int cx = node % w->nodes_w >> 2, cy = node / w->nodes_w >> 2;
    for (int y = cy - far; y <= cy + far; y++)
        for (int x = cx - far; x <= cx + far; x++) if (x >= 0 && y >= 0 && x < w->cells_w && y < w->cells_h && leaves[y * w->cells_w + x]) return 1;
    return 0;
}

/* `leaves` gets the cells of plants. */
int M3dTerraces(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *leaves)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    if (!M3dCliffs(room)) return 0;
    FindLeaves(w, vram, tiles1, tiles2, cgram, leaves);
    uint8_t *seen = calloc((size_t)n, 1);
    int *todo = malloc((size_t)n * sizeof *todo);
    const M3dRough **ramp = calloc((size_t)n, sizeof *ramp);
    const int good = seen && todo && ramp;
    if (good) {
        for (int i = 0; i < n; i++) ramp[i] = RampAt(room, i % gw, i / gw), w->level[i] = 0;
        int next = 0, rimmed;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
            if (l->kind != kRoughLevel) continue;
            const int i = l->y0 / kM3dNode * gw + l->x0 / kM3dNode;
            if (i < n && w->walk[i] && !seen[i]) Flood(w, ramp, i, l->v, seen, todo, &rimmed);
        }
        /* A small patch no line names, with a rim beside it: the middle of a rock's top, which BG2 shows through a hole in BG1. Among plants it
         * is a gap between leaves. */
        const float tall = M3dCliffs(room);
        for (int i = 0; i < n; i++) {
            if (!w->walk[i] || seen[i] || M3dBehindRim(w, i)) continue;
            const int size = Flood(w, ramp, i, 0, seen, todo, &rimmed);
            int green = 0;
            for (int k = 0; rimmed && size <= kPatch && !green && k < size; k++) green = Green(w, leaves, todo[k], 1);
            if (green) for (int k = 0; k < size; k++) seen[todo[k]] = 3;
            else if (rimmed && size <= kPatch) for (int k = 0; k < size; k++) w->level[todo[k]] = tall;
        }
        for (int i = 0; i < n; i++) if (seen[i] == 3) seen[i] = 0;
        /* What no line reaches goes on from the lowest floor beside it: behind a rim one stands below. */
        for (int more = 1; more;) {
            more = 0;
            for (int turn = 0; turn < 2; turn++)
                for (int k = 0; k < n; k++) {
                    const int i = turn ? n - 1 - k : k, x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < n ? i + gw : -1 };
                    if (!w->walk[i] || seen[i] == 1) continue;
                    for (int d = 0; d < 4; d++) {
                        if (near[d] < 0 || !seen[near[d]] || !w->walk[near[d]]) continue;
                        if (!seen[i] || w->level[near[d]] < w->level[i]) w->level[i] = w->level[near[d]], seen[i] = 2, more = 1;
                    }
                }
        }
    }
    free(seen);
    free(todo);
    free(ramp);
    return good;
}

/* The heights of BG2 between the floors. A cliff rises upright from the floor south of it, and steeply from one beside it, as tall as cliffs are here;
 * its top goes on level. Of two floors the lower one says what the wall between them looks like; plants between two floors slope from one to the other.
 */
int M3dTerraceWalls(M3dWorld *w, float tall, const uint8_t *leaves)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    float *from = malloc((size_t)n * sizeof *from);
    uint8_t *over = calloc((size_t)n, 1);
    int *plant = malloc((size_t)n * sizeof *plant);
    const int good = from && over && plant;
    if (good) {
        for (int i = 0; i < n; i++) w->low[i] = w->walk[i] ? w->level[i] : kUnknown, from[i] = w->level[i];
#define LEAF(i) leaves[((i) / gw >> 2) * w->cells_w + ((i) % gw >> 2)]
#define NEAR(k, d) { const int a = (k); if (w->low[a] < kUnknown) { const float top = from[a] + tall; const int past = w->low[a] >= top; const float v = fminf(w->low[a] + (leaf ? kLeaves * kM3dNode : (d)), top); \
            if (v < w->low[i] - 0.01f && over[a] + past <= kOver) w->low[i] = v, from[i] = from[a], over[i] = (uint8_t)(over[a] + past), more = 1; } }
        for (int more = 1, turn = 0; more && turn < 40; turn++) {
            more = 0;
            for (int k = 0; k < n; k++) {
                const int i = turn & 1 ? n - 1 - k : k, x = i % gw, leaf = LEAF(i);
                if (w->walk[i]) continue;
                if (i + gw < n) NEAR(i + gw, kM3dNode)
                if (x) NEAR(i - 1, kSteepSide * kM3dNode)
                if (x + 1 < gw) NEAR(i + 1, kSteepSide * kM3dNode)
                if (i >= gw) NEAR(i - gw, tall)
            }
        }
#undef NEAR
        /* Far from every floor: as high as what lies beside it. */
        for (int turn = 0; turn < 2; turn++)
            for (int k = 0; k < n; k++) {
                const int i = turn ? n - 1 - k : k, x = i % gw, a = turn ? (i + gw < n ? i + gw : -1) : i - gw, b = turn ? (x + 1 < gw ? i + 1 : -1) : x ? i - 1 : -1;
                if (w->low[i] < kUnknown) continue;
                const int by = a >= 0 && w->low[a] < kUnknown ? a : b >= 0 && w->low[b] < kUnknown ? b : -1;
                if (by >= 0) w->low[i] = w->low[by], from[i] = from[by];
            }
        int plants = 0;
        for (int i = 0; i < n; i++) if (!w->walk[i] && LEAF(i)) plant[plants++] = i;
        for (int turn = 0; turn < 60; turn++) {
            float most = 0;
            for (int k = 0; k < plants; k++) {
                const int i = plant[turn & 1 ? plants - 1 - k : k], x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < n ? i + gw : -1 };
                float sum = 0;
                int all = 0;
                for (int d = 0; d < 4; d++) if (near[d] >= 0 && (w->walk[near[d]] || LEAF(near[d])) && w->low[near[d]] < kUnknown) sum += w->low[near[d]], all++;
                if (all) most = fmaxf(most, fabsf(sum / (float)all - w->low[i])), w->low[i] = from[i] = sum / (float)all;
            }
            if (most < 0.1f) break;
        }
        for (int i = 0; i < n; i++) if (!w->walk[i]) w->level[i] = from[i], w->low[i] = w->low[i] < kUnknown ? w->low[i] : 0;
#undef LEAF
        /* Between a high floor and a low one the wall ends at the high one. */
        for (int way = 0; way < 2; way++) {
            const int lines = way ? gh : gw, long_ = way ? gw : gh, step = way ? 1 : gw, line = way ? gw : 1;
            for (int l = 0; l < lines; l++)
                for (int k = 1; k < long_; k++) {
                    const int at = l * line + k * step;
                    if (w->walk[at] || !w->walk[at - step]) continue;
                    int end = k;
                    while (end < long_ && !w->walk[l * line + end * step]) end++;
                    if (end == long_) break;
                    const float a = w->level[at - step], b = w->level[l * line + end * step];
                    if (fabsf(a - b) > 2) for (int j = k; j < end; j++) w->low[l * line + j * step] = fminf(w->low[l * line + j * step], fmaxf(a, b));
                    k = end;
                }
        }
    }
    free(from);
    free(over);
    free(plant);
    return good;
}

/* The top of a rock is often painted on both layers, BG2's copy in whole cells. It rises with BG1's, or its corners show beside the rim. Not under
 * plants and what is known to stand or hang: below those the ground goes on. A few nodes with leaves not far away are no rock's top. */
void M3dTerraceRims(M3dWorld *w, const uint8_t *leaves)
{
    enum { kTop = 90 /* nodes */, kFar = 4 /* cells */ };
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    uint8_t *is = calloc((size_t)n, 1);
    int *todo = malloc((size_t)n * sizeof *todo);
    for (int i = 0; is && todo && i < n; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        if (!x || !y || x == gw - 1 || y == gh - 1) continue;
        int all = w->walk[i] && M3dBehindRim(w, i) && !leaves[cell] && !(w->tile1[cell] && w->tile1[cell]->stands != kStays);
        for (int k = 0; all && k < 9; k++) {
            const int cx = (x >> 2) + k % 3 - 1, cy = (y >> 2) + k / 3 - 1, a = i + (k / 3 - 1) * gw + k % 3 - 1;
            /* Leaves in the next cell: this is what hangs over the ground, not a rock. */
            all = (cx < 0 || cy < 0 || cx >= w->cells_w || cy >= w->cells_h || !leaves[cy * w->cells_w + cx]) && (w->cover[a] || w->low[a] > w->high[i] - 16);
        }
        is[i] = (uint8_t)all;
    }
    for (int i = 0; is && todo && i < n; i++) {
        if (is[i] != 1) continue;
        int end = 1;
        todo[0] = i, is[i] = 2;
        for (int k = 0; k < end; k++) {
            const int way[4] = { 1, -1, gw, -gw };
            for (int d = 0; d < 4; d++) if (is[todo[k] + way[d]] == 1) is[todo[k] + way[d]] = 2, todo[end++] = todo[k] + way[d];
        }
        int green = 0;
        for (int k = 0; end < kTop && !green && k < end; k++) green = Green(w, leaves, todo[k], kFar);
        for (int k = 0; !green && k < end; k++) w->low[todo[k]] = w->high[todo[k]];
    }
    free(is);
    free(todo);
}

/* Grass that can be cut lies on the ground: only its leaves rise a little. */
void M3dGrassBumps(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w;
    for (int i = 0; i < gw * w->nodes_h; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        if (!w->grass[cell]) continue;
        int leaves = 0;
        for (int k = 0; k < 16; k++) {
            const int px = (x & 3) * 4 + (k & 3), py = (y & 3) * 4 + (k >> 2);
            int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], px, py);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], px, py);
            const int c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
            leaves += g > r && g - b >= 4 && g >= 9;
        }
        w->low[i] = w->level[i] + kBump * (float)leaves / 16;
        if (w->cover[i] && !w->apart) w->high[i] = w->low[i];
    }
}
