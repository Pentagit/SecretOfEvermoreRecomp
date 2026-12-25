/*
 * 3D maps, light (docs/renderer/light.md): the lights of a frame and the ray tracing.
 *
 * One sample per game pixel: its place in the room comes back from the picture's depth, its surface direction from its
 * neighbours. From there a ray goes to the sun and to every light in reach, over the heights of the room (M3dWorld.top) and
 * through the characters' silhouettes. How narrowly a ray clears an edge makes the shadow's edge soft.
 */
#include "soe_maps3d_light.h"
#include "soe_maps3d_props.h"
#include "soe_maps3d_lava.h"
#include "soe_maps3d_water.h"
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#define kStep 4.0f               /* map pixels between two looks at the heights */
#define kEasy 1.25f              /* light that is taken as it is */
#define kMost 2.1f               /* and the most a surface can get */
#define kSofter 7.0f             /* a larger number makes a harder shadow edge */

/* ---- the frame's lights ----------------------------------------------------------------------- */

static M3dLight s_light[kM3dMaxLights];
static int s_lights, s_room = -1;
static float s_day[3] = { 1, 1, 1 };

void M3dLightsDay(const float day[3]) { memcpy(s_day, day, sizeof s_day); }

void M3dLightsBegin(int room)
{
    if (room != s_room) s_lights = 0;
    s_room = room;
    for (int i = 0; i < s_lights; i++) s_light[i].seen = 0, s_light[i].to_r = s_light[i].to_g = s_light[i].to_b = 0;
}

void M3dLightSeen(int id, M3dLightKind kind, float x, float y, float z, float r, float g, float b, float radius)
{
    int i = 0;
    while (i < s_lights && s_light[i].id != id) i++;
    if (i == s_lights) {
        if (s_lights == kM3dMaxLights) {      /* full: the faintest that is going out makes room */
            for (i = 0; i < s_lights && s_light[i].seen; i++) {}
            if (i == s_lights) return;
        } else s_lights++;
        s_light[i] = (M3dLight){ .id = id, .x = x, .y = y, .z = z, .floor = -1e6f };
    }
    M3dLight *l = &s_light[i];
    /* A slot used again far away is another light: it did not fly there. */
    const float dx = x - l->x, dy = y - l->y, dz = z - l->z;
    const int jumped = dx * dx + dy * dy + dz * dz > 48 * 48;
    l->vx = jumped ? 0 : dx, l->vy = jumped ? 0 : dy, l->vz = jumped ? 0 : dz;
    l->kind = kind, l->seen = 1, l->age++;
    l->x = x, l->y = y, l->z = z, l->radius = radius;
    l->to_r = r, l->to_g = g, l->to_b = b;
}

void M3dLightOver(int id, float floor, int carrier)
{
    for (int i = 0; i < s_lights; i++) if (s_light[i].id == id) s_light[i].floor = floor, s_light[i].carrier = carrier;
}

void M3dLightSize(int id, float near, float wide, float tall)
{
    for (int i = 0; i < s_lights; i++) if (s_light[i].id == id) s_light[i].near = near, s_light[i].wide = wide, s_light[i].tall = tall;
}

void M3dLightsEnd(void)
{
    int n = 0;
    for (int i = 0; i < s_lights; i++) {
        M3dLight l = s_light[i];
        const float k = l.seen ? 0.45f : 0.2f;
        l.r += (l.to_r - l.r) * k, l.g += (l.to_g - l.g) * k, l.b += (l.to_b - l.b) * k;
        if (!l.seen) {                        /* going out: it drifts on as it last moved */
            l.x += l.vx, l.y += l.vy, l.z += l.vz;
            if (l.r + l.g + l.b < 0.03f) continue;
        }
        s_light[n++] = l;
    }
    s_lights = n;
}

int M3dLights(const M3dLight **out) { *out = s_light; return s_lights; }

float M3dShine(uint16_t colour, int warm_only)
{
    const int r = colour & 31, g = colour >> 5 & 31, b = colour >> 10 & 31;
    if (r >= 22 && g >= 7 && r - b >= 11 && r >= g) return 1;                           /* fire, lava */
    if (warm_only) return 0;
    const int most = r > g ? (r > b ? r : b) : (g > b ? g : b), least = r < g ? (r < b ? r : b) : (g < b ? g : b);
    return most >= 26 && most - least >= 11 ? 0.8f : most >= 30 && least >= 27 ? 0.5f : 0;  /* magic; white heat */
}

/* A lamp, a display, a heater: the bright dots of either layer are its light, and while there are hardly any it is off. */
static void Shine(const M3dWorld *w, const M3dEmitter *e, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int below = e->v < 0, reach = e->v ? abs(e->v) : 96, step = (e->x1 - e->x0) * (e->y1 - e->y0) > 48 * 48 ? 2 : 1;
    float n = 0, all = 0, sx = 0, sy = 0, c[3] = { 0, 0, 0 };
    for (int y = e->y0; y < e->y1 && y < w->h; y += step)
        for (int x = e->x0; x < e->x1 && x < w->w; x += step) {
            const int cell = (y >> 4) * w->cells_w + (x >> 4);
            const uint16_t two = cgram[M3dWorldDot(vram, tiles2, w->bg2[cell], x, y)], one = w->apart ? 0 : cgram[M3dWorldDot(vram, tiles1, w->bg1[cell], x, y)];
            int most[2];
            for (int k = 0; k < 2; k++) { const uint16_t v = k ? one : two; const int r = v & 31, g = v >> 5 & 31, b = v >> 10 & 31; most[k] = r > g ? (r > b ? r : b) : g > b ? g : b; }
            const uint16_t v = most[1] > most[0] ? one : two;
            /* What glows below a grating is painted dark: one sees little of it. */
            const float s = M3dClamp(((float)(most[1] > most[0] ? most[1] : most[0]) - (below ? 6 : 13)) / (below ? 8 : 14), 0, 1);
            all++, n += s, sx += s * (float)x, sy += s * (float)y;
            for (int k = 0; k < 3; k++) c[k] += s * (float)(v >> (5 * k) & 31);
        }
    if (all < 1 || n < all * 0.03f) return;
    const float x = sx / n, y = sy / n, most = fmaxf(c[0], fmaxf(c[1], c[2]));
    const int node = (int)y / kM3dNode * w->nodes_w + (int)x / kM3dNode;
    const float h = below || w->walk[node] ? w->level[node] : w->cover[node] && !w->apart ? w->high[node] : w->low[node];
    /* Purer than painted: a grey-green screen throws green light. Small ones are weak. */
    const float power = M3dClamp(sqrtf(n / all) * 1.7f, 0.45f, 1) * (below ? 1.5f : reach >= 140 ? 1.0f : 0.85f);
    for (int k = 0; k < 3; k++) c[k] = power * powf(c[k] / most, reach >= 140 ? 2.6f : 1.7f);
    const int id = 0xA0000 + e->id;
    M3dLightSeen(id, kLightGlow, x, h + (below ? 5 : w->walk[node] ? 12 : 2), y + h + (below || w->walk[node] ? 0 : 14), c[0], c[1], c[2], (float)reach);
    M3dLightOver(id, w->level[node], 0);
    M3dLightSize(id, (float)(e->x1 - e->x0) / 2 + 4, 0, 0);
}

/* The colours of a window's glass, or `stained` 0 where it has only one: a pane's lead and its bars are no colour. */
static M3dGlass Glass(const M3dWorld *w, const M3dEmitter *e, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, float x, float y)
{
    M3dGlass glass = { .x = (float)e->x0 - x, .y = (float)e->y0 - y, .w = (float)(e->x1 - e->x0), .h = (float)(e->y1 - e->y0) };
    float sum[kPanesY][kPanesX][3] = { 0 }, all[3] = { 0 }, away = 0;
    for (int py = e->y0; py < e->y1 && py < w->h; py++)
        for (int px = e->x0; px < e->x1 && px < w->w; px++) {
            const int cell = (py >> 4) * w->cells_w + (px >> 4), over = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], px, py);
            const int dot = over ? over : M3dWorldDot(vram, tiles2, w->bg2[cell], px, py);
            if (!dot || dot >= 128) continue;
            const float part[3] = { (float)(cgram[dot] & 31) / 31, (float)(cgram[dot] >> 5 & 31) / 31, (float)(cgram[dot] >> 10 & 31) / 31 };
            const float bright = fmaxf(part[0], fmaxf(part[1], part[2]));
            float *to = sum[(py - e->y0) * kPanesY / (e->y1 - e->y0)][(px - e->x0) * kPanesX / (e->x1 - e->x0)];
            for (int k = 0; k < 3; k++) to[k] += bright * part[k], all[k] += bright * part[k];
        }
    const float whole = all[0] + all[1] + all[2];
    if (whole <= 0) return glass;
    for (int i = 0; i < kPanesY * kPanesX; i++) {
        float *to = sum[i / kPanesX][i % kPanesX];
        const float one = to[0] + to[1] + to[2];
        for (int k = 0; k < 3; k++) away += fabsf(to[k] / fmaxf(one, 1e-3f) - all[k] / whole) * one / whole;
        /* Purer than painted: the drawing mixes every colour with white glints. */
        for (int k = 0; k < 3; k++) glass.part[i / kPanesX][i % kPanesX][k] = fmaxf(0, one / 3 + (to[k] - one / 3) * 4.0f) * (float)(kPanesX * kPanesY) / fmaxf(all[k], 0.15f * whole);
    }
    glass.stained = away > 0.05f;
    return glass;
}

void M3dLightsOfRoom(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram,
                     int scroll_x, int scroll_y, int extra, int added)
{
    const int reach = 96, x0 = scroll_x - extra - reach, x1 = scroll_x + 256 + extra + reach, y0 = scroll_y - reach, y1 = scroll_y + 224 + reach;
    for (int i = 0; i < w->emitters; i++) {
        const M3dEmitter *e = &w->emitter[i];
        if (e->kind == kEmitWell) {
            M3dLightSeen(0x80000 + e->id, kLightWell, (float)(e->x0 + e->x1) / 2, 0, (float)(e->y0 + e->y1) / 2, 1, 0.93f, 0.74f, 400);
            M3dLightSize(0x80000 + e->id, 0, (float)(e->x1 - e->x0) / 2, 0);
            continue;
        }
        if (e->x1 <= x0 || e->x0 >= x1 || e->y1 <= y0 || e->y0 >= y1) continue;
        if (e->kind == kEmitBeam) continue;                    /* M3dBeamsFind */
        if (e->kind == kEmitShine) { Shine(w, e, vram, tiles1, tiles2, cgram); continue; }
        /* A lake of lava is one light, and a million dots: every fourth says the same. */
        const int liquid = e->kind == kEmitLiquid, large = (e->x1 - e->x0) * (e->y1 - e->y0) > 96 * 96, window = e->kind == kEmitWindow || e->kind == kEmitPane, step = liquid || large ? 4 : window ? 2 : 1;
        if (e->kind == kEmitWindow && !added) continue;
        float n = 0, hot = 0, cold = 0, sx = 0, sy = 0, xx = 0, yy = 0, r = 0, g = 0, b = 0;
        for (int y = e->y0; y < e->y1 && y < w->h; y += step)
            for (int x = e->x0; x < e->x1 && x < w->w; x += step) {
                const int cell = (y >> 4) * w->cells_w + (x >> 4);
                if (e->kind == kEmitFlame || liquid ? !w->moving[cell] : 0) continue;
                int dot = w->apart ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
                /* A torch burns on BG2, and the wall behind it is added to it from BG1. */
                const int below = !dot || (added && e->kind == kEmitStill) ? M3dWorldDot(vram, tiles2, w->bg2[cell], x, y) : 0;
                if (!dot || (below && (cgram[below] >> 5 & 31) > (cgram[dot] >> 5 & 31))) dot = below;
                /* Outdoors only fire: a blue bird is no lamp. Inside a display or a teleporter shines in its own colour. */
                float s = dot ? M3dShine(cgram[dot], w->outdoors || e->kind != kEmitFlame) : 0;
                if (s > 0 && w->outdoors && e->kind != kEmitStill && (cgram[dot] >> 5 & 31) + 6 > (cgram[dot] & 31) && (cgram[dot] >> 10 & 31) > 6) s = 0;   /* pale sand is no fire */
                /* Someone said that these tiles shine: embers are darker than flames. Daylight is what is bright of it. */
                if (dot && e->kind == kEmitStill && s <= 0 && (cgram[dot] & 31) >= 12 && (cgram[dot] & 31) - (cgram[dot] >> 10 & 31) >= 8) s = 0.5f;
                /* A lit sign or a globe is pale. */
                if (dot && e->kind == kEmitStill && s <= 0 && (cgram[dot] & 31) + (cgram[dot] >> 5 & 31) >= 38) s = 0.4f;
                /* Fire that burns green. */
                if (dot && e->kind == kEmitStill && s <= 0 && (cgram[dot] >> 5 & 31) >= 14 && (cgram[dot] >> 5 & 31) >= (cgram[dot] & 31) + 5) s = 0.6f;
                if (e->kind == kEmitFlame && dot) { const int red = cgram[dot] & 31, green = cgram[dot] >> 5 & 31, blue = cgram[dot] >> 10 & 31; cold += (green > blue ? green : blue) >= 17 && (green > blue ? green : blue) >= red + 6; }
                if (window) s = dot && dot < 128 ? (float)((cgram[dot] & 31) + (cgram[dot] >> 5 & 31)) / 62 : 0, s *= s;
                if (e->kind == kEmitSpark) s = dot && (cgram[dot] & 31) >= 9 && (cgram[dot] & 31) - (cgram[dot] >> 10 & 31) >= 5 ? 1 : 0;
                hot += dot && (cgram[dot] & 31) >= 28 && (cgram[dot] >> 5 & 31) >= 27 && (cgram[dot] >> 10 & 31) >= 18;
                if (s <= 0) continue;
                const uint16_t c = cgram[dot];
                n += s, sx += s * (float)x, sy += s * (float)y, xx += s * (float)(x * x), yy += s * (float)(y * y);
                r += s * (float)(c & 31), g += s * (float)(c >> 5 & 31), b += s * (float)(c >> 10 & 31);
            }
        const float dots = n * (float)(step * step);
        if (dots < (liquid ? 200 : window ? 24 : 6)) continue;
        if (w->outdoors && cold > n * 0.4f) continue;         /* red and yellow beside blue and green: pennants in the wind */
        const float x = sx / n, y = sy / n, k = liquid ? fminf(1, dots / 1600) * 0.55f : M3dClamp(sqrtf(dots / 90), 0.5f, 1.3f);
        const int node = ((int)y / kM3dNode) * w->nodes_w + (int)x / kM3dNode;
        float h = w->cover[node] && !w->apart ? w->high[node] : w->low[node];
        /* Between two flames one sees the wall behind them: the light is where they are, not there. */
        for (int k = 0; k < 9 && !window && !w->apart && !w->described; k++) {
            const int near = node + (k % 3 - 1) + (k / 3 - 1) * w->nodes_w, at = near >= 0 && near < w->nodes_w * w->nodes_h && w->cover[near];
            if (at && w->high[near] + (float)((k / 3 - 1) * kM3dNode) > h) h = w->high[near] + (float)((k / 3 - 1) * kM3dNode);
        }
        if (e->kind == kEmitFlame) M3dPropsFlame(x, y, &h);
        /* A fire in a bowl or a ring of stones shines over its rim. */
        const int still = e->kind == kEmitStill, low = h < w->level[node] + 20, sign = still && !low && !w->cover[node];   /* on the wall itself */
        /* A flame hangs in front of its wall; a liquid shines from its surface. */
        if (window) {
            const float most = fmaxf(r, fmaxf(g, b)) / 1.05f;          /* the wall's texture dims it: only its hue counts */
            M3dLightSeen(0x80000 + e->id, kLightWindow, x, h, y + h, r / most * s_day[0], g / most * s_day[1], b / most * s_day[2], 190);
            M3dLightSize(0x80000 + e->id, 0, 1.6f * sqrtf(fmaxf(1, xx / n - x * x)), 1.3f * sqrtf(fmaxf(1, yy / n - y * y)));
            M3dLightOver(0x80000 + e->id, w->level[node], 0);
            for (int k = 0; k < s_lights; k++) if (s_light[k].id == 0x80000 + e->id) s_light[k].glass = Glass(w, e, vram, tiles1, tiles2, cgram, x, y);
        } else if (liquid && hot > 0.2f * n && e->x1 - e->x0 <= 64 && e->y1 - e->y0 <= 64) {
            /* White heat in it: no pool, but a great fire in a bowl. */
            const float most = fmaxf(r, fmaxf(g, b)) / 1.3f;
            M3dLightSeen(0x10000 + e->id, kLightFlame, x, h + 34, y + h + 24, r / most, 0.78f * g / most, 0.45f * b / most, 168);
            M3dLightOver(0x10000 + e->id, w->level[node] + 14, 0);
        } else if (liquid) M3dLightSeen(0x10000 + e->id, kLightLiquid, x, h + 5, y + h, k * r / n / 31, k * g / n / 31, k * b / n / 31, 72);
        else if (e->kind == kEmitSpark) {
            const float most = fmaxf(r, fmaxf(g, b));
            M3dLightSeen(0x20000 + e->id, kLightFlame, x, h + 10, y + h + 4, 2 * r / most, 2 * g / most, 2 * b / most, 72);
        } else {
            const float up = still ? 14 : 6, most = fmaxf(r, fmaxf(g, b)), s = still ? 1.1f / most : k / n / 31;   /* embers glow stronger than they are painted */
            M3dLightSeen(0x20000 + e->id, kLightFlame, x, h + up, y + h + (still ? sign ? 16 : 2 : 9), s * r, s * g, s * b, still ? 136 : 104);
        }
        if (e->kind == kEmitFlame || e->kind == kEmitStill) M3dLightOver(0x20000 + e->id, still && low ? h : w->level[node], 0);
        if (still && low) M3dLightSize(0x20000 + e->id, fminf(40, (float)(e->x1 - e->x0) / 2 + 6), 0, 0);
    }
}

/* ---- rays ------------------------------------------------------------------------------------- */

typedef struct Point { float x, y, z; } Point;

/* What a light sees around it: per direction and distance the steepest top so far, and where it stands. A point is dark
 * where that top is steeper than the way to the point. Built once per light and frame, instead of a march per dot. */
enum { kWays = 512, kRings = 48, kNearest = 8, kRing = 4, kParts = 6, kWayParts = 6 };
typedef struct Horizon { float slope, at; } Horizon;
static Horizon s_horizon[kM3dMaxLights][kWays][kRings];

typedef struct Job {
    const M3dLighting *l;
    const float *depth;
    const uint8_t *id;
    uint32_t *px;
    int w, h, scale, gw, gh;
    Point *at;                   /* per game pixel: its place in the room */
    float *sample_depth, *lit;   /* its depth; r, g, b, and what water throws back of each */
    float *way, *soft;           /* r, g, b of the light that arrives, and of what would arrive if nothing stood in its way (Soften) */
    float *full;                 /* r, g, b of the latter, unblurred */
    float *plain;                /* light no shadow touches, and what the place shines by itself, r, g, b each */
    uint8_t *kind;               /* kPersonDot; kLoneDot, no light to blur; kRoomDot; kDimDot, in a shadow */
    float *lies;                 /* what lies on the ground: up to 1 snow, below 0 a puddle */
    uint8_t *dim;                /* per block of kBlock pixels: a shadow falls in it or beside it */
    const M3dLight *light;
    int lights;
} Job;
enum { kPersonDot, kLoneDot, kRoomDot, kDimDot, kBlock = 8 };
#define kOnWater 2.0f             /* in Job.lies: water, neither snow nor a puddle */

/* The camera's formula (M3dProject) backwards. */
static Point Place(const M3dCamera *c, float sx, float sy, float depth)
{
    const float full = c->distance > 0 ? c->distance : 4096.0f, toward = full - depth;
    const float s = c->distance > 0 ? c->scale * c->distance / depth : c->scale;
    const float q = c->z + (sy - c->half_h) / s, sum = toward + c->z + 2 * c->level;     /* z - y, z + y */
    return (Point){ c->x + (sx - c->half_w) / s, (sum - q) / 2, (sum + q) / 2 };
}

/* 1 where the way of `far` pixels along unit vector (dx, dy, dz) is free, less the closer something comes to it. */
static float Clear(const M3dWorld *w, Point p, float dx, float dy, float dz, float far)
{
    const float flat = sqrtf(dx * dx + dz * dz);
    float open = 1;
    if (flat < 0.05f) return 1;
    const float step = kStep / flat;
    const float far4 = step * 4, sinks = dy < 0 ? dy * far4 : 0;
    for (float t = step; t < far; t += step) {
        const float y = p.y + dy * t;
        if (dy > 0 && y > w->tallest && w->outdoors) break;
        /* The next 16 pixels at once where nothing there comes near enough to matter. */
        const int cx = (int)(p.x + dx * t) >> 4, cz = (int)(p.z + dz * t) >> 4;
        if (p.x + dx * t >= 0 && p.z + dz * t >= 0 && cx < w->cells_w && cz < w->cells_h) {
            const float most = w->near_top[cz * w->cells_w + cx];
            if ((y + sinks - most + 1) * kSofter >= t + far4) { t += far4 - step; continue; }
        }
        const float top = fmaxf(M3dWorldTop(w, p.x + dx * t, p.z + dz * t), M3dWorldAt(w, w->crown, p.x + dx * t, p.z + dz * t)), over = y - top;
        if (over < -1) return 0;
        const float o = (over + 1) * kSofter / t;
        if (o < open) open = o;
    }
    return open < 0 ? 0 : open;
}

/* A direction as a number from 0 to kWays, along the edge of a diamond: as good as an angle and much cheaper. */
static float WayOf(float x, float z)
{
    const float t = z / (fabsf(x) + fabsf(z) + 1e-6f);
    return (x >= 0 ? 1 + t : 3 - t) * (kWays / 4);
}

static void LookRound(int band, int bands, void *data)
{
    const Job *j = data;
    const M3dWorld *w = j->l->world;
    for (int way = kWays * band / bands; way < kWays * (band + 1) / bands; way++) {
        const float e = (float)way * 4 / kWays, across = e < 2 ? e - 1 : 3 - e;
        float x = e < 2 ? 1 - fabsf(across) : fabsf(across) - 1, z = across;
        const float len = sqrtf(x * x + z * z);
        x /= len, z /= len;
        for (int i = 0; i < j->lights; i++) {
            const M3dLight *a = &j->light[i];
            /* A light shines down over a ledge south of it. */
            const float *tops = z > 0 && a->floor > -1e5f ? w->top_down : w->top;
            Horizon h = { -1e6f, 0 }, *out = s_horizon[i][way];
            for (int k = 0; k < kRings && kNearest + k * kRing < (int)a->radius; k++) {
                const float r = (float)(kNearest + k * kRing), top = M3dWorldAt(w, tops, a->x + x * r, a->z + z * r);
                const float slope = (top - a->y) / r;
                if (r > a->near && top > a->floor + 3 && slope > h.slope) h = (Horizon){ slope, r };
                out[k] = h;
            }
        }
    }
}

/* 1 where light i reaches the point `flat` pixels away from it in direction `way`, less the closer something comes. */
static float Sees(int i, float way, float flat, float rise, float skin)
{
    const int k = (int)((flat - kNearest - skin) / kRing), a = (int)way & (kWays - 1);
    if (flat < kNearest + skin) return 1;
    const float slope = rise / flat, part = way - floorf(way);
    float open = 0;
    for (int n = 0; n < 2; n++) {
        const Horizon *h = &s_horizon[i][(a + n) & (kWays - 1)][k < kRings ? k : kRings - 1];
        const float o = h->at > 0 ? M3dClamp(((slope - h->slope) * h->at + 1) * kSofter / (flat - h->at), 0, 1) : 1;
        open += o * (n ? part : 1 - part);
    }
    return open;
}

/* The characters between a point and a light: each a card through its feet, turned to face the ray. */
static float PastCasters(const M3dLighting *l, Point p, int self, int carrier, float dx, float dy, float dz, float far)
{
    const float flat = sqrtf(dx * dx + dz * dz);
    if (flat < 0.05f) return 1;
    const float ux = dx / flat, uz = dz / flat;
    for (int i = 0; i < l->casters; i++) {
        const M3dCaster *c = &l->caster[i];
        if (c->id == self || c->id == carrier) continue;
        const float along = (c->x - p.x) * ux + (c->z - p.z) * uz, t = along / flat;
        if (along < 2 || t >= far - 6) continue;
        const float side = (p.x + dx * t - c->x) * uz - (p.z + dz * t - c->z) * ux;   /* across the ray */
        const float y = p.y + dy * t - c->y;
        if (y < 0 || y > 64 || side < -32 || side > 32) continue;
        const int sx = (int)floorf(c->x + side) - l->scroll_x, sy = (int)floorf(c->z - c->y - y) - l->scroll_y;
        if (sx < c->x0 || sx > c->x1 || sy < c->y0 || sy > c->y1) continue;
        if (l->owner[sy * 256 + sx] == c->id) return 0.25f;
    }
    return 1;
}

static void Places(int band, int bands, void *data)
{
    Job *j = data;
    const int n = j->scale;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x++) {
            const int wx = x * n + n / 2, wy = y * n + n / 2;
            const float d = j->depth[(size_t)wy * (size_t)j->w + (size_t)wx];
            const int i = y * j->gw + x;
            j->sample_depth[i] = d;
            if (d < 1e8f) j->at[i] = Place(j->l->camera, (float)wx + 0.5f, (float)wy + 0.5f, d);
        }
}

static Point Towards(const Job *j, int i, int back, int on)
{
    /* The neighbour on the same surface: the one whose depth is nearer to this one's. */
    const float d = j->sample_depth[i];
    const float a = fabsf(j->sample_depth[back] - d), b = fabsf(j->sample_depth[on] - d);
    const Point p = j->at[i], q = a < b ? j->at[back] : j->at[on];
    const float s = a < b ? -1.0f : 1.0f;
    return (Point){ (q.x - p.x) * s, (q.y - p.y) * s, (q.z - p.z) * s };
}

/* A top between the middles of the squares it is kept in: corners that are dark all round would show the squares otherwise. */
static float TopSoft(const M3dWorld *w, float x, float z)
{
    const float fx = x / kM3dNode - 0.5f, fz = z / kM3dNode - 0.5f;
    const int ix = (int)floorf(fx), iz = (int)floorf(fz);
    if (ix < 0 || iz < 0 || ix + 1 >= w->nodes_w || iz + 1 >= w->nodes_h) return 0;
    const float u = fx - (float)ix, v = fz - (float)iz, *t = &w->top[iz * w->nodes_w + ix];
    return (t[0] * (1 - u) + t[1] * u) * (1 - v) + (t[w->nodes_w] * (1 - u) + t[w->nodes_w + 1] * u) * v;
}

/* What a wave throws towards us of a light in direction (dx, dy, dz): the light's mirror image, a narrow bright one and a
 * wide faint one round it, broken into pieces by the slopes. We look down at 45 degrees from the south. */
static float Glint(float across, float down, float dx, float dy, float dz)
{
    const float steep = 4.5f, x = -across * steep, z = -down * steep, len = 1 / sqrtf(x * x + z * z + 1);
    const float nx = x * len, ny = len, nz = z * len, see = 0.7071f, dot = 2 * (ny + nz) * see;
    const float same = (dot * nx) * dx + (dot * ny - see) * dy + (dot * nz - see) * dz;
    if (same <= 0) return 0;
    const float s2 = same * same, s4 = s2 * s2, s8 = s4 * s4, s16 = s8 * s8;
    return s16 * s8 * 1.1f + s4 * 0.12f;
}

/* How much of a cloud is between the sun and a place on the ground, 0 to 1: smooth noise in two sizes, soft at its edges.
 * It repeats every 2048 pixels. */
static float Noise(float x, float z, uint32_t mask)
{
    const float fx = floorf(x), fz = floorf(z);
    float u = x - fx, v = z - fz, c[4];
    for (int k = 0; k < 4; k++) {
        uint32_t h = (((uint32_t)(int)fx + (k & 1)) & mask) * 374761393u + (((uint32_t)(int)fz + (k >> 1)) & mask) * 668265263u + mask;
        h = (h ^ h >> 13) * 1274126177u;
        c[k] = (float)((h ^ h >> 16) & 0xFFFF) / 65535;
    }
    u = u * u * (3 - 2 * u), v = v * v * (3 - 2 * v);
    return (c[0] + (c[1] - c[0]) * u) * (1 - v) + (c[2] + (c[3] - c[2]) * u) * v;
}

static float Cloud(float x, float z)
{
    const float n = 0.68f * Noise(x / 256, z / 256, 7) + 0.32f * Noise(x / 64, z / 64, 31), t = M3dClamp((n - 0.52f) / 0.24f, 0, 1);
    return t * t * (3 - 2 * t);
}

/* Daylight through a window: a beam that falls into the room, wider and softer on its way. How much of it is at a place, 0 to 1. */
#define kBeamX 0.16f
#define kBeamY -0.70f
#define kBeamZ 0.70f
static float Beam(const M3dLight *a, float x, float y, float z)
{
    const float t = (z - a->z) / kBeamZ;
    if (t < 0) return 0;
    const float u = fabsf(x - a->x - kBeamX * t) / (a->wide + 0.10f * t), v = fabsf(y - a->y - kBeamY * t) / (a->tall + 0.08f * t);
    if (u >= 1.3f || v >= 1.3f) return 0;
    const float soft = 0.18f + 0.002f * t, p = M3dClamp((1.1f - u) / (2 * soft) + 0.25f, 0, 1), q = M3dClamp((1.1f - v) / (2 * soft) + 0.25f, 0, 1);
    return p * p * (3 - 2 * p) * q * q * (3 - 2 * q);
}

/* Which glass the beam came through on its way to a place: its picture lies on the floor, blurred by the way. */
static void Through(const M3dLight *a, float x, float y, float z, float tint[3])
{
    const M3dGlass *g = &a->glass;
    tint[0] = tint[1] = tint[2] = 1;
    if (!g->stained) return;
    const float t = fmaxf(0, (z - a->z) / kBeamZ);
    const float u = ((x - a->x - kBeamX * t) * a->wide / (a->wide + 0.10f * t) - g->x) / g->w * kPanesX - 0.5f;
    const float v = ((a->y + kBeamY * t - y) * a->tall / (a->tall + 0.08f * t) - g->y) / g->h * kPanesY - 0.5f;
    const float cu = M3dClamp(u, 0, kPanesX - 1.001f), cv = M3dClamp(v, 0, kPanesY - 1.001f), fu = cu - floorf(cu), fv = cv - floorf(cv);
    const int i = (int)cu, j = (int)cv;
    for (int k = 0; k < 3; k++)
        tint[k] = (g->part[j][i][k] * (1 - fu) + g->part[j][i + 1][k] * fu) * (1 - fv) + (g->part[j + 1][i][k] * (1 - fu) + g->part[j + 1][i + 1][k] * fu) * fv;
}

/* The beam itself, seen in the dust of the room: what of it lies between a place and us, who look down from the south. In streaks, as the
 * panes cut it. */
static void Dust(const M3dLight *a, Point p, float dust[3])
{
    enum { kLooks = 14 };
    const float far = p.x - a->x;
    dust[0] = dust[1] = dust[2] = 0;
    if (far < -a->wide * 2 || far > a->wide * 2 + 40) return;
    for (int k = 0; k < kLooks; k++) {
        const float s = 4 + 8 * (float)k, y = p.y + s * 0.7071f, z = p.z + s * 0.7071f, at = Beam(a, p.x, y, z);
        if (at <= 0) continue;
        const float t = (z - a->z) / kBeamZ, u = (p.x - a->x - kBeamX * t) * a->wide / (a->wide + 0.10f * t);
        const float some = at * (0.62f + 0.76f * Noise(u / 9 + 64, a->x / 16, 31)) / (1 + t / 110);
        float tint[3];
        Through(a, p.x, y, z, tint);
        for (int c = 0; c < 3; c++) dust[c] += some * tint[c];
    }
    for (int c = 0; c < 3; c++) dust[c] = 1 - expf(-dust[c] * 0.085f);
}

/* Daylight that falls straight down through a round hole in the ceiling: how much of it is at a place, whatever its height. */
static float Shaft(const M3dLight *a, float x, float z)
{
    const float dx = x - a->x, dz = z - a->z, d = sqrtf(dx * dx + dz * dz) / a->wide, s = M3dClamp((1.12f - d) / 0.34f, 0, 1);
    return s * s * (3 - 2 * s);
}

/* The same in the damp air, on our way to a place. */
static float Mist(const M3dLight *a, Point p)
{
    enum { kLooks = 12 };
    if (fabsf(p.x - a->x) > a->wide * 1.2f) return 0;
    float sum = 0;
    for (int k = 0; k < kLooks; k++) {
        const float s = 6 + 14 * (float)k;
        sum += Shaft(a, p.x, p.z + s * 0.7071f) * (0.55f + 0.9f * Noise(p.x / 13 + 64, a->x / 16, 31));
    }
    return 1 - expf(-sum * 0.05f);
}

/* How much of the window a place sees, 0 to 1. The window is wide, so nothing throws a hard shadow in its light: what stands close to the place
 * covers all of it, what stands far away a part. Asked along the middle of the beam alone, every pot cut a black staircase into the floor. */
static float SeesWindow(const M3dLighting *l, const M3dLight *a, Point from, Point p, int id, float t)
{
    static const float kPane[5][2] = { { 0, 0 }, { -0.9f, 0.3f }, { 0.9f, -0.3f }, { -0.45f, -0.5f }, { 0.45f, 0.5f } };
    float sum = 0;
    for (int k = 0; k < 5; k++) {
        float dx = -kBeamX * t + kPane[k][0] * a->wide, dy = -kBeamY * t + kPane[k][1] * a->tall, dz = -kBeamZ * t;
        const float far = sqrtf(dx * dx + dy * dy + dz * dz) + 1e-3f;
        dx /= far, dy /= far, dz /= far;
        const float clear = Clear(l->world, from, dx, dy, dz, far - 8);
        if (clear > 0) sum += clear * PastCasters(l, p, id, 0, dx, dy, dz, far);
    }
    return sum / 5;
}

/* How much of this place in the picture is room: 1 on anything drawn, less and less out in the black around it. Nothing is there to be lit;
 * the light fades instead of stopping, so that the last tiles of a floor show no edge. */
static float Room(const M3dWorld *w, float x, float y)
{
    static const signed char kSteps[16][2] = { { 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 }, { 4, 0 }, { -4, 0 }, { 0, 4 }, { 0, -4 },
                                               { 3, 3 }, { -3, 3 }, { 3, -3 }, { -3, -3 }, { 6, 0 }, { -6, 0 }, { 0, 6 }, { 0, -6 } };
    const int nx = (int)x / kM3dNode, ny = (int)y / kM3dNode, gw = w->nodes_w, gh = w->nodes_h;
    if (nx < 0 || ny < 0 || nx >= gw || ny >= gh || w->ground[ny * gw + nx] != kM3dVoid) return 1;
    int room = 0;
    for (int k = 0; k < 16; k++) {
        const int a = nx + kSteps[k][0], b = ny + kSteps[k][1];
        room += a >= 0 && b >= 0 && a < gw && b < gh && w->ground[b * gw + a] != kM3dVoid;
    }
    return fminf(1, (float)room / 8);
}

static void Rays(int band, int bands, void *data)
{
    Job *j = data;
    const M3dLighting *l = j->l;
    const float sx = l->sun_x, sy = l->sun_y, sz = l->sun_z;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x++) {
            const int i = y * j->gw + x, n = j->scale;
            float *lit = j->lit + kParts * i;
            const int id = j->id[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
            float *way = j->way + kWayParts * i, *plain = j->plain + kWayParts * i;
            lit[0] = lit[1] = lit[2] = 1;
            lit[3] = lit[4] = lit[5] = 0;
            for (int k = 0; k < kWayParts; k++) way[k] = plain[k] = 0;
            plain[0] = -1;                       /* `lit` says it all */
            j->lies[i] = 0;
            j->kind[i] = id == kM3dRoom ? kLoneDot : kPersonDot;
            if (j->sample_depth[i] >= 1e8f || id >= kM3dGlowing) continue;
            Point p = j->at[i], nrm = { 0, 0.6f, 0.8f };        /* a character faces us */
            if (id == kM3dRoom) {
                const Point e = Towards(j, i, x > 1 ? i - 2 : i + 2, x < j->gw - 2 ? i + 2 : i - 2);
                const Point s = Towards(j, i, y > 1 ? i - 2 * j->gw : i + 2 * j->gw, y < j->gh - 2 ? i + 2 * j->gw : i - 2 * j->gw);
                nrm = (Point){ s.y * e.z - s.z * e.y, s.z * e.x - s.x * e.z, s.x * e.y - s.y * e.x };
                const float len = sqrtf(nrm.x * nrm.x + nrm.y * nrm.y + nrm.z * nrm.z);
                if (len > 1e-3f) nrm.x /= len, nrm.y /= len, nrm.z /= len;
                else nrm = (Point){ 0, 1, 0 };
            }
            /* Lava is lit by itself, whatever else shines on it; hotter is yellower. */
            const float glow = id == kM3dRoom ? M3dLavaGlow(p.x, p.z - p.y, p.y) : 0;
            const int green = M3dLavaGreen();
            if (glow > 0 && green) { lit[0] = 0.05f + glow * glow * 0.80f, lit[1] = 0.22f + glow, lit[2] = glow * 0.8f; continue; }
            if (glow > 0) { lit[0] = 0.30f + glow, lit[1] = 0.05f + glow * glow * 0.86f, lit[2] = glow; continue; }
            float across = 0, down = 0;
            const int water = id == kM3dRoom && M3dWaterSlope(p.x, p.z - p.y, &across, &down);
            if (water) {
                /* The surface tilts with its waves: a flank towards a light is brighter than the one behind the crest. */
                nrm = (Point){ -across * 1.6f, 1, -down * 1.6f };
                const float len = 1 / sqrtf(nrm.x * nrm.x + 1 + nrm.z * nrm.z);
                nrm.x *= len, nrm.y *= len, nrm.z *= len;
            }
            /* Sand: footprints, ripples (soe_maps3d_sand.c). `sand` is how much of the light from everywhere its hollows keep. */
            float sand = 1, deep = 0;
            const int grains = id == kM3dRoom && !water && nrm.y > 0.6f && M3dSandSlope(p.x, p.z - p.y, &across, &down, &deep);
            /* What lies on it has a form of its own; else the drawing says which form a flat square of the mesh has. */
            M3dSnow snow = { 0 };
            const int white = id == kM3dRoom && !water && l->snow > 0 && M3dSnowAt(l->world, p.x, p.y, p.z, nrm.y, M3dReliefBright(x, y), &snow);
            const float up = nrm.y;
            if (id == kM3dRoom && !water && (l->relief > 0 || snow.much > 0)) {
                float right = 0, below = 0;
                if (l->relief > 0 && x > 0 && y > 0 && x < j->gw - 1 && y < j->gh - 1 && M3dReliefAt(x, y, &right, &below)) {
                    const float d = j->sample_depth[i], *o = &j->sample_depth[i];
                    if (fabsf(o[-1] - d) > 5 || fabsf(o[1] - d) > 5) right = 0;
                    if (fabsf(o[-j->gw] - d) > 5 || fabsf(o[j->gw] - d) > 5) below = 0;
                }
                const float much = 7.0f * l->relief * (1 - snow.much);
                right = M3dClamp(much * right, -0.8f, 0.8f) + 1.3f * snow.much * snow.across, below = M3dClamp(much * below, -0.8f, 0.8f) + 1.3f * snow.much * snow.down;
                /* Along the surface: to the right (e), and down the picture (e x nrm). */
                const float ex = 1 - nrm.x * nrm.x, ey = -nrm.x * nrm.y, ez = -nrm.x * nrm.z, wide = 1 / sqrtf(fmaxf(1e-3f, ex * ex + ey * ey + ez * ez));
                const Point e = { ex * wide, ey * wide, ez * wide }, f = { e.y * nrm.z - e.z * nrm.y, e.z * nrm.x - e.x * nrm.z, e.x * nrm.y - e.y * nrm.x };
                nrm = (Point){ nrm.x - right * e.x - below * f.x, nrm.y - right * e.y - below * f.y, nrm.z - right * e.z - below * f.z };
                const float len = 1 / sqrtf(nrm.x * nrm.x + nrm.y * nrm.y + nrm.z * nrm.z);
                nrm.x *= len, nrm.y *= len, nrm.z *= len;
            }
            if (grains) {
                nrm = (Point){ nrm.x - 1.5f * across, nrm.y, nrm.z - 1.5f * down };
                const float len = 1 / sqrtf(nrm.x * nrm.x + nrm.y * nrm.y + nrm.z * nrm.z);
                nrm.x *= len, nrm.y *= len, nrm.z *= len;
                sand = (1 - 0.34f * deep) * M3dClamp(1 + 0.22f * (nrm.x * sx + nrm.z * (sz - 0.2f)), 0.8f, 1.2f);
            }
            /* What lies below the floor (a sunken pool) gets the light of its rim: the heights that stop rays know no pits. */
            if (p.y < 0) p.y = 0;
            /* Off the surface, or it shades itself. */
            const Point from = { p.x + nrm.x * 3, p.y + nrm.y * 2 + 1, p.z + nrm.z * 5 };
            /* Corners get less of the light that comes from everywhere. */
            float shut = 0;
            for (int k = 0; k < 4; k++) {
                static const float kAround[4][2] = { { 7, 0 }, { -7, 0 }, { 0, 7 }, { 0, -7 } };
                shut += M3dClamp((M3dWorldTop(l->world, from.x + kAround[k][0], from.z + kAround[k][1]) - p.y) / 24, 0, 1);
            }
            /* The face of a wall lies a little inside what blocks the way: that much of the wall does not darken itself. */
            const float skin = id == kM3dRoom && ((nrm.y < 0.6f && shut > 0) || M3dWorldTop(l->world, from.x, from.z) > p.y + 2) ? 40 : kRing;
            float form = 1;
            if (id == kM3dRoom && !water && (l->relief > 0 || snow.much > 0)) {
                /* The sky is brighter over the left shoulder, as the pictures are drawn. Level ground keeps its own brightness; what turns away loses some. The
                 * sun does the same by itself, so under one there is less of it. */
                const float much = fmaxf(l->relief, snow.much) * (l->sun > 0 ? 0.45f : 0.75f), turn = -0.45f * nrm.x + 0.78f * nrm.y + 0.435f * nrm.z - 0.78f;
                float far = 0;
                for (int k = 0; k < 6; k++) {
                    static const float kFar[6][2] = { { 16, 0 }, { -16, 0 }, { 9, 14 }, { -9, 14 }, { 9, -14 }, { -9, -14 } };
                    far += M3dClamp((TopSoft(l->world, from.x + kFar[k][0], from.z + kFar[k][1]) - p.y - 3) / 36, 0, 1);
                }
                form = M3dClamp(1 + much * (turn > 0 ? 1.1f : 0.85f) * turn, 0.45f, 1.35f) * (1 - 0.055f * l->relief * far);
                form *= 1 - 0.30f * snow.much * snow.trodden;
            }
            const float ambient = l->ambient * (1 - 0.07f * shut) * sand * form;
            const float heat = M3dLavaHeat(p.x, p.y, p.z) * l->power * 0.75f;
            float r = ambient * l->sky_rgb[0] + heat * (green ? 0.40f : 1), g = ambient * l->sky_rgb[1] + heat * (green ? 0.9f : 0.42f), b = ambient * l->sky_rgb[2] + heat * 0.10f, own_r = 0, own_g = 0, own_b = 0;
#define ARRIVES(all, clear, cr, cg, cb) { const float a_ = (all), c_ = a_ * (clear); way[0] += c_ * (cr), way[1] += c_ * (cg), way[2] += c_ * (cb), way[3] += a_ * (cr), way[4] += a_ * (cg), way[5] += a_ * (cb); }
            if (l->sun > 0) {
                const float facing = nrm.x * sx + nrm.y * sy + nrm.z * sz;
                if (facing > 0) {
                    const float s = l->sun * (1 - l->clouds * Cloud(p.x - p.y * sx / sy + l->wind_x, p.z - p.y * sz / sy + l->wind_z)) * fminf(grains ? 1.4f : 1, facing * 1.25f),
                                clear = Clear(l->world, from, sx, sy, sz, 130) * PastCasters(l, p, id, 0, sx, sy, sz, 130);
                    ARRIVES(s, clear, l->sun_rgb[0], l->sun_rgb[1], l->sun_rgb[2])
                    if (water) {
                        const float back = s * clear * Glint(across, down, sx, sy, sz) * 0.5f;
                        lit[3] += back * l->sun_rgb[0], lit[4] += back * l->sun_rgb[1], lit[5] += back * l->sun_rgb[2];
                    }
                }
            }
            if (l->flash > 0) {
                /* Lightning lights what faces its side of the sky; the rest gets what the clouds throw back. */
                const float s = l->flash * (0.35f + 0.95f * fmaxf(0, nrm.x * l->flash_x * 0.62f + nrm.y * 0.55f + nrm.z * 0.56f)) * (1 - 0.15f * shut);
                r += 0.80f * s, g += 0.92f * s, b += 1.15f * s;
                if (water) { const float back = l->flash * Glint(across, down, l->flash_x * 0.4f, 0.8f, 0.45f); lit[3] += back * 0.7f, lit[4] += back * 0.85f, lit[5] += back; }
            }
            if (water) j->lies[i] = kOnWater;
            else if (id == kM3dRoom) {
                if (white) j->lies[i] = snow.much > 0.01f ? snow.much : -0.20f * snow.thaw * M3dSmoothstep((up - 0.8f) / 0.15f);
                else if (l->wet > 0) j->lies[i] = -M3dPuddle(l->world, p.x, p.y, p.z, up);
            }
            for (int k = 0; k < j->lights; k++) {
                const M3dLight *a = &j->light[k];
                if (a->kind == kLightWell) {
                    const float mist = Mist(a, p) * l->power * 0.30f, at = Shaft(a, from.x, from.z);
                    lit[3] += mist * a->r, lit[4] += mist * a->g, lit[5] += mist * a->b;
                    if (at <= 0) continue;
                    const float s = l->power * 1.9f * at * (0.18f + 0.82f * M3dClamp(nrm.y + 0.6f * nrm.z, 0, 1));
                    ARRIVES(s, 1, a->r, a->g, a->b)
                    continue;
                }
                if (a->kind == kLightWindow) {
                    const float at = Beam(a, from.x, from.y, from.z), t = (from.z - a->z) / kBeamZ;
                    const int pane = id == kM3dRoom && fabsf(t) < 8 && fabsf(p.x - a->x) < a->wide * 1.25f && fabsf(p.y - a->y) < a->tall * (a->tall > 24 ? 1.5f : 1.05f), large = a->tall > 24;
                    const float thick = l->power * (pane && large ? 0.22f : 0.62f);        /* a tall window keeps its picture */
                    float dust[3], tint[3];
                    Dust(a, p, dust);
                    lit[3] += thick * dust[0] * a->r, lit[4] += thick * dust[1] * a->g, lit[5] += thick * dust[2] * a->b;
                    /* The panes themselves: the brightest thing in the room, with their drawing. */
                    if (pane) {
                        const uint32_t c = j->px[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
                        const float own = M3dClamp(((float)((c >> 16 & 255) + (c >> 8 & 255)) / 2 - 110) / 50, 0, 1) * (large ? 1.15f : 1.6f);
                        own_r = fmaxf(own_r, own), own_g = fmaxf(own_g, own), own_b = fmaxf(own_b, own);
                    }
                    if (at > 0 && t > 6) {
                        const float facing = fmaxf(0, -(nrm.x * kBeamX + nrm.y * kBeamY + nrm.z * kBeamZ));
                        const float s = l->power * 4.4f * at * (0.25f + 0.75f * facing);
                        Through(a, from.x, from.y, from.z, tint);
                        ARRIVES(s, SeesWindow(l, a, from, p, id, t), tint[0] * a->r, tint[1] * a->g, tint[2] * a->b)
                    }
                    /* What the lit floor throws back into the room: weak, from everywhere. */
                    const float bx = from.x - a->x - kBeamX * 60, bz = from.z - a->z - 50, back = 1 - sqrtf(bx * bx + bz * bz) / 150;
                    if (back > 0) r += l->power * 0.30f * back * a->r, g += l->power * 0.30f * back * a->g, b += l->power * 0.30f * back * a->b;
                    continue;
                }
                if (id == kM3dRoom && a->roof > 0 && p.y > a->roof - 8) continue;       /* carried through a tunnel: nothing of it reaches the rock above */
                float dx = a->x - from.x, dy = a->y - from.y, dz = a->z - from.z;
                const float d2 = dx * dx + dy * dy + dz * dz;
                if (d2 >= a->radius * a->radius) continue;
                const float d = sqrtf(d2) + 1e-3f;
                dx /= d, dy /= d, dz /= d;
                /* A little light creeps round: the pictures have no detail to show in full black. */
                const float dot = nrm.x * dx + nrm.y * dy + nrm.z * dz, facing = a->floor > -1e5f ? 0.35f + 0.65f * fmaxf(0, (dot + 0.35f) / 1.35f) : 0.25f + 0.75f * fmaxf(0, dot);
                const float fade = 1 - d / a->radius, s0 = l->power * facing * fade * fade * 1.9f;
                if (s0 * (a->r + a->g + a->b) < 0.01f) continue;
                const float clear = Sees(k, WayOf(-dx, -dz), sqrtf(dx * dx + dz * dz) * d, -dy * d, skin);
                ARRIVES(s0, clear > 0 ? clear * PastCasters(l, p, id, a->carrier, dx, dy, dz, d) : 0, a->r, a->g, a->b)
                if (clear <= 0) continue;
                if (water && a->id != kCaveLamp) {
                    /* A mirror does not fade with the distance as a matt floor does, only where the light's reach ends. */
                    const float back = l->power * fminf(1, fade * 1.6f) * clear * Glint(across, down, dx, dy, dz);
                    lit[3] += back * a->r, lit[4] += back * a->g, lit[5] += back * a->b;
                }
            }
#undef ARRIVES
            /* What shines by itself (embers, a lit sign) is no darker than painted, and a little more. */
            if (id == kM3dRoom && M3dWorldShines(l->world, p.x, p.z - p.y)) {
                const uint32_t c = j->px[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
                const float own = M3dClamp(((float)((c >> 16 & 255) + (c >> 8 & 255)) / 2 - 70) / 60, 0, 1) * 1.45f;
                own_r = fmaxf(own_r, own), own_g = fmaxf(own_g, own * 0.96f), own_b = fmaxf(own_b, own * 0.85f);
            }
            if (id == kM3dRoom && M3dWorldMark(l->world, p.x, p.z - p.y, kM3dShining)) {
                const uint32_t c = j->px[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
                const int cr = c >> 16 & 255, cg = c >> 8 & 255, cb = c & 255, most = cr > cg ? (cr > cb ? cr : cb) : cg > cb ? cg : cb;
                const float own = M3dClamp(((float)most - 90) / 70, 0, 1) * 1.4f;
                own_r = fmaxf(own_r, own), own_g = fmaxf(own_g, own), own_b = fmaxf(own_b, own);
            }
            plain[0] = r, plain[1] = g, plain[2] = b, plain[3] = own_r, plain[4] = own_g, plain[5] = own_b;
            memcpy(j->full + 3 * i, way + 3, 3 * sizeof *way);
            if (id != kM3dRoom) continue;
            j->kind[i] = way[0] + way[1] + way[2] < 0.995f * (way[3] + way[4] + way[5]) ? kDimDot : kRoomDot;
        }
}

/* The heights that throw shadows are squares of four pixels, and so were the shadows' edges: stairs, teeth, hard blocks. Here only the shadow is
 * smoothed: the light that arrives and the light that would arrive if nothing stood in its way are blurred alike, and their ratio is what a place gets
 * of its own light. So a wall's relief and drawing stay sharp. It never runs over an edge: from one place to the next it is the same surface where the
 * height or the depth in the room hardly changes. */
enum { kSoft = 5 };              /* at most kBlock */
static int s_down;

static void Soften(int band, int bands, void *data)
{
    static const float kBell[kSoft + 1] = { 1, 0.93f, 0.75f, 0.52f, 0.31f, 0.16f };
    Job *j = data;
    const float *in = s_down ? j->soft : j->way;
    float *out = s_down ? j->way : j->soft;
    const int step = s_down ? j->gw : 1, blocks = (j->gw + kBlock - 1) / kBlock;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++) {
        const uint8_t *dim = j->dim + y / kBlock * blocks;
        for (int x = 0; x < j->gw; x++) {
            const int i = y * j->gw + x, at = s_down ? y : x, end = s_down ? j->gh : j->gw;
            /* A person is small: no blur. Nor where nothing is dimmed, which is most of the picture. */
            if (!dim[x / kBlock] || j->kind[i] < kRoomDot) { memcpy(out + kWayParts * i, in + kWayParts * i, kWayParts * sizeof *out); continue; }
            float sum[kWayParts], all = 1;
            for (int c = 0; c < kWayParts; c++) sum[c] = in[kWayParts * i + c];
            for (int s = -1; s <= 1; s += 2) {
                const float y0 = j->at[i].y, z0 = j->at[i].z;
                for (int k = 1; k <= kSoft && at + s * k >= 0 && at + s * k < end; k++) {
                    const int o = i + s * k * step;
                    if (j->kind[o] == kPersonDot) continue;          /* on past whoever stands there */
                    if (j->kind[o] == kLoneDot || (fabsf(j->at[o].y - y0) > 3 * (float)k && fabsf(j->at[o].z - z0) > 3 * (float)k)) break;
                    for (int c = 0; c < kWayParts; c++) sum[c] += in[kWayParts * o + c] * kBell[k];
                    all += kBell[k];
                }
            }
            for (int c = 0; c < kWayParts; c++) out[kWayParts * i + c] = sum[c] / all;
        }
    }
}

/* Which blocks have a shadow in or beside them. */
static void Dim(Job *j)
{
    const int bw = (j->gw + kBlock - 1) / kBlock, bh = (j->gh + kBlock - 1) / kBlock;
    memset(j->dim, 0, (size_t)(bw * bh));
    for (int i = 0; i < j->gw * j->gh; i++) {
        if (j->kind[i] != kDimDot) continue;
        const int x = i % j->gw / kBlock, y = i / j->gw / kBlock;
        for (int v = y - 1; v <= y + 1; v++) for (int u = x - 1; u <= x + 1; u++) if (u >= 0 && v >= 0 && u < bw && v < bh) j->dim[v * bw + u] = 1;
    }
}

/* Snow is white whatever it lies on, and takes the light that falls there. Rain darkens the ground, and a puddle shows the sky. */
static void Lies(const M3dLighting *l, float much, const Point *p, float *lit)
{
    if (much > 0 && much < kOnWater) {
        const float soft = 0.93f + 0.13f * M3dDrift(p->x * 1.1f + 60, p->z * 1.5f);      /* it lies in low waves */
        for (int c = 0; c < 3; c++) lit[3 + c] += much * soft * (c == 2 ? 1.02f : 0.95f) * fminf(1.12f, lit[c]), lit[c] *= 1 - much;
        return;
    }
    /* What melted there darkens the ground. */
    if (l->snow > 0 && much < 0) { for (int c = 0; c < 3; c++) lit[c] *= 1 + 0.8f * much; return; }
    if (l->wet <= 0 || much == kOnWater) return;
    const float dark = 1 - l->wet * (0.16f + 0.24f * -much);
    /* What a puddle mirrors: the clouds, never quite still. */
    const float sky = -much * l->wet * (0.17f + 0.05f * M3dDrift(p->x * 0.8f + (float)(M3dSkyNow()->time % 4096) * 0.25f, p->z * 1.6f));
    for (int c = 0; c < 3; c++) lit[3 + c] += sky * (l->ambient * l->sky_rgb[c] * (c == 2 ? 1.25f : c ? 1.05f : 0.9f) + 2.2f * l->flash) + 0.05f * l->wet * l->flash, lit[c] *= dark;
}

/* What a place gets altogether. */
static void Gather(int band, int bands, void *data)
{
    Job *j = data;
    const M3dLighting *l = j->l;
    const int n = j->scale;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x++) {
            const int i = y * j->gw + x, id = j->id[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
            const float *plain = j->plain + kWayParts * i, *way = j->way + kWayParts * i, *full = j->full + 3 * i;
            float *lit = j->lit + kParts * i, v[3], most = 0;
            if (plain[0] < 0) continue;
            for (int c = 0; c < 3; c++) v[c] = fmaxf(plain[c] + full[c] * (way[3 + c] > 1e-4f ? way[c] / way[3 + c] : 1), plain[3 + c]), most = fmaxf(most, v[c]);
            /* A face has bright colours already: too much light would wash it out.
             * The room takes more, but never without end: where many lights meet it nears kMost and keeps its drawing. */
            const float k = most <= kEasy ? 1 : id != kM3dRoom ? (most > 1.45f ? 1.45f / most : 1) : (kEasy + (kMost - kEasy) * (1 - expf((kEasy - most) / (kMost - kEasy)))) / most;
            const float room = id == kM3dRoom && k * most > l->ambient ? Room(l->world, j->at[i].x, j->at[i].z - j->at[i].y) : 1;
            for (int c = 0; c < 3; c++) { const float base = l->ambient * l->sky_rgb[c]; lit[c] = base + (v[c] * k - base) * room; }
            if (id == kM3dRoom) Lies(l, j->lies[i], &j->at[i], lit);
            if (l->air) M3dAirOver(j->at[i].x, j->at[i].y, j->at[i].z, l->sun <= 0 ? 0.8f : full[1] > 1e-3f ? way[1] / fmaxf(way[4], 1e-3f) : 0, j->lies[i] == kOnWater, lit);
        }
}

/* Also what water throws back, which no colour of the bed dims; a fade does. */
typedef struct Shade { int times[3], plus[3]; } Shade;     /* in 1/1024 */

static Shade ShadeOf(const float *l, float sheen)
{
    Shade s;
    /* Night ground is drawn nearly black, and black times any light is black: it gives back a little of what is added. */
    for (int k = 0; k < 3; k++) s.times[k] = (int)(l[k] * 1024), s.plus[k] = (int)(((l[k] > 1 ? (l[k] - 1) * sheen : 0) + l[3 + k] * sheen * (255 / 18.0f)) * 1024);
    return s;
}

static uint32_t Lit(uint32_t c, const Shade *s)
{
    int v[3];
    for (int k = 0; k < 3; k++) v[k] = ((int)(c >> (16 - 8 * k) & 255) * s->times[k] + s->plus[k]) >> 10;
    /* What is brighter than bright spills into the other colours: hot, not flat. */
    const int spill = ((v[0] > 255 ? v[0] - 255 : 0) + (v[1] > 255 ? v[1] - 255 : 0) + (v[2] > 255 ? v[2] - 255 : 0)) / 4;
    for (int k = 0; k < 3; k++) v[k] = v[k] + spill > 255 ? 255 : v[k] + spill;
    return 0xFF000000u | (uint32_t)v[0] << 16 | (uint32_t)v[1] << 8 | (uint32_t)v[2];
}

static void Apply(int band, int bands, void *data)
{
    Job *j = data;
    const int n = j->scale;
    for (int y = j->gh * band / bands * n; y < j->gh * (band + 1) / bands * n; y++)
        for (int gx = 0, gy = y / n; gx < j->gw; gx++) {
            const Shade own = ShadeOf(j->lit + kParts * (gy * j->gw + gx), j->l->sheen);
            for (int x = gx * n; x < gx * n + n; x++) {
                const size_t o = (size_t)y * (size_t)j->w + (size_t)x;
                const float d = j->depth[o];
                if (d >= 1e8f || j->id[o] >= kM3dGlowing) continue;
                /* An edge crosses the game pixel: take the light of the neighbour this dot belongs to. */
                int best = gy * j->gw + gx;
                float off = fabsf(j->sample_depth[best] - d);
                if (off > 5) {
                    const int mx = x % n < n / 2 ? -1 : 1, my = y % n < n / 2 ? -1 : 1;
                    const int near[2] = { gx + mx >= 0 && gx + mx < j->gw ? best + mx : best, gy + my >= 0 && gy + my < j->gh ? best + my * j->gw : best };
                    for (int k = 0; k < 2; k++) if (fabsf(j->sample_depth[near[k]] - d) < off) off = fabsf(j->sample_depth[near[k]] - d), best = near[k];
                }
                if (best == gy * j->gw + gx) { j->px[o] = Lit(j->px[o], &own); continue; }
                const Shade other = ShadeOf(j->lit + kParts * best, j->l->sheen);
                j->px[o] = Lit(j->px[o], &other);
            }
        }
}

/* What glows by itself (a spell's sparks, the outline of someone under a spell) gets a halo: its colour, spread over the
 * neighbourhood by two passes of a box, once per game pixel, and laid smoothly over the picture. */
enum { kHalo = 4, kHaloPad = 2 * kHalo + 1 };

static void Halo(uint32_t *px, const uint8_t *id, int w, int gw, int gh, int n)
{
    static float *a, *b;
    static size_t size;
    int x0 = gw, y0 = gh, x1 = -1, y1 = -1;
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++)
            if (id[(size_t)(y * n + n / 2) * (size_t)w + (size_t)(x * n + n / 2)] == kM3dGlowing) {
                if (x < x0) x0 = x;
                if (x > x1) x1 = x;
                if (y < y0) y0 = y;
                if (y > y1) y1 = y;
            }
    if (x1 < 0) return;
    x0 = x0 > kHaloPad ? x0 - kHaloPad : 0, y0 = y0 > kHaloPad ? y0 - kHaloPad : 0;
    x1 = x1 + kHaloPad < gw ? x1 + kHaloPad : gw - 1, y1 = y1 + kHaloPad < gh ? y1 + kHaloPad : gh - 1;
    const int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
    const size_t need = (size_t)bw * (size_t)bh * 3;
    if (need > size) {
        free(a); free(b);
        a = malloc(need * sizeof *a), b = malloc(need * sizeof *b), size = a && b ? need : 0;
        if (!size) return;
    }
    for (int y = 0; y < bh; y++)
        for (int x = 0; x < bw; x++) {
            const size_t o = (size_t)((y + y0) * n + n / 2) * (size_t)w + (size_t)((x + x0) * n + n / 2);
            for (int c = 0; c < 3; c++) a[(y * bw + x) * 3 + c] = id[o] == kM3dGlowing ? (float)(px[o] >> (16 - 8 * c) & 255) : 0;
        }
    for (int pass = 0; pass < 4; pass++) {      /* across, down, across, down: a running sum each */
        const int along = pass & 1 ? bw * 3 : 3, lines = pass & 1 ? bw : bh, next = pass & 1 ? 3 : bw * 3, len = pass & 1 ? bh : bw;
        for (int l = 0; l < lines; l++)
            for (int c = 0; c < 3; c++) {
                const float *in = a + l * next + c;
                float *out = b + l * next + c, sum = 0;
                for (int k = 0; k < kHalo && k < len; k++) sum += in[k * along];
                for (int k = 0; k < len; k++) {
                    if (k + kHalo < len) sum += in[(k + kHalo) * along];
                    if (k > kHalo) sum -= in[(k - kHalo - 1) * along];
                    out[k * along] = sum / (2 * kHalo + 1);
                }
            }
        float *t = a; a = b, b = t;
    }
    for (int y = y0 * n; y < (y1 + 1) * n; y++)
        for (int x = x0 * n; x < (x1 + 1) * n; x++) {
            const size_t o = (size_t)y * (size_t)w + (size_t)x;
            if (id[o] >= kM3dGlowing) continue;
            const float fx = M3dClamp(((float)x + 0.5f) / (float)n - 0.5f - (float)x0, 0, (float)(bw - 1)), fy = M3dClamp(((float)y + 0.5f) / (float)n - 0.5f - (float)y0, 0, (float)(bh - 1));
            const int ix = (int)fx, iy = (int)fy, jx = ix + 1 < bw ? 3 : 0, jy = iy + 1 < bh ? bw * 3 : 0;
            const float tx = fx - (float)ix, ty = fy - (float)iy, *s = a + (iy * bw + ix) * 3;
            uint32_t out = 0xFF000000u;
            for (int c = 0; c < 3; c++, s++) {
                const float add = ((s[0] * (1 - tx) + s[jx] * tx) * (1 - ty) + (s[jy] * (1 - tx) + s[jy + jx] * tx) * ty) * 1.1f;
                const int v = (int)(px[o] >> (16 - 8 * c) & 255) + (int)add;
                out |= (uint32_t)(v > 255 ? 255 : v) << (16 - 8 * c);
            }
            px[o] = out;
        }
}

void M3dTrace(const M3dLighting *l, uint32_t *px, const float *depth, const uint8_t *id, int w, int h, int scale)
{
    static Job j;
    static size_t size;
    const size_t n = (size_t)(w / scale) * (size_t)(h / scale);
    if (n > size) {
        free(j.at); free(j.sample_depth); free(j.lit); free(j.way); free(j.soft); free(j.plain); free(j.full); free(j.kind); free(j.dim); free(j.lies);
        j.at = malloc(n * sizeof *j.at), j.sample_depth = malloc(n * sizeof(float)), j.lit = malloc(n * kParts * sizeof(float));
        j.way = malloc(n * kWayParts * sizeof(float)), j.soft = malloc(n * kWayParts * sizeof(float)), j.plain = malloc(n * kWayParts * sizeof(float)), j.full = malloc(n * 3 * sizeof(float));
        j.kind = malloc(n), j.dim = malloc(n), j.lies = malloc(n * sizeof(float));
        size = j.at && j.sample_depth && j.lit && j.way && j.soft && j.plain && j.full && j.kind && j.dim && j.lies ? n : 0;
        if (!size) return;
    }
    j.l = l, j.px = px, j.depth = depth, j.id = id, j.w = w, j.h = h, j.scale = scale, j.gw = w / scale, j.gh = h / scale;
    j.lights = M3dLights(&j.light);
    for (int i = 0; i < s_lights; i++) {
        const float top = s_light[i].carrier ? M3dWorldTop(l->world, s_light[i].x, s_light[i].z) : 0;
        s_light[i].roof = top > s_light[i].y ? top : 0;
    }
    M3dParallel(Places, &j);
    if (l->relief > 0 || l->snow > 0) M3dReliefRead(px, depth, w, j.gw, j.gh, scale);
    M3dParallel(LookRound, &j);
    M3dParallel(Rays, &j);
    Dim(&j);
    s_down = 0, M3dParallel(Soften, &j);
    s_down = 1, M3dParallel(Soften, &j);
    M3dParallel(Gather, &j);
    M3dParallel(Apply, &j);
    Halo(px, id, w, j.gw, j.gh, scale);
}
