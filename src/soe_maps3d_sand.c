/*
 * 3D maps, sand (docs/renderer/weather.md): open sand is a height field, one height per map pixel. Whoever walks presses it down and throws up a rim;
 * where it gets steeper than sand can stand it slides; the wind fills it in again, a storm in seconds, and drives small ripples over it. Only its slope is
 * used: the light (soe_maps3d_light.c) does the rest.
 */
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kBlock = 16, kAwake = 40, kRipple = 128, kStride = 9, kMaxWho = 48 };
#define kSteep 0.42f             /* the most two pixels beside each other may differ */

static struct {
    int room, w, h, blocks_w, blocks_h, any;
    unsigned measured;
    uint8_t *sand;               /* per node: how much of it and around it is open sand, 0 to 9 */
    int nodes_w, nodes_h;
    float *high;                 /* per pixel: pressed in (below 0) or heaped up */
    uint8_t *awake;              /* per block: frames until nothing slides there any more */
    float drift, strong;         /* how far the ripples went; how high they are */
    struct { float x, row, gone; int known, side; } who[kMaxWho];
    int turn;
} s = { .room = -1 };
static float s_ripple[kRipple * kRipple];

/* Ripples as wind draws them: long crests across it that wander, fork and end. */
static void Ripples(void)
{
    static int done;
    if (done) return;
    done = 1;
    for (int y = 0; y < kRipple; y++)
        for (int x = 0; x < kRipple; x++) {
            const float u = (float)x * 2, v = (float)y * 2;
            const float bend = 5.5f * M3dDrift(u, v) + 1.5f * M3dDrift(2 * u + 40, 2 * v), t = 6.2831853f * (18 * (float)x + 5 * (float)y) / kRipple + bend;
            /* Gentle towards the wind, steep behind. */
            s_ripple[y * kRipple + x] = (sinf(t) + 0.32f * sinf(2 * t + 0.9f)) * M3dClamp(0.55f + 0.9f * M3dDrift(u + 90, v + 20), 0.08f, 1);
        }
}

/* Sand by its colour: yellow-grey, neither the red-grey of paving nor the grey of rock. */
static int Sandy(uint16_t c)
{
    const int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
    return r >= 8 && g <= r && 100 * g >= 82 * r && 100 * b <= 76 * r && 100 * b >= 35 * r;
}

static void Find(const M3dSky *k, const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int n = w->nodes_w * w->nodes_h, other = s.room != k->room || s.w != w->w || s.h != w->h;
    if (other) {
        free(s.high), free(s.sand), free(s.awake);
        s.w = w->w, s.h = w->h, s.nodes_w = w->nodes_w, s.nodes_h = w->nodes_h, s.blocks_w = (w->w + kBlock - 1) / kBlock, s.blocks_h = (w->h + kBlock - 1) / kBlock;
        s.high = calloc((size_t)s.w * (size_t)s.h, sizeof *s.high), s.sand = malloc((size_t)n), s.awake = calloc((size_t)(s.blocks_w * s.blocks_h), 1);
        memset(s.who, 0, sizeof s.who);
    }
    s.room = k->room, s.measured = w->measured, s.any = 0;
    uint8_t *is = malloc((size_t)n);
    if (!s.high || !s.sand || !s.awake || !is) { free(is); return; }
    for (int i = 0; i < n; i++) {
        const int nx = i % s.nodes_w * kM3dNode, ny = i / s.nodes_w * kM3dNode, cell = (ny >> 4) * w->cells_w + (nx >> 4);
        int count = 0;
        for (int q = 0; q < 16 && w->ground[i] == kM3dFloor && !w->moving[cell]; q++) {
            const int x = nx + (q & 3), y = ny + (q >> 2), one = w->cover[i] ? M3dWorldDot(vram, tiles1, w->bg1[cell], x, y) : 0;
            count += !one && Sandy(cgram[M3dWorldDot(vram, tiles2, w->bg2[cell], x, y)]);
        }
        is[i] = count >= 12;
    }
    for (int i = 0; i < n; i++) {
        const int x = i % s.nodes_w, y = i / s.nodes_w;
        int near = 0;
        for (int q = 0; q < 9 && is[i]; q++) { const int a = x + q % 3 - 1, b = y + q / 3 - 1; near += a < 0 || b < 0 || a >= s.nodes_w || b >= s.nodes_h || is[b * s.nodes_w + a]; }
        s.sand[i] = (uint8_t)near, s.any += near > 0;
    }
    free(is);
    s.any = s.any > 60;
}

static int SandAt(int x, int y) { return x >= 0 && y >= 0 && x < s.w && y < s.h ? s.sand[y / kM3dNode * s.nodes_w + x / kM3dNode] : 0; }
static void Wake(int x, int y) { if (x >= 0 && y >= 0 && x < s.w && y < s.h) s.awake[y / kBlock * s.blocks_w + x / kBlock] = kAwake; }

/* What is too steep slides down to its neighbour. What lies at rest is not looked at. */
static void Slide(void)
{
    for (int b = 0; b < s.blocks_w * s.blocks_h; b++) {
        if (!s.awake[b]) continue;
        s.awake[b]--;
        const int x0 = b % s.blocks_w * kBlock, y0 = b / s.blocks_w * kBlock, x1 = x0 + kBlock < s.w - 1 ? x0 + kBlock : s.w - 1, y1 = y0 + kBlock < s.h - 1 ? y0 + kBlock : s.h - 1;
        for (int y = y0; y < y1; y++)
            for (int x = x0; x < x1; x++) {
                float *a = &s.high[y * s.w + x];
                for (int q = 0; q < 2; q++) {
                    float *o = q ? a + s.w : a + 1;
                    const float d = *a - *o, more = fabsf(d) - kSteep;
                    if (more <= 0) continue;
                    const float move = copysignf(more * 0.22f, d);
                    *a -= move, *o += move;
                }
            }
    }
}

void M3dSandStep(const M3dSky *k, const M3dWorld *w, const M3dCamera *c, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    (void)c;
    const int here = k->wish.sand && k->busy && (k->place == kPlaceDesert || k->place == kPlaceCoast) && w->ground && w->low;
    if (!here) { s.any = 0, s.room = -1; return; }
    Ripples();
    if (s.room != k->room || s.measured != w->measured) Find(k, w, vram, tiles1, tiles2, cgram);
    if (!s.any) return;
    s.drift = fmodf(s.drift + 0.004f + 0.05f * k->sand, kRipple), s.strong = (0.085f + 0.10f * k->sand) * (1 - 0.8f * k->wet) * (1 - k->white);
    Slide();
    /* The wind levels it, a few rows a frame. Wet sand keeps what is pressed into it. */
    const float keep = powf(1 - (0.00035f + 0.009f * k->sand) * (1 - 0.7f * k->wet), 16);
    s.turn = (s.turn + 1) & 15;
    for (int y = s.turn; y < s.h; y += 16) for (int x = 0; x < s.w; x++) s.high[y * s.w + x] *= keep;
}

/* A foot, `along` its way: an oval hollow, deeper at the toes, and what it pushed out. */
static void Print(float x, float y, float ux, float uy, float half, float broad, float hard)
{
    const int reach = (int)(half * 2) + 1;
    for (int j = -reach; j <= reach; j++)
        for (int i = -reach; i <= reach; i++) {
            const int px = (int)floorf(x) + i, py = (int)floorf(y) + j;
            if (!SandAt(px, py)) continue;
            const float dx = (float)px + 0.5f - x, dy = (float)py + 0.5f - y, a = (dx * ux + dy * uy) / half, b = (dx * uy - dy * ux) / broad, r = sqrtf(a * a + b * b);
            float *h = &s.high[py * s.w + px];
            if (r < 1) *h = fminf(*h, -hard * (1 - r * r * r) * (1 + 0.25f * a));
            else if (r < 1.9f && *h > -0.1f) *h = fmaxf(*h, hard * 0.42f * (1.9f - r) / 0.9f * (1 - 0.35f * a / r));
        }
    Wake((int)x, (int)y), Wake((int)x + reach, (int)y + reach), Wake((int)x - reach, (int)y - reach), Wake((int)x + reach, (int)y - reach), Wake((int)x - reach, (int)y + reach);
}

void M3dSandTread(const M3dWorld *w, int who, float x, float row, int paws)
{
    if (!s.any || who < 0 || who >= kMaxWho || w->w != s.w || w->h != s.h) return;
    const float dx = x - s.who[who].x, dy = row - s.who[who].row, far = sqrtf(dx * dx + dy * dy);
    const int on = SandAt((int)x, (int)row) > 0;
    if (s.who[who].known && far > 0.1f && far < 24 && on) {
        s.who[who].gone += far;
        if (s.who[who].gone >= (paws ? 6 : kStride)) {
            const float ux = dx / far, uy = dy / far, side = s.who[who].side ? 1 : -1;
            s.who[who].gone = 0, s.who[who].side ^= 1;
            if (paws) for (int q = 0; q < 2; q++) Print(x - uy * side * 1.9f - ux * 9 * (float)q, row + ux * side * 1.9f - uy * 9 * (float)q, ux, uy, 1.5f, 1.3f, 0.75f);
            else Print(x - uy * side * 2.6f, row + ux * side * 2.6f, ux, uy, 3.1f, 1.8f, 1.05f);
        }
    }
    s.who[who].x = x, s.who[who].row = row, s.who[who].known = 1;
}

static float RippleAt(int x, int y) { return s_ripple[(y & (kRipple - 1)) * kRipple + (x & (kRipple - 1))]; }

int M3dSandSlope(float x, float row, float *across, float *down, float *deep)
{
    const int px = (int)x, py = (int)row, near = s.any && x >= 1 && row >= 1 && px < s.w - 1 && py < s.h - 1 ? SandAt(px, py) : 0;
    if (!near) return 0;
    const float *h = &s.high[py * s.w + px], part = (float)near / 9 * s.strong;
    const int go = (int)s.drift;
    const float t = s.drift - (float)go;
    /* Two places between which the ripples are now. */
#define R(i, j) (RippleAt(px - go + (i), py + (j)) * (1 - t) + RippleAt(px - go - 1 + (i), py + (j)) * t)
    *across = (h[1] - h[-1]) * 0.5f + part * (R(1, 0) - R(-1, 0)), *down = (h[s.w] - h[-s.w]) * 0.5f + part * (R(0, 1) - R(0, -1));
#undef R
    *deep = M3dClamp(-*h, 0, 1);
    return 1;
}
