/*
 * 3D maps: a giant that lies in a room (docs/renderer/giants.md). Its colours say which pixels are its own, lines of soe_maps3d_rough.inc how its
 * parts are built, and here they get their form:
 *   a shell   domed from side to side, higher along its back, its plates and thorns raised where the paint is bright;
 *   a leg     a hollow tube high over the ground: a floor, a ribbed wall behind it, the hide in front and over the joints;
 *   a limb    the same hide, on a slope.
 * And the rocks such a room is made of, by colour too: what is light is a top, what is dark is a face.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kLayers = 2, kGround = 0, kRockTop, kRockFace, kHide, kShade, kThingOn, kNothing };
enum { kFringe = 16, kRibs = 32 };      /* rows of a leg: down to here the edge of its hide, down to here the wall in it; then its floor */
#define kUp 3.8f                 /* a front is almost upright: a pixel up per row, or it would fold over */
#define kPlates 9.0f             /* how far bright paint rises over dark */
#define kSwells 5.2f             /* a leg's hide swells with the root of the distance to its outline */
#define kTopLight 5.7f           /* brightness (0 to 31) from which rock is a top */

typedef struct Giant {
    M3dWorld *w;
    int gw, gh, n;
    uint8_t *is[kLayers];        /* per node, BG1 and BG2: what the paint is */
    float *light;                /* per node: how bright what one sees is, 0 to 1 of the hide's brightest */
    float *rock, *far, *out;
} Giant;

static const M3dRough *LineAt(int room, int kind, int px, int py)
{
    int next = 0;
    const M3dRough *found = NULL;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kind && px >= l->x0 && px < l->x1 && py >= l->y0 && py < l->y1) found = l;
    return found;
}

enum { kTube = 64 };             /* rows of a leg's tube; what its line covers further south is the hide of its foot */

/* The leg whose tube is at a node. Beside it, in the shadow it throws, is the body. */
static const M3dRough *TubeAt(const Giant *g, int room, int i)
{
    const int px = i % g->gw * kM3dNode, py = i / g->gw * kM3dNode;
    int next = 0;
    if (g->is[0][i] == kShade) return NULL;
    for (const M3dRough *q; (q = M3dRoughOf(room, &next));) {
        if (q->kind != kRoughLeg || px < q->x0 || px >= q->x1 || py < q->y0 || py >= q->y0 + kTube) continue;
        /* From the body outwards: before the first hide of the leg one is still on the body. */
        const int east = LineAt(room, kRoughShell, q->x0, py) != NULL, step = east ? 1 : -1;
        for (int x = (east ? q->x0 : q->x1 - 1) / kM3dNode, row = i / g->gw * g->gw;; x += step) {
            if (g->is[0][row + x] == kHide) return q;
            if (row + x == i) return NULL;
        }
    }
    return NULL;
}

/* What each layer paints in a node: by its palette, rock by its light. */
static void Read(Giant *g, int hide, int rocks, const uint16_t *vram, const uint32_t tiles[kLayers], const uint16_t *cgram)
{
    const M3dWorld *w = g->w;
    float most = 1;
    float *bright[kLayers] = { calloc((size_t)g->n, sizeof(float)), calloc((size_t)g->n, sizeof(float)) };
    for (int c = 1; c < 16; c++) most = fmaxf(most, (float)(cgram[hide * 16 + c] >> 5 & 31));
    for (int i = 0; bright[0] && bright[1] && i < g->n; i++) {
        const int x = i % g->gw, y = i / g->gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        for (int k = 0; k < kLayers; k++) {
            const uint16_t word = (k ? w->bg2 : w->bg1)[cell];
            const int palette = word >> 10 & 7;
            int dots = 0, dark = 0;
            float sum = 0;
            for (int d = 0; d < 16; d++) {
                const int dot = M3dWorldDot(vram, tiles[k], word, (x & 3) * 4 + (d & 3), (y & 3) * 4 + (d >> 2)), green = cgram[dot] >> 5 & 31;
                if (!dot) continue;
                dots++, sum += (float)green, dark += green <= 2;
            }
            bright[k][i] = dots ? sum / (float)dots : 0;
            g->is[k][i] = !dots || (!k && !w->cover[i]) ? kNothing : palette == hide ? (dark >= 15 || (dots < 16 && dark == dots) ? kShade : kHide) : rocks >> palette & 1 ? kRockFace : k ? kGround : palette == 1 ? kGround : kThingOn;
        }
        const int seen = g->is[0][i] != kNothing ? 0 : 1;
        g->light[i] = g->is[seen][i] == kHide || g->is[seen][i] == kShade ? bright[seen][i] / most : 0;
    }
    /* One stone more or less says nothing: the light of the rock round about does. */
    for (int k = 0; bright[0] && bright[1] && k < kLayers; k++)
        for (int i = 0; i < g->n; i++) {
            if (g->is[k][i] != kRockFace) continue;
            float sum = 0;
            int all = 0;
            for (int y = i / g->gw - 1; y <= i / g->gw + 1; y++)
                for (int x = i % g->gw - 1; x <= i % g->gw + 1; x++) {
                    if (x < 0 || y < 0 || x >= g->gw || y >= g->gh) continue;
                    const int a = y * g->gw + x, one = g->is[0][a] == kRockFace || g->is[0][a] == kRockTop ? 0 : 1, is = g->is[one][a];
                    if (is == kRockFace || is == kRockTop) sum += bright[one][a], all++;
                }
            if (all && sum / (float)all >= kTopLight) g->is[k][i] = kRockTop;
        }
    free(bright[0]);
    free(bright[1]);
}

static int IsRock(int is) { return is == kRockTop || is == kRockFace; }

/* The rock one sees at a node, whatever thing stands on it; kNothing for none. */
static int Rock(const Giant *g, int i)
{
    if (IsRock(g->is[0][i])) return g->is[0][i];
    return g->is[0][i] != kGround && IsRock(g->is[1][i]) ? g->is[1][i] : kNothing;
}

/* Tops one can walk to are a plateau, `tall` over the ground; the others lie as much higher again. A face stands upright on what is south of it. */
static void Rocks(Giant *g, float tall)
{
    const int gw = g->gw, gh = g->gh;
    int *todo = malloc((size_t)g->n * sizeof *todo);
    for (int i = 0; i < g->n; i++) g->rock[i] = -1;
    for (int start = 0; todo && start < g->n; start++) {
        if (Rock(g, start) != kRockTop || g->rock[start] >= 0) continue;
        int end = 1, walked = 0;
        todo[0] = start, g->rock[start] = 0;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < g->n ? i + gw : -1 };
            walked += g->w->walk[i];
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && g->rock[near[d]] < 0 && Rock(g, near[d]) == kRockTop) g->rock[near[d]] = 0, todo[end++] = near[d];
        }
        /* A few light stones in a face are no top. */
        for (int k = 0; k < end; k++) g->rock[todo[k]] = end < 24 || (walked * 8 <= end && end < 200) ? -2 : walked * 8 > end ? tall : 2 * tall;
    }
    free(todo);
    for (int x = 0; x < gw; x++)
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            if (g->rock[i] >= 0 || Rock(g, i) == kNothing) continue;
            int top = y;
            while (top >= 0 && g->rock[top * gw + x] < 0 && Rock(g, top * gw + x) != kNothing) top--;
            const int south = i + gw < g->n ? i + gw : i, over = top >= 0 && g->rock[top * gw + x] >= 0;
            const float base = g->rock[south] >= 0 ? g->rock[south] : 0, cap = over && g->rock[top * gw + x] > base ? g->rock[top * gw + x] : base + (base < tall ? tall : 0);
            const int hidden = g->is[0][south] == kHide || g->is[1][south] == kHide;       /* its foot is behind the giant */
            for (int r = y; r > top; r--) {
                const float up = hidden ? cap - (float)((r - top - 1) * kM3dNode) : base + (float)((y + 1 - r) * kM3dNode);
                g->rock[r * gw + x] = M3dClamp(up, 0, cap);
            }
            y = top + 1;
        }
}

/* ---- the shell ---- */

/* How wide a shell is in each row: from its paint, but not where a leg lies over it. */
static void Width(const Giant *g, int room, const M3dRough *l, float *west, float *east)
{
    const int y0 = l->y0 / kM3dNode, y1 = l->y1 / kM3dNode, x0 = l->x0 / kM3dNode, x1 = l->x1 / kM3dNode;
    float a[512], b[512];
    int known = -1;
    for (int y = y0; y < y1 && y - y0 < 512; y++) {
        a[y - y0] = -1;
        int next = 0, leg = 0;
        for (const M3dRough *q; (q = M3dRoughOf(room, &next));) leg |= q->kind == kRoughLeg && y * kM3dNode >= q->y0 && y * kM3dNode < q->y0 + 64;
        int first = -1, last = -1;
        for (int x = x0; !leg && x < x1; x++) if (g->is[0][y * g->gw + x] == kHide || g->is[1][y * g->gw + x] == kHide) first = first < 0 ? x : first, last = x;
        if (first >= 0) a[y - y0] = (float)first, b[y - y0] = (float)(last + 1);
        else if (known >= 0) a[y - y0] = a[known], b[y - y0] = b[known];
        if (a[y - y0] < 0) continue;
        if (known < 0) for (int k = 0; k < y - y0; k++) a[k] = a[y - y0], b[k] = b[y - y0];
        known = y - y0;
    }
    for (int y = 0; y < y1 - y0; y++) {
        float sa = 0, sb = 0, all = 0;
        for (int k = y - 5; k <= y + 5; k++) if (k >= 0 && k < y1 - y0 && known >= 0) sa += a[k], sb += b[k], all++;
        west[y0 + y] = all > 0 ? sa / all : 0, east[y0 + y] = all > 0 ? sb / all : 0;
    }
}

/* Each part of the body: a dome across, and along the back it starts lower and ends with a round front. */
static void Shells(Giant *g, int room)
{
    float *west = calloc((size_t)g->gh, sizeof *west), *east = calloc((size_t)g->gh, sizeof *east);
    int next = 0;
    for (const M3dRough *l; west && east && (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughShell) continue;
        Width(g, room, l, west, east);
        const int y0 = l->y0 / kM3dNode, y1 = l->y1 / kM3dNode;
        for (int y = y0; y < y1; y++)
            for (int x = l->x0 / kM3dNode; x < l->x1 / kM3dNode; x++) {
                const int i = y * g->gw + x, px = x * kM3dNode, py = y * kM3dNode;
                if ((g->is[0][i] != kHide && g->is[1][i] != kHide) || (g->is[0][i] == kHide && LineAt(room, kRoughLeg, px, py)) || TubeAt(g, room, i) || east[y] <= west[y]) continue;
                const float half = (east[y] - west[y]) / 2, u = M3dClamp(((float)x + 0.5f - west[y]) / half - 1, -1, 1), along = (float)(y - y0) / (float)(y1 - y0);
                const float dome = sqrtf(1 - u * u), back = 0.80f + 0.20f * sinf(fminf(along * 2.2f, 1.5708f));
                g->out[i] = fmaxf(1, l->v * powf(dome, 0.85f) * back);
            }
    }
    free(west);
    free(east);
    /* Its front comes down to the ground upright, over a gate in it too: between the lowest rows on either side. */
    next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughShell) continue;
        const int x0 = l->x0 / kM3dNode, x1 = l->x1 / kM3dNode, y0 = l->y0 / kM3dNode, y1 = l->y1 / kM3dNode;
        int foot[512], left[512];
        for (int x = x0; x < x1 && x - x0 < 512; x++) {
            foot[x - x0] = 0;
            for (int y = y0; y < y1; y++) if (g->out[y * g->gw + x] >= 0) foot[x - x0] = y + 1;
            left[x - x0] = x > x0 && left[x - x0 - 1] > foot[x - x0] ? left[x - x0 - 1] : foot[x - x0];
        }
        for (int x = x1 - 1, right = 0; x >= x0; x--) {
            right = foot[x - x0] > right ? foot[x - x0] : right;
            const int end = left[x - x0] < right ? left[x - x0] : right;
            if (end >= y1 - 4 || end < y1) for (int y = y0; y < end; y++) {
                const int i = y * g->gw + x, next_south = y1 * g->gw + x;
                const int goes_on = end == y1 && next_south < g->n && g->out[next_south] >= 0;      /* the next part of the body */
                if (g->out[i] >= 0 && !goes_on) g->out[i] = fminf(g->out[i], (float)(end - y) * kUp);
            }
        }
    }
}

/* ---- the legs ---- */

/* How far a place of a leg's hide is from its outline, in pixels. */
static void Far(Giant *g, int room)
{
    const int gw = g->gw, gh = g->gh;
    for (int i = 0; i < g->n; i++) g->far[i] = g->is[0][i] == kHide && g->out[i] < 0 ? 1e4f : 0;
    (void)room;
    for (int turn = 0; turn < 2; turn++)
        for (int k = 0; k < g->n; k++) {
            const int i = turn ? g->n - 1 - k : k, x = i % gw, y = i / gw, s = turn ? 1 : -1;
            if (g->far[i] <= 0) continue;
            const int inx = x + s >= 0 && x + s < gw, iny = y + s >= 0 && y + s < gh;
            if (inx) g->far[i] = fminf(g->far[i], g->far[i + s] + 4);
            if (iny) g->far[i] = fminf(g->far[i], g->far[i + s * gw] + 4);
            if (inx && iny) g->far[i] = fminf(g->far[i], g->far[i + s * gw + s] + 5.6f);
            if (iny && x - s >= 0 && x - s < gw) g->far[i] = fminf(g->far[i], g->far[i + s * gw - s] + 5.6f);
        }
}

/* Ground that is no rock: down in the mud, on a slope that climbs to the north, or on a plateau. */
static float Ground(const Giant *g, int room, int i)
{
    const int px = i % g->gw * kM3dNode, py = i / g->gw * kM3dNode;
    const M3dRough *slope = LineAt(room, kRoughRamp, px, py), *level = LineAt(room, kRoughLevel, px, py);
    return slope ? (float)(slope->v * (slope->y1 - py)) / (float)(slope->y1 - slope->y0) : level ? level->v : 0;
}

/* The floor a leg's hide lies over: a tube's, a slope's, or whatever is there. */
static float FloorOf(const Giant *g, int room, int i)
{
    const int px = i % g->gw * kM3dNode, py = i / g->gw * kM3dNode;
    const M3dRough *l = LineAt(room, kRoughLeg, px, py), *limb = LineAt(room, kRoughLimb, px, py);
    if (limb) return (float)limb->v * M3dClamp((float)(px - limb->x0) / (float)(limb->x1 - limb->x0), 0, 1);
    return l ? l->v : IsRock(g->is[1][i]) && g->rock[i] >= 0 ? g->rock[i] : 0;
}

int M3dGiant(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *hangs)
{
    int next = 0, hide = -1, rocks = 0;
    float tall = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughGiant) hide = l->x0, rocks = l->y0, tall = l->v;
    next = 0;
    if (hide < 0 || w->apart) return 0;
    /* While a room changes, its number is new and the map in memory may still be the smaller one before. */
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughShell && (l->x1 > w->w || l->y1 > w->h)) return 0;
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    const uint32_t tiles[kLayers] = { tiles1, tiles2 };
    Giant g = { w, gw, w->nodes_h, n, { malloc((size_t)n), malloc((size_t)n) }, malloc((size_t)n * sizeof(float)), malloc((size_t)n * sizeof(float)),
                malloc((size_t)n * sizeof(float)), malloc((size_t)n * sizeof(float)) };
    const int good = g.is[0] && g.is[1] && g.light && g.rock && g.far && g.out;
    if (good) {
        Read(&g, hide, rocks, vram, tiles, cgram);
        Rocks(&g, tall);
        for (int i = 0; i < n; i++) g.out[i] = -1;
        Shells(&g, room);
        Far(&g, room);
        for (int i = n - 1; i >= 0; i--) {
            const int x = i % gw, px = x * kM3dNode, py = i / gw * kM3dNode, one = g.is[0][i], two = g.is[1][i];
            const float under = IsRock(two) && g.rock[i] >= 0 ? g.rock[i] : two == kGround ? Ground(&g, room, i) : 0;
            float relief = 0;
            for (int k = 0; k < 9; k++) {
                const int ax = x + k % 3 - 1, ay = i / gw + k / 3 - 1;
                if (ax >= 0 && ay >= 0 && ax < gw && ay < g.gh) relief += g.light[ay * gw + ax] * (float)((k % 3 == 1 ? 2 : 1) * (k / 3 == 1 ? 2 : 1)) / 16;
            }
            /* The floor below, and what one stands on. */
            const M3dRough *leg = TubeAt(&g, room, i);
            const int row = leg ? py - leg->y0 : 0;
            /* The rocks round about are soe_maps3d_stone.c's; the giant is drawn whole, without upright edges. */
            if (w->edges == 2) {
                if (one != kHide && one != kShade && two != kHide && two != kShade && g.out[i] < 0) continue;
                w->edged[i] = 8;
            }
            w->level[i] = under;
            if (two == kHide || two == kShade) w->level[i] = FloorOf(&g, room, i);
            w->low[i] = w->level[i];
            if (leg && two == kHide && row < kRibs) w->low[i] += (float)(kRibs - row);
            if (g.out[i] >= 0) {
                const int s = i + gw;
                const float thorn = one == kHide ? 5 : 0, h = g.out[i] + kPlates * relief * fminf(1, g.out[i] / 16) + thorn * fminf(1, g.out[i] / 30);
                g.out[i] = s < n && g.out[s] >= 0 ? fminf(h, g.out[s] + kUp) : h;
                w->low[i] = w->high[i] = g.out[i], hangs[i] = 0;
                if (w->walk[i]) w->level[i] = g.out[i];
                if (one != kHide && one != kNothing && one != kShade) w->high[i] = w->low[i];
                continue;
            }
            if (one == kHide) {
                /* The hide of a leg: round, and its front goes down to the floor it lies over. */
                const float floor = FloorOf(&g, room, i), wall = leg && row < kRibs ? w->low[i] : 0;
                float h = floor + kSwells * sqrtf(g.far[i]) + kPlates * 0.7f * relief;
                const int s = i + gw;
                if (s < n) h = fminf(h, (g.is[0][s] == kHide && g.out[s] < 0 ? w->high[s] : floor) + kUp);
                w->high[i] = fmaxf(h, wall + 1), hangs[i] = 0;
                if (w->low[i] > w->high[i]) w->low[i] = w->high[i];
                continue;
            }
            /* BG2 may go on with the ground behind a rim. It comes up with the rim, or a gap opens beside it. */
            if (IsRock(one)) { w->high[i] = w->low[i] = g.rock[i] >= 0 ? g.rock[i] : 0, hangs[i] = 0; continue; }
            if (one == kThingOn && IsRock(two)) {
                int foot = i;
                while (foot + gw < n && g.is[0][foot + gw] == kThingOn) foot += gw;
                const int south = foot + gw < n ? foot + gw : foot;       /* it stands on what is before it */
                const float base = g.rock[south] >= 0 ? g.rock[south] : 0;
                w->high[i] = fmaxf(w->low[i], base + fminf(40, (float)((foot - i) / gw + 1) * kM3dNode)), hangs[i] = 0;
                continue;
            }
            if (one == kThingOn) continue;
            w->high[i] = w->low[i], hangs[i] = 0;
        }
    }
    for (int k = 0; k < kLayers; k++) free(g.is[k]);
    free(g.light);
    free(g.rock);
    free(g.far);
    free(g.out);
    return good;
}
