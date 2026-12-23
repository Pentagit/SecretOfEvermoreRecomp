/*
 * 3D maps: the room taken apart, from what the running game holds (docs/renderer/README.md §4, §9).
 *
 *   room grid   $7F:0000, one word per 16x16 cell: an offset into bank $7F, where the stamp lies: BG1 word, BG2 word,
 *               collision word (checked in rooms $33 and $34: every cell equals the ROM decode). An object that changes state
 *               writes other ids into the grid, so a model built from it follows.
 *   tiles       VRAM; a word's character is the top left of four 8x8 tiles (+0, +1, +16, +17)
 *   parts       touching BG1 cells of one palette
 */
#include "soe_maps3d_model.h"

#include <stdlib.h>
#include <string.h>

#include "soe_debug_overlay.h"

enum { kBank7F = 0x10000, kCellsW = 0x08EE, kCellsH = 0x08F0, kPriority = 0x2000 };

static uint16_t W(const uint8_t *ram, uint32_t a) { return (uint16_t)(ram[a] | ram[a + 1] << 8); }

void M3dFreeScene(M3dScene *s)
{
    free(s->dots1);
    free(s->dots2);
    memset(s, 0, sizeof *s);
}

int M3dReadRoom(M3dScene *s, const uint8_t *wram)
{
    const int cw = wram[kCellsW], ch = W(wram, kCellsH);
    if (cw < 16 || ch < 14 || cw > kM3dMaxCells || ch > kM3dMaxCells) return 0;
    if (cw != s->cells_w || ch != s->cells_h || !s->dots1) {
        M3dFreeScene(s);
        s->cells_w = cw, s->cells_h = ch, s->w = cw * 16, s->h = ch * 16;
        s->dots1 = malloc(M3dPixels(s));
        s->dots2 = malloc(M3dPixels(s));
        if (!s->dots1 || !s->dots2) { M3dFreeScene(s); return 0; }
    }
    for (int i = 0; i < cw * ch; i++) {
        const uint16_t stamp = W(wram, kBank7F + 2u * (uint32_t)i);
        if (stamp > 0xFFFA) return 0;
        s->bg1[i] = W(wram, kBank7F + stamp);
        s->bg2[i] = W(wram, kBank7F + stamp + 2u);
        s->collision[i] = W(wram, kBank7F + stamp + 4u);
    }
    return 1;
}

static void Cell(const uint16_t *vram, uint32_t tiles, uint16_t word, uint8_t *out, int stride)
{
    const uint8_t row = (uint8_t)((word >> 10 & 7) * 16);
    const int flip_x = word & 0x4000, flip_y = word & 0x8000;
    for (int y = 0; y < 16; y++) {
        const int ty = flip_y ? 15 - y : y;
        for (int half = 0; half < 2; half++) {
            const uint32_t c = (word + (uint32_t)(ty >> 3) * 16 + (uint32_t)(flip_x ? 1 - half : half)) & 0x3FF;
            const uint32_t a = tiles + c * 16 + (uint32_t)(ty & 7);
            const uint32_t lo = vram[a & 0x7FFF], hi = vram[(a + 8) & 0x7FFF];
            uint8_t *p = out + y * stride + half * 8;
            for (int x = 0; x < 8; x++) {
                const int bit = flip_x ? x : 7 - x;
                const uint32_t dot = (lo >> bit & 1) | (lo >> (bit + 8) & 1) << 1 | (hi >> bit & 1) << 2 | (hi >> (bit + 8) & 1) << 3;
                p[x] = (uint8_t)(dot ? row + dot : 0);
            }
        }
    }
}

void M3dReadDots(M3dScene *s, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    for (int cy = 0; cy < s->cells_h; cy++)
        for (int cx = 0; cx < s->cells_w; cx++) {
            const int i = cy * s->cells_w + cx;
            const size_t o = (size_t)cy * 16 * (size_t)s->w + (size_t)cx * 16;
            Cell(vram, tiles1, s->bg1[i], s->dots1 + o, s->w);
            Cell(vram, tiles2, s->bg2[i], s->dots2 + o, s->w);
        }
}

/* FNV-1a over a 16x16 tile's 128 bytes: names a graphic without its palette or its slot. */
uint32_t M3dGraphicHash(const uint16_t *vram, uint32_t tiles, uint16_t word)
{
    uint32_t h = 0x811C9DC5u;
    for (int t = 0; t < 4; t++) {
        const uint32_t c = (word + (uint32_t)(t & 1) + (uint32_t)(t >> 1) * 16) & 0x3FF;
        for (uint32_t k = 0; k < 16; k++) {
            const uint16_t v = vram[(tiles + c * 16 + k) & 0x7FFF];
            h = (h ^ (v & 255)) * 0x01000193u;
            h = (h ^ (v >> 8)) * 0x01000193u;
        }
    }
    return h;
}

/* The cell's collision geometry as someone on its own plane meets it ($90:9DE8), 0 = free. */
static int Blocks(uint16_t word)
{
    if ((word >> 8 & 0xF) == 7) return 0xF;
    if ((word & 0x2000) && !(word & 0x0040)) return 0;
    return word & 0xF;
}

int M3dOpen(const M3dScene *s, int x, int y)
{
    return !SoeCollisionSolid(Blocks(s->collision[(y >> 4) * s->cells_w + (x >> 4)]), x & 15, y & 15);
}

static int CellDrawn(const M3dScene *s, int cell)
{
    const uint8_t *p = s->dots1 + (size_t)(cell / s->cells_w) * 16 * (size_t)s->w + (size_t)(cell % s->cells_w) * 16;
    for (int y = 0; y < 16; y++, p += s->w)
        for (int x = 0; x < 16; x++) if (p[x]) return 1;
    return 0;
}

static void Bounds(const M3dScene *s, M3dPart *p, int cell)
{
    const int cx = cell % s->cells_w * 16, cy = cell / s->cells_w * 16;
    for (int y = cy; y < cy + 16; y++)
        for (int x = cx; x < cx + 16; x++) {
            if (!s->dots1[(size_t)y * (size_t)s->w + (size_t)x]) continue;
            if (x < p->x0) p->x0 = x;
            if (x > p->x1) p->x1 = x;
            if (y < p->y0) p->y0 = y;
            if (y > p->y1) p->y1 = y;
        }
}

void M3dFindParts(M3dScene *s, const uint16_t *vram, uint32_t tiles1)
{
    const int cw = s->cells_w, cells = cw * s->cells_h;
    uint8_t drawn[kM3dMaxCells * kM3dMaxCells];
    int16_t todo[kM3dMaxCells * kM3dMaxCells];
    memset(s->part_of, 0, sizeof s->part_of);
    s->parts = 0;
    for (int i = 0; i < cells; i++) drawn[i] = (uint8_t)CellDrawn(s, i);
    for (int start = 0; start < cells && s->parts < kM3dMaxParts; start++) {
        if (!drawn[start] || s->part_of[start]) continue;
        M3dPart *p = &s->part[s->parts++];
        const uint8_t id = (uint8_t)s->parts;
        const uint16_t palette = s->bg1[start] & 0x1C00;
        int border = 0, light = 1, blocked = 0, n = 0;
        *p = (M3dPart){ .graphic = M3dGraphicHash(vram, tiles1, s->bg1[start]), .x0 = s->w, .y0 = s->h, .x1 = -1, .y1 = -1 };
        todo[n++] = (int16_t)start;
        s->part_of[start] = id;
        while (n) {
            const int c = todo[--n], x = c % cw, y = c / cw;
            const int near[4] = { x + 1 < cw ? c + 1 : -1, x ? c - 1 : -1, y + 1 < s->cells_h ? c + cw : -1, y ? c - cw : -1 };
            border |= near[0] < 0 || near[1] < 0 || near[2] < 0 || near[3] < 0;
            light &= !(s->bg1[c] & kPriority) && (s->bg2[c] & kPriority);
            blocked |= Blocks(s->collision[c]);
            Bounds(s, p, c);
            for (int k = 0; k < 4; k++) {
                if (near[k] < 0 || s->part_of[near[k]] || !drawn[near[k]] || (s->bg1[near[k]] & 0x1C00) != palette) continue;
                s->part_of[near[k]] = id;
                todo[n++] = (int16_t)near[k];
            }
        }
        p->kind = border ? kPartMask : light ? kPartLight : blocked ? kPartStanding : kPartFlat;
    }
}

int M3dHasDot(const M3dScene *s, int part, int x, int y)
{
    return x >= 0 && y >= 0 && x < s->w && y < s->h && s->part_of[(y >> 4) * s->cells_w + (x >> 4)] == part + 1 &&
           s->dots1[(size_t)y * (size_t)s->w + (size_t)x];
}

int M3dPartGone(const M3dScene *s, int x, int y)
{
    const int part = s->part_of[(y >> 4) * s->cells_w + (x >> 4)];
    return part && (s->part[part - 1].kind == kPartFlat || s->part[part - 1].kind == kPartStanding);
}

/* Mode 1: BG1 is over BG2 unless only BG2 has its priority bit. */
static int Bg1Wins(const M3dScene *s, int x, int y)
{
    const int cell = (y >> 4) * s->cells_w + (x >> 4);
    return (s->bg1[cell] & kPriority) || !(s->bg2[cell] & kPriority);
}

int M3dCleanDot(const M3dScene *s, int x, int y)
{
    const size_t o = (size_t)y * (size_t)s->w + (size_t)x;
    const int one = M3dPartGone(s, x, y) ? 0 : s->dots1[o], two = s->dots2[o];
    return one && (!two || Bg1Wins(s, x, y)) ? one : two;
}

uint16_t M3dAdd(uint16_t a, uint16_t b, int half)
{
    uint16_t out = 0;
    for (int shift = 0; shift < 15; shift += 5) {
        int v = (a >> shift & 31) + (b >> shift & 31);
        if (half) v >>= 1;
        out |= (uint16_t)((v > 31 ? 31 : v) << shift);
    }
    return out;
}

/* What the screen shows of a dot of BG `layer` (1, 2) with `under` of a sub screen layer (its bit) behind it: added, halved
 * or taken away, as the room's colour math says. */
uint16_t M3dThrough(const M3dColours *c, int layer, uint16_t top, uint16_t under, int bit)
{
    if (!(c->cgadsub & layer) || !(c->sub & bit)) return top;
    if (!(c->cgadsub & 0x80)) return M3dAdd(top, under, c->cgadsub & 0x40);
    uint16_t out = 0;
    for (int shift = 0; shift < 15; shift += 5) {
        int v = (top >> shift & 31) - (under >> shift & 31);
        if (v < 0) v = 0;
        out |= (uint16_t)((c->cgadsub & 0x40 ? v >> 1 : v) << shift);
    }
    return out;
}

int M3dGlows(const M3dColours *c, int layer) { return (c->cgadsub & 0x82) == 0x02 && (c->sub & layer); }

void M3dPaint(const M3dScene *s, const M3dColours *c, uint32_t *pictures)
{
    const size_t n = M3dPixels(s);
    uint32_t colour[128] = { 0 };
    const uint8_t *b = c->brightness;
#define ARGB(v) (0xFF000000u | (uint32_t)b[(v) & 31] << 16 | (uint32_t)b[(v) >> 5 & 31] << 8 | b[(v) >> 10 & 31])
    for (int i = 1; i < 128; i++) colour[i] = ARGB(c->cgram[i]);
    const int glow = M3dGlows(c, 1);
    for (int y = 0; y < s->h; y++)
        for (int x = 0; x < s->w; x++) {
            const size_t o = (size_t)y * (size_t)s->w + (size_t)x;
            const int one = s->dots1[o], two = s->dots2[o];
            pictures[o] = M3dAs(colour[one], kM3dIsThing);
            pictures[n + o] = colour[two];
            const int shell = M3dPartGone(s, x, y) ? 0 : one;
            if (shell && (!two || Bg1Wins(s, x, y))) pictures[2 * n + o] = colour[shell];
            else if (two && shell && glow) {
                const uint16_t sum = M3dAdd(c->cgram[two], c->cgram[shell], c->cgadsub & 0x40);
                pictures[2 * n + o] = ARGB(sum);
            } else pictures[2 * n + o] = colour[two];
        }
#undef ARGB
}
