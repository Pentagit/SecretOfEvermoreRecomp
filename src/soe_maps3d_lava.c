/*
 * 3D maps, lava (docs/renderer/light.md).
 *
 * One lamp in the middle of a lake throws rays and shadows no lake throws. So the lava is no lamp: each of its dots is bright
 * itself, and the ground around gets a light as wide as the lake, from a map of how much lava is near.
 * The picture under it stays the game's: only its brightness moves, by slow swells and by bubbles that rise and burst.
 */
#include "soe_maps3d_lava.h"
#include "soe_maps3d_light.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kPool = 28, kLeast = 12, kSpread = 3, kBehind = 2, kCovered = 9, kPitLamps = 32 };       /* pixels: the place of one bubble; cells: a smaller lake is a painted stone; how far its light reaches */
#define kReach 64.0f             /* pixels above the lava where its light ends */

typedef struct Pit { float x, z, size; } Pit;       /* the middle of a small one, pixels, and half its width */
typedef struct Bubble { float x, y, wide, ring, bright; } Bubble;       /* in its place; the bubble's radius, the radius of its burst ring, how bright that is */

static struct {
    int w, h, cells_w, cells_h, any, green, pits;      /* pits: small ones, painted with many colours already */
    uint8_t *dot, *cell;         /* per map pixel, per cell: lava */
    float *heat, *next;          /* per cell: how much lava is near */
    int places_w, places_h;
    Bubble *bubble;
    unsigned time;
    Pit lamp[kPitLamps];
    int lamps;
} s;

static void Forget(void)
{
    free(s.dot); free(s.cell); free(s.heat); free(s.next); free(s.bubble);
    memset(&s, 0, sizeof s);
}

/* The orange of molten rock, at any brightness: the game dims the palette of a cave. */
static int Molten(uint16_t c)
{
    const int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
    return r >= 12 && g * 10 >= r * 3 && g * 10 <= r * 7 && b * 5 <= r;
}

/* Acid, from its dark veins to its yellow foam. */
static int Green(uint16_t c)
{
    const int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
    return g >= 5 && g >= r + 2 && b * 2 <= g;
}

static int InAcid(int room, int x, int y)
{
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughAcid && x >= l->x0 && x < l->x1 && y >= l->y0 && y < l->y1) return 1;
    return 0;
}

static int DotOf(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int cell, int x, int y, int *over)
{
    *over = w->apart || w->veil ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y);
    return *over ? *over : M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
}

/* Each cell gets the mean of its neighbourhood, along one line of the map. */
static void Spread(const float *in, float *out, int lines, int len, int next, int along)
{
    for (int l = 0; l < lines; l++)
        for (int k = 0; k < len; k++) {
            float sum = 0;
            for (int d = -kSpread; d <= kSpread; d++) if (k + d >= 0 && k + d < len) sum += in[l * next + (k + d) * along];
            out[l * next + k * along] = sum / (2 * kSpread + 1);
        }
}

/* A line calls this a pit: however many colours are in it. */
static int InPit(const M3dWorld *w, int cell)
{
    int n = 0;
    for (int k = 0; w->pits == 1 && k < 16; k++) n += w->pit[(cell / w->cells_w * 4 + (k >> 2)) * w->nodes_w + cell % w->cells_w * 4 + (k & 3)] != 0;
    return n >= 3;
}

/* A small pit is a fire in the floor: one lamp over its middle, and what stands around it throws a shadow away from it. */
static void PitsAsLamps(void)
{
    const int cells = s.cells_w * s.cells_h;
    int *queue = malloc((size_t)cells * sizeof *queue);
    uint8_t *seen = calloc((size_t)cells, 1);
    for (int from = 0; queue && seen && from < cells && s.lamps < kPitLamps; from++) {
        if (!s.cell[from] || seen[from]) continue;
        int n = 0;
        float x = 0, z = 0;
        queue[n++] = from, seen[from] = 1;
        for (int i = 0; i < n; i++) {
            const int cx = queue[i] % s.cells_w, cy = queue[i] / s.cells_w;
            x += (float)cx * 16 + 8, z += (float)cy * 16 + 8;
            for (int k = 0; k < 9; k++) {
                const int nx = cx + k % 3 - 1, ny = cy + k / 3 - 1, at = ny * s.cells_w + nx;
                if (nx < 0 || ny < 0 || nx >= s.cells_w || ny >= s.cells_h || !s.cell[at] || seen[at]) continue;
                seen[at] = 1, queue[n++] = at;
            }
        }
        s.lamp[s.lamps++] = (Pit){ x / (float)n, z / (float)n, 8 * sqrtf((float)n) };
    }
    free(queue), free(seen);
}

void M3dLavaLamps(int scroll_x, int scroll_y, int extra)
{
    const float t = (float)(s.time % 1000000);
    for (int i = 0; s.any && i < s.lamps; i++) {
        const Pit *p = &s.lamp[i];
        const float reach = 120 + 2 * p->size, k = 1 + 0.06f * sinf(t * 0.05f + (float)i * 1.7f) + 0.04f * sinf(t * 0.13f + (float)i);
        if (p->x < (float)(scroll_x - extra) - reach || p->x > (float)(scroll_x + 256 + extra) + reach || p->z < (float)scroll_y - reach || p->z > (float)scroll_y + 224 + reach) continue;
        M3dLightSeen(0x90000 + i, kLightLiquid, p->x, 12 + p->size * 0.4f, p->z, 1.15f * k, 0.55f * k, 0.16f * k, reach);
        M3dLightOver(0x90000 + i, 4, 0);
        M3dLightSize(0x90000 + i, p->size * 0.7f, 0, 0);
    }
}

int M3dLavaFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int cells = w->cells_w * w->cells_h;
    int found = 0, pits = 0, over;
    uint8_t fill[128] = { 0 };
    const unsigned time = s.time;
    Forget();
    s.time = time, s.w = w->w, s.h = w->h, s.cells_w = w->cells_w, s.cells_h = w->cells_h;
    s.places_w = s.w / kPool + 2, s.places_h = s.h / kPool + 1;
    s.cell = calloc((size_t)cells, 1);
    if (!s.cell) return 0;
    /* Lava is a plain fill of one colour; glowing cracks and embers have many. */
    for (int c = 0; c < cells; c++) {
        int count[128] = { 0 }, most = 0;
        for (int k = 0; k < 64; k++) {
            const int d = DotOf(w, vram, tiles1, tiles2, c, k % 8 * 2, k / 8 * 2, &over);
            if (!over && ++count[d & 127] > count[most]) most = d & 127;
        }
        const M3dTile *t = w->tile2[c];
        const int said = t && t->stands == kWater && t->shines;
        if (InAcid(w->room, c % w->cells_w * 16, c / w->cells_w * 16)) {
            int green = 0;
            for (int k = 0; k < 64; k++) green += Green(cgram[M3dWorldDot(vram, tiles2, w->bg2[c], k % 8 * 2, k / 8 * 2)]);
            if (green >= 32) s.cell[c] = 1, s.green = 1, found++;
            continue;
        }
        if (InPit(w, c)) { s.cell[c] = 1, pits++; continue; }
        if (!Molten(cgram[most]) || (count[most] < 40 && !said)) continue;
        s.cell[c] = 1, fill[most] = 1, found++;
    }
    if (found < kLeast && !pits) { Forget(); return 0; }
    s.dot = calloc((size_t)s.w * (size_t)s.h, 1);
    s.heat = calloc((size_t)cells, sizeof(float)), s.next = calloc((size_t)cells, sizeof(float));
    s.bubble = calloc((size_t)(s.places_w * s.places_h), sizeof *s.bubble);
    if (!s.dot || !s.heat || !s.next || !s.bubble) { Forget(); return 0; }
    for (int c = 0; c < cells; c++) {
        int near = 0, dots = 0, below = 0;
        for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) {
            const int cx = c % s.cells_w + x, cy = c / s.cells_w + y;
            near |= cx >= 0 && cy >= 0 && cx < s.cells_w && cy < s.cells_h && s.cell[cy * s.cells_w + cx];
        }
        if (!near && !w->pipes) continue;
        /* On its shore only the dots of the lake's own colour; in it the painted bubbles too. */
        for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
            const int d = DotOf(w, vram, tiles1, tiles2, c, x, y, &over), pit = w->pits == 1 && w->pit[(c / s.cells_w * 4 + (y >> 2)) * w->nodes_w + c % s.cells_w * 4 + (x >> 2)];
            /* Round a small island BG1 paints the lava, in the very colour of the lake. */
            int same = 0;
            for (int k = 1; over && Molten(cgram[d]) && k < 128 && !same; k++) same = fill[k] && cgram[k] == cgram[d];
            const int lava = s.green ? !over && s.cell[c] && Green(cgram[d]) : pit ? Molten(cgram[d]) : w->pits != 1 && (over ? same : fill[d & 127] || (s.cell[c] && Molten(cgram[d])));
            s.dot[(size_t)(c / s.cells_w * 16 + y) * (size_t)s.w + (size_t)(c % s.cells_w * 16 + x)] = (uint8_t)(lava ? 1 : over && w->pipes && fill[M3dWorldDot(vram, tiles2, w->bg2[c], x, y) & 127] ? kCovered : 0), dots += lava;
            below += w->pipes && over ? fill[M3dWorldDot(vram, tiles2, w->bg2[c], x, y) & 127] ? 3 : 2 : 0;
        }
        s.heat[c] = ((float)dots + 0.25f * (float)below) / 256;      /* between pipes it shines through */
    }
    for (int pass = 0; pass < 2; pass++) {
        Spread(s.heat, s.next, s.cells_h, s.cells_w, s.cells_w, 1);
        Spread(s.next, s.heat, s.cells_w, s.cells_h, 1, s.cells_w);
    }
    s.pits = pits > 0;
    if (s.pits) PitsAsLamps();
    return s.any = 1;
}

void M3dLavaBehind(const M3dWorld *w)
{
    /* Under what stands or hangs free the lava goes on; under what lies on it one never sees any. */
    for (int i = 0; s.any && s.dot && i < s.w * s.h; i++) {
        if (s.dot[i] != kCovered) continue;
        const int edged = w->edged[i / s.w / kM3dNode * w->nodes_w + i % s.w / kM3dNode];
        s.dot[i] = edged == 2 || edged & 4 ? kBehind : 0;
    }
    for (int i = 0; s.any && w->edges && i < w->nodes_w * (w->nodes_h - 1); i++) {
        const int south = i + w->nodes_w, y = i / w->nodes_w * kM3dNode + kM3dNode, far = (int)(w->high[south] - w->low[i]);
        if (w->edged[i] || !(w->edged[south] & 1) || far < kM3dNode) continue;
        for (int x = i % w->nodes_w * kM3dNode, k = 0; k < kM3dNode; k++, x++) {
            if (s.dot[(size_t)(y - 1) * (size_t)s.w + (size_t)x] != 1) continue;
            for (int row = y; row < y + far && row < s.h; row++) if (!s.dot[(size_t)row * (size_t)s.w + (size_t)x]) s.dot[(size_t)row * (size_t)s.w + (size_t)x] = kBehind;
        }
    }
}

int M3dLavaCell(int cell) { return s.any && s.cell[cell]; }
int M3dLavaAny(void) { return s.any; }
int M3dLavaGreen(void) { return s.any && s.green; }

static float Chance(uint32_t h)
{
    h = (h ^ h >> 15) * 0x2C1B3C6Du, h = (h ^ h >> 12) * 0x297A2D39u;
    return (float)((h ^ h >> 15) & 0xFFFF) / 65536;
}

void M3dLavaStep(void)
{
    if (!s.any) return;
    s.time++;
    for (int i = 0; i < s.places_w * s.places_h; i++) {
        const uint32_t own = (uint32_t)i * 0x9E3779B1u;
        const float life = 80 + 150 * Chance(own), at = (float)(s.time % 1000000) / life + 7 * Chance(own + 1), t = at - floorf(at);
        const uint32_t turn = own + 31u * (uint32_t)at;         /* the next one rises elsewhere, or not at all */
        const float size = 3 + 5 * Chance(turn + 2), room = kPool / 2 - size * 1.7f;
        Bubble *b = &s.bubble[i];
        *b = (Bubble){ kPool / 2 + room * (2 * Chance(turn + 3) - 1), kPool / 2 + room * (2 * Chance(turn + 4) - 1), 0, 0, 0 };
        if (Chance(turn + 5) < 0.35f) continue;
        if (t < 0.7f) b->wide = size * sqrtf(t / 0.7f);
        else b->ring = size * (1 + 0.7f * (t - 0.7f) / 0.3f), b->bright = 1 - (t - 0.7f) / 0.3f;
    }
}

float M3dLavaGlow(float x, float row, float y)
{
    const int px = (int)x, py = (int)row;
    if (!s.any || px < 0 || py < 0 || px >= s.w || py >= s.h || !s.dot[(size_t)py * (size_t)s.w + (size_t)px]) return 0;
    if (s.dot[(size_t)py * (size_t)s.w + (size_t)px] == kBehind && y > 2) return 0;
    const float t = (float)(s.time % 1000000) * 0.012f, a = (float)px, b = (float)py;
    float glow = 1.2f + 0.10f * sinf(a * 0.031f + 2.1f * sinf(b * 0.023f + t) + t * 0.7f) + 0.08f * sinf(b * 0.047f - 1.7f * sinf(a * 0.029f - t * 0.8f));
    /* Every second line of places is moved by half of one, or the bubbles stand in ranks. */
    const int line = py / kPool, shifted = px + (line & 1) * (kPool / 2);
    const Bubble *u = &s.bubble[line * s.places_w + shifted / kPool];
    const float dx = (float)(shifted % kPool) + 0.5f - u->x, dy = ((float)(py % kPool) + 0.5f - u->y) * 1.35f, d = sqrtf(dx * dx + dy * dy);
    /* A skin that swells: darker below, a bright edge, a spark where the light catches it. Then the ring of its burst. */
    if (d < u->wide) glow += 0.45f * (d / u->wide) * (d / u->wide) - 0.10f * dy / u->wide - 0.12f + (fabsf(dx + u->wide * 0.35f) < 1 && fabsf(dy + u->wide * 0.45f) < 1.3f ? 0.5f : 0);
    else if (u->ring > 0) {
        const float off = fabsf(d - u->ring);
        glow += u->bright * ((off < 1.8f ? 0.55f * (1 - off / 1.8f) : 0) + (d < u->ring ? 0.30f : 0));
    }
    return s.pits ? glow * 0.8f : glow;
}

float M3dLavaHeat(float x, float y, float z)
{
    if (!s.any || y >= kReach) return 0;
    /* Smooth between the middles of the cells. */
    const float fx = M3dClamp(x / 16 - 0.5f, 0, (float)(s.cells_w - 1) - 0.01f), fy = M3dClamp(z / 16 - 0.5f, 0, (float)(s.cells_h - 1) - 0.01f);
    const int ix = (int)fx, iy = (int)fy;
    const float tx = fx - (float)ix, ty = fy - (float)iy, *h = &s.heat[iy * s.cells_w + ix];
    const float heat = (h[0] * (1 - tx) + h[1] * tx) * (1 - ty) + (h[s.cells_w] * (1 - tx) + h[s.cells_w + 1] * tx) * ty;
    const float breath = 1 + 0.07f * sinf((float)(s.time % 1000000) * 0.045f + x * 0.013f + z * 0.009f);
    return fminf(1, heat * 1.7f) * (1 - (y > 0 ? y : 0) / kReach) * breath;
}
