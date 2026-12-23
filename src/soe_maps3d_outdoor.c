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

/* ---- the round hut ---- */

/* What each cell of the drawing is: hash of the graphic, mirrored or not. */
static const struct { uint32_t graphic; uint8_t mirrored; } kHut[kM3dHutCells * kM3dHutCells] = {
  { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0x5AA28CA6, 0 }, { 0x36518FB9, 1 }, { 0x5AA28CA6, 1 },   { 0, 0 },   { 0, 0 },   { 0, 0 },
  { 0, 0 },   { 0, 0 }, { 0xB08D58F9, 0 }, { 0x6A09D096, 0 }, { 0xA5236083, 1 }, { 0x6A09D096, 1 }, { 0xB08D58F9, 1 },   { 0, 0 },   { 0, 0 },
{ 0x7B286A73, 0 }, { 0xA19D2FE6, 0 }, { 0xD799D762, 0 }, { 0x011C489A, 0 }, { 0x7CF417F1, 1 }, { 0x011C489A, 1 }, { 0xD799D762, 1 }, { 0xA19D2FE6, 1 }, { 0x7B286A73, 1 },
{ 0x553ABA01, 0 }, { 0x0A733FBA, 0 }, { 0xC5ED2FE8, 0 }, { 0x7189838F, 0 }, { 0x2375F79B, 1 }, { 0x7189838F, 1 }, { 0xC5ED2FE8, 1 }, { 0x0A733FBA, 1 }, { 0x553ABA01, 1 },
{ 0x72305368, 0 }, { 0x154D7044, 0 }, { 0x85B272FB, 0 }, { 0x37B0BECC, 0 }, { 0xF055842B, 1 }, { 0x37B0BECC, 1 }, { 0x85B272FB, 1 }, { 0x154D7044, 1 }, { 0x72305368, 1 },
  { 0, 0 }, { 0xBC67B4DF, 0 }, { 0x1E620716, 0 }, { 0xBB0343A6, 0 }, { 0x5F8EBD1A, 1 }, { 0xBB0343A6, 1 }, { 0x1E620716, 1 }, { 0xBC67B4DF, 1 },   { 0, 0 },
  { 0, 0 }, { 0x20F11971, 0 }, { 0xED46E487, 0 }, { 0xFD393EE6, 0 }, { 0x785CC535, 1 }, { 0xFD393EE6, 1 }, { 0xED46E487, 1 }, { 0x20F11971, 1 },   { 0, 0 },
  { 0, 0 }, { 0x324F8615, 0 }, { 0x62383970, 0 }, { 0x672FBBB5, 0 },   { 0, 0 }, { 0x672FBBB5, 1 }, { 0x62383970, 1 }, { 0x324F8615, 1 },   { 0, 0 },
  { 0, 0 },   { 0, 0 }, { 0xC7A309C9, 0 },   { 0, 0 },   { 0, 0 },   { 0, 0 }, { 0xC7A309C9, 1 },   { 0, 0 },   { 0, 0 },
};

/* Found by its tiles, painted from the drawing, but rounder than drawn: docs/renderer/huts.md. */
int M3dHutCell(uint32_t graphic, uint16_t word, int mirrored)
{
    for (int i = 0; i < kM3dHutCells * kM3dHutCells; i++) if (kHut[i].graphic == graphic && kHut[i].graphic && (mirrored || kHut[i].mirrored == (word >> 14 & 3))) return i;
    return -1;
}

/* Measured in the drawing: its middle, the row of the middle on the ground, the wall's radius, how flat the circles are drawn. */
#define kHutX 72.0f
#define kHutBase 116.0f
#define kHutWall 56.0f
#define kHutDrawn 0.4f
/* The body: rounder than the drawing, which is a slab. A full circle (1) with a roof this steep puts the tip above the screen's edge
 * for whoever stands beside the door. */
#define kHutDeep 0.6f
#define kHutEaves 62.0f
#define kHutRise 48.0f
#define kHutRim 67.0f
#define kHutFringe 10.0f

/* The drawn roof: its tip, and beside the middle its rim. */
#define kHutTip 12.0f
#define kHutBrim 58.0f

static float HutMiddle(float y) { return y + kHutBase + kHutWall * (kHutDrawn - kHutDeep); }

/* Straw and wattle: no circle is perfect. The same in every hut. */
static float Uneven(float a) { return 1 + 0.018f * sinf(3 * a + 0.7f) + 0.012f * sinf(7 * a + 2); }

typedef struct HutPlace { float x, y, ground, u, v; } HutPlace;

/* A point of the body: angle, radius, height; painted with the drawing's dot where it has radius r and height h itself. */
static M3dVertex HutPoint(const HutPlace *p, int k, float r, float h, float row, float light)
{
    const float a = (float)k / kTurn * 6.2831853f, s = sinf(a), c = cosf(a), wide = r * (r > 8 ? Uneven(a) : 1);
    return (M3dVertex){ p->x + kHutX + wide * s, p->ground + h, HutMiddle(p->y) + p->ground + wide * kHutDeep * c, p->u + kHutX + r * s * 0.985f, p->v + row, light };
}

static void HutBand(M3dModel *m, const M3dVertex low[2], const M3dVertex high[2])
{
    M3dTriangle(m, low[0], high[1], low[1]);
    M3dTriangle(m, low[0], high[0], high[1]);
}

void M3dHut(M3dModel *m, int texture, float x, float y, float ground, float u, float v, float dark_u)
{
    const HutPlace p = { x, y, ground, u, v };
    M3dBeginMesh(m, texture, 1);
    for (int k = 0; k < kTurn; k++) {
        const float c0 = cosf((float)k / kTurn * 6.2831853f), c1 = cosf((float)(k + 1) / kTurn * 6.2831853f);
#define AT(n, r, h, row, light) HutPoint(&p, k + (n), r, h, row, light)
        /* The cone: straw runs straight from the tip to the rim. The drawing shows its front half; the back is painted with the same. */
        for (float r = 0; r < kHutRim; r += 4) {
            const float out = fminf(r + 4, kHutRim), h0 = kHutEaves + kHutRise * (1 - r / kHutRim), h1 = kHutEaves + kHutRise * (1 - out / kHutRim);
#define STRAW(r, c) (kHutTip + (kHutBrim - kHutTip + kHutRim * kHutDrawn * fabsf(c)) * (r) / kHutRim)
            const M3dVertex low[2] = { AT(0, out, h1, STRAW(out, c0), 1), AT(1, out, h1, STRAW(out, c1), 1) }, high[2] = { AT(0, r, h0, STRAW(r, c0), 1), AT(1, r, h0, STRAW(r, c1), 1) };
            HutBand(m, low, high);
        }
        if (c0 < -0.2f) continue;
        /* Straw hanging from the eaves. */
        const M3dVertex hem[2] = { AT(0, kHutRim, kHutEaves - kHutFringe, STRAW(kHutRim, c0) + kHutFringe, 0.8f), AT(1, kHutRim, kHutEaves - kHutFringe, STRAW(kHutRim, c1) + kHutFringe, 0.8f) },
                        rim[2] = { AT(0, kHutRim, kHutEaves, STRAW(kHutRim, c0), 1), AT(1, kHutRim, kHutEaves, STRAW(kHutRim, c1), 1) };
        HutBand(m, hem, rim);
        /* The wall, and in its doorway the dark. */
        for (float h = -4; h < kHutEaves; h += 4) {
            const float up = fminf(kHutEaves, h + 4), l0 = 1 - 0.55f * M3dSmoothstep((h - kHutEaves + 30) / 16), l1 = 1 - 0.55f * M3dSmoothstep((up - kHutEaves + 30) / 16), top = kHutBase - 48;
            const float r0 = kHutBase - h, r1 = kHutBase - up;
#define WALL(row, c) (fmaxf(row, top) + kHutWall * kHutDrawn * (c))
            const M3dVertex low[2] = { AT(0, kHutWall, h, WALL(r0, c0), l0), AT(1, kHutWall, h, WALL(r0, c1), l0) }, high[2] = { AT(0, kHutWall, up, WALL(r1, c0), l1), AT(1, kHutWall, up, WALL(r1, c1), l1) };
            HutBand(m, low, high);
            M3dVertex in[4] = { AT(0, kHutWall - 14, h, 0, 0.06f), AT(1, kHutWall - 14, h, 0, 0.06f), AT(0, kHutWall - 14, up, 0, 0.06f), AT(1, kHutWall - 14, up, 0, 0.06f) };
            for (int i = 0; i < 4; i++) in[i].u = dark_u >= 0 ? dark_u : p.u + kHutX, in[i].v = p.v + 40;
            HutBand(m, in, in + 2);
        }
#undef AT
#undef STRAW
#undef WALL
    }
}

float M3dHutTop(float x, float y, float ground, float at_x, float at_z)
{
    const float r = hypotf(at_x - x - kHutX, (at_z - ground - HutMiddle(y)) / kHutDeep);
    return r > kHutWall ? 0 : ground + kHutEaves + kHutRise * (1 - r / kHutRim);
}

static void Building(M3dModel *m, const M3dScene *s, const M3dProfile *p, int part)
{
    const M3dPart *q = &s->part[part];
    const int t = M3dAddTexture(m, q->x0, q->y0, q->x1 - q->x0 + 1, q->y1 - q->y0 + 1);
    if (t < 0) return;
    for (int y = q->y0; y <= q->y1; y++)
        for (int x = q->x0; x <= q->x1; x++)
            if (M3dHasDot(s, part, x, y)) m->texture[t].source[(y - q->y0) * m->texture[t].w + x - q->x0] = y * s->w + x;
    const float x = p->building.x - kHutX, y = p->building.base - kHutBase;
    M3dHut(m, t, x, y, 0, x, y, -1);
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
