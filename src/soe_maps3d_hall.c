/*
 * 3D maps, halls (docs/renderer/halls.md): rooms stamped into one block of stone. A line of soe_maps3d_rough.inc says how deep.
 *
 * The drawing shows of the block only the walls that face us; the rest is black, and black says nothing about a height. So everything between
 * the floors is as high as the block, whatever is painted there, and each wall ends at its floor. A passage hidden in the black is a floor like any other.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>

enum { kLeastBlack = 64, kLeastFloor = 80, kWidest = 16 };       /* nodes: a pillar or an urn in the room is no part of the block */

#define kStep 10.0f              /* pixels: a lower one is a step, not a wall */

int M3dHalls(M3dWorld *w, int room, uint8_t *hangs)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    int next = 0, any = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) any |= l->kind == kRoughHall;
    if (!any) return 0;
    uint8_t *stone = calloc((size_t)n, 1);
    int16_t *depth = calloc((size_t)n, sizeof *depth);
    int *todo = malloc((size_t)n * sizeof *todo);
    next = 0;
    for (const M3dRough *l; stone && depth && todo && (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughHall) continue;
        const int x1 = l->x1 ? l->x1 : w->w, y1 = l->y1 ? l->y1 : w->h;
        for (int y = l->y0 / kM3dNode; y < y1 / kM3dNode && y < gh; y++)
            for (int x = l->x0 / kM3dNode; x < x1 / kM3dNode && x < gw; x++) depth[y * gw + x] = l->v;
    }
    /* A flame moves, so its tile was taken for floor: a floor smaller than a doorway is none. */
    for (int s = 0; stone && depth && todo && s < n; s++) {
        if (stone[s] || !w->walk[s] || !depth[s]) continue;
        int end = 1;
        todo[0] = s, stone[s] = 3;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && !stone[near[d]] && w->walk[near[d]]) stone[near[d]] = 3, todo[end++] = near[d];
        }
        if (end < kLeastFloor) for (int k = 0; k < end; k++) w->walk[todo[k]] = 0;
    }
    for (int i = 0; stone && i < n; i++) stone[i] = 0;
    for (int s = 0; stone && depth && todo && s < n; s++) {
        if (stone[s] || w->walk[s] || !depth[s]) continue;
        int end = 1, black = 0;
        todo[0] = s, stone[s] = 1;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            black += w->ground[i] == kM3dVoid;
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && !stone[near[d]] && !w->walk[near[d]] && depth[near[d]]) stone[near[d]] = 1, todo[end++] = near[d];
        }
        if (black < kLeastBlack) for (int k = 0; k < end; k++) stone[todo[k]] = 2;
    }
    for (int x = 0; stone && depth && todo && x < gw; x++) {
        int foot = -1;
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            if (w->walk[i]) { foot = y; continue; }
            if (!depth[i]) { foot = y; continue; }                  /* the block ends here, and what stands on its edge stands upright */
            if (stone[i] != 1) continue;
            const float up = foot < 0 ? depth[i] : (float)((foot - y) * kM3dNode), base = foot < 0 || up > depth[i] ? w->level[i] : w->level[foot * gw + x];
            w->low[i] = w->high[i] = base + fminf(up, depth[i]), hangs[i] = 0;
        }
    }
    /* A pillar in the room is one piece on one foot: column by column its drawing had several. What lies on the floor stays there. */
    for (int s = 0; stone && depth && todo && s < n; s++) {
        if (stone[s] == 1 || stone[s] == 4 || !w->cover[s] || !depth[s]) continue;
        int end = 1, foot = 0, x0 = gw, x1 = 0, upright = 0;
        todo[0] = s, stone[s] = 4;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, y = i / gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            foot = y >= foot ? y + 1 : foot, x0 = x < x0 ? x : x0, x1 = x > x1 ? x : x1;
            upright |= w->high[i] > w->level[i] + kStep;
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && stone[near[d]] != 1 && stone[near[d]] != 4 && w->cover[near[d]] && depth[near[d]]) stone[near[d]] = 4, todo[end++] = near[d];
        }
        if (!upright || x1 - x0 >= kWidest || foot >= gh) continue;
        for (int k = 0; k < end; k++) {
            const float up = (float)((foot - todo[k] / gw) * kM3dNode);
            w->high[todo[k]] = w->level[foot * gw + (x0 + x1) / 2] + fminf(up, depth[todo[k]] + 16), hangs[todo[k]] = 0;
        }
    }
    w->halls = stone && depth && todo;
    free(stone), free(depth), free(todo);
    return 1;
}

static float HeightOf(const M3dWorld *w, int i) { return w->cover[i] ? w->high[i] : w->low[i]; }

/* The block's sides to the east and the west, cut straight down to the floor beside them: nobody painted them, so they are of the room's best wall. */
void M3dHallSides(const M3dWorld *w, M3dModel *m, int texture, float tall)
{
    const int gw = w->nodes_w;
    if (!w->halls || w->flat || !w->face.n) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            const int own = gy * gw + gx;
            if (w->walk[own]) continue;
            for (int s = -1; s <= 1; s += 2) {
                const int nx = gx + s, n = own + s;
                if (nx < 0 || nx >= gw) continue;
                const float h = w->low[own], low = w->walk[n] ? w->level[n] : HeightOf(w, n), foot = w->walk[n] ? low : fminf(low, w->level[n]);
                if (h - low <= kStep) continue;
                const float x = (float)((gx + (s > 0)) * kM3dNode), z0 = (float)(gy * kM3dNode) + h, z1 = z0 + kM3dNode;
                const float v0 = tall - (h - foot), v1 = tall;
                const M3dVertex q[4] = { { x, h, z0, 0, v0, 0.8f }, { x, h, z1, 0, v0, 0.8f }, { x, foot, z1, 0, v1, 0.8f }, { x, foot, z0, 0, v1, 0.8f } };
                M3dVertex to[4];
                for (int k = 0; k < 4; k++) to[k] = q[k], to[k].u = fmodf((float)(gy * kM3dNode), (float)w->h) + (k == 1 || k == 2 ? kM3dNode : 0);
                M3dQuad(m, to[0], to[1], to[2], to[3]);
            }
        }
}

/* South of a floor the block's top begins as far away as it is high: raised any nearer it would hide the floor. What lies between, no picture shows;
 * from beside it one looks in there, and sees the block's own dark instead of a hole. */
void M3dHallGaps(const M3dWorld *w, M3dModel *m, int texture, float dark)
{
    const int gw = w->nodes_w;
    if (!w->halls || w->flat || !w->face.n) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode + 1; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            const int own = gy * gw + gx;
            const float h = w->level[own - gw];
            if (w->walk[own] || !w->walk[own - gw] || w->low[own] - h <= kStep) continue;
            const float x0 = (float)(gx * kM3dNode), x1 = x0 + kM3dNode, z0 = (float)(gy * kM3dNode) + h, z1 = z0 + w->low[own] - h + kM3dNode;
            M3dQuad(m, (M3dVertex){ x0, h, z0, dark, 1, 1 }, (M3dVertex){ x1, h, z0, dark, 1, 1 }, (M3dVertex){ x1, h, z1, dark, 1, 1 }, (M3dVertex){ x0, h, z1, dark, 1, 1 });
        }
}
