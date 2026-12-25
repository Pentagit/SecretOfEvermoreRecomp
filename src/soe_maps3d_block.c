/*
 * 3D maps, blocks and cutouts (docs/renderer/props.md): a table, a slab, and what stands on or beside it.
 *
 * On the room's two sheets a table top waved and its chairs hung like cloth. A block is a cuboid with the drawing on its top and its front. A
 * cutout is a drawing that stands upright, as thick as wood. Both are named by a line of the room (soe_maps3d_rough.inc); signs are found by their graphic.
 */
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

/* The upper board, the lower one and the post of a sign in the woods, on BG2 with the leaves around it: those are the first six colours. */
static const uint32_t kSign[3] = { 0xDB1CD9C3, 0x83BF3A83, 0x906942B8 };
static const uint32_t kPost = 0x906942B8;
enum { kMaxBlocks = 24, kMaxCards = 96, kLeafColours = 6, kThick = 2, kStep = 16 };
enum { kMaxTubes = 24, kTubeNodes = 768, kLeastRadius = 8, kOnWall = -1 };      /* kOnWall: a cutout's v, it hangs just before the wall */
typedef struct Rect { int x0, y0, x1, y1, h, sign; float ground; int tube, colours, wall; } Rect;      /* tube: its number + 1 */
/* A pipe is as thick as it is painted: a rectangle is as wide as its pipe, or a net of the usual thin ones. */
static int Radius(const Rect *r) { return r->x1 - r->x0 == 48 && r->y1 - r->y0 > 48 ? 24 : kLeastRadius; }
static float s_swell[kMaxTubes][kTubeNodes];      /* per corner of a tube's net: how far it comes towards us */
static Rect s_block[kMaxBlocks], s_card[kMaxCards];
static int s_blocks, s_cards;

static int In(const Rect *r, int x, int y) { return x >= r->x0 && x < r->x1 && y >= r->y0 && y < r->y1; }

static const Rect *BlockAt(int x, int y)
{
    for (int n = 0; n < s_blocks; n++) if (In(&s_block[n], x, y)) return &s_block[n];
    return NULL;
}

static const Rect *CardAt(int x, int y)
{
    for (int n = 0; n < s_cards; n++) if (In(&s_card[n], x, y)) return &s_card[n];
    return NULL;
}

/* Where something flies before a pipe, the pipe is on BG2; before a block BG2 shows the block. */
static int Painted(const M3dWorld *w, const Rect *r, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int x, int y)
{
    if (x < r->x0 || x >= r->x1) return 0;
    if (y < r->y0 || y >= r->y1) y = y < r->y0 ? r->y0 : r->y1 - 1;          /* its ends are cut, not round */
    const uint16_t one = w->bg1[(y >> 4) * w->cells_w + (x >> 4)], two = w->bg2[(y >> 4) * w->cells_w + (x >> 4)];
    return (r->colours >> (one >> 10 & 7) & 1 && M3dWorldDot(vram, tiles1, one, x, y)) || (!BlockAt(x, y) && r->colours >> (two >> 10 & 7) & 1 && M3dWorldDot(vram, tiles2, two, x, y));
}

/* A pipe swells with the distance to its outline, as a circle does: so a bend is round too. */
static void Swell(const M3dWorld *w, Rect *r, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    const int across = (r->x1 - r->x0) / kM3dNode + 1, down = (r->y1 - r->y0) / kM3dNode + 1;
    const int radius = Radius(r), wide = 2 * radius + 1;
    if (across * down > kTubeNodes) { r->tube = 0; return; }
    for (int i = 0; i < across * down; i++) {
        const int x = r->x0 + i % across * kM3dNode, y = r->y0 + i / across * kM3dNode;
        int least = radius * radius;
        for (int k = 0; k < wide * wide; k++) {
            const int dx = k % wide - radius, dy = k / wide - radius, d = dx * dx + dy * dy;
            if (d < least && !Painted(w, r, vram, tiles1, tiles2, x + dx, y + dy)) least = d;
        }
        const float in = (float)radius - sqrtf((float)least);
        s_swell[r->tube - 1][i] = sqrtf((float)(radius * radius) - in * in);
    }
}

void M3dBlocksFind(const M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    int next = 0, tubes = 0;
    s_blocks = s_cards = 0;
    if (w->veil) return;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        const int wall = l->kind == kRoughCard && l->v == kOnWall;
        /* While a room changes, its number is new and the map in memory may still be the smaller one before. */
        const Rect r = { l->x0, l->y0, l->x1 < w->w ? l->x1 : w->w, l->y1 < w->h ? l->y1 : w->h, wall ? 0 : l->v, 0, 0, 0, l->colours, wall };
        if (r.x0 < 0 || r.y0 < 0 || r.x1 <= r.x0 || r.y1 <= r.y0) continue;
        if (l->kind == kRoughBlock && s_blocks < kMaxBlocks) s_block[s_blocks++] = r;
        if (l->kind == kRoughCard && s_cards < kMaxCards) s_card[s_cards++] = r;
        if (l->kind == kRoughTube && s_cards < kMaxCards && tubes < kMaxTubes) s_card[s_cards] = r, s_card[s_cards].tube = ++tubes, Swell(w, &s_card[s_cards++], vram, tiles1, tiles2);
    }
    for (int c = 0; c < w->cells_w * w->cells_h && s_cards < kMaxCards; c++) {
        const uint16_t word = w->bg2[c];
        if ((word >> 10 & 7) != 5) continue;
        const uint32_t is = M3dGraphicHash(vram, tiles2, word);
        if (is != kSign[0] && is != kSign[1]) continue;
        const int above = c - w->cells_w;
        if (is == kSign[1] && above >= 0 && M3dGraphicHash(vram, tiles2, w->bg2[above]) == kSign[0]) continue;       /* one sign with the board above */
        int down = c;
        while (down + w->cells_w < w->cells_w * w->cells_h) {
            const uint32_t below = M3dGraphicHash(vram, tiles2, w->bg2[down + w->cells_w]);
            if (below != kSign[1] && below != kPost) break;
            down += w->cells_w;
        }
        const int x = c % w->cells_w * 16;
        s_card[s_cards++] = (Rect){ x, c / w->cells_w * 16, x + 16, down / w->cells_w * 16 + 16, 0, 1, 0, 0, 0, 0 };
    }
}

static int OnTube(const Rect *r, int x, int y)
{
    const int across = (r->x1 - r->x0) / kM3dNode + 1, at = (y - r->y0) / kM3dNode * across + (x - r->x0) / kM3dNode;
    const float *swell = s_swell[r->tube - 1] + at;
    return swell[0] > 0 || swell[1] > 0 || swell[across] > 0 || swell[across + 1] > 0;
}

int M3dBlockNode(const M3dWorld *w, int node)
{
    const int x = node % w->nodes_w * kM3dNode, y = node / w->nodes_w * kM3dNode;
    if (BlockAt(x, y)) return 2;
    const Rect *card = CardAt(x, y);
    return card && !card->wall && (!card->tube || OnTube(card, x, y)) ? 2 : 0;       /* round a pipe and behind a flag the wall goes on */
}

/* 0: neither. 1: a cutout's dot, *under the one behind it. 2: a block's. */
int M3dBlockDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int x, int y, int one, int two, int *under)
{
    const Rect *card = CardAt(x, y);
    const int cw = w->cells_w, row = (y >> 4) * cw;
    if (card && card->sign && (two & 15) > kLeafColours) {
        *under = two & ~15 | 1;
        for (int d = 1; d < 16; d++)
            for (int s = -1; s < 2; s += 2) {
                const int at = (x & 15) + s * d, dot = at >= 0 && at < 16 ? M3dWorldDot(vram, tiles2, w->bg2[row + (x >> 4)], at, y) : 0;
                if (dot && (dot & 15) <= kLeafColours) { *under = dot; return 1; }
            }
        return 1;
    }
    if (card && card->tube && two && !BlockAt(x, y) && card->colours >> (two >> 4) & 1) {
        const int at = x >= 16 ? x - 16 : x + 16, dot = CardAt(at, y) ? 0 : M3dWorldDot(vram, tiles2, w->bg2[row + (at >> 4)], at, y);
        *under = dot;
        return 1;
    }
    if (card && card->wall && !one && two && card->colours >> (two >> 4) & 1) {
        /* Painted on the wall itself: the stone beside it goes on behind it. */
        for (int k = 1; k < 8; k++) {
            const int at = x + (k & 1 ? -16 : 16) * ((k + 1) / 2);
            if (at < 0 || at >= w->w || CardAt(at, y)) continue;
            *under = M3dWorldDot(vram, tiles2, w->bg2[row + (at >> 4)], at, y);
            return 1;
        }
        *under = two;
        return 1;
    }
    if (card && !card->sign && !card->tube && !card->wall && card->h > 0 && one && card->colours >> (one >> 4) & 1) {
        /* A statue on its plinth: behind it the artist put filler, the ground goes on as beside it. */
        *under = two;
        for (int k = 1; k < 10; k++) {
            const int at = x + (k & 1 ? -16 : 16) * ((k + 1) / 2);
            if (at < 0 || at >= w->w || CardAt(at, y)) continue;
            const int dot = M3dWorldDot(vram, tiles2, w->bg2[row + (at >> 4)], at, y);
            if (dot) { *under = dot; break; }
        }
        return 1;
    }
    /* Something on BG2 before a carpet that BG1 paints once more: the flame of a torch at a free pillar. */
    if (card && !card->sign && !card->tube && !card->wall && card->h > 0 && two && card->colours >> (two >> 4) & 1) { *under = one ? one : two; return 1; }
    if (card && !card->sign && one && (!card->colours || card->colours >> (one >> 4) & 1)) {
        /* The artist left out of BG2 what a thing hides: the tile beside it has it, if it has something on BG1 at all. */
        for (int k = 0; k < 4; k++) {
            static const signed char way[4] = { -16, 16, -32, 32 };
            const int at = x + way[k];
            if (at < 0 || at >= w->w || CardAt(at, y)) continue;
            const int dot = M3dWorldDot(vram, tiles1, w->bg1[row + (at >> 4)], at, y);
            *under = dot ? dot : two;
            return 1;
        }
        *under = two;
        return 1;
    }
    return BlockAt(x, y) ? 2 : 0;
}

void M3dBlockShade(M3dWorld *w, int x0, int x1, float z0, float z1, float top)
{
    for (int z = (int)floorf(z0 / kM3dNode); (float)(z * kM3dNode) < z1; z++)
        for (int x = x0 / kM3dNode; x < (x1 + kM3dNode - 1) / kM3dNode; x++) {
            const int i = z * w->nodes_w + x;
            if (z < 0 || z >= w->nodes_h || x < 0 || x >= w->nodes_w) continue;
            w->top[i] = fmaxf(w->top[i], top), w->top_down[i] = fmaxf(w->top_down[i], top);
        }
    w->tallest = fmaxf(w->tallest, top);
}

void M3dBlocksStand(M3dWorld *w)
{
    for (int n = 0; n < s_blocks; n++) {
        Rect *b = &s_block[n];
        const int high = abs(b->h);
        b->ground = M3dWorldLevel(w, b->x0 + 8, b->y1 + 4 < w->h ? b->y1 + 4 : w->h - 1);
        for (int y = b->y0; y < b->y1; y += kM3dNode)
            for (int x = b->x0; x < b->x1; x += kM3dNode) {
                const int i = y / kM3dNode * w->nodes_w + x / kM3dNode;
                w->low[i] = w->high[i] = b->ground, w->level[i] = b->ground + (b->h < 0 && y < b->y1 - high ? (float)high : 0);
            }
        M3dBlockShade(w, b->x0, b->x1, (float)(b->y0 + high) + b->ground, (float)b->y1 + b->ground, b->ground + (float)high);
    }
    for (int n = 0; n < s_cards; n++) {
        Rect *c = &s_card[n];
        c->ground = 0;
        if (c->wall) {
            /* Its foot is as high as the wall is there, and three pixels before it. */
            float most = 0;
            for (int x = c->x0 / kM3dNode; x < c->x1 / kM3dNode; x++) {
                const int i = (c->y1 - 1) / kM3dNode * w->nodes_w + x;
                most = fmaxf(most, w->cover[i] ? w->high[i] : w->low[i]);
            }
            c->ground = most - (float)(kM3dNode - 3);
            continue;
        }
        int on = 0;
        for (int k = 0; k < s_blocks && !on; k++) if (In(&s_block[k], c->x0, c->y1 - 1)) c->ground = s_block[k].ground, on = 1;
        if (!on) c->ground = M3dWorldLevel(w, (c->x0 + c->x1) / 2, c->y1 + 2 < w->h ? c->y1 + 2 : w->h - 1);
        for (int y = c->y0; y < c->y1 && !on && !c->tube; y += kM3dNode)
            for (int x = c->x0; x < c->x1; x += kM3dNode) {
                const int i = y / kM3dNode * w->nodes_w + x / kM3dNode;
                if (!CardAt(x, y) || M3dBlockNode(w, i) != 2) continue;
                w->low[i] = w->high[i] = c->ground, w->level[i] = c->ground;
            }
        const float foot = (float)(c->y1 + c->h) + c->ground;
        /* What a pipe hides stays behind it. */
        for (int y = c->y0; y < c->y1 && c->tube; y += kM3dNode)
            for (int x = c->x0; x < c->x1; x += kM3dNode) {
                const int i = y / kM3dNode * w->nodes_w + x / kM3dNode;
                const float most = foot - (float)(y + kM3dNode) - 4;
                if (!OnTube(c, x, y)) continue;
                w->low[i] = fminf(w->low[i], most), w->high[i] = fminf(w->high[i], most);
            }
        /* What hangs high and is wider than tall (a rope over a river) is no wall: it throws no shadow of one. */
        if (c->h < 32 || c->y1 - c->y0 > c->x1 - c->x0)
            M3dBlockShade(w, c->x0 + 4, c->x1 - 4, foot - 4, foot, c->ground + (float)(c->h + c->y1 - c->y0) * 0.8f);
    }
}

static int Seen(const M3dWorld *w, const Rect *r) { return r->x0 < w->x + w->view_w && r->x1 > w->x && r->y0 < w->y + w->view_h && r->y1 > w->y; }

/* A face of the drawing, in pieces: x from .. to, rows from .. to; `flat` on top at height h, else upright on the row z. */
static void Face(M3dModel *m, const Rect *r, int y0, int y1, int level, float h, float z, float light)
{
    for (int y = y0; y < y1; y += kStep)
        for (int x = r->x0; x < r->x1; x += kStep) {
            const int xe = x + kStep < r->x1 ? x + kStep : r->x1, ye = y + kStep < y1 ? y + kStep : y1;
            const float a = level ? h : h + (float)(y1 - y), b = level ? h : h + (float)(y1 - ye), za = level ? (float)y + h : z, zb = level ? (float)ye + h : z;
            M3dQuad(m, (M3dVertex){ (float)x, a, za, (float)x, (float)y, light }, (M3dVertex){ (float)xe, a, za, (float)xe, (float)y, light },
                    (M3dVertex){ (float)xe, b, zb, (float)xe, (float)ye, light }, (M3dVertex){ (float)x, b, zb, (float)x, (float)ye, light });
        }
}

/* What comes towards us rises as much, so from straight above it is where it was painted. */
static void Tube(M3dModel *m, const Rect *r, float base, float z)
{
    const int across = (r->x1 - r->x0) / kM3dNode + 1, down = (r->y1 - r->y0) / kM3dNode + 1;
    const float *swell = s_swell[r->tube - 1];
    for (int y = 0; y + 1 < down; y++)
        for (int x = 0; x + 1 < across; x++) {
            M3dVertex v[4];
            for (int k = 0; k < 4; k++) {
                const int cx = x + (k == 1 || k == 2), cy = y + (k >= 2), row = r->y0 + cy * kM3dNode;
                const float out = swell[cy * across + cx], px = (float)(r->x0 + cx * kM3dNode);
                v[k] = (M3dVertex){ px, base + (float)(r->y1 - row) + out, z + out, px, (float)row, 0.72f + 0.35f * out / (float)Radius(r) };
            }
            M3dQuad(m, v[0], v[1], v[2], v[3]);
        }
}

void M3dBlocksModel(const M3dWorld *w, M3dModel *m)
{
    if (s_blocks) M3dBeginMesh(m, 0, 0);
    for (int n = 0; n < s_blocks; n++) {
        const Rect *b = &s_block[n];
        const int high = abs(b->h);
        const float g = b->ground, top = g + (float)high;
        if (!Seen(w, b)) continue;
        Face(m, b, b->y0, b->y1 - high, 1, top, 0, 1);
        Face(m, b, b->y1 - high, b->y1, 0, g, (float)b->y1 + g, 1);
        for (int side = 0; side < 2 && !w->flat; side++)
            for (int y = b->y0; y < b->y1 - high; y += kStep) {
                const int ye = y + kStep < b->y1 - high ? y + kStep : b->y1 - high;
                const float x = (float)(side ? b->x1 : b->x0), u = side ? x - 1.5f : x + 1.5f, v = (float)b->y1;        /* the front's last dots */
                M3dQuad(m, (M3dVertex){ x, top, (float)y + top, u, v - (float)high + 1, 0.6f }, (M3dVertex){ x, top, (float)ye + top, u, v - (float)high + 1, 0.6f },
                        (M3dVertex){ x, g, (float)ye + top, u, v - 1, 0.5f }, (M3dVertex){ x, g, (float)y + top, u, v - 1, 0.5f });
            }
    }
    if (s_cards) M3dBeginMesh(m, 3, 0);
    for (int n = 0; n < s_cards; n++) {
        const Rect *c = &s_card[n];
        if (!Seen(w, c)) continue;
        const float base = c->ground + (float)c->h, z = (float)c->y1 + base;
        if (c->tube) { Tube(m, c, base, z); continue; }
        Face(m, c, c->y0, c->y1, 0, base, z, 1);
        for (int d = 1; d <= kThick && c->h <= 8 && !c->wall && !w->flat; d++) Face(m, c, c->y0, c->y1, 0, base, z - (float)d, d == kThick ? 0.7f : 0.45f);
    }
}
