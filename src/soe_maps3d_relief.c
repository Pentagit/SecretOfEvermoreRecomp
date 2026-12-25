/*
 * 3D maps, relief (docs/renderer/light.md): the form inside the drawing. Stones, bark and thatch are painted round, but the mesh has a corner only
 * every four pixels, so the light saw a carpet with a picture on it. The paint says the form: what is bright stands out, what is dark lies deep.
 */
#include "soe_maps3d_light.h"
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kWide = 2048, kAround = 5 };        /* game pixels in a line at most; how far "around" goes */

static struct { float *high, *once /* then: the mean around a place */, *wide /* on the way to it */; int w, h; size_t size; } s;

static float Bright(uint32_t c) { return (0.30f * (float)(c >> 16 & 255) + 0.55f * (float)(c >> 8 & 255) + 0.15f * (float)(c & 255)) / 255; }

typedef struct Work { const uint32_t *px; const float *depth; int w, gw, gh, scale, step; } Work;
enum { kSteps = 5 };             /* the brightness; smoothed along the lines, then down; the mean around a place along the lines, then down */

static void Read(int band, int bands, void *data)
{
    const Work *k = data;
    const int gw = k->gw, gh = k->gh, from = gh * band / bands, to = gh * (band + 1) / bands;
    if (k->step < 3) {
        for (int y = from; y < to; y++) {
            float *out = (k->step == 1 ? s.once : s.high) + y * gw;
            const float *in = (k->step == 1 ? s.high : s.once) + y * gw, *above = y ? in - gw : in, *below = y + 1 < gh ? in + gw : in;
            const size_t row = (size_t)(y * k->scale + k->scale / 2) * (size_t)k->w + (size_t)(k->scale / 2);
            if (!k->step) for (int x = 0; x < gw; x++) out[x] = k->depth[row + (size_t)(x * k->scale)] < 1e8f ? sqrtf(Bright(k->px[row + (size_t)(x * k->scale)])) : 0;
            else if (k->step == 1) for (int x = 0; x < gw; x++) out[x] = 0.5f * in[x] + 0.25f * (in[x ? x - 1 : x] + in[x + 1 < gw ? x + 1 : x]);
            else for (int x = 0; x < gw; x++) out[x] = 0.5f * in[x] + 0.25f * (above[x] + below[x]);
        }
        return;
    }
    /* By running sums: along the lines, then down, a strip of columns for each thread. */
    if (k->step == 3) {
        for (int y = from; y < to; y++) {
            const float *in = s.high + y * gw;
            float sum = 0;
            for (int d = -kAround; d <= kAround; d++) sum += in[d < 0 ? 0 : d < gw ? d : gw - 1];
            for (int x = 0; x < gw; x++) {
                s.wide[y * gw + x] = sum / (2 * kAround + 1);
                sum += in[x + kAround + 1 < gw ? x + kAround + 1 : gw - 1] - in[x > kAround ? x - kAround : 0];
            }
        }
        return;
    }
    float sum[kWide];
    const int left = gw * band / bands, right = gw * (band + 1) / bands;
    for (int x = left; x < right; x++) sum[x] = 0;
    for (int d = -kAround; d <= kAround; d++)
        for (int x = left; x < right; x++) sum[x] += s.wide[(d < 0 ? 0 : d < gh ? d : gh - 1) * gw + x];
    for (int y = 0; y < gh; y++) {
        const float *in = s.wide + (y + kAround + 1 < gh ? y + kAround + 1 : gh - 1) * gw, *gone = s.wide + (y > kAround ? y - kAround : 0) * gw;
        for (int x = left; x < right; x++) s.once[y * gw + x] = sum[x] / (2 * kAround + 1), sum[x] += in[x] - gone[x];
    }
}

/* The picture before any light is on it, once per game pixel, smoothed: a dither is no relief. Equal steps of brightness count more in the dark, where the
 * drawings of a night have all their form. */
int M3dReliefRead(const uint32_t *px, const float *depth, int w, int gw, int gh, int scale)
{
    const size_t n = (size_t)gw * (size_t)gh;
    s.w = 0;
    if (gw > kWide || gh > kWide || gw < 3 || gh < 3) return 0;
    if (n > s.size) {
        free(s.high), free(s.once), free(s.wide);
        s.high = malloc(n * sizeof *s.high), s.once = malloc(n * sizeof *s.once), s.wide = malloc(n * sizeof *s.wide), s.size = s.high && s.once && s.wide ? n : 0;
        if (!s.size) return 0;
    }
    Work k = { px, depth, w, gw, gh, scale, 0 };
    for (; k.step < kSteps; k.step++) M3dParallel(Read, &k);
    s.w = gw, s.h = gh;
    return 1;
}

int M3dReliefAt(int x, int y, float *across, float *down)
{
    if (x < 1 || y < 1 || x >= s.w - 1 || y >= s.h - 1) return 0;
    const float *h = &s.high[y * s.w + x];
    *across = (h[1] - h[-1]) * 0.5f, *down = (h[s.w] - h[-s.w]) * 0.5f;
    return 1;
}

float M3dReliefBright(int x, int y) { return x >= 0 && y >= 0 && x < s.w && y < s.h ? s.high[y * s.w + x] - s.once[y * s.w + x] : 0; }
