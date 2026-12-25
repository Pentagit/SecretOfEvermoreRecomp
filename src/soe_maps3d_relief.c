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

static struct { float *high, *once /* then: the mean around a place */; int w, h; size_t size; } s;

static float Bright(uint32_t c) { return (0.30f * (float)(c >> 16 & 255) + 0.55f * (float)(c >> 8 & 255) + 0.15f * (float)(c & 255)) / 255; }

/* The picture before any light is on it, once per game pixel, smoothed: a dither is no relief. Equal steps of brightness count more in the dark, where the
 * drawings of a night have all their form. */
int M3dReliefRead(const uint32_t *px, const float *depth, int w, int gw, int gh, int scale)
{
    const size_t n = (size_t)gw * (size_t)gh;
    s.w = 0;
    if (gw > kWide || gh > kWide || gw < 3 || gh < 3) return 0;
    if (n > s.size) {
        free(s.high), free(s.once);
        s.high = malloc(n * sizeof *s.high), s.once = malloc(n * sizeof *s.once), s.size = s.high && s.once ? n : 0;
        if (!s.size) return 0;
    }
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            const size_t o = (size_t)(y * scale + scale / 2) * (size_t)w + (size_t)(x * scale + scale / 2);
            s.high[y * gw + x] = depth[o] < 1e8f ? sqrtf(Bright(px[o])) : 0;
        }
    for (int pass = 0; pass < 2; pass++) {
        const float *in = pass ? s.once : s.high;
        float *out = pass ? s.high : s.once;
        const int step = pass ? gw : 1;
        for (int y = 0; y < gh; y++)
            for (int x = 0; x < gw; x++) {
                const int i = y * gw + x, at = pass ? y : x, end = pass ? gh : gw;
                out[i] = 0.5f * in[i] + 0.25f * (in[at ? i - step : i] + in[at + 1 < end ? i + step : i]);
            }
    }
    /* The mean around each place: along the lines, then down, by running sums. */
    static float line[kWide];
    for (int y = 0; y < gh; y++) {
        float sum = 0;
        for (int k = -kAround; k <= kAround; k++) sum += s.high[y * gw + (k < 0 ? 0 : k < gw ? k : gw - 1)];
        for (int x = 0; x < gw; x++) {
            s.once[y * gw + x] = sum / (2 * kAround + 1);
            sum += s.high[y * gw + (x + kAround + 1 < gw ? x + kAround + 1 : gw - 1)] - s.high[y * gw + (x > kAround ? x - kAround : 0)];
        }
    }
    for (int x = 0; x < gw; x++) {
        float sum = 0;
        for (int y = 0; y < gh && y < kWide; y++) line[y] = s.once[y * gw + x];
        for (int k = -kAround; k <= kAround; k++) sum += line[k < 0 ? 0 : k < gh ? k : gh - 1];
        for (int y = 0; y < gh; y++) {
            s.once[y * gw + x] = sum / (2 * kAround + 1);
            sum += line[y + kAround + 1 < gh ? y + kAround + 1 : gh - 1] - line[y > kAround ? y - kAround : 0];
        }
    }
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
