/*
 * 3D maps, living water (docs/renderer/water.md).
 *
 * A pool is a height field, one height per map pixel: its waves run, meet and come back from the rim. What the game draws as
 * falling into it (animated BG1 over it) and whoever moves in it push it. Each dot then shows three things:
 *   the bed      the room's commonest floor, bent by the slope, and brighter where the waves bundle the light;
 *   the mirror   what stands north of the pool, upside down and broken by the same slope;
 *   the glint    of the light itself, in soe_maps3d_light.c, which asks for the slope.
 * Where the game's current carries whoever stands in the water, it streams: long ripples and foam run along at the current's own speed.
 */
#include "soe_maps3d_water.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kPriority = 0x2000, kSteps = 3, kBreezes = 6, kBed = 32, kMaxFalls = 32, kDrops = 40, kDropLife = 11, kMargin = 24, kNoise = 64, kStream = 32 /* frames one drift lasts */ };
#define kStiff 0.085f            /* how fast waves run */
#define kLoss 0.982f             /* what a step leaves of their speed */
#define kDeep 9.0f               /* pixels from the rim to full depth */
#define kTarStiff 0.022f         /* tar: a push sinks back slowly, and no wave runs far */
#define kTarLoss 0.90f
#define kCurrent 2.0f            /* pixels a frame, as fast as it carries the Boy */
#define kFar 88.0f               /* the mirror fades out this far from the shore */

typedef struct Drop { int x, y, age; float hard; } Drop;

static struct {
    int w, h, any;
    uint8_t *pool;               /* water lies here, also under what stands over it */
    float *high, *speed;         /* the waves */
    float *z;                    /* waves and breeze */
    uint8_t *rim;                /* pixels to the nearest edge, up to 255 */
    uint16_t *shore;             /* the first row of the water that reaches down to here */
    uint8_t *seen;               /* this frame one sees water here */
    signed char *run;            /* two per pixel: which way the current goes there, 100 for all of its speed; NULL: none in this room */
    float noise[kNoise * kNoise];
    uint8_t *sunk;               /* pixels its surface lies below the floor beside it */
    int bed_x, bed_y;            /* the floor it copies */
    int dots[128];               /* how often the drawn water uses each colour */
    int x0, y0, x1, y1;          /* what moves now: the view and a margin */
    struct { int x, y; } fall[kMaxFalls];   /* cells where something falls in */
    int falls;
    Drop drop[kDrops];
    struct { float x, y; int known; } wader[kM3dMaxWaders];
    uint32_t seed;
    unsigned time;
    int tar;                     /* the liquid is tar: thick, no wind on it, nothing to see through it */
} s;

static float Chance(void) { s.seed = s.seed * 1664525u + 1013904223u; return (float)(s.seed >> 8) / 16777216.0f; }

void M3dWaterForget(void)
{
    free(s.pool); free(s.high); free(s.speed); free(s.z); free(s.rim); free(s.shore); free(s.seen); free(s.sunk); free(s.run);
    memset(&s, 0, sizeof s);
}

static int IsWater(const M3dTile *t) { return t && t->stands == kWater; }
static int IsShore(const M3dTile *t) { return t == &kM3dShoreTile || t == &kM3dTarTile; }
/* The same for one dot of the tile: a found shore is water only where it has the water's colours. */
static int Wet(const M3dWorld *w, const M3dTile *t, int dot) { return IsWater(t) && (!IsShore(t) || w->wet[dot & 0x7F]); }

/* The commonest 2 x 2 cells of level floor: what a pool's floor looks like, if anything in the room says it. */
static void FindBed(const M3dWorld *w)
{
    const int cw = w->cells_w, ch = w->cells_h;
    int best = 0;
    s.bed_x = -1;
    for (int cy = 0; cy + 1 < ch; cy++)
        for (int cx = 0; cx + 1 < cw; cx++) {
            const uint16_t *a = &w->bg2[cy * cw + cx];
            int floor = 1, n = 0;
            for (int k = 0; k < 4 && floor; k++) {
                const int cell = (cy + (k >> 1)) * cw + cx + (k & 1);
                floor = !IsWater(w->tile2[cell]) && !w->moving[cell];
                for (int q = 0; q < 16 && floor; q++) {
                    const int node = ((cell / cw) * 4 + (q >> 2)) * w->nodes_w + (cell % cw) * 4 + (q & 3);
                    floor = w->ground[node] == kM3dFloor && !w->cover[node];
                }
            }
            if (!floor) continue;
            for (int y = cy; y + 1 < ch; y += 2)
                for (int x = cx & 1; x + 1 < cw; x += 2) {
                    const uint16_t *b = &w->bg2[y * cw + x];
                    n += a[0] == b[0] && a[1] == b[1] && a[cw] == b[cw] && a[cw + 1] == b[cw + 1];
                }
            if (n > best) best = n, s.bed_x = cx * 16, s.bed_y = cy * 16;
        }
}

/* The current in a cell: bit 13 of the collision word, and 8 to 15 below it say which way (everscript-vscode, docs/map-format/map_collision_mechanics.md). */
static int CurrentOf(const M3dWorld *w, int cx, int cy, float *x, float *y)
{
    static const signed char kWay[8][2] = { { 0, -10 }, { 7, -7 }, { 10, 0 }, { 7, 7 }, { -7, -7 }, { -10, 0 }, { -7, 7 }, { 0, 10 } };
    if (cx < 0 || cy < 0 || cx >= w->cells_w || cy >= w->cells_h) return 0;
    const int word = w->collision[cy * w->cells_w + cx];
    if (!(word & 0x2000) || (word & 15) < 8) return 0;
    *x = kWay[(word & 15) - 8][0], *y = kWay[(word & 15) - 8][1];
    return 1;
}

/* Smooth noise that repeats: the ripples of a current, the skin of tar. */
static void FillNoise(void)
{
    static float raw[kNoise * kNoise];
    for (int i = 0; i < kNoise * kNoise; i++) raw[i] = Chance() * 2 - 1;
    for (int i = 0; i < kNoise * kNoise; i++) {
        float sum = 0;
        for (int k = 0; k < 9; k++) sum += raw[((i / kNoise + k / 3) & (kNoise - 1)) * kNoise + ((i + k % 3) & (kNoise - 1))] * (float)((k % 3 == 1 ? 2 : 1) * (k / 3 == 1 ? 2 : 1));
        s.noise[i] = sum / 6;
    }
}

/* Smooth round the corners: between the middles of the cells that have a current. */
static void FindCurrent(const M3dWorld *w)
{
    int any = 0;
    float cx, cy;
    free(s.run), s.run = NULL;
    for (int c = 0; c < w->cells_w * w->cells_h; c++) any += (IsWater(w->tile2[c]) || IsWater(w->tile1[c])) && CurrentOf(w, c % w->cells_w, c / w->cells_w, &cx, &cy);
    if (any < 4 || !(s.run = calloc((size_t)s.w * (size_t)s.h, 2))) return;
    for (int y = 0; y < s.h; y++)
        for (int x = 0; x < s.w; x++) {
            if (!s.pool[y * s.w + x]) continue;
            const int ix = (x + 8) / 16 - 1, iy = (y + 8) / 16 - 1;
            const float tx = ((float)((x + 8) % 16) + 0.5f) / 16, ty = ((float)((y + 8) % 16) + 0.5f) / 16;
            float sx = 0, sy = 0, all = 0;
            for (int k = 0; k < 4; k++) {
                const float part = (k & 1 ? tx : 1 - tx) * (k >> 1 ? ty : 1 - ty);
                if (CurrentOf(w, ix + (k & 1), iy + (k >> 1), &cx, &cy)) sx += cx * part, sy += cy * part, all += part;
            }
            if (all > 0) s.run[2 * (y * s.w + x)] = (signed char)(sx * 10 / all), s.run[2 * (y * s.w + x) + 1] = (signed char)(sy * 10 / all);
        }
    FillNoise();
}

/* BG1 draws something in this cell. Its graphic moves, or the water's under it does. */
static int Drawn(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, int cell)
{
    int n = 0;
    for (int k = 0; k < 64; k++) n += M3dWorldDot(vram, tiles1, w->bg1[cell], k % 8 * 2, k / 8 * 2) != 0;
    return n >= 4;
}

void M3dWaterFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    const int cells = w->cells_w * w->cells_h;
    int any = 0;
    for (int i = 0; i < cells; i++) any |= IsWater(w->tile1[i]) || IsWater(w->tile2[i]);
    if (!any) { M3dWaterForget(); return; }
    const size_t n = (size_t)w->w * (size_t)w->h;
    if (!s.any || s.w != w->w || s.h != w->h) {
        M3dWaterForget();
        s.w = w->w, s.h = w->h, s.seed = 7;
        s.pool = malloc(n), s.rim = malloc(n), s.seen = calloc(n, 1), s.sunk = calloc(n, 1), s.shore = malloc(n * sizeof *s.shore);
        s.high = calloc(n, sizeof(float)), s.speed = calloc(n, sizeof(float)), s.z = calloc(n, sizeof(float));
        if (!s.pool || !s.rim || !s.seen || !s.sunk || !s.shore || !s.high || !s.speed || !s.z) { M3dWaterForget(); return; }
        s.any = 1;
    }
    memset(s.dots, 0, sizeof s.dots);
    for (int c = 0; c < cells; c++) for (int k = 0; IsWater(w->tile2[c]) && !IsShore(w->tile2[c]) && k < 64; k++) s.dots[M3dWorldDot(vram, tiles2, w->bg2[c], k % 8 * 2, k / 8 * 2)]++;
    for (int y = 0; y < s.h; y++)
        for (int x = 0; x < s.w; x++) {
            const int cell = (y >> 4) * w->cells_w + (x >> 4), i = y * s.w + x;
            const int one = w->apart || M3dSunken(w, cell) ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y), above = one && Wet(w, w->tile1[cell], one);
            const int under = IsWater(w->tile2[cell]) && (!IsShore(w->tile2[cell]) || Wet(w, w->tile2[cell], M3dWorldDot(vram, tiles2, w->bg2[cell], x, y)));
            const int open = above || (under && (!one || w->moving[cell]));     /* nothing stands here */
            s.pool[i] = (uint8_t)(above || under);
            const int node = (y / kM3dNode) * w->nodes_w + x / kM3dNode;
            const float drop = w->described && !isnan(w->said[0][node]) ? w->level[node] - w->said[0][node] : 0;
            s.sunk[i] = (uint8_t)(s.pool[i] ? M3dClamp(drop, 0, 255) : 0);
            s.shore[i] = (uint16_t)(!open ? y + 1 : y ? s.shore[i - s.w] : 0);
            const int up = y ? s.rim[i - s.w] : 0, left = x ? s.rim[i - 1] : 0, least = (up < left ? up : left) + 1;
            s.rim[i] = (uint8_t)(!s.pool[i] ? 0 : least > 255 ? 255 : least);
            if (!s.pool[i]) s.high[i] = s.speed[i] = s.z[i] = 0;
        }
    for (int i = s.w * s.h - 1; i >= 0; i--) {
        const int right = i % s.w + 1 < s.w ? s.rim[i + 1] : 0, down = i + s.w < s.w * s.h ? s.rim[i + s.w] : 0, least = (right < down ? right : down) + 1;
        if (s.rim[i] > least) s.rim[i] = (uint8_t)least;
    }
    /* What falls into a pool lands in the lowest of its cells. Only what somebody named falls: foam on a shore moves too. */
    s.falls = 0;
    for (int c = 0; c < cells && !w->tar && s.falls < kMaxFalls; c++) {
        const int below = c + w->cells_w;
        const int falls = !w->apart && IsWater(w->tile2[c]) && w->moving[c] && Drawn(w, vram, tiles1, c) && w->tile1[c] && !IsWater(w->tile1[c]);
        const int more = below < cells && IsWater(w->tile2[below]) && w->moving[below] && Drawn(w, vram, tiles1, below) && !IsWater(w->tile1[below]);
        if (falls && !more) s.fall[s.falls].x = c % w->cells_w * 16, s.fall[s.falls++].y = c / w->cells_w * 16;
    }
    s.tar = w->tar;
    if (s.tar) { memset(s.dots, 0, sizeof s.dots), s.dots[s.tar] = 1, s.bed_x = -1; FillNoise(); return; }
    FindBed(w);
    FindCurrent(w);
}

/* ---- the waves -------------------------------------------------------------------------------- */

static void Push(int x, int y, float hard)
{
    Drop *d = &s.drop[0];
    for (int i = 1; i < kDrops; i++) if (s.drop[i].age > d->age) d = &s.drop[i];
    *d = (Drop){ x, y, 0, hard };
}

void M3dWaterTouch(const M3dWorld *w, int who, float x, float row)
{
    if (!s.any || who < 0 || who >= kM3dMaxWaders) return;
    const int px = (int)x, py = (int)row, in = px >= 0 && py >= 0 && px < s.w && py < s.h && s.w == w->w && s.h == w->h && s.pool[py * s.w + px] &&
        !s.sunk[py * s.w + px] && !w->cover[(py / kM3dNode) * w->nodes_w + px / kM3dNode] && M3dWorldStands(w, px, py);
    const float dx = x - s.wader[who].x, dy = row - s.wader[who].y, far = dx * dx + dy * dy;
    if (in && s.wader[who].known && far > 0 && far < 32 * 32 && Chance() < 0.5f)
        Push(px + (int)(Chance() * 7) - 3, py + (int)(Chance() * 5) - 2, 2.6f);
    s.wader[who].x = x, s.wader[who].y = row, s.wader[who].known = in;
}

float M3dWaterWade(const M3dWorld *w, float x, float row, int sure)
{
    enum { kWade = 9 };          /* to the knees */
    const int px = (int)x, py = (int)row;
    if (!s.any || px < 0 || py < 0 || px >= s.w || py >= s.h || s.w != w->w || s.h != w->h || !s.pool[py * s.w + px]) return 0;
    const int node = (py / kM3dNode) * w->nodes_w + px / kM3dNode;
    return (w->cover[node] && w->high[node] > w->low[node] + 2) || !(sure || M3dWorldStands(w, px, py)) ? 0 : kWade;
}

/* The slope of a fall's dots says nothing about where they hit: anywhere in the cell's middle does. */
static void Falls(void)
{
    for (int i = 0; i < s.falls; i++) {
        const int x = s.fall[i].x, y = s.fall[i].y;
        if (x + 16 < s.x0 || x >= s.x1 || y + 16 < s.y0 || y >= s.y1 || Chance() > 0.30f) continue;
        Push(x + 3 + (int)(Chance() * 10), y + 2 + (int)(Chance() * 10), 1.1f + 1.7f * Chance());
    }
}

static void Drops(void)
{
    for (int i = 0; i < kDrops; i++) {
        Drop *d = &s.drop[i];
        if (!(d->hard > 0) || d->age >= kDropLife) continue;
        const float push = 0.085f * d->hard * cosf((float)d->age / kDropLife * 3.1416f);
        for (int y = d->y - 3; y <= d->y + 3; y++)
            for (int x = d->x - 3; x <= d->x + 3; x++)
                if (x >= 0 && y >= 0 && x < s.w && y < s.h && s.pool[y * s.w + x])
                    s.speed[y * s.w + x] -= push * expf(-(float)((x - d->x) * (x - d->x) + (y - d->y) * (y - d->y)) / 3.2f);
        d->age++;
    }
}

static void Rows(int band, int bands, int *from, int *to)
{
    *from = s.y0 + (s.y1 - s.y0) * band / bands, *to = s.y0 + (s.y1 - s.y0) * (band + 1) / bands;
}

/* Every pixel is pulled to its neighbours; a rim gives nothing, so waves come back from it. */
static void Pull(int band, int bands, void *unused)
{
    static const float kPull[2] = { 1, 0.5f };
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    for (int y = from; y < to; y++)
        for (int x = s.x0; x < s.x1; x++) {
            const int i = y * s.w + x;
            if (!s.pool[i]) continue;
            const float h = s.high[i], *a = s.high + i;
            float pull;
            if (s.rim[i] > 1 && s.rim[i - 1] > 1 && s.rim[i + 1] > 1)      /* all eight are water */
                pull = a[-1] + a[1] + a[-s.w] + a[s.w] + 0.5f * (a[-s.w - 1] + a[-s.w + 1] + a[s.w - 1] + a[s.w + 1]) - 6 * h;
            else {
                pull = 0;
                for (int k = 0; k < 9; k++) {
                    const int nx = x + k % 3 - 1, ny = y + k / 3 - 1;
                    if (k != 4 && nx >= 0 && ny >= 0 && nx < s.w && ny < s.h && s.pool[ny * s.w + nx]) pull += kPull[!(k & 1)] * (s.high[ny * s.w + nx] - h);
                }
            }
            s.speed[i] = (s.speed[i] + (s.tar ? kTarStiff : kStiff) * pull) * (s.tar ? kTarLoss : kLoss);
        }
}

static void Move(int band, int bands, void *unused)
{
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    for (int i = from * s.w + s.x0; from < to; from++, i = from * s.w + s.x0)
        for (int x = s.x0; x < s.x1; x++, i++) s.high[i] = (s.high[i] + s.speed[i]) * 0.9995f;
}

/* Long low waves of a light wind over the ones that were made. */
static void Breeze(int band, int bands, void *unused)
{
    static const struct { float x, y, turn, high; } kWave[kBreezes] = {
        { 0.21f, 0.13f, 0.043f, 0.080f }, { -0.11f, 0.29f, 0.052f, 0.070f }, { 0.36f, -0.17f, 0.061f, 0.048f },
        { -0.31f, -0.24f, 0.037f, 0.048f }, { 0.05f, 0.47f, 0.071f, 0.036f }, { 0.52f, 0.19f, 0.066f, 0.028f },
    };
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    for (int y = from; y < to; y++) {
        float *z = s.z + y * s.w;
        for (int x = s.x0; x < s.x1; x++) z[x] = s.high[y * s.w + x];
        for (int k = 0; k < kBreezes; k++) {
            /* A sine without a call per pixel: each is the last one turned a little. */
            const float a = kWave[k].x * (float)s.x0 + kWave[k].y * (float)y + fmodf(kWave[k].turn * (float)s.time, 6.2831853f);
            const float turn_c = cosf(kWave[k].x), turn_s = sinf(kWave[k].x);
            float now_s = kWave[k].high * sinf(a), now_c = kWave[k].high * cosf(a);
            for (int x = s.x0; x < s.x1; x++) {
                z[x] += s.sunk[y * s.w + x] ? 0.3f * now_s : now_s;      /* below its rim it lies out of the wind */
                const float next = now_s * turn_c + now_c * turn_s;
                now_c = now_c * turn_c - now_s * turn_s, now_s = next;
            }
        }
    }
}

static float Noise(float along, float across)
{
    const int a = (int)floorf(along), b = (int)floorf(across);
    const float ta = along - (float)a, tb = across - (float)b;
#define AT(i, k) s.noise[((k) & (kNoise - 1)) * kNoise + ((i) & (kNoise - 1))]
    return (AT(a, b) * (1 - ta) + AT(a + 1, b) * ta) * (1 - tb) + (AT(a, b + 1) * (1 - ta) + AT(a + 1, b + 1) * ta) * tb;
#undef AT
}

/* The ripples of a current, stretched along it. Each pattern drifts for a while and fades while the next one comes: so they can go round corners
 * and never wind up. */
static float Ripple(int x, int y)
{
    const signed char *run = &s.run[2 * (y * s.w + x)];
    const float vx = (float)run[0] / 100, vy = (float)run[1] / 100, fast = sqrtf(vx * vx + vy * vy);
    if (fast < 0.1f) return 0;
    /* Two patterns, one stretched along each axis, never turned: a turned one is torn to noise where currents meet. */
    const float level = vx * vx / (fast * fast);
    float sum = 0;
    for (int k = 0; k < 2; k++) {
        const unsigned at = s.time + (unsigned)k * kStream / 2;
        const float t = (float)(at % kStream) * kCurrent, turn = (float)((at / kStream * 2 + (unsigned)k) * 23 % kNoise), px = (float)x - t * vx, py = (float)y - t * vy;
        float now = 0;
        if (level > 0.02f) now += level * (Noise(px * 0.16f + turn, py * 0.55f + turn) + 0.5f * Noise(px * 0.33f + turn, py * 0.9f - turn));
        if (level < 0.98f) now += (1 - level) * (Noise(py * 0.16f + turn, px * 0.55f + turn) + 0.5f * Noise(py * 0.33f + turn, px * 0.9f - turn));
        sum += (1 - fabsf(2 * (float)(at % kStream) / kStream - 1)) * now;
    }
    return sum;
}

/* The same without an edge from one point of the noise to the next. */
static float Soft(float x, float y)
{
    const float a = floorf(x), b = floorf(y), ta = x - a, tb = y - b;
    return Noise(a + ta * ta * (3 - 2 * ta), b + tb * tb * (3 - 2 * tb));
}

/* The skin of tar: it hangs together in long low folds that never move, and only what was pushed shows on it. */
static void Skin(int band, int bands, void *unused)
{
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    for (int y = from; y < to; y++)
        for (int x = s.x0; x < s.x1; x++) {
            const int i = y * s.w + x;
            const float px = (float)x, py = (float)y;
            s.z[i] = s.high[i] + (s.pool[i] ? 1.1f * Soft(px * 0.035f, py * 0.05f) + 0.3f * Soft(px * 0.08f + 17, py * 0.11f + px * 0.02f + 5) : 0);
        }
}

static void Stream(int band, int bands, void *unused)
{
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    for (int y = from; y < to; y++)
        for (int x = s.x0; x < s.x1; x++) {
            const int i = y * s.w + x;
            if (s.pool[i] && (s.run[2 * i] || s.run[2 * i + 1])) s.z[i] = s.high[i] + 0.34f * Ripple(x, y);
        }
}

static float Z(int i, int beside) { return s.pool[beside] ? s.z[beside] : s.z[i]; }

int M3dWaterSlope(float x, float row, float *across, float *down)
{
    const int px = (int)x, py = (int)row, i = py * s.w + px;
    if (!s.any || px < s.x0 + 1 || py < s.y0 + 1 || px >= s.x1 - 1 || py >= s.y1 - 1 || !s.seen[i]) return 0;
    *across = (Z(i, i + 1) - Z(i, i - 1)) / 2, *down = (Z(i, i + s.w) - Z(i, i - s.w)) / 2;
    return 1;
}

/* ---- the picture of it ------------------------------------------------------------------------ */

typedef struct Painting {
    const M3dWorld *w;
    M3dModel *m;
    const uint16_t *vram;
    uint32_t tiles1, tiles2;
    float bright;                /* a fade */
    float mean[3];               /* the colour the game gives this water */
    float shallow[3], deepest[3], own[3], sky[3];      /* what this water lets through, its own colour, the sky's in it */
    uint8_t floats[128], leaves; /* colours that lie on the water and not in it: leaves; whether there are any */
    uint32_t colour[128], bed[kBed * kBed];
} Painting;

/* What stands at a map pixel; 0 where that is water, or nothing. */
static uint32_t Art(const Painting *p, int x, int y)
{
    const M3dWorld *w = p->w;
    if (x < 0 || y < 0 || x >= w->w || y >= w->h) return 0;
    const int cell = (y >> 4) * w->cells_w + (x >> 4);
    const int one = w->apart || M3dSunken(w, cell) ? 0 : M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], x, y);
    if (one && !Wet(w, w->tile1[cell], one)) return p->colour[one];
    const int two = M3dWorldDot(p->vram, p->tiles2, w->bg2[cell], x, y);
    if (one || Wet(w, w->tile2[cell], two)) return 0;
    return two ? p->colour[two] : 0;
}

/* What the game shows through the water at a map pixel; 0 for nothing. */
static uint32_t Below(const Painting *p, int x, int y)
{
    const M3dWorld *w = p->w;
    if (x < 0 || y < 0 || x >= w->w || y >= w->h) return 0;
    const int cell = (y >> 4) * w->cells_w + (x >> 4), dot = M3dSunken(w, cell) ? M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], x, y) : 0;
    return dot ? p->colour[dot] : 0;
}

static const M3dFigures *s_figures;
void M3dWaterFigures(const M3dFigures *f) { s_figures = f; }

/* The dot of someone who is mirrored at a map pixel of the water: as far below its surface as they reach above it. The rim of
 * a sunken pool hides the first rows. */
static uint32_t Figure(int x, int y, float gx, float gy)
{
    const M3dFigures *f = s_figures;
    const int i = y * s.w + x, sunk = s.sunk[i];
    if (!f) return 0;
    const int hidden = s.shore[i] && y - s.shore[i] < sunk;
    for (int k = 0; k < f->count; k++) {
        const M3dFigure *q = &f->figure[k];
        /* How high above the feet the dot is. Who stands in the water has it at the knees, not below a rim: what is under it has no mirror picture. */
        const float below = (float)y - q->feet + (q->wades > 0 ? q->wades : -2 * (float)sunk);
        if (q->wades > 0 ? below < q->wades : hidden) continue;
        if (below < -12 || below > (float)(q->y1 - q->y0) + 24) continue;
        const float reach = 14 + 0.6f * fmaxf(0, below) + (q->wades > 0 ? 0 : (float)sunk);
        const int sx = x + (int)floorf(gx * reach + 0.5f) - f->scroll_x, sy = (int)floorf(q->feet - below - gy * reach) - f->scroll_y;
        if (sx < q->x0 || sx > q->x1 || sy < q->y0 || sy > q->y1 || (float)(sy + f->scroll_y) >= q->feet) continue;
        const int o = sy * 256 + sx;
        if (f->owner[o] == q->id && f->dot[o]) return f->colour[f->dot[o]];
    }
    return 0;
}

static float Mix(float a, float b, float t) { return a + (b - a) * t; }

/* A leaf that floats at a map pixel, rocked by the waves; 0 for none. */
static uint32_t Leaf(const Painting *p, int x, int y)
{
    const M3dWorld *w = p->w;
    const int i = y * s.w + x;
    x += (int)floorf((Z(i, i + 1) - Z(i, i - 1)) * 5 + 0.5f), y += (int)floorf((Z(i, i + s.w) - Z(i, i - s.w)) * 5 + 0.5f);
    if (x < 0 || y < 0 || x >= w->w || y >= w->h) return 0;
    const int cell = (y >> 4) * w->cells_w + (x >> 4);
    const int one = IsWater(w->tile1[cell]) ? M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], x, y) : 0;
    const int dot = one ? one : IsWater(w->tile2[cell]) ? M3dWorldDot(p->vram, p->tiles2, w->bg2[cell], x, y) : 0;
    return p->floats[dot] ? p->colour[dot] : 0;
}

/* The water's own colour as the game draws it, and which colours are leaves on it: those do not count. */
static void Mean(Painting *p)
{
    memset(p->floats, 0, sizeof p->floats), p->leaves = 0;
    for (int round = 0; round < 2; round++) {
        float all = 0, sum[3] = { 0 };
        for (int i = 1; i < 128; i++) {
            if (p->floats[i]) continue;
            for (int k = 0; k < 3; k++) sum[k] += (float)s.dots[i] * (float)(p->colour[i] >> (16 - 8 * k) & 255);
            all += (float)s.dots[i];
        }
        for (int k = 0; k < 3; k++) p->mean[k] = all > 0 ? sum[k] / all : 0;
        for (int i = 1; !round && i < 128; i++) {
            const float r = (float)(p->colour[i] >> 16 & 255), g = (float)(p->colour[i] >> 8 & 255), b = (float)(p->colour[i] & 255);
            p->floats[i] = s.dots[i] && g > 1.6f * r && g > 1.3f * b && g > 1.6f * p->mean[1] + 20 * p->bright;
            p->leaves |= p->floats[i];
        }
    }
}

/* Clear water is blue, a swamp's is not: the further the game's own colour is from blue, the more everything follows it. */
static void Tint(Painting *p)
{
    static const float kShallow[3] = { 0.62f, 0.82f, 0.95f }, kDeepest[3] = { 0.34f, 0.60f, 0.86f }, kOwn[3] = { 2, 13, 30 }, kSky[3] = { 30, 44, 74 };
    const float *m = p->mean, most = fmaxf(1, fmaxf(m[0], fmaxf(m[1], m[2]))), swamp = M3dClamp((m[1] - m[2]) / most * 5, 0, 1);
    for (int k = 0; k < 3; k++) {
        const float part = m[k] / most;
        p->shallow[k] = Mix(kShallow[k], 0.35f + 0.6f * part, swamp), p->deepest[k] = Mix(kDeepest[k], 0.15f + 0.65f * part, swamp);
        p->own[k] = Mix(kOwn[k], 22 * part, swamp), p->sky[k] = Mix(kSky[k], 62 * part, swamp);
    }
}

/* Tar: nothing shows through it. It keeps the game's colour and mirrors what stands behind it, dark and unbroken. */
static uint32_t Tar(const Painting *p, int x, int y)
{
    static const float kSheen[3] = { 92, 96, 122 };
    const int i = y * s.w + x;
    const float gx = (Z(i, i + 1) - Z(i, i - 1)) / 2, gy = (Z(i, i + s.w) - Z(i, i - s.w)) / 2, from_shore = (float)(y - s.shore[i]);
    const float up = (float)s.shore[i] - 1 - from_shore * 0.85f - gy * 60;
    const uint32_t figure = Figure(x, y, gx, gy);
    const uint32_t art = figure ? figure : s.shore[i] && up < (float)s.shore[i] ? Art(p, x + (int)floorf(gx * 60 + 0.5f), (int)floorf(up)) : 0;
    const float see = figure ? 0.55f : art ? 0.42f * M3dClamp(1 - from_shore / kFar, 0, 1) : 0;
    const float sheen = M3dClamp((-gx * 0.75f - gy * 1.25f) * 5, 0, 1);
    uint32_t out = 0xFF000000u;
    for (int c = 0; c < 3; c++) {
        const int shift = 16 - 8 * c;
        float v = p->mean[c] * 0.8f;
        v = Mix(v, (float)(art >> shift & 255) * 0.8f, see);
        v += kSheen[c] * p->bright * sheen * 0.45f;
        out |= (uint32_t)M3dClamp(v, 0, 255) << shift;
    }
    return out;
}

static uint32_t Dot(const Painting *p, int x, int y)
{
    static const float kWhite[3] = { 214, 236, 255 };
    const int i = y * s.w + x, wide = s.w;
    const float gx = (Z(i, i + 1) - Z(i, i - 1)) / 2, gy = (Z(i, i + wide) - Z(i, i - wide)) / 2;
    /* A crest is a lens: it gathers light on the bed below it, a trough spreads it. */
    float lens = 0;
    if (s.rim[i] > 3) lens = (4 * s.z[i] - s.z[i - 3] - s.z[i + 3] - s.z[i - 3 * wide] - s.z[i + 3 * wide]) * 0.55f;
    const float half = M3dClamp(0.5f + lens * 4.2f, 0, 1), caustic = half * half * half * 2.4f;
    const float rim = (float)s.rim[i], deep = fminf(1, rim / kDeep), from_shore = (float)(y - s.shore[i]);
    const float dark = Mix(0.42f, 1, M3dClamp((rim - 0.5f) / 7, 0, 1)) * Mix(0.6f, 1, fminf(1, from_shore / 11));
    const int bx = x + (int)floorf(gx * 30 + 0.5f), by = y + (int)floorf(gy * 30 + 0.5f) - 2;
    const uint32_t slope = Below(p, bx, by), bed = slope ? slope : p->bed[(by & (kBed - 1)) * kBed + (bx & (kBed - 1))];
    /* The mirror: a slope of a few degrees moves what one sees in it by many pixels, more the further away it stands. */
    const float reach = 46 + from_shore * 0.9f;
    const float up = (float)s.shore[i] - 1 - from_shore * 0.85f - gy * reach;
    const uint32_t figure = Figure(x, y, gx, gy);
    const uint32_t art = figure ? figure : s.shore[i] && up < (float)s.shore[i] ? Art(p, x + (int)floorf(gx * reach + 0.5f), (int)floorf(up)) : 0;
    const float see = figure ? 1 : art ? M3dClamp(1 - from_shore / kFar, 0, 1) : 0, mirror = M3dClamp((figure ? 0.55f : 0.36f) - gy * 3.4f, figure ? 0.30f : 0.10f, 0.78f);
    const float flank = M3dClamp((-gx * 0.75f - gy * 1.25f - 0.115f) * 9, 0, 1) * 0.42f;
    const float foam = s.run && (s.run[2 * i] || s.run[2 * i + 1]) ? M3dClamp((s.z[i] - 0.13f) * 3.2f, 0, 0.6f) : 0;      /* torn off the crests */
    uint32_t out = 0xFF000000u;
    for (int c = 0; c < 3; c++) {
        const int shift = 16 - 8 * c;
        float v = (float)(bed >> shift & 255) * Mix(p->shallow[c], p->deepest[c], deep) * (0.78f + caustic * 0.85f) * dark + fmaxf(p->mean[c] * 0.55f, p->own[c] * 0.8f * p->bright) * deep;
        const float sky = fmaxf(p->mean[c], p->sky[c] * p->bright);
        v = Mix(v, Mix(sky, (float)(art >> shift & 255) * 0.92f, see), mirror);
        v = Mix(v, kWhite[c] * p->bright, flank);
        v = Mix(v, kWhite[c] * p->bright, foam);
        out |= (uint32_t)M3dClamp(v, 0, 255) << shift;
    }
    return out;
}

static void Show(int band, int bands, void *data)
{
    const Painting *p = data;
    const M3dWorld *w = p->w;
    for (int y = w->view_h * band / bands; y < w->view_h * (band + 1) / bands; y++)
        for (int x = 0; x < w->view_w; x++) {
            const int rx = x + w->x, ry = y + w->y, i = ry * s.w + rx, cell = (ry >> 4) * w->cells_w + (rx >> 4);
            const size_t o = (size_t)y * (size_t)w->view_w + (size_t)x;
            s.seen[i] = 0;
            if (!s.pool[i] || (s.tar && s.rim[i] < 2)) continue;       /* the last dots of tar keep the game's edge */
            uint32_t *over = &p->m->texture[1].argb[o], *under = &p->m->texture[0].argb[o];
            if (M3dSunken(w, cell)) *over = 0;
            const int above = *over && Wet(w, w->tile1[cell], w->tile1[cell] == &kM3dShoreTile ? M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], rx, ry) : 0);
            s.seen[i] = (uint8_t)(above || !*over);
            /* Near its edge the field has no neighbours: it stays as it is drawn. */
            if (rx < 3 || ry < 3 || rx >= s.w - 3 || ry >= s.h - 3) continue;
            if (w->view == kM3dGrid && (!(rx & 15) || !(ry & 15))) continue;      /* its lines stay */
            const uint32_t leaf = p->leaves ? Leaf(p, rx, ry) : 0, c = leaf ? leaf : s.tar ? Tar(p, rx, ry) : Dot(p, rx, ry);
            if (above) *over = c;
            if (IsWater(w->tile2[cell])) *under = c;
        }
}

void M3dWaterPaint(const M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    if (!s.any || w->w != s.w || w->h != s.h) return;
    s.x0 = w->x > kMargin ? w->x - kMargin : 0, s.y0 = w->y > kMargin ? w->y - kMargin : 0;
    s.x1 = w->x + w->view_w + kMargin < s.w ? w->x + w->view_w + kMargin : s.w;
    s.y1 = w->y + w->view_h + kMargin < s.h ? w->y + w->view_h + kMargin : s.h;
    s.time++;
    Falls();
    for (int k = 0; k < kSteps; k++) { Drops(); M3dParallel(Pull, NULL); M3dParallel(Move, NULL); }
    M3dParallel(s.tar ? Skin : Breeze, NULL);
    if (s.run) M3dParallel(Stream, NULL);

    static Painting p;
    p.w = w, p.m = m, p.vram = vram, p.tiles1 = tiles1, p.tiles2 = tiles2, p.bright = (float)c->brightness[31] / 255;
    for (int i = 0; i < 128; i++) {
        const uint16_t v = c->cgram[i];
        p.colour[i] = 0xFF000000u | (uint32_t)c->brightness[v & 31] << 16 | (uint32_t)c->brightness[v >> 5 & 31] << 8 | c->brightness[v >> 10 & 31];
    }
    Mean(&p);
    Tint(&p);
    for (int y = 0; y < kBed; y++)
        for (int x = 0; x < kBed; x++) p.bed[y * kBed + x] = s.bed_x < 0 ? 0xFF303830u : Art(&p, s.bed_x + x, s.bed_y + y);
    M3dParallel(Show, &p);
}
