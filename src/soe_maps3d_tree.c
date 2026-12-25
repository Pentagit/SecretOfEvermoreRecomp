/*
 * 3D maps, trees and woods (docs/renderer/props.md): a crown and its trunk stand upright on the trunk's foot.
 *
 * The artists painted crowns partly on BG1, partly on BG2, so on the room's two sheets they tore into squares. But a room's trees have
 * a palette of their own: a line of the room (kRoughTree, soe_maps3d_rough.inc) says where one stands and in which colours. A wood is one
 * line too, with the height of its rows: they stand one behind the other. Behind a tree the ground beside it goes on.
 */
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kMaxTrees = 120, kCell = 16, kFar = 12, kRim = 2, kOver = 32, kGraphic = 0x3FF };      /* kRim: so near to its edge a wood shows the ground */
typedef struct Tree { int x0, y0, x1, y1, colours, wood; float ground; } Tree;
static Tree s_tree[kMaxTrees];
static int s_trees, s_cells;
static uint8_t *s_of;         /* per cell: its tree + 1 */
static int32_t *s_ground;     /* per cell of a tree: the cell whose ground goes on behind it, or -1 */

static int Coloured(int colours, uint16_t word) { return colours >> (word >> 10 & 7) & 1; }

static int Empty(const uint16_t *vram, uint32_t tiles, uint16_t word)
{
    for (int k = 0; k < kCell * kCell; k++) if (M3dWorldDot(vram, tiles, word, k & 15, k >> 4)) return 0;
    return 1;
}

static void Plant(const M3dWorld *w, const Tree *t, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    if (s_trees >= kMaxTrees) return;
    s_tree[s_trees++] = *t;
    for (int y = t->y0 / kCell; y * kCell < t->y1 && y < w->cells_h; y++)
        for (int x = t->x0 / kCell; x * kCell < t->x1 && x < w->cells_w; x++) {
            const int c = y * w->cells_w + x, one = !Empty(vram, tiles1, w->bg1[c]);
            if (s_of[c] || !(one ? Coloured(t->colours, w->bg1[c]) : Coloured(t->colours, w->bg2[c]) && !Empty(vram, tiles2, w->bg2[c]))) continue;
            s_of[c] = (uint8_t)s_trees;
        }
}

static int Ground(const M3dWorld *w, int c, int colours, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    if (w->tile2[c] && w->tile2[c]->stands == kWater) return 0;      /* a tree on a bank stood on squares of river */
    return !s_of[c] && !Coloured(colours, w->bg2[c]) && !Empty(vram, tiles2, w->bg2[c]) && Empty(vram, tiles1, w->bg1[c]);
}

/* A cell beside a tree that is nothing but ground. Of those that lie about as near as the nearest: leaves if they are as near as anything (a tree in the
 * undergrowth stood on squares of sand), else one to walk on before a wall or a box, then the one whose drawing the room has most often: plain
 * floor, not the border of a carpet. */
static int GroundOf(const M3dWorld *w, int cell, const int *often, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const Tree *t = &s_tree[s_of[cell] - 1];
    const int cx = cell % w->cells_w, cy = cell / w->cells_w, most = t->wood ? kRim : kFar;
    int best[2] = { -1, -1 }, points[2] = { 0 }, first[2] = { kFar + 1, kFar + 1 }, last = most;
    if (!Coloured(t->colours, w->bg2[cell]) && !Empty(vram, tiles2, w->bg2[cell])) return cell;
    for (int far = 1; far <= last; far++)
        for (int k = 0; k < 4; k++) {
            static const signed char dx[4] = { -1, 1, 0, 0 }, dy[4] = { 0, 0, 1, -1 };
            const int x = cx + dx[k] * far, y = cy + dy[k] * far, c = y * w->cells_w + x;
            if (x < 0 || y < 0 || x >= w->cells_w || y >= w->cells_h || !Ground(w, c, t->colours, vram, tiles1, tiles2)) continue;
            const int walked = (w->collision[c] & 15) != 15, leaves = !walked && M3dLeafy(vram, tiles2, w->bg2[c], cgram);      /* sand is as green */
            const int mine = often[w->bg2[c] & kGraphic] + (walked << 20);
            if (best[0] < 0 && best[1] < 0) last = far + kRim < most ? far + kRim : most;
            if (best[leaves] < 0) first[leaves] = far;
            if (best[leaves] < 0 || mine > points[leaves]) best[leaves] = c, points[leaves] = mine;
        }
    return best[first[1] <= first[0]];
}

void M3dTreesFind(const M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int cells = w->cells_w * w->cells_h;
    int next = 0, any = 0;
    s_trees = 0;
    if (w->veil || w->apart) return;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) any |= l->kind == kRoughTree;
    if (!any) return;
    if (cells > s_cells) s_of = realloc(s_of, (size_t)cells), s_ground = realloc(s_ground, (size_t)cells * sizeof *s_ground), s_cells = cells;
    memset(s_of, 0, (size_t)cells);
    /* A tree before the woods: what a wood's line covers too is its own. */
    for (int wood = 0; wood < 2; wood++) {
        next = 0;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
            if (l->kind != kRoughTree || (l->v > 0) != wood) continue;
            const int foot = (l->y1 + kCell - 1) & -kCell;      /* whole cells: a dot below the foot would lie under the ground */
            for (int y1 = foot; y1 > l->y0; y1 -= wood ? l->v : foot)
                Plant(w, &(Tree){ l->x0, wood && y1 - l->v > l->y0 ? y1 - l->v : l->y0, l->x1, y1, l->colours, wood, 0 }, vram, tiles1, tiles2);
        }
    }
    int often[kGraphic + 1] = { 0 };
    for (int c = 0; c < cells; c++) often[w->bg2[c] & kGraphic]++;
    for (int c = 0; c < cells; c++) if (s_of[c]) s_ground[c] = GroundOf(w, c, often, vram, tiles1, tiles2, cgram);
}

int M3dTreeAt(int cell) { return s_trees && s_of[cell]; }

/* 1: a tree's dot, *under the ground behind it. 0: none. */
int M3dTreeDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y, int one, int two, int *under)
{
    const int cell = (y >> 4) * w->cells_w + (x >> 4);
    if (!M3dTreeAt(cell)) return 0;
    const Tree *t = &s_tree[s_of[cell] - 1];
    if (!(one ? t->colours >> (one >> 4) & 1 : two && t->colours >> (two >> 4) & 1)) return 0;
    const int from = s_ground[cell], dot = from < 0 ? 0 : M3dWorldDot(vram, tiles2, w->bg2[from], x & 15, y & 15);
    *under = dot ? dot : two ? two : one;
    return 1;
}

void M3dTreesStand(M3dWorld *w)
{
    for (int n = 0; n < s_trees; n++) {
        Tree *t = &s_tree[n];
        t->ground = M3dWorldLevel(w, (t->x0 + t->x1) / 2, t->y1 + 2 < w->h ? t->y1 + 2 : w->h - 1);
        /* Shadow only where it is painted: the rows of a wood cross clearings and paths, too. */
        for (int x = t->x0 & -kCell; x < t->x1; x += kCell) {
            int y = t->y0 & -kCell;
            while (y < t->y1 && (x < 0 || y < 0 || x >= w->w || y >= w->h || s_of[(y >> 4) * w->cells_w + (x >> 4)] != n + 1)) y += kCell;
            if (y >= t->y1) continue;
            const int from = x > t->x0 + 8 ? x : t->x0 + 8, to = x + kCell < t->x1 - 8 ? x + kCell : t->x1 - 8;
            if (from < to) M3dBlockShade(w, from, to, (float)t->y1 + t->ground - 4, (float)t->y1 + t->ground, t->ground + (float)(t->y1 - y) * 0.8f);
        }
    }
    for (int i = 0; s_trees && i < w->nodes_w * w->nodes_h; i++) {
        const int tree = s_of[(i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2)];
        if (tree) w->low[i] = w->high[i] = w->level[i] = s_tree[tree - 1].ground;
    }
}

static int Mine(const M3dWorld *w, int n, int x, int y)
{
    const int of = s_of[(y >> 4) * w->cells_w + (x >> 4)] - 1;
    if (of == n) return 1;
    if (of < 0 || y >= s_tree[n].y0) return 0;
    for (; y < s_tree[n].y0; y += kCell) if (!s_of[(y >> 4) * w->cells_w + (x >> 4)]) return 0;
    return s_of[(y >> 4) * w->cells_w + (x >> 4)] == n + 1;      /* the crown goes on up there, it is no other tree's trunk */
}

void M3dTreesModel(const M3dWorld *w, M3dModel *m)
{
    if (s_trees) M3dBeginMesh(m, 3, 0);
    for (int n = 0; n < s_trees; n++) {
        const Tree *t = &s_tree[n];
        if (t->x0 >= w->x + w->view_w || t->x1 <= w->x || t->y0 >= w->y + w->view_h || t->y1 <= w->y) continue;
        const float z = (float)t->y1 + t->ground;
        /* The leaves right over it, of whatever tree, once more: seen from the side no ground shows between two rows, no crown is cut. */
        for (int y = (t->y0 - kOver) & -kCell; y < t->y1; y += kCell)
            for (int x = t->x0 & -kCell; x < t->x1; x += kCell) {
                if (x < 0 || y < 0 || x >= w->w || y >= w->h || !Mine(w, n, x, y)) continue;
                const float a = t->ground + (float)(t->y1 - y), b = a - kCell, u0 = (float)x, u1 = u0 + kCell, v0 = (float)y, v1 = v0 + kCell;
                M3dQuad(m, (M3dVertex){ u0, a, z, u0, v0, 1 }, (M3dVertex){ u1, a, z, u1, v0, 1 }, (M3dVertex){ u1, b, z, u1, v1, 1 }, (M3dVertex){ u0, b, z, u0, v1, 1 });
            }
    }
}
