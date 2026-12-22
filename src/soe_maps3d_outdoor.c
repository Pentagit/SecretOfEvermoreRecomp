/*
 * 3D maps, outdoors (docs/renderer/README.md §6): ground that rises where nobody can walk, leaves hanging over it, and a
 * round hut. Ground and leaves are the picture itself, lifted along the line of sight: a pixel of row v raised by h moves
 * to z = v + h. The game's own camera cannot tell; the height only decides what moves when the camera has depth.
 */
#include "soe_maps3d_model.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kGrid = 4, kTurn = 64 };

typedef struct Field { int w, h; float *v; } Field;

static float At(const Field *f, float x, float y)
{
    const int ix = (int)M3dClamp(roundf(x), 0, (float)f->w - 1), iy = (int)M3dClamp(roundf(y), 0, (float)f->h - 1);
    return f->v[(size_t)iy * (size_t)f->w + (size_t)ix];
}

static void Pull(Field *f, int x, int y, int dx, int dy, float step)
{
    if (x + dx < 0 || x + dx >= f->w || y + dy < 0 || y + dy >= f->h) return;
    float *here = &f->v[y * f->w + x];
    *here = fminf(*here, f->v[(y + dy) * f->w + x + dx] + step);
}

/* Distance in pixels to the nearest set pixel (two chamfer passes, good to a few per cent). */
static void DistanceTo(Field *f, const uint8_t *set)
{
    const float diagonal = 1.41421356f;
    for (int i = 0; i < f->w * f->h; i++) f->v[i] = set[i] ? 0 : 1e6f;
    for (int y = 0; y < f->h; y++)
        for (int x = 0; x < f->w; x++) {
            Pull(f, x, y, -1, 0, 1); Pull(f, x, y, 0, -1, 1); Pull(f, x, y, -1, -1, diagonal); Pull(f, x, y, 1, -1, diagonal);
        }
    for (int y = f->h - 1; y >= 0; y--)
        for (int x = f->w - 1; x >= 0; x--) {
            Pull(f, x, y, 1, 0, 1); Pull(f, x, y, 0, 1, 1); Pull(f, x, y, 1, 1, diagonal); Pull(f, x, y, -1, 1, diagonal);
        }
}

/* Share of set pixels in the (2r+1) x (2r+1) box around each pixel. */
static int BoxShare(Field *f, const uint8_t *set, int r)
{
    const int w = f->w, h = f->h, row = w + 1;
    int *sum = calloc((size_t)row * (size_t)(h + 1), sizeof *sum);
    if (!sum) return 0;
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            sum[(y + 1) * row + x + 1] = set[y * w + x] + sum[y * row + x + 1] + sum[(y + 1) * row + x] - sum[y * row + x];
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const int x0 = x > r ? x - r : 0, x1 = x + r + 1 < w ? x + r + 1 : w, y0 = y > r ? y - r : 0, y1 = y + r + 1 < h ? y + r + 1 : h;
            f->v[y * w + x] = (float)(sum[y1 * row + x1] - sum[y0 * row + x1] - sum[y1 * row + x0] + sum[y0 * row + x0]) / (float)((x1 - x0) * (y1 - y0));
        }
    free(sum);
    return 1;
}

/* Everything the shapes need to know per pixel. */
typedef struct Ground { Field rise, cover, inside, wall; uint8_t *leaves; int has_leaves; } Ground;

static int Measure(Ground *g, const M3dScene *s, const M3dProfile *p)
{
    const size_t n = M3dPixels(s);
    uint8_t *set = malloc(n), *leaves = malloc(n);
    Field *all[4] = { &g->rise, &g->cover, &g->inside, &g->wall };
    int ok = set && leaves;
    for (int i = 0; i < 4; i++) {
        *all[i] = (Field){ s->w, s->h, malloc(n * sizeof(float)) };
        ok = ok && all[i]->v;
    }
    g->leaves = leaves;
    if (ok) {
        /* The low ground: where the Boy can stand, and everything of the path's colour around it. Where nothing is drawn
         * the artist left out what the building hides. */
        for (size_t o = 0; o < n; o++) {
            const int dot = s->dots2[o];
            set[o] = !dot || ((dot >> 4) == p->ground.row && (p->ground.colours >> (dot & 15) & 1));
        }
        ok = BoxShare(&g->cover, set, 4);
        for (int y = 0; y < s->h; y++)
            for (int x = 0; x < s->w; x++) set[y * s->w + x] = M3dOpen(s, x, y) || g->cover.v[y * s->w + x] > 0.45f;
        DistanceTo(&g->rise, set);
        /* And the other way round: how near the low ground is to the bank. */
        for (size_t o = 0; o < n; o++) set[o] = g->rise.v[o] > 0;
        DistanceTo(&g->wall, set);
        /* A bank at the edge, then a slow rise; never steeper than a pixel per pixel, or the picture folds over itself. */
        for (size_t o = 0; o < n; o++) {
            const float d = g->rise.v[o];
            g->rise.v[o] = p->rise.bank * M3dSmoothstep(d / p->rise.over) + M3dClamp((d - p->rise.over) * 0.25f, 0, p->rise.beyond);
        }
        g->has_leaves = 0;
        for (int y = 0; y < s->h; y++)
            for (int x = 0; x < s->w; x++) {
                const int part = s->part_of[(y >> 4) * s->cells_w + (x >> 4)] - 1;
                const int leaf = part >= 0 && s->part[part].kind == kPartMask && s->dots1[y * s->w + x];
                leaves[y * s->w + x] = (uint8_t)leaf;
                set[y * s->w + x] = (uint8_t)!leaf;
                g->has_leaves |= leaf;
            }
        ok = ok && BoxShare(&g->cover, leaves, 8);
        DistanceTo(&g->inside, set);
    }
    free(set);
    return ok;
}

static M3dVertex GroundPoint(const Ground *g, const M3dProfile *p, float x, float v)
{
    const float h = At(&g->rise, x, v), z = v + h;
    const float under = g->has_leaves ? At(&g->cover, x, z - p->canopy.height) : 0;
    const float d = hypotf((x - p->building.x) / p->building.radius, (z - p->building.base) / (p->building.radius * p->building.squash));
    /* The step has to be seen, it says "no way through": dark where the bank meets the path, on both sides, lit towards
     * the crest. Dark on the bank's side alone reads the other way round, as a raised path and its shadow. */
    const float bank = h < 0.2f ? 0.6f + 0.4f * M3dSmoothstep(At(&g->wall, x, v) / 16)
                                : 0.6f + 0.45f * M3dSmoothstep(h / p->rise.bank);
    return (M3dVertex){ x, h, z, x, v, (1 - 0.45f * under) * (0.5f + 0.5f * M3dSmoothstep((d - 0.95f) / 0.6f)) * bank };
}

static M3dVertex LeafPoint(const Ground *g, const M3dProfile *p, float x, float v)
{
    const float h = p->canopy.height + fminf(p->canopy.rise, At(&g->inside, x, v) * 0.5f);
    return (M3dVertex){ x, h, v + h, x, v, 1 };
}

typedef M3dVertex SheetPoint(const Ground *g, const M3dProfile *p, float x, float v);

static void Sheet(M3dModel *m, const M3dScene *s, const Ground *g, const M3dProfile *p, int texture, SheetPoint *at, const uint8_t *drawn)
{
    M3dBeginMesh(m, texture, 0);
    for (int v = 0; v < s->h; v += kGrid)
        for (int x = 0; x < s->w; x += kGrid) {
            int any = !drawn;
            for (int k = 0; !any && k < kGrid * kGrid; k++) any = drawn[(v + k / kGrid) * s->w + x + k % kGrid];
            if (!any) continue;
            const float x0 = (float)x, x1 = (float)(x + kGrid), v0 = (float)v, v1 = (float)(v + kGrid);
            M3dQuad(m, at(g, p, x0, v0), at(g, p, x1, v0), at(g, p, x1, v1), at(g, p, x0, v1));
        }
}

/* The terrain, and where the building hid it the nearest drawn pixel to the side, whole tiles away. */
static void GroundTexture(M3dTexture *t, const M3dScene *s)
{
    const int32_t bg2 = (int32_t)(kM3dBg2 * M3dPixels(s));
    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < s->w; x++) {
            const uint8_t *row = s->dots2 + (size_t)y * (size_t)s->w;
            int from = row[x] ? x : -1;
            for (int step = 16; from < 0 && step < s->w; step += 16) {
                if (x - step >= 0 && row[x - step]) from = x - step;
                else if (x + step < s->w && row[x + step]) from = x + step;
            }
            if (from >= 0) t->source[y * s->w + x] = bg2 + y * s->w + from;
        }
}

static M3dVertex Ring(const M3dProfile *p, float r, float y, int k, float light)
{
    const float a = (float)k / kTurn * 6.2831853f;
    const float x = p->building.x + r * sinf(a), z = p->building.base + r * p->building.squash * cosf(a);
    return (M3dVertex){ x, y, z, x, z - y, light };
}

static void Band(M3dModel *m, const M3dProfile *p, float r0, float y0, float l0, float r1, float y1, float l1)
{
    for (int k = 0; k < kTurn; k++) {
        const M3dVertex a = Ring(p, r0, y0, k, l0), b = Ring(p, r0, y0, k + 1, l0), c = Ring(p, r1, y1, k + 1, l1), d = Ring(p, r1, y1, k, l1);
        M3dTriangle(m, a, c, b);
        M3dTriangle(m, a, d, c);
    }
}

static float HalfWidth(const M3dScene *s, int part, float middle, int row)
{
    float r = 0;
    for (int x = s->part[part].x0; x <= s->part[part].x1; x++)
        if (M3dHasDot(s, part, x, row)) r = fmaxf(r, fabsf((float)x + 0.5f - middle) + 0.5f);
    return r;
}

static float WallLight(const M3dProfile *p, float y)
{
    return 1 - 0.55f * M3dSmoothstep((y - p->building.eaves + p->building.fringe + 14) / 14);
}

/* A drum with a bowl of straw on it: circles flattened as drawn, the middle on the ground at (x, base). */
static void Building(M3dModel *m, const M3dScene *s, const M3dProfile *p, int part)
{
    const M3dPart *q = &s->part[part];
    const int t = M3dAddTexture(m, q->x0, q->y0, q->x1 - q->x0 + 1, q->y1 - q->y0 + 1);
    if (t < 0) return;
    for (int y = q->y0; y <= q->y1; y++)
        for (int x = q->x0; x <= q->x1; x++)
            if (M3dHasDot(s, part, x, y)) m->texture[t].source[(y - q->y0) * m->texture[t].w + x - q->x0] = y * s->w + x;
    M3dBeginMesh(m, t, 1);
    /* The wall reaches a little into the ground, where roots hang over its foot, and is dark under the eaves. */
    const float drum = p->building.radius + p->building.ivy, eaves = p->building.eaves, over = p->building.overhang;
    for (float y = -p->building.roots; y < eaves; y += 4) {
        const float up = fminf(eaves, y + 4);
        Band(m, p, drum, y, WallLight(p, y), drum, up, WallLight(p, up));
    }
    /* Straw hanging from the eaves, then the bowl: the outline is the radius at each height. */
    const float top = p->building.base - (float)q->y0;
    Band(m, p, over, eaves - p->building.fringe, 0.85f, over, eaves, 1);
    float r = over;
    for (float y = eaves; y < top; y += 2) {
        const float next = fminf(top, y + 2);
        const float nr = next >= top ? 0 : fminf(r, HalfWidth(s, part, p->building.x, (int)roundf(p->building.base - next)));
        Band(m, p, r, y, 1, nr, next, 1);
        r = nr;
    }
}

int M3dBuildOutdoor(M3dModel *m, const M3dScene *s, const M3dProfile *p)
{
    Ground g;
    memset(&g, 0, sizeof g);
    int building = -1;
    for (int i = 0; i < s->parts; i++)
        if (s->part[i].kind == kPartStanding && s->part[i].graphic == p->building.graphic) building = i;
    const int ok = building >= 0 && Measure(&g, s, p);
    if (ok) {
        const int ground = M3dAddTexture(m, 0, 0, s->w, s->h);
        if (ground >= 0) {
            GroundTexture(&m->texture[ground], s);
            Sheet(m, s, &g, p, ground, GroundPoint, NULL);
        }
        Building(m, s, p, building);
        const int leaves = g.has_leaves ? M3dAddTexture(m, 0, 0, s->w, s->h) : -1;
        if (leaves >= 0) {
            for (int32_t o = 0; o < s->w * s->h; o++) if (g.leaves[o]) m->texture[leaves].source[o] = o;
            Sheet(m, s, &g, p, leaves, LeafPoint, g.leaves);
        }
    }
    free(g.rise.v);
    free(g.cover.v);
    free(g.inside.v);
    free(g.wall.v);
    free(g.leaves);
    return ok && !m->failed;
}
