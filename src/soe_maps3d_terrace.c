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
#define kPipe 4.0f                /* a pipe's middle lies so far above, its edge so far below its own height */
#define kSwell 3.2f               /* a thing's middle comes forward by this times the root of the way to its outline */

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

static int IsRamp(const M3dRough *l) { return l->kind == kRoughRamp || l->kind == kRoughRampEast || l->kind == kRoughRampWest || l->kind == kRoughRampNorthWest || l->kind == kRoughRampNorthEast; }

/* The ramp a node lies on, or NULL. */
const M3dRough *M3dRampAt(int room, int x, int y)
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
    /* A path from one corner of the rectangle to the other, level across. */
    if (l->kind == kRoughRampNorthWest)
        return M3dClamp(((((float)l->x1 - px) / (float)(l->x1 - l->x0) + ((float)l->y1 - py) / (float)(l->y1 - l->y0)) / 2 - 0.2f) / 0.6f, 0, 1) * (float)l->v;
    if (l->kind == kRoughRampNorthEast)
        return M3dClamp(((px - (float)l->x0) / (float)(l->x1 - l->x0) + ((float)l->y1 - py) / (float)(l->y1 - l->y0)) / 2 - 0.2f, 0, 0.6f) / 0.6f * (float)l->v;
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
/* No floor goes on through a painted wall, nor from the ground across a rim that hangs over it (M3dStoneRims). */
static int Parted(int a, int b) { return a == 4 || b == 4 || (a != b && (a == 2 || b == 2) && a != 3 && b != 3); }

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
            if (Parted(w->rim[i], w->rim[n]) && !ramp[i] && !ramp[n]) { *rimmed = 1; continue; }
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

static int Within(const int *list, int n, int what) { for (int k = 0; k < n; k++) if (list[k] == what) return 1; return 0; }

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
        for (int i = 0; i < n; i++) ramp[i] = M3dRampAt(room, i % gw, i / gw), w->level[i] = 0;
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
            else if (rimmed && size <= kPatch) {
                /* One cliff above the next floor south of it. */
                int s = i + gw;
                while (s < n && (seen[s] != 1 || !w->walk[s] || Within(todo, size, s))) s += gw;
                const float top = (s < n ? w->level[s] : 0) + tall;
                for (int k = 0; k < size; k++) w->level[todo[k]] = top;
            }
            /* Weeds and stones in the middle of a slope: nobody gets there. */
            else if (!rimmed && size <= kPatch) for (int k = 0; k < size; k++) w->walk[todo[k]] = 0;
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
        /* The floor behind a rim is not what one sees there: the rock's top is. It does not hold the rock down. */
#define HIDDEN(k) (w->walk[k] && !leaf && !LEAF(k) && M3dBehindRim(w, k))
#define NEAR(k, d) { const int a = (k); if (w->low[a] < kUnknown) { const float top = from[a] + tall; const int past = w->low[a] >= top; const float v = fminf(w->low[a] + (leaf ? kLeaves * kM3dNode : (d)), top); \
            if (v < w->low[i] - 0.01f && over[a] + past <= kOver) w->low[i] = v, from[i] = from[a], over[i] = (uint8_t)(over[a] + past), more = 1; } }
        for (int more = 1, turn = 0; more && turn < 40; turn++) {
            more = 0;
            for (int k = 0; k < n; k++) {
                const int i = turn & 1 ? n - 1 - k : k, x = i % gw, leaf = LEAF(i);
                if (w->walk[i]) continue;
                if (i + gw < n) NEAR(i + gw, kM3dNode)
                if (x && !HIDDEN(i - 1)) NEAR(i - 1, kSteepSide * kM3dNode)
                if (x + 1 < gw && !HIDDEN(i + 1)) NEAR(i + 1, kSteepSide * kM3dNode)
                if (i >= gw && !HIDDEN(i - gw)) NEAR(i - gw, tall)
            }
        }
#undef NEAR
#undef HIDDEN
        /* Far from every floor: as high as the nearest rock whose height is known, or a cliff above the floor that goes on behind its rim. */
        int end = 0;
        for (int i = 0; i < n; i++) if (w->low[i] < kUnknown) plant[end++] = i;
        for (int k = 0; k < end; k++) {
            const int by = plant[k], x = by % gw, near[4] = { x ? by - 1 : -1, x + 1 < gw ? by + 1 : -1, by - gw, by + gw < n ? by + gw : -1 };
            for (int d = 0; d < 4; d++) {
                const int i = near[d];
                if (i < 0 || w->low[i] < kUnknown) continue;
                w->low[i] = w->low[by] + (w->walk[by] ? tall : 0), from[i] = from[by], plant[end++] = i;
            }
        }
        /* Leaves smooth among themselves and with the floor beside them. Which neighbours count is the same in every round: bits in `over`. */
        const int beside[4] = { -1, 1, -gw, gw };
        static const float kPart[5] = { 0, 1, 1 / 2.0f, 1 / 3.0f, 1 / 4.0f };
        int plants = 0;
        for (int i = 0; i < n; i++) {
            const int x = i % gw, there[4] = { x > 0, x + 1 < gw, i >= gw, i + gw < n };
            if (w->walk[i] || !LEAF(i)) continue;
            over[i] = 0, plant[plants++] = i;
            for (int d = 0; d < 4; d++) if (there[d] && (w->walk[i + beside[d]] || LEAF(i + beside[d]))) over[i] |= (uint8_t)(1 << d);
        }
        for (int turn = 0; turn < 60; turn++) {
            float most = 0;
            for (int k = 0; k < plants; k++) {
                const int i = plant[turn & 1 ? plants - 1 - k : k];
                float sum = 0;
                int all = 0;
                for (int d = 0; d < 4; d++) if (over[i] >> d & 1 && w->low[i + beside[d]] < kUnknown) sum += w->low[i + beside[d]], all++;
                if (!all) continue;
                const float mean = sum * kPart[all];
                most = M3dMost(most, fabsf(mean - w->low[i])), w->low[i] = from[i] = mean;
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
        /* The same colours on both layers: earth under dark leaves is no copy of them. */
        int all = w->walk[i] && M3dBehindRim(w, i) && !leaves[cell] && !((w->bg1[cell] ^ w->bg2[cell]) & 0x1C00) && !(w->tile1[cell] && w->tile1[cell]->stands != kStays);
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

/* What BG1 draws in a line's rectangle stands upright on the row the line names, whatever ground lies behind it: a post before the leaves, the rope
 * between two posts, which hangs level over bank and river. */
void M3dPosts(M3dWorld *w, int room, uint8_t *hangs)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughPost || l->v / kM3dNode >= w->nodes_h) continue;
        for (int y = l->y0 / kM3dNode; y < l->y1 / kM3dNode && y < w->nodes_h; y++)
            for (int x = l->x0 / kM3dNode; x < l->x1 / kM3dNode && x < w->nodes_w; x++) {
                const int i = y * w->nodes_w + x;
                /* What is wider than tall is a rope: its shadow would be a wall's. */
                if (w->cover[i]) w->high[i] = w->level[l->v / kM3dNode * w->nodes_w + x] + (float)(l->v - y * kM3dNode), hangs[i] = l->x1 - l->x0 > l->y1 - l->y0 ? kM3dSmall : kM3dFree;
            }
    }
}

/* ---- by colour: a volcano (docs/renderer/terraces.md) ---- */

static int Covers(const M3dWorld *w, const M3dRough *l, int x, int y)
{
    const int px = x * kM3dNode, py = y * kM3dNode;
    return !l->x1 || (px >= l->x0 && px < l->x1 && py >= l->y0 && py < l->y1 && x < w->nodes_w);
}

/* Pits with a painted wall: what one sees of them, dot by dot. BG1 paints their rim over them, so a node with a few dots of pit is pit below. */
enum { kMostLines = 256 };        /* of one room; the longest list has 50 */
enum { kLeastPit = 5 };          /* dots of 16: a hole in the rim's edge begins no wall */
static void PaintedPits(M3dWorld *w, const M3dRough *l, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    const int gw = w->nodes_w;
    for (int i = 0; i < gw * w->nodes_h; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        if (!Covers(w, l, x, y) || !(l->colours >> (w->bg2[cell] >> 10 & 7) & 1)) continue;
        const int over = l->colours >> (w->bg1[cell] >> 10 & 7) & 1;
        int seen = 0, own = 0;
        for (int k = 0; k < 16; k++) { const int dot = M3dWorldDot(vram, tiles1, w->bg1[cell], (x & 3) * 4 + (k & 3), (y & 3) * 4 + (k >> 2)); seen += !dot || over, own += dot && over; }
        if (seen >= kLeastPit) w->pit[i] = (uint8_t)l->v, w->pit_over[i] = own > 0, w->pits = 2;
    }
}

static int InCut(const M3dRough *l, int gx, int gy)
{
    const int x = gx * kM3dNode + kM3dNode / 2, y = gy * kM3dNode + kM3dNode / 2;
    return x + y >= l->x0 + l->y0 && x + y < l->x1 + l->y1 && x - y < l->x0 - l->y0 && x - y >= l->x1 - l->y1;
}

/* How deep the corner (x, y) of a node in a dug hole lies: a row down per row from the straight rim, to its floor. -1: the node is in none. */
float M3dDug(const M3dWorld *w, int gx, int gy, int x, int y)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(w->room, &next));) {
        if (l->kind != kRoughCut || !InCut(l, gx, gy)) continue;
        const int left = l->x0 + l->y0 - x, right = x - (l->x0 - l->y0);
        return M3dClamp((float)(y - (left > right ? left : right)), 0, l->v);
    }
    return -1;
}

/* A chasm painted nearly black, so that no colour tells where it ends: rectangles do, from north to south, each going on from what lies north of it.
 * The southern wall looks away from us. What stands on BG1 before it stays. */
void M3dGaps(M3dWorld *w, int room, uint8_t *hangs)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughGap || l->y0 < kM3dNode || l->y0 / kM3dNode > w->nodes_h) continue;
        for (int x = l->x0 / kM3dNode; x < l->x1 / kM3dNode && x < w->nodes_w; x++) {
            const int over = (l->y0 / kM3dNode - 1) * w->nodes_w + x;
            const float from = w->walk[over] ? w->level[over] : fminf(w->low[over], w->level[over]);
            for (int y = l->y0 / kM3dNode; y < l->y1 / kM3dNode && y < w->nodes_h; y++) {
                const int i = y * w->nodes_w + x;
                w->low[i] = from - fminf((float)(y * kM3dNode + 2 - l->y0), l->v), w->walk[i] = 0;
                if (!w->cover[i]) w->high[i] = w->low[i];
                hangs[i] = 0;
            }
        }
    }
}

/* A cliff that falls from a rim drawn by lines, each a piece of it from west to east, down into the dark. The ground on our side of the dark is level again. */
void M3dRavine(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, uint8_t *hangs)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughEdge) continue;
        for (int x = l->x0 / kM3dNode; x < l->x1 / kM3dNode && x < w->nodes_w; x++) {
            const float rim = (float)l->y0 + (float)(l->y1 - l->y0) * (float)(x * kM3dNode + 2 - l->x0) / (float)(l->x1 - l->x0);
            int dark = 0;
            for (int y = (int)rim / kM3dNode; y < w->nodes_h; y++) {
                const int i = y * w->nodes_w + x, cell = (y >> 2) * w->cells_w + (x >> 2);
                int none = 0;
                for (int k = 0; k < 16; k++) { const int px = (x & 3) * 4 + (k & 3), py = (y & 3) * 4 + (k >> 2); none += !M3dWorldDot(vram, tiles1, w->bg1[cell], px, py) && !M3dWorldDot(vram, tiles2, w->bg2[cell], px, py); }
                if (dark && !none) break;
                dark |= none;
                w->low[i] = w->high[i] = -M3dClamp((float)(y * kM3dNode + 2) - rim, 0, l->v), hangs[i] = 0;
            }
        }
    }
}

/* A hole dug with straight edges, turned by 45 degrees: the line gives its northern and southern corner. All that is drawn inside lies in it, but for
 * what a line calls flat: a plank across it. */
static void Dug(M3dWorld *w, int room, const M3dRough *l)
{
    const int gw = w->nodes_w;
    for (int i = 0; i < gw * w->nodes_h; i++) {
        const int cell = (i / gw >> 2) * w->cells_w + (i % gw >> 2);
        if (!InCut(l, i % gw, i / gw)) continue;
        int plank = 0, next = 0;
        for (const M3dRough *f; (f = M3dRoughOf(room, &next));) plank |= f->kind == kRoughFlat && Covers(w, f, i % gw, i / gw);
        if (!plank) w->pit[i] = (uint8_t)l->v, w->pit_over[i] = w->bg1[cell] != 0, w->pits = 2;
    }
}

/* What each node is painted as, by the room's lines. Node for node, so all threads take a part of it. */
typedef struct Paints { M3dWorld *w; const uint16_t *vram; uint32_t tiles1, tiles2; uint8_t *paint; const M3dRough *line[kMostLines]; int lines, cliffs; } Paints;
static void PaintNodes(int band, int bands, void *data)
{
    const Paints *p = data;
    M3dWorld *w = p->w;
    uint8_t *paint = p->paint;
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    for (int i = n * band / bands; i < n * (band + 1) / bands; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2), px = (x & 3) * 4, py = (y & 3) * 4;
        /* The shade's near edge belongs to the metal that throws it: its wall begins there. At the far edge the last dot is one of the edge. */
        const int last = M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], px + 3, py + 3), far = last != w->shade && M3dWorldShade(w, last);
        int one = 0, two = 0, solid = 0;
        for (int k = 0; k < 16; k++) { const int dot = M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], px + (k & 3), py + (k >> 2)); solid |= (dot != 0) << k, one += dot && dot != w->shade && !(far && M3dWorldShade(w, dot)), two += M3dWorldDot(p->vram, p->tiles2, w->bg2[cell], px + (k & 3), py + (k >> 2)) != 0; }
        const int under = two ? 1 << (w->bg2[cell] >> 10 & 7) : 0, seen = one ? 1 << (w->bg1[cell] >> 10 & 7) : under;
        w->solid[i] = (uint16_t)(one && !(under & seen) ? solid : 0xFFFF);
        for (int k = 0; k < p->lines; k++) {
            const M3dRough *l = p->line[k];
            if (!Covers(w, l, x, y)) continue;
            const int is = l->kind == kRoughRock ? kPaintRock : l->kind == kRoughThing ? kPaintThing : l->kind == kRoughPipe ? kPaintPipe : kPaintGround;
            /* Before ground of the same colours a thing is only what BG1 draws of it: the lava goes on behind Magmar's feet. */
            const int before = l->kind == kRoughThing && (paint[i] & 15) == kPaintGround;
            if (before && !one) continue;
            if (!before && (!l->colours || l->colours & under)) paint[i] = (uint8_t)((paint[i] & 0xF0) | is);
            if (!l->colours || l->colours & seen) {
                paint[i] = (uint8_t)((paint[i] & 15) | is << 4);
                if (!p->cliffs && l->v > 0) w->pit[i] = (uint8_t)l->v;
            }
        }
    }
}

int M3dPaints(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, uint8_t *paint)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h, cliffs = M3dCliffs(room) > 0;
    int next = 0, any = 0, hall = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) hall |= l->kind == kRoughHall;       /* it says the heights itself: colours there are those of a pipe or a flag */
    next = 0;
    memset(paint, 0, (size_t)n), memset(w->pit, 0, (size_t)n), memset(w->pit_over, 0, (size_t)n), w->pits = w->pipes = w->shade = w->thick = w->beneath = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) any |= !hall && l->colours && (l->kind == kRoughLow || l->kind == kRoughRock || l->kind == kRoughThing || l->kind == kRoughPipe), w->pipes |= l->kind == kRoughPipe, w->shade = l->kind == kRoughShade ? l->v : w->shade, w->thick = l->kind == kRoughRock ? l->v : w->thick, w->beneath |= l->kind == kRoughPlane;
    static Paints p;
    p.w = w, p.vram = vram, p.tiles1 = tiles1, p.tiles2 = tiles2, p.paint = paint, p.cliffs = cliffs;
    int lines = 0;
    next = 0;
    for (const M3dRough *l; lines < kMostLines && (l = M3dRoughOf(room, &next));) if (l->kind == kRoughLow || l->kind == kRoughRock || l->kind == kRoughThing || l->kind == kRoughPipe) p.line[lines++] = l;      /* those that say what a node is */
    p.lines = lines;
    if (any) M3dParallel(PaintNodes, &p);
    for (int i = 0; any && !cliffs && i < n && !w->pits; i++) w->pits = w->pit[i] > 0;
    /* The black mouth of a tunnel has the colours of the ground, but BG1 draws it, on the wall: so does the arch in the cells above it. */
    for (int i = gw; any && cliffs && i < n; i++) {
        if (paint[i] >> 4 != kPaintGround || paint[i - gw] >> 4 != kPaintWall) continue;
        int mouth = 0;
        for (int at = i; at < n && at <= i + 4 * gw && !mouth; at += 4 * gw) {
            const int cell = (at / gw >> 2) * w->cells_w + (at % gw >> 2), set = 1 << (w->bg1[cell] >> 10 & 7);
            int dots = 0;
            for (int k = 0; k < 64; k++) dots += M3dWorldDot(vram, tiles1, w->bg1[cell], k % 8 * 2, k / 8 * 2) != 0;
            if (!dots) break;
            next = 0;
            for (const M3dRough *l; (l = M3dRoughOf(room, &next));) mouth |= l->kind == kRoughLow && l->colours & set && Covers(w, l, at % gw, at / gw);
        }
        /* Or BG1 draws nothing there; then one walks in between two walls and is hidden by what BG1 has above. */
        const uint16_t word = w->collision[(i / gw >> 2) * w->cells_w + (i % gw >> 2)];
        if (!mouth && !(word & 0x1000) && (word & 15) != 15) {
            int side = 0;
            for (int s = -1; s <= 1; s += 2)
                for (int k = 1; k <= 10 && i % gw + s * k >= 0 && i % gw + s * k < gw; k++) if (paint[i + s * k] >> 4 == kPaintWall) { side++; break; }
            mouth = side == 2;
        }
        if (mouth) paint[i] = kPaintWall | kPaintWall << 4;
    }
    next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughPit) PaintedPits(w, l, vram, tiles1, tiles2); else if (l->kind == kRoughCut) Dug(w, room, l);
    return any && cliffs;
}

static float FloorOf(int room, int is, int x, int y, float tall)
{
    if (is == kPaintGround || is == kPaintThing) return 0;
    const M3dRough *ramp = M3dRampAt(room, x, y);
    int next = 0;
    if (is == kPaintPipe) {
        const int px = x * kM3dNode, py = y * kM3dNode;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughPipe && (!l->x1 || (px >= l->x0 && px < l->x1 && py >= l->y0 && py < l->y1))) return l->v;
        return 0;
    }
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughLevel && x * kM3dNode >= l->x0 && x * kM3dNode < l->x1 && y * kM3dNode >= l->y0 && y * kM3dNode < l->y1) return l->v;
    next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        enum { kWide = 20 };      /* half of the pipe that runs over it */
        const int px = x * kM3dNode + 2, py = y * kM3dNode + 2;
        if (l->kind != kRoughDip || px < l->x0 || px >= l->x1 || py < l->y0 || py >= l->y1) continue;
        const int down = l->y1 - l->y0 > l->x1 - l->x0;
        const float half = (float)(down ? l->y1 - l->y0 : l->x1 - l->x0) / 2, off = fabsf(down ? (float)py - (float)(l->y0 + l->y1) / 2 : (float)px - (float)(l->x0 + l->x1) / 2);
        return off < kWide ? tall : tall - (float)l->v * M3dClamp((half - off) / (half - kWide), 0, 1);
    }
    return ramp ? Along(ramp, x, y) : tall;
}

void M3dPaintLevels(M3dWorld *w, int room, uint8_t *paint)
{
    const float tall = M3dCliffs(room);
    for (int i = 0; i < w->nodes_w * w->nodes_h; i++) {
        const int under = paint[i] & 15, seen = w->cover[i] ? paint[i] >> 4 : under;      /* a gourd is on BG1 and no part of it */
        paint[i] = (uint8_t)(under | seen << 4);
        const int is = seen == kPaintWall || (under == kPaintGround && w->walk[i] && M3dBehindRim(w, i)) ? under : seen;      /* below, behind a rim */
        w->level[i] = is == kPaintWall ? 0 : FloorOf(room, is, i % w->nodes_w, i / w->nodes_w, tall);
        if (seen != kPaintWall && seen != kPaintThing) w->walk[i] = 1;
    }
}

float M3dWorldLevelOn(const M3dWorld *w, int x, int row, int plane)
{
    int next = 0;
    const int inside = x >= 0 && row >= 0 && x < w->w && row < w->h, passage = inside && w->collision[(row >> 4) * w->cells_w + (x >> 4)] & 0x40;
    if (plane > 0 && inside && (passage || !M3dRampAt(w->room, x / kM3dNode, row / kM3dNode)))      /* a ramp, unless one passes beneath it */
        for (const M3dRough *l; (l = M3dRoughOf(w->room, &next));) if (l->kind == kRoughPlane && l->colours == plane && Covers(w, l, x / kM3dNode, row / kM3dNode)) return l->v;
    return M3dWorldLevel(w, x, row);
}

/* The row in which a thing stands. */
static float FootOf(const M3dWorld *w, int room, int x, int y)
{
    int next = 0;
    float foot = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughThing && Covers(w, l, x, y)) foot = l->v;
    return foot;
}

static float PinOf(const M3dWorld *w, int room, int x, int y)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughFoot && Covers(w, l, x, y)) return l->v;
    return 0;
}

/* Where each part of a thing stands: its named parts in their own rows, the rest bent smoothly between them, as a rubber skin would. */
static void Feet(const M3dWorld *w, int room, const uint8_t *paint, float *foot)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    int pins = 0;
    for (int i = 0; i < n; i++) {
        foot[i] = 0;
        if (paint[i] >> 4 != kPaintThing && (paint[i] & 15) != kPaintThing) continue;
        const float pin = PinOf(w, room, i % gw, i / gw);
        foot[i] = pin > 0 ? pin : FootOf(w, room, i % gw, i / gw), pins += pin > 0;
    }
    for (int turn = 0; pins && turn < 600; turn++) {
        float most = 0;
        for (int k = 0; k < n; k++) {
            const int i = turn & 1 ? n - 1 - k : k, x = i % gw;
            if (foot[i] <= 0 || PinOf(w, room, x, i / gw) > 0) continue;
            const int near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < n ? i + gw : -1 };
            float sum = 0;
            int all = 0;
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && foot[near[d]] > 0) sum += foot[near[d]], all++;
            if (!all) continue;
            const float is = foot[i] + (sum / (float)all - foot[i]) * 1.6f;
            most = fmaxf(most, fabsf(is - foot[i])), foot[i] = is;
        }
        if (most < 0.05f) break;
    }
}

/* What is round is painted round: the light runs from its dark edge to the bright line along its middle. So the paint says the form. A thing swells
 * besides, the more the farther a place is from its outline. */
static void Round(M3dWorld *w, const uint8_t *paint, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    float most[8] = { 1, 1, 1, 1, 1, 1, 1, 1 };
    for (int c = 0; c < 128; c++) most[c >> 4] = fmaxf(most[c >> 4], (float)(cgram[c] >> 5 & 31));
    float *far = malloc((size_t)n * sizeof *far);
    for (int i = 0; far && i < n; i++) far[i] = paint[i] >> 4 == kPaintThing ? 1e4f : 0;
    for (int turn = 0; far && turn < 2; turn++)
        for (int k = 0; k < n; k++) {
            const int i = turn ? n - 1 - k : k, x = i % gw, y = i / gw, s = turn ? 1 : -1;
            if (far[i] <= 0) continue;
            const int inx = x + s >= 0 && x + s < gw, iny = y + s >= 0 && y + s < gh;
            if (inx) far[i] = fminf(far[i], far[i + s] + 4);
            if (iny) far[i] = fminf(far[i], far[i + s * gw] + 4);
            if (inx && iny) far[i] = fminf(far[i], far[i + s * gw + s] + 5.6f);
            if (iny && x - s >= 0 && x - s < gw) far[i] = fminf(far[i], far[i + s * gw - s] + 5.6f);
        }
    for (int i = 0; i < n; i++) {
        const int gx = i % gw, gy = i / gw;
        int is = 0, all = 0;
        float light = 0, in = 1e4f;
        for (int k = 0; k < 4; k++) {
            const int x = gx - (k & 1), y = gy - (k >> 1), at = y * gw + x;
            if (x < 0 || y < 0) { in = 0; continue; }
            if (far) in = fminf(in, far[at]);
            if (paint[at] >> 4 == kPaintPipe || paint[at] >> 4 == kPaintThing) is = is == kPaintThing ? is : paint[at] >> 4;
        }
        w->relief[i] = 0;
        if (!is) continue;
        for (int k = 0; k < 16; k++) {
            const int px = gx * kM3dNode - 2 + (k & 3), py = gy * kM3dNode - 2 + (k >> 2), cell = (py >> 4) * w->cells_w + (px >> 4);
            if (px < 0 || py < 0) continue;
            int dot = M3dWorldDot(vram, tiles1, w->bg1[cell], px & 15, py & 15);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], px & 15, py & 15);
            light += (float)(cgram[dot] >> 5 & 31) / most[dot >> 4 & 7], all++;
        }
        const float dark = all ? 1 - fminf(1, light / (float)all) : 1, bulge = sqrtf(1 - dark * dark);
        w->relief[i] = is == kPaintPipe ? 2 * kPipe * bulge : kSwell * sqrtf(in) + kPipe * bulge * fminf(1, in / 8);
    }
    free(far);
}

/* Every wall stands upright on what lies south of it: a pixel up per pixel of the picture, and no slope at its sides. It ends at the rock above it,
 * or as high as a line lets it be. */
static void Upright(const M3dWorld *w, int room, const uint8_t *paint, int half, const float *cap, const float *feet, float *out)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    const float tall = M3dCliffs(room);
    for (int x = 0; x < gw; x++) {
        int foot = gh;           /* the first row south of this wall */
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x, is = paint[i] >> half & 15;
            if (is == kPaintThing) { out[i] = fmaxf(0, feet[i] - (float)(y * kM3dNode)), foot = y; continue; }
            if (is == kPaintWall) { out[i] = fminf((y + 1 < gh ? out[i + gw] : 0) + kM3dNode, cap[i]); continue; }
            out[i] = FloorOf(room, is, x, y, tall) - (is == kPaintPipe ? kPipe : 0);      /* its edge: the rest is round */
            if (is == kPaintRock) for (int k = y + 1; k < foot; k++) out[k * gw + x] = fminf(out[k * gw + x], out[i]);
            foot = y;
        }
    }
}

void M3dPaintSheets(M3dWorld *w, int room, const uint8_t *paint, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    float *cap = malloc((size_t)n * sizeof *cap), *feet = malloc((size_t)n * sizeof *feet);
    if (!cap || !feet) { free(cap); free(feet); return; }
    Feet(w, room, paint, feet);
    Round(w, paint, vram, tiles1, tiles2, cgram);
    const M3dRough *line[kMostLines];
    const float cliffs = M3dCliffs(room);
    int lines = 0, next = 0;
    for (const M3dRough *l; lines < kMostLines && (l = M3dRoughOf(room, &next));) if (l->kind == kRoughTall) line[lines++] = l;
    for (int half = 0; half <= 4; half += 4) {
        for (int i = 0; i < n; i++) {
            const int cell = (i / gw >> 2) * w->cells_w + (i % gw >> 2), set = 1 << ((half && w->cover[i] ? w->bg1 : w->bg2)[cell] >> 10 & 7);
            cap[i] = cliffs;
            for (int k = 0; k < lines; k++) if (Covers(w, line[k], i % gw, i / gw) && (!line[k]->colours || line[k]->colours & set)) cap[i] = line[k]->v;
        }
        Upright(w, room, paint, half, cap, feet, half ? w->high : w->low);
    }
    for (int i = 0; i < n; i++) w->low[i] = w->cover[i] ? fminf(w->low[i], w->high[i]) : w->high[i], w->high[i] = w->cover[i] ? w->high[i] : w->low[i], w->edged[i] = (uint8_t[]){ 1, 0, 3, 2, 4 }[paint[i] >> 4];
    for (int i = 0; i < n; i++) {
        if (w->edged[i] != 4 || !w->cover[i]) continue;
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        int dots = 0;
        for (int k = 0; k < 16; k++) dots += M3dWorldDot(vram, tiles1, w->bg1[cell], (x & 3) * 4 + (k & 3), (y & 3) * 4 + (k >> 2)) != 0;
        if (dots < 9) w->edged[i] = 6;
    }
    free(cap);
    free(feet);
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
