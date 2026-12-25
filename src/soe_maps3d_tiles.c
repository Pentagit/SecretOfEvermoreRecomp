/*
 * 3D maps: what somebody said about single tiles (docs/3d/tiles.md) and about the space of whole rooms
 * (docs/3d/shape-language.md). Someone looked at them; the general rule only guesses.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const M3dTile kTiles[] = {
#include "soe_maps3d_tiles.inc"
};

const M3dTile *M3dTileOf(uint32_t graphic)
{
    size_t low = 0, high = sizeof kTiles / sizeof *kTiles;
    while (low < high) {
        const size_t mid = (low + high) / 2;
        if (kTiles[mid].graphic == graphic) return &kTiles[mid];
        if (kTiles[mid].graphic < graphic) low = mid + 1; else high = mid;
    }
    return NULL;
}

static const M3dRough kRough[] = {
#include "soe_maps3d_rough.inc"
};

/* The lines of a room are asked for again and again, some for every node of it: so each knows the next one, and nobody walks through the other
 * thousands. That walk was a third of what measuring a room took, in some two thirds. */
enum { kLines = sizeof kRough / sizeof *kRough, kTried = 1024 /* more of them, while one tries */ };
static const M3dRough *s_rough = kRough;
static uint16_t s_line[256], s_after[kLines + kTried];      /* a room's first line, and the next of the same room after each: + 1, 0 for none */
_Static_assert(kLines + kTried < 65535, "a line's number has 16 bits");

/* ---- lines to try ---- */

/* `1 << 2 | 1 << 3`, `16`, `-8`. */
static int Number(const char **at)
{
    int all = 0;
    for (;;) {
        char *end;
        long v = strtol(*at, &end, 0);
        if (end == *at) break;
        *at = end + strspn(end, " ");
        if (!strncmp(*at, "<<", 2)) v <<= strtol(*at + 2, &end, 0), *at = end + strspn(end, " ");
        all |= (int)v;
        if (**at != '|') break;
        ++*at;
    }
    return all;
}

/* SOE_MAPS3D_ROUGH=<file>: the lines of a copy of soe_maps3d_rough.inc instead of the built in ones, so that one can try a line without building. */
static int ReadLines(const char *file)
{
    static const char *const kName[] = {
    "Tall", "Drop", "Low", "Face", "Picture", "Sky", "Sparks", "Flat", "Cliff", "Level", "Ramp", "RampEast", "RampWest", "Grass", "Rock", "Thing",
    "RampNorthWest", "RampNorthEast", "Pipe", "Foot", "Tar", "Post", "Plane", "Shade", "Dip", "Pit", "Hall", "Side", "Cut", "Edge", "Gap", "Window",
    "Block", "Card", "Body", "Grate", "Well", "Tube", "Stone", "Giant", "Shell", "Leg", "Limb", "Shine", "Beam", "Acid", "Tree", "Heaven"
    };
    static M3dRough tried[kLines + kTried];
    char text[512];
    int n = 0;
    FILE *f = fopen(file, "r");
    if (!f) { fprintf(stderr, "[maps3d] cannot read %s\n", file); return kLines; }
    while (n < kLines + kTried && fgets(text, sizeof text, f)) {
        const char *at = strchr(text, '{');
        char name[32];
        int v[8] = { 0 }, count = 1, kind = -1;
        if (!at || at != text + strspn(text, " ")) continue;
        at++, v[0] = Number(&at);
        if (sscanf(at, ", kRough%31[A-Za-z]", name) != 1) continue;
        for (int k = 0; k < (int)(sizeof kName / sizeof *kName); k++) if (!strcmp(kName[k], name)) kind = k;
        at = strstr(at, name) + strlen(name);
        while (count < 8 && *(at += strspn(at, " ")) == ',') at++, v[count++] = Number(&at);
        if (kind < 0) { fprintf(stderr, "[maps3d] no such line: kRough%s\n", name); continue; }
        tried[n++] = (M3dRough){ (uint8_t)v[0], (uint8_t)kind, (int16_t)v[1], (int16_t)v[2], (int16_t)v[3], (int16_t)v[4], (int16_t)v[5], (uint8_t)v[6] };
    }
    fclose(f);
    s_rough = tried;
    return n;
}

static void LinkLines(void)
{
    static int done;
    if (done) return;
    const char *file = getenv("SOE_MAPS3D_ROUGH");
    for (int k = (file && *file ? ReadLines(file) : kLines) - 1; k >= 0; k--) s_after[k] = s_line[s_rough[k].room], s_line[s_rough[k].room] = (uint16_t)(k + 1);
    done = 1;
}

const M3dRough *M3dRoughOf(int room, int *next)
{
    LinkLines();
    if (room < 0 || room > 255) return NULL;
    const int k = *next ? s_after[*next - 1] : s_line[room];
    if (!k) return NULL;
    *next = k;
    return &s_rough[k - 1];
}

/* ---- the space of a room ---------------------------------------------------------------------- */

enum { kFloorAt, kPoolAt, kWallOn, kRampAlong, kBankUp, kDomeOver, kConeOver, kEmpty, kThingOn, kPanelOn, kPlaneOn, kBackOn, kSideOn };

/* One entry of a shape.json. `v`: floor, pool: height; wall: base, height; ramp: x, y, height of both ends; bank: height;
 * dome and cone: x and y of the peak, base, top; an upright thing: base, the row of its foot, how high it is; a panel: as a ramp, and in `feet` how far it bows; a plane: the same, for
 * the room's own walls and rims; a back: two columns, a row, the height there and that at its foot; a side: a column, two
 * rows with their heights, how far it reaches down.
 * `layers`: 1 BG1, 2 BG2, 4 a tree's crown, 8 painted on BG2 but no ground, 16 an animal or a person, 32 a roof someone stands on. A wall's further numbers: how deep the block behind it
 * is, how high at its back, 1 for a top nobody painted. */
typedef struct Described { uint8_t room, kind, layers; uint16_t area, areas, foot, feet; float v[6]; } Described;
#include "soe_maps3d_shapes.inc"

static int Inside(const Described *d, float x, float y)
{
    const int16_t *p = kPoints + d->area * 2;
    int in = 0;
    for (int i = 0, j = d->areas - 1; i < d->areas; j = i++) {
        const float xi = p[i * 2], yi = p[i * 2 + 1], xj = p[j * 2], yj = p[j * 2 + 1];
        if ((yi > y) != (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) in = !in;
    }
    return in;
}

/* 0 at the peak, 1 at the outline, along the line from the peak through the place. */
static float Share(const Described *d, float x, float y)
{
    const int16_t *p = kPoints + d->area * 2;
    const float dx = x - d->v[0], dy = y - d->v[1];
    float best = INFINITY;
    for (int i = 0, j = d->areas - 1; i < d->areas; j = i++) {
        const float ex = (float)(p[j * 2] - p[i * 2]), ey = (float)(p[j * 2 + 1] - p[i * 2 + 1]), det = ex * dy - ey * dx;
        if (fabsf(det) < 1e-6f) continue;
        const float wx = (float)p[i * 2] - d->v[0], wy = (float)p[i * 2 + 1] - d->v[1], t = (ex * wy - ey * wx) / det, u = (dx * wy - dy * wx) / det;
        if (t > 0 && u >= 0 && u <= 1 && t < best) best = t;
    }
    return best == INFINITY ? 0 : fminf(1, 1 / best);
}

/* The height an entry gives a place, NAN if it says nothing about it. */
static float HeightAt(const Described *d, float x, float y)
{
    if (d->areas && !Inside(d, x, y)) return NAN;
    const float *v = d->v;
    if (d->kind == kFloorAt || d->kind == kPoolAt || d->kind == kEmpty) return v[0];
    if (d->kind == kThingOn) return v[0] + M3dClamp(v[1] - y, 0, v[2]);
    if (d->kind == kRampAlong) {
        const float dx = v[3] - v[0], dy = v[4] - v[1], t = ((x - v[0]) * dx + (y - v[1]) * dy) / (dx * dx + dy * dy);
        return v[2] + (v[5] - v[2]) * M3dClamp(t, 0, 1);
    }
    if (d->kind == kDomeOver || d->kind == kConeOver) {
        const float t = Share(d, x, y);
        return v[2] + (v[3] - v[2]) * (d->kind == kConeOver ? 1 - t : sqrtf(1 - t * t));
    }
    for (int i = 0; d->kind == kWallOn && i + 1 < d->feet; i++) {
        const int16_t *p = kPoints + (d->foot + i) * 2;
        if (x < p[0] || x >= p[2]) continue;
        const float up = (float)p[1] + (float)(p[3] - p[1]) * (x - (float)p[0]) / (float)(p[2] - p[0]) - y;
        if (up > 0 && up <= v[1]) return v[0] + up;
    }
    return NAN;
}

/* The nodes an entry can say something about: its outline's box, as x0 y0 x1 y1 with the ends left out. */
static void Reach(const M3dWorld *w, const Described *d, int box[4])
{
    float x0 = 0, y0 = 0, x1 = (float)w->w, y1 = (float)w->h;
    const int points = d->areas ? d->areas : d->kind == kWallOn ? d->feet : 0;
    const int16_t *p = kPoints + (d->areas ? d->area : d->foot) * 2;
    for (int i = 0; i < points; i++) {
        const float x = p[i * 2], y = p[i * 2 + 1], up = d->areas ? 0 : d->v[1];
        x0 = i ? fminf(x0, x) : x, x1 = i ? fmaxf(x1, x) : x, y0 = i ? fminf(y0, y - up) : y - up, y1 = i ? fmaxf(y1, y) : y;
    }
    box[0] = (int)M3dClamp(floorf(x0 / kM3dNode) - 1, 0, (float)w->nodes_w), box[1] = (int)M3dClamp(floorf(y0 / kM3dNode) - 1, 0, (float)w->nodes_h);
    box[2] = (int)M3dClamp(floorf(x1 / kM3dNode) + 2, 0, (float)w->nodes_w), box[3] = (int)M3dClamp(floorf(y1 / kM3dNode) + 2, 0, (float)w->nodes_h);
}

/* The ground under what is painted on BG2 and is none: the nearest floor beside it a whole number of cells away. */
static void Beneath(M3dWorld *w)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int i = 0; i < gw * gh; i++) {
        if (!(w->meant[i] & 4)) continue;
        for (int loose = 0; loose < 2 && !w->beside[i]; loose++)
            for (int d = 4; d <= 48 && !w->beside[i]; d += 4)
                for (int k = 0; k < 4 && !w->beside[i]; k++) {
                    static const int kX[4] = { 1, -1, 0, 0 }, kY[4] = { 0, 0, -1, 1 };
                    const int x = i % gw + kX[k] * d, y = i / gw + kY[k] * d, j = y * gw + x;
                    if (x >= 0 && y >= 0 && x < gw && y < gh && !(w->meant[j] & 4) && (loose || (w->walk[j] && !w->cover[j]))) w->beside[i] = j - i;
                }
    }
}

int M3dShapeRoom(M3dWorld *w, int room)
{
    const int n = w->nodes_w * w->nodes_h;
    int any = 0;
    memset(w->meant, 0, (size_t)n), memset(w->beside, 0, (size_t)n * sizeof *w->beside);      /* also of a room nobody described: M3dHallBehind adds to them */
    for (size_t k = 0; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        Described entry = kDescribed[k], *d = &entry;
        if (d->room != room || d->kind == kBankUp || d->kind >= kPanelOn) continue;      /* a bank is what the general rule makes anyway */
        /* A BG1 that scrolls by itself (bushes before a street) lies over other places at every step: only BG2 has a shape. */
        if (w->apart && !((entry.layers &= 0xFE) & 2)) continue;
        if (!any) for (int i = 0; i < n; i++) w->said[0][i] = w->said[1][i] = NAN;
        any = 1;
        int box[4];
        Reach(w, d, box);
        for (int at = 0; at < (box[2] - box[0]) * (box[3] - box[1]); at++) {
            const int i = (box[1] + at / (box[2] - box[0])) * w->nodes_w + box[0] + at % (box[2] - box[0]);
            const float h = HeightAt(d, (float)(i % w->nodes_w * kM3dNode + kM3dNode / 2), (float)(i / w->nodes_w * kM3dNode + kM3dNode / 2));
            if (isnan(h)) continue;
            if (d->kind == kThingOn && d->layers & 16 && !isnan(w->said[1][i])) continue;      /* it sits on what is said already: a roof goes on under a dove */
            if (d->kind == kThingOn) {
                /* Its outline is generous: only what no tile calls ground belongs to it. A crown (4) is one piece, on its
                 * own tree's foot, also where its tiles would hang at the usual height. */
                const int cell = (i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2);
                const M3dTile *one = w->tile1[cell], *two = w->tile2[cell];
                if (d->layers & 1 && w->cover[i] && (!one || one->stands == kStands || (d->layers & 4 && one->stands == kHangs))) w->said[1][i] = h, w->meant[i] |= 1;
                if ((d->layers & 7) == 6) {                 /* leaves on BG2: up to the rest of the crown, open ground below */
                    if (isnan(w->said[0][i])) w->said[0][i] = w->level[i];
                    w->said[1][i] = h, w->meant[i] |= 7 | (w->cover[i] ? 0 : 8), w->cover[i] = 1;
                } else if (d->layers & 2 && !w->cover[i] && two && two->stands == kStands) w->said[0][i] = h, w->meant[i] |= 2;
                continue;
            }
            if (d->layers & 8) {                      /* the ground goes on under it: what it was said to be before */
                if (!w->cover[i]) w->meant[i] |= 8, w->cover[i] = 1;
                if (d->layers & 2) w->meant[i] |= 4;     /* BG2's half too where BG1 has some of it */
                w->said[1][i] = h, w->meant[i] |= 1;
                continue;
            }
            if (d->layers & 2 && w->meant[i] & 8) w->meant[i] &= 2, w->cover[i] = 0;
            /* Who walks behind a thing on BG1 stands on BG2's floor; on a bridge over sunken water, on the bridge. */
            if (d->layers & 2) w->said[0][i] = h, w->meant[i] = (uint8_t)((w->meant[i] & ~2) | ((d->layers & 31) == 2 ? 2 : 0));      /* said for BG2 alone it beats the tile's own entry, as for BG1 */
            if (d->layers & 1) w->said[1][i] = h, w->meant[i] = (uint8_t)((w->meant[i] & 2) | ((d->layers & 31) == 1));
            if (w->walk[i] && (d->layers & 2 || w->said[0][i] < -1) && (d->kind == kFloorAt || d->kind == kRampAlong)) w->level[i] = h;
        }
    }
    if (any) Beneath(w);
    for (size_t k = 0; any && k < sizeof kClean / sizeof *kClean; k++) {
        const int c = kClean[k].cell & 0x7FFF, hidden = kClean[k].cell >> 15, to = kClean[k].clean, x = c % w->cells_w * 4, y = c / w->cells_w * 4;
        if (kClean[k].room != room || c >= w->cells_w * w->cells_h || to >= w->cells_w * w->cells_h) continue;
        for (int i = 0; i < 16; i++) {
            const int node = (y + (i >> 2)) * w->nodes_w + x + (i & 3);
            if (!(w->meant[node] & 4) && !hidden) w->meant[node] |= 16, w->beside[node] = (to / w->cells_w * 4 - y) * w->nodes_w + to % w->cells_w * 4 - x;
            else if (hidden && w->meant[node] & 4) w->beside[node] = (to / w->cells_w * 4 - y) * w->nodes_w + to % w->cells_w * 4 - x;      /* behind a wall */
        }
    }
    return any;
}

void M3dShapeStands(M3dWorld *w, int room)
{
    for (size_t k = 0; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        const Described *d = &kDescribed[k];
        int box[4];
        if (d->room != room || !(d->layers & 32)) continue;
        Reach(w, d, box);
        for (int y = box[1]; y < box[3]; y++)
            for (int x = box[0]; x < box[2]; x++) {
                const float h = HeightAt(d, (float)(x * kM3dNode + kM3dNode / 2), (float)(y * kM3dNode + kM3dNode / 2));
                if (!isnan(h)) w->level[y * w->nodes_w + x] = h;
            }
    }
}

int M3dShapeAlive(int room, float x, float y)
{
    for (size_t k = 0; k < sizeof kDescribed / sizeof *kDescribed; k++)
        if (kDescribed[k].room == room && kDescribed[k].kind == kThingOn && kDescribed[k].layers & 16 && Inside(&kDescribed[k], x, y)) return 1;
    return 0;
}

int M3dShapeBlock(int room, int *next, M3dBlock *b)
{
    for (size_t k = (size_t)*next; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        const Described *d = &kDescribed[k];
        if (d->room != room || d->kind != kWallOn || d->v[2] <= 0 || d->feet < 2) continue;
        const int16_t *p = kPoints + d->foot * 2, *q = p + (d->feet - 1) * 2;
        *b = (M3dBlock){ p[0], q[0], p[1], d->v[0], d->v[1], d->v[2], d->v[3], d->v[4] > 0 };
        *next = (int)k + 1;
        return 1;
    }
    return 0;
}

int M3dShapePanel(int room, int *next, M3dPanel *p)
{
    for (size_t k = (size_t)*next; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        const Described *d = &kDescribed[k];
        const int alive = d->kind == kThingOn && d->layers & 16;
        if (d->room != room || !(alive || d->kind == kPanelOn || d->kind == kPlaneOn)) continue;
        *p = (M3dPanel){ .layers = d->layers & 3, .points = d->areas, .point = kPoints + d->area * 2, .bow = alive ? 0 : d->feet, .alive = alive, .plane = d->kind == kPlaneOn };
        if (alive) p->at[1] = d->v[1], p->at[2] = d->v[0], p->up[1] = -1;
        else {
            const float dx = d->v[3] - d->v[0], dy = d->v[4] - d->v[1], n = (d->v[5] - d->v[2]) / (dx * dx + dy * dy);
            p->at[0] = d->v[0], p->at[1] = d->v[1], p->at[2] = d->v[2], p->up[0] = dx * n, p->up[1] = dy * n;
        }
        *next = (int)k + 1;
        return 1;
    }
    return 0;
}

int M3dShapeBack(int room, int *next, float v[6])
{
    for (size_t k = (size_t)*next; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        if (kDescribed[k].room != room || kDescribed[k].kind < kBackOn) continue;
        for (int i = 0; i < 6; i++) v[i] = kDescribed[k].v[i];
        *next = (int)k + 1;
        return kDescribed[k].kind - kBackOn + 1;
    }
    return 0;
}
