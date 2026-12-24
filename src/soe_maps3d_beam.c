/*
 * 3D maps, lifting beams (docs/renderer/light.md): the columns of light that carry people from floor to floor. The game paints them flat on the
 * wall. Here the wall is whole and the beam stands free before it: a shell of light, bands that wind up around it, sparks that rise in it, and
 * rings that leave the floor. Lines kRoughBeam say where. Drawing only.
 */
#include "soe_maps3d_beam.h"

#include <math.h>

#include "soe_maps3d_light.h"

enum { kMaxBeams = 8 };
#define kFoot 9                  /* rows from the middle of the ring on the floor down to the drawing's last one */
#define kOver 60.0f              /* pixels over the drawing's upper end in which the beam fades out */
#define kPi 3.14159265f

typedef struct Column { float x, z, ground, tall, radius, r, g, b; } Column;
static Column s_beam[kMaxBeams];
static int s_beams;
static unsigned s_time;

void M3dBeamsFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, const uint16_t *cgram)
{
    s_beams = 0, s_time++;
    for (int i = 0; i < w->emitters && s_beams < kMaxBeams; i++) {
        const M3dEmitter *e = &w->emitter[i];
        if (e->kind != kEmitBeam) continue;
        /* The colours of its lower end, which is always there; a dark beam is switched off. */
        float r = 0, g = 0, b = 0;
        int n = 0;
        for (int y = e->y1 - 40; y < e->y1 - 8; y += 2)
            for (int x = e->x0 + 4; x < e->x1 - 4; x += 2) {
                const uint16_t c = cgram[M3dWorldDot(vram, tiles2, w->bg2[(y >> 4) * w->cells_w + (x >> 4)], x, y)];
                r += (float)(c & 31), g += (float)(c >> 5 & 31), b += (float)(c >> 10 & 31), n++;
            }
        const float most = fmaxf(r, fmaxf(g, b)), mean = (r + g + b) / (float)(3 * n);
        if (mean < 6) continue;
        /* The game's grey is light by a hair greener or bluer than white: the hair is what tells one beam from the next. */
        const float bright = M3dClamp(mean / 14, 0.5f, 1.1f);
        r = powf(r / most, 3) * bright * 0.8f, g = powf(g / most, 3) * bright, b = powf(b / most, 2) * bright;
        const float x = (float)(e->x0 + e->x1) / 2;
        const int row = e->y1 - kFoot;
        const float ground = M3dWorldLevel(w, (int)x, e->y1 + 4 < w->h ? e->y1 + 4 : w->h - 1);
        s_beam[s_beams++] = (Column){ x, (float)row + ground, ground, (float)(row - e->y0), (float)(e->x1 - e->x0) / 2 - 1, r, g, b };
        M3dLightSeen(0xB0000 + e->id, kLightGlow, x, ground + 26, (float)row + ground, r * 0.45f, g * 0.45f, b * 0.45f, 112);
        M3dLightOver(0xB0000 + e->id, ground, 0);
        M3dLightSize(0xB0000 + e->id, 20, 0, 0);
    }
}

static float Hash(int a, int b)
{
    uint32_t h = (uint32_t)a * 374761393u + (uint32_t)b * 668265263u;
    h = (h ^ h >> 13) * 1274126177u;
    return (float)((h ^ h >> 16) & 0xFFFF) / 65536;
}

/* One band that winds up around the shell, seen at the angle `turn` and the height `up`. */
static float Band(float turn, float up, float pitch, float speed, float thin)
{
    const float t = turn / (2 * kPi) + up / pitch - (float)(s_time % 36000) * speed, d = fabsf(t - floorf(t) - 0.5f) * 2;      /* 1 on the band */
    const float k = M3dClamp((d - 1 + thin) / thin, 0, 1);
    return k * k * (3 - 2 * k);
}

/* Sparks rise in columns, each at its own speed. */
static float Sparks(const Column *c, float x, float up)
{
    enum { kWide = 4, kApart = 56 };
    const int column = (int)floorf((x + 64) / kWide);
    const float seed = Hash(column, (int)c->x), at = up - (float)(s_time % 36000) * (0.7f + 0.9f * seed) + seed * 400, part = floorf(at / kApart);
    const float dy = at - part * kApart - 8 - 40 * Hash(column, (int)part), dx = x + 64 - ((float)column + 0.5f) * kWide;
    const float tail = dy > 0 ? dy / 1.6f : -dy / 7, d = sqrtf(dx * dx / 1.4f + tail * tail);
    return d < 1 ? 1 - d : 0;
}

/* How bright the beam is `x` pixels beside its middle and `up` over the floor; *white: how much of that is white. */
static float Bright(const Column *c, float x, float up, float *white)
{
    const float u = x / c->radius;
    if (up < 0 || fabsf(u) >= 1) return 0;
    const float deep = sqrtf(1 - u * u), turn = asinf(u);
    /* The shell is thickest where one looks along it; the inside is haze. */
    const float shell = 0.15f / (deep + 0.24f) * M3dClamp((1 - fabsf(u)) * 8, 0, 1), haze = 0.10f * deep;
    const float front = Band(turn, up, 74, 0.0105f, 0.30f), back = Band(kPi - turn, up, 74, 0.0105f, 0.30f), fine = Band(-turn, up, 47, 0.017f, 0.14f);
    const float spark = Sparks(c, x, up) * deep;
    const float fade = M3dClamp((c->tall + kOver - up) / kOver, 0, 1), base = 1 + 0.9f * expf(-up / 12);
    *white = spark * 0.9f + front * 0.12f;
    return (haze + shell + front * 0.42f + back * 0.13f + fine * 0.22f + spark * 1.1f) * base * fade;
}

typedef struct Drawing { uint32_t *px; const float *depth; int w, h, n; const M3dCamera *c; float power; } Drawing;

static void Add(uint32_t *px, float r, float g, float b)
{
    /* As light behind glass: what is bright already takes less, so the drawing behind it stays. */
    const uint32_t was = *px;
    const float o[3] = { (float)(was >> 16 & 255), (float)(was >> 8 & 255), (float)(was & 255) }, v[3] = { r, g, b };
    uint32_t out = 0xFF;
    for (int k = 0; k < 3; k++) out = out << 8 | (uint32_t)M3dClamp(o[k] + v[k] * (255 - 0.55f * o[k]), 0, 255);
    *px = out;
}

static void DrawBand(int band, int bands, void *data)
{
    const Drawing *j = data;
    const M3dCamera *c = j->c;
    const int n = j->n, gh = j->h / n;
    for (int y = gh * band / bands * n; y < gh * (band + 1) / bands * n; y++)
        for (int i = 0; i < s_beams; i++) {
            const Column *a = &s_beam[i];
            const float k = ((float)y + 0.5f - c->half_h) / c->scale, full = c->distance;
            /* The upright plane through its middle (M3dProject backwards for a known z). */
            const float h = full > 0 ? (full * (a->z - c->z) - k * (full - a->z + 2 * c->level + c->z)) / (full - k) : a->z - c->z - k;
            const float up = h - a->ground, d = (full > 0 ? full : 4096) - (h + a->z - 2 * c->level - c->z);
            if (up >= -a->radius && up < a->tall + kOver && d > 1) {
                const float s = c->scale * (full > 0 ? full / d : 1), middle = c->half_w + s * (a->x - c->x);
                const int x0 = (int)fmaxf(0, middle - s * a->radius), x1 = (int)fminf((float)j->w, middle + s * a->radius + 1);
                for (int x = x0; x < x1; x++) {
                    const size_t o = (size_t)y * (size_t)j->w + (size_t)x;
                    if (j->depth[o] < d - 3) continue;
                    float white = 0;
                    const float at = ((float)x + 0.5f - middle) / s;
                    /* Its lower end is round: the front of the shell reaches further down. */
                    const float round = 0.5f * sqrtf(fmaxf(0, a->radius * a->radius - at * at)), v = Bright(a, at, up + round, &white) * j->power;
                    if (v > 0.004f) Add(&j->px[o], v * a->r + white * j->power * 0.5f, v * a->g + white * j->power * 0.5f, v * a->b + white * j->power * 0.5f);
                }
            }
            /* Rings on the floor, one after the other. */
            /* k (full - ground - z + 2 level + c.z) = full (z - ground - c.z) */
            const float z = full > 0 ? (k * (full - a->ground + 2 * c->level + c->z) + full * (a->ground + c->z)) / (full + k) : c->z + k + a->ground;
            const float far = (z - a->z) / 0.62f, reach = a->radius * 1.9f;
            if (fabsf(far) >= reach) continue;
            const float df = (full > 0 ? full : 4096) - (a->ground + z - 2 * c->level - c->z), sf = c->scale * (full > 0 ? full / df : 1), mf = c->half_w + sf * (a->x - c->x);
            for (int x = (int)fmaxf(0, mf - sf * reach); x < (int)fminf((float)j->w, mf + sf * reach + 1); x++) {
                const size_t o = (size_t)y * (size_t)j->w + (size_t)x;
                if (fabsf(j->depth[o] - df) > 5) continue;
                const float dx = ((float)x + 0.5f - mf) / sf, r = sqrtf(dx * dx + far * far) / reach;
                if (r >= 1) continue;
                const float t = r * 1.6f - (float)(s_time % 36000) * 0.012f, ring = M3dClamp((fabsf(t - floorf(t) - 0.5f) * 2 - 0.72f) / 0.28f, 0, 1);
                const float v = (0.45f * ring + 0.22f) * (1 - r) * j->power;
                Add(&j->px[o], v * a->r, v * a->g, v * a->b);
            }
        }
}

void M3dBeamsDraw(uint32_t *px, const float *depth, int w, int h, int scale, const M3dCamera *c, float power)
{
    Drawing d = { px, depth, w, h, scale, c, power };
    if (s_beams) M3dParallel(DrawBand, &d);
}
