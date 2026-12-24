/*
 * 3D maps, the dark wood (docs/renderer/props.md): trunks are round and stand on their roots, the undergrowth is a bank of leaves.
 *
 * All of it is painted on BG2, the way back between the trees included. The general rule saw blocked ground without a wall and left it a
 * carpet. The palette tells what is what there: bark, the trees far behind, leaves; and in the leaves' palette the first six colours are
 * undergrowth, the others the grass one walks on.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Bark in the middle of a trunk. A room with a dozen of them is this wood. */
static const uint32_t kBark[4] = { 0x49DDCA44, 0xBD936CD2, 0x45AEC5F8, 0x7411B50D };
enum { kLeavesPalette = 1, kThingPalette = 5, kBarkPalette = 3, kFarPalette = 4, kLeafColours = 6, kNone = 9, kMaxTall = 150, kRoot = 48 };
#define kDark 0.75f               /* how much of the light the foot of a bank loses */
#define kBank 28.0f              /* how high the undergrowth stands */

#define kMeadow 3.0f             /* and the grass one walks on: any more, and the bank beside it looks low */

static uint8_t *s_kind;          /* per cell, only while the wood is built */
static int Of(const M3dWorld *w, int x, int y) { return x < 0 || y < 0 || x >= w->cells_w || y >= w->cells_h ? kNone : s_kind[y * w->cells_w + x]; }

/* What each cell is. Where the wood meets another place, leaves, meadow and bark share one palette: there only the bark's own graphics count. */
static int Kinds(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2)
{
    const int cells = w->cells_w * w->cells_h;
    int bark = 0, brown = 0;
    for (int c = 0; c < cells; c++) {
        s_kind[c] = w->bg2[c] >> 10 & 7;
        if (s_kind[c] != kBarkPalette) continue;
        const uint32_t is = M3dGraphicHash(vram, tiles2, w->bg2[c]);
        brown++;
        for (int k = 0; k < 4; k++) if (is == kBark[k]) bark++, s_kind[c] |= 0x80;
    }
    const int mixed = brown * 3 > cells;
    for (int c = 0; c < cells; c++) {
        const int real = s_kind[c] >> 7, palette = s_kind[c] & 0x7f;
        s_kind[c] = (uint8_t)(!mixed ? palette : real ? kBarkPalette : palette == kBarkPalette || palette == kLeavesPalette ? kLeavesPalette : kNone);
    }
    /* Flowers in the meadow have the bark's palette too; nobody walks through a trunk. */
    for (int c = 0; c < cells; c++) {
        int open = 0;
        for (int k = 0; k < 16; k++) open += w->walk[((c / w->cells_w) * 4 + (k >> 2)) * w->nodes_w + c % w->cells_w * 4 + (k & 3)] != 0;
        if (s_kind[c] == kBarkPalette && open >= 12) s_kind[c] = kLeavesPalette;
    }
    /* The foot of a trunk has graphics of its own: one cell more. */
    for (int c = cells - 1; mixed && c >= w->cells_w; c--)
        if (s_kind[c] == kLeavesPalette && s_kind[c - w->cells_w] == kBarkPalette) s_kind[c] = kBarkPalette;
    return bark;
}

/* The row a run of cells of one palette ends at, from this cell down; and where it begins. */
static int Foot(const M3dWorld *w, int x, int y, int palette) { while (Of(w, x, y + 1) == palette) y++; return (y + 1) * 16; }
static int Head(const M3dWorld *w, int x, int y, int palette) { while (y > 0 && Of(w, x, y - 1) == palette) y--; return y * 16; }

static void Undergrowth(M3dWorld *w, const uint16_t *vram, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    float *in = malloc((size_t)(gw * gh) * sizeof *in);
    uint8_t *bright = calloc((size_t)(gw * gh), 1);
    for (int i = 0; in && bright && i < gw * gh; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2), palette = s_kind[cell];
        int leaves = 0, light = 0;
        in[i] = 0;
        if (palette != kLeavesPalette && palette != kBarkPalette && palette != kThingPalette) continue;
        for (int k = 0; k < 16; k++) {
            const int dot = M3dWorldDot(vram, tiles2, w->bg2[cell], (x & 3) * 4 + (k & 3), (y & 3) * 4 + (k >> 2));
            leaves += dot && (dot & 15) <= kLeafColours, light += dot && (cgram[dot] >> 5 & 31) >= 9 && (dot & 15) <= kLeafColours;
        }
        in[i] = leaves >= 9 || palette != kLeavesPalette ? 64 : 0, bright[i] = (uint8_t)light;
    }
    /* How far inside, in pixels: one row up is one pixel higher, so its southern edge stands upright. */
    for (int pass = 0; in && bright && pass < 2; pass++)
        for (int k = 0; k < gw * gh; k++) {
            const int i = pass ? gw * gh - 1 - k : k, x = i % gw, y = i / gw, s = pass ? 1 : -1;
            if (x + s >= 0 && x + s < gw) in[i] = fminf(in[i], in[i + s] + kM3dNode);
            if (y + s >= 0 && y + s < gh) in[i] = fminf(in[i], in[i + s * gw] + kM3dNode);
        }
    for (int i = 0; in && bright && i < gw * gh; i++) {
        if (in[i] <= 0) continue;
        const float high = fminf(kBank, in[i]) + (in[i] > kM3dNode ? fminf(8, 2 * (float)bright[i]) : 0);
        w->low[i] = fmaxf(w->apart ? 0 : w->low[i], w->level[i] + (w->walk[i] ? fminf(kMeadow, high) : high));      /* where the crowns hang over all, the trunks are all that is high */
    }
    free(in), free(bright);
}

/* Little light gets down between the leaves: what lies lower than its surroundings is dark, so a bank or a trunk stands out of the ground. */
static void Shade(M3dWorld *w)
{
    enum { kReach = 5 };
    static const int kWay[8][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }, { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } };
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int i = 0; i < gw * gh; i++) {
        float over = 0;
        for (int d = 0; d < 8; d++) {
            float most = 0;
            for (int k = 1; k <= kReach; k++) {
                const int x = i % gw + k * kWay[d][0], y = i / gw + k * kWay[d][1];
                if (x < 0 || y < 0 || x >= gw || y >= gh) break;
                most = fmaxf(most, (w->low[y * gw + x] - w->low[i]) / (float)(k * kM3dNode));       /* how steep the sky's edge is that way */
            }
            over += most / sqrtf(1 + most * most);
        }
        w->gloom[i] = 1 - kDark * fminf(1, over / 2);
    }
}

void M3dWood(M3dWorld *w, const uint16_t *vram, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w;
    w->wood = 0;
    s_kind = malloc((size_t)(w->cells_w * w->cells_h));
    if (!s_kind || Kinds(w, vram, tiles2) < 12) { free(s_kind), s_kind = NULL; return; }
    Undergrowth(w, vram, tiles2, cgram);
    for (int cy = 0; cy < w->cells_h; cy++)
        for (int cx = 0; cx < w->cells_w; cx++) {
            const int palette = Of(w, cx, cy);
            if (palette == kFarPalette) {
                /* The trees far behind: one row, upright. */
                const int foot = Foot(w, cx, cy, palette);
                for (int k = 0; k < 16; k++) {
                    const int i = (cy * 4 + (k >> 2)) * gw + cx * 4 + (k & 3);
                    w->low[i] = w->level[i] + fminf(kMaxTall, (float)(foot - cy * 16 - (k >> 2) * kM3dNode));
                }
                continue;
            }
            if (palette != kBarkPalette) continue;
            const int foot = Foot(w, cx, cy, palette), head = Head(w, cx, cy, palette);
            if (foot - head < 32) continue;                                       /* a root alone, a stone */
            /* One trunk: the columns beside each other that stand on one row; those that begin lower are its roots. */
            int x0 = cx, x1 = cx, t0 = 1 << 20, t1 = -1, top = head;
            while (Of(w, x0 - 1, cy) == palette && abs(Foot(w, x0 - 1, cy, palette) - foot) < 16) x0--;
            while (Of(w, x1 + 1, cy) == palette && abs(Foot(w, x1 + 1, cy, palette) - foot) < 16) x1++;
            for (int x = x0; x <= x1; x++) { const int h = Head(w, x, cy, palette); top = h < top ? h : top; }
            for (int x = x0; x <= x1; x++) if (Head(w, x, cy, palette) < foot - kRoot && Head(w, x, cy, palette) <= top + 32) t0 = x < t0 ? x : t0, t1 = x > t1 ? x : t1;
            if (t1 < 0) t0 = x0, t1 = x1;
            const float mid = (float)(t0 + t1 + 1) * 8, half = (float)(t1 - t0 + 1) * 8, deep = fminf(half * 1.2f, 40);
            for (int k = 0; k < 16; k++) {
                const int gx = cx * 4 + (k & 3), gy = cy * 4 + (k >> 2), i = gy * gw + gx;
                const float dx = fabsf((float)(gx * kM3dNode) - mid) / half, rise = (float)(foot - 6 - gy * kM3dNode);
                float h;
                if (dx <= 1.02f) h = rise + deep * (sqrtf(fmaxf(0, 1 - dx * dx)) - 1);
                else h = fminf(rise * 0.6f, 34) * fmaxf(0, 1.7f - dx) / 0.7f;                 /* roots run out over the ground */
                if (foot - top > kMaxTall + 48) h = dx < 1 ? 36 * sqrtf(1 - dx * dx) : 0;    /* no foot in sight: a tree cut off by the edge of a maze's piece */
                w->low[i] = fmaxf(w->apart ? w->level[i] : w->low[i], w->level[i] + fminf(kMaxTall, h));
            }
        }
    free(s_kind), s_kind = NULL;
    for (int i = 0; i < gw * w->nodes_h; i++) if (!w->cover[i]) w->high[i] = w->low[i];       /* light goes by what is highest */
    Shade(w), w->wood = 1;
}
