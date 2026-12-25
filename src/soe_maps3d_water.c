/*
 * 3D maps, living water (docs/renderer/water.md).
 *
 * A pool is a height field, one height per map pixel: its waves run, meet and come back from the rim. What the game draws as
 * falling into it (animated BG1 over it) and whoever moves in it push it. Each dot then shows three things:
 *   the bed      the room's commonest floor, bent by the slope, and brighter where the waves bundle the light: a net of it, that a light
 *                wind's waves throw, and rings where something made waves;
 *   the mirror   what stands north of the pool, upside down and broken by the same slope;
 *   the glint    of the light itself, in soe_maps3d_light.c, which asks for the slope.
 * Where the game's current carries whoever stands in the water, it streams: long ripples and foam run along at the current's own speed.
 */
#include "soe_maps3d_water.h"
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kPriority = 0x2000, kSoftNet = 6, kSteps = 3, kBed = 32, kWaves = 256, kNet = 128, kNets = 32, kNetHold = 18 /* frames a picture of the net stays */, kMaxFalls = 32, kDrops = 160, kDropLife = 11, kMargin = 24, kNoise = 64, kStream = 32 /* frames one drift lasts */ };
#define kStiff 0.085f            /* how fast waves run */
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
    uint8_t *beach;              /* the same to the nearest edge one sees: sand and rocks may lie over the pool */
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
    float murk;                  /* 0 to 1: how far the water is slime, which one cannot see through */
} s;

/* What sort of water a place has. breeze: how high the wind's waves are; net: how clear the light on the bed is; loss: what a step leaves of a wave;
 * foam: swell that breaks on the shore; mirror: added to what it shows of what stands behind it. */
typedef struct Sort { float breeze, net, loss, foam, mirror; } Sort;
static Sort SortOf(int room)
{
    switch (M3dPlaceOf(room)) {
    case kPlaceCoast: return (Sort){ 0.62f, 1, 0.965f, 1, -0.08f };
    case kPlaceSwamp: case kPlaceBog: return (Sort){ 0.22f, 0.25f, 0.945f, 0, 0.12f };            /* thick and still, a dark mirror */
    case kPlaceCave: case kPlaceDamp: case kPlaceHall: case kPlaceStation: case kPlaceDome: return (Sort){ 0.17f, 0.50f, 0.968f, 0, 0.08f };     /* no wind gets there */
    case kPlaceForest: case kPlaceCastle: return (Sort){ 0.38f, 0.45f, 0.964f, 0.35f, 0.05f };
    default: return (Sort){ 0.42f, 0.9f, 0.966f, 0, 0 };
    }
}
static Sort s_sort;
static void FillWaves(void);

static float Chance(void) { s.seed = s.seed * 1664525u + 1013904223u; return (float)(s.seed >> 8) / 16777216.0f; }

void M3dWaterForget(void)
{
    free(s.pool); free(s.high); free(s.speed); free(s.z); free(s.rim); free(s.beach); free(s.shore); free(s.seen); free(s.sunk); free(s.run);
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
        s.pool = malloc(n), s.rim = malloc(n), s.beach = malloc(n), s.seen = calloc(n, 1), s.sunk = calloc(n, 1), s.shore = malloc(n * sizeof *s.shore);
        s.high = calloc(n, sizeof(float)), s.speed = calloc(n, sizeof(float)), s.z = calloc(n, sizeof(float));
        if (!s.pool || !s.rim || !s.beach || !s.seen || !s.sunk || !s.shore || !s.high || !s.speed || !s.z) { M3dWaterForget(); return; }
        s.any = 1;
    }
    memset(s.dots, 0, sizeof s.dots);
    for (int c = 0; c < cells; c++) for (int k = 0; IsWater(w->tile2[c]) && !IsShore(w->tile2[c]) && k < 64; k++) s.dots[M3dWorldDot(vram, tiles2, w->bg2[c], k % 8 * 2, k / 8 * 2)]++;
    /* Pixels to the edge. The room's border is none: the water goes on there. */
    for (int y = 0; y < s.h; y++)
        for (int x = 0; x < s.w; x++) {
            const int cell = (y >> 4) * w->cells_w + (x >> 4), i = y * s.w + x;
            const int on = w->apart || M3dSunken(w, cell) ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y), one = on == w->backing[cell] ? 0 : on, above = one && Wet(w, w->tile1[cell], one);
            const int under = IsWater(w->tile2[cell]) && (!IsShore(w->tile2[cell]) || Wet(w, w->tile2[cell], M3dWorldDot(vram, tiles2, w->bg2[cell], x, y)));
            const int open = above || (under && (!one || w->moving[cell]));     /* nothing stands here */
            s.pool[i] = (uint8_t)(above || under);
            const int node = (y / kM3dNode) * w->nodes_w + x / kM3dNode;
            const float drop = w->described && !isnan(w->said[0][node]) ? w->level[node] - w->said[0][node] : 0;
            s.sunk[i] = (uint8_t)(s.pool[i] ? M3dClamp(drop, 0, 255) : 0);
            s.shore[i] = (uint16_t)(!open ? y + 1 : y ? s.shore[i - s.w] : 0);
            const int up = y ? s.rim[i - s.w] : 255, left = x ? s.rim[i - 1] : 255, least = (up < left ? up : left) + 1;
            s.rim[i] = (uint8_t)(!s.pool[i] ? 0 : least > 255 ? 255 : least);
            const int by = y ? s.beach[i - s.w] : 255, at = x ? s.beach[i - 1] : 255, near = (by < at ? by : at) + 1;
            s.beach[i] = (uint8_t)(!open ? 0 : near > 255 ? 255 : near);
            if (!s.pool[i]) s.high[i] = s.speed[i] = s.z[i] = 0;
        }
    for (int i = s.w * s.h - 1; i >= 0; i--) {
        const int right = i % s.w + 1 < s.w ? s.rim[i + 1] : 255, down = i + s.w < s.w * s.h ? s.rim[i + s.w] : 255, least = (right < down ? right : down) + 1;
        if (s.rim[i] > least) s.rim[i] = (uint8_t)least;
        const int at = i % s.w + 1 < s.w ? s.beach[i + 1] : 255, by = i + s.w < s.w * s.h ? s.beach[i + s.w] : 255, near = (at < by ? at : by) + 1;
        if (s.beach[i] > near) s.beach[i] = (uint8_t)near;
    }
    /* What falls into a pool lands in the lowest of its cells. Only what somebody named falls: foam on a shore moves too. And it moves itself: a lily or a
     * reed stands still on water that moves, and once threw rings all over the river. */
    s.falls = 0;
    for (int c = 0; c < cells && !w->tar && s.falls < kMaxFalls; c++) {
        const int below = c + w->cells_w;
        const int falls = !w->apart && IsWater(w->tile2[c]) && M3dMoves(tiles1, w->bg1[c]) && Drawn(w, vram, tiles1, c) && w->tile1[c] && !IsWater(w->tile1[c]);
        const int more = below < cells && IsWater(w->tile2[below]) && M3dMoves(tiles1, w->bg1[below]) && Drawn(w, vram, tiles1, below) && !IsWater(w->tile1[below]);
        if (falls && !more) s.fall[s.falls].x = c % w->cells_w * 16, s.fall[s.falls++].y = c / w->cells_w * 16;
    }
    s.tar = w->tar;
    FillNoise();
    if (s.tar) { memset(s.dots, 0, sizeof s.dots), s.dots[s.tar] = 1, s.bed_x = -1; return; }
    s_sort = SortOf(w->room);
    FillWaves();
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

int M3dWaterDrop(float x, float row, float hard)
{
    const int px = (int)x, py = (int)row;
    if (!s.any || x < 0 || row < 0 || px >= s.w || py >= s.h || !s.pool[py * s.w + px] || !s.seen[py * s.w + px]) return 0;
    Push(px, py, hard);
    return 1;
}

void M3dWaterTouch(const M3dWorld *w, int who, float x, float row)
{
    if (!s.any || who < 0 || who >= kM3dMaxWaders) return;
    const int px = (int)x, py = (int)row, in = px >= 0 && py >= 0 && px < s.w && py < s.h && s.w == w->w && s.h == w->h && s.pool[py * s.w + px] &&
        !s.sunk[py * s.w + px] && !w->cover[(py / kM3dNode) * w->nodes_w + px / kM3dNode] && M3dWorldStands(w, px, py);
    const float dx = x - s.wader[who].x, dy = row - s.wader[who].y, far = dx * dx + dy * dy;
    if (in && s.wader[who].known && far > 0 && far < 32 * 32) {
        /* The water piles up before them and falls in behind: at their speed that is a bow wave. And a splash now and then. */
        const float fast = sqrtf(far), hard = (s.tar ? 0.05f : 0.10f) * fminf(fast, 3);
        for (int j = -5; j <= 5; j++)
            for (int i = -5; i <= 5; i++)
                if (px + i >= 0 && py + j >= 0 && px + i < s.w && py + j < s.h && s.pool[(py + j) * s.w + px + i])
                    s.speed[(py + j) * s.w + px + i] += hard * ((float)i * dx + (float)j * dy) / fast * 0.4f * expf(-(float)(i * i + j * j) / 7);
        if (Chance() < 0.22f) Push(px + (int)(Chance() * 7) - 3, py + (int)(Chance() * 5) - 2, 2.2f);
    } else if (in && !s.tar && Chance() < 0.012f) Push(px, py, 0.9f);        /* nobody stands quite still */
    s.wader[who].x = x, s.wader[who].y = row, s.wader[who].known = in;
}

/* Planks lie over the water here: BG1 covers much of what is round the feet. Flush with the water a bridge has no height that would say so. */
static int OnDeck(const M3dWorld *w, int gx, int gy)
{
    enum { kReach = 2, kMuch = 10 };        /* nodes: 5 by 5 */
    int covered = 0;
    for (int y = gy - kReach; y <= gy + kReach; y++)
        for (int x = gx - kReach; x <= gx + kReach; x++) covered += x >= 0 && y >= 0 && x < w->nodes_w && y < w->nodes_h && w->cover[y * w->nodes_w + x];
    return covered >= kMuch;
}

float M3dWaterWade(const M3dWorld *w, float x, float row, int sure)
{
    enum { kWade = 9 };          /* to the knees */
    const int px = (int)x, py = (int)row;
    if (!s.any || px < 0 || py < 0 || px >= s.w || py >= s.h || s.w != w->w || s.h != w->h || !s.pool[py * s.w + px]) return 0;
    const int node = (py / kM3dNode) * w->nodes_w + px / kM3dNode;
    return (w->cover[node] && w->high[node] > w->low[node] + 2) || OnDeck(w, px / kM3dNode, py / kM3dNode) || !(sure || M3dWorldStands(w, px, py)) ? 0 : kWade;
}

/* The slope of a fall's dots says nothing about where they hit: anywhere in the cell's middle does. */
static void Falls(void)
{
    for (int i = 0; i < s.falls; i++) {
        const int x = s.fall[i].x, y = s.fall[i].y;
        if (x + 16 < s.x0 || x >= s.x1 || y + 16 < s.y0 || y >= s.y1 || Chance() > 0.30f) continue;
        Push(x + 3 + (int)(Chance() * 10), y + 2 + (int)(Chance() * 10), (1.1f + 1.7f * Chance()) * (1 - 0.65f * s_sort.foam));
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
            if (s.rim[i] > 1 && x && y && x + 1 < s.w && y + 1 < s.h && s.rim[i - 1] > 1 && s.rim[i + 1] > 1)      /* all eight are water */
                pull = a[-1] + a[1] + a[-s.w] + a[s.w] + 0.5f * (a[-s.w - 1] + a[-s.w + 1] + a[s.w - 1] + a[s.w + 1]) - 6 * h;
            else {
                pull = 0;
                for (int k = 0; k < 9; k++) {
                    const int nx = x + k % 3 - 1, ny = y + k / 3 - 1;
                    if (k != 4 && nx >= 0 && ny >= 0 && nx < s.w && ny < s.h && s.pool[ny * s.w + nx]) pull += kPull[!(k & 1)] * (s.high[ny * s.w + nx] - h);
                }
            }
            s.speed[i] = (s.speed[i] + (s.tar ? kTarStiff : kStiff) * pull) * (s.tar ? kTarLoss : s_sort.loss);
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

/* ---- the wind's waves, and the light they throw on the bed ---- */

static float s_long[kWaves * kWaves], s_short[kWaves * kWaves];       /* two fields of waves that repeat; no two crests alike */
static uint8_t s_net[kNets][kNet * kNet];                             /* the light on the bed, 64 is as much as without waves; the pictures go round */

typedef struct Ripples { int x, y, turn; float high, start; } Ripples;

/* `high` against `x` and `y` waves in the field, from the sum of its waves. */
static void Sum(float *out, const Ripples *r, int n)
{
    for (int i = 0; i < kWaves * kWaves; i++) out[i] = 0;
    for (int k = 0; k < n; k++)
        for (int y = 0; y < kWaves; y++) {
            const float step = 6.2831853f * (float)r[k].x / kWaves, a = 6.2831853f * (float)(r[k].y * y % kWaves) / kWaves + r[k].start, cs = cosf(step), sn = sinf(step);
            float now_s = r[k].high * sinf(a), now_c = r[k].high * cosf(a);
            for (int x = 0; x < kWaves; x++) {
                out[y * kWaves + x] += now_s;
                const float next = now_s * cs + now_c * sn;
                now_c = now_c * cs - now_s * sn, now_s = next;
            }
        }
}

/* Waves with the wind and a good part to either side of it; the slope of all together comes to `steep`. */
static void Field(float *out, float least, float most, float steep)
{
    enum { kMany = 30 };
    Ripples r[kMany];
    float sum = 0;
    for (int k = 0; k < kMany; k++) {
        const float f = least + (most - least) * Chance(), way = 0.35f + (Chance() + Chance() + Chance() - 1.5f) * 1.5f;
        r[k] = (Ripples){ (int)lroundf(f * cosf(way)), (int)lroundf(f * sinf(way)), 0, 1 / (f + 2), 6.2831853f * Chance() };
        const float slope = r[k].high * 6.2831853f * f / kWaves;
        sum += slope * slope / 2;
    }
    for (int k = 0; k < kMany; k++) r[k].high *= steep / sqrtf(sum);
    Sum(out, r, kMany);
}

/* The net: rays through a small field of waves, bent by its slopes, counted where they meet the bed. */
static Ripples s_lens[14];
static void Net(int band, int bands, void *unused)
{
    static const float kFocus = 1.05f;
    (void)unused;
    float *room = malloc((2 * kNet * kNet + 4 * kNet) * sizeof(float));
    if (!room) return;
    float *hit = room, *soft = hit + kNet * kNet, *gx = soft + kNet * kNet, *gy = gx + 2 * kNet;
    for (int f = kNets * band / bands; f < kNets * (band + 1) / bands; f++) {
        memset(hit, 0, kNet * kNet * sizeof *hit);
        for (int v = 0; v < 2 * kNet; v++) {
            memset(gx, 0, 4 * kNet * sizeof *gx);
            for (int k = 0; k < 14; k++) {
                const Ripples *r = &s_lens[k];
                const float step = 3.14159265f * (float)r->x / kNet, a = 3.14159265f * (float)(r->y * v) / kNet + 6.2831853f * (float)(r->turn * f) / kNets + r->start, cs = cosf(step), sn = sinf(step);
                float now_s = r->high * sinf(a), now_c = r->high * cosf(a);
                for (int u = 0; u < 2 * kNet; u++) {
                    gx[u] += now_c * (float)r->x, gy[u] += now_c * (float)r->y;
                    const float next = now_s * cs + now_c * sn;
                    now_c = now_c * cs - now_s * sn, now_s = next;
                }
            }
            for (int u = 0; u < 2 * kNet; u++) {
                const float x = (float)u * 0.5f + kFocus * gx[u] + kNet, y = (float)v * 0.5f + kFocus * gy[u] + kNet;
                const int ix = (int)x, iy = (int)y;
                const float tx = x - (float)ix, ty = y - (float)iy;
#define HIT(i, j) hit[((iy + (j)) & (kNet - 1)) * kNet + ((ix + (i)) & (kNet - 1))]
                HIT(0, 0) += (1 - tx) * (1 - ty), HIT(1, 0) += tx * (1 - ty), HIT(0, 1) += (1 - tx) * ty, HIT(1, 1) += tx * ty;
#undef HIT
            }
        }
        /* Seen from above through a moving surface its lines are broad and soft: sharp ones drew the eye wherever there was water. */
        for (int pass = 0; pass < kSoftNet; pass++) {
            for (int i = 0; i < kNet * kNet; i++) {
                const int x = i & (kNet - 1), y = i / kNet, l = (x - 1) & (kNet - 1), r = (x + 1) & (kNet - 1), u = ((y - 1) & (kNet - 1)) * kNet, d = ((y + 1) & (kNet - 1)) * kNet;
                soft[i] = 0.4f * hit[i] + 0.15f * (hit[y * kNet + l] + hit[y * kNet + r] + hit[u + x] + hit[d + x]);
            }
            float *swap = hit;
            hit = soft, soft = swap;
        }
        for (int i = 0; i < kNet * kNet; i++) s_net[f][i] = (uint8_t)M3dClamp(hit[i] / 4 * 64, 0, 255);      /* four rays a dot */
    }
    free(room);
}

static void FillWaves(void)
{
    static int done;
    if (done) return;
    done = 1;
    const uint32_t seed = s.seed;
    s.seed = 20;
    Field(s_long, 4, 11, 0.026f), Field(s_short, 12, 30, 0.024f);
    float bent = 0;
    for (int k = 0; k < 14; k++) {
        const float f = 3 + 6 * Chance(), way = 6.2831853f * Chance();
        s_lens[k] = (Ripples){ (int)lroundf(f * cosf(way)), (int)lroundf(f * sinf(way)), Chance() < 0.5f ? 1 : f > 6 ? 2 : -1, 1 / (f * f), 6.2831853f * Chance() };
        const float curve = s_lens[k].high * f * f * 6.2831853f / kNet;
        bent += curve * curve / 2;
    }
    for (int k = 0; k < 14; k++) s_lens[k].high /= sqrtf(bent);
    M3dParallel(Net, NULL);
    s.seed = seed;
}

/* How much light the net throws on the bed at a map pixel, 1 is what falls on it without waves. Two nets of different size take turns from place to
 * place, or one would see that they repeat. */
static float Noise(float along, float across);
static float NetAt(int x, int y)
{
    const unsigned t = s.time, f = t / kNetHold, g = (t + kNetHold * 11) / (kNetHold + 3);
    const float part = (float)(t % kNetHold) / kNetHold, part2 = (float)((t + kNetHold * 11) % (kNetHold + 3)) / (kNetHold + 3), two = M3dClamp(0.5f + 2.2f * Noise((float)x * 0.031f, (float)y * 0.031f), 0, 1);
    const int a = (y & (kNet - 1)) * kNet + (x & (kNet - 1)), b = ((x * 3 / 4 + 37) & (kNet - 1)) * kNet + ((y * 3 / 4 + 91) & (kNet - 1));
    float net = 0;
    if (two < 1) net += (1 - two) * ((float)s_net[f % kNets][a] * (1 - part) + (float)s_net[(f + 1) % kNets][a] * part);
    if (two > 0) net += two * ((float)s_net[g % kNets][b] * (1 - part2) + (float)s_net[(g + 1) % kNets][b] * part2);
    return net / 64;
}

/* The two fields drift over the pool at their own speeds, the long one a second time across it: what comes of it never looks the same. */
static void Breeze(int band, int bands, void *unused)
{
    static const struct { float x, y, much; } kWay[3] = { { 0.17f, 0.07f, 1 }, { -0.07f, 0.13f, 0.7f }, { 0.10f, -0.04f, 1 } };
    int from, to;
    (void)unused;
    Rows(band, bands, &from, &to);
    const float high = s_sort.breeze * (1 + 0.6f * M3dSkyNow()->storm + 0.3f * M3dSkyNow()->rain);
    for (int y = from; y < to; y++) {
        float *z = s.z + y * s.w;
        const uint8_t *sunk = s.sunk + y * s.w;
        for (int x = s.x0; x < s.x1; x++) z[x] = s.high[y * s.w + x];
        for (int k = 0; k < 3; k++) {
            const float *f = k == 2 ? s_short : s_long, ox = fmodf(kWay[k].x * (float)s.time, kWaves), oy = fmodf(kWay[k].y * (float)s.time, kWaves);
            const float ax = floorf(-ox), ay = floorf(-oy), tx = -ox - ax, ty = -oy - ay, much = kWay[k].much * high;
            const float w00 = (1 - tx) * (1 - ty) * much, w10 = tx * (1 - ty) * much, w01 = (1 - tx) * ty * much, w11 = tx * ty * much;
            const int ix = (int)ax + 4 * kWaves, iy = y + (int)ay + 4 * kWaves;
            for (int x = s.x0; x < s.x1; x++) {
                int a = (x + ix) & (kWaves - 1), b = iy & (kWaves - 1), c = (a + 1) & (kWaves - 1), d = (b + 1) & (kWaves - 1);
                const float v = k == 1 ? w00 * f[a * kWaves + b] + w10 * f[c * kWaves + b] + w01 * f[a * kWaves + d] + w11 * f[c * kWaves + d]
                                       : w00 * f[b * kWaves + a] + w10 * f[b * kWaves + c] + w01 * f[d * kWaves + a] + w11 * f[d * kWaves + c];
                z[x] += sunk[x] ? 0.3f * v : v;                  /* below its rim it lies out of the wind */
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

float M3dWaterShine(void) { return 1 - 0.8f * s.murk; }

int M3dWaterSlope(float x, float row, float *across, float *down)
{
    if (!s.any) return 0;
    /* Past the border the room goes on mirrored. */
    const int west = x < 0, east = x >= (float)s.w, north = row < 0, south = row >= (float)s.h;
    int px = (int)(west ? -x : east ? 2 * (float)s.w - 1 - x : x), py = (int)(north ? -row : south ? 2 * (float)s.h - 1 - row : row);
    if (px < 0 || py < 0 || px >= s.w || py >= s.h || !s.seen[py * s.w + px]) return 0;
    px = px < 1 ? 1 : px > s.w - 2 ? s.w - 2 : px, py = py < 1 ? 1 : py > s.h - 2 ? s.h - 2 : py;
    if (px <= s.x0 || py <= s.y0 || px >= s.x1 - 1 || py >= s.y1 - 1) return s.x1 > s.x0 ? *across = *down = 0, 1 : 0;
    const int i = py * s.w + px;
    *across = (Z(i, i + 1) - Z(i, i - 1)) / 2 * (west || east ? -1 : 1), *down = (Z(i, i + s.w) - Z(i, i - s.w)) / 2 * (north || south ? -1 : 1);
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
    const uint8_t *seen;         /* per cell: it is in the picture */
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
 * a sunken pool hides the first rows. `clear`: past the room's border its picture goes on mirrored, and a second Boy hung in the water there: near
 * the border he fades. */
static uint32_t Figure(int x, int y, float gx, float gy, float *clear)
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
        if (f->owner[o] != q->id || !f->dot[o]) continue;
        const int middle = (q->x0 + q->x1) / 2 + f->scroll_x, border = middle < s.w - middle ? middle : s.w - middle;
        *clear = M3dClamp((float)(border - 36) / 24, 0, 1);
        return *clear > 0 ? f->colour[f->dot[o]] : 0;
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
    float clear = 1;
    const uint32_t figure = Figure(x, y, gx, gy, &clear);
    const uint32_t art = figure ? figure : s.shore[i] && up < (float)s.shore[i] ? Art(p, x + (int)floorf(gx * 60 + 0.5f), (int)floorf(up)) : 0;
    const float see = figure ? 0.55f * clear : art ? 0.42f * M3dClamp(1 - from_shore / kFar, 0, 1) : 0;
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

/* Swell on a shore: every few seconds a low crest comes in, breaks into foam and runs out in a thin line that stays a while. */
static float Swell(int x, int y, float rim)
{
    if (rim > 26) return 0;
    const float far = 0.9f * Noise((float)x * 0.045f, (float)y * 0.045f), torn = Noise((float)x * 0.21f + (float)s.time * 0.006f, (float)y * 0.21f) + 0.6f * Noise((float)x * 0.47f, (float)y * 0.47f + (float)s.time * 0.01f);
    const float t = (float)s.time / 460 + 0.45f * far, part = t - floorf(t), at = 24 * (1 - part) * (1 - part) - 1, off = rim - at;
    /* Steep towards the shore, a veil of foam behind. */
    const float crest = off < 0 ? expf(-off * off / 1.6f) : expf(-off / (2 + 5 * part)), grown = M3dSmoothstep(part * 1.7f) * (1 - M3dSmoothstep((part - 0.86f) / 0.14f));
    const float edge = 0.80f * expf(-(rim - 1) / (1.2f + 1.6f * grown)) * M3dClamp(0.70f + 0.8f * torn, 0, 1);
    return M3dClamp(crest * grown * M3dClamp(0.62f + 1.2f * torn, 0, 1) + edge, 0, 1);
}

/* The floor it copies may be a step or a slab with a shaded edge: repeated, that is a line right across the pool at every 32nd pixel. What a whole row or a
 * whole column has more or less than the rest is taken away; the grain stays. */
static void Even(uint32_t *bed)
{
    for (int c = 0; c < 3; c++) {
        const int shift = 16 - 8 * c;
        float row[kBed] = { 0 }, column[kBed] = { 0 }, all = 0;
        for (int i = 0; i < kBed * kBed; i++) {
            const float v = (float)(bed[i] >> shift & 255);
            row[i / kBed] += v / kBed, column[i % kBed] += v / kBed, all += v / (kBed * kBed);
        }
        for (int i = 0; i < kBed * kBed; i++) {
            const float v = (float)(bed[i] >> shift & 255), even = v - row[i / kBed] - column[i % kBed] + 2 * all;
            bed[i] = (bed[i] & ~(255u << shift)) | (uint32_t)M3dClamp(all + (even - all) * 0.8f, 0, 255) << shift;
        }
    }
}

/* The game's own dot of slime, softened: its scales are what one sees of it. */
static float Scales(const Painting *p, int x, int y, int shift)
{
    float sum = 0;
    for (int k = 0; k < 4; k++) {
        const int px = x + (k & 1) * 2 - 1, py = y + (k >> 1) * 2 - 1;      /* `Show` keeps three pixels from the border */
        const int cell = (py >> 4) * p->w->cells_w + (px >> 4);
        const int one = IsWater(p->w->tile1[cell]) ? M3dWorldDot(p->vram, p->tiles1, p->w->bg1[cell], px, py) : 0;
        const int two = one ? one : IsWater(p->w->tile2[cell]) ? M3dWorldDot(p->vram, p->tiles2, p->w->bg2[cell], px, py) : 0;
        sum += two ? (float)(p->colour[two] >> shift & 255) : p->mean[2 - shift / 8];
    }
    return sum / 4;
}

static uint32_t Dot(const Painting *p, int x, int y)
{
    static const float kWhite[3] = { 214, 236, 255 }, kAbyss[3] = { 0.50f, 0.66f, 0.80f };
    const int i = y * s.w + x, wide = s.w;
    const float gx = (Z(i, i + 1) - Z(i, i - 1)) / 2, gy = (Z(i, i + wide) - Z(i, i - wide)) / 2;
    /* A crest is a lens: it gathers light on the bed below it, a trough spreads it. */
    float lens = 0;
    if (s.rim[i] > 3) lens = s.run ? (4 * s.z[i] - s.z[i - 3] - s.z[i + 3] - s.z[i - 3 * wide] - s.z[i + 3 * wide]) * 0.55f
                                         : (4 * s.high[i] - s.high[i - 3] - s.high[i + 3] - s.high[i - 3 * wide] - s.high[i + 3 * wide]) * 0.55f;      /* waves something made; the wind's have the net */
    const float half = M3dClamp(0.5f + lens * 4.2f, 0, 1), rings = half * half * half * 2.4f - 0.30f;
    const float rim = (float)(s_sort.foam > 0 ? s.beach[i] : s.rim[i]), deep = fminf(1, rim / kDeep), abyss = M3dSmoothstep((rim - 10) / 70), from_shore = (float)(y - s.shore[i]);
    const float dark = Mix(s_sort.foam > 0 ? 0.80f : 0.42f, 1, M3dClamp((rim - 0.5f) / 7, 0, 1)) * Mix(s_sort.foam > 0 ? 0.85f : 0.6f, 1, fminf(1, from_shore / 11));
    const int bx = x + (int)floorf(gx * 30 + 0.5f), by = y + (int)floorf(gy * 30 + 0.5f) - 2;
    const uint32_t slope = Below(p, bx, by), bed = slope ? slope : p->bed[(by & (kBed - 1)) * kBed + (bx & (kBed - 1))];
    /* The net is of the shallows; and wind that comes and goes over deep water makes broad patches of it a little lighter and darker, without an edge. */
    const float shallow = 1 - M3dSmoothstep((rim - 6) / 50), wind = Soft((float)x * 0.013f + (float)s.time * 0.0009f, (float)y * 0.024f - (float)s.time * 0.0006f) + 0.6f * Soft((float)x * 0.031f - (float)s.time * 0.0012f + 9, (float)y * 0.055f + 5);
    const float net = NetAt(x + (int)floorf(gx * 46 + 0.5f), y + (int)floorf(gy * 46 + 0.5f)) - 0.95f, light = 0.97f + s_sort.net * (0.30f + 0.70f * shallow) * 0.34f * M3dClamp(net, -0.45f, 1.4f) + 0.40f * fmaxf(rings, -0.2f) + 0.07f * wind;
    /* The mirror: a slope of a few degrees moves what one sees in it by many pixels, more the further away it stands. */
    const float reach = 30 + from_shore * 0.6f;
    /* The shore it stands on is looked for where the slope leads to, or its picture would end in a straight line. */
    const int aside = (int)floorf(gx * reach * 1.6f + 0.5f), there = x + aside >= 0 && x + aside < wide && s.pool[i + aside] ? i + aside : i, shore = s.shore[there];
    const float off = (float)(y - shore), up = (float)shore - 1 - off * 0.85f - gy * reach;
    float clear = 1;
    const uint32_t figure = Figure(x, y, gx, gy, &clear);
    const uint32_t art = figure ? figure : shore && up < (float)shore ? Art(p, x + (int)floorf(gx * reach + 0.5f), (int)floorf(up)) : 0;
    const float see = figure ? clear : art ? M3dClamp(1 - off / (kFar * (1 - 0.65f * s_sort.foam)), 0, 1) : 0, mirror = M3dClamp((figure ? 0.50f : 0.32f) + s_sort.mirror - gy * 2.4f, figure ? 0.30f : 0.10f, 0.70f) * (1 - 0.75f * s.murk);
    const float flank = M3dSmoothstep((-gx * 0.75f - gy * 1.25f - 0.03f) * 7) * 0.15f * (1 - 0.8f * s.murk);
    const float foam = s.run && (s.run[2 * i] || s.run[2 * i + 1]) ? M3dClamp((s.z[i] - 0.13f) * 3.2f, 0, 0.6f)      /* torn off the crests */
                     : s_sort.foam > 0 && !s.sunk[i] ? 0.66f * s_sort.foam * Swell(x, y, rim) : 0, white = foam * (1 - 0.8f * s.murk);
    uint32_t out = 0xFF000000u;
    for (int c = 0; c < 3; c++) {
        const int shift = 16 - 8 * c;
        float v = (float)(bed >> shift & 255) * Mix(p->shallow[c], p->deepest[c], deep) * Mix(1, kAbyss[c], abyss) * light * dark + fmaxf(p->mean[c] * 0.55f, p->own[c] * 0.8f * p->bright) * deep;
        if (s.murk > 0) v = Mix(v, 0.85f * Mix(p->mean[c], Scales(p, x, y, shift), 0.75f) * Mix(1, light, 0.5f) * Mix(1, dark, 0.6f), s.murk);
        const float sky = fmaxf(p->mean[c], p->sky[c] * p->bright);
        v = Mix(v, Mix(sky, (float)(art >> shift & 255) * 0.92f, see), mirror);
        v = Mix(v, kWhite[c] * p->bright, flank);
        v = Mix(v, kWhite[c] * p->bright, white);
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
            if (!(rx & 15) && !p->seen[cell]) { x += 15; continue; }
            const size_t o = (size_t)y * (size_t)w->view_w + (size_t)x;
            s.seen[i] = 0;
            if (!s.pool[i] || (s.tar && s.rim[i] < 2)) continue;       /* the last dots of tar keep the game's edge */
            uint32_t *over = &p->m->texture[1].argb[o], *under = &p->m->texture[0].argb[o];
            if (M3dSunken(w, cell)) *over = 0;
            const int above = *over && Wet(w, w->tile1[cell], w->tile1[cell] == &kM3dShoreTile ? M3dWorldDot(p->vram, p->tiles1, w->bg1[cell], rx, ry) : 0);
            s.seen[i] = (uint8_t)(above || !*over);
            /* At the room's border the field has no neighbours: it goes on there as three pixels further in. Left as it was drawn, and mirrored past the border,
             * it was a plain blue bar across every bay that reaches one. */
            const int ix = rx < 3 ? 3 : rx >= s.w - 3 ? s.w - 4 : rx, iy = ry < 3 ? 3 : ry >= s.h - 3 ? s.h - 4 : ry;
            if (w->view == kM3dGrid && (!(rx & 15) || !(ry & 15))) continue;      /* its lines stay */
            const uint32_t leaf = p->leaves ? Leaf(p, ix, iy) : 0, c = leaf ? leaf : s.tar ? Tar(p, ix, iy) : Dot(p, ix, iy);
            if (above) *over = c;
            if (IsWater(w->tile2[cell])) *under = c;
        }
}

void M3dWaterPaint(const M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c, const uint8_t *seen)
{
    if (!s.any || w->w != s.w || w->h != s.h) return;
    /* What moves: the part one sees that has water, and a margin. Out of sight it waits. */
    int x0 = s.w, y0 = s.h, x1 = 0, y1 = 0;
    for (int y = w->y >> 4; y < (w->y + w->view_h) >> 4; y++)
        for (int x = w->x >> 4; x < (w->x + w->view_w) >> 4; x++) {
            const int cell = y * w->cells_w + x;
            if (!seen[cell] || (!IsWater(w->tile1[cell]) && !IsWater(w->tile2[cell]))) continue;
            if (x * 16 < x0) x0 = x * 16;
            if (y * 16 < y0) y0 = y * 16;
            if (x * 16 + 16 > x1) x1 = x * 16 + 16;
            if (y * 16 + 16 > y1) y1 = y * 16 + 16;
        }
    if (x1 <= x0) { s.x0 = s.x1 = s.y0 = s.y1 = 0, s.time++; return; }
    s.x0 = x0 > kMargin ? x0 - kMargin : 0, s.y0 = y0 > kMargin ? y0 - kMargin : 0;
    s.x1 = x1 + kMargin < s.w ? x1 + kMargin : s.w;
    s.y1 = y1 + kMargin < s.h ? y1 + kMargin : s.h;
    s.time++;
    Falls();
    for (int k = 0; k < kSteps; k++) { Drops(); M3dParallel(Pull, NULL); M3dParallel(Move, NULL); }
    M3dParallel(s.tar ? Skin : Breeze, NULL);
    if (s.run) M3dParallel(Stream, NULL);

    static Painting p;
    p.w = w, p.m = m, p.seen = seen, p.vram = vram, p.tiles1 = tiles1, p.tiles2 = tiles2, p.bright = (float)c->brightness[31] / 255;
    for (int i = 0; i < 128; i++) {
        const uint16_t v = c->cgram[i];
        p.colour[i] = 0xFF000000u | (uint32_t)c->brightness[v & 31] << 16 | (uint32_t)c->brightness[v >> 5 & 31] << 8 | c->brightness[v >> 10 & 31];
    }
    Mean(&p);
    Tint(&p);
    /* Slime is yellow and green, with hardly any blue; a swamp's water has no more red than blue. */
    s.murk = p.bright > 0.5f ? M3dSmoothstep(((fminf(p.mean[0], p.mean[1]) - p.mean[2]) / fmaxf(p.mean[1], 1) - 0.08f) / 0.12f) : s.murk;
    for (int y = 0; y < kBed; y++)
        for (int x = 0; x < kBed; x++) p.bed[y * kBed + x] = s.bed_x < 0 ? 0xFF303830u : Art(&p, s.bed_x + x, s.bed_y + y);
    Even(p.bed);
    M3dParallel(Show, &p);
}
