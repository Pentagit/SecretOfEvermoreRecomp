/*
 * 3D maps, any room (docs/renderer/world.md). Heights come from three things the room itself says:
 *
 *   where one can stand     is level, and stairs climb (soe_maps3d_class.c). What blocks the way rises from its edge, a pixel per pixel, up to kWall: seen from the
 *                           south that is an upright wall whose foot is where walking ends, from the other sides a slope.
 *   what BG1 draws          over blocked ground stands on that ground's southern foot (a trunk, furniture); over walkable
 *                           ground it is carried by the blocked ground south of it (a crown, a lintel), or hangs (kCanopy).
 *   which graphics change   a large connected patch of them is a liquid and lies flat, although it blocks the way. Small ones
 *                           are flames and the like: with the right colours they are lights.
 *
 * All of it is a guess about a picture; nothing the game stores says how high a wall is.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "soe_debug_overlay.h"

enum { kBank7F = 0x10000, kCellsW = 0x08EE, kCellsH = 0x08F0, kPriority = 0x2000, kMaxSide = 255, kLiquid = 6, kBlock = 3 };
#define kWall 40.0f
#define kCrown 72.0f
#define kCanopy 44.0f
#define kCeiling 1000.0f

static uint16_t W(const uint8_t *ram, uint32_t a) { return (uint16_t)(ram[a] | ram[a + 1] << 8); }

int M3dWorldDot(const uint16_t *vram, uint32_t tiles, uint16_t word, int x, int y)
{
    x = word & 0x4000 ? 15 - (x & 15) : x & 15;
    y = word & 0x8000 ? 15 - (y & 15) : y & 15;
    const uint32_t c = (word + (uint32_t)(y >> 3) * 16 + (uint32_t)(x >> 3)) & 0x3FF, a = tiles + c * 16 + (uint32_t)(y & 7);
    const uint32_t lo = vram[a & 0x7FFF], hi = vram[(a + 8) & 0x7FFF];
    const int bit = 7 - (x & 7);
    const int dot = (int)((lo >> bit & 1) | (lo >> (bit + 8) & 1) << 1 | (hi >> bit & 1) << 2 | (hi >> (bit + 8) & 1) << 3);
    return dot ? (word >> 10 & 7) * 16 + dot : 0;
}

/* ---- the room --------------------------------------------------------------------------------- */

static void Release(M3dWorld *w)
{
    free(w->bg1); free(w->bg2); free(w->collision); free(w->moving);
    free(w->level); free(w->ground); free(w->over);
    free(w->walk); free(w->cover); free(w->low); free(w->high); free(w->top);
    memset(w, 0, sizeof *w);
    w->room = -1;
}

static int Resize(M3dWorld *w, int cw, int ch)
{
    if (w->bg1 && w->cells_w == cw && w->cells_h == ch) return 1;
    Release(w);
    const size_t cells = (size_t)cw * (size_t)ch, nodes = cells * 16;
    w->cells_w = cw, w->cells_h = ch, w->w = cw * 16, w->h = ch * 16, w->nodes_w = cw * 4, w->nodes_h = ch * 4;
    w->bg1 = malloc(cells * 2), w->bg2 = malloc(cells * 2), w->collision = malloc(cells * 2), w->moving = calloc(cells, 1);
    w->walk = malloc(nodes), w->cover = malloc(nodes);
    w->low = malloc(nodes * sizeof(float)), w->high = malloc(nodes * sizeof(float)), w->top = malloc(nodes * sizeof(float));
    w->level = calloc(nodes, sizeof(float)), w->ground = calloc(nodes, 1), w->over = calloc(nodes, 1);
    if (w->level && w->ground && w->over && w->bg1 && w->bg2 && w->collision && w->moving && w->walk && w->cover && w->low && w->high && w->top) return 1;
    Release(w);
    return 0;
}

/* Which 8x8 graphics changed while this room was on screen. */
static struct { uint16_t vram[0x8000]; uint8_t moving[0x800]; int room; } s_watch = { .room = -1 };

/* Dots of an 8x8 graphic that differ. */
static int Changed(const uint16_t *a, const uint16_t *b)
{
    int n = 0;
    for (int y = 0; y < 8; y++) {
        const unsigned d = (unsigned)(a[y] ^ b[y]) | (unsigned)(a[y + 8] ^ b[y + 8]);
        for (unsigned any = (d | d >> 8) & 255; any; any &= any - 1) n++;
    }
    return n;
}

static int WatchTiles(int room, const uint16_t *vram)
{
    int news = 0;
    if (s_watch.room != room) {
        memset(s_watch.moving, 0, sizeof s_watch.moving);
        s_watch.room = room;
    } else if (memcmp(s_watch.vram, vram, sizeof s_watch.vram)) {
        for (int c = 0; c < 0x800; c++)
            if (s_watch.moving[c] < kM3dBurns && memcmp(s_watch.vram + c * 16, vram + c * 16, 32)) {
                const uint8_t now = Changed(s_watch.vram + c * 16, vram + c * 16) >= 8 ? kM3dBurns : kM3dStirs;
                if (now > s_watch.moving[c]) s_watch.moving[c] = now, news = 1;
            }
    }
    memcpy(s_watch.vram, vram, sizeof s_watch.vram);
    return news;
}

static int Moves(uint32_t tiles, uint16_t word)
{
    int most = 0;
    for (int t = 0; t < 4; t++) {
        const uint32_t c = (word + (uint32_t)(t & 1) + (uint32_t)(t >> 1) * 16) & 0x3FF;
        if (s_watch.moving[(tiles / 16 + c) & 0x7FF] > most) most = s_watch.moving[(tiles / 16 + c) & 0x7FF];
    }
    return most;
}

/* Geometry as someone on the cell's own plane meets it (soe_maps3d_scene.c Blocks). */
static int Blocks(uint16_t word)
{
    if ((word >> 8 & 0xF) == 7) return 0xF;
    if ((word & 0x2000) && !(word & 0x0040)) return 0;
    return word & 0xF;
}

/* Connected cells whose graphics move: a big patch is a liquid, a small one may be a flame. */
static void FindEmitters(M3dWorld *w, uint8_t *liquid)
{
    const int cw = w->cells_w, cells = cw * w->cells_h;
    uint8_t *seen = calloc((size_t)cells, 1);
    int *todo = malloc((size_t)cells * sizeof *todo);
    memset(liquid, 0, (size_t)cells);
    w->emitters = 0;
    for (int start = 0; seen && todo && start < cells; start++) {
        if (!w->moving[start] || seen[start]) continue;
        int n = 0, end = 1, burns = 0, x0 = cw, y0 = w->cells_h, x1 = 0, y1 = 0;
        todo[0] = start;
        seen[start] = 1;
        while (n < end) {
            const int c = todo[n++], x = c % cw, y = c / cw;
            burns |= w->moving[c] == kM3dBurns;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
            const int near[4] = { x + 1 < cw ? c + 1 : -1, x ? c - 1 : -1, y + 1 < w->cells_h ? c + cw : -1, y ? c - cw : -1 };
            for (int k = 0; k < 4; k++) if (near[k] >= 0 && w->moving[near[k]] && !seen[near[k]]) seen[near[k]] = 1, todo[end++] = near[k];
        }
        if (end < kLiquid) {
            if (burns && w->emitters < kM3dMaxEmitters)
                w->emitter[w->emitters++] = (M3dEmitter){ start, x0 * 16, y0 * 16, (x1 + 1) * 16, (y1 + 1) * 16, 0 };
            continue;
        }
        for (int i = 0; i < end; i++) liquid[todo[i]] = 1;
    }
    /* A liquid shines, if it does, all over: a light per block of cells. */
    for (int y = 0; y < w->cells_h; y += kBlock)
        for (int x = 0; x < cw; x += kBlock) {
            int any = 0;
            for (int j = y; j < y + kBlock && j < w->cells_h; j++) for (int i = x; i < x + kBlock && i < cw; i++) any |= liquid[j * cw + i];
            if (any && w->emitters < kM3dMaxEmitters)
                w->emitter[w->emitters++] = (M3dEmitter){ y * cw + x, x * 16, y * 16, (x + kBlock) * 16, (y + kBlock) * 16, 1 };
        }
    free(seen);
    free(todo);
}

/* Per node the way to the nearest node one can stand on, in pixels; steps of 3 and 4 thirds. Blocked nodes take its level. */
static void Rise(M3dWorld *w, float *out)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    const float a = kM3dNode, b = kM3dNode * 4.0f / 3;
#define NEAR(dx, dy, d) if (x + (dx) >= 0 && x + (dx) < gw && y + (dy) >= 0 && y + (dy) < gh) { const float v = out[(y + (dy)) * gw + x + (dx)] + (d); if (v < best) best = v, w->level[y * gw + x] = w->level[(y + (dy)) * gw + x + (dx)]; }
    for (int i = 0; i < gw * gh; i++) out[i] = w->walk[i] ? 0 : kWall;
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) { float best = out[y * gw + x]; NEAR(-1, 0, a) NEAR(0, -1, a) NEAR(-1, -1, b) NEAR(1, -1, b) out[y * gw + x] = best; }
    for (int y = gh - 1; y >= 0; y--)
        for (int x = gw - 1; x >= 0; x--) { float best = out[y * gw + x]; NEAR(1, 0, a) NEAR(0, 1, a) NEAR(1, 1, b) NEAR(-1, 1, b) out[y * gw + x] = best; }
#undef NEAR
    for (int i = 0; i < gw * gh; i++) out[i] += w->level[i];
    /* Between a high floor and a low one south of it stands the wall that carries the high one. */
    for (int x = 0; x < gw; x++)
        for (int y = 1; y < gh; y++) {
            if (w->walk[y * gw + x] || !w->walk[(y - 1) * gw + x]) continue;
            const float up = w->level[(y - 1) * gw + x];
            int end = y;
            while (end < gh && !w->walk[end * gw + x]) end++;
            if (end < gh && up > w->level[end * gw + x] + 2)
                for (int k = y; k < end; k++) out[k * gw + x] = fminf(up, w->level[end * gw + x] + (float)((end - k) * kM3dNode));
            y = end;
        }
}

/* What BG1 draws, column by column from the south: the foot of the blocked ground it stands on. */
static void Cover(M3dWorld *w, uint8_t *hangs)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int x = 0; x < gw; x++) {
        int foot = -1;           /* the first node south of the blocked run this column stands on */
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            if (!w->walk[i]) { if (foot < 0 || (y + 1 < gh && w->walk[i + gw])) foot = y + 1; }
            else if (!w->cover[i]) foot = -1;
            hangs[i] = 0;
            if (!w->cover[i]) { w->high[i] = w->low[i]; continue; }
            const float up = foot < 0 ? 0 : (float)((foot - y) * kM3dNode), base = w->level[(foot < 0 ? y : foot < gh ? foot : gh - 1) * gw + x];
            const uint16_t word = w->bg1[(y >> 2) * w->cells_w + (x >> 2)];
            if (w->ground[i] == kM3dStairs) { w->high[i] = w->level[i]; continue; }   /* steps, on whichever layer */
            if (!w->walk[i]) w->high[i] = fmaxf(w->low[i], base + fminf(up, kWall));
            else if (foot >= 0 && up <= 2 * kCrown) w->high[i] = base + fminf(up, kCrown);   /* a tall roof: its top at the crown's height */
            else if ((word & kPriority) && w->ground[i] != kM3dLiquid) w->high[i] = w->level[i] + kCanopy, hangs[i] = 1;
            else w->high[i] = w->level[i];
        }
    }
    /* Neighbouring columns find different feet: level them, within the cover only. */
    float *t = malloc((size_t)(gw * gh) * sizeof *t);
    for (int pass = 0; t && pass < 2; pass++) {
        memcpy(t, w->high, (size_t)(gw * gh) * sizeof *t);
        for (int y = 0; y < gh; y++)
            for (int x = 0; x < gw; x++) {
                const int i = y * gw + x;
                if (!w->cover[i]) continue;
                float sum = 0;
                int n = 0;
                for (int k = -2; k <= 2; k++) if (x + k >= 0 && x + k < gw && w->cover[i + k]) sum += t[i + k], n++;
                w->high[i] = sum / (float)n;
            }
    }
    free(t);
}

static void Occupy(M3dWorld *w, const uint8_t *hangs)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    memset(w->top, 0, (size_t)(gw * gh) * sizeof *w->top);
    w->tallest = 0;
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            const int i = y * gw + x;
            for (int k = 0; k < 2; k++) {
                const float h = k ? w->high[i] : w->low[i];
                /* Inside, walls reach the ceiling: no light gets over them. */
                const float top = !w->outdoors && (w->ground[i] == kM3dWall || w->ground[i] == kM3dVoid) && h > w->level[i] + 12 ? kCeiling : h;
                if (h > w->tallest) w->tallest = h;
                if (h < 2 || (k && (!w->cover[i] || hangs[i]))) continue;   /* a canopy with nothing under it lets light through */
                const int z = y + (int)(h / kM3dNode);
                /* Going north a slope moves two rows a node: fill the row between. */
                for (int r = z; r <= z + 1 && r < gh; r++) if (w->top[r * gw + x] < top) w->top[r * gw + x] = top;
            }
        }
}

/* Lava that does not move: the ground glows nearly all over the cell. */
static int Hot(const uint16_t *vram, uint32_t tiles, uint16_t word, const uint16_t *cgram)
{
    int n = 0;
    for (int y = 1; y < 16; y += 4)
        for (int x = 1; x < 16; x += 4) {
            const uint16_t c = cgram[M3dWorldDot(vram, tiles, word, x, y)];
            n += (c & 31) >= 23 && (c >> 5 & 31) >= 9 && (c >> 5 & 31) <= 22 && (c >> 10 & 31) <= 8;
        }
    return n >= 11;
}

static int Measure(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, gh = w->nodes_h, cw = w->cells_w;
    uint8_t *liquid = malloc((size_t)(cw * w->cells_h)), *hangs = malloc((size_t)(gw * gh));
    if (!liquid || !hangs) { free(liquid); free(hangs); return 0; }
    for (int i = 0; i < cw * w->cells_h; i++) {
        const int one = w->apart ? 0 : Moves(tiles1, w->bg1[i]), two = Moves(tiles2, w->bg2[i]);
        w->moving[i] = (uint8_t)(one > two ? one : two);
        if (!w->moving[i] && Hot(vram, tiles2, w->bg2[i], cgram)) w->moving[i] = kM3dStirs;
    }
    FindEmitters(w, liquid);
    int black = 0;
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            const int i = y * gw + x, cell = (y >> 2) * cw + (x >> 2), px = (x & 3) * 4 + 2, py = (y & 3) * 4 + 2;
            w->walk[i] = (uint8_t)(liquid[cell] || !SoeCollisionSolid(Blocks(w->collision[cell]), px, py));
            int drawn = 0;
            for (int k = 0; k < 4 && !drawn; k++) drawn = M3dWorldDot(vram, tiles1, w->bg1[cell], px - 1 + (k & 1) * 2, py - 1 + (k >> 1) * 2);
            w->cover[i] = (uint8_t)(drawn != 0);
            const uint16_t c = cgram[drawn ? drawn : M3dWorldDot(vram, tiles2, w->bg2[cell], px, py)];
            black += (c & 31) + (c >> 5 & 31) + (c >> 10 & 31) < 6;
        }
    w->outdoors = black * 12 < gw * gh;
    /* Nobody walks here (a scene to look at): nothing says what is low, so nothing rises. */
    int stand = 0;
    for (int i = 0; i < gw * gh; i++) stand += w->walk[i];
    if (stand * 50 < gw * gh) memset(w->walk, 1, (size_t)(gw * gh));
    M3dLevels(w);
    M3dClassify(w, liquid, vram, tiles1, tiles2, cgram);
    Rise(w, w->low);
    if (w->apart) for (int i = 0; i < gw * gh; i++) w->high[i] = kCanopy, hangs[i] = 1;
    else Cover(w, hangs);
    Occupy(w, hangs);
    M3dClassifyCover(w, hangs);
    free(liquid);
    free(hangs);
    return 1;
}

int M3dWorldUpdate(M3dWorld *w, int room, const uint8_t *wram, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2,
                   const uint16_t *cgram, int shift_x, int shift_y)
{
    const int cw = wram[kCellsW], ch = W(wram, kCellsH);
    if (cw < 15 || ch < 13 || cw > kMaxSide || ch > kMaxSide || !Resize(w, cw, ch)) return 0;
    uint32_t hash = 0x811C9DC5u;
    for (int i = 0; i < cw * ch; i++) {
        const uint16_t stamp = W(wram, kBank7F + 2u * (uint32_t)i);
        if (stamp > 0xFFFA) return 0;
        w->bg1[i] = W(wram, kBank7F + stamp);
        w->bg2[i] = W(wram, kBank7F + stamp + 2u);
        w->collision[i] = W(wram, kBank7F + stamp + 4u);
        hash = (hash ^ stamp) * 0x01000193u;
        hash = (hash ^ w->collision[i]) * 0x01000193u;
    }
    w->shift_x = shift_x, w->shift_y = shift_y;
    if (w->room != room) w->apart = 0;
    const int parted = !w->apart && (shift_x || shift_y);
    w->apart |= parted;
    const int news = WatchTiles(room, vram) || parted;
    if (w->room == room && w->hash == hash && !news) return 1;
    if (!Measure(w, vram, tiles1, tiles2, cgram)) return 0;
    w->room = room, w->hash = hash;
    return 1;
}

/* ---- the model -------------------------------------------------------------------------------- */

/* A corner's height: the mean of the nodes around it; of those BG1 covers, for the cover. */
static float Corner(const M3dWorld *w, const float *height, const uint8_t *only, int gx, int gy)
{
    float sum = 0;
    int n = 0;
    for (int y = gy - 1; y <= gy; y++)
        for (int x = gx - 1; x <= gx; x++) {
            if (x < 0 || y < 0 || x >= w->nodes_w || y >= w->nodes_h) continue;
            const int i = y * w->nodes_w + x;
            if (only && !only[i]) continue;
            sum += height[i], n++;
        }
    return n ? sum / (float)n : 0;
}

/* A shifted sheet is not on the ground's grid: every node of the view gets its square, and empty dots leave holes. */
static void Overhead(const M3dWorld *w, M3dModel *m, int texture)
{
    M3dBeginMesh(m, texture, 0);
    for (int y = w->y; y < w->y + w->view_h; y += 16)
        for (int x = w->x; x < w->x + w->view_w; x += 16) {
            const float x0 = (float)x, y0 = (float)y, x1 = (float)(x + 16), y1 = (float)(y + 16), h = kCanopy;
            M3dQuad(m, (M3dVertex){ x0, h, y0 + h, x0, y0, 1 }, (M3dVertex){ x1, h, y0 + h, x1, y0, 1 },
                    (M3dVertex){ x1, h, y1 + h, x1, y1, 1 }, (M3dVertex){ x0, h, y1 + h, x0, y1, 1 });
        }
}

static void Sheet(const M3dWorld *w, M3dModel *m, int texture, const float *height, const uint8_t *only)
{
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            if (only && !only[gy * w->nodes_w + gx]) continue;
            M3dVertex v[4];
            for (int k = 0; k < 4; k++) {
                const int cx = gx + (k == 1 || k == 2), cy = gy + (k >= 2);
                const float px = (float)(cx * kM3dNode), py = (float)(cy * kM3dNode), h = Corner(w, height, only, cx, cy);
                v[k] = (M3dVertex){ px, h, py + h, px, py, 1 };
            }
            M3dQuad(m, v[0], v[1], v[2], v[3]);
        }
}

/* The art, faint, under the colour of what it is taken for; a line every cell and, darker with height, no light. */
static uint32_t Tinted(const M3dWorld *w, const uint8_t *surface, const float *height, int x, int y, uint32_t art)
{
    const int i = (y / kM3dNode) * w->nodes_w + x / kM3dNode, line = !(x & 15) || !(y & 15);
    if (w->view == kM3dGrid && !line) return art;
    const uint32_t c = M3dSurfaceColour(surface[i]);
    const float bright = (float)((art >> 16 & 255) + (art >> 8 & 255) + (art & 255)) / 765;
    const float k = line ? 1.15f : (0.35f + 0.5f * bright) * (1 + fminf(height[i], 120) / 200);
    uint32_t out = 0xFF000000u;
    for (int s = 0; s < 24; s += 8) out |= (uint32_t)fminf(255, (float)(c >> s & 255) * k) << s;
    return out;
}

static void Paint(const M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    uint32_t colour[128];
    const uint8_t *b = c->brightness;
#define ARGB(v) (0xFF000000u | (uint32_t)b[(v) & 31] << 16 | (uint32_t)b[(v) >> 5 & 31] << 8 | b[(v) >> 10 & 31])
    for (int i = 0; i < 128; i++) colour[i] = ARGB(c->cgram[i]);
    const int glow = M3dGlows(c, 1);
    for (int y = 0; y < w->view_h; y++)
        for (int x = 0; x < w->view_w; x++) {
            const int rx = x + w->x, ry = y + w->y, cell = (ry >> 4) * w->cells_w + (rx >> 4);
            const int ox = rx + w->shift_x, oy = ry + w->shift_y;
            const uint16_t word1 = ox < 0 || oy < 0 || ox >= w->w || oy >= w->h ? 0 : w->bg1[(oy >> 4) * w->cells_w + (ox >> 4)];
            const int one = M3dWorldDot(vram, tiles1, word1, ox, oy), two = M3dWorldDot(vram, tiles2, w->bg2[cell], rx, ry);
            const int over = one && (!two || (word1 & kPriority) || !(w->bg2[cell] & kPriority));
            const size_t o = (size_t)y * (size_t)w->view_w + (size_t)x;
            uint32_t ground = colour[two];
            if (one && two && !over && glow) ground = ARGB(M3dAdd(c->cgram[two], c->cgram[one], c->cgadsub & 0x40));
            /* What the cover hides was often never painted: where the lifted cover slides off it, a dark copy of the cover
             * instead of a black hole. */
            if (over && !(ground & 0xF0F0F0)) ground = 0xFF000000u | (colour[one] >> 2 & 0x3F3F3F);
            m->texture[0].argb[o] = w->view ? Tinted(w, w->ground, w->low, rx, ry, ground) : ground;
            m->texture[1].argb[o] = !over ? 0 : w->view && !w->apart ? Tinted(w, w->over, w->high, rx, ry, colour[one]) : colour[one];
        }
#undef ARGB
}

int M3dWorldModel(M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c,
                  int x0, int y0, int x1, int y1)
{
    x0 = (x0 < 0 ? 0 : x0) & -kM3dNode, y0 = (y0 < 0 ? 0 : y0) & -kM3dNode;
    x1 = (x1 > w->w ? w->w : x1 + 3) & -kM3dNode, y1 = (y1 > w->h ? w->h : y1 + 3) & -kM3dNode;
    if (x1 <= x0 || y1 <= y0) return 0;
    w->x = x0, w->y = y0, w->view_w = x1 - x0, w->view_h = y1 - y0;
    if (m->textures != 2 || m->texture[0].w != w->view_w || m->texture[0].h != w->view_h) {
        M3dFreeModel(m);
        M3dAddTexture(m, x0, y0, w->view_w, w->view_h);
        M3dAddTexture(m, x0, y0, w->view_w, w->view_h);
        if (m->failed) { M3dFreeModel(m); return 0; }
    }
    m->texture[0].x = m->texture[1].x = x0, m->texture[0].y = m->texture[1].y = y0;
    m->vertices = m->meshes = 0;
    Paint(w, m, vram, tiles1, tiles2, c);
    /* The cover first: where both lie at one height the first drawn stays. */
    if (w->apart) Overhead(w, m, 1);
    else Sheet(w, m, 1, w->high, w->cover);
    Sheet(w, m, 0, w->low, NULL);
    return !m->failed;
}
