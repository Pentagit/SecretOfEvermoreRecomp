/*
 * 3D maps, what the parts of a room are (docs/renderer/world.md): how high each floor lies, and what each surface is.
 *
 * Levels. The collision word has two plane bits, but they only say who can meet whom: almost every room uses one plane, on
 * both ends of its stairs too. What does say "higher" are the stairs (bit 13, drift 0 to 2). So we walk through the room:
 * floors are level, stairs climb.
 */
#include "soe_maps3d_world.h"

#include <stdlib.h>
#include <string.h>

enum { kAlwaysOpen = 0x2000, kFar = 0x7FFF };
#define kHighest 160.0f
#define kClimb 0.5f              /* up the screen: half of the way is height, half is depth */

/* 0 no stairs, 1 straight, 2 rises to the east, 3 rises to the west. */
static int StairsOf(uint16_t word) { return (word & kAlwaysOpen) && (word & 15) <= 2 ? 1 + (word & 15) : 0; }

static int Stairs(const M3dWorld *w, int node)
{
    return StairsOf(w->collision[(node / w->nodes_w >> 2) * w->cells_w + (node % w->nodes_w >> 2)]);
}

/* The climb from a node to its neighbour (dx, dy). */
static float Climb(int kind, int dx, int dy)
{
    return kind == 1 ? -kClimb * (float)(dy * kM3dNode) : kind == 2 ? (float)(dx * kM3dNode) : kind == 3 ? -(float)(dx * kM3dNode) : 0;
}

/* From one node over all it can be walked to. A whole floor before the next stairs, so each floor is level. */
static void Walk(M3dWorld *w, int start, uint8_t *seen, int *floor, int *stairs)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    int floors = 0, steps = 0, step = 0;
    if (Stairs(w, start)) stairs[steps++] = start; else floor[floors++] = start;
    seen[start] = 1;
    w->level[start] = 0;
    while (floors || step < steps) {
        const int i = floors ? floor[--floors] : stairs[step++], x = i % gw, y = i / gw, here = Stairs(w, i);
        static const int kWay[4][2] = { { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 } };
        for (int k = 0; k < 4; k++) {
            const int dx = kWay[k][0], dy = kWay[k][1], nx = x + dx, ny = y + dy, n = ny * gw + nx;
            if (nx < 0 || ny < 0 || nx >= gw || ny >= gh || seen[n] || !w->walk[n]) continue;
            const int there = Stairs(w, n);
            /* Straight stairs are entered at their ends: beside them lies another level. */
            if ((here == 1 || there == 1) && here != there && dx) continue;
            seen[n] = 1;
            w->level[n] = M3dClamp(w->level[i] + (here ? Climb(here, dx, dy) : Climb(there, dx, dy)), -kHighest, kHighest);
            if (there) stairs[steps++] = n; else floor[floors++] = n;
        }
    }
}

void M3dLevels(M3dWorld *w)
{
    const int n = w->nodes_w * w->nodes_h;
    uint8_t *seen = calloc((size_t)n, 1);
    int *floor = malloc((size_t)n * sizeof *floor), *stairs = malloc((size_t)n * sizeof *stairs), any = 0;
    memset(w->level, 0, (size_t)n * sizeof *w->level);
    for (int i = 0; i < w->cells_w * w->cells_h && !any; i++) any = StairsOf(w->collision[i]);
    if (any && seen && floor && stairs) {
        for (int i = 0; i < n; i++) if (w->walk[i] && !seen[i] && !Stairs(w, i)) Walk(w, i, seen, floor, stairs);
        float low = 0;
        for (int i = 0; i < n; i++) if (w->level[i] < low) low = w->level[i];
        for (int i = 0; i < n; i++) if (w->walk[i]) w->level[i] -= low;
    }
    free(seen);
    free(floor);
    free(stairs);
}

/* ---- classes ---------------------------------------------------------------------------------- */

/* The share of a cell's dots (of 16) that is green, and that is black. */
static void Tint(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, int cell, int *green, int *black)
{
    *green = *black = 0;
    for (int k = 0; k < 16; k++) {
        const int x = (k & 3) * 4 + 2, y = (k >> 2) * 4 + 1;
        int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
        if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
        const int c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
        *black += r + g + b <= 7;
        /* Leaves, in the sun or in the dark; grey stone has a green tinge too, but as much blue. */
        *green += g > r && (g - b >= 4 || g >= 2 * (r > b ? r : b));
    }
}

/* Blocked nodes that touch: what reaches the map's edge or is large carries the room; what stands alone is a thing. */
static void SplitBlocked(M3dWorld *w, int *todo)
{
    const int gw = w->nodes_w, gh = w->nodes_h, large = 16 * 24;
    for (int start = 0; start < gw * gh; start++) {
        if (w->ground[start] != kM3dThing) continue;
        int end = 0, edge = 0;
        todo[end++] = start;
        w->ground[start] = kM3dWall;
        for (int n = 0; n < end; n++) {
            const int i = todo[n], x = i % gw, y = i / gw;
            edge |= x == 0 || y == 0 || x == gw - 1 || y == gh - 1;
            const int near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, y + 1 < gh ? i + gw : -1, y ? i - gw : -1 };
            for (int k = 0; k < 4; k++) if (near[k] >= 0 && w->ground[near[k]] == kM3dThing) w->ground[near[k]] = kM3dWall, todo[end++] = near[k];
        }
        /* Marked apart from what is still to be looked at; put right below. */
        if (!edge && end < large) for (int n = 0; n < end; n++) w->ground[todo[n]] = kM3dSurfaces;
    }
    for (int i = 0; i < gw * gh; i++) if (w->ground[i] == kM3dSurfaces) w->ground[i] = kM3dThing;
}

void M3dClassify(M3dWorld *w, const uint8_t *liquid, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, gh = w->nodes_h, cells = w->cells_w * w->cells_h;
    uint8_t *tint = calloc((size_t)cells, 1);            /* 1 green, 2 black */
    int *todo = malloc((size_t)(gw * gh) * sizeof *todo);
    memset(w->ground, kM3dFloor, (size_t)(gw * gh));
    if (tint && todo) {
        for (int c = 0; c < cells; c++) {
            int green, black;
            Tint(w, vram, tiles1, tiles2, cgram, c, &green, &black);
            tint[c] = black >= 15 ? 2 : green >= 8 ? 1 : 0;
        }
        for (int i = 0; i < gw * gh; i++) {
            const int cell = (i / gw >> 2) * w->cells_w + (i % gw >> 2);
            w->ground[i] = (uint8_t)(liquid[cell] ? kM3dLiquid : w->walk[i] ? (Stairs(w, i) ? kM3dStairs : kM3dFloor) : kM3dThing);
        }
        SplitBlocked(w, todo);
        for (int i = 0; i < gw * gh; i++) {
            const int cell = (i / gw >> 2) * w->cells_w + (i % gw >> 2);
            if (w->ground[i] != kM3dWall && w->ground[i] != kM3dThing) continue;
            if (tint[cell] == 2) w->ground[i] = kM3dVoid;
            else if (tint[cell] == 1) w->ground[i] = kM3dFoliage;
        }
    }
    free(tint);
    free(todo);
}

/* What BG1 is, once the heights are known. */
void M3dClassifyCover(M3dWorld *w, const uint8_t *hangs)
{
    const int gw = w->nodes_w;
    for (int i = 0; i < gw * w->nodes_h; i++) {
        const int cell = (i / gw >> 2) * w->cells_w + (i % gw >> 2);
        const M3dTile *one = w->cover[i] ? w->tile1[cell] : NULL, *two = w->tile2[cell];
        if (two && two->stands != kStays) w->ground[i] = two->is;
        if (one && one->stands != kStays) { w->over[i] = one->is; continue; }
        w->over[i] = (uint8_t)(!w->cover[i] ? kM3dNothing
            : w->moving[cell] == kM3dBurns && w->ground[i] != kM3dLiquid ? kM3dGlow
            : w->moving[cell] == kM3dStirs && w->ground[i] != kM3dLiquid ? kM3dCreature
            : w->ground[i] == kM3dStairs ? kM3dStairs
            : hangs[i] ? kM3dCanopy
            : !w->walk[i] ? w->ground[i]
            : w->high[i] < w->level[i] + 2 ? kM3dDecor : kM3dThing);
        if (w->cover[i] || w->ground[i] == kM3dLiquid) continue;
        if (w->moving[cell] == kM3dBurns) w->ground[i] = kM3dGlow;
        else if (w->moving[cell] == kM3dStirs) w->ground[i] = kM3dCreature;
    }
}

uint32_t M3dSurfaceColour(int surface)
{
    static const uint32_t kColour[kM3dSurfaces] = {
        [kM3dNothing] = 0x000000, [kM3dFloor] = 0x3B7DD8, [kM3dStairs] = 0xFFD400, [kM3dLiquid] = 0x00D5E0, [kM3dFoliage] = 0x2FB344,
        [kM3dWall] = 0xD8342B, [kM3dThing] = 0xFF8C1A, [kM3dVoid] = 0x4A4A55, [kM3dDecor] = 0xA45BE0, [kM3dCanopy] = 0xB6E35A,
        [kM3dCreature] = 0xFF6FB5, [kM3dGlow] = 0xFFFFFF, [kM3dFixture] = 0x5A96FF,
    };
    return kColour[surface];
}
