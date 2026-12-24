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

/* A flight that runs sideways has edges of 45 degrees: cells half blocked, which carry no stair bit though half of them is steps. As level floor
 * they joined the steps crosswise, and the flight fell to splinters. */
static int Stairs(const M3dWorld *w, int node)
{
    const int cw = w->cells_w, cx = node % w->nodes_w >> 2, cy = node / w->nodes_w >> 2, cell = cy * cw + cx, own = StairsOf(w->collision[cell]), shape = w->collision[cell] & 15;
    if (own || shape == 0 || shape == 15) return own;
    const int near[4] = { cx ? cell - 1 : cell, cx + 1 < cw ? cell + 1 : cell, cy ? cell - cw : cell, cy + 1 < w->cells_h ? cell + cw : cell };
    for (int k = 0; k < 4; k++) { const int kind = StairsOf(w->collision[near[k]]); if (kind > 1) return kind; }
    return 0;
}

/* The climb from a node to its neighbour (dx, dy). */
static float Climb(int kind, int dx, int dy)
{
    return kind == 1 ? -kClimb * (float)(dy * kM3dNode) : kind == 2 ? (float)(dx * kM3dNode) : kind == 3 ? -(float)(dx * kM3dNode) : 0;
}

enum { kPocket = 32, kLoose = 2 };       /* nodes: less floor than that, away from everything, says nothing about its height */

/* From one node over all it can be walked to. A whole floor before the next stairs, so each floor is level. */
static void Walk(M3dWorld *w, int start, uint8_t *seen, int *floor, int *stairs)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    int floors = 0, steps = 0, step = 0, first[kPocket], count = 0;
    if (Stairs(w, start)) stairs[steps++] = start; else floor[floors++] = start;
    seen[start] = 1;
    w->level[start] = 0;
    while (floors || step < steps) {
        const int i = floors ? floor[--floors] : stairs[step++], x = i % gw, y = i / gw, here = Stairs(w, i);
        if (count < kPocket) first[count] = i;
        count++;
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
    for (int k = 0; count < kPocket && !steps && k < count; k++) seen[first[k]] = kLoose;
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
        /* A climb ends at kHighest, up or down. */
        int count[321] = { 0 }, usual = 0;
        for (int i = 0; i < n; i++) if (seen[i] == 1 && ++count[(int)w->level[i]] > count[usual]) usual = (int)w->level[i];
        for (int i = 0; i < n; i++) if (seen[i] == kLoose) w->level[i] = (float)usual;
    }
    free(seen);
    free(floor);
    free(stairs);
}

/* ---- classes ---------------------------------------------------------------------------------- */

/* The share of a cell's dots (of 16) that is green, and that is black. A cell of one dark colour is black too: the nothing around a room
 * is brown in a cave of lava. */
static void Tint(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, int cell, int *green, int *black)
{
    int first = 0, same = 0, dark = 0;
    *green = *black = 0;
    for (int k = 0; k < 16; k++) {
        const int x = (k & 3) * 4 + 2, y = (k >> 2) * 4 + 1;
        int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
        if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
        const int c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
        *black += r + g + b <= 7;
        if (!k) first = c, dark = r + g + b <= 16;
        same += c == first;
        /* Leaves, in the sun or in the dark; grey stone has a green tinge too, but as much blue. */
        *green += g > r && (g - b >= 4 || g >= 2 * (r > b ? r : b));
    }
    if (dark && same == 16) *black = 16;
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

/* The cells that show the nothing around the room: a rim. A post or a wall on the floor's edge has none of its colour.
 * kM3dRimOne: BG1 paints it; kM3dRimSeen: it is seen, on whichever layer. */
void M3dRims(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *rim)
{
    static uint16_t count[0x8000];
    const int cw = w->cells_w, cells = cw * w->cells_h;
    int nothing = -1;
    memset(rim, 0, (size_t)cells);
    memset(count, 0, sizeof count);
    for (int c = 0; c < cells; c++) {
        if (w->ground[(c / cw * 4 + 1) * w->nodes_w + c % cw * 4 + 1] != kM3dVoid) continue;
        int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[c], 5, 5);
        if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[c], 5, 5);
        const int colour = cgram[dot] & 0x7FFF;
        if (++count[colour] > (nothing < 0 ? 0 : count[nothing])) nothing = colour;
    }
    for (int c = 0; nothing >= 0 && !w->apart && c < cells; c++) {
        int one = 0, seen = 0;
        for (int k = 0; k < 64; k++) {
            const int x = k % 8 * 2 + (k >> 3 & 1), y = k / 8 * 2, over = M3dWorldDot(vram, tiles1, w->bg1[c], x, y);
            const int is = (cgram[over ? over : M3dWorldDot(vram, tiles2, w->bg2[c], x, y)] & 0x7FFF) == nothing;
            seen += is, one += is && over;
        }
        rim[c] = (uint8_t)((one >= 6 ? kM3dRimOne : 0) | (seen >= 16 ? kM3dRimSeen : 0));
    }
}

/* The floor goes on under a chest or a barrel, and BG2 shows it: the same tiles as where one walks. */
void M3dLaid(M3dWorld *w, const uint8_t *rim, uint8_t *laid)
{
    enum { kKinds = 0x2000, kTallest = 24, kGap = 4 };   /* a tile and its palette; nodes: what is taller is a wall painted on BG1; between two things */
    static uint16_t walked[kKinds], all[kKinds];
    const int gw = w->nodes_w, gh = w->nodes_h, cw = w->cells_w, cells = cw * w->cells_h;
    memset(walked, 0, sizeof walked);
    memset(all, 0, sizeof all);
    memset(laid, 0, (size_t)(gw * gh));
    for (int c = 0; c < cells; c++) {
        int open = 0;
        for (int k = 0; k < 16; k++) { const int i = (c / cw * 4 + (k >> 2)) * gw + c % cw * 4 + (k & 3); open += w->walk[i] && !w->cover[i]; }
        const int kind = w->bg2[c] % kKinds;
        all[kind]++, walked[kind] = (uint16_t)(walked[kind] + (open == 16));
    }
    for (int i = 0; i < gw * gh; i++) {
        const int cell = (i / gw >> 2) * cw + (i % gw >> 2), kind = w->bg2[cell] % kKinds;
        laid[i] = !w->walk[i] && !rim[cell] && w->ground[i] != kM3dVoid && walked[kind] >= 2 && walked[kind] * 3 >= all[kind];
    }
    for (int x = 0; x < gw; x++)
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            if (!laid[i]) continue;
            int top = y, some = 0;
            while (top >= 0 && (laid[top * gw + x] || w->cover[top * gw + x])) some |= w->cover[top * gw + x], top--;
            if (!some || y - top > kTallest) for (int k = y; k > top; k--) if (laid[k * gw + x]) laid[k * gw + x] = some ? 0 : 3;
            y = top;
        }
    /* From the floor beside it inward; what no floor reaches is something else. */
    for (int more = 1; more;) {
        more = 0;
        for (int i = 0; i < gw * gh; i++) {
            if (laid[i] != 1) continue;
            const int x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < gw * gh ? i + gw : -1 };
            for (int k = 3; k >= 0; k--) if (near[k] >= 0 && (w->walk[near[k]] || laid[near[k]] == 2)) { w->level[i] = w->level[near[k]], laid[i] = 2, more = 1; break; }
        }
    }
    for (int y = 0; y < gh; y++)
        for (int x = 1; x < gw; x++) {
            uint8_t *row = laid + y * gw;
            if (row[x] != 3 || row[x - 1] == 3) continue;
            int end = x;
            while (end < gw && row[end] == 3) end++;
            const int from = row[x - 1] == 2 || w->walk[y * gw + x - 1], to = end < gw && (row[end] == 2 || w->walk[y * gw + end]);
            if (end - x <= kGap && from && to) for (int k = x; k < end; k++) row[k] = 2, w->level[y * gw + k] = w->level[y * gw + x - 1];
        }
    for (int i = 0; i < gw * gh; i++) laid[i] = laid[i] == 2;
}

/* The colours the walked ground is painted with, by CGRAM index: at least one dot in a hundred each. */
static void GroundColours(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, uint8_t common[128])
{
    int count[128] = { 0 }, all = 0;
    for (int i = 0; i < w->nodes_w * w->nodes_h; i++) {
        if (!w->walk[i] || w->cover[i]) continue;
        const int x = i % w->nodes_w * kM3dNode + 1, y = i / w->nodes_w * kM3dNode + 1;
        const uint16_t word = w->bg2[(y >> 4) * w->cells_w + (x >> 4)];
        count[M3dWorldDot(vram, tiles2, word, x, y)]++, count[M3dWorldDot(vram, tiles2, word, x + 2, y + 1)]++, all += 2;
    }
    for (int c = 0; c < 128; c++) common[c] = (c & 15) && count[c] * 100 > all;
}

/* The rim of a path that BG1 draws over the rock beside it: a cell of the ground's own colours, with walked ground next to it. */
static int Rim(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, const uint8_t common[128], int cell)
{
    const int cw = w->cells_w, cx = cell % cw, cy = cell / cw;
    int dots = 0, same = 0, near = 0;
    for (int k = 0; k < 64; k++) {
        const int dot = M3dWorldDot(vram, tiles1, w->bg1[cell], k % 8 * 2 + (k >> 3 & 1), k / 8 * 2);
        dots += dot != 0, same += common[dot];
    }
    if (dots < 6 || same * 10 < dots * 9) return 0;
    for (int y = cy * 4 - 4; y < cy * 4 + 8; y++)
        for (int x = cx * 4 - 4; x < cx * 4 + 8; x++)
            near += x >= 0 && y >= 0 && x < w->nodes_w && y < w->nodes_h && w->walk[y * w->nodes_w + x];
    return near >= 16;
}

/* Cover looks at BG1 node by node. A whole drawing says more: a small one that stands free on the floor is a plant, a sign, a post, and
 * stands upright on its lowest row; a flat patch is no canopy because some of its tiles have priority. Rooms nobody described. */
void M3dPieces(M3dWorld *w, uint8_t *hangs, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int rims)
{
    enum { kWide = 12, kTall = 14, kLitter = 2 };        /* nodes: a free thing is no larger; what is lower lies on the ground */
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh;
    uint8_t common[128], *seen = calloc((size_t)n, 1);
    int *todo = malloc((size_t)n * sizeof *todo);
    if (!seen || !todo) { free(seen); free(todo); return; }
    GroundColours(w, vram, tiles2, common);
    for (int start = 0; start < n; start++) {
        if (seen[start] || !w->cover[start]) continue;
        int end = 1, free_ = 0, prior = 0, hung = 0, moves = 0, x0 = gw, y0 = gh, x1 = 0, y1 = 0;
        todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2);
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
            free_ += w->walk[i], prior += w->walk[i] && (w->bg1[cell] & 0x2000), hung += hangs[i] == kM3dHangs, moves += w->moving[cell] != 0;
            /* A gap of one node does not part a drawing: leaves have holes. */
            for (int j = y - 2; j <= y + 2; j++)
                for (int h = x - 2; h <= x + 2; h++)
                    if (h >= 0 && j >= 0 && h < gw && j < gh && !seen[j * gw + h] && w->cover[j * gw + h]) seen[j * gw + h] = 1, todo[end++] = j * gw + h;
        }
        const int inside = x0 > 0 && y0 > 0 && x1 < gw - 1 && y1 < gh - 1;
        if (inside && !moves && x1 - x0 < kWide && y1 - y0 < kTall && free_ * 10 >= end * 9) {
            const float ground = w->level[(y1 + 1) * gw + (x0 + x1) / 2];
            const int low = y1 - y0 < kLitter, small = low || (x1 - x0 < 8 && y1 - y0 < 7);      /* a tuft of grass: its shadow would be a few squares */
            for (int k = 0; k < end; k++) {
                const int i = todo[k];
                w->high[i] = low ? w->level[i] : ground + (float)((y1 + 1 - i / gw) * kM3dNode), hangs[i] = small ? kM3dSmall : kM3dFree;
            }
        } else if (rims && hung && prior * 2 < free_)
            for (int k = 0; k < end; k++) if (hangs[todo[k]] == kM3dHangs) w->high[todo[k]] = w->level[todo[k]], hangs[todo[k]] = 0;
    }
    for (int c = 0; rims && w->outdoors && c < w->cells_w * w->cells_h; c++)
        if (Rim(w, vram, tiles1, common, c))
            for (int k = 0; k < 16; k++) {
                const int i = (c / w->cells_w * 4 + (k >> 2)) * gw + c % w->cells_w * 4 + (k & 3);
                if (w->cover[i]) w->high[i] = w->level[i], hangs[i] = 0;
            }
    free(seen);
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
            : hangs[i] == kM3dHangs ? kM3dCanopy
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
