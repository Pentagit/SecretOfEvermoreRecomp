/*
 * 3D maps, the floor nobody saw (docs/renderer/world.md): in the game a column of a hall hides a black square, for nothing was ever painted there.
 * In 3D the column rises off it and the square looks like a shaft. Between two pieces of floor the floor goes on.
 */
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kCell = 16, kDots = kCell * kCell, kWide = 3, kBlack = 9, kSolid = 15 };      /* kWide: cells a column is broad */
static int32_t *s_from;       /* per cell: the cell whose floor is shown there, or -1 */
static int s_room_cells, s_any;

static int Dark(const uint16_t *cgram, int dot) { const uint16_t c = cgram[dot]; return !dot || (c & 31) + (c >> 5 & 31) + (c >> 10 & 31) <= kBlack; }

/* Black on the lower layer, and the upper one lets little of it through. */
static int Hidden(const M3dWorld *w, int c, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    int open = 0;
    for (int k = 0; k < kDots; k++) {
        open += !M3dWorldDot(vram, tiles1, w->bg1[c], k & 15, k >> 4);
        if (open * 4 > kDots || !Dark(cgram, M3dWorldDot(vram, tiles2, w->bg2[c], k & 15, k >> 4))) return 0;
    }
    return 1;
}

static int Floor(const M3dWorld *w, int c, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    int lit = 0;
    if ((w->collision[c] & 15) == kSolid || !w->walk[(c / w->cells_w * 4 + 1) * w->nodes_w + c % w->cells_w * 4 + 1]) return 0;
    for (int k = 0; k < kDots; k++) {
        if (M3dWorldDot(vram, tiles1, w->bg1[c], k & 15, k >> 4)) return 0;
        lit += !Dark(cgram, M3dWorldDot(vram, tiles2, w->bg2[c], k & 15, k >> 4));
    }
    return lit * 4 > kDots;
}

void M3dHiddenFind(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int cells = w->cells_w * w->cells_h;
    s_any = 0;
    if (!w->halls || w->described || w->apart) return;
    if (cells > s_room_cells) s_from = realloc(s_from, (size_t)cells * sizeof *s_from), s_room_cells = cells;
    for (int c = 0; c < cells; c++) {
        s_from[c] = -1;
        if (!Hidden(w, c, vram, tiles1, tiles2, cgram)) continue;
        const int x = c % w->cells_w;
        for (int far = 1; far <= kWide && s_from[c] < 0; far++) {
            if (x + far < w->cells_w && Floor(w, c + far, vram, tiles1, tiles2, cgram)) s_from[c] = c + far;
            else if (x >= far && Floor(w, c - far, vram, tiles1, tiles2, cgram)) s_from[c] = c - far;
        }
        s_any |= s_from[c] >= 0;
    }
    for (int i = 0; s_any && i < w->nodes_w * w->nodes_h; i++) {
        const int from = s_from[(i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2)];
        if (from >= 0) w->low[i] = w->level[(from / w->cells_w * 4 + 1) * w->nodes_w + from % w->cells_w * 4 + 1];
    }
}

/* The dot of the floor that goes on under a column, 0: nothing to say. */
int M3dHiddenDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y)
{
    const int from = s_any ? s_from[(y >> 4) * w->cells_w + (x >> 4)] : -1;
    return from < 0 ? 0 : M3dWorldDot(vram, tiles2, w->bg2[from], x & 15, y & 15);
}

/* Heads of columns painted on the ground's own layer hang at the top of the wall: the floor below them is that of the nearest open cell. */
void M3dHiddenFloor(const M3dWorld *w, M3dModel *m, int texture)
{
    enum { kLifted = 10, kNodes = kCell / kM3dNode };
    static const signed char kWay[4][2] = { { 1, 0 }, { -1, 0 }, { 0, -1 }, { 0, 1 } };
    if (!w->halls || w->flat || w->described) return;
    M3dBeginMesh(m, texture, 0);
    for (int cy = w->y / kCell; cy < w->cells_h && cy * kCell < w->y + w->view_h; cy++)
        for (int cx = w->x / kCell; cx < w->cells_w && cx * kCell < w->x + w->view_w; cx++) {
            const int i = (cy * kNodes + 1) * w->nodes_w + cx * kNodes + 1;
            if (!w->walk[i] || w->cover[i] || w->low[i] - w->level[i] <= kLifted) continue;
            for (int k = 4; k < 4 * (kWide + 1); k++) {
                const int x = cx + kWay[k & 3][0] * (k >> 2), y = cy + kWay[k & 3][1] * (k >> 2), at = (y * kNodes + 1) * w->nodes_w + x * kNodes + 1;
                if (x * kCell < w->x || y * kCell < w->y || x >= w->cells_w || y >= w->cells_h || (x + 1) * kCell > w->x + w->view_w || (y + 1) * kCell > w->y + w->view_h) continue;
                if (!w->walk[at] || w->cover[at] || fabsf(w->low[at] - w->level[i]) > 1 || (w->collision[y * w->cells_w + x] & 15) == kSolid) continue;
                const float x0 = (float)(cx * kCell), x1 = x0 + kCell, h = w->level[i], z0 = (float)(cy * kCell) + h, z1 = z0 + kCell, u = (float)(x * kCell), v = (float)(y * kCell);
                M3dQuad(m, (M3dVertex){ x0, h, z0, u, v, 1 }, (M3dVertex){ x1, h, z0, u + kCell, v, 1 }, (M3dVertex){ x1, h, z1, u + kCell, v + kCell, 1 }, (M3dVertex){ x0, h, z1, u, v + kCell, 1 });
                break;
            }
        }
}
