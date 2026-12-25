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

/* A wall that runs north to south is painted as a line, one or two nodes wide. Taken for a wall that faces us it would stand far in the south, where the
 * line ends, and leave a slit beside the floor. It is the edge of the block's top. */
static void Edges(M3dWorld *w, const uint8_t *stone, const int16_t *depth, int *face)
{
    enum { kLine = 2, kLeast = 4 };
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int x = kLine; x < gw - kLine; x++)
        for (int f = 1; f < gh; f++) {
            if (!w->walk[f * gw + x] || w->walk[(f - 1) * gw + x] || stone[(f - 1) * gw + x] != 1) continue;
            const float base = w->level[f * gw + x], top = base + depth[(f - 1) * gw + x] - 1;
            int rows = 0, beside = 0;
            for (int y = f - 1; y >= 0 && stone[y * gw + x] == 1 && w->low[y * gw + x] < top; y--) {
                const int i = y * gw + x;
                int hit = 0;
                for (int s = -1; s <= 1; s += 2) {
                    int open = 0, full = 0;
                    for (int k = 1; k <= kLine; k++) open |= w->walk[i - s * k] != 0, full |= stone[i + s * k] == 1 && w->low[i + s * k] >= top;
                    hit |= open && full;
                }
                face[rows++] = i, beside += hit;
            }
            if (beside < kLeast || beside * 3 < rows) continue;
            for (int k = 0; k < rows; k++) w->low[face[k]] = w->high[face[k]] = top + 1;
        }
}

/* A machine with a display or a heater in it is one upright piece on one foot, on whichever layer its parts are painted, however wide. */
static void Machines(M3dWorld *w, uint8_t *stone, const int16_t *depth, int *todo)
{
    enum { kSeen = 5 };
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    for (int s = 0; s < n; s++) {
        if (stone[s] == 1 || stone[s] == kSeen || w->walk[s] || !(w->marks[s] & kM3dShining) || !depth[s]) continue;
        int end = 1, foot = 0;
        todo[0] = s, stone[s] = kSeen;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            if (!w->walk[i] && i / gw >= foot) foot = i / gw + 1;
            for (int d = 0; d < 4; d++) {
                const int o = near[d];
                if (o >= 0 && stone[o] != 1 && stone[o] != kSeen && (w->cover[o] || !w->walk[o]) && depth[o]) stone[o] = kSeen, todo[end++] = o;
            }
        }
        if (foot >= gh) continue;
        for (int k = 0; k < end; k++) {
            const int i = todo[k];
            const float ground = w->level[foot * gw + i % gw], up = ground + fminf(fmaxf(0, (float)((foot - i / gw) * kM3dNode)), depth[i] + 16);
            w->high[i] = up;
            if (!w->walk[i]) w->low[i] = up;
        }
    }
}

/* Column c of a wall ends within a node of this foot. */
static int SameFoot(const M3dWorld *w, int c, int foot)
{
    for (int y = foot - 1; y <= foot + 1; y++) if (y > 0 && y < w->nodes_h && w->walk[y * w->nodes_w + c] && !w->walk[(y - 1) * w->nodes_w + c]) return 1;
    return 0;
}

/* A pot, a chair, a heap of stones before a wall is painted into it: the column it stands in has its foot further south, and with it the whole wall above
 * would step forward. How many rows it stands out from the wall beside it, on both its sides or on the one that is not the corner of the room; 0: it does
 * not, or it is too large for that. */
static int Proud(const M3dWorld *w, int x, int foot)
{
    enum { kWide = 16, kDeep = 8, kPost = 3, kCorner = 100 };      /* nodes */
    const int gw = w->nodes_w;
    int back[2] = { 0, 0 };
    for (int s = 0; s < 2; s++) {
        int posts = 0;      /* columns that stand out further still: the post of a bed */
        for (int d = 1; d <= kWide && !back[s]; d++) {
            const int c = x + (s ? d : -d);
            if (c < 0 || c >= gw) return 0;
            while (back[s] <= kDeep && foot - 1 - back[s] >= 0 && w->walk[(foot - 1 - back[s]) * gw + c]) back[s]++;
            if (back[s] > kDeep) return 0;
            if (back[s] || SameFoot(w, c, foot)) continue;
            int on = 0;
            for (int y = foot; y <= foot + kDeep && y < w->nodes_h && !on; y++) on = w->walk[y * gw + c];
            if (on && ++posts > kPost) return 0;       /* the wall itself goes on, askew */
            if (!on) back[s] = kCorner;
        }
    }
    const int least = back[0] < back[1] ? back[0] : back[1];
    return least == kCorner ? 0 : least;
}

/* The upper layer covers this cell, and one can walk below it. */
static int Covered(const M3dWorld *w, int cell, int walk)
{
    const int at = cell / w->cells_w * 4 * w->nodes_w + cell % w->cells_w * 4;
    for (int k = 0; k < 16; k++) { const int i = at + (k >> 2) * w->nodes_w + (k & 3); if (!w->cover[i] || !w->walk[i] != !walk) return 0; }
    return 1;
}

/* A pillar's foot under a strip of the wall's top, with hidden floor on both sides: nobody sees it. As stone it was a tooth between two gaps. */
static void HiddenFeet(M3dWorld *w)
{
    for (int c = 1; c + 1 < w->cells_w * w->cells_h; c++) {
        if (c % w->cells_w == 0 || c % w->cells_w == w->cells_w - 1 || !Covered(w, c, 0) || !Covered(w, c - 1, 1) || !Covered(w, c + 1, 1)) continue;
        const int at = c / w->cells_w * 4 * w->nodes_w + c % w->cells_w * 4;
        for (int k = 0; k < 16; k++) { const int i = at + (k >> 2) * w->nodes_w + (k & 3); w->walk[i] = 1, w->level[i] = w->level[i - (k & 3) - 1], w->low[i] = w->low[i - (k & 3) - 1], w->high[i] = w->high[i - (k & 3) - 1]; }
    }
}

int M3dHalls(M3dWorld *w, int room, uint8_t *hangs)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    int next = 0, any = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) any |= l->kind == kRoughHall;
    if (!any) return 0;
    HiddenFeet(w);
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
            black += w->ground[i] == kM3dVoid || !x || x == gw - 1 || i < gw || i + gw >= n;      /* the map's edge is as good */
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
            /* What stands before the wall at its foot stays on the ground, and what is painted of it above that on the wall. */
            if (foot == y + 1 && w->walk[foot * gw + x])
                for (int n = Proud(w, x, foot); n > 0; n--, foot--) {
                    const int o = (foot - 1) * gw + x;
                    w->low[o] = w->high[o] = w->level[o] = w->level[foot * gw + x], hangs[o] = 0, stone[o] = 4;
                }
            if (foot >= 0 && y >= foot) continue;
            const float up = foot < 0 ? depth[i] : (float)((foot - y) * kM3dNode), base = foot < 0 ? w->level[i] : w->level[foot * gw + x];      /* top and front stand on one floor, or the top juts out */
            w->low[i] = w->high[i] = base + fminf(up, depth[i]), hangs[i] = 0;
        }
    }
    if (stone && depth && todo) Edges(w, stone, depth, todo);
    /* A pillar in the room is one piece on one foot: column by column its drawing had several. What lies on the floor stays there. */
    for (int s = 0; stone && depth && todo && s < n; s++) {
        if (stone[s] == 1 || stone[s] == 4 || !w->cover[s] || !depth[s]) continue;
        int end = 1, foot = 0, x0 = gw, x1 = 0, upright = 0, sunken = 0;
        todo[0] = s, stone[s] = 4;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, y = i / gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            foot = y >= foot ? y + 1 : foot, x0 = x < x0 ? x : x0, x1 = x > x1 ? x : x1;
            upright |= w->high[i] > w->level[i] + kStep, sunken |= w->high[i] < w->level[i] - kStep;
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && stone[near[d]] != 1 && stone[near[d]] != 4 && w->cover[near[d]] && depth[near[d]]) stone[near[d]] = 4, todo[end++] = near[d];
        }
        if ((!upright && !sunken) || x1 - x0 >= kWidest || foot >= gh) continue;
        /* It lies below its own floor and south of it is the block: it is the head of a pillar one sees from behind and stands on the block's edge. The floor goes on below. */
        const int at = foot * gw + (x0 + x1) / 2, edge = sunken && !w->walk[at] && stone[at] == 1;
        if (!upright && !edge) continue;
        const float base = edge ? w->low[at] : w->level[at];
        for (int k = 0; k < end; k++) {
            const float up = (float)((foot - todo[k] / gw) * kM3dNode);
            w->high[todo[k]] = base + fminf(up, depth[todo[k]] + 16), hangs[todo[k]] = 0;
            if (edge && w->walk[todo[k]]) w->low[todo[k]] = w->level[todo[k]];
        }
    }
    if (stone && depth && todo) Machines(w, stone, depth, todo);
    for (int i = 0; stone && i < n; i++) w->marks[i] = (uint8_t)((w->marks[i] & ~kM3dStone) | (stone[i] == 1));
    w->halls = stone && depth && todo;
    free(stone), free(depth), free(todo);
    return 1;
}

/* The floor that ends at the northern edge of this node: its last node. The block's top may be on BG1, with the ground under it: then the floor ends
 * further north. -1: there is a wall's foot, and the picture goes on with the block at once. */
int M3dHallFloor(const M3dWorld *w, int own, int first)
{
    const int gw = w->nodes_w;
    int near = own - gw;
    const float h = M3dHallTop(w, near);
    while (near / gw > first && !w->walk[near] && w->cover[near] && fabsf(w->low[near] - h) < 1) near -= gw;
    if (w->walk[near] && fabsf(w->low[near] - h) < 1) return near;
    return w->marks[own] & kM3dStone && w->marks[own - gw] & kM3dStone ? -1 : own - gw;
}

/* South of a floor the block's top begins as far away as it is high: raised any nearer it would hide the floor. What lies between, no picture shows;
 * from beside it one looks in there. The floor goes on: its last rows mirrored, there and back again. Where the picture is black south of the floor it stays
 * black: carpets lay there a second time. */
void M3dHallGaps(const M3dWorld *w, M3dModel *m, int texture)
{
    enum { kMost = 16, kRim = 6 };         /* nodes of floor that are taken; so far north of the block its rim may reach over black */
    const int gw = w->nodes_w, first = w->y / kM3dNode > w->north ? w->y / kM3dNode : w->north;
    if (!w->halls || w->flat) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = first + 1; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            const int own = gy * gw + gx;
            const float h = M3dHallTop(w, own - gw), l = M3dHallCorner(w, NULL, NULL, own - gw, gx, gy), r = M3dHallCorner(w, NULL, NULL, own - gw, gx + 1, gy);
            const float to_l = M3dHallCorner(w, NULL, NULL, own, gx, gy) - l, to_r = M3dHallCorner(w, NULL, NULL, own, gx + 1, gy) - r, all = fmaxf(to_l, to_r);
            if (gx < w->west || gx >= w->east || fminf(to_l, to_r) < -0.5f || all < 0.5f) continue;
            int near = M3dHallFloor(w, own, first), run = 1;
            if (near < 0) continue;
            const int floor = w->walk[near];
            int black = -1;
            for (int k = 0, i = own; k < kRim && i >= 0 && black < 0 && (i >= near || !w->walk[i]); k++, i -= gw) if (w->plain[i] & kM3dBlackNode) black = i;
            near = (black < 0 ? near : black) / gw;
            while (run < kMost && black < 0 && near - run >= first && !w->walk[(near - run) * gw + gx] == !floor && fabsf(M3dHallTop(w, (near - run) * gw + gx) - h) < 1) run++;
            const float x0 = (float)(gx * kM3dNode), x1 = x0 + kM3dNode, end = (float)(near + 1) * kM3dNode, leg = (float)(run * kM3dNode), z = (float)(gy * kM3dNode);
            for (int k = 0; (float)k * leg < all; k++) {
                const float a = (float)k * leg, b = fminf(a + leg, all), va = k & 1 ? end - leg : end, vb = k & 1 ? va + b - a : va - b + a;
                M3dQuad(m, (M3dVertex){ x0, l, z + l + to_l * a / all, x0, va, 1 }, (M3dVertex){ x1, r, z + r + to_r * a / all, x1, va, 1 },
                        (M3dVertex){ x1, r, z + r + to_r * b / all, x1, vb, 1 }, (M3dVertex){ x0, l, z + l + to_l * b / all, x0, vb, 1 });
            }
        }
}

static int Hides(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, int cell)
{
    for (int k = 0; k < 256; k++) if (!M3dWorldDot(vram, tiles1, w->bg1[cell], k & 15, k >> 4)) return 0;
    return 1;
}

/* Behind a free pillar the artist left the wall it was copied from: the game never shows it, but in 3D the pillar's top leans away and it lies on the
 * floor. What BG1 hides wholly and nobody sees on an open floor anywhere in the room is painted like the nearest open floor. Below the pillar itself it
 * stays behind the pillar. Where the picture is black north of the wall it is black behind it too. */
void M3dHallBehind(M3dWorld *w, const uint16_t *vram, uint32_t tiles1)
{
    enum { kFar = 8 /* cells */, kWords = 0x2000, kOften = 4 /* cells: fewer, and it is a doorway's */, kShade = 12 /* nodes */ };
    static const int kWay[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
    const int cw = w->cells_w, ch = w->cells_h, gw = w->nodes_w;
    uint8_t *floor = calloc((size_t)(cw * ch), 1), seen[kWords] = { 0 };
    for (int c = 0; floor && c < cw * ch; c++) {
        const int n = c / cw * 4 * gw + c % cw * 4;
        int open = !w->moving[c];
        for (int k = 0; k < 16 && open; k++) { const int i = n + (k >> 2) * gw + (k & 3); open = w->walk[i] && !w->cover[i]; }
        uint8_t *often = &seen[w->bg2[c] & (kWords - 1)];
        if (open) floor[c] = 1, *often = (uint8_t)(*often + (*often < kOften));
    }
    for (int c = 0; floor && c < cw * ch; c++) {
        const int n = c / cw * 4 * gw + c % cw * 4, word = w->bg2[c] & (kWords - 1);
        if (!w->cover[n + gw + 1] || w->moving[c] || seen[word] >= kOften || !Hides(w, vram, tiles1, c)) continue;
        int to = -1;
        for (int d = 1; d <= kFar && to < 0; d++)
            for (int k = 0; k < 4 && to < 0; k++) {
                const int x = c % cw + d * kWay[k][0], y = c / cw + d * kWay[k][1];
                if (x >= 0 && y >= 0 && x < cw && y < ch && floor[y * cw + x] && seen[w->bg2[y * cw + x] & (kWords - 1)] >= kOften) to = y * cw + x;
            }
        for (int k = 0; k < 16; k++) {
            const int i = n + (k >> 2) * gw + (k & 3);
            if (w->high[i] < w->low[i] + kStep && w->walk[i]) continue;
            if (!w->walk[i]) w->low[i] = fminf(w->low[i], w->high[i] - 1);
            else if (to >= 0) w->meant[i] |= 16, w->beside[i] = ((to / cw - c / cw) * gw + to % cw - c % cw) * 4;
        }
    }
    for (int i = 0; i < gw * w->nodes_h; i++) {
        if (!w->cover[i] || w->high[i] < w->low[i] + kStep) continue;
        for (int k = 1, at = i - gw; k <= kShade && at >= 0 && w->cover[at]; k++, at -= gw) if (w->plain[at] & kM3dBlackNode) { w->meant[i] |= 48; break; }
    }
    free(floor);
}
