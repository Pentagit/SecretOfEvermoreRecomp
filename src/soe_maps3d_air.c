/*
 * 3D maps, the air (docs/renderer/weather.md): fog that lies low, mist over a swamp, blown sand, beams of light between leaves, the scanning
 * light of the machines; also what lies on the ground after rain and snow. Asked once per game pixel by the light (soe_maps3d_light.c), which knows
 * where in the room that pixel is. So the air costs a few looks into one table of noise, and nothing per dot of the window.
 */
#include "soe_maps3d_weather.h"

#include <math.h>
#include <stdlib.h>

enum { kSize = 256, kLayers = 3, kBeamLooks = 5 };

static float s_noise[kSize * kSize];      /* -1 to 1, repeats */
static float s_gaps[kSize * kSize];       /* the holes in a roof of leaves, 0 to 1; a dot is two pixels wide */

/* What hangs over the ground. tall: at that height it is down to a third; patchy: 0 even, 1 in clouds. */
typedef struct Haze { float rgb[3], much, tall, patchy, speed; } Haze;

static struct {
    int any, haze, beams, sand, scan;
    Haze h;
    float base;                  /* the height it lies on */
    float light[3];              /* how bright fog is here */
    float t;                     /* frames */
    float shift_x[kLayers], shift_z[kLayers];
    float beam, beam_rgb[3], sun_x, sun_z;      /* the sun's way per pixel of height */
    float across_x, across_row;  /* across the shafts as one sees them, per map pixel */
    float roof;                  /* how high the leaves are */
    float dust, gust;
    float line, line_much;       /* the scanning light: where, and how strong */
} s;

static uint32_t Hash(uint32_t x, uint32_t y, uint32_t seed) { uint32_t h = x * 374761393u + y * 668265263u + seed * 2246822519u; h = (h ^ h >> 13) * 1274126177u; return h ^ h >> 16; }

static void Fill(void)
{
    static int done;
    if (done) return;
    done = 1;
    for (int y = 0; y < kSize; y++)
        for (int x = 0; x < kSize; x++) {
            float sum[2] = { 0, 0 }, part = 0.5f, all = 0;
            for (int o = 0; o < 4; o++, part *= 0.5f) {
                const int cells = 8 << o, wide = kSize / cells;
                const float fx = (float)x / (float)wide, fy = (float)y / (float)wide;
                const int ix = (int)fx, iy = (int)fy;
                const float u = M3dSmoothstep(fx - (float)ix), v = M3dSmoothstep(fy - (float)iy);
                for (int f = 0; f < 2; f++) {
                    float c[4];
                    for (int k = 0; k < 4; k++) c[k] = (float)(Hash((uint32_t)((ix + (k & 1)) % cells), (uint32_t)((iy + (k >> 1)) % cells), (uint32_t)(o + 9 * f)) & 0xFFFF) / 32767.5f - 1;
                    sum[f] += part * ((c[0] + (c[1] - c[0]) * u) * (1 - v) + (c[2] + (c[3] - c[2]) * u) * v);
                }
                all += part;
            }
            s_noise[y * kSize + x] = sum[0] / all * 1.5f;
            const float gap = sum[1] / all * 1.5f;
            s_gaps[y * kSize + x] = M3dSmoothstep((gap - 0.20f) / 0.32f);
        }
}

static float Look(const float *f, float x, float y)
{
    const int fx = M3dFloor(x), fy = M3dFloor(y);
    const float u = x - (float)fx, v = y - (float)fy;
    const int x0 = fx & (kSize - 1), y0 = (fy & (kSize - 1)) * kSize, x1 = (x0 + 1) & (kSize - 1), y1 = (y0 + kSize) & (kSize * kSize - 1);
    return (f[y0 + x0] * (1 - u) + f[y0 + x1] * u) * (1 - v) + (f[y1 + x0] * (1 - u) + f[y1 + x1] * u) * v;
}
static float Near(const float *f, float x, float y) { return f[(M3dFloor(y) & (kSize - 1)) * kSize + (M3dFloor(x) & (kSize - 1))]; }

float M3dDrift(float x, float y) { Fill(); return Look(s_noise, x, y); }

/* ---- what lies on the ground ---- */

float M3dSnowOn(const M3dWorld *w, float x, float y, float z, float up)
{
    const float much = M3dSkyNow()->white;
    if (much <= 0 || up < 0.45f) return 0;
    /* Under a tree or a roof there is less. */
    const float shut = M3dClamp((M3dWorldAt(w, w->crown, x, z) - y - 6) / 12, 0, 1) * 0.75f;
    /* On what stands there (statues, crates, leaves) it lies in patches and shows the shape below. */
    const int nx = (int)x / kM3dNode, ny = (int)(z - y) / kM3dNode, in = w->low && x >= 0 && z >= y && nx < w->nodes_w && ny < w->nodes_h;
    const float stands = in ? M3dClamp((y - w->low[ny * w->nodes_w + nx] - 3) / 6, 0, 1) : 0;
    const float drift = 0.62f + 0.55f * Look(s_noise, x * 0.35f, z * 0.5f) + 0.30f * Look(s_noise, x * 1.7f, z * 2.1f);
    return M3dClamp((much * 1.35f - shut - 0.42f * stands - 1 + drift) * 1.6f, 0, 0.80f - 0.25f * stands) * M3dClamp((up - 0.45f - 0.25f * stands) / 0.3f, 0, 1);
}

/* Bare ground one walks on: water runs off everything else. */
static int Holds(const M3dWorld *w, int nx, int ny, float y)
{
    const int i = ny * w->nodes_w + nx;
    return nx >= 0 && ny >= 0 && nx < w->nodes_w && ny < w->nodes_h && w->walk[i] && !w->cover[i] && w->ground[i] == kM3dFloor && fabsf(w->low[i] - y) < 3;
}

float M3dPuddle(const M3dWorld *w, float x, float y, float z, float up)
{
    const float wet = M3dSkyNow()->wet;
    if (wet <= 0 || up < 0.85f || !w->walk || !w->cover || !w->low) return 0;
    const float n = Look(s_noise, x * 0.55f + 31, z * 0.95f + 77), deep = n - 0.50f + 0.34f * wet;
    if (deep <= 0) return 0;
    /* Its rim keeps off whatever is no ground, without the corners of the nodes. */
    const float fx = x / kM3dNode - 0.5f, fy = (z - y) / kM3dNode - 0.5f, u = fx - floorf(fx), v = fy - floorf(fy);
    const int nx = (int)floorf(fx), ny = (int)floorf(fy);
    const float in = ((float)Holds(w, nx, ny, y) * (1 - u) + (float)Holds(w, nx + 1, ny, y) * u) * (1 - v) + ((float)Holds(w, nx, ny + 1, y) * (1 - u) + (float)Holds(w, nx + 1, ny + 1, y) * u) * v;
    return M3dSmoothstep((deep - 0.35f * (1 - in)) / 0.10f) * M3dSmoothstep(in * 1.4f - 0.2f);
}

/* ---- the air of a frame ---- */

/* The lowest floor in view: mist lies there. */
static float Lowest(const M3dWorld *w, const M3dCamera *c)
{
    const int wide = (int)(c->half_w / c->scale), x0 = ((int)c->x - wide) / kM3dNode, x1 = ((int)c->x + wide) / kM3dNode, y0 = ((int)c->z - 112) / kM3dNode, y1 = ((int)c->z + 112) / kM3dNode;
    float least = 1e6f;
    if (!w->level) return 0;
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < w->nodes_h; y += 3)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < w->nodes_w; x += 3) if (w->walk[y * w->nodes_w + x]) least = fminf(least, w->level[y * w->nodes_w + x]);
    return least > 1e5f ? 0 : least;
}

/* Per cell of the room: how much of what lies round it is painted, 0 to 1. What the artist left black outside a cave is no ground: fog over it is brighter
 * than the rock beside it, and shows a floor where there is none. */
static struct { float *part; int cells, wide, tall, room; unsigned measured; } s_painted;

static void FindPainted(const M3dWorld *w)
{
    const int cw = w->cells_w, ch = w->cells_h, n = cw * ch;
    if (s_painted.part && s_painted.room == w->room && s_painted.measured == w->measured && s_painted.wide == cw && s_painted.tall == ch) return;
    if (n > s_painted.cells) free(s_painted.part), s_painted.part = malloc((size_t)n * sizeof *s_painted.part), s_painted.cells = s_painted.part ? n : 0;
    if (!s_painted.part) return;
    for (int i = 0; i < n; i++) {
        int all = 0, black = 0;
        for (int k = 0; k < 9; k++) {
            const int x = i % cw + k % 3 - 1, y = i / cw + k / 3 - 1;
            if (x >= 0 && y >= 0 && x < cw && y < ch) all++, black += (w->plain[y * 4 * w->nodes_w + x * 4] & kM3dPlainBlack) != 0;
        }
        s_painted.part[i] = w->plain[i / cw * 4 * w->nodes_w + i % cw * 4] & kM3dPlainBlack ? 0 : 1 - (float)black / (float)all;
    }
    s_painted.room = w->room, s_painted.measured = w->measured, s_painted.wide = cw, s_painted.tall = ch;
}

static float PaintedAt(float x, float row)
{
    if (!s_painted.part) return 1;
    const float fx = M3dClamp(x / 16 - 0.5f, 0, (float)(s_painted.wide - 1)), fy = M3dClamp(row / 16 - 0.5f, 0, (float)(s_painted.tall - 1));
    const int x0 = (int)fx, y0 = (int)fy * s_painted.wide, x1 = x0 + (x0 + 1 < s_painted.wide), y1 = y0 + ((int)fy + 1 < s_painted.tall ? s_painted.wide : 0);
    const float u = fx - (float)x0, v = fy - (float)(int)fy, *p = s_painted.part;
    return (p[y0 + x0] * (1 - u) + p[y0 + x1] * u) * (1 - v) + (p[y1 + x0] * (1 - u) + p[y1 + x1] * u) * v;
}

static void HazeOf(const M3dSky *k, Haze *h)
{
    const M3dWish *w = &k->wish;
    *h = (Haze){ { 0.60f, 0.65f, 0.70f }, 0, 20, 0.8f, 0.10f };
    switch (k->place) {
    case kPlaceSwamp: if (w->swamp) *h = (Haze){ { 0.36f, 0.50f, 0.38f }, 0.27f, 17, 0.95f, 0.10f }; break;
    case kPlaceBog: if (w->bog) *h = (Haze){ { 0.52f, 0.48f, 0.35f }, 0.48f, 26, 0.75f, 0.07f }; break;
    case kPlaceForest: if (w->fog) *h = (Haze){ { 0.42f, 0.50f, 0.60f }, 0.28f, 24, 0.95f, 0.14f }; break;
    case kPlaceDamp: if (w->fog) *h = (Haze){ { 0.46f, 0.54f, 0.54f }, 0.34f, 10, 1, 0.09f }; break;
    case kPlaceCastle: if (w->fog) *h = (Haze){ { 0.62f, 0.66f, 0.74f }, 0.12f + 0.22f * k->cover, 22, 1, 0.20f }; break;
    case kPlaceJungle: case kPlaceVillage: if (w->fog) *h = (Haze){ { 0.70f, 0.76f, 0.70f }, 0.10f * (1 - k->night) * (1 - k->cover) + 0.10f * k->wet, 16, 1, 0.12f }; break;
    case kPlaceCoast: case kPlaceCity: case kPlaceTown: if (w->fog) *h = (Haze){ { 0.70f, 0.76f, 0.82f }, 0.20f * k->rain, 30, 0.8f, 0.2f }; break;
    case kPlaceDome: if (w->machines) *h = (Haze){ { 0.42f, 0.70f, 0.66f }, 0.26f, 18, 0.9f, 0.08f }; break;
    case kPlaceStation: if (w->machines) *h = (Haze){ { 0.34f, 0.52f, 0.80f }, 0.24f, 9, 1, 0.12f }; break;
    default: break;
    }
    /* Falling rain and snow close the view evenly. */
    const float veil = 0.08f * k->rain + 0.03f * k->storm + 0.12f * k->snow;
    if (veil > 0) {
        const float all = h->much + veil, own = h->much / all;
        static const float kVeil[3] = { 0.62f, 0.68f, 0.76f };
        for (int c = 0; c < 3; c++) h->rgb[c] = h->rgb[c] * own + kVeil[c] * (1 - own);
        h->tall = h->tall * own + 90 * (1 - own), h->patchy *= own, h->much = all;
    }
}

int M3dAirFind(const M3dSky *k, const M3dWorld *w, const M3dCamera *c, const M3dLighting *l)
{
    static int room = -1;
    Fill();
    s.any = s.haze = s.beams = s.sand = s.scan = 0;
    if (!k->busy) return 0;
    HazeOf(k, &s.h);
    s.h.much *= 0.5f + 0.5f * M3dSmoothstep((w->drawn - 0.12f) / 0.13f);         /* over what is drawn nearly black a little of it goes a long way */
    s.t = (float)(k->time % (1u << 20));
    s.haze = s.h.much > 0.01f;
    if (s.haze) FindPainted(w);
    const float low = Lowest(w, c);
    s.base = room == k->room ? s.base + (low - s.base) * 0.03f : low;
    room = k->room;
    for (int i = 0; i < 3; i++) s.light[i] = l->ambient * l->sky_rgb[i] + 0.55f * l->sun * l->sun_rgb[i] + 0.9f * l->flash;
    /* Three sheets that pass over each other. */
    for (int i = 0; i < kLayers; i++) {
        static const float kWay[kLayers][2] = { { 1, 0.24f }, { -0.55f, 0.40f }, { 0.8f, -0.30f } };
        s.shift_x[i] = fmodf(s.t * s.h.speed * kWay[i][0], 8192), s.shift_z[i] = fmodf(s.t * s.h.speed * kWay[i][1], 8192);
    }
    /* Beams fall where leaves close over the way: in the jungle, and a few in the village. Never on open sand. */
    const float leaves = k->place == kPlaceJungle ? 1 : k->place == kPlaceVillage ? 0.55f : 0;
    s.beam = k->wish.beams ? leaves * (1 - k->cover) * (k->night > 0.5f ? 0.55f : 1) : 0;
    s.beams = s.beam > 0.02f && l->sun_y > 0.15f;
    s.sun_x = l->sun_x / fmaxf(0.2f, l->sun_y), s.sun_z = l->sun_z / fmaxf(0.2f, l->sun_y), s.roof = 118;
    /* On the screen a shaft runs along the sun's way: so far to the side, so far up. */
    const float side = s.sun_x, down = 1 - s.sun_z, len = 1 / sqrtf(side * side + down * down);
    s.across_x = down * len, s.across_row = side * len;
    for (int i = 0; i < 3; i++) s.beam_rgb[i] = s.beam * fminf(1.25f, l->sun_rgb[i]) * (l->sun > 0 ? l->sun / 0.45f : 1) * (i == 2 ? 0.66f : i ? 0.92f : 1);
    s.sand = k->sand > 0.02f, s.dust = k->sand;
    /* The scan: a line of light that passes every eleven seconds. */
    const float at = fmodf(s.t, 660), reach = c->half_w / c->scale + 40;
    s.scan = (k->place == kPlaceStation || k->place == kPlaceDome) && k->wish.machines && at < 300;
    s.line = c->x - reach + 2 * reach * at / 300, s.line_much = sinf(at / 300 * 3.1416f) * k->fade;
    return s.any = s.haze || s.beams || s.sand || s.scan;
}

static float Fog(float x, float y, float z)
{
    const float shown = PaintedAt(x, z - y);
    if (shown <= 0) return 0;
    const float over = fmaxf(0, y - s.base);
    float much = 0;
    for (int i = 0; i < kLayers; i++) {
        /* Where our way to the place goes through this sheet. */
        const float sheet = s.base + s.h.tall * (0.25f + 0.6f * (float)i), behind = sheet - y;
        const float in = M3dClamp(behind / (s.h.tall * 0.4f) + 0.5f, 0, 1);
        if (in <= 0) continue;
        const float n = Look(s_noise, (x + s.shift_x[i]) * 0.42f + 57 * (float)i, (z + fmaxf(0, behind) + s.shift_z[i]) * 0.70f + 91 * (float)i);
        much += in * fmaxf(0, 1 - s.h.patchy + s.h.patchy * (0.50f + 1.05f * n));
    }
    return 1 - expf(-s.h.much * shown * (much * 0.55f + 0.25f * expf(-over / s.h.tall)));
}

/* Blown sand: long streaks near the ground, clouds of it above. */
static float Dust(float x, float y, float z)
{
    const float run = s.t * 3.4f, high = M3dClamp((y - s.base) / 90, 0, 1);
    const float streak = Look(s_noise, (x - run) * 0.16f, (z + y * 0.3f) * 1.25f + s.t * 0.05f), cloud = Look(s_noise, (x - run * 0.55f) * 0.30f + 71, (z - y) * 0.42f + 13);
    return 1 - expf(-s.dust * (0.20f + 0.75f * fmaxf(0, 0.35f + cloud) + 0.75f * fmaxf(0, streak - 0.05f) * (1 - 0.6f * high)));
}

/* Where a ray of the sun that ends at (x, y, z) comes through the leaves. They breathe: one after the other the holes open and close. */
static float Hole(float x, float y, float z, float fine)
{
    const float u = (x - y * s.sun_x) * fine, v = (z - y * s.sun_z) * fine;
    return Near(s_gaps, u + s.t * 0.012f, v) * M3dClamp(0.62f + 1.1f * Near(s_noise, u * 0.28f - s.t * 0.035f, v * 0.28f + 40), 0, 1.2f);
}

static float Shaft(float x, float y, float z)
{
    /* Where the leaves are open enough for light to come down, along the way we look. */
    float in = 0;
    for (int i = 0; i < kBeamLooks; i++) {
        const float s1 = 10 + 30 * (float)i, h = y + 0.7071f * s1;
        if (h > s.base + s.roof) break;
        /* Out of the leaves they are clear, near the ground they fade. */
        in += Hole(x, h, z + 0.7071f * s1, 0.36f) * M3dClamp((h - s.base + 20) / 50, 0.35f, 1);
    }
    if (in <= 0.01f) return 0;
    /* Single shafts side by side, broad ones and fine ones; each comes and goes by itself. */
    const float q = x * s.across_x + (z - y) * s.across_row;
    const float broad = Look(s_noise, q * 1.1f, s.t * 0.016f), thin = Look(s_noise, q * 2.9f + 90, 120 + s.t * 0.028f);
    return (1 - expf(-in * 0.75f)) * M3dClamp(0.30f + 1.5f * broad + 0.55f * thin, 0, 1.25f);
}

M3dAir M3dAirAt(float x, float y, float z)
{
    M3dAir a = { 0, 0, 0, 0 };
    if (s.haze) a.fog = Fog(x, y, z);
    if (s.sand) a.dust = Dust(x, y, z);
    if (s.beams) a.shaft = Shaft(x, y, z), a.spot = Hole(x, y, z, 0.85f);
    return a;
}

void M3dAirOver(const M3dAir *air, float x, float y, float z, float open, int water, float *lit)
{
    if (s.beams)
        for (int c = 0; c < 3; c++) lit[c] *= 1 + s.beam_rgb[c] * (0.75f * (water ? 0 : open * air->spot) - 0.05f) + 0.25f * air->shaft * s.beam_rgb[c], lit[3 + c] += s.beam_rgb[c] * air->shaft * 0.24f;
    if (s.haze)
        for (int c = 0; c < 3; c++) {
            /* A lamp near by lights the fog round it. */
            const float a = air->fog, light = 0.55f * s.light[c] + 0.45f * M3dLeast(1.3f, lit[c]);
            lit[c] *= 1 - a, lit[3 + c] = lit[3 + c] * (1 - a) + a * s.h.rgb[c] * light;
        }
    if (s.sand)
        for (int c = 0; c < 3; c++) {
            static const float kSand[3] = { 0.86f, 0.70f, 0.46f };
            const float a = air->dust;
            lit[c] *= 1 - a, lit[3 + c] = lit[3 + c] * (1 - a) + a * kSand[c] * (0.7f * s.light[c] + 0.3f * M3dLeast(1.3f, lit[c]));
        }
    if (s.scan) {
        /* It climbs what stands in its way: seen from the side it is a plane that leans. */
        const float off = fabsf(x - s.line - y * 0.35f), core = M3dClamp(1.4f - off, 0, 1), glow = off < 40 ? expf(-off / 9) : 0, m = s.line_much;
        const float grid = ((int)floorf(z - y) & 7) == 0 ? 1.8f : 1;
        lit[3] += m * (0.10f * core + 0.03f * glow * grid), lit[4] += m * (0.62f * core + 0.13f * glow * grid), lit[5] += m * (0.80f * core + 0.19f * glow * grid);
    }
}
