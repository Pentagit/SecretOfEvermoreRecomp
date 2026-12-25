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

#include "desktop/sdl_compat.h"

#define kStep 4.0f               /* map pixels between two looks at the heights */
#define kEasy 1.25f              /* light that is taken as it is */
#define kMost 2.1f               /* and the most a surface can get */
#define kInWater 0.45f           /* how much of a lamp's light its surface shows */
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
enum { kWays = 512, kRings = 48, kNearest = 8, kRing = 4, kParts = 6, kLit = 6, kWayParts = 8 /* six, and room to go through them four at a time */, kMostWide = 512 /* game pixels across */ };
typedef struct Horizon { float slope, at; } Horizon;
static Horizon s_horizon[kM3dMaxLights][kWays][kRings];

typedef struct Job {
    const M3dLighting *l;
    const float *depth;
    const uint8_t *id;
    uint32_t *px;
    int w, h, scale, gw, gh;
    float *x, *y, *z;            /* per game pixel: its place in the room */
    float *sample_depth, *lit;   /* its depth; r, g, b, and what water throws back of each */
    float *way, *soft;           /* r, g, b of the light that arrives, and of what would arrive if nothing stood in its way (Soften) */
    float *full;                 /* r, g, b of the latter, unblurred */
    float *plain;                /* light no shadow touches, and what the place shines by itself, r, g, b each */
    uint8_t *kind;               /* kPersonDot; kLoneDot, no light to blur; kRoomDot; kDimDot, in a shadow */
    float *lies;                 /* what lies on the ground: up to 1 snow, below 0 a puddle */
    uint8_t *dim;                /* per block of kBlock pixels: a shadow falls in it or beside it */
    const M3dLight *light;
    int lights;
    uint8_t fresh[kM3dMaxLights];                      /* its surroundings are to be looked at anew (LookRound) */
    uint8_t near[kM3dMaxLights][kM3dMaxCasters + 1];   /* the characters in a light's reach, and their number first */
    int lava, odd;
    SDL_atomic_t glows;                                /* something shines by itself: it gets a halo */
} Job;
enum { kPersonDot, kLoneDot, kRoomDot, kDimDot, kBlock = 8 };
#define kOnWater 2.0f             /* in Job.lies: water, neither snow nor a puddle */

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
            if (!j->fresh[i]) continue;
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
    const Horizon *one = &s_horizon[i][a][k < kRings ? k : kRings - 1], *two = &s_horizon[i][(a + 1) & (kWays - 1)][k < kRings ? k : kRings - 1];
    if (one->at <= 0 && two->at <= 0) return 1;      /* open ground all the way */
    const float slope = rise / flat, part = way - (float)(int)way;
    float open = 0;
    for (int n = 0; n < 2; n++) {
        const Horizon *h = n ? two : one;
        const float o = h->at > 0 ? M3dClamp(((slope - h->slope) * h->at + 1) * kSofter / (flat - h->at), 0, 1) : 1;
        open += o * (n ? part : 1 - part);
    }
    return open;
}

/* The characters between a point and a light: each a card through its feet, turned to face the ray. */
static float PastCasters(const M3dLighting *l, const uint8_t *near, Point p, int self, int carrier, float dx, float dy, float dz, float far)
{
    if (!near[0]) return 1;
    const float flat = sqrtf(dx * dx + dz * dz);
    if (flat < 0.05f) return 1;
    const float ux = dx / flat, uz = dz / flat;
    for (int i = 1; i <= near[0]; i++) {
        const M3dCaster *c = &l->caster[near[i]];
        if (c->id == self || c->id == carrier) continue;
        const float along = (c->x - p.x) * ux + (c->z - p.z) * uz, t = along / flat;
        if (along < 2 || t >= far - 6) continue;
        const float side = (p.x + dx * t - c->x) * uz - (p.z + dz * t - c->z) * ux;   /* across the ray */
        const float y = p.y + dy * t - c->y;
        if (y < 0 || y > 64 || side < -32 || side > 32) continue;
        const int sx = M3dFloor(c->x + side) - l->scroll_x, sy = M3dFloor(c->z - c->y - y) - l->scroll_y;
        if (sx < c->x0 || sx > c->x1 || sy < c->y0 || sy > c->y1) continue;
        if (l->owner[sy * 256 + sx] == c->id) return 0.25f;
    }
    return 1;
}

/* Where each game pixel lies: the camera's formula (M3dProject) backwards. */
static void Places(int band, int bands, void *data)
{
    Job *j = data;
    const M3dCamera *c = j->l->camera;
    const int n = j->scale;
    const float full = c->distance > 0 ? c->distance : 4096.0f, over = c->distance > 0 ? 1 / (c->scale * c->distance) : 0;
    int glows = 0;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++) {
        const float *from = j->depth + (size_t)(y * n + n / 2) * (size_t)j->w + n / 2, sy = (float)(y * n + n / 2) + 0.5f - c->half_h;
        const uint8_t *id = j->id + (size_t)(y * n + n / 2) * (size_t)j->w + n / 2;
        float *depth = j->sample_depth + y * j->gw, *px = j->x + y * j->gw, *py = j->y + y * j->gw, *pz = j->z + y * j->gw;
        for (int x = 0; x < j->gw; x++) depth[x] = from[x * n], glows |= id[x * n] == kM3dGlowing;
        for (int x = 0; x < j->gw; x++) {
            const float d = depth[x], s = c->distance > 0 ? d * over : 1 / c->scale;
            const float q = c->z + sy * s, sum = full - d + c->z + 2 * c->level;             /* z - y, z + y */
            px[x] = c->x + ((float)(x * n + n / 2) + 0.5f - c->half_w) * s, py[x] = (sum - q) / 2, pz[x] = (sum + q) / 2;
        }
    }
    if (glows) SDL_AtomicSet(&j->glows, 1);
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
    return (s16 * s8 * 0.55f + s4 * 0.09f) * M3dWaterShine();
}

/* How much of a cloud is between the sun and a place on the ground, 0 to 1: smooth noise in two sizes, soft at its edges.
 * It repeats every 2048 pixels. */
static float Noise(float x, float z, uint32_t mask)
{
    const int ix = M3dFloor(x), iz = M3dFloor(z);
    float u = x - (float)ix, v = z - (float)iz, c[4];
    for (int k = 0; k < 4; k++) {
        uint32_t h = (((uint32_t)ix + (k & 1)) & mask) * 374761393u + (((uint32_t)iz + (k >> 1)) & mask) * 668265263u + mask;
        h = (h ^ h >> 13) * 1274126177u;
        c[k] = (float)((h ^ h >> 16) & 0xFFFF) / 65535;
    }
    u = u * u * (3 - 2 * u), v = v * v * (3 - 2 * v);
    return (c[0] + (c[1] - c[0]) * u) * (1 - v) + (c[2] + (c[3] - c[2]) * u) * v;
}

/* Asked for every pixel under the sun, and always the same: drawn once, a dot every 8 pixels, and read between the dots. */
enum { kCloudStep = 8, kCloudDots = 2048 / kCloudStep };
static float s_cloud[kCloudDots * kCloudDots];

static void FillClouds(void)
{
    static int done;
    if (done) return;
    done = 1;
    for (int i = 0; i < kCloudDots * kCloudDots; i++) {
        const float x = (float)(i % kCloudDots * kCloudStep), z = (float)(i / kCloudDots * kCloudStep);
        const float n = 0.68f * Noise(x / 256, z / 256, 7) + 0.32f * Noise(x / 64, z / 64, 31), t = M3dClamp((n - 0.52f) / 0.24f, 0, 1);
        s_cloud[i] = t * t * (3 - 2 * t);
    }
}

static float Cloud(float x, float z)
{
    x /= kCloudStep, z /= kCloudStep;
    const int ix = M3dFloor(x), iz = M3dFloor(z);
    const float u = x - (float)ix, v = z - (float)iz;
    const float *a = s_cloud + (iz & (kCloudDots - 1)) * kCloudDots, *b = s_cloud + ((iz + 1) & (kCloudDots - 1)) * kCloudDots;
    const int i = ix & (kCloudDots - 1), k = (ix + 1) & (kCloudDots - 1);
    return (a[i] + (a[k] - a[i]) * u) * (1 - v) + (b[i] + (b[k] - b[i]) * u) * v;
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
static const float kPane[5][2] = { { 0, 0 }, { -0.9f, 0.3f }, { 0.9f, -0.3f }, { -0.45f, -0.5f }, { 0.45f, 0.5f } };

static float ToPane(const M3dLight *a, int k, float t, Point *way)
{
    const float dx = -kBeamX * t + kPane[k][0] * a->wide, dy = -kBeamY * t + kPane[k][1] * a->tall, dz = -kBeamZ * t, far = sqrtf(dx * dx + dy * dy + dz * dz) + 1e-3f;
    *way = (Point){ dx / far, dy / far, dz / far };
    return far;
}

static float SeesWindow(const M3dLighting *l, const uint8_t *near, const M3dLight *a, const uint8_t open[5], Point p, int id, float t)
{
    float sum = 0;
    for (int k = 0; k < 5; k++) {
        if (!open[k]) continue;
        Point way;
        const float far = near[0] ? ToPane(a, k, t, &way) : 0;
        sum += (float)open[k] * (1 / 255.0f) * (near[0] ? PastCasters(l, near, p, id, 0, way.x, way.y, way.z, far) : 1);
    }
    return sum / 5;
}

/* ---- what stays ---- */

/* Most of a room never moves, and so what the sun and the windows reach of it never changes. It is asked once for a map pixel and kept, in a table that
 * goes round every 512 pixels, more than one ever sees of a room. `y` is the height it was asked for: a roof and the floor behind it share a map pixel. */
enum { kKept = 512, kLayers = 2, kSlots = kKept * kKept * kLayers, kPanesKept = 6, kTurns = 32 };
typedef struct Kept { uint32_t tag; float y, shut; uint8_t clear, turn, what, round; } Kept;      /* round: how much stands farther round it, in 1/42 */
typedef struct Pane { uint32_t tag; float y; uint16_t at, dust[3], tint[3]; uint8_t open[5]; } Pane;
enum { kInWall = 1, kIsLit = 2, kIsLamp = 4, kIsHeaven = 8, kMaybeHeaven = 16 };         /* Kept.what: lies in what blocks the way; M3dWorldShines; described as shining; painted sky; where it is of the sky's colours */
#define kSameHeight 1.5f           /* down a wall a map pixel is a pixel of height */
#define kTint 4096.0f

static struct {
    const M3dWorld *world;
    int room, flat;
    unsigned measured, epoch;
    Kept *kept;
    float sun[2][3];             /* the way to the sun now, and before it moved on */
    uint8_t turn;                /* counts its steps */
    int turned;                  /* rows of kTurns that know the new way already */
    struct { M3dLight of; Pane *pane; unsigned epoch; } window[kPanesKept];
} s_keep;

static uint32_t TagOf(unsigned epoch, int x, int row) { return (epoch & 0xFFFF) << 16 | (uint32_t)(row / kKept) << 8 | (uint32_t)(x / kKept); }
/* A dot this high belongs to the upper of the two sheets. */
static int IsOver(const M3dWorld *w, int x, int row, float y)
{
    if (x < 0) x = -1 - x;
    if (x >= w->w) x = 2 * w->w - 1 - x;
    if (x < 0 || row < 0 || x >= w->w || row >= w->h) return 0;
    const int node = row / kM3dNode * w->nodes_w + x / kM3dNode;
    return w->cover[node] && fabsf(w->high[node] - y) < fabsf(w->low[node] - y);
}
/* Both layers lie at one height here: which of them one sees, only the dot's colour says. */
static int IsLevel(const M3dWorld *w, int x, int row)
{
    const int node = row / kM3dNode * w->nodes_w + x / kM3dNode;
    return x >= 0 && row >= 0 && x < w->w && row < w->h && w->cover[node] && fabsf(w->high[node] - w->low[node]) < 1;
}
static size_t SlotOf(const M3dWorld *w, int x, int row, float y)
{
    return ((size_t)IsOver(w, x, row, y) * kKept + (size_t)(row & (kKept - 1))) * kKept + (size_t)(x & (kKept - 1));
}

/* A new room, a wall that opened: nothing kept is true any more. Epoch 0 is what empty places have. */
static void NextEpoch(unsigned *epoch, void *table, size_t bytes)
{
    if ((++*epoch & 0xFFFF) == 0) ++*epoch;
    if ((*epoch & 0xFFFF) == 1 && table) memset(table, 0, bytes);
}

static int SamePane(const M3dLight *a, const M3dLight *b)
{
    return a->id == b->id && a->x == b->x && a->y == b->y && a->z == b->z && a->wide == b->wide && a->tall == b->tall && !memcmp(&a->glass, &b->glass, sizeof a->glass);
}

static struct { float *part; int nodes; } s_lit_room;
/* How far each node is from anything drawn (Room), there and back through the room. */
static void FindRoom(const M3dWorld *w)
{
    enum { kFade = 6 };          /* nodes */
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    if (n > s_lit_room.nodes) free(s_lit_room.part), s_lit_room.part = malloc((size_t)n * sizeof *s_lit_room.part), s_lit_room.nodes = s_lit_room.part ? n : 0;
    float *far = s_lit_room.part;
    if (!far) return;
    for (int i = 0; i < n; i++) far[i] = w->ground[i] == kM3dVoid || w->plain[i] & kM3dPlainBlack ? 2 * kFade : 0;
    for (int back = 0; back < 2; back++)
        for (int k = 0; k < n; k++) {
            const int i = back ? n - 1 - k : k, x = i % gw, to = back ? 1 : -1, row = i + to * gw, in = row >= 0 && row < n;
            if (far[i] <= 0) continue;
            if (x + to >= 0 && x + to < gw) far[i] = fminf(far[i], far[i + to] + 1);
            if (in) far[i] = fminf(far[i], far[row] + 1);
            if (in && x) far[i] = fminf(far[i], far[row - 1] + 1.4f);
            if (in && x + 1 < gw) far[i] = fminf(far[i], far[row + 1] + 1.4f);
        }
    for (int i = 0; i < n; i++) { const float in = M3dClamp(1 - far[i] / kFade, 0, 1); far[i] = in * in * (3 - 2 * in); }
}

/* Before the rays, on one thread. */
static void Keep(const M3dLighting *l, const M3dLight *light, int lights)
{
    const M3dWorld *w = l->world;
    if (!s_keep.kept) s_keep.kept = calloc(kSlots, sizeof *s_keep.kept);
    const int other = s_keep.world != w || s_keep.room != w->room || s_keep.measured != w->measured || s_keep.flat != w->flat;
    if (other) {
        s_keep.world = w, s_keep.room = w->room, s_keep.measured = w->measured, s_keep.flat = w->flat;
        NextEpoch(&s_keep.epoch, s_keep.kept, kSlots * sizeof *s_keep.kept);
        FindRoom(w);
        for (int k = 0; k < kPanesKept; k++) s_keep.window[k].of.id = 0;
    }
    /* The sun creeps on: its new way goes round row by row, so no single frame pays for the whole room. */
    const float now[3] = { l->sun_x, l->sun_y, l->sun_z }, *was = s_keep.sun[0];
    const float off = fabsf(now[0] - was[0]) + fabsf(now[1] - was[1]) + fabsf(now[2] - was[2]);
    if (other || off > 0.05f) {
        memcpy(s_keep.sun[0], now, sizeof now), memcpy(s_keep.sun[1], now, sizeof now);
        s_keep.turn += 2, s_keep.turned = kTurns;
    } else if (s_keep.turned < kTurns) s_keep.turned++;
    else if (off > 0.006f) memcpy(s_keep.sun[1], s_keep.sun[0], sizeof now), memcpy(s_keep.sun[0], now, sizeof now), s_keep.turn++, s_keep.turned = 1;
    for (int k = 0, n = 0; k < lights && n < kPanesKept; k++) {
        if (light[k].kind != kLightWindow) continue;
        if (!SamePane(&s_keep.window[n].of, &light[k])) {
            if (!s_keep.window[n].pane) s_keep.window[n].pane = calloc(kSlots, sizeof(Pane));
            s_keep.window[n].of = light[k];
            NextEpoch(&s_keep.window[n].epoch, s_keep.window[n].pane, kSlots * sizeof(Pane));
        }
        n++;
    }
}

/* What of a place never changes, for the sun and the light from everywhere. `from`: just off its surface. */
static const Kept *KeptAt(const M3dLighting *l, Point p, Point from, int x, int row, Kept *spare)
{
    const M3dWorld *w = l->world;
    const int in = s_keep.kept && x >= 0 && row >= 0 && x < w->w && row < w->h, late = (row & (kTurns - 1)) >= s_keep.turned;
    const uint32_t tag = in ? TagOf(s_keep.epoch, x, row) : 0;
    const uint8_t turn = (uint8_t)(s_keep.turn - late);
    Kept *k = in ? &s_keep.kept[SlotOf(w, x, row, p.y)] : spare;
    const int same = in && k->tag == tag && fabsf(k->y - p.y) < kSameHeight;
    if (same && (k->turn == turn || l->sun <= 0)) return k;
    if (!same) {
        /* Corners get less of the light that comes from everywhere. */
        static const float kAround[4][2] = { { 7, 0 }, { -7, 0 }, { 0, 7 }, { 0, -7 } };
        k->shut = 0;
        for (int i = 0; i < 4; i++) k->shut += M3dClamp((M3dWorldTop(w, from.x + kAround[i][0], from.z + kAround[i][1]) - p.y) / 24, 0, 1);
        k->what = (uint8_t)((M3dWorldTop(w, from.x, from.z) > p.y + 2 ? kInWall : 0) | (M3dWorldShines(w, p.x, (float)row) ? kIsLit : 0) | (M3dWorldMark(w, p.x, (float)row, kM3dShining) ? kIsLamp : 0) |
                            (M3dWorldMark(w, p.x, (float)row, IsOver(w, x, row, p.y) ? kM3dHeavenOver : kM3dHeaven) ? kIsHeaven : 0) | (M3dWorldMark(w, p.x, (float)row, kM3dMaybeHeaven) ? kMaybeHeaven : 0));
        if (k->what & kIsHeaven && IsLevel(w, x, row) && !M3dWorldMark(w, p.x, (float)row, kM3dHeavenOver)) k->what ^= kIsHeaven | kMaybeHeaven, k->what |= kMaybeHeaven;
        static const float kFar[6][2] = { { 16, 0 }, { -16, 0 }, { 9, 14 }, { -9, 14 }, { 9, -14 }, { -9, -14 } };
        float round = 0;
        for (int i = 0; i < 6; i++) round += M3dClamp((TopSoft(w, from.x + kFar[i][0], from.z + kFar[i][1]) - p.y - 3) / 36, 0, 1);
        k->round = (uint8_t)(round * 42 + 0.5f);
        k->y = p.y, k->tag = tag;
    }
    k->turn = (uint8_t)(turn - 1);
    if (l->sun > 0) {
        const float *sun = s_keep.sun[late];
        k->clear = (uint8_t)(Clear(w, from, sun[0], sun[1], sun[2], 130) * 255 + 0.5f), k->turn = turn;
    }
    return k;
}

/* The same for the light of a window. */
static const Pane *PaneAt(const M3dLighting *l, int n, const M3dLight *a, Point p, Point from, int x, int row, Pane *spare)
{
    const M3dWorld *w = l->world;
    const int in = n < kPanesKept && s_keep.window[n].pane && x >= 0 && row >= 0 && x < w->w && row < w->h;
    const uint32_t tag = in ? TagOf(s_keep.window[n].epoch, x, row) : 0;
    Pane *k = in ? &s_keep.window[n].pane[SlotOf(w, x, row, p.y)] : spare;
    if (in && k->tag == tag && fabsf(k->y - p.y) < kSameHeight) return k;
    float dust[3], tint[3];
    const float at = Beam(a, from.x, from.y, from.z), t = (from.z - a->z) / kBeamZ;
    Dust(a, p, dust);
    Through(a, from.x, from.y, from.z, tint);
    k->tag = tag, k->y = p.y, k->at = (uint16_t)(at * 65535);
    for (int c = 0; c < 3; c++) k->dust[c] = (uint16_t)(M3dClamp(dust[c], 0, 1) * 65535), k->tint[c] = (uint16_t)M3dClamp(tint[c] * kTint, 0, 65535);
    for (int i = 0; i < 5; i++) {
        Point way;
        const float far = at > 0 && t > 6 ? ToPane(a, i, t, &way) : 0;
        k->open[i] = far > 0 ? (uint8_t)(Clear(w, from, way.x, way.y, way.z, far - 8) * 255 + 0.5f) : 0;
    }
    return k;
}

/* How much of a place in the picture is room: 1 on anything drawn, less and less out in the black round it. Nothing is there to be lit; the light fades
 * instead of stopping, so that the last tiles of a floor show no edge. Per node, reckoned once for a room (FindRoom). */

static float Room(const M3dWorld *w, float x, float y)
{
    if (!s_lit_room.part) return 1;
    const float fx = M3dClamp(x / kM3dNode - 0.5f, 0, (float)(w->nodes_w - 1)), fy = M3dClamp(y / kM3dNode - 0.5f, 0, (float)(w->nodes_h - 1));
    const int x0 = (int)fx, x1 = x0 + (x0 + 1 < w->nodes_w), y0 = (int)fy * w->nodes_w, y1 = y0 + ((int)fy + 1 < w->nodes_h ? w->nodes_w : 0);
    const float u = fx - (float)x0, v = fy - (float)(int)fy, *p = s_lit_room.part;
    return (p[y0 + x0] * (1 - u) + p[y0 + x1] * u) * (1 - v) + (p[y1 + x0] * (1 - u) + p[y1 + x1] * u) * v;
}

/* A row is lit in runs: its pixels lie close together, so most lights and characters are far from all of them, and what is reckoned for each of them alike goes
 * faster side by side. */
enum { kRun = 16 };
typedef struct Run {
    int i, n;                    /* its first pixel and how many */
    float nx[kRun], ny[kRun], nz[kRun];              /* which way the surface looks */
    float fx[kRun], fy[kRun], fz[kRun];              /* just off it, or it shades itself */
    float skin[kRun];
    float across[kRun], down[kRun];
    float way[kLit][kRun], back[3][kRun];       /* Job.way; what water throws back of a light */
    uint8_t live[kRun], water[kRun];
    int lights;
    uint8_t light[kM3dMaxLights], pane[kM3dMaxLights], beam[kM3dMaxLights], sun[kM3dMaxCasters + 1];
    Point a, b;                  /* the box they all lie in */
} Run;

/* From one neighbour to the next on the same surface: of the two, `back` and `on` pixels away, the one whose depth is nearer to this one's. */
static void Towards(const Job *j, int i, int n, int back, int on, float *x, float *y, float *z)
{
    const float *d = j->sample_depth + i, *px = j->x + i, *py = j->y + i, *pz = j->z + i;
    for (int k = 0; k < n; k++) {
        const float a = fabsf(d[k + back] - d[k]), b = fabsf(d[k + on] - d[k]);
        x[k] = a < b ? px[k] - px[k + back] : px[k + on] - px[k];
        y[k] = a < b ? py[k] - py[k + back] : py[k + on] - py[k];
        z[k] = a < b ? pz[k] - pz[k + back] : pz[k + on] - pz[k];
    }
}

static void Normals(const Job *j, Run *r, int x, int y)
{
    float ex[kRun], ey[kRun], ez[kRun], sx[kRun], sy[kRun], sz[kRun];
    const int gw = j->gw, i = r->i, n = r->n;
    /* At the picture's edge there is a neighbour on one side only. */
    if (x >= 2 && x + n <= gw - 2) Towards(j, i, n, -2, 2, ex, ey, ez);
    else for (int k = 0; k < n; k++) Towards(j, i + k, 1, x + k > 1 ? -2 : 2, x + k < gw - 2 ? 2 : -2, ex + k, ey + k, ez + k);
    Towards(j, i, n, y > 1 ? -2 * gw : 2 * gw, y < j->gh - 2 ? 2 * gw : -2 * gw, sx, sy, sz);
    for (int k = 0; k < n; k++) {
        const float a = sy[k] * ez[k] - sz[k] * ey[k], b = sz[k] * ex[k] - sx[k] * ez[k], c = sx[k] * ey[k] - sy[k] * ex[k], len = sqrtf(a * a + b * b + c * c);
        const float by = len > 1e-3f ? 1 / len : 0;
        r->nx[k] = a * by, r->ny[k] = len > 1e-3f ? b * by : 1, r->nz[k] = c * by;
    }
}

/* Which lights and characters can matter to a run. */
static void FindNear(const Job *j, Run *r)
{
    const M3dLighting *l = j->l;
    r->lights = r->sun[0] = 0;
    Point a = { 1e9f, 1e9f, 1e9f }, b = { -1e9f, -1e9f, -1e9f };
    for (int k = 0; k < r->n; k++) {
        if (!r->live[k]) continue;
        a.x = M3dLeast(a.x, r->fx[k]), a.y = M3dLeast(a.y, r->fy[k]), a.z = M3dLeast(a.z, r->fz[k]), b.x = M3dMost(b.x, r->fx[k]), b.y = M3dMost(b.y, r->fy[k]), b.z = M3dMost(b.z, r->fz[k]);
    }
    r->a = a, r->b = b;
    if (a.x > b.x) return;
    for (int k = 0, panes = 0; k < j->lights; k++) {
        const M3dLight *q = &j->light[k];
        const int window = q->kind == kLightWindow;
        if (!window && q->kind != kLightWell) {
            const float dx = M3dMost(M3dMost(a.x - q->x, q->x - b.x), 0), dy = M3dMost(M3dMost(a.y - q->y, q->y - b.y), 0), dz = M3dMost(M3dMost(a.z - q->z, q->z - b.z), 0);
            if (dx * dx + dy * dy + dz * dz >= q->radius * q->radius) continue;
        }
        r->light[r->lights] = (uint8_t)k, r->pane[r->lights++] = (uint8_t)panes;
        r->beam[r->lights - 1] = 0;
        if (window) {
            /* Its beam and the dust in it, the panes: as wide as Beam and Dust reach. */
            const float t = M3dMost(b.z - q->z, 0) / kBeamZ, side = q->wide * 2 + 6;
            r->beam[r->lights - 1] = b.x > q->x - side && a.x < q->x + M3dMost(side + 40, q->wide * 1.3f + 0.3f * t + 6);
        }
        panes += window;
    }
    if (l->sun <= 0) return;
    const float flat = sqrtf(l->sun_x * l->sun_x + l->sun_z * l->sun_z), ux = l->sun_x / fmaxf(flat, 1e-3f), uz = l->sun_z / fmaxf(flat, 1e-3f);
    const float mx = (a.x + b.x) / 2, mz = (a.z + b.z) / 2, wide = sqrtf((b.x - a.x) * (b.x - a.x) + (b.z - a.z) * (b.z - a.z)) / 2 + 6;
    for (int k = 0; k < l->casters; k++) {
        const M3dCaster *c = &l->caster[k];
        const float along = (c->x - mx) * ux + (c->z - mz) * uz, side = (c->x - mx) * uz - (c->z - mz) * ux;
        if (along + wide < 2 || along - wide > 130 * flat || fabsf(side) > 33 + wide) continue;
        r->sun[++r->sun[0]] = (uint8_t)k;
    }
}

/* Of the characters in a light's reach those that stand between it and the run. */
static void Between(const Job *j, const Run *r, const M3dLight *a, const uint8_t *near, uint8_t *out)
{
    const float mx = (r->a.x + r->b.x) / 2, mz = (r->a.z + r->b.z) / 2, dx = a->x - mx, dz = a->z - mz, d2 = dx * dx + dz * dz + 1e-3f;
    const float wide = sqrtf((r->b.x - r->a.x) * (r->b.x - r->a.x) + (r->b.z - r->a.z) * (r->b.z - r->a.z)) / 2 + 6 + 33;
    out[0] = 0;
    for (int k = 1; k <= near[0]; k++) {
        const M3dCaster *c = &j->l->caster[near[k]];
        const float cx = c->x - mx, cz = c->z - mz, t = M3dClamp((cx * dx + cz * dz) / d2, 0, 1), x = cx - t * dx, z = cz - t * dz;
        if (x * x + z * z < wide * wide) out[++out[0]] = near[k];
    }
}

/* What reaches a place: `all` if nothing stood in its way, `clear` of it does. */
static inline void Arrives(Run *r, int k, float all, float clear, float cr, float cg, float cb)
{
    const float c = all * clear;
    r->way[0][k] += c * cr, r->way[1][k] += c * cg, r->way[2][k] += c * cb, r->way[3][k] += all * cr, r->way[4][k] += all * cg, r->way[5][k] += all * cb;
}

/* The light of a lamp, a fire, a spell on a run. */
static void Shines(const Job *j, Run *r, int which)
{
    const M3dLighting *l = j->l;
    const M3dLight *a = &j->light[which];
    const uint8_t *id = j->id + (size_t)(r->i / j->gw * j->scale + j->scale / 2) * (size_t)j->w + (size_t)(r->i % j->gw * j->scale + j->scale / 2);
    float dx[kRun], dy[kRun], dz[kRun], much[kRun], flat[kRun], away[kRun], way[kRun], rise[kRun];
    /* A little light creeps round: the pictures have no detail to show in full black. */
    const int lamp = a->floor > -1e5f;
    const float least = lamp ? 0.35f : 0.25f, more = lamp ? 0.65f / 1.35f : 0.75f, round = lamp ? 0.35f : 0;
    const float reach = a->radius * a->radius, over = 1 / a->radius, power = l->power * 1.9f, ax = a->x, ay = a->y, az = a->z;
    float most = 0;
    for (int k = 0; k < kRun; k++) {
        const float x = ax - r->fx[k], y = ay - r->fy[k], z = az - r->fz[k], f2 = x * x + z * z, d2 = f2 + y * y, d = sqrtf(d2) + 1e-3f, by = 1 / d;
        const float dot = (r->nx[k] * x + r->ny[k] * y + r->nz[k] * z) * by + round, facing = least + more * (dot > 0 ? dot : 0), fade = 1 - d * over;
        const float s = d2 < reach ? power * facing * fade * fade : 0;
        dx[k] = x * by, dy[k] = y * by, dz[k] = z * by, much[k] = s, flat[k] = sqrtf(f2), away[k] = d, rise[k] = -y;
        way[k] = -z / (fabsf(x) + fabsf(z) + 1e-6f);
    }
    for (int k = 0; k < r->n; k++) {
        if (!r->live[k]) much[k] = 0;
        most = M3dMost(most, much[k]);
    }
    const float colour = a->r + a->g + a->b;
    if (most * colour < 0.01f) return;
    uint8_t between[kM3dMaxCasters + 1];
    Between(j, r, a, j->near[which], between);
    for (int k = 0; k < r->n; k++) {
        const float s = much[k];
        if (s * colour < 0.01f) continue;
        const Point p = { j->x[r->i + k], M3dMost(j->y[r->i + k], 0), j->z[r->i + k] };
        const int own = id[k * j->scale];
        if (own == kM3dRoom && a->roof > 0 && p.y > a->roof - 8) continue;       /* carried through a tunnel: nothing of it reaches the rock above */
        float clear = Sees(which, (dx[k] <= 0 ? 1 + way[k] : 3 - way[k]) * (kWays / 4), flat[k], rise[k], r->skin[k]);
        if (clear > 0 && between[0]) clear *= PastCasters(l, between, p, own, a->carrier, dx[k], dy[k], dz[k], away[k]);
        /* What falls on water goes into it, for the most part. As bright as on sand, every bay by a torch was a sheet of ice. */
        Arrives(r, k, r->water[k] ? s * kInWater : s, clear, a->r, a->g, a->b);
        if (clear > 0 && r->water[k] && a->id != kCaveLamp) {
            /* A mirror does not fade with the distance as a matt floor does, only where the light's reach ends. */
            const float back = l->power * fminf(1, (1 - away[k] * over) * 1.6f) * clear * Glint(r->across[k], r->down[k], dx[k], dy[k], dz[k]) * (a->carrier ? 0.6f : 1);
            r->back[0][k] += back * a->r, r->back[1][k] += back * a->g, r->back[2][k] += back * a->b;
        }
    }
}

/* Daylight through a round hole in the ceiling. */
static void Falls(const Job *j, Run *r, const M3dLight *a)
{
    for (int k = 0; k < r->n; k++) {
        if (!r->live[k]) continue;
        const Point p = { j->x[r->i + k], M3dMost(j->y[r->i + k], 0), j->z[r->i + k] };
        const float power = j->l->power, mist = Mist(a, p) * power * 0.30f, at = Shaft(a, r->fx[k], r->fz[k]);
        r->back[0][k] += mist * a->r, r->back[1][k] += mist * a->g, r->back[2][k] += mist * a->b;
        if (at > 0) Arrives(r, k, power * 1.9f * at * (0.18f + 0.82f * M3dClamp(r->ny[k] + 0.6f * r->nz[k], 0, 1)), 1, a->r, a->g, a->b);
    }
}

/* Daylight through a window: the beam, the dust in it, the panes themselves. */
static void Daylight(const Job *j, Run *r, const M3dLight *a, const uint8_t *near, int which, const int *col, const int *row, float own[3][kRun])
{
    const M3dLighting *l = j->l;
    const size_t dot = (size_t)(r->i / j->gw * j->scale + j->scale / 2) * (size_t)j->w + (size_t)(r->i % j->gw * j->scale + j->scale / 2);
    for (int k = 0; k < r->n; k++) {
        if (!r->live[k]) continue;
        const Point p = { j->x[r->i + k], M3dMost(j->y[r->i + k], 0), j->z[r->i + k] }, from = { r->fx[k], r->fy[k], r->fz[k] };
        Pane fresh;
        const int id = j->id[dot + (size_t)(k * j->scale)];
        const Pane *kept = PaneAt(l, which, a, p, from, col[k], row[k], &fresh);
        const float at = (float)kept->at * (1 / 65535.0f), t = (from.z - a->z) * (1 / kBeamZ);
        const int large = a->tall > 24, pane = id == kM3dRoom && fabsf(t) < 8 && fabsf(p.x - a->x) < a->wide * 1.25f && fabsf(p.y - a->y) < a->tall * (large ? 1.5f : 1.05f);
        const float thick = l->power * (pane && large ? 0.22f : 0.62f) * (1 / 65535.0f);       /* a tall window keeps its picture */
        r->back[0][k] += thick * (float)kept->dust[0] * a->r, r->back[1][k] += thick * (float)kept->dust[1] * a->g, r->back[2][k] += thick * (float)kept->dust[2] * a->b;
        /* The panes themselves: the brightest thing in the room, with their drawing. */
        if (pane) {
            const uint32_t c = j->px[dot + (size_t)(k * j->scale)];
            const float v = M3dClamp(((float)((c >> 16 & 255) + (c >> 8 & 255)) / 2 - 110) / 50, 0, 1) * (large ? 1.15f : 1.6f);
            for (int c = 0; c < 3; c++) own[c][k] = fmaxf(own[c][k], v);
        }
        if (at <= 0 || t <= 6) continue;
        const float facing = M3dMost(0, -(r->nx[k] * kBeamX + r->ny[k] * kBeamY + r->nz[k] * kBeamZ));
        const float s = l->power * 4.4f * at * (0.25f + 0.75f * facing);
        Arrives(r, k, s, SeesWindow(l, near, a, kept->open, p, id, t), (float)kept->tint[0] * (1 / kTint) * a->r, (float)kept->tint[1] * (1 / kTint) * a->g, (float)kept->tint[2] * (1 / kTint) * a->b);
    }
}

/* Light blue, or the white of a cloud; `fade`: how bright the whole picture is now. */
static int SkyBlue(uint32_t c, float fade)
{
    const float r = (float)(c >> 16 & 255), g = (float)(c >> 8 & 255), b = (float)(c & 255);
    return (b >= 100 * fade && b >= 1.25f * r && g >= 1.15f * r) || (r >= 130 * fade && g >= 0.97f * r && b >= 0.80f * r && g >= 0.97f * b);
}

/* What lies on a place has a form of its own, `snow`; else the drawing says which form a flat square of the mesh has (soe_maps3d_relief.c). Tilts the
 * place's normal, and says how much of the light from everywhere such a flank gets. */
static float Form(const Job *j, Run *r, int k, int x, int y, const M3dSnow *snow, float round)
{
    const M3dLighting *l = j->l;
    const int i = r->i + k;
    float right = 0, below = 0;
    if (l->relief > 0 && x > 0 && y > 0 && x < j->gw - 1 && y < j->gh - 1 && M3dReliefAt(x, y, &right, &below)) {
        const float *o = &j->sample_depth[i], d = *o;
        if (fabsf(o[-1] - d) > 5 || fabsf(o[1] - d) > 5) right = 0;
        if (fabsf(o[-j->gw] - d) > 5 || fabsf(o[j->gw] - d) > 5) below = 0;
    }
    const float much = 7.0f * l->relief * (1 - snow->much);
    right = M3dClamp(much * right, -0.8f, 0.8f) + 1.3f * snow->much * snow->across, below = M3dClamp(much * below, -0.8f, 0.8f) + 1.3f * snow->much * snow->down;
    /* Along the surface: to the right (e), and down the picture (e x normal). */
    const float nx = r->nx[k], ny = r->ny[k], nz = r->nz[k];
    const float ex = 1 - nx * nx, ey = -nx * ny, ez = -nx * nz, wide = 1 / sqrtf(M3dMost(1e-3f, ex * ex + ey * ey + ez * ez));
    const Point e = { ex * wide, ey * wide, ez * wide }, f = { e.y * nz - e.z * ny, e.z * nx - e.x * nz, e.x * ny - e.y * nx };
    const float a = nx - right * e.x - below * f.x, b = ny - right * e.y - below * f.y, c = nz - right * e.z - below * f.z, len = 1 / sqrtf(a * a + b * b + c * c);
    r->nx[k] = a * len, r->ny[k] = b * len, r->nz[k] = c * len;
    /* The sky is brighter over the left shoulder, as the pictures are drawn. Level ground keeps its own brightness; what turns away loses some. The sun does
     * the same by itself, so under one there is less of it. */
    const float turn = -0.45f * r->nx[k] + 0.78f * r->ny[k] + 0.435f * r->nz[k] - 0.78f, part = M3dMost(l->relief, snow->much) * (l->sun > 0 ? 0.45f : 0.75f);
    return M3dClamp(1 + part * (turn > 0 ? 1.1f : 0.85f) * turn, 0.45f, 1.35f) * (1 - 0.055f * l->relief * round) * (1 - 0.30f * snow->much * snow->trodden);
}

static void LightRun(const Job *j, int x, int y, int n)
{
    const M3dLighting *l = j->l;
    const float sx = l->sun_x, sy = l->sun_y, sz = l->sun_z, lean_x = sx / sy, lean_z = sz / sy;
    const int scale = j->scale, green = j->lava && M3dLavaGreen(), first = y * j->gw + x;
    const size_t dot = (size_t)(y * scale + scale / 2) * (size_t)j->w + (size_t)(x * scale + scale / 2);
    Run r;
    memset(&r, 0, sizeof r);
    r.i = first, r.n = n;
    Normals(j, &r, x, y);
    Kept spare[kRun];
    const Kept *still[kRun];
    float base[3][kRun], own[3][kRun], sand[kRun];
    int col[kRun], row[kRun], any = 0;
    for (int k = 0; k < n; k++) {
        const int i = first + k, id = j->id[dot + (size_t)(k * scale)];
        float *lit = j->lit + kParts * i, *plain = j->plain + kWayParts * i;
        lit[0] = lit[1] = lit[2] = 1;
        lit[3] = lit[4] = lit[5] = 0;
        plain[0] = -1;                           /* `lit` says it all */
        memset(j->way + kWayParts * i, 0, kWayParts * sizeof *j->way);
        j->lies[i] = 0;
        j->kind[i] = id == kM3dRoom ? kLoneDot : kPersonDot;
        if (j->sample_depth[i] >= 1e8f || id >= kM3dGlowing) continue;
        Point p = { j->x[i], j->y[i], j->z[i] };
        if (id == kM3dRoom) {
            /* Lava is lit by itself, whatever else shines on it; hotter is yellower. */
            const float glow = j->lava ? M3dLavaGlow(p.x, p.z - p.y, p.y) : 0;
            if (glow > 0 && green) { lit[0] = 0.05f + glow * glow * 0.80f, lit[1] = 0.22f + glow, lit[2] = glow * 0.8f; continue; }
            if (glow > 0) { lit[0] = 0.30f + glow, lit[1] = 0.05f + glow * glow * 0.86f, lit[2] = glow; continue; }
        } else r.nx[k] = 0, r.ny[k] = 0.6f, r.nz[k] = 0.8f;      /* a character faces us */
        r.live[k] = 1, any = 1;
        col[k] = id == kM3dRoom ? M3dFloor(p.x) : -1, row[k] = M3dFloor(p.z - p.y);      /* the map pixel */
        r.water[k] = (uint8_t)(id == kM3dRoom && M3dWaterSlope(p.x, p.z - p.y, &r.across[k], &r.down[k]));
        /* Sand: footprints, ripples (soe_maps3d_sand.c). `sand` is how much of the light from everywhere its hollows keep; below 0: it is none. */
        sand[k] = -1;
        if (r.water[k]) {
            /* The surface tilts with its waves: a flank towards a light is brighter than the one behind the crest. */
            const float a = -r.across[k] * 1.6f, c = -r.down[k] * 1.6f, len = 1 / sqrtf(a * a + 1 + c * c);
            r.nx[k] = a * len, r.ny[k] = len, r.nz[k] = c * len;
        } else if (id == kM3dRoom && r.ny[k] > 0.6f) {
            float across, down, deep;
            if (M3dSandSlope(p.x, p.z - p.y, &across, &down, &deep)) {
                const float a = r.nx[k] - 1.5f * across, b = r.ny[k], c = r.nz[k] - 1.5f * down, len = 1 / sqrtf(a * a + b * b + c * c);
                r.nx[k] = a * len, r.ny[k] = b * len, r.nz[k] = c * len;
                sand[k] = (1 - 0.34f * deep) * M3dClamp(1 + 0.22f * (r.nx[k] * sx + r.nz[k] * (sz - 0.2f)), 0.8f, 1.2f);
            }
        }
        const float up = r.ny[k];
        M3dSnow snow = { 0 };
        const int dry = id == kM3dRoom && !r.water[k], white = dry && l->snow > 0 && M3dSnowAt(l->world, p.x, p.y, p.z, up, M3dReliefBright(x + k, y), &snow);
        /* What lies below the floor (a sunken pool) gets the light of its rim: the heights that stop rays know no pits. */
        p.y = M3dMost(p.y, 0);
        r.fx[k] = p.x + r.nx[k] * 3, r.fy[k] = p.y + r.ny[k] * 2 + 1, r.fz[k] = p.z + r.nz[k] * 5;
        still[k] = KeptAt(l, p, (Point){ r.fx[k], r.fy[k], r.fz[k] }, col[k], row[k], &spare[k]);
        if (id == kM3dRoom && still[k]->what & (kIsHeaven | kMaybeHeaven) && (still[k]->what & kIsHeaven || SkyBlue(j->px[dot + (size_t)(k * scale)], l->sheen / 18))) {
            /* As bright as the hour: the sun is always on it. */
            for (int c = 0; c < 3; c++) lit[c] = l->ambient * l->sky_rgb[c] + l->sun * l->sun_rgb[c];
            r.live[k] = 0;
            continue;
        }
        /* The face of a wall lies a little inside what blocks the way: that much of the wall does not darken itself. */
        r.skin[k] = id == kM3dRoom && ((r.ny[k] < 0.6f && still[k]->shut > 0) || still[k]->what & kInWall) ? 40 : kRing;
        /* Only now: how far a place lies off its surface goes by the mesh, or nothing could be kept of it. */
        const float form = dry && (l->relief > 0 || snow.much > 0) ? Form(j, &r, k, x + k, y, &snow, (float)still[k]->round * (1 / 42.0f)) : 1;
        const float ambient = l->ambient * (1 - 0.07f * still[k]->shut) * (sand[k] >= 0 ? sand[k] : 1) * form, heat = j->lava ? M3dLavaHeat(p.x, p.y, p.z) * l->power * 0.75f : 0;
        base[0][k] = ambient * l->sky_rgb[0] + heat * (green ? 0.40f : 1), base[1][k] = ambient * l->sky_rgb[1] + heat * (green ? 0.9f : 0.42f), base[2][k] = ambient * l->sky_rgb[2] + heat * 0.10f;
        own[0][k] = own[1][k] = own[2][k] = 0;
        if (r.water[k]) j->lies[i] = kOnWater;
        else if (id == kM3dRoom) {
            if (white) j->lies[i] = snow.much > 0.01f ? snow.much : -0.20f * snow.thaw * M3dSmoothstep((up - 0.8f) / 0.15f);
            else if (l->wet > 0) j->lies[i] = -M3dPuddle(l->world, p.x, p.y, p.z, up);
            /* What shines by itself (embers, a lit sign) is no darker than painted, and a little more. */
            if (still[k]->what & (kIsLit | kIsLamp)) {
                const uint32_t c = j->px[dot + (size_t)(k * scale)];
                const int cr = c >> 16 & 255, cg = c >> 8 & 255, cb = c & 255, most = cr > cg ? (cr > cb ? cr : cb) : cg > cb ? cg : cb;
                if (still[k]->what & kIsLit) {
                    const float v = M3dClamp(((float)(cr + cg) / 2 - 70) / 60, 0, 1) * 1.45f;
                    own[0][k] = v, own[1][k] = v * 0.96f, own[2][k] = v * 0.85f;
                }
                if (still[k]->what & kIsLamp) {
                    const float v = M3dClamp(((float)most - 90) / 70, 0, 1) * 1.4f;
                    for (int c = 0; c < 3; c++) own[c][k] = fmaxf(own[c][k], v);
                }
            }
        }
    }
    if (!any) return;
    FindNear(j, &r);
    if (l->sun > 0)
        for (int k = 0; k < n; k++) {
            const float facing = r.nx[k] * sx + r.ny[k] * sy + r.nz[k] * sz;
            if (!r.live[k] || facing <= 0) continue;
            const Point p = { j->x[first + k], M3dMost(j->y[first + k], 0), j->z[first + k] };
            const float cloud = l->clouds > 0 ? 1 - l->clouds * Cloud(p.x - p.y * lean_x + l->wind_x, p.z - p.y * lean_z + l->wind_z) : 1;
            const float s = l->sun * cloud * fminf(sand[k] >= 0 ? 1.4f : 1, facing * 1.25f);
            const float clear = (float)still[k]->clear * (1 / 255.0f) * PastCasters(l, r.sun, p, j->id[dot + (size_t)(k * scale)], 0, sx, sy, sz, 130);
            Arrives(&r, k, s, clear, l->sun_rgb[0], l->sun_rgb[1], l->sun_rgb[2]);
            if (r.water[k]) {
                const float back = s * clear * Glint(r.across[k], r.down[k], sx, sy, sz) * 0.5f;
                for (int c = 0; c < 3; c++) r.back[c][k] += back * l->sun_rgb[c];
            }
        }
    if (l->flash > 0)
        for (int k = 0; k < n; k++) {
            if (!r.live[k]) continue;
            /* Lightning lights what faces its side of the sky; the rest gets what the clouds throw back. */
            const float s = l->flash * (0.35f + 0.95f * fmaxf(0, r.nx[k] * l->flash_x * 0.62f + r.ny[k] * 0.55f + r.nz[k] * 0.56f)) * (1 - 0.15f * still[k]->shut);
            base[0][k] += 0.80f * s, base[1][k] += 0.92f * s, base[2][k] += 1.15f * s;
            if (r.water[k]) { const float back = l->flash * Glint(r.across[k], r.down[k], l->flash_x * 0.4f, 0.8f, 0.45f); r.back[0][k] += back * 0.7f, r.back[1][k] += back * 0.85f, r.back[2][k] += back; }
        }
    for (int which = 0; which < r.lights; which++) {
        const M3dLight *a = &j->light[r.light[which]];
        if (a->kind == kLightWell) Falls(j, &r, a);
        else if (a->kind == kLightWindow) {
            float back[kRun];
            /* What the lit floor throws back into the room: weak, from everywhere. */
            for (int k = 0; k < kRun; k++) {
                const float x = r.fx[k] - a->x - kBeamX * 60, z = r.fz[k] - a->z - 50, off = 1 - sqrtf(x * x + z * z) / 150;
                back[k] = l->power * 0.30f * (off > 0 ? off : 0);
            }
            for (int k = 0; k < n; k++) base[0][k] += back[k] * a->r, base[1][k] += back[k] * a->g, base[2][k] += back[k] * a->b;
            if (r.beam[which]) Daylight(j, &r, a, j->near[r.light[which]], r.pane[which], col, row, own);
        } else Shines(j, &r, r.light[which]);
    }
    for (int k = 0; k < n; k++) {
        if (!r.live[k]) continue;
        const int i = first + k;
        float *lit = j->lit + kParts * i, *way = j->way + kWayParts * i, *plain = j->plain + kWayParts * i, *full = j->full + 3 * i;
        for (int c = 0; c < 3; c++) plain[c] = base[c][k], plain[3 + c] = own[c][k], full[c] = r.way[3 + c][k], lit[3 + c] = r.back[c][k];
        for (int c = 0; c < kLit; c++) way[c] = r.way[c][k];
        if (j->kind[i] == kLoneDot) j->kind[i] = way[0] + way[1] + way[2] < 0.995f * (way[3] + way[4] + way[5]) ? kDimDot : kRoomDot;
    }
}

static void Rays(int band, int bands, void *data)
{
    const Job *j = data;
    /* Every second band first: places beside each other share what is kept of them, and no two threads may write there at once. */
    const int odd = band >= (bands + 1) / 2;
    band = odd ? (band - (bands + 1) / 2) * 2 + 1 : band * 2;
    if (odd != j->odd) return;
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++)
        for (int x = 0; x < j->gw; x += kRun) LightRun(j, x, y, x + kRun < j->gw ? kRun : j->gw - x);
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
            /* Nothing is dimmed there, as in most of the picture. */
            if (!(x % kBlock) && !dim[x / kBlock]) {
                const int n = x + kBlock < j->gw ? kBlock : j->gw - x;
                memcpy(out + kWayParts * i, in + kWayParts * i, (size_t)n * kWayParts * sizeof *out);
                x += n - 1;
                continue;
            }
            /* A person is small: no blur. */
            if (j->kind[i] < kRoomDot) { memcpy(out + kWayParts * i, in + kWayParts * i, kWayParts * sizeof *out); continue; }
            float sum[kWayParts], all = 1;
            const float *own = in + kWayParts * i, y0 = j->y[i], z0 = j->z[i];
            for (int c = 0; c < kWayParts; c++) sum[c] = own[c];
            for (int s = -1; s <= 1; s += 2) {
                const int most = s < 0 ? (at < kSoft ? at : kSoft) : (end - 1 - at < kSoft ? end - 1 - at : kSoft);
                for (int k = 1, o = i + s * step; k <= most; k++, o += s * step) {
                    if (j->kind[o] == kPersonDot) continue;          /* on past whoever stands there */
                    if (j->kind[o] == kLoneDot || (fabsf(j->y[o] - y0) > 3 * (float)k && fabsf(j->z[o] - z0) > 3 * (float)k)) break;
                    const float *from = in + kWayParts * o, much = kBell[k];
                    for (int c = 0; c < kWayParts; c++) sum[c] += from[c] * much;
                    all += much;
                }
            }
            const float part = 1 / all;
            for (int c = 0; c < kWayParts; c++) out[kWayParts * i + c] = sum[c] * part;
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
static void Lies(const M3dLighting *l, float much, float x, float z, float *lit)
{
    if (much > 0 && much < kOnWater) {
        const float soft = 0.93f + 0.13f * M3dDrift(x * 1.1f + 60, z * 1.5f);      /* it lies in low waves */
        for (int c = 0; c < 3; c++) lit[3 + c] += much * soft * (c == 2 ? 1.02f : 0.95f) * fminf(1.12f, lit[c]), lit[c] *= 1 - much;
        return;
    }
    /* What melted there darkens the ground. */
    if (l->snow > 0 && much < 0) { for (int c = 0; c < 3; c++) lit[c] *= 1 + 0.8f * much; return; }
    if (l->wet <= 0 || much == kOnWater) return;
    const float dark = 1 - l->wet * (0.16f + 0.24f * -much);
    /* What a puddle mirrors: the clouds, never quite still. */
    const float sky = -much * l->wet * (0.17f + 0.05f * M3dDrift(x * 0.8f + (float)(M3dSkyNow()->time % 4096) * 0.25f, z * 1.6f));
    for (int c = 0; c < 3; c++) lit[3 + c] += sky * (l->ambient * l->sky_rgb[c] * (c == 2 ? 1.25f : c ? 1.05f : 0.9f) + 2.2f * l->flash) + 0.05f * l->wet * l->flash, lit[c] *= dark;
}

/* The air before a row's pixels. It is soft: asked at every fourth of them, and read in between wherever that is one surface. */
static void AirOfRow(const Job *j, int y, M3dAir *air)
{
    enum { kApart = 4 };
    const int gw = j->gw, at = y * gw;
    const float *d = j->sample_depth + at;
    for (int x = 0; x < gw; x += kApart) if (d[x] < 1e8f) air[x] = M3dAirAt(j->x[at + x], j->y[at + x], j->z[at + x]);
    for (int x = 0; x < gw; x += kApart) {
        const int next = x + kApart;
        for (int k = x + 1; k < next && k < gw; k++) {
            const float t = (float)(k - x) / kApart;
            if (d[k] >= 1e8f) continue;
            if (next < gw && d[x] < 1e8f && d[next] < 1e8f && fabsf(d[x] + (d[next] - d[x]) * t - d[k]) < 2)
                air[k] = (M3dAir){ air[x].fog + (air[next].fog - air[x].fog) * t, air[x].dust + (air[next].dust - air[x].dust) * t, air[x].shaft + (air[next].shaft - air[x].shaft) * t, air[x].spot + (air[next].spot - air[x].spot) * t };
            else air[k] = M3dAirAt(j->x[at + k], j->y[at + k], j->z[at + k]);
        }
    }
}

/* What a place gets altogether. */
static void Gather(int band, int bands, void *data)
{
    Job *j = data;
    const M3dLighting *l = j->l;
    const int n = j->scale;
    M3dAir air[kMostWide];
    for (int y = j->gh * band / bands; y < j->gh * (band + 1) / bands; y++) {
        if (l->air) AirOfRow(j, y, air);
        for (int x = 0; x < j->gw; x++) {
            const int i = y * j->gw + x, id = j->id[(size_t)(y * n + n / 2) * (size_t)j->w + (size_t)(x * n + n / 2)];
            const float *plain = j->plain + kWayParts * i, *way = j->way + kWayParts * i, *full = j->full + 3 * i;
            float *lit = j->lit + kParts * i, v[3], most = 0;
            if (plain[0] < 0) continue;
            for (int c = 0; c < 3; c++) v[c] = M3dMost(plain[c] + full[c] * (way[3 + c] > 1e-4f ? way[c] / way[3 + c] : 1), plain[3 + c]), most = M3dMost(most, v[c]);
            /* A face has bright colours already: too much light would wash it out.
             * The room takes more, but never without end: where many lights meet it nears kMost and keeps its drawing. */
            const float k = most <= kEasy ? 1 : id != kM3dRoom ? (most > 1.45f ? 1.45f / most : 1) : (kEasy + (kMost - kEasy) * (1 - expf((kEasy - most) / (kMost - kEasy)))) / most;
            const float room = id == kM3dRoom && k * most > l->ambient ? Room(l->world, j->x[i], j->z[i] - j->y[i]) : 1;
            for (int c = 0; c < 3; c++) { const float base = l->ambient * l->sky_rgb[c]; lit[c] = base + (v[c] * k - base) * room; }
            if (id == kM3dRoom) Lies(l, j->lies[i], j->x[i], j->z[i], lit);
            if (l->air) M3dAirOver(&air[x], j->x[i], j->y[i], j->z[i], l->sun <= 0 ? 0.8f : full[1] > 1e-3f ? way[1] / fmaxf(way[4], 1e-3f) : 0, j->lies[i] == kOnWater, lit);
        }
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

/* One dot that lies on an edge which crosses its game pixel: it takes the light of the neighbour it belongs to. */
static uint32_t OnEdge(const Job *j, size_t o, int x, int y, int at)
{
    const int n = j->scale, gx = x / n, gy = y / n;
    const float d = j->depth[o];
    if (d >= 1e8f || j->id[o] >= kM3dGlowing) return j->px[o];
    int best = at;
    float off = fabsf(j->sample_depth[at] - d);
    if (off > 5) {
        const int mx = x % n < n / 2 ? -1 : 1, my = y % n < n / 2 ? -1 : 1;
        const int near[2] = { gx + mx >= 0 && gx + mx < j->gw ? at + mx : at, gy + my >= 0 && gy + my < j->gh ? at + my * j->gw : at };
        for (int k = 0; k < 2; k++) if (fabsf(j->sample_depth[near[k]] - d) < off) off = fabsf(j->sample_depth[near[k]] - d), best = near[k];
    }
    const Shade s = ShadeOf(j->lit + kParts * best, j->l->sheen);
    return Lit(j->px[o], &s);
}

/* The light on the dots, sixteen game pixels at a time. Whole numbers of 16 bits, all alike for every dot, so the machine does eight at once: the colour
 * times the light in 1/16, and what is added. The few dots on an edge, or that shine, are done one by one afterwards. */
static void Apply(int band, int bands, void *data)
{
    enum { kDots = kRun * 4 };
    const Job *j = data;
    const int n = j->scale, whole = j->gw / kRun * kRun;
    for (int gy = j->gh * band / bands; gy < j->gh * (band + 1) / bands; gy++) {
        for (int gx = 0; gx < whole; gx += kRun) {
            uint16_t times[3][kDots], plus[3][kDots];
            float mine[kDots];
            const int at = gy * j->gw + gx;
            for (int k = 0; k < kRun; k++) {
                const float *l = j->lit + kParts * (at + k), depth = j->sample_depth[at + k];
                for (int c = 0; c < 3; c++) {
                    /* Nothing was drawn there: it stays. */
                    const uint16_t t = depth >= 1e8f ? 4096 : (uint16_t)M3dClamp(l[c] * 4096, 0, 65535);
                    const uint16_t p = depth >= 1e8f ? 0 : (uint16_t)M3dClamp(((l[c] > 1 ? (l[c] - 1) * j->l->sheen : 0) + l[3 + c] * j->l->sheen * (255 / 18.0f)) * 16, 0, 16000);
                    for (int i = 0; i < n; i++) times[c][k * n + i] = t, plus[c][k * n + i] = p;
                }
                for (int i = 0; i < n; i++) mine[k * n + i] = depth;
            }
            for (int y = gy * n; y < gy * n + n; y++) {
                const size_t o = (size_t)y * (size_t)j->w + (size_t)(gx * n);
                for (int run = 0; run < n; run++) {
                    uint32_t *px = j->px + o + run * kRun, out[kRun];
                    const float *d = j->depth + o + run * kRun, *m = mine + run * kRun;
                    const uint8_t *id = j->id + o + run * kRun;
                    uint16_t c[3][kRun];
                    uint8_t bright = 0;
                    int edge = 0;
                    for (int k = 0; k < kRun; k++) c[0][k] = (uint16_t)(px[k] >> 8 & 0xFF00);
                    for (int k = 0; k < kRun; k++) c[1][k] = (uint16_t)(px[k] & 0xFF00);
                    for (int k = 0; k < kRun; k++) c[2][k] = (uint16_t)(px[k] << 8 & 0xFF00);
                    int16_t v[3][kRun], spill[kRun];
                    for (int p = 0; p < 3; p++) {
                        const uint16_t *t = times[p] + run * kRun, *a = plus[p] + run * kRun;
                        for (int k = 0; k < kRun; k++) v[p][k] = (int16_t)(((uint16_t)((uint32_t)c[p][k] * t[k] >> 16) + a[k]) >> 4);
                    }
                    /* What is brighter than bright spills into the other colours: hot, not flat. */
                    for (int k = 0; k < kRun; k++) {
                        const int16_t r = (int16_t)(v[0][k] - 255), g = (int16_t)(v[1][k] - 255), b = (int16_t)(v[2][k] - 255);
                        spill[k] = (int16_t)((int16_t)((r > 0 ? r : 0) + (g > 0 ? g : 0) + (b > 0 ? b : 0)) >> 2);
                    }
                    for (int p = 0; p < 3; p++) for (int k = 0; k < kRun; k++) { const int16_t all = (int16_t)(v[p][k] + spill[k]); v[p][k] = all > 255 ? 255 : all; }
                    for (int k = 0; k < kRun; k++) out[k] = 0xFF000000u | (uint32_t)v[0][k] << 16 | (uint32_t)v[1][k] << 8 | (uint32_t)v[2][k];
                    for (int k = 0; k < kRun; k++) bright |= id[k] >= kM3dGlowing;
                    for (int k = 0; k < kRun; k++) edge |= fabsf(m[k] - d[k]) > 5;
                    if (bright || edge)
                        for (int k = 0; k < kRun; k++) if (id[k] >= kM3dGlowing || fabsf(m[k] - d[k]) > 5) { const int x = gx * n + run * kRun + k; out[k] = OnEdge(j, o + (size_t)(run * kRun + k), x, y, gy * j->gw + x / n); }
                    memcpy(px, out, sizeof out);
                }
            }
        }
        for (int y = gy * n; y < gy * n + n; y++) for (int x = whole * n; x < j->gw * n; x++) { const size_t o = (size_t)y * (size_t)j->w + (size_t)x; j->px[o] = OnEdge(j, o, x, y, gy * j->gw + x / n); }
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
    if (w / scale > kMostWide) return;
    if (n > size) {
        free(j.x); free(j.y); free(j.z); free(j.sample_depth); free(j.lit); free(j.way); free(j.soft); free(j.plain); free(j.full); free(j.kind); free(j.dim); free(j.lies);
        j.x = malloc(n * sizeof(float)), j.y = malloc(n * sizeof(float)), j.z = malloc(n * sizeof(float)), j.sample_depth = malloc(n * sizeof(float)), j.lit = malloc(n * kParts * sizeof(float));
        j.way = malloc(n * kWayParts * sizeof(float)), j.soft = malloc(n * kWayParts * sizeof(float)), j.plain = malloc(n * kWayParts * sizeof(float)), j.full = malloc(n * 3 * sizeof(float));
        j.kind = malloc(n), j.dim = malloc(n), j.lies = malloc(n * sizeof(float));
        size = j.x && j.y && j.z && j.sample_depth && j.lit && j.way && j.soft && j.plain && j.full && j.kind && j.dim && j.lies ? n : 0;
        if (!size) return;
    }
    j.l = l, j.px = px, j.depth = depth, j.id = id, j.w = w, j.h = h, j.scale = scale, j.gw = w / scale, j.gh = h / scale;
    j.lights = M3dLights(&j.light);
    for (int i = 0; i < s_lights; i++) {
        const float top = s_light[i].carrier ? M3dWorldTop(l->world, s_light[i].x, s_light[i].z) : 0;
        s_light[i].roof = top > s_light[i].y ? top : 0;
    }
    FillClouds();
    Keep(l, j.light, j.lights);
    j.lava = M3dLavaAny();
    /* What a light sees around it stays as long as it stands still. */
    static struct { float x, y, z, floor, radius, near; unsigned epoch; } seen[kM3dMaxLights];
    int fresh = 0;
    for (int i = 0; i < j.lights; i++) {
        const M3dLight *a = &j.light[i];
        const int same = seen[i].epoch == s_keep.epoch && fabsf(seen[i].x - a->x) + fabsf(seen[i].z - a->z) < 0.5f && fabsf(seen[i].y - a->y) < 0.5f && seen[i].floor == a->floor && seen[i].radius == a->radius && seen[i].near == a->near;
        j.fresh[i] = !same && a->kind != kLightWindow && a->kind != kLightWell;
        if (j.fresh[i]) fresh = 1, seen[i].x = a->x, seen[i].y = a->y, seen[i].z = a->z, seen[i].floor = a->floor, seen[i].radius = a->radius, seen[i].near = a->near, seen[i].epoch = s_keep.epoch;
        /* Who stands between a light and what it reaches is in its reach himself. A window's light has no such ball. */
        j.near[i][0] = 0;
        for (int k = 0; k < l->casters; k++) {
            const float dx = l->caster[k].x - a->x, dz = l->caster[k].z - a->z;
            if (a->kind == kLightWindow || dx * dx + dz * dz < (a->radius + 34) * (a->radius + 34)) j.near[i][++j.near[i][0]] = (uint8_t)k;
        }
    }
    SDL_AtomicSet(&j.glows, 0);
    M3dParallel(Places, &j);
    if (l->relief > 0 || l->snow > 0) M3dReliefRead(px, depth, w, j.gw, j.gh, scale);
    if (fresh) M3dParallel(LookRound, &j);
    j.odd = 0, M3dParallel(Rays, &j);
    j.odd = 1, M3dParallel(Rays, &j);
    Dim(&j);
    s_down = 0, M3dParallel(Soften, &j);
    s_down = 1, M3dParallel(Soften, &j);
    M3dParallel(Gather, &j);
    M3dParallel(Apply, &j);
    if (SDL_AtomicGet(&j.glows)) Halo(px, id, w, j.gw, j.gh, scale);
}
