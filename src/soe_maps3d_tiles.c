/*
 * 3D maps: what somebody said about single tiles (docs/3d/tiles.md) and about the space of whole rooms
 * (docs/3d/shape-language.md). Someone looked at them; the general rule only guesses.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stddef.h>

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

/* ---- the space of a room ---------------------------------------------------------------------- */

enum { kFloorAt, kPoolAt, kWallOn, kRampAlong, kBankUp, kDomeOver, kConeOver, kEmpty };

/* One entry of a shape.json. `v`: floor, pool: height; wall: base, height; ramp: x, y, height of both ends; bank: height;
 * dome and cone: x and y of the peak, base, top. */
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

int M3dShapeRoom(M3dWorld *w, int room)
{
    const int n = w->nodes_w * w->nodes_h;
    int any = 0;
    for (size_t k = 0; k < sizeof kDescribed / sizeof *kDescribed; k++) {
        const Described *d = &kDescribed[k];
        if (d->room != room || d->kind == kBankUp) continue;      /* a bank is what the general rule makes anyway */
        if (!any) for (int i = 0; i < n; i++) w->said[0][i] = w->said[1][i] = NAN, w->meant[i] = 0;
        any = 1;
        for (int i = 0; i < n; i++) {
            const float h = HeightAt(d, (float)(i % w->nodes_w * kM3dNode + kM3dNode / 2), (float)(i / w->nodes_w * kM3dNode + kM3dNode / 2));
            if (isnan(h)) continue;
            if (d->layers & 2) w->said[0][i] = h;
            if (d->layers & 1) w->said[1][i] = h, w->meant[i] = d->layers == 1;
            if (w->walk[i] && (d->kind == kFloorAt || d->kind == kRampAlong)) w->level[i] = h;
        }
    }
    return any;
}
