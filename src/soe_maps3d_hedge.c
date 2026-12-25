/*
 * 3D maps, hedges (docs/renderer/props.md): the clipped hedges of the mazes are solid blocks.
 *
 * They are drawn as leaves seen from above and, where the block ends in the south, a dark front. Both lay flat or in waves on the room's
 * sheets, so a maze looked like a carpet one could walk over. The graphics say what is top and what is front, so no room is named here.
 */
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

static const uint32_t kLeaves[] = { 0xD2CCC5A8, 0xF6B19043, 0x26D521E3, 0x30F6B072, 0xA9B60630, 0x679074A2, 0xFAFA0202, 0x81910B5E, 0x3DD0BE40, 0xF7097802, 0x5C030407,
    0x448F9CF3, 0x7E0CC6BB, 0x9AF6F22E, 0x936B558B };
static const uint32_t kFronts[] = { 0xA9097F5A, 0x8C331EB4, 0x9CEDA5A7, 0x59FD6F7C, 0xD909932C, 0x387DB6E1, 0xA2115E2A };
enum { kOpen, kTop, kFront, kDrawn = 16 };        /* the front is drawn 16 rows high */
#define kHigher 1.7f             /* and built higher than that, or one would look over it: the owner's wish. Seen flat it is as drawn */
#define kShoulder 5.0f           /* the top falls off towards its edges */

static uint8_t *s_hedge, *s_below;      /* per cell: which part; it is on BG2, and what BG1 paints there (a tree's crown) is over it */
static float *s_foot;            /* per cell: the ground it stands on */
static int s_cells, s_any;
static uint16_t s_lawn;          /* what grows between them, a word of BG2 */

static int IsOne(const uint32_t *list, int n, uint32_t graphic)
{
    for (int i = 0; i < n; i++) if (list[i] == graphic) return 1;
    return 0;
}

static int Part(const uint16_t *vram, uint32_t tiles, uint16_t word)
{
    if (word & 0x8000) return kOpen;
    const uint32_t is = M3dGraphicHash(vram, tiles, word);
    return IsOne(kLeaves, sizeof kLeaves / sizeof *kLeaves, is) ? kTop : IsOne(kFronts, sizeof kFronts / sizeof *kFronts, is) ? kFront : kOpen;
}

void M3dHedgesFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    const int cells = w->cells_w * w->cells_h;
    s_any = 0;
    if (cells > s_cells) {
        free(s_hedge), free(s_foot), free(s_below);
        s_hedge = malloc((size_t)cells), s_below = malloc((size_t)cells), s_foot = malloc((size_t)cells * sizeof *s_foot), s_cells = s_hedge && s_foot && s_below ? cells : 0;
    }
    if (!s_cells || w->apart || w->veil) return;
    for (int c = 0; c < cells; c++) {
        const int over = Part(vram, tiles1, w->bg1[c]);
        s_hedge[c] = (uint8_t)(over ? over : Part(vram, tiles2, w->bg2[c]));
        s_below[c] = !over && s_hedge[c];
        s_foot[c] = 0, s_any += s_hedge[c] != kOpen;
    }
    /* Leaves that hang together with no front are none: a cell of them lies under the lawn's fringe here and there, and stood in the lawn as a square. */
    for (int c = 0; s_any && c < cells; c++) s_foot[c] = s_hedge[c] == kFront;
    for (int again = s_any; again;) {
        again = 0;
        for (int k = 0; k < 2 * cells; k++) {
            const int c = k < cells ? k : 2 * cells - 1 - k, x = c % w->cells_w;
            if (!s_hedge[c] || s_foot[c] > 0) continue;
            if ((x && s_foot[c - 1] > 0) || (x + 1 < w->cells_w && s_foot[c + 1] > 0) || (c >= w->cells_w && s_foot[c - w->cells_w] > 0) || (c + w->cells_w < cells && s_foot[c + w->cells_w] > 0)) s_foot[c] = 1, again = 1;
        }
    }
    for (int c = 0; s_any && c < cells; c++) {
        if (!(s_foot[c] > 0)) s_hedge[c] = kOpen, s_below[c] = 0;
        s_foot[c] = 0;
    }
    /* The lawn: what lies most often to the south of a front. */
    int most = 0;
    for (int c = 0; s_any && c + w->cells_w < cells; c++) {
        const int below = c + w->cells_w;
        if (s_hedge[c] != kFront || s_hedge[below]) continue;
        int n = 0;
        for (int k = 0; k + w->cells_w < cells; k++) n += s_hedge[k] == kFront && !s_hedge[k + w->cells_w] && w->bg2[k + w->cells_w] == w->bg2[below];
        if (n > most) most = n, s_lawn = w->bg2[below];
    }
    if (!most) s_any = 0;
}

int M3dHedgeAt(int cell) { return s_any && cell < s_cells ? s_hedge[cell] : 0; }

int M3dHedgeBelow(int cell) { return M3dHedgeAt(cell) && s_below[cell]; }

int M3dHedgeDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int cell, int x, int y, int over, int *under)
{
    if (!M3dHedgeAt(cell)) return 0;
    *under = M3dWorldDot(vram, tiles2, s_lawn, x, y);
    /* Leaves on BG1 over a lawn on BG2: what shows between them is lawn. */
    return over ? Part(vram, tiles1, w->bg1[cell]) != kOpen : Part(vram, tiles2, w->bg2[cell]) != kOpen;
}

void M3dHedgesStand(M3dWorld *w)
{
    const int cw = w->cells_w, gw = w->nodes_w;
    for (int c = 0; s_any && c < cw * w->cells_h; c++) {
        if (!s_hedge[c]) continue;
        /* One block, one ground: that before its front. */
        int down = c;
        while (s_hedge[down] == kTop && down + cw < cw * w->cells_h && s_hedge[down + cw]) down += cw;
        const float ground = s_foot[c] = M3dWorldLevel(w, c % cw * 16 + 8, down / cw * 16 + 20 < w->h ? down / cw * 16 + 20 : w->h - 1), top = ground + kDrawn * kHigher;
        for (int k = 0; k < 16; k++) {
            const int i = (c / cw * 4 + (k >> 2)) * gw + c % cw * 4 + (k & 3), at = i + (kDrawn + (int)ground) / kM3dNode * gw;
            w->low[i] = w->level[i] = ground;
            w->high[i] = s_below[c] && w->cover[i] ? fmaxf(w->high[i], top + 4) : ground;
            if (s_hedge[c] == kTop && at >= 0 && at < gw * w->nodes_h) w->top[at] = fmaxf(w->top[at], top), w->top_down[at] = fmaxf(w->top_down[at], top);
        }
        w->tallest = fmaxf(w->tallest, top);
    }
}

/* How far a place of the top lies inside the block, up to 8. */
static float Inside(const M3dWorld *w, int x, int y)
{
    float in = 8;
    for (int k = 0; k < 8; k++) {
        static const signed char way[8][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { -1, -1 }, { 1, -1 }, { -1, 1 }, { 1, 1 } };
        for (int d = 0; d < (int)in; d += 4) {
            const int px = x + way[k][0] * (d + 1), py = y + way[k][1] * (d + 1), px1 = way[k][0] < 0 ? px : px - (way[k][0] == 0), py1 = way[k][1] < 0 ? py : py - (way[k][1] == 0);
            if (px1 < 0 || py1 < 0 || px1 >= w->w || py1 >= w->h || s_hedge[(py1 >> 4) * w->cells_w + (px1 >> 4)] != kTop) in = (float)d;
        }
    }
    return in;
}

static M3dVertex Leaf(const M3dWorld *w, int x, int y, float ground)
{
    const float out = 1 - Inside(w, x, y) / 8, high = w->flat ? kDrawn : kDrawn * kHigher - kShoulder * out * out;
    return (M3dVertex){ (float)x, ground + high, (float)(y + kDrawn) + ground, (float)x, (float)y, 1 };
}

void M3dHedgesModel(const M3dWorld *w, M3dModel *m)
{
    const int cw = w->cells_w;
    for (int cy = (w->y - 32 > 0 ? w->y - 32 : 0) >> 4; s_any && cy < w->cells_h && cy * 16 < w->y + w->view_h; cy++)
        for (int cx = (w->x > 0 ? w->x : 0) >> 4; cx < cw && cx * 16 < w->x + w->view_w; cx++) {
            const int c = cy * cw + cx, x = cx * 16, y = cy * 16;
            const float g = s_foot[c], z = (float)(y + 16) + g, wall = w->flat ? kDrawn : kDrawn * kHigher - kShoulder;
            if (s_hedge[c] == kFront) {
                M3dQuad(m, (M3dVertex){ (float)x, g + wall, z, (float)x, (float)y, 1 }, (M3dVertex){ (float)x + 16, g + wall, z, (float)x + 16, (float)y, 1 },
                        (M3dVertex){ (float)x + 16, g, z, (float)x + 16, (float)y + 16, 1 }, (M3dVertex){ (float)x, g, z, (float)x, (float)y + 16, 1 });
                continue;
            }
            if (s_hedge[c] != kTop) continue;
            for (int k = 0; k < 16; k++) {
                const int px = x + (k & 3) * 4, py = y + (k >> 2) * 4;
                M3dQuad(m, Leaf(w, px, py, g), Leaf(w, px + 4, py, g), Leaf(w, px + 4, py + 4, g), Leaf(w, px, py + 4, g));
            }
            if (w->flat) continue;
            /* Its sides were never drawn: the leaves above them, in the dark. */
            for (int side = 0; side < 2; side++) {
                const int beside = side ? cx + 1 < cw ? c + 1 : -1 : cx ? c - 1 : -1;
                if (beside >= 0 && s_hedge[beside]) continue;
                const float at = (float)(side ? x + 15 : x + 1), u = (float)(side ? x + 14 : x + 2), in = side ? -12.0f : 12.0f;
                M3dQuad(m, (M3dVertex){ at, g + wall, z, u, (float)y, 0.55f }, (M3dVertex){ at, g + wall, z + 16, u, (float)y + 16, 0.55f },
                        (M3dVertex){ at, g, z + 16, u + in, (float)y + 16, 0.3f }, (M3dVertex){ at, g, z, u + in, (float)y, 0.3f });
            }
        }
}
