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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "soe_debug_overlay.h"
#include "soe_maps3d_lava.h"
#include "soe_maps3d_props.h"
#include "soe_maps3d_panel.h"
#include "soe_maps3d_water.h"

enum { kBank7F = 0x10000, kCellsW = 0x08EE, kCellsH = 0x08F0, kPriority = 0x2000, kMaxSide = 255, kLiquid = 6, kBlock = 3, kLedge = 14 /* nodes */, kWindow = 32, kWindows = 2 };
#define kWall 40.0f
#define kFront 96.0f             /* a wall seen from the south, where no line of soe_maps3d_rough.inc says more */
#define kSteep 3.0f              /* pixels up per pixel, from any other side: built walls */
#define kSlope 1.5f              /* rocks under the open sky; leaves rise 1 */
#define kBank 0.45f              /* leaves that rise to the dark of a wood: any steeper, and their paint is pulled long */
#define kWood 18.0f              /* how high they are there */
#define kBed 0.2f                /* a bed of leaves: hardly at all, over kBedMost no more */
#define kBedMost 10.0f
#define kTallThing 48.0f         /* a known tile of a pillar, a wall, a tree */
#define kCrown 72.0f
#define kCanopy 44.0f
#define kCeiling 1000.0f
#define kTear 24.0f
#define kSide 0.62f              /* the light on a side nobody painted */

/* The rooms under the open sky, a bit each. The picture does not tell: a jungle at night has more black in it than a cellar. */
static const uint32_t kOpenSky[4] = { 0xBE080FFEu, 0x058E88E7u, 0x3E0DD003u, 0x1C411FE4u };

static uint16_t W(const uint8_t *ram, uint32_t a) { return (uint16_t)(ram[a] | ram[a + 1] << 8); }

/* ---- the room --------------------------------------------------------------------------------- */

static void Release(M3dWorld *w)
{
    free(w->bg1); free(w->bg2); free(w->collision); free(w->moving);
    free(w->level); free(w->ground); free(w->over);
    free(w->tile1); free(w->tile2); free(w->said[0]); free(w->said[1]); free(w->meant); free(w->beside); free(w->pit); free(w->pit_over); free(w->solid); free(w->edged); free(w->relief); free(w->gloom); free(w->marks); free(w->grass); free(w->tinted); free(w->roofed); free(w->hutted); free(w->backing); free(w->plain); free(w->hut_bare);
    free(w->walk); free(w->cover); free(w->low); free(w->high); free(w->top); free(w->top_down); free(w->crown); free(w->near_top); free(w->rim);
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
    w->low = malloc(nodes * sizeof(float)), w->high = malloc(nodes * sizeof(float)), w->top = malloc(nodes * sizeof(float)), w->top_down = malloc(nodes * sizeof(float)), w->crown = calloc(nodes, sizeof(float));
    w->near_top = malloc(cells * sizeof(float));
    w->level = calloc(nodes, sizeof(float)), w->ground = calloc(nodes, 1), w->over = calloc(nodes, 1);
    w->tile1 = calloc(cells, sizeof *w->tile1), w->tile2 = calloc(cells, sizeof *w->tile2);
    w->said[0] = malloc(nodes * sizeof(float)), w->said[1] = malloc(nodes * sizeof(float));
    w->meant = malloc(nodes), w->beside = calloc(nodes, sizeof *w->beside);
    w->pit = calloc(nodes, 1), w->pit_over = calloc(nodes, 1), w->solid = calloc(nodes, sizeof *w->solid), w->edged = calloc(nodes, 1), w->relief = calloc(nodes, sizeof *w->relief), w->gloom = calloc(nodes, sizeof *w->gloom), w->marks = calloc(nodes, 1), w->grass = calloc(cells, 1), w->tinted = calloc(nodes, 1), w->roofed = calloc(cells, 1), w->hutted = calloc(cells, 1), w->backing = calloc(cells, 1), w->plain = calloc(nodes, 1), w->hut_bare = calloc(cells, sizeof *w->hut_bare);
    w->rim = calloc(nodes, 1);
    if (w->rim && w->pit && w->pit_over && w->solid && w->edged && w->relief && w->gloom && w->marks && w->tinted && w->grass && w->roofed && w->hutted && w->backing && w->plain && w->hut_bare && w->meant && w->beside && w->said[0] && w->said[1] && w->tile1 && w->tile2 && w->level && w->ground && w->over && w->bg1 && w->bg2 && w->collision && w->moving && w->walk && w->cover && w->low && w->high && w->top && w->top_down && w->crown && w->near_top) return 1;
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

/* Only what the room's two maps show is news: the rest of VRAM belongs to the characters, who change with every step. */
static int WatchTiles(const M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    static uint8_t shown[0x800];
    int news = 0;
    memset(shown, 0, sizeof shown);
    for (int i = 0; i < w->cells_w * w->cells_h; i++)
        for (int t = 0; t < 4; t++) {
            const uint32_t part = (uint32_t)(t & 1) + (uint32_t)(t >> 1) * 16;
            shown[(tiles1 / 16 + ((w->bg1[i] + part) & 0x3FF)) & 0x7FF] = shown[(tiles2 / 16 + ((w->bg2[i] + part) & 0x3FF)) & 0x7FF] = 1;
        }
    if (s_watch.room != room) {
        memset(s_watch.moving, 0, sizeof s_watch.moving);
        s_watch.room = room;
    } else if (memcmp(s_watch.vram, vram, sizeof s_watch.vram)) {
        for (int c = 0; c < 0x800; c++)
            if (s_watch.moving[c] < kM3dBurns && memcmp(s_watch.vram + c * 16, vram + c * 16, 32)) {
                const uint8_t now = Changed(s_watch.vram + c * 16, vram + c * 16) >= 8 ? kM3dBurns : kM3dStirs;
                if (now > s_watch.moving[c]) s_watch.moving[c] = now, news |= shown[c];
            }
    }
    memcpy(s_watch.vram, vram, sizeof s_watch.vram);
    return news;
}

int M3dMoves(uint32_t tiles, uint16_t word)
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

/* A plain square is the bay in one room and the void in another: water when it touches water, else unknown. */
static void WaterBeside(const M3dWorld *w, const M3dTile **tile)
{
    static const M3dTile water = { 0, kM3dFixture, kWater, 0, 0, 0 };
    const int cw = w->cells_w, n = cw * w->cells_h;
    for (int more = 1; more;) {
        more = 0;
        for (int i = 0; i < n; i++) {
            if (!tile[i] || tile[i]->stands != kWaterBeside) continue;
            const int beside[4] = { i % cw ? i - 1 : -1, i % cw < cw - 1 ? i + 1 : -1, i - cw, i + cw };
            for (int k = 0; k < 4; k++)
                if (beside[k] >= 0 && beside[k] < n && tile[beside[k]] && tile[beside[k]]->stands == kWater) { tile[i] = &water, more = 1; break; }
        }
    }
    for (int i = 0; i < n; i++) if (tile[i] && tile[i]->stands == kWaterBeside) tile[i] = NULL;
}

/* Graphics that move and have no name yet: perhaps only their resting picture has one, and that comes round again. */
static struct { uint32_t tiles; uint16_t word; } s_unnamed[64];
static int s_unnamed_n;

static int Named(const uint16_t *vram)
{
    for (int i = 0; i < s_unnamed_n; i++) if (M3dTileOf(M3dGraphicHash(vram, s_unnamed[i].tiles, s_unnamed[i].word))) return 1;
    return 0;
}

/* Looks the room's graphics up. One that is animated keeps the name it was once known by. */
static void NameTiles(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    static const M3dTile *known[2][0x400];
    static uint8_t looked[2][0x400];
    static int in = -1;
    if (in != room) memset(known, 0, sizeof known), in = room;
    memset(looked, 0, sizeof looked);
    s_unnamed_n = 0;
    for (int i = 0; i < w->cells_w * w->cells_h; i++)
        for (int k = 0; k < 2; k++) {
            const uint16_t word = k ? w->bg2[i] : w->bg1[i], slot = word & 0x3FF;
            if (!looked[k][slot]) {
                const M3dTile *t = M3dTileOf(M3dGraphicHash(vram, k ? tiles2 : tiles1, word));
                if (t || !M3dMoves(k ? tiles2 : tiles1, word)) known[k][slot] = t;
                looked[k][slot] = 1;
                if (!known[k][slot] && s_unnamed_n < 64 && M3dMoves(k ? tiles2 : tiles1, word)) s_unnamed[s_unnamed_n].tiles = k ? tiles2 : tiles1, s_unnamed[s_unnamed_n++].word = word;
            }
            (k ? w->tile2 : w->tile1)[i] = k || !w->apart ? known[k][slot] : NULL;
        }
    WaterBeside(w, w->tile1);
    WaterBeside(w, w->tile2);
}

const M3dTile kM3dShoreTile = { 0, kM3dFixture, kWater, 0, 0, 0 }, kM3dTarTile = { 0, kM3dFixture, kWater, 0, 0, 0 };

/* Nothing that stands or shines: the ground of some room, or nobody said. */
static int Plain(const M3dTile *t) { return !t || (!t->shines && (t->stands == kStays || t->stands == kLies)); }

/* A single still tile of water on BG1, with none beside it, is something else here (the corner of a pipe in 0x12). */
static void LoneWater(M3dWorld *w)
{
    const int cw = w->cells_w, n = cw * w->cells_h;
#define WET(C) ((w->tile1[C] && w->tile1[C]->stands == kWater) || (w->tile2[C] && w->tile2[C]->stands == kWater))
    for (int i = 0; i < n; i++)
        if (w->tile1[i] && w->tile1[i]->stands == kWater && !w->moving[i] && !(w->tile2[i] && w->tile2[i]->stands == kWater)
            && !(i % cw && WET(i - 1)) && !(i % cw < cw - 1 && WET(i + 1)) && !(i >= cw && WET(i - cw)) && !(i + cw < n && WET(i + cw))) w->tile1[i] = NULL;
#undef WET
}

/* Where someone described a piece of the water, the rest of it is water too: from the known tiles it spreads over what touches
 * them and is as blue, whole tiles first. In a tile with a shore each dot counts for itself (kM3dShoreTile, wet). */
static void SpreadWater(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    static const M3dTile water = { 0, kM3dFixture, kWater, 0, 0, 0 };
    const int cw = w->cells_w, n = cw * w->cells_h;
    int used[128] = { 0 }, all = 0, pale = 0;
    uint8_t blue[128];
    memset(w->wet, 0, sizeof w->wet);
    for (int i = 0; i < 128; i++) {
        const int r = cgram[i] & 31, g = cgram[i] >> 5 & 31, b = cgram[i] >> 10 & 31;
        blue[i] = (i & 15) && b >= r + 4 && b >= g;
    }
#define BLUE(count, map, tiles, at) int count = 0; for (int k = 0; k < 64; k++) count += blue[M3dWorldDot(vram, tiles, (map)[at], k % 8 * 2 + (k >> 3 & 1), k / 8 * 2)]
    for (int i = 0; i < n; i++)
        for (int k = 0; w->tile2[i] && w->tile2[i]->stands == kWater && k < 64; k++) used[M3dWorldDot(vram, tiles2, w->bg2[i], k % 8 * 2, k / 8 * 2)]++, all++;
    for (int i = 0; i < 128; i++) w->wet[i] = blue[i] && used[i] * 250 > all;
    if (!all) return;
    /* A fall that ends in the pool is blue too, but pale with foam: as water it lay there like a pond, and nothing fell any more. */
    for (int i = 0; i < 128; i++) if (used[i] * 50 > all && (cgram[i] & 31) > pale) pale = cgram[i] & 31;
    for (int i = 0; i < 128; i++) blue[i] &= (cgram[i] & 31) <= pale + 3;
    for (int more = 1; more;) {
        more = 0;
        for (int i = 0; i < n; i++) {
            if (!Plain(w->tile2[i]) || !((i % cw && w->tile2[i - 1] && w->tile2[i - 1]->stands == kWater) ||
                (i % cw < cw - 1 && w->tile2[i + 1] && w->tile2[i + 1]->stands == kWater) || (i >= cw && w->tile2[i - cw] && w->tile2[i - cw]->stands == kWater) ||
                (i + cw < n && w->tile2[i + cw] && w->tile2[i + cw]->stands == kWater))) continue;
            BLUE(dots, w->bg2, tiles2, i);
            if (dots < 60) continue;
            for (int k = 0; k < 64; k++) { const int dot = M3dWorldDot(vram, tiles2, w->bg2[i], k % 8 * 2, k / 8 * 2); if (blue[dot]) w->wet[dot] = 1; }
            w->tile2[i] = &water, more = 1;
        }
    }
    for (int i = 0; i < n; i++) {
        int near = 0;
        for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) {
            const int c = i + y * cw + x;
            near |= i % cw + x >= 0 && i % cw + x < cw && c >= 0 && c < n && w->tile2[c] && w->tile2[c]->stands == kWater && w->tile2[c] != &kM3dShoreTile;
        }
        if (!near) continue;
        BLUE(under, w->bg2, tiles2, i);
        BLUE(over, w->bg1, tiles1, i);
        if (Plain(w->tile2[i]) && under >= 3) {
            w->tile2[i] = &kM3dShoreTile;       /* the shore may have the same blue in a palette of its own */
            for (int k = 0; k < 64; k++) { const int dot = M3dWorldDot(vram, tiles2, w->bg2[i], k % 8 * 2, k / 8 * 2); if (blue[dot]) w->wet[dot] = 1; }
        }
        if (!w->apart && Plain(w->tile1[i]) && w->moving[i] && over >= 3) w->tile1[i] = &kM3dShoreTile;
    }
#undef BLUE
}

/* A lily on BG1 may bring a whole square of the water's colour with it, in its own palette. The game does not show it; with waves, light and mist on the water it
 * was a dull square round every lily of 0x65. */
static void FindBacking(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    enum { kLeast = 16 };       /* of 64 dots */
    for (int i = 0; i < w->cells_w * w->cells_h; i++) {
        int count[128] = { 0 }, most = 0;
        w->backing[i] = 0;
        if (w->apart || !w->tile2[i] || w->tile2[i]->stands != kWater || (w->tile1[i] && w->tile1[i]->stands == kWater)) continue;
        for (int k = 0; k < 64; k++) {
            const int x = k % 8 * 2, y = k / 8 * 2, one = M3dWorldDot(vram, tiles1, w->bg1[i], x, y), two = M3dWorldDot(vram, tiles2, w->bg2[i], x, y);
            if (one && two && cgram[one] == cgram[two] && ++count[one] > count[most]) most = one;
        }
        if (count[most] >= kLeast) w->backing[i] = (uint8_t)most;
    }
}

/* The dark outside a room: black, or a grey nearly as dark. Dark earth has a hue. */
static int Unlit(const int c[3])
{
    enum { kBlack = 6, kGrey = 13 };        /* steps of 31 in all three colours together */
    const int sum = c[0] + c[1] + c[2];
    return sum <= kBlack || (sum <= kGrey && abs(c[0] - c[1]) <= 1 && abs(c[1] - c[2]) <= 1 && abs(c[0] - c[2]) <= 1);
}

/* Cells of one colour but for a few dots: the frame round a room, the dark outside it. */
static void FindPlain(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    enum { kLike = 3, kOdd = 20 };        /* steps of 31 in all three colours together; dots of 256 */
    int black[128] = { 0 };
    double light_all = 0, lit = 0;
    w->black = 0;
    for (int i = 0; i < w->cells_w * w->cells_h; i++) {
        int c[256][3], light[16] = { 0 }, plain = 0, last = 0;
        for (int k = 0; k < 256; k++) {
            int dot = w->apart || w->veil ? 0 : M3dWorldDot(vram, tiles1, w->bg1[i], k & 15, k >> 4);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[i], k & 15, k >> 4);
            const uint16_t v = cgram[last = dot];
            c[k][0] = v & 31, c[k][1] = v >> 5 & 31, c[k][2] = v >> 10 & 31;
            light[(k >> 6) * 4 + (k >> 2 & 3)] += !Unlit(c[k]);
            if (!Unlit(c[k])) light_all += c[k][0] + c[k][1] + c[k][2], lit++;
        }
        for (int from = 0; from < 256 && !plain; from += 119) {
            int odd = 0;
            for (int k = 0; k < 256 && odd <= kOdd; k++) odd += abs(c[k][0] - c[from][0]) + abs(c[k][1] - c[from][1]) + abs(c[k][2] - c[from][2]) > kLike;
            if (odd <= kOdd) plain = Unlit(c[from]) ? kM3dPlainBlack : kM3dPlainColour;
        }
        if (plain == kM3dPlainBlack && ++black[last] > black[w->black]) w->black = last;
        for (int k = 0; k < 16; k++) w->plain[(i / w->cells_w * 4 + (k >> 2)) * w->nodes_w + i % w->cells_w * 4 + (k & 3)] = (uint8_t)(plain | (light[k] ? 0 : kM3dBlackNode));
    }
    w->drawn = lit > 0 ? (float)(light_all / lit / 93) : 1;
    /* Black between a floor and a wall is the room's own black. A dark grey shade on a cave's floor (0x30) is none: holes opened in it. */
    const uint16_t is = cgram[w->black];
    for (int i = 0; i < w->nodes_w * w->nodes_h; i++) {
        if (!(w->plain[i] & kM3dBlackNode)) continue;
        const int x = i % w->nodes_w, y = i / w->nodes_w, cell = (y >> 2) * w->cells_w + (x >> 2);
        for (int k = 0; k < 16; k++) {
            const int px = (x & 3) * 4 + (k & 3), py = (y & 3) * 4 + (k >> 2);
            int dot = w->apart || w->veil ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], px, py);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], px, py);
            const uint16_t v = cgram[dot];
            if (abs((v & 31) - (is & 31)) + abs((v >> 5 & 31) - (is >> 5 & 31)) + abs((v >> 10 & 31) - (is >> 10 & 31)) > 3) { w->plain[i] &= (uint8_t)~kM3dBlackNode; break; }
        }
    }
}

/* A line of soe_maps3d_rough.inc knows the palette the tar is painted with. The tar is that palette's colour that fills whole
 * tiles; a bubble in it and a bank beside it keep their own dots. */
static void FindTar(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles2)
{
    int next = 0, palette = -1, plain[128] = { 0 };
    w->tar = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughTar) palette = l->v;
    if (palette < 0) return;
    for (int pass = 0; pass < 2; pass++) {
        for (int i = 0; i < w->cells_w * w->cells_h; i++) {
            if ((w->bg2[i] >> 10 & 7) != palette) continue;
            int first = M3dWorldDot(vram, tiles2, w->bg2[i], 0, 0), same = 0, tar = 0;
            for (int k = 0; k < 256; k++) { const int dot = M3dWorldDot(vram, tiles2, w->bg2[i], k & 15, k >> 4); same += dot == first, tar += dot == w->tar; }
            if (!pass && same == 256 && first) plain[first]++;
            if (pass && tar >= 8) w->tile2[i] = &kM3dTarTile;
        }
        for (int d = 1; !pass && d < 128; d++) if (plain[d] > plain[w->tar]) w->tar = d;
        if (!w->tar) return;
    }
    w->wet[w->tar] = 1;
}

/* BG1 behind the water, seen through it: a slope under the surface, the water's bed there. */
int M3dSunken(const M3dWorld *w, int cell)
{
    return w->water && !w->apart && w->tile2[cell] && w->tile2[cell]->stands == kWater && w->tile2[cell] != &kM3dTarTile && (w->bg2[cell] & kPriority) && !(w->bg1[cell] & kPriority);
}

static int Shines(const M3dWorld *w, int cell)
{
    return (w->tile1[cell] && w->tile1[cell]->shines) || (w->tile2[cell] && w->tile2[cell]->shines);
}

/* Somebody said that an animal moves here: a hen's comb is as red as one. */
static int Alive(const M3dWorld *w, int room, int cell)
{
    const M3dTile *t = w->tile1[cell] ? w->tile1[cell] : w->tile2[cell];
    return (t && t->is == kM3dCreature) || M3dShapeAlive(room, (float)(cell % w->cells_w * 16 + 8), (float)(cell / w->cells_w * 16 + 8));
}

/* BG1 behind BG2, there only to be added to it by colour math: daylight on a wall (whether it is added: M3dLightsOfRoom). */
static int Daylight(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int cell)
{
    if (w->apart || (w->bg1[cell] & kPriority) || !(w->bg2[cell] & kPriority)) return 0;
    int n = 0;
    for (int k = 0; k < 16; k++) n += M3dWorldDot(vram, tiles1, w->bg1[cell], (k & 3) * 4 + 1, (k >> 2) * 4 + 1) && M3dWorldDot(vram, tiles2, w->bg2[cell], (k & 3) * 4 + 1, (k >> 2) * 4 + 1);
    return n >= 6;
}

/* A light that is only a piece of a lake. */
static int OverLava(const M3dWorld *w, const M3dEmitter *e)
{
    int lava = 0, all = 0;
    for (int y = e->y0 / 16; y < e->y1 / 16 && y < w->cells_h; y++)
        for (int x = e->x0 / 16; x < e->x1 / 16 && x < w->cells_w; x++) lava += M3dLavaCell(y * w->cells_w + x), all++;
    return lava * 3 > all;
}

/* A window each in the many huts of one room, not a pattern that BG1 adds all over the place. */
static int Apart(const M3dWorld *w, int from)
{
    enum { kFar = 160 };
    for (int i = from; i < w->emitters; i++)
        for (int k = from; k < i; k++) if (abs(w->emitter[i].x0 - w->emitter[k].x0) < kFar && abs(w->emitter[i].y0 - w->emitter[k].y0) < kFar) return 0;
    return 1;
}

/* Fires that never move, and windows: connected cells of `mark` are one light. */
static void FindStill(M3dWorld *w, const uint8_t *mark, int kind)
{
    const int cw = w->cells_w, cells = cw * w->cells_h;
    uint8_t *seen = calloc((size_t)cells, 1);
    int *todo = malloc((size_t)cells * sizeof *todo);
    for (int start = 0; seen && todo && start < cells; start++) {
        if (mark[start] != kind || seen[start]) continue;
        int end = 1, x0 = cw, y0 = w->cells_h, x1 = 0, y1 = 0;
        todo[0] = start, seen[start] = 1;
        for (int n = 0; n < end; n++) {
            const int c = todo[n], x = c % cw, y = c / cw;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
            const int near[4] = { x + 1 < cw ? c + 1 : -1, x ? c - 1 : -1, y + 1 < w->cells_h ? c + cw : -1, y ? c - cw : -1 };
            for (int k = 0; k < 4; k++) if (near[k] >= 0 && mark[near[k]] == kind && !seen[near[k]]) seen[near[k]] = 1, todo[end++] = near[k];
        }
        /* A candlestick shines at its top. Where its topmost tile is not one that shines, it is out. */
        const M3dTile *t = w->tile1[start] ? w->tile1[start] : w->tile2[start];
        if (kind == kEmitStill && x0 == x1 && t && t->shines && t->height >= 40 && t->foot + 16 <= t->height) continue;
        const int y2 = kind == kEmitStill && x0 == x1 && y1 - y0 >= 2 ? (y0 + y1) / 2 : y1;
        if (w->emitters < kM3dMaxEmitters) w->emitter[w->emitters++] = (M3dEmitter){ start, x0 * 16, y0 * 16, (x1 + 1) * 16, (y2 + 1) * 16, kind };
    }
    free(seen);
    free(todo);
}

/* The fans, tapes and pictures of a machine move too: what moves in or beside a display or a heater is no pool. */
static int Machine(int room, int x0, int y0, int x1, int y1)
{
    enum { kBeside = 48 };
    int next = 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));)
        if (l->kind == kRoughShine && l->v >= 0 && l->x0 - kBeside < x1 && l->x1 + kBeside > x0 && l->y0 - kBeside < y1 && l->y1 + kBeside > y0) return 1;
    return 0;
}

/* Connected cells whose graphics move: a big patch is a liquid, a small one may be a flame. */
static void FindEmitters(M3dWorld *w, int room, uint8_t *liquid)
{
    const int cw = w->cells_w, cells = cw * w->cells_h;
    uint8_t *seen = calloc((size_t)cells, 1);
    int *todo = malloc((size_t)cells * sizeof *todo);
    memset(liquid, 0, (size_t)cells);
    w->emitters = 0;
    for (int start = 0; seen && todo && start < cells; start++) {
        if (!w->moving[start] || seen[start] || Shines(w, start) || Alive(w, room, start)) continue;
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
            for (int k = 0; k < 4; k++) if (near[k] >= 0 && w->moving[near[k]] && !seen[near[k]] && !Shines(w, near[k]) && !Alive(w, room, near[k])) seen[near[k]] = 1, todo[end++] = near[k];
        }
        if (Machine(room, x0 * 16, y0 * 16, (x1 + 1) * 16, (y1 + 1) * 16)) continue;
        if (end < kLiquid) {
            if (burns && w->emitters < kM3dMaxEmitters)
                w->emitter[w->emitters++] = (M3dEmitter){ start, x0 * 16, y0 * 16, (x1 + 1) * 16, (y1 + 1) * 16, kEmitFlame };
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
                w->emitter[w->emitters++] = (M3dEmitter){ y * cw + x, x * 16, y * 16, (x + kBlock) * 16, (y + kBlock) * 16, kEmitLiquid };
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
}

/* Between a high floor and a low one south of it stands the wall that carries the high one. */
static void Carry(M3dWorld *w, float *out)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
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

/* What the lines of soe_maps3d_rough.inc make of a room: per node its kind + 1, and the pixels that go with it. */
typedef struct Rough { uint8_t *kind; float *v; int any; } Rough;

static void ReadRough(const M3dWorld *w, int room, Rough *r)
{
    int next = 0;
    r->any = 0;
    memset(r->kind, 0, (size_t)(w->nodes_w * w->nodes_h));
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind >= kRoughCliff || (l->colours && l->kind != kRoughFlat)) continue;       /* colours: M3dPaints */
        const int whole = !l->x1, x1 = whole ? w->w : l->x1, y1 = whole ? w->h : l->y1;
        r->any = 1;
        for (int y = l->y0 / kM3dNode; y < y1 / kM3dNode && y < w->nodes_h; y++)
            for (int x = l->x0 / kM3dNode; x < x1 / kM3dNode && x < w->nodes_w; x++) {
                const int i = y * w->nodes_w + x, cell = (y >> 2) * w->cells_w + (x >> 2);
                if (l->colours && (!w->cover[i] || !(l->colours >> (w->bg1[cell] >> 10 & 7) & 1))) continue;
                r->kind[i] = l->kind + 1, r->v[i] = l->kind == kRoughFace ? (float)(y1 - y * kM3dNode) : l->v;
            }
    }
}

/* Large black areas: what is behind the walls, not a dark door in one. */
static void FindBehind(const M3dWorld *w, uint8_t *behind, int *todo)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h, large = 16 * 40;
    memset(behind, 0, (size_t)n);
    for (int start = 0; start < n; start++) {
        if (behind[start] || w->ground[start] != kM3dVoid) continue;
        int end = 0;
        todo[end++] = start, behind[start] = 1;
        for (int k = 0; k < end; k++) {
            const int i = todo[k], x = i % gw, near[4] = { x + 1 < gw ? i + 1 : -1, x ? i - 1 : -1, i + gw < n ? i + gw : -1, i - gw };
            for (int d = 0; d < 4; d++) if (near[d] >= 0 && !behind[near[d]] && w->ground[near[d]] == kM3dVoid) behind[near[d]] = 1, todo[end++] = near[d];
        }
        if (end < large) for (int k = 0; k < end; k++) behind[todo[k]] = 2;
    }
    for (int i = 0; i < n; i++) behind[i] = behind[i] == 1;
}

/* Pillars, statues, posts: narrow pieces between floor on both sides, and no longer than one is high. They stand upright all over; a long
 * strip is a wall that runs up the picture, and its top is seen. */
static void FindPosts(const M3dWorld *w, uint8_t *post)
{
    const int gw = w->nodes_w, gh = w->nodes_h, wide = 12, tall = 40;
    memset(post, 0, (size_t)(gw * gh));
    for (int y = 0; y < gh; y++)
        for (int x = 1; x < gw; x++) {
            if (w->walk[y * gw + x] || !w->walk[y * gw + x - 1]) continue;
            int end = x;
            while (end < gw && !w->walk[y * gw + end]) end++;
            if (end < gw && end - x <= wide) for (int k = x; k < end; k++) post[y * gw + k] = w->ground[y * gw + k] != kM3dFoliage;
            x = end;
        }
    for (int x = 0; x < gw; x++)
        for (int y = 0; y < gh; y++) {
            int end = y;
            while (end < gh && post[end * gw + x]) end++;
            if (end - y > tall) for (int k = y; k < end; k++) post[k * gw + x] = 0;
            y = end;
        }
}

/* The cheapest way from a floor to every other node, and that floor's level: `south` for a step away from a floor in the south,
 * `north` away from one in the north, `side` along a row, in pixels of height. Nodes with `out` 0 are the floors; `stop` lets nothing pass.
 * `south` 0: walls, upright from the south, and from the other sides as steep as what they are made of. */
static void Ways(M3dWorld *w, float *out, const uint8_t *stop, const uint8_t *post, float south, float north, float side)
{
    const int gw = w->nodes_w, gh = w->nodes_h, walls = !south;
    if (walls) south = kM3dNode;
#define NEAR(dx, dy, d) if (walls) north = side = kM3dNode * (w->ground[i] == kM3dFoliage ? 1 : post[i] ? 1000 : w->outdoors ? kSlope : kSteep); \
        if (x + (dx) >= 0 && x + (dx) < gw && y + (dy) >= 0 && y + (dy) < gh && !(stop && stop[i + (dy) * gw + (dx)])) { const float v = out[i + (dy) * gw + (dx)] + (d); if (v < out[i]) out[i] = v, w->level[i] = w->level[i + (dy) * gw + (dx)]; }
    for (int turn = 0; turn < 2; turn++) {
        for (int y = 0; y < gh; y++) {
            for (int x = 0; x < gw; x++) { const int i = y * gw + x; NEAR(0, -1, north) NEAR(-1, 0, side) }
            for (int x = gw - 1; x >= 0; x--) { const int i = y * gw + x; NEAR(1, 0, side) }
        }
        for (int y = gh - 1; y >= 0; y--) {
            for (int x = 0; x < gw; x++) { const int i = y * gw + x; NEAR(0, 1, south) NEAR(-1, 0, side) }
            for (int x = gw - 1; x >= 0; x--) { const int i = y * gw + x; NEAR(1, 0, side) }
        }
    }
#undef NEAR
}

/* The plate a lifting beam lands on: the last rows under it. */
static int OnPlate(const M3dWorld *w, int node)
{
    enum { kPlate = 8 };
    const int below = node + kPlate * w->nodes_w;
    return w->marks[node] & kM3dBeam && below < w->nodes_w * w->nodes_h && !(w->marks[below] & kM3dBeam);
}

static int Falls(const Rough *r, int i) { return r->kind[i] == kRoughDrop + 1 || r->kind[i] == kRoughSky + 1; }

/* Between platforms of different heights no step may show in the sky: it hangs from them like a cloth. */
static void Smooth(const M3dWorld *w, const Rough *r, float *h, float *next)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int turn = 0; turn < 60; turn++) {
        memcpy(next, h, (size_t)(gw * gh) * sizeof *h);
        for (int y = 0; y < gh; y++)
            for (int x = 0; x < gw; x++) {
                const int i = y * gw + x;
                if (w->walk[i] || r->kind[i] != kRoughSky + 1) continue;
                next[i] = (h[x ? i - 1 : i] + h[x < gw - 1 ? i + 1 : i] + h[y ? i - gw : i] + h[y < gh - 1 ? i + gw : i]) / 4;
            }
        memcpy(h, next, (size_t)(gw * gh) * sizeof *h);
    }
}

/* No line says what shape is here; how tall a wall may be is no shape. */
static int Usual(const Rough *r, int i) { return !r->kind[i] || r->kind[i] == kRoughTall + 1; }

static int RimAt(const M3dWorld *w, const uint8_t *rim, int i) { return rim[(i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2)]; }

/* A floor that ends towards us: a thin rim and then black. Raised like a wall it would hide the floor's edge, cell by cell; it lies level. */
static void OpenFront(M3dWorld *w, const Rough *r, const uint8_t *behind, const uint8_t *rim, uint8_t *front)
{
    enum { kThin = 6 };          /* nodes */
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int x = 0; x < gw; x++)
        for (int y = 1; y < gh; y++) {
            if (w->walk[y * gw + x] || !w->walk[(y - 1) * gw + x]) continue;
            if (w->cover[(y - 1) * gw + x] && !(RimAt(w, rim, (y - 1) * gw + x) & kM3dRimOne)) continue;      /* the foot of a post */
            int black = y;
            while (black < gh && !w->walk[black * gw + x] && !behind[black * gw + x] && RimAt(w, rim, black * gw + x) & kM3dRimSeen) black++;
            if (black == gh || !behind[black * gw + x] || black - y > kThin) { y = black; continue; }
            const float level = w->level[(y - 1) * gw + x];
            while (black < gh && behind[black * gw + x]) black++;
            for (int k = y; k < black; k++) if (Usual(r, k * gw + x)) w->level[k * gw + x] = w->low[k * gw + x] = level, front[k * gw + x] = 1;
            y = black;
        }
    /* The same rim at the floor's sides, between it and black that already lies level; and the black south of that. */
    for (int y = 0; y < gh; y++)
        for (int x = 1; x < gw; x++) {
            const int row = y * gw;
            if (w->walk[row + x] || front[row + x] || behind[row + x] || !(w->walk[row + x - 1] || front[row + x - 1] || behind[row + x - 1])) continue;
            int end = x;
            while (end < gw && end - x <= kThin && !w->walk[row + end] && !front[row + end] && !behind[row + end] && RimAt(w, rim, row + end) & kM3dRimSeen && Usual(r, row + end)) end++;
            if (end == x || end == gw || end - x > kThin) continue;
            const int from = row + x - 1, to = row + end;
            const int between = front[from] && front[to], inside = !w->outdoors;       /* inside, black lies level everywhere */
            const int level_from = front[from] || (inside && behind[from]), level_to = front[to] || (inside && behind[to]);
            if (!between && !(w->walk[from] && level_to) && !(level_from && w->walk[to])) continue;
            for (int k = x; k < end; k++) w->level[row + k] = w->low[row + k] = w->level[w->walk[from] || between ? from : to], front[row + k] = 1;
        }
    for (int i = gw; i < gw * gh; i++)
        if (front[i - gw] && !front[i] && behind[i] && !w->walk[i] && Usual(r, i)) w->level[i] = w->low[i] = w->low[i - gw], front[i] = 1;
}

/* Indoors a wall can end over the black instead of a floor: it stands there all the same. */
static void StandOverBlack(M3dWorld *w, const uint8_t *behind)
{
    const int gw = w->nodes_w;
    for (int i = 0; !w->outdoors && i < gw * (w->nodes_h - 1); i++) if (!w->walk[i] && !behind[i] && behind[i + gw]) w->low[i] = kM3dNode;
}

/* The heights of BG2 in a room nobody described. Seen from the south a wall stands upright: a pixel up per pixel of the picture, as high
 * as its kind may be. From the other sides nobody drew it, there it is steep. Outdoors black
 * behind it goes on as high as its top; indoors black lies level. */
static int RiseUpright(M3dWorld *w, const Rough *r, const uint8_t *rim, uint8_t *front)
{
    const int n = w->nodes_w * w->nodes_h, gw = w->nodes_w;
    float *deep = malloc((size_t)n * sizeof *deep);
    float *level = malloc((size_t)n * sizeof *level);
    uint8_t *behind = malloc((size_t)n), *post = malloc((size_t)n);
    int *todo = malloc((size_t)n * sizeof *todo);
    const int good = deep && level && behind && post && todo;
    if (good) {
        int drops = 0, sky = 0;
        FindBehind(w, behind, todo);
        for (int i = 0; i < n; i++) w->low[i] = deep[i] = w->walk[i] ? 0 : 1e6f, drops |= Falls(r, i), sky |= r->kind[i] == kRoughSky + 1;
        memcpy(level, w->level, (size_t)n * sizeof *level);
        if (drops) {
            /* Below a floor's southern edge its front goes down; elsewhere the ground falls away at once. */
            Ways(w, deep, NULL, NULL, 8 * kM3dNode, kM3dNode, 8 * kM3dNode);
            for (int i = 0; i < n; i++) deep[i] = w->level[i] - fminf(deep[i], r->v[i]);
            for (int i = 0; i < n; i++) if (w->walk[i] || !Falls(r, i)) w->level[i] = level[i];
            if (sky) Smooth(w, r, deep, level);
        }
        memcpy(todo, w->level, (size_t)n * sizeof(float));
        FindPosts(w, post);
        StandOverBlack(w, behind);
        Ways(w, w->low, behind, post, 0, 0, 0);
        for (int i = 0; i < n; i++) {
            if (Falls(r, i) && !w->walk[i]) { memcpy(&w->level[i], &todo[i], sizeof(float)); continue; }
            const float cap = r->kind[i] == kRoughTall + 1 ? r->v[i] : w->ground[i] == kM3dFoliage ? kWall : kFront;
            if (!behind[i]) w->low[i] = fminf(w->low[i], cap);
        }
        /* Indoors black lies level: raised it would show nothing more and hide the floor behind it. */
        for (int i = 0; i < n; i++) if (behind[i] && !w->walk[i]) w->low[i] = w->outdoors ? 1e6f : 0;
        /* What is behind takes the height of the wall in front of it, else of any beside it. */
        for (int i = n - 1; i >= 0; i--) if (behind[i] && w->low[i] > 1e5f && i + gw < n) w->low[i] = w->low[i + gw];
        for (int i = 0; i < n; i++) if (behind[i] && w->low[i] > 1e5f) w->low[i] = i >= gw && w->low[i - gw] < 1e5f ? w->low[i - gw] : kWall;
        for (int i = 0; i < n; i++) {
            const int kind = r->kind[i] - 1;
            w->low[i] = Falls(r, i) && !w->walk[i] ? deep[i] : kind == kRoughFace ? r->v[i] : w->low[i] + w->level[i];
        }
        OpenFront(w, r, behind, rim, front);
    }
    free(deep);
    free(level);
    free(behind);
    free(post);
    free(todo);
    return good;
}

/* What BG1 draws where a line says more than the usual rule. */
static void CoverRough(M3dWorld *w, const Rough *r, const uint8_t *sunk, uint8_t *hangs)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int x = 0; x < gw; x++) {
        int foot = gh;           /* the first row south of this piece of cover */
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x, kind = r->kind[i] - 1;
            if (!w->cover[i]) { foot = y; if (kind >= 0) w->high[i] = w->low[i]; continue; }
            if (kind == kRoughFace || (Falls(r, i) && !w->walk[i])) w->high[i] = w->low[i], hangs[i] = 0;
            else if (kind == kRoughSparks) w->high[i] = w->low[i], hangs[i] = 0;
            else if (kind == kRoughLow && sunk[i]) w->high[i] = w->low[i] + fminf((float)((foot - y) * kM3dNode), kCrown), hangs[i] = 0;
        }
    }
}

/* Something thin goes on well above the rim whose tile it ends in: a candlestick on the floor's edge. */
static int Stem(const M3dWorld *w, int x, int foot)
{
    enum { kHigh = 7, kThinner = 3 };        /* nodes */
    const int gw = w->nodes_w;
    if (foot <= kHigh || x < kThinner || x + kThinner >= gw) return 0;
    for (int k = 1; k <= kHigh; k++) if (!w->cover[(foot - k) * gw + x]) return 0;
    return !w->cover[(foot - kHigh) * gw + x - kThinner] && !w->cover[(foot - kHigh) * gw + x + kThinner];
}

/* What BG1 draws, column by column from the south: the foot of the blocked ground it stands on. */
static void Cover(M3dWorld *w, const uint8_t *front, const uint8_t *rim, uint8_t *hangs, float cliff)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    const float crown = cliff ? cliff : w->described ? kCrown : kFront, canopy = cliff ? cliff : kCanopy;
    const int inside = !w->described && !w->outdoors;        /* there the wall's own columns know better than this guess (RiseUpright) */
    for (int x = 0; x < gw; x++) {
        int foot = -1;           /* the first node south of the blocked run this column stands on */
        int edge = 0;            /* that run begins with black, here: the floor ends, and BG1 paints its rim over it or a post on it */
        for (int y = gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            /* A pillar goes on in front of the wall behind it: that wall's foot is not its own. */
            const int same = !w->described && foot >= 0 && y + 1 < gh && w->cover[i] && w->cover[i + gw] && (float)((foot - y) * kM3dNode) <= kFront;
            if (!w->walk[i]) {
                const int nothing = w->ground[i] == kM3dVoid;
                edge = !cliff && !w->described && (front[i] || nothing) ? y : 0;
                if (inside && nothing) foot = -1;                          /* what ends over the black stands there */
                else if (foot < 0 || (!same && y + 1 < gh && w->walk[i + gw])) foot = y + 1;
            }
            else if (!w->cover[i]) foot = -1, edge = 0;
            hangs[i] = 0;
            if (!w->cover[i]) { w->high[i] = w->low[i]; continue; }
            const float up = foot < 0 ? 0 : (float)((foot - y) * kM3dNode), base = w->level[(foot < 0 ? y : foot < gh ? foot : gh - 1) * gw + x];
            const uint16_t word = w->bg1[(y >> 2) * w->cells_w + (x >> 2)];
            if (w->ground[i] == kM3dStairs) { w->high[i] = w->level[i]; continue; }   /* steps, on whichever layer */
            if (!w->walk[i] && (inside || cliff)) w->high[i] = w->low[i];
            else if (!w->walk[i]) w->high[i] = fmaxf(w->low[i], base + fminf(up, w->described || w->ground[i] == kM3dFoliage ? kWall : kFront));   /* a pillar is upright, leaves are not */
            else if (edge) w->high[i] = w->level[i] + (RimAt(w, rim, i) & kM3dRimOne && !Stem(w, x, edge) ? 0 : fminf((float)((edge - y) * kM3dNode), crown));
            else if (foot >= 0 && up <= 2 * kCrown) w->high[i] = base + fminf(up, crown);   /* a tall roof: its top at the crown's height */
            else if ((cliff ? M3dBehindRim(w, i) : word & kPriority) && w->ground[i] != kM3dLiquid) w->high[i] = w->level[i] + canopy, hangs[i] = 1;
            else w->high[i] = w->level[i];
        }
    }
    /* Neighbouring columns find different feet: level them, within the cover only. */
    float *t = malloc((size_t)(gw * gh) * sizeof *t);
    for (int pass = 0; t && pass < 2 && !inside; pass++) {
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

/* Where somebody said what a tile is, that counts and not the guess. */
static void Known(M3dWorld *w, uint8_t *hangs, int terraces)
{
    enum { kHalf = 7 };          /* nodes: half a palm. Between two terraces it stands on the lower one, all of it */
    const int gw = w->nodes_w, gh = w->nodes_h;
    for (int i = 0; i < gw * gh; i++) {
        const int x = i % gw, y = i / gw, cell = (y >> 2) * w->cells_w + (x >> 2), row = (y & 3) * kM3dNode + kM3dNode / 2;
        const int lifted = w->described && w->meant[i] & 4 && !isnan(w->said[0][i]);      /* BG2's paint is a wall's or a roof's: the ground below it is said */
        const M3dTile *one = w->cover[i] ? w->tile1[cell] : NULL, *two = lifted ? NULL : w->tile2[cell];
        /* A thing blocks the way here, not the terrain: under it the ground goes on level. */
        if (((one && one->stands != kStays) || (two && two->stands != kStays)) && (w->ground[i] == kM3dThing || w->ground[i] == kM3dFoliage)
            && !(w->described && !isnan(w->said[0][i]))) w->low[i] = w->level[i];
        for (int k = 0; k < 2; k++) {
            const M3dTile *t = k ? one : two;
            float *h = k ? w->high : w->low;
            if (!t || (w->described && w->meant[i] & (k ? 1 : 2)) || (k && hangs[i] >= kM3dFree)) continue;
            if (t->stands == kStands) {
                /* A tile knows its place in the thing it was described in. A shaft or a wall is one tile over and over, and in a
                 * room nobody described it would start again in every cell: there the wall rule has the better height. */
                if (!w->described && t->height >= kTallThing && h[i] >= w->level[i] + kM3dNode) continue;
                const int up = t->foot - row, foot = y + (up > 0 ? up / kM3dNode : 0);
                float base = w->level[(foot < gh ? foot : gh - 1) * gw + x];
                for (int d = -kHalf; terraces && k && d <= kHalf; d++) if (x + d >= 0 && x + d < gw) base = fminf(base, w->level[(foot < gh ? foot : gh - 1) * gw + x + d]);
                h[i] = base + M3dClamp((float)up, 0, t->height);
                if (k && !w->described && w->ground[i] == kM3dWall) h[i] = fmaxf(h[i], w->low[i]);       /* it stands before the wall, not in it */
            } else if (t->stands == kLies || t->stands == kWater) h[i] = w->described && !(k && t->stands == kLies && w->walk[i]) && !isnan(w->said[k][i]) ? w->said[k][i] : w->level[i];
            else if (t->stands == kHangs) { if (k || w->described) h[i] = w->level[i] + kCanopy; }
            else if (k && hangs[i] && !terraces) h[i] = w->low[i];
            if (k && !(terraces && t->stands == kStays)) hangs[i] = t->stands == kHangs;
        }
        /* Ground drawn over water is its shore: it lies as low as the water. */
        if (w->cover[i] && two && two->stands == kWater && two != &kM3dTarTile && (!one || one->stands == kStays) && !(w->described && !isnan(w->said[1][i]))) w->high[i] = w->level[i], hangs[i] = 0;
        if (!w->cover[i]) w->high[i] = w->low[i];
        /* The ground under a thing never rises above it: it would hide a low one (a ring of stones round a fire). */
        else if (one && one->stands == kStands) w->low[i] = fminf(w->low[i], w->high[i]);
    }
}

/* A cell of BG1 or BG2 whose dots are mostly leaves. */
int M3dLeafy(const uint16_t *vram, uint32_t tiles, uint16_t word, const uint16_t *cgram)
{
    enum { kNight = 4 };
    int dots = 0, green = 0, petals = 0;
    for (int k = 0; k < 64; k++) {
        const int dot = M3dWorldDot(vram, tiles, word, k % 8 * 2 + (k >> 3 & 1), k / 8 * 2), c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
        const int leaf = dot && ((g + 1 >= r && g - b >= 3) || (g <= kNight && g > r && g > b));      /* in the sun, or in the dark of the wood */
        dots += dot != 0, green += leaf, petals += !leaf && (dot & 15) >= 8;       /* a flower is among leaves */
    }
    return dots && (green + petals) * 10 >= dots * 7 && green * 5 >= dots;
}

/* A bed of leaves and flowers is one soft mound. Tile by tile it was not: one of its drawings was known as a plant 30 pixels high, its neighbour as
 * ground, and what lay between them was pulled apart into sails. From the ground around it it rises a little, and it has no steps. `plants`: among terraces its height is known already, and which cells it has. */
static void Beds(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *hangs, const uint8_t *plants)
{
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh, cw = w->cells_w;
    uint8_t *bed = calloc((size_t)n, 1), *leafy = calloc((size_t)(cw * w->cells_h), 1);
    float *h = malloc((size_t)n * sizeof *h), *from = malloc((size_t)n * sizeof *from);
    if (bed && leafy && h && from) {
        for (int c = 0; c < cw * w->cells_h; c++) leafy[c] = (uint8_t)((!w->apart && M3dLeafy(vram, tiles1, w->bg1[c], cgram)) | M3dLeafy(vram, tiles2, w->bg2[c], cgram) << 1);
        for (int i = 0; i < n; i++) {
            const int c = (i / gw >> 2) * cw + (i % gw >> 2);
            /* What is no bed: a described shape, a hut, and what the ground alone does not show. */
            bed[i] = leafy[c] & 2 && !w->walk[i] && !w->hutted[c] && !(w->described && (!isnan(w->said[0][i]) || w->meant[i] & 2)) && !(w->tile2[c] && w->tile2[c]->stands >= kHangs);
            h[i] = from[i] = w->low[i];
            if (plants) bed[i] &= plants[c];
            else if (bed[i]) h[i] = 1e6f;
        }
#define NEAR(dx, dy, d) if (x + (dx) >= 0 && x + (dx) < gw && y + (dy) >= 0 && y + (dy) < gh) { const int k = (y + (dy)) * gw + x + (dx); const float v = h[k] + ((h[k] - from[k]) < kBedMost ? (d) : 0); if (h[k] < 1e5f && v < h[i]) h[i] = v, from[i] = from[k]; }
        for (int pass = 0; !plants && pass < 2; pass++) {
            for (int y = 0; y < gh; y++) for (int x = 0; x < gw; x++) { const int i = y * gw + x; if (bed[i]) { NEAR(-1, 0, kBed * 4) NEAR(0, -1, kBed * 4) NEAR(-1, -1, kBed * 5.5f) NEAR(1, -1, kBed * 5.5f) } }
            for (int y = gh - 1; y >= 0; y--) for (int x = gw - 1; x >= 0; x--) { const int i = y * gw + x; if (bed[i]) { NEAR(1, 0, kBed * 4) NEAR(0, 1, kBed * 4) NEAR(1, 1, kBed * 5.5f) NEAR(-1, 1, kBed * 5.5f) } }
        }
#undef NEAR
        for (int pass = 0; pass < 6; pass++) {
            memcpy(from, h, (size_t)n * sizeof *h);
            for (int y = 1; y < gh - 1; y++)
                for (int x = 1; x < gw - 1; x++) {
                    const int i = y * gw + x, near[4] = { i - 1, i + 1, i - gw, i + gw };
                    float sum = from[i];
                    int all = 1;
                    if (!bed[i]) continue;
                    for (int k = 0; k < 4; k++) if (bed[near[k]] && from[near[k]] < 1e5f) sum += from[near[k]], all++;
                    h[i] = sum / (float)all;
                }
        }
        for (int i = 0; i < n; i++) {
            const int c = (i / gw >> 2) * cw + (i % gw >> 2);
            const M3dTile *one = w->cover[i] ? w->tile1[c] : NULL;
            if (bed[i] && h[i] < 1e5f) w->low[i] = h[i]; else bed[i] = 0;
            if (w->apart) { if (bed[i]) w->low[i] = fminf(w->low[i], kCanopy - 20); continue; }      /* flowers have to fit under the leaves above */
            if (!w->cover[i]) { w->high[i] = w->low[i]; continue; }
            if (one && (one->is == kM3dCanopy || one->is == kM3dFixture)) continue;
            /* Leaves of BG1 over the bed are its own. */
            if (bed[i] && leafy[c] & 1) w->high[i] = w->low[i], hangs[i] = 0, bed[i] = 2;
        }
        /* And so are those that reach out of it over the ground beside it, as far as they are one drawing. */
        for (int more = !w->apart, round = 0; more && round < 8; round++) {
            more = 0;
            for (int y = 1; y < gh - 1; y++)
                for (int x = 1; x < gw - 1; x++) {
                    const int i = y * gw + x, c = (y >> 2) * cw + (x >> 2);
                    const M3dTile *one = w->tile1[c];
                    if (bed[i] || !w->cover[i] || !(leafy[c] & 1) || hangs[i] == kM3dHangs || (one && (one->is == kM3dCanopy || one->is == kM3dFixture))) continue;
                    if (w->described && !isnan(w->said[1][i])) continue;
                    if (bed[i - 1] || bed[i + 1] || bed[i - gw] || bed[i + gw]) w->high[i] = w->low[i], hangs[i] = 0, bed[i] = 2, more = 1;
                }
        }
    }
    free(bed), free(leafy), free(h), free(from);
}

/* A wood round a clearing: a bright band of leaves, and behind it the dark of the wood. It is one bank that rises from the edge of the open ground and
 * is as high as the roof of leaves where the dark begins. Guessed cell by cell it was a hill with steps, up to 96 pixels, and its paint hung in blades. */
static void Woods(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *hangs)
{
    enum { kFew = 24, kReach = 20 };        /* cells of dark leaves that are a wood; one node in so many over open floor, and BG1's leaves hang over people */
    const float straight = kBank * kM3dNode, slanting = straight * 1.414f;
    const int gw = w->nodes_w, gh = w->nodes_h, n = gw * gh, cw = w->cells_w;
    uint8_t *is = calloc((size_t)n, 1), *leafy = calloc((size_t)(cw * w->cells_h), 1);       /* is: 1 leaves on BG2, 2 the dark of the wood, 4 leaves on BG1 */
    float *edge = malloc((size_t)n * sizeof *edge), *dark = malloc((size_t)n * sizeof *dark);
    int *todo = malloc((size_t)n * sizeof *todo), cells = 0;
    if (is && leafy && edge && dark && todo) {
        for (int c = 0; c < cw * w->cells_h; c++) {
            leafy[c] = (uint8_t)(M3dLeafy(vram, tiles1, w->bg1[c], cgram) | M3dLeafy(vram, tiles2, w->bg2[c], cgram) << 1);
            if (leafy[c] & 2 && w->tile2[c] && w->tile2[c]->stands == kHangs && w->tile2[c]->is == kM3dCanopy) leafy[c] |= 4, cells++;
        }
        for (int i = 0; cells >= kFew && i < n; i++) {
            const int c = (i / gw >> 2) * cw + (i % gw >> 2);
            if (leafy[c] & 2 && !w->walk[i] && !w->hutted[c] && !(w->tile2[c] && w->tile2[c]->stands >= kHangs && !(leafy[c] & 4))) is[i] = leafy[c] & 4 ? 3 : 1;
            if (w->cover[i] && leafy[c] & 1) is[i] |= 4;
            edge[i] = is[i] & 1 ? 1e6f : 0, dark[i] = is[i] & 2 ? 0 : 1e6f;
        }
#define NEAR(dx, dy, d) if (x + (dx) >= 0 && x + (dx) < gw && y + (dy) >= 0 && y + (dy) < gh) { const int k = (y + (dy)) * gw + x + (dx); edge[i] = fminf(edge[i], edge[k] + (d)); if (is[k] & 1) dark[i] = fminf(dark[i], dark[k] + (d)); }
        for (int pass = 0; cells >= kFew && pass < 2; pass++) {
            for (int y = 0; y < gh; y++) for (int x = 0; x < gw; x++) { const int i = y * gw + x; if (is[i] & 1) { NEAR(-1, 0, straight) NEAR(0, -1, straight) NEAR(-1, -1, slanting) NEAR(1, -1, slanting) } }
            for (int y = gh - 1; y >= 0; y--) for (int x = gw - 1; x >= 0; x--) { const int i = y * gw + x; if (is[i] & 1) { NEAR(1, 0, straight) NEAR(0, 1, straight) NEAR(1, 1, slanting) NEAR(-1, 1, slanting) } }
        }
#undef NEAR
        for (int i = 0; cells >= kFew && i < n; i++) {
            if (!(is[i] & 1) || dark[i] > kWood) continue;
            const float bank = w->level[i] + fminf(kWood - dark[i], edge[i]);
            w->low[i] = is[i] & 2 ? bank : fmaxf(bank, w->low[i]);
            if (!w->cover[i]) w->high[i] = w->low[i];
        }
        /* The leaves of BG1 lie on the bank, a drawing at a time, unless it hangs over open floor: that is a crown one walks under. */
        for (int s = 0; cells >= kFew && s < n; s++) {
            if (!(is[s] & 4) || is[s] & 8) continue;
            int end = 1, over = 0, wood = 0;
            todo[0] = s, is[s] |= 8;
            for (int at = 0; at < end; at++) {
                const int i = todo[at], x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw };
                over += w->walk[i], wood += (is[i] & 1) && dark[i] <= kWood;
                for (int d = 0; d < 4; d++) if (near[d] >= 0 && near[d] < n && (is[near[d]] & 12) == 4) is[near[d]] |= 8, todo[end++] = near[d];
            }
            if (over * kReach > end || !wood) continue;
            for (int at = 0; at < end; at++) w->high[todo[at]] = w->low[todo[at]], hangs[todo[at]] = 0;
        }
    }
    free(is), free(leafy), free(edge), free(dark), free(todo);
}

/* Terrain that drops to the south: a short blocked band between two floors, or its lower half where the map says so. Seen
 * from the south it is a wall; who stands on it looks over it, and so does his light. */
static void FindLedges(M3dWorld *w, uint8_t *ledge)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    memset(ledge, 0, (size_t)(gw * gh));
    for (int x = 0; w->outdoors && x < gw; x++)
        for (int y = 1; y < gh; y++) {
            if (w->walk[y * gw + x] || !w->walk[(y - 1) * gw + x]) continue;
            int end = y, terrain = 1;
            for (; end < gh && !w->walk[end * gw + x]; end++) {
                const int i = end * gw + x, cell = (end >> 2) * w->cells_w + (x >> 2);
                const M3dTile *t = w->cover[i] && w->tile1[cell] ? w->tile1[cell] : w->tile2[cell];
                terrain &= !(t && t->stands != kStays) && w->ground[i] != kM3dThing;
            }
            if (terrain && end < gh && end - y <= kLedge) for (int k = y; k < end; k++) ledge[k * gw + x] = 1;
            y = end;
        }
}

/* The huts stop light as the bodies they are. */
static void OccupyHuts(M3dWorld *w)
{
    for (int n = 0; n < w->huts; n++)
        for (int i = 0; i < w->nodes_w * w->nodes_h; i++) {
            const float top = M3dHutTop((float)w->hut[n].x, (float)w->hut[n].y, w->hut[n].ground, (float)(i % w->nodes_w * kM3dNode + 2), (float)(i / w->nodes_w * kM3dNode + 2));
            if (top > w->top[i]) w->top[i] = top;
            if (top > w->top_down[i]) w->top_down[i] = top;
            if (top > w->tallest) w->tallest = top;
        }
}

/* Furniture that stands free (a gourd, a pot, a stump) is round in plan, not a board: it stops light as an oval as deep as it is drawn.
 * `body` marks the cells done here. */
static void OccupyBodies(M3dWorld *w, uint8_t *body)
{
    static const float kFull = 0.6f;         /* of its rectangle; an oval fills 0.78 */
    enum { kWidest = 7, kTallest = 5 };      /* cells */
    const int cw = w->cells_w, cells = cw * w->cells_h, gw = w->nodes_w;
#define BODY(C) (w->tile1[C] && w->tile1[C]->is == kM3dDecor && w->tile1[C]->stands == kStands)
    int *todo = malloc((size_t)cells * sizeof *todo);
    memset(body, 0, (size_t)cells);
    for (int start = 0; todo && start < cells; start++) {
        if (body[start] || !BODY(start)) continue;
        int end = 1, x0 = cw, y0 = w->cells_h, x1 = 0, y1 = 0;
        todo[0] = start, body[start] = 1;
        for (int k = 0; k < end; k++) {
            const int c = todo[k], x = c % cw, y = c / cw;
            x0 = x < x0 ? x : x0, x1 = x > x1 ? x : x1, y0 = y < y0 ? y : y0, y1 = y > y1 ? y : y1;
            const int near[4] = { x + 1 < cw ? c + 1 : -1, x ? c - 1 : -1, y + 1 < w->cells_h ? c + cw : -1, y ? c - cw : -1 };
            for (int n = 0; n < 4; n++) if (near[n] >= 0 && !body[near[n]] && BODY(near[n])) body[near[n]] = 1, todo[end++] = near[n];
        }
        if (x1 - x0 >= kWidest || y1 - y0 >= kTallest) { for (int k = 0; k < end; k++) body[todo[k]] = 2; continue; }
        /* Its outline: per column how high, over all the front edge. */
        float high[kWidest * 4] = { 0 };
        int left = 1 << 20, right = -1, top = 1 << 20, foot = -1, filled = 0;
        for (int k = 0; k < end; k++)
            for (int n = 0; n < 16; n++) {
                const int x = todo[k] % cw * 4 + (n & 3), y = todo[k] / cw * 4 + (n >> 2), i = y * gw + x;
                if (!w->cover[i]) continue;
                filled++, high[x - x0 * 4] = fmaxf(high[x - x0 * 4], w->high[i]);
                left = x < left ? x : left, right = x > right ? x : right, top = y < top ? y : top, foot = y > foot ? y : foot;
            }
        if (right < 0) continue;
        float tall = 0;
        for (int x = left; x <= right; x++) tall = fmaxf(tall, high[x - x0 * 4]);
        const float level = w->level[(foot + 1 < w->nodes_h ? foot + 1 : foot) * gw + (left + right) / 2], rows = (float)((foot + 1 - top) * kM3dNode);
        const float rx = (float)((right + 1 - left) * kM3dNode) / 2, rz = M3dClamp((rows - (tall - level)) / 2, rx * 0.4f, rx), mx = (float)(left * kM3dNode) + rx, mz = (float)((foot + 1) * kM3dNode) + level - rz;
        /* Ribs one looks through: a lamp shines through them, too. */
        const int hollow = (float)filled < kFull * (float)((right + 1 - left) * (foot + 1 - top));
        for (int z = (int)(mz - rz) / kM3dNode; z <= (int)(mz + rz) / kM3dNode; z++)
            for (int x = left; x <= right; x++) {
                if (z < 0 || z >= w->nodes_h) continue;
                const float dx = ((float)(x * kM3dNode + 2) - mx) / rx, dz = ((float)(z * kM3dNode + 2) - mz) / rz, h = high[x - x0 * 4];
                float *a = hollow ? &w->crown[z * gw + x] : &w->top[z * gw + x], *b = hollow ? a : &w->top_down[z * gw + x];
                if (dx * dx + dz * dz > 1) continue;
                *a = fmaxf(*a, h), *b = fmaxf(*b, h);
            }
        w->tallest = fmaxf(w->tallest, tall);
    }
    for (int i = 0; i < cells; i++) body[i] = body[i] == 1;
#undef BODY
    free(todo);
}

enum { kClimb = 16 };            /* pixels from one node to the next: more is a cliff */

/* Cells nobody described that hold much of the water's own colours: a plain cell between waves, a plate of it on BG1, the water round a leaf that
 * floats. In them each dot counts for itself: what has a colour of the water is water, the leaf stays. */
static void PlainWater(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    enum { kMuch = 64, kPlate = 200 /* dots of 256 */ };
    const int cw = w->cells_w, cells = cw * w->cells_h;
    int used[128] = { 0 }, all = 0;
    uint8_t like[128] = { 0 };
#define LAKE(C) (w->tile2[C] && w->tile2[C]->stands == kWater && w->tile2[C] != &kM3dShoreTile && w->tile2[C] != &kM3dTarTile)
#define WATER(C) (w->tile2[C] && w->tile2[C]->stands == kWater && w->tile2[C] != &kM3dTarTile)
    if (w->apart || w->tar) return;
    for (int c = 0; c < cells; c++) for (int k = 0; LAKE(c) && k < 64; k++) used[M3dWorldDot(vram, tiles2, w->bg2[c], k % 8 * 2, k / 8 * 2)]++, all++;
    for (int i = 0; i < 128; i++) for (int k = 0; (i & 15) && !like[i] && k < 128; k++) like[i] = used[k] * 100 > all && !((cgram[i] ^ cgram[k]) & 0x7FFF);
    for (int more = 1; more;) {
        more = 0;
        for (int c = 0; c < cells; c++) {
            const int x = c % cw, over = WATER(c);
            if (over ? !Plain(w->tile1[c]) : !Plain(w->tile2[c])) continue;
            if (!over && !((x && WATER(c - 1)) || (x + 1 < cw && WATER(c + 1)) || (c >= cw && WATER(c - cw)) || (c + cw < cells && WATER(c + cw)))) continue;
            int much = 0;
            for (int k = 0; k < 256; k++) much += like[M3dWorldDot(vram, over ? tiles1 : tiles2, (over ? w->bg1 : w->bg2)[c], k & 15, k >> 4)];
            if (much < (over ? kPlate : kMuch)) continue;
            for (int k = 0; k < 256; k++) { const int dot = M3dWorldDot(vram, over ? tiles1 : tiles2, (over ? w->bg1 : w->bg2)[c], k & 15, k >> 4); if (like[dot]) w->wet[dot] = 1; }
            (over ? w->tile1 : w->tile2)[c] = &kM3dShoreTile, more = 1;
        }
    }
#undef LAKE
#undef WATER
}

/* A part of something upright under which there is air: the crown of a tree beside its trunk. */
static int Overhangs(const M3dWorld *w, int i)
{
    enum { kAir = 24 };
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    int foot = i;
    while (foot + gw < n && w->cover[foot + gw] && fabsf(w->high[foot] - w->high[foot + gw] - kM3dNode) < 2) foot += gw;
    return w->high[foot] - w->low[foot] > kAir;
}

static void Occupy(M3dWorld *w, const uint8_t *hangs, const uint8_t *ledge)
{
    static uint8_t body[kMaxSide * kMaxSide];
    const int gw = w->nodes_w, gh = w->nodes_h;
    memset(w->top, 0, (size_t)(gw * gh) * sizeof *w->top);
    memset(w->top_down, 0, (size_t)(gw * gh) * sizeof *w->top_down);
    memset(w->crown, 0, (size_t)(gw * gh) * sizeof *w->crown);
    w->tallest = 0;
    OccupyBodies(w, body);
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            const int i = y * gw + x, cell = (y >> 2) * w->cells_w + (x >> 2);
            /* A jet that falls into water is no wall to the light. */
            const int jet = w->moving[cell] && w->tile2[cell] && w->tile2[cell]->stands == kWater && !w->tar;
            for (int k = 0; k < 2; k++) {
                if (k && (jet || body[cell])) continue;
                const float h = k ? w->high[i] : w->low[i];
                /* Inside, walls reach the ceiling: no light gets over them. What stands before one does not. */
                const float top = !w->outdoors && !(k && h > w->low[i] + kM3dNode) && (w->ground[i] == kM3dWall || w->ground[i] == kM3dVoid) && h > w->level[i] + 12 ? kCeiling : h;
                if (h > w->tallest) w->tallest = h;
                if (h < 2 || (k && (!w->cover[i] || hangs[i] == kM3dHangs || hangs[i] == kM3dSmall))) continue;   /* a canopy with nothing under it lets light through */
                const int z = y + (int)(h / kM3dNode);
                if (k && ((w->outdoors && !w->edges && Overhangs(w, i)) || (w->beneath && w->thick && w->edged[i] == 3 && h > w->low[i] + kM3dNode))) { for (int r = z; r <= z + 1 && r < gh; r++) w->crown[r * gw + x] = fmaxf(w->crown[r * gw + x], h); continue; }
                /* Going north a slope moves two rows a node: fill the row between. */
                for (int r = z; r <= z + 1 && r < gh; r++) {
                    if (w->top[r * gw + x] < top) w->top[r * gw + x] = top;
                    if (!ledge[i] && w->top_down[r * gw + x] < top) w->top_down[r * gw + x] = top;
                }
                /* Where the ground rises towards us its rows lie apart: all that is between them is slope. Left empty, slopes were combs. */
                const float behind = k || !y ? h : w->low[i - gw];
                if (h - behind < 2 || h - behind > kClimb) continue;
                for (int from = y - 1 + (int)(behind / kM3dNode), row = from + 1; row < z && row < gh; row++) {
                    const float at = behind + (h - behind) * (float)(row - from) / (float)(z - from);
                    if (w->top[row * gw + x] < at) w->top[row * gw + x] = at;
                    if (!ledge[i] && w->top_down[row * gw + x] < at) w->top_down[row * gw + x] = at;
                }
            }
        }
}

/* Per cell the highest of its tops and of the eight cells around it: from anywhere in the cell, 16 pixels stay below that. */
static void Around(const M3dWorld *w, const float *top, float *out)
{
    const int cw = w->cells_w, ch = w->cells_h;
    for (int cy = 0; cy < ch; cy++)
        for (int cx = 0; cx < cw; cx++) {
            const int x1 = (cx + 2 < cw ? cx + 2 : cw) * 4, y1 = (cy + 2 < ch ? cy + 2 : ch) * 4;
            float most = 0;
            for (int y = cy ? cy * 4 - 4 : 0; y < y1; y++) for (int x = cx ? cx * 4 - 4 : 0; x < x1; x++) most = fmaxf(most, fmaxf(top[y * w->nodes_w + x], w->crown[y * w->nodes_w + x]));
            out[cy * cw + cx] = most;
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

/* A known thing blocks the way, not the ground: that goes on under it as floor, all over a low one and at a tall one's foot. */
static int OnFloor(const M3dTile *t, int row)
{
    return t && (t->stands == kLies || (t->stands == kStands && (t->height <= 24 || t->foot - row <= 16)));
}

int M3dWorldStands(const M3dWorld *w, int x, int row)
{
    if (x < 0 || row < 0 || x >= w->w || row >= w->h || !w->collision) return 0;
    return !SoeCollisionSolid(Blocks(w->collision[(row >> 4) * w->cells_w + (x >> 4)]), x & 15, row & 15);
}

/* The dot one sees at a map pixel; of the water none. */
static int Seen(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int cell, int x, int y)
{
    const int one = M3dSunken(w, cell) ? 0 : M3dWorldDot(vram, tiles1, w->bg1[cell], x, y), dot = one ? one : M3dWorldDot(vram, tiles2, w->bg2[cell], x, y);
    const M3dTile *t = one ? w->tile1[cell] : w->tile2[cell];
    return t && t->stands == kWater && ((t != &kM3dShoreTile && t != &kM3dTarTile) || w->wet[dot]) ? 0 : dot;
}

/* Ground one walks on elsewhere in the room is level where the way is blocked too: a beach that ends at the sea is no wall.
 * Black says nothing, nor does what BG1 covers. Beside water the ground's colours are enough, whatever tile draws them. */
static void Trodden(M3dWorld *w, const uint8_t *liquid, const uint16_t *cgram, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    const int gw = w->nodes_w, cw = w->cells_w, n = cw * w->cells_h;
    static uint8_t free_here[0x10000];
    int ground[128] = { 0 }, all = 0;
    if (!w->outdoors || w->apart) return;
    memset(free_here, 0, sizeof free_here);
    for (int pass = 0; pass < 2; pass++)
        for (int c = 0; c < n; c++) {
            int walk = 0, cover = 0, dark = 0, near = 0, bare = 0;
            for (int k = 0; k < 16; k++) {
                const int i = (c / cw * 4 + (k >> 2)) * gw + c % cw * 4 + (k & 3);
                const uint16_t v = cgram[M3dWorldDot(vram, tiles2, w->bg2[c], (k & 3) * 4 + 2, (k >> 2) * 4 + 2)];
                walk += w->walk[i], cover += w->cover[i], dark += (v & 31) + (v >> 5 & 31) + (v >> 10 & 31) < 9;
            }
            if (!pass && walk == 16)
                for (int k = 0; k < 16; k++) ground[Seen(w, vram, tiles1, tiles2, c, (k & 3) * 4 + 1, (k >> 2) * 4 + 1)]++, all++;
            if (pass && walk < 16) {
                for (int y = -1; y <= 1; y++) for (int x = -1; x <= 1; x++) {
                    const int b = c + y * cw + x;
                    near |= c % cw + x >= 0 && c % cw + x < cw && b >= 0 && b < n && w->tile2[b] && w->tile2[b]->stands == kWater;
                }
                for (int k = 0; near && k < 64; k++) {
                    const int dot = Seen(w, vram, tiles1, tiles2, c, k % 8 * 2, k / 8 * 2);
                    bare += !dot || ground[dot] * 100 > all;
                }
            }
            uint8_t *seen = &free_here[w->bg2[c] & 0xDFFF];
            const int level = bare >= 60 || (!cover && dark <= 4 && *seen >= 3);
            if (liquid[c]) continue;
            if (!pass) { if (!cover && dark <= 4 && walk == 16 && *seen < 255) ++*seen; }
            else if (walk < 16 && level)
                for (int k = 0; k < 16; k++) w->walk[(c / cw * 4 + (k >> 2)) * gw + c % cw * 4 + (k & 3)] = 1;
        }
}

/* Between cliffs such a drawing is also the top of a rock: what is not joined to ground one really walks on (`real`) is no ground, or the rock
 * gets a pit there. */
static void OnlyReached(M3dWorld *w, const uint8_t *real)
{
    const int gw = w->nodes_w, n = gw * w->nodes_h;
    uint8_t *seen = calloc((size_t)n, 1);
    int *todo = malloc((size_t)n * sizeof *todo), end = 0;
    for (int i = 0; seen && todo && i < n; i++) if (real[i] && w->walk[i]) seen[i] = 1, todo[end++] = i;
    for (int k = 0; k < end; k++) {
        const int i = todo[k], x = i % gw, near[4] = { x ? i - 1 : -1, x + 1 < gw ? i + 1 : -1, i - gw, i + gw < n ? i + gw : -1 };
        for (int d = 0; d < 4; d++) if (near[d] >= 0 && w->walk[near[d]] && !seen[near[d]]) seen[near[d]] = 1, todo[end++] = near[d];
    }
    for (int i = 0; seen && todo && i < n; i++) w->walk[i] &= seen[i];
    free(seen);
    free(todo);
}

/* Which cell of the hut's drawing lies here, or -1. Every graphic is hashed once per measuring. */
static int s_hut_known;
static int HutPart(const M3dWorld *w, const uint16_t *vram, int layer, uint32_t tiles, int cell, int mirrored)
{
    static uint32_t hash[2][0x400];
    static uint8_t looked[2][0x400];
    if (!s_hut_known) memset(looked, 0, sizeof looked), s_hut_known = 1;
    const uint16_t word = layer ? w->bg2[cell] : w->bg1[cell], slot = word & 0x3FF;
    if (!looked[layer][slot]) looked[layer][slot] = 1, hash[layer][slot] = M3dGraphicHash(vram, tiles, word);
    return M3dHutCell(hash[layer][slot], word, mirrored);
}

/* The huts: every place where enough cells of the one drawing lie as they should. What stands before one hides a few. */
static void FindHuts(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    enum { kAll = kM3dHutCells * kM3dHutCells, kEnough = 28 };
    const int cw = w->cells_w, ch = w->cells_h, wide = cw + kM3dHutCells, n = wide * (ch + kM3dHutCells);
    uint8_t *votes = calloc((size_t)n, 1), exact[kAll] = { 0 };
    w->huts = 0;
    memset(w->hutted, 0, (size_t)(cw * ch));
    memset(w->hut_layer, 0, sizeof w->hut_layer);
    s_hut_known = 0;
    if (!votes || w->apart) { free(votes); return; }
    for (int i = 0; i < cw * ch; i++)
        for (int k = 0; k < 2; k++) {
            const int part = HutPart(w, vram, k, k ? tiles2 : tiles1, i, 0);
            if (part >= 0) votes[(i / cw - part / kM3dHutCells + kM3dHutCells) * wide + i % cw - part % kM3dHutCells + kM3dHutCells]++;
        }
    for (int o = 0; o < n && w->huts < kM3dMaxHuts; o++) {
        if (votes[o] < kEnough) continue;
        const int cx = o % wide - kM3dHutCells, cy = o / wide - kM3dHutCells;
        w->hut[w->huts].x = cx * 16, w->hut[w->huts++].y = cy * 16;
        for (int part = 0; part < kAll; part++) {
            const int x = cx + part % kM3dHutCells, y = cy + part / kM3dHutCells;
            if (x < 0 || y < 0 || x >= cw || y >= ch) continue;
            for (int k = 0; k < 2; k++)
                /* Any cell of the drawing: some rooms put a mirrored neighbour here. */
                if (HutPart(w, vram, k, k ? tiles2 : tiles1, y * cw + x, 1) >= 0) {
                    const int same = HutPart(w, vram, k, k ? tiles2 : tiles1, y * cw + x, 0) == part;
                    w->hutted[y * cw + x] |= (uint8_t)(1 << k);
                    if (!w->hut_layer[part] || (same && !exact[part])) exact[part] = (uint8_t)same, w->hut_layer[part] = (uint8_t)(k + 1), w->hut_word[part] = k ? w->bg2[y * cw + x] : w->bg1[y * cw + x];
                }
        }
    }
    free(votes);
}

/* After the levels: the ground goes on level under a hut, painted like the ground before its door. */
static void GroundHuts(M3dWorld *w, uint8_t *under)
{
    const int cw = w->cells_w, gw = w->nodes_w;
    for (int n = 0; n < w->huts; n++) {
        const int x = w->hut[n].x, y = w->hut[n].y, door = y + kM3dHutSize < w->h ? y + kM3dHutSize : w->h - 1, cx = M3dClamp((float)x + kM3dHutSize / 2, 0, (float)w->w - 1);
        w->hut[n].ground = M3dWorldLevel(w, cx, door);
        for (int cell = 0; cell < cw * w->cells_h; cell++) {
            const int px = cell % cw * 16, py = cell / cw * 16;
            if (!w->hutted[cell] || px < x || py < y || px >= x + kM3dHutSize || py >= y + kM3dHutSize) continue;
            int from = door / 16 * cw + px / 16;
            for (int k = 0, at; k < 6; k++) { at = (door / 16 + (k & 1)) * cw + cx / 16 + (px / 16 + k / 2) % 3 - 1; if (at < cw * w->cells_h && !w->hutted[at] && w->walk[((at / cw * 4) + 1) * gw + at % cw * 4 + 1]) { from = at; break; } }
            w->hut_bare[cell] = from;
            for (int k = 0; k < 16; k++) {
                const int i = (cell / cw * 4 + k / 4) * gw + cell % cw * 4 + k % 4;
                w->walk[i] = 1, w->level[i] = w->hut[n].ground, under[i] = 1;
            }
        }
        /* What blocks the way at its foot is the hut, not a slope. A palm in front keeps its shape. */
        for (int i = 0; i < gw * w->nodes_h; i++)
            if (!w->walk[i] && !w->cover[i] && M3dHutNear((float)x, (float)y, (float)(i % gw * kM3dNode + 2), (float)(i / gw * kM3dNode + 2)))
                w->walk[i] = 1, w->level[i] = w->hut[n].ground, under[i] = 1;
    }
}

/* A cell either layer draws in. */
static int Painted(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int x, int y)
{
    const int c = y * w->cells_w + x;
    for (int k = 0; k < 16; k++) {
        const int dx = (k & 3) * 4 + 1, dy = (k >> 2) * 4 + 1;
        if (M3dWorldDot(vram, tiles2, w->bg2[c], dx, dy) || (!w->apart && !w->veil && M3dWorldDot(vram, tiles1, w->bg1[c], dx, dy))) return 1;
    }
    return 0;
}

/* Nothing is drawn in a whole column (or row) of cells. */
static int Empty(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int column, int at)
{
    for (int k = 0; k < (column ? w->cells_h : w->cells_w); k++)
        if (Painted(w, vram, tiles1, tiles2, column ? at : k, column ? k : at)) return 0;
    return 1;
}

static void FindBorder(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    enum { kEmpty = 3 };         /* cells: more than that is a hole and no edge */
    const int cw = w->cells_w;
    int west = 0, east = 0, north = 0;
    while (west < kEmpty && Empty(w, vram, tiles1, tiles2, 1, west)) west++;
    while (east < kEmpty && Empty(w, vram, tiles1, tiles2, 1, cw - 1 - east)) east++;
    while (north < kEmpty && Empty(w, vram, tiles1, tiles2, 0, north)) north++;
    w->west = west < kEmpty ? west * 4 : 0, w->east = (east < kEmpty ? cw - east : cw) * 4, w->north = north < kEmpty ? north * 4 : 0;
}

/* Indoors: a drawing of BG1 that ends on the floor and reaches up over the wall behind it stands in front of that wall, upright from its
 * lowest row. `laid` counts as walked here. */
static void StandOnFloor(M3dWorld *w, const uint8_t *laid, const uint8_t *rim, uint8_t *hangs)
{
    enum { kTallest = 24, kArm = 3 };        /* nodes: what is taller is the wall itself */
    const int gw = w->nodes_w;
    for (int x = 0; x < gw; x++)
        for (int y = w->nodes_h - 1; y >= 0; y--) {
            if (!w->cover[y * gw + x]) continue;
            int top = y, wall = 0, on = 0;
            for (; top >= 0 && w->cover[top * gw + x]; top--) wall |= !w->walk[top * gw + x] && w->ground[top * gw + x] == kM3dWall, on |= laid[top * gw + x];
            const int foot = y;
            y = top;
            if (!(wall || on) || !w->walk[foot * gw + x] || RimAt(w, rim, foot * gw + x) & kM3dRimOne || foot - top > kTallest) continue;
            for (int k = foot; k > top; k--) {
                const int i = k * gw + x;
                w->high[i] = fmaxf(w->low[i], w->level[foot * gw + x] + (float)((foot + 1 - k) * kM3dNode)), hangs[i] = kM3dFree;
            }
        }
    /* The arms of a candlestick reach over the wall beside its stem, and stand with it. */
    for (int y = 0; y < w->nodes_h; y++)
        for (int turn = 0; turn < 2; turn++)
            for (int k = 1, far = kArm; k < gw; k++) {
                const int x = turn ? gw - 1 - k : k, i = y * gw + x, stem = i + (turn ? 1 : -1);
                if (!w->cover[i] || !w->cover[stem] || hangs[stem] != kM3dFree) { far = kArm; continue; }
                if (hangs[i] == kM3dFree) { far = kArm; continue; }
                if (far-- <= 0 || w->ground[i] != kM3dWall || w->high[stem] < w->high[i]) { far = 0; continue; }
                w->high[i] = w->high[stem], hangs[i] = kM3dFree;
            }
}

static void FindFace(M3dWorld *w, int room, int bare);
static void HungUp(M3dWorld *w, int room);
static void FindFront(M3dWorld *w);
static void FindTints(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram);

static int Measure(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const int gw = w->nodes_w, gh = w->nodes_h, cw = w->cells_w;
    uint8_t *liquid = malloc((size_t)(cw * w->cells_h)), *hangs = malloc((size_t)(gw * gh)), *ledge = malloc((size_t)(gw * gh));
    Rough rough = { malloc((size_t)(gw * gh)), malloc((size_t)(gw * gh) * sizeof(float)), 0 };
    uint8_t *sunk = calloc((size_t)(gw * gh), 1), *under = calloc((size_t)(gw * gh), 1), *front = calloc((size_t)(gw * gh), 1), *rim = calloc((size_t)(cw * w->cells_h), 1), *laid = calloc((size_t)(gw * gh), 1), *leaves = calloc((size_t)(cw * w->cells_h), 1), *paint = calloc((size_t)(gw * gh), 1);
    if (!liquid || !hangs || !ledge || !rough.kind || !rough.v || !sunk || !under || !front || !rim || !laid || !leaves || !paint) { free(paint); free(leaves); free(laid); free(rim); free(front); free(under); free(liquid); free(hangs); free(ledge); free(rough.kind); free(rough.v); free(sunk); return 0; }
    ReadRough(w, room, &rough);
    FindBorder(w, vram, tiles1, tiles2);
    for (int i = 0; i < cw * w->cells_h; i++) {
        const int one = w->apart ? 0 : M3dMoves(tiles1, w->bg1[i]), two = M3dMoves(tiles2, w->bg2[i]);
        w->moving[i] = (uint8_t)(one > two ? one : two);
        if (!w->moving[i] && Hot(vram, tiles2, w->bg2[i], cgram)) w->moving[i] = kM3dStirs;
    }
    NameTiles(w, room, vram, tiles1, tiles2);
    w->outdoors = kOpenSky[room >> 5 & 3] >> (room & 31) & 1;
    LoneWater(w);
    SpreadWater(w, vram, tiles1, tiles2, cgram);
    FindBacking(w, vram, tiles1, tiles2, cgram);
    FindPlain(w, vram, tiles1, tiles2, cgram);
    FindTar(w, room, vram, tiles2);
    /* A waterfall stands: what a line calls an upright front is no pool, however it moves. */
    for (int i = 0; rough.any && i < cw * w->cells_h; i++)
        if (rough.kind[(i / cw * 4 + 1) * gw + i % cw * 4 + 1] == kRoughFace + 1) w->tile1[i] = w->tile2[i] = NULL, w->moving[i] = 0;
    const int painted = M3dPaints(w, room, vram, tiles1, tiles2, paint);
    FindEmitters(w, room, liquid);
    uint8_t *mark = calloc((size_t)(cw * w->cells_h), 1);
    if (mark) {
        for (int i = 0; i < cw * w->cells_h; i++) mark[i] = (uint8_t)(Shines(w, i) ? kEmitStill : !w->outdoors && Daylight(w, vram, tiles1, tiles2, i) ? kEmitWindow : 0);
        FindStill(w, mark, kEmitStill);
        /* A room has a window or two (0x0C, 0x34, 0x3E). Where the rule finds more, BG1 is added to BG2 for something else (0x0E, 0x30, 0x64). */
        const int before = w->emitters;
        FindStill(w, mark, kEmitWindow);
        if (w->emitters - before > kWindows && !Apart(w, before)) w->emitters = before;
        int next = 0, named = 0;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
            if ((l->kind != kRoughWindow && l->kind != kRoughWell) || w->emitters >= kM3dMaxEmitters) continue;
            if (!named++) w->emitters = before;       /* somebody looked: what the rule found is not needed */
            w->emitter[w->emitters++] = (M3dEmitter){ (l->y0 >> 4) * cw + (l->x0 >> 4), l->x0, l->y0, l->x1, l->y1, l->kind == kRoughWell ? kEmitWell : kEmitPane };
        }
        memset(w->marks, 0, (size_t)(gw * gh));
        next = 0;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
            if (l->kind != kRoughShine && l->kind != kRoughBeam) continue;
            /* What the rules found there is this. */
            int kept = 0;
            for (int k = 0; k < w->emitters; k++) {
                const M3dEmitter *e = &w->emitter[k];
                if (e->kind >= kEmitShine || e->x1 <= l->x0 || e->x0 >= l->x1 || e->y1 <= l->y0 || e->y0 >= l->y1) w->emitter[kept++] = *e;
            }
            w->emitters = kept;
            const int beam = l->kind == kRoughBeam;
            if (!beam && l->colours) continue;        /* nothing shines here */
            if (w->emitters < kM3dMaxEmitters) w->emitter[w->emitters++] = (M3dEmitter){ (l->y0 >> 4) * cw + (l->x0 >> 4), l->x0, l->y0, l->x1, l->y1, beam ? kEmitBeam : kEmitShine, l->v };
            for (int y = l->y0 / kM3dNode; y < l->y1 / kM3dNode && y < gh; y++)
                for (int x = l->x0 / kM3dNode; x < l->x1 / kM3dNode && x < gw; x++) w->marks[y * gw + x] |= beam ? kM3dBeam : kM3dShining;
        }
        /* Painted sky. A line names it; round towers that stand over one (`Sky`) it is what is light blue or white between them: which dots, the light sees. Collision
         * leaves much of a sky open, for nobody can get there. */
        next = 0;
        for (const M3dRough *l; (l = M3dRoughOf(room, &next));)
            for (int i = 0; l->kind == kRoughHeaven && i < gw * gh; i++) {
                const int x = i % gw * kM3dNode, y = i / gw * kM3dNode, cell = (y >> 4) * cw + (x >> 4);
                if ((!l->x1 || (x >= l->x0 && x < l->x1 && y >= l->y0 && y < l->y1)) && (!l->colours || l->colours >> (w->bg2[cell] >> 10 & 7) & 1)) w->marks[i] |= l->v ? kM3dHeaven | kM3dHeavenOver : kM3dHeaven;
            }
        for (int i = 0; rough.any && i < gw * gh; i++) if (rough.kind[i] == kRoughSky + 1) w->marks[i] |= kM3dMaybeHeaven;
        if (rough.any && rough.kind[0] == kRoughSparks + 1) {
            w->emitters = 0;
            for (int y = 0; y < w->cells_h; y += 2) for (int x = 0; x < cw && w->emitters < kM3dMaxEmitters; x += 2)
                w->emitter[w->emitters++] = (M3dEmitter){ y * cw + x, x * 16, y * 16, x * 16 + 32, y * 16 + 32, kEmitSpark };
        }
        /* Lava shines all over by itself. */
        if (M3dLavaFind(w, vram, tiles1, tiles2, cgram)) {
            int kept = 0;
            for (int k = 0; k < w->emitters; k++) if (!OverLava(w, &w->emitter[k])) w->emitter[kept++] = w->emitter[k];
            w->emitters = kept;
        }
        free(mark);
    }
    M3dPropsFind(w, vram, tiles1, tiles2);
    M3dHedgesFind(w, vram, tiles1, tiles2);
    M3dBlocksFind(w, room, vram, tiles1, tiles2);
    M3dTreesFind(w, room, vram, tiles1, tiles2, cgram);
    const float cliff = M3dCliffs(room);
    w->terraces = cliff > 0;
    int black = 0;
    for (int y = 0; y < gh; y++)
        for (int x = 0; x < gw; x++) {
            const int i = y * gw + x, cell = (y >> 2) * cw + (x >> 2), px = (x & 3) * 4 + 2, py = (y & 3) * 4 + 2;
            w->walk[i] = (uint8_t)(liquid[cell] || !SoeCollisionSolid(Blocks(w->collision[cell]), px, py));
            int drawn = 0;
            for (int k = 0; k < 4 && !drawn && !w->veil && !M3dSunken(w, cell); k++) drawn = M3dWorldDot(vram, tiles1, w->bg1[cell], px - 1 + (k & 1) * 2, py - 1 + (k >> 1) * 2);
            for (int k = 0; painted && k < 16 && !drawn; k++) drawn = M3dWorldDot(vram, tiles1, w->bg1[cell], px - 2 + (k & 3), py - 2 + (k >> 2));      /* a single dot is torn off there */
            w->cover[i] = (uint8_t)(drawn != 0);
            if (w->grass[cell] || (cliff && drawn && w->collision[cell] & 0x40)) w->walk[i] = 1;       /* a rim one walks behind blocks only those on it */
            if (drawn && !M3dVesselNode(w, i) ? OnFloor(w->tile1[cell], py) : OnFloor(w->tile2[cell], py)) w->walk[i] = 1;
            /* The plate a lifting beam lands on. */
            if (OnPlate(w, i)) w->walk[i] = 1;
            /* A gourd is no part of the room's sheets: the floor goes on at its foot. */
            const int prop = M3dHedgeAt(cell) || M3dTreeAt(cell) || M3dBlockNode(w, i) ? 2 : M3dPropsNode(w, i);
            if (prop) w->cover[i] &= M3dHedgeBelow(cell), w->walk[i] |= prop == 2;
            const uint16_t c = cgram[drawn ? drawn : M3dWorldDot(vram, tiles2, w->bg2[cell], px, py)];
            black += (c & 31) + (c >> 5 & 31) + (c >> 10 & 31) < 6;
        }
    w->sunny = w->outdoors && black * 12 < gw * gh;
    if (cliff) memcpy(under, w->walk, (size_t)(gw * gh));
    Trodden(w, liquid, cgram, vram, tiles1, tiles2);
    if (cliff) OnlyReached(w, under), memset(under, 0, (size_t)(gw * gh));
    /* Nobody walks here (a scene to look at): nothing says what is low, so nothing rises. */
    int stand = 0;
    for (int i = 0; i < gw * gh; i++) stand += w->walk[i];
    if (stand * 50 < gw * gh) memset(w->walk, 1, (size_t)(gw * gh));
    w->edges = painted;
    M3dStoneRims(w, room, vram, tiles1, tiles2, cgram);
    if (painted) M3dPaintLevels(w, room, paint);
    else if (!M3dTerraces(w, room, vram, tiles1, tiles2, cgram, leaves)) M3dLevels(w);
    FindHuts(w, vram, tiles1, tiles2);
    /* A tower drawn from the front: climbing it is no way up into the room, or the sky would be stretched over all its storeys. */
    if (rough.any && rough.kind[0] == kRoughSky + 1) memset(w->level, 0, (size_t)(gw * gh) * sizeof *w->level);
    w->described = M3dShapeRoom(w, room);
    /* A swamp blocks the way and is no wall. Its floors keep the levels they have without it. */
    for (int i = 0; i < gw * gh; i++) if ((rough.kind[i] == kRoughLow + 1 || rough.kind[i] == kRoughSparks + 1 || rough.kind[i] == kRoughFlat + 1) && !w->walk[i]) w->walk[i] = sunk[i] = 1;
    for (int i = 0; i < gw * gh; i++) if (rough.kind[i] == kRoughFlat + 1) w->level[i] = rough.v[i], rough.v[i] = 0;
    for (int i = 0; w->pits && i < gw * gh; i++) if (w->pit[i]) w->walk[i] = 1;
    GroundHuts(w, under);
    M3dClassify(w, liquid, vram, tiles1, tiles2, cgram);
    if (!w->described) M3dRims(w, vram, tiles1, tiles2, cgram, rim);
    /* While the heights are found, the floor under a chest is floor. */
    if (!w->described && !w->outdoors && !w->apart && !w->veil) M3dLaid(w, rim, laid);
    for (int i = 0; i < gw * gh; i++) if (laid[i]) w->walk[i] = 1, w->ground[i] = kM3dThing;
    if (cliff && M3dTerraceWalls(w, cliff, leaves)) ;
    else {
        if (w->described || !RiseUpright(w, &rough, rim, front)) Rise(w, w->low);
        Carry(w, w->low);
    }
    for (int i = 0; i < gw * gh; i++) if (sunk[i]) w->low[i] = w->level[i] - rough.v[i];
    for (int i = 0; w->described && i < gw * gh; i++) if (!isnan(w->said[0][i])) w->low[i] = w->said[0][i];
    /* The sheet of leaves over a whole room hangs at one height: nothing comes through it. */
    if (w->apart) for (int i = 0; i < gw * gh; i++) {
        w->high[i] = kCanopy, hangs[i] = 1;
        if (!w->veil && !w->described && !w->walk[i]) w->low[i] = fminf(w->low[i], fmaxf(w->level[i], kWall));
    }
    else {
        Cover(w, front, rim, hangs, cliff);
        for (int i = 0; i < gw * gh; i++) if (rough.kind[i] == kRoughFlat + 1) w->high[i] = w->low[i] = w->level[i], hangs[i] = 0;
        if (!w->described) M3dPieces(w, hangs, vram, tiles1, tiles2, !cliff);
        if (!w->described && !w->outdoors && !w->apart && !w->veil) StandOnFloor(w, laid, rim, hangs);
    }
    for (int i = 0; i < gw * gh; i++) if (laid[i]) w->walk[i] = 0;
    if (!w->apart && rough.any) CoverRough(w, &rough, sunk, hangs);
    /* What is drawn on BG1 belongs to the wall or the floor there, unless its tile says more. */
    for (int i = 0; w->described && i < gw * gh; i++)
        if (!isnan(w->said[1][i])) w->high[i] = w->cover[i] ? w->said[1][i] : w->low[i], hangs[i] = 0;
    if (!w->apart) Known(w, hangs, cliff > 0);
    M3dPosts(w, room, hangs);
    /* What goes on under a roof or under leaves (a trunk, a wall, a plant) never comes through them. */
    for (int i = 0; !w->apart && i < gw * gh; i++) if (w->cover[i] && (!w->described || !isnan(w->said[1][i])) && w->low[i] > w->high[i]) w->low[i] = w->high[i];
    for (int i = 0; i < gw * gh; i++) if (under[i] || front[i] || rough.kind[i] == kRoughSparks + 1) w->low[i] = w->high[i] = w->level[i], hangs[i] = 0;
    if ((w->outdoors || M3dPropsFlowers()) && !w->veil) Beds(w, vram, tiles1, tiles2, cgram, hangs, cliff ? leaves : NULL);
    if (w->outdoors && !w->veil && !w->apart && !w->described && !cliff) Woods(w, vram, tiles1, tiles2, cgram, hangs);
    if (painted) M3dPaintSheets(w, room, paint, vram, tiles1, tiles2, cgram), memset(hangs, 0, (size_t)(gw * gh));
    else if (cliff) M3dTerraceRims(w, leaves);
    for (int i = 0; w->pits && i < gw * gh; i++) if (w->pit[i]) w->low[i] = w->high[i] = w->level[i], hangs[i] = 0;
    for (int i = 0; i < cw * w->cells_h; i++) w->roofed[i] = w->tile1[i] && w->tile1[i]->stands == kHangs && !M3dLeafy(vram, tiles1, w->bg1[i], cgram);
    M3dStone(w, room, vram, tiles1, tiles2, cgram, hangs);
    M3dRavine(w, room, vram, tiles1, tiles2, hangs);
    w->halls = 0;
    M3dHalls(w, room, hangs);
    /* A floor said by its colours (a pipe, a gutter) lies level, whatever hangs down to it from the wall. */
    for (int i = 0; i < gw * gh; i++) if (OnPlate(w, i) || (w->halls && rough.kind[i] == kRoughFlat + 1)) w->low[i] = w->high[i] = w->level[i], hangs[i] = 0;
    M3dHiddenFind(w, vram, tiles1, tiles2, cgram);
    M3dGaps(w, room, hangs);
    if (w->described || w->halls) FindTints(w, vram, tiles1, tiles2, cgram);
    if (w->halls) HungUp(w, room);
    FindFace(w, room, w->halls);
    if (w->halls && !w->face.n) FindFace(w, room, 0);
    if (w->halls && !w->described) M3dHallBehind(w, vram, tiles1);
    if (w->described) FindFront(w);
    M3dLavaBehind(w);
    M3dGrassBumps(w, vram, tiles1, tiles2, cgram);
    M3dWood(w, vram, tiles2, cgram);
    M3dBoss(w, room, vram, tiles1, cgram, hangs);
    M3dPropsRings(w);
    M3dGiant(w, room, vram, tiles1, tiles2, cgram, hangs);
    FindLedges(w, ledge);
    Occupy(w, hangs, ledge);
    OccupyHuts(w);
    M3dPropsStand(w);
    M3dHedgesStand(w);
    M3dBlocksStand(w);
    M3dTreesStand(w);
    Around(w, w->top, w->near_top);
    M3dClassifyCover(w, hangs);
    M3dPanelsFind(w, room, vram, tiles1);
    if (w->water) PlainWater(w, vram, tiles1, tiles2, cgram), M3dWaterFind(w, vram, tiles1, tiles2);
    else M3dWaterForget();
    free(liquid);
    free(hangs);
    free(ledge);
    free(rough.kind);
    free(rough.v);
    free(sunk);
    free(under);
    free(front);
    free(rim);
    free(laid);
    free(leaves);
    free(paint);
    if (w->described) M3dShapeStands(w, room);
    w->measured++;
    return 1;
}

void M3dWorldDump(const M3dWorld *w, const char *file)
{
    const size_t n = (size_t)(w->nodes_w * w->nodes_h);
    const int32_t size[2] = { w->nodes_w, w->nodes_h };
    FILE *f = fopen(file, "wb");
    if (!f) return;
    fwrite(size, sizeof size, 1, f);
    fwrite(w->low, sizeof(float), n, f), fwrite(w->high, sizeof(float), n, f), fwrite(w->level, sizeof(float), n, f), fwrite(w->top, sizeof(float), n, f);
    fwrite(w->walk, 1, n, f), fwrite(w->cover, 1, n, f), fwrite(w->ground, 1, n, f), fwrite(w->over, 1, n, f);
    fclose(f);
}

int M3dWorldUpdate(M3dWorld *w, int room, const uint8_t *wram, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2,
                   const uint16_t *cgram, int shift_x, int shift_y)
{
    int next = 0;
    const M3dRough *line = M3dRoughOf(room, &next);
    if (line && line->kind == kRoughPicture) return 0;
    const int cw = wram[kCellsW], ch = W(wram, kCellsH);
    if (cw < 15 || ch < 13 || cw > kMaxSide || ch > kMaxSide || !Resize(w, cw, ch)) return 0;
    uint32_t hash = 0x811C9DC5u;
    const uint32_t cut = (uint32_t)(cw * ch * 2 + 8 * M3dGrassKinds(room));      /* the kinds of cells follow the grid, 8 bytes each */
    for (int i = 0; i < cw * ch; i++) {
        const uint16_t stamp = W(wram, kBank7F + 2u * (uint32_t)i);
        if (stamp > 0xFFFA) return 0;
        w->grass[i] = stamp < cut;
        w->bg1[i] = W(wram, kBank7F + stamp);
        w->bg2[i] = W(wram, kBank7F + stamp + 2u);
        w->collision[i] = W(wram, kBank7F + stamp + 4u);
        hash = (hash ^ stamp) * 0x01000193u;
        hash = (hash ^ w->collision[i]) * 0x01000193u;
    }
    w->shift_x = shift_x, w->shift_y = shift_y;
    if (w->room != room) w->apart = 0;
    const int parted = !w->apart && (shift_x || shift_y || w->veil);
    w->apart |= parted;
    /* A room's animations show up one by one while it fades in. Measuring takes the time of several frames, so they are gathered. */
    /* Frames. A graphic somebody named counts at once: water sleeps until it is known. One that merely moves matters less the longer it goes on, and each
     * measuring is a frame that comes late. */
    enum { kGather = 12, kPatience = 96, kMoved = 1, kNamed = 2 };
    static int gather;
    if (w->room != room) w->news = 0, w->waited = 0, gather = kGather;
    w->news |= (WatchTiles(w, room, vram, tiles1, tiles2) ? kMoved : 0) | (Named(vram) ? kNamed : 0);
    if (w->waited < gather) w->waited++;
    const int wait = w->news & kNamed ? kGather : gather;
    if (w->room == room && w->hash == hash && w->had_water == w->water && !parted && !(w->news && w->waited >= wait)) return 1;
    if (w->room == room && w->news && !(w->news & kNamed)) gather = gather * 2 < kPatience ? gather * 2 : kPatience;
    /* A cell changed, a gourd was opened, a door: measured with the graphics and colours of the time before. Flames and water are elsewhere by now, and
     * the rest of the room would come out a little different. */
    static uint16_t first_vram[0x8000], first_cgram[0x100];
    if (w->room != room || parted || w->news || w->had_water != w->water) memcpy(first_vram, vram, sizeof first_vram), memcpy(first_cgram, cgram, sizeof first_cgram);
    if (!Measure(w, room, first_vram, tiles1, tiles2, first_cgram)) return 0;
    w->room = room, w->hash = hash, w->had_water = w->water, w->news = w->waited = 0;
    return 1;
}

/* ---- the model -------------------------------------------------------------------------------- */

enum { kEdge = 10 };             /* pixels: where neighbours of a room with upright edges differ by more, one of them has a side */

/* A corner's height: the mean of the nodes around it; of those BG1 covers, for the cover. A described cover is torn where it jumps:
 * a roof does not hang together with the wall behind it. */
float M3dCornerOf(const M3dWorld *w, const float *height, const uint8_t *only, int gx, int gy, float mine, int edges)
{
    float sum = 0, all = 0, flat = 0;
    int n = 0, any = 0, flush = 1, flats = 0;
    for (int y = gy - 1; y <= gy; y++)
        for (int x = gx - 1; x <= gx; x++) {
            if (x < 0 || y < 0 || x >= w->nodes_w || y >= w->nodes_h) continue;
            const int i = y * w->nodes_w + x;
            all += w->low[i], any++;
            /* The foot of a described wall or thing touches the ground beside it. */
            if (only && !only[i] && w->described && mine < kTear / 3 && fabsf(w->low[i] - mine) < kTear / 3) { sum += w->low[i], n++; continue; }
            if (only && (!only[i] || (w->described && fabsf(height[i] - mine) > kTear))) continue;
            if (edges && fabsf(height[i] - mine) > kEdge) continue;
            if (w->edges && !(w->edged[i] == 1 || w->edged[i] == 2)) flat += height[i], flats++;
            sum += height[i], n++;
            flush &= fabsf(height[i] - w->low[i]) < 1;
        }
    if (flats) return flat / (float)flats;       /* a wall meets the ground at the ground's height, or a line stays open */
    /* A cover that lies on the ground or in a wall keeps to it at its edges too, or a gap opens there. */
    if (only && w->described && flush && any) return all / (float)any;
    /* Where nobody said anything the cover is painted on the ground or stands above it, never below. */
    if (only && !w->described && any && !edges) return fmaxf(n ? sum / (float)n : 0, all / (float)any);
    return n ? sum / (float)n : 0;
}

/* A corner of node i in one of the sheets. The stone of a hall is one body, whichever layers it is painted on. */
static float Corner(const M3dWorld *w, const float *height, const uint8_t *only, int gx, int gy, int i)
{
    if (!w->halls || w->flat) return M3dCornerOf(w, height, only, gx, gy, height[i], w->edges);
    return w->marks[i] & kM3dStone && fabsf(height[i] - M3dHallTop(w, i)) < 2 ? M3dHallCorner(w, NULL, NULL, i, gx, gy) : M3dHallCorner(w, height, only, i, gx, gy);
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

enum { kPitStep = 36 };          /* pixels: from here on a step of the rim is a corner, not a bend */
static float Fold(float t, float width);
static void BlockQuad(const M3dWorld *w, M3dModel *m, const M3dVertex v[4]);

/* A painted wall goes down from the rim row by row, to the pit's floor: how deep the line above node (gx, gy) lies. */
static float WallDepth(const M3dWorld *w, int gx, int gy)
{
    int rows = 0, full = 0;
    for (; gy - rows > 0 && rows * kM3dNode < 255 && w->pit[(gy - rows - 1) * w->nodes_w + gx]; rows++) if ((full = w->pit[(gy - rows - 1) * w->nodes_w + gx]) <= rows * kM3dNode) return (float)full;
    return fminf((float)(rows * kM3dNode), (float)full);
}

/* A pit's surface lies under the rim, its sides are upright. Its northern one is what the picture shows of it: the first row of the pit, or a wall. */
static float Depth(const M3dWorld *w, int gx, int gy, int k)
{
    if (w->pits == 2) {
        const int right = gx + (k == 1 || k == 2), below = gy + (k >= 2);
        const float dug = M3dDug(w, gx, gy, right * kM3dNode, below * kM3dNode);
        /* At the rim the hole hangs together with the ground beside it. */
        for (int n = 0; n < 4 && dug >= 0 && dug <= 6; n++) {
            const int nx = right - (n & 1), ny = below - (n >> 1);
            if (nx >= 0 && ny >= 0 && nx < w->nodes_w && ny < w->nodes_h && !w->pit[ny * w->nodes_w + nx]) return 0;
        }
        if (dug >= 0) return dug;
        const int to = gx + (k == 1 || k == 2 ? 1 : -1), row = gy + (k >= 2);
        const float mine = WallDepth(w, gx, row), next = to >= 0 && to < w->nodes_w && w->pit[gy * w->nodes_w + to] ? WallDepth(w, to, row) : mine;
        return fabsf(mine - next) <= kPitStep ? (mine + next) / 2 : mine;
    }
    const int gw = w->nodes_w, own = gy * gw + gx, cx = gx + (k == 1 || k == 2), south = k >= 2;
    if (south || !gy) return w->pit[own];
    for (int x = cx - 1; x <= cx; x++) if (x >= 0 && x < gw && w->pit[gy * gw + x] && !w->pit[(gy - 1) * gw + x]) return 0;
    return w->pit[own];
}

/* The western and eastern wall of such a pit where its floor meets it: the paint of the northern one in the same column. */
static void PitWalls(const M3dWorld *w, M3dModel *m, int gx, int gy, const M3dVertex v[4])
{
    const int gw = w->nodes_w;
    const int full = w->pit[gy * gw + gx], over = gy - full / kM3dNode;      /* the ground right above this piece of floor is drawn in that row */
    int rim = gy;
    while (rim > 0 && w->pit[(rim - 1) * gw + gx]) rim--;
    if (over < rim) return;                 /* still the northern wall */
    for (int side = 0; side < 2; side++) {
        const int nx = gx + (side ? 1 : -1), a = side ? 1 : 3, b = side ? 2 : 0;
        if (nx < 0 || nx >= gw) continue;
        int open = 0;
        for (int k = 0; k <= kPitStep / kM3dNode && over + k < w->nodes_h && !open; k++) open = w->pit[(over + k) * gw + nx] != 0;       /* or its wall begins just south of here, and is joined to ours */
        if (open) continue;
        const float deep = Depth(w, gx, gy, a), deep_b = Depth(w, gx, gy, b), in = side ? -1 : 1, x = v[a].x, top = (float)(rim * kM3dNode);
        for (float d = 0; d < deep; d += 8) {
            const float d1 = fminf(d + 8, deep), ua = x + in * (0.5f + Fold(v[a].z - top, 11)), ub = x + in * (0.5f + Fold(v[b].z - top, 11));
            const float ya = v[a].y + deep, yb = v[b].y + deep_b;
            BlockQuad(w, m, (M3dVertex[4]){ { x, ya - d, v[a].z, ua, top + d, 0.75f }, { x, yb - d, v[b].z, ub, top + d, 0.75f },
                                            { x, yb - d1, v[b].z, ub, top + d1, 0.75f }, { x, ya - d1, v[a].z, ua, top + d1, 0.75f } });
        }
    }
}

static void PitSides(const M3dWorld *w, M3dModel *m, int gx, int gy, const M3dVertex v[4])
{
    static const struct { int dx, dy, a, b; } kSides[3] = { { -1, 0, 3, 0 }, { 1, 0, 1, 2 }, { 0, 1, 2, 3 } };
    if (w->pits == 2) {
        PitWalls(w, m, gx, gy, v);
        if (gy + 1 >= w->nodes_h || w->pit[(gy + 1) * w->nodes_w + gx]) return;
        /* Its floor goes on under the southern rim, in the black that lies under the northern rim: the southern rim hides it in the drawing, but not from every place. */
        const float full = w->pit[gy * w->nodes_w + gx], left = full - Depth(w, gx, gy, 3), right = full - Depth(w, gx, gy, 2);
        int rim = gy;
        while (rim > 0 && w->pit[(rim - 1) * w->nodes_w + gx]) rim--;
        for (int k = 0; k < 4; k++) {
            M3dVertex q[4] = { v[3], v[2], v[2], v[3] };
            for (int c = 0; c < 4; c++) {
                const float on = 8 * (float)(k + (c >= 2)), down = fminf(on, c == 0 || c == 3 ? left : right);      /* first the rest of the wall, then the floor */
                q[c].y -= down, q[c].z += on - down, q[c].u = v[0].u + 2, q[c].v = (float)(rim * kM3dNode + 6), q[c].light = 0.6f;
            }
            BlockQuad(w, m, q);
        }
        return;
    }
    for (int k = 0; k < 3; k++) {
        const int nx = gx + kSides[k].dx, ny = gy + kSides[k].dy;
        if (nx < 0 || nx >= w->nodes_w || ny >= w->nodes_h || w->pit[ny * w->nodes_w + nx]) continue;
        M3dVertex a = v[kSides[k].a], b = v[kSides[k].b], up_a = a, up_b = b;
        up_a.y += Depth(w, gx, gy, kSides[k].a), up_b.y += Depth(w, gx, gy, kSides[k].b);
        up_a.z = up_a.v + up_a.y, up_b.z = up_b.v + up_b.y;
        const float in_x = (float)kSides[k].dx, in_y = (float)kSides[k].dy;
        a.u = up_a.u += in_x, b.u = up_b.u += in_x, a.v = up_a.v += in_y, b.v = up_b.v += in_y;
        a.light = b.light = 0.35f, up_a.light = up_b.light = 0.6f;
        M3dQuad(m, up_a, up_b, b, a);
    }
}

/* The sides of rock and wall, down to what one sees beside them: nobody painted them, so they get the dots of their own edge, dark: from behind
 * its black outline. */
static void Sides(const M3dWorld *w, M3dModel *m, int gx, int gy, const M3dVertex v[4])
{
    static const struct { int dx, dy, a, b; } kSides[3] = { { -1, 0, 3, 0 }, { 1, 0, 1, 2 }, { 0, 1, 2, 3 } };
    const float kIn = 3.5f;
    for (int k = 0; k < 3; k++) {
        const int nx = gx + kSides[k].dx, ny = gy + kSides[k].dy, n = ny * w->nodes_w + nx;
        if (nx < 0 || nx >= w->nodes_w || ny >= w->nodes_h || (w->face.n && (kSides[k].dx || w->edges == 2 || (w->edges && w->edged[gy * w->nodes_w + gx] & 1)))) continue;      /* FaceSides */
        const float mine = w->high[gy * w->nodes_w + gx], next = w->cover[n] ? w->high[n] : w->low[n], low = w->thick ? fmaxf(next, mine - (float)w->thick) : next;
        if (mine - low <= kEdge) continue;
        M3dVertex up_a = v[kSides[k].a], up_b = v[kSides[k].b];
        const float dim = kSides[k].dy && !w->thick ? 0.15f : 0.6f;       /* over the mouth of a cave */
        up_a.light = up_b.light = dim;
        up_a.u -= kIn * (float)kSides[k].dx, up_b.u -= kIn * (float)kSides[k].dx, up_a.v -= kIn * (float)kSides[k].dy, up_b.v -= kIn * (float)kSides[k].dy;
        M3dVertex a = up_a, b = up_b;
        a.y = b.y = low, a.light = b.light = dim * 0.6f;
        if (w->edged[gy * w->nodes_w + gx] == 1) a.z = a.v + low, b.z = b.v + low;      /* a wall's side runs back to the wall beside it */
        M3dQuad(m, up_a, up_b, b, a);
    }
}

static float Fold(float t, float width) { const float r = fmodf(t, 2 * width); return r < width ? r : 2 * width - r; }

/* A room with upright edges has walls that run north and south, and the game never shows their sides. They are of the same rock as the wall in the
 * back: its front, column by column from its foot up, mirrored back and forth for as long as the room is. */
enum { kFaceTall = 128 };

/* Is this node part of a front? Among terraces: what climbs a row for every row and has a rock's palette (bits, where a line names them). */
static int InFace(const M3dWorld *w, int i, int rocks)
{
    if (w->edges) return w->edged[i] == 1;
    const int cell = (i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2);
    const M3dTile *t = w->tile1[cell];
    if (!(rocks >> (w->bg2[cell] >> 10 & 7) & 1) || (w->cover[i] && !(rocks >> (w->bg1[cell] >> 10 & 7) & 1))) return 0;
    const int south = i + w->nodes_w;
    return !w->walk[i] && south < w->nodes_w * w->nodes_h && fabsf(w->low[i] - w->low[south] - kM3dNode) < 1 && w->ground[i] != kM3dFoliage
        && w->over[i] != kM3dFoliage && (!t || t->stands == kStays);
}

/* What hangs on a hall's wall is no stone: a pennant, a window, a torch. Marked in tinted. */
static void HungUp(M3dWorld *w, int room)
{
    int next = 0;
    for (int i = 0; i < w->nodes_w * w->nodes_h; i++) w->tinted[i] |= w->moving[(i / w->nodes_w >> 2) * w->cells_w + (i % w->nodes_w >> 2)] != 0;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) {
        if (l->kind != kRoughCard && l->kind != kRoughWindow) continue;
        for (int y = l->y0 / kM3dNode; y < (l->y1 + kM3dNode - 1) / kM3dNode && y < w->nodes_h; y++)
            for (int x = l->x0 / kM3dNode; x < (l->x1 + kM3dNode - 1) / kM3dNode && x < w->nodes_w; x++) w->tinted[y * w->nodes_w + x] = 1;
    }
}

static void FindFace(M3dWorld *w, int room, int bare)
{
    const int gw = w->nodes_w, gh = w->nodes_h;
    int next = 0, rocks = 0xFF;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughGiant) rocks = l->y0;
    int best = 0;
    w->face.n = 0;
    for (int half = 0; (w->edges || w->terraces || w->halls) && half < gh; half++) {
        /* A run of columns whose foot lies in this row or near the one before. */
        for (int x = 0; x < gw; x++) {
            int16_t foot[64];
            int n = 0, tall = kFaceTall, y = half;
            for (; x + n < gw && n < 64; n++) {
                int at = -1;
                for (int d = 0; d < 5 && at < 0; d++) {
                    const int r = y + (d & 1 ? (d + 1) / 2 : -d / 2);
                    if (r > 0 && r < gh && (w->edges ? !w->edged[r * gw + x + n] : w->walk[r * gw + x + n]) && InFace(w, (r - 1) * gw + x + n, rocks)) at = r;
                }
                if (at < 0 || (!n && at != half)) break;
                int up = 0;
                while (at - 1 - up >= 0 && InFace(w, (at - 1 - up) * gw + x + n, rocks) && !(bare && w->tinted[(at - 1 - up) * gw + x + n]) && up < kFaceTall / kM3dNode) up++;
                if (up * kM3dNode < 40) break;
                y = at, foot[n] = (int16_t)(at * kM3dNode), tall = up * kM3dNode < tall ? up * kM3dNode : tall;
            }
            if (n * tall > best && n >= 6) best = n * tall, w->face.x = x, w->face.n = n, w->face.tall = tall, memcpy(w->face.foot, foot, sizeof foot);
            if (n > 1) x += n - 1;
        }
    }
}

static void PaintFace(const M3dWorld *w, M3dTexture *t, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    static uint8_t *dots;
    static size_t size;
    static unsigned read;
    const size_t n = (size_t)t->w * (size_t)t->h;
    const int used = w->edges || w->terraces || w->halls || t->w < 192 ? t->w : 192;      /* a house is not deeper than that */
    if (!w->face.n) return;
    if (n > size) free(dots), dots = malloc(n), size = dots ? n : 0, read = 0;
    if (!size) return;
    if (read != w->measured)
        for (int y = 0; y < t->h; y++)
            for (int x = 0; x < used; x++) {
                const int wide = w->face.n * kM3dNode, a = x % (2 * wide), px = a < wide ? a : 2 * wide - 1 - a;
                const int b = (t->h - 1 - y) % (2 * w->face.tall), up = b < w->face.tall ? b : 2 * w->face.tall - 1 - b;
                const int rx = w->face.x * kM3dNode + px, ry = w->face.foot[px / kM3dNode] - 1 - up, cell = (ry >> 4) * w->cells_w + (rx >> 4);
                int dot = M3dWorldDot(vram, tiles1, w->bg1[cell], rx & 15, ry & 15);
                if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], rx & 15, ry & 15);
                dots[(size_t)y * (size_t)t->w + (size_t)x] = (uint8_t)(dot & 127);
            }
    read = w->measured;
    uint32_t colour[128];
    const uint8_t *b = c->brightness;
    for (int i = 0; i < 128; i++) {
        const uint16_t v = c->cgram[i];
        colour[i] = M3dAs(0xFF000000u | (uint32_t)b[v & 31] << 16 | (uint32_t)b[v >> 5 & 31] << 8 | b[v >> 10 & 31], kM3dIsGround);
    }
    for (int y = 0; y < t->h; y++) for (int x = 0; x < used; x++) t->argb[(size_t)y * (size_t)t->w + (size_t)x] = colour[dots[(size_t)y * (size_t)t->w + (size_t)x]];
    /* The last column: the dark of the stone between the rooms. */
    for (int y = 0; w->halls && y < t->h; y++) t->argb[(size_t)(y + 1) * (size_t)t->w - 1] = M3dAs(0xFF000000u | (uint32_t)b[2] * 0x10101u, kM3dIsGround);
}

/* The sides of cliffs between terraces, set aside while the ground is built: they get the paint of a front too. */
static struct { M3dVertex *v; int n, size; } s_side;

static int SetAside(const M3dWorld *w, const M3dVertex v[4])
{
    if (s_side.n + 4 > s_side.size) {
        const int size = s_side.size ? 2 * s_side.size : 4096;
        M3dVertex *more = realloc(s_side.v, (size_t)size * sizeof *more);
        if (!more) return 0;
        s_side.v = more, s_side.size = size;
    }
    const int along = fabsf(v[0].y - v[1].y) + fabsf(v[3].y - v[2].y) > fabsf(v[0].y - v[3].y) + fabsf(v[1].y - v[2].y);
    for (int k = 0; k < 4; k++) {
        M3dVertex *to = &s_side.v[s_side.n++];
        *to = v[k];
        to->u = Fold(along ? v[k].v : v[k].u, (float)(w->h + kFaceTall)), to->v = kFaceTall - Fold(fabsf(v[k].y), kFaceTall), to->light = 0.8f;    /* higher up the paint comes back, mirrored */
    }
    return 1;
}

/* How far down one looks past the edge of a node: to its neighbour, or where that is a front of bare rock, to the front's foot. */
static float Foot(const M3dWorld *w, int n)
{
    if (w->edges == 2) while (w->edged[n] == 1 && n + w->nodes_w < w->nodes_w * w->nodes_h) n += w->nodes_w;
    return w->cover[n] && w->edged[n] != 2 ? w->high[n] : w->low[n];
}

/* Is a dot of the map painted rock, about as high as `high`? */
static int IsRock(const M3dWorld *w, int px, int row, float high)
{
    const int x = px >> 2, y = row >> 2, i = y * w->nodes_w + x;
    return px >= 0 && row >= 0 && x < w->nodes_w && y < w->nodes_h && w->edged[i] & 1 && fabsf(w->high[i] - high) <= kEdge && w->solid[i] >> ((row & 3) * kM3dNode + (px & 3)) & 1;
}

/* Where a rock ends on the next row, from where it ended on this one: its last dot in the west (s < 0) or in the east. 0: it does not go on. */
static int NextRim(const M3dWorld *w, int *px, int row, float high, int s)
{
    const int in = s < 0 ? 0 : -1;      /* the dot inside the rim */
    int step = 0;
    if (IsRock(w, *px + in, row, high)) { while (step < 2 * kM3dNode && IsRock(w, *px + in + s, row, high)) *px += s, step++; }
    else while (step < 2 * kM3dNode && !IsRock(w, *px + in, row, high)) *px -= s, step++;
    return step < 2 * kM3dNode;
}

/* The painted rim of a rock at the upper edge of a row, evened out over the rows round it. The artists drew slopes in steps, and each step's side stood
 * behind the rim like the tooth of a saw. Where the rim ends it stays where it is. */
static float Rim(const M3dWorld *w, int gx, int gy, int row, int s)
{
    enum { kEven = 10 };
    const float high = w->high[gy * w->nodes_w + gx];
    int at = (gx + (s > 0)) * kM3dNode, first = gy * kM3dNode;
    while (first < (gy + 1) * kM3dNode && !NextRim(w, &at, first, high, s)) at = (gx + (s > 0)) * kM3dNode, first++;
    if (first == (gy + 1) * kM3dNode) return (float)at;
    int x[2 * kEven], from = first, to = first;
    x[first - row + kEven] = at;
    for (int px = at; from > row - kEven && NextRim(w, &px, from - 1, high, s);) x[--from - row + kEven] = px;
    for (int px = at; to < row + kEven - 1 && NextRim(w, &px, to + 1, high, s);) x[++to - row + kEven] = px;
    const int up = row - from, down = to + 1 - row, n = up < down ? up : down;
    if (n <= 0) return (float)x[(up <= 0 ? from : to) - row + kEven];
    float sum = 0;
    for (int r = row - n; r < row + n; r++) sum += (float)x[r - row + kEven];
    return sum / (float)(2 * n);
}

/* One piece of a side, from (xa, row va) at height ta to (xb, row vb) at height tb, down to `low`. */
static void FaceSide(const M3dWorld *w, M3dModel *m, int own, float xa, float xb, float va, float vb, float ta, float tb, float low)
{
    M3dVertex q[4];
    for (int k = 0; k < 4; k++) {
        const int down = k >= 2, second = k == 1 || k == 2;
        const float v = second ? vb : va, top = second ? tb : ta, h = down ? low : top;
        /* A wall's side runs back to the wall beside it, a rock's falls straight. */
        const float z = down && (w->edged[own] != 1 || w->solid[own] != 0xFFFF) ? v + top : v + h;
        q[k] = (M3dVertex){ second ? xb : xa, h, z, z, fmaxf(0, kFaceTall - h), 0.9f };
    }
    M3dQuad(m, q[0], q[1], q[2], q[3]);
}

static void FaceSides(const M3dWorld *w, M3dModel *m, int texture)
{
    const int gw = w->nodes_w;
    if (w->flat || !w->face.n) return;
    if (s_side.n) M3dBeginMesh(m, texture, 0);
    for (int i = 0; i + 3 < s_side.n; i += 4) M3dQuad(m, s_side.v[i], s_side.v[i + 1], s_side.v[i + 2], s_side.v[i + 3]);
    if (!w->edges) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            const int own = gy * gw + gx;
            if (w->edges == 2 ? w->edged[own] == 2 || w->edged[own] == 8 : !(w->edged[own] & 1)) continue;
            /* A front painted too short for its height, or not at all, goes on down to the ground. */
            if (gy + 1 < w->nodes_h) {
                const int n = own + gw;
                const float low = w->cover[n] ? w->high[n] : w->low[n];
                if (w->high[own] - low > kEdge && w->edged[n] != 2 && (w->edges == 2 || !w->edged[n])) {
                    const float x0 = (float)(gx * kM3dNode), x1 = x0 + kM3dNode, h = w->high[own], z = (float)((gy + 1) * kM3dNode) + h;
                    M3dQuad(m, (M3dVertex){ x0, h, z, x0, kFaceTall - h, 0.9f }, (M3dVertex){ x1, h, z, x1, kFaceTall - h, 0.9f },
                            (M3dVertex){ x1, low, z, x1, kFaceTall - low, 0.9f }, (M3dVertex){ x0, low, z, x0, kFaceTall - low, 0.9f });
                }
                if (w->edges == 2 && w->edged[own] == 1) continue;       /* a front has no depth: the side is that of the top behind it */
            }
            for (int s = -1; s <= 1; s += 2) {
                const int nx = gx + s, n = own + s;
                if (nx < 0 || nx >= gw) continue;
                const float low = Foot(w, n);
                if (w->high[own] - low <= kEdge) continue;
                const int cx = gx + (s > 0);
                const float north = Corner(w, w->high, NULL, cx, gy, own), south = Corner(w, w->high, NULL, cx, gy + 1, own);
                FaceSide(w, m, own, Rim(w, gx, gy, gy * kM3dNode, s), Rim(w, gx, gy, (gy + 1) * kM3dNode, s), (float)(gy * kM3dNode), (float)((gy + 1) * kM3dNode), north, south, low);
            }
        }
}

/* Under what hangs free (w->thick) the ground goes on, though nobody painted it: the nearest there is, mirrored at its border, in the dark. */
static void Below(const M3dWorld *w, M3dModel *m, int texture)
{
    enum { kFar = 28 };
    static const int kWay[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
    const int gw = w->nodes_w, gh = w->nodes_h;
    if (!w->thick || w->flat) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            if (w->edged[gy * gw + gx] != 3) continue;
            int best = kFar, sx = gx, sy = gy, turn = 0;
            for (int d = 0; d < 4; d++)
                for (int k = 1; k < best; k++) {
                    const int x = gx + k * kWay[d][0], y = gy + k * kWay[d][1];
                    if (x < 0 || y < 0 || x >= gw || y >= gh) break;
                    if (w->edged[y * gw + x]) continue;
                    const int mx = x + (k - 1) * kWay[d][0], my = y + (k - 1) * kWay[d][1], whole = mx >= 0 && my >= 0 && mx < gw && my < gh && !w->edged[my * gw + mx];
                    best = k, sx = whole ? mx : x, sy = whole ? my : y, turn = whole ? 1 + (d > 1) : 0;
                    break;
                }
            if (best == kFar) continue;
            M3dVertex v[4];
            for (int k = 0; k < 4; k++) {
                const int a = k == 1 || k == 2, b = k >= 2;
                v[k] = (M3dVertex){ (float)((gx + a) * kM3dNode), 0, (float)((gy + b) * kM3dNode), (float)((sx + (turn == 1 ? !a : a)) * kM3dNode), (float)((sy + (turn == 2 ? !b : b)) * kM3dNode), 0.7f };
            }
            M3dQuad(m, v[0], v[1], v[2], v[3]);
        }
}

/* Behind a rock the ground goes on, or one looks past the rock's edge into nothing: its last rows again, mirrored. */
static void Under(const M3dWorld *w, M3dModel *m, int gx, int gy, const M3dVertex v[4], const float *height)
{
    const int gw = w->nodes_w, own = gy * gw + gx, south = own + gw;
    if (gy + 1 >= w->nodes_h || (w->edges == 2 ? w->edged[south] == 2 || w->edged[south] == 8 : !(w->edged[south] & 1 || w->edged[south] & 4))) return;
    const float mine = height[own];
    float far = w->high[south] - mine;
    if (far <= kEdge) return;
    /* Where the ground is painted again south of it, it needs no copy. */
    int again = 1;
    while ((float)(again * kM3dNode) < far && gy + 1 + again < w->nodes_h && (w->edged[south + again * gw] != w->edged[own] || fabsf(w->high[south + again * gw] - mine) >= 1)) again++;
    far = fminf(far, (float)(again * kM3dNode));
    int rows = 1;
    while (rows < gy && rows * kM3dNode < far && w->edged[own - rows * gw] == w->edged[own] && fabsf(height[own - rows * gw] - mine) < 1) rows++;
    M3dVertex a = v[3], b = v[2];
    for (float z = 0; z < far; z += (float)(rows * kM3dNode)) {
        const float long_ = fminf((float)(rows * kM3dNode), far - z);
        M3dVertex a0 = a, b0 = b, a1 = a, b1 = b;
        a0.z += z, b0.z += z, a1.z += z + long_, b1.z += z + long_, a1.v -= long_, b1.v -= long_;
        M3dQuad(m, a0, b0, b1, a1);
    }
}

/* A corner of a pipe or of a thing that stands by itself: rounded, and whole among its own. */
static float Rounded(const M3dWorld *w, int cx, int cy, int own)
{
    const int gw = w->nodes_w, is = w->edged[own];
    const float round = cx < gw && cy < w->nodes_h ? w->relief[cy * gw + cx] : 0;
    if (is & 4) return w->high[own] + round;
    float sum = 0;
    int n = 0;
    for (int y = cy - 1; y <= cy; y++)
        for (int x = cx - 1; x <= cx; x++) {
            const int i = y * gw + x;
            if (x < 0 || y < 0 || x >= gw || y >= w->nodes_h || w->edged[i] != is || fabsf(w->high[i] - w->high[own]) > 2 * kEdge) continue;
            sum += w->high[i] + (y < cy ? -kM3dNode / 2 : kM3dNode / 2), n++;
        }
    return fmaxf(0, n ? sum / (float)n : w->high[own]) + round;
}

/* The lower half of a pipe, which no picture shows: it curls in under its edge and ends there. Below it is air. */
static void PipeSides(const M3dWorld *w, M3dModel *m, int gx, int gy, const M3dVertex v[4])
{
    static const struct { int dx, dy, a, b; } kSides[3] = { { -1, 0, 3, 0 }, { 1, 0, 1, 2 }, { 0, 1, 2, 3 } };
    static const struct { float down, in, light; } kCurl[3] = { { 0, 0, 0.55f }, { 5, 1, 0.38f }, { 8, 5, 0.2f } };
    for (int k = 0; k < 3; k++) {
        const int nx = gx + kSides[k].dx, ny = gy + kSides[k].dy;
        if (nx < 0 || nx >= w->nodes_w || ny >= w->nodes_h || w->edged[ny * w->nodes_w + nx] == 4) continue;
        const float dx = (float)kSides[k].dx, dy = (float)kSides[k].dy;
        for (int s = 0; s < 2; s++) {
            M3dVertex q[4] = { v[kSides[k].a], v[kSides[k].b], v[kSides[k].b], v[kSides[k].a] };
            for (int c = 0; c < 4; c++) {
                const int step = s + (c >= 2);
                q[c].y -= kCurl[step].down, q[c].x -= dx * kCurl[step].in, q[c].z -= dy * kCurl[step].in, q[c].light = kCurl[step].light;
                q[c].u -= dx * (3 + 2 * (float)step), q[c].v -= dy * (3 + 2 * (float)step);
            }
            M3dQuad(m, q[0], q[1], q[2], q[3]);
        }
    }
}

static M3dVertex Between(const M3dVertex *a, const M3dVertex *b, float t)
{
    return (M3dVertex){ a->x + (b->x - a->x) * t, a->y + (b->y - a->y) * t, a->z + (b->z - a->z) * t, a->u + (b->u - a->u) * t, a->v + (b->v - a->v) * t, a->light + (b->light - a->light) * t };
}

/* Where the ground drops sideways within one node, the node's four dots were drawn out over the whole drop: streaks. Such a side needs as much paint as it
 * is high: that of the higher ground beside it, mirrored, there and back again. */
static int Wrapped(const M3dWorld *w, M3dModel *m, int texture, const float *height, const M3dVertex v[4])
{
    enum { kDrop = 10, kWide = 32 };
    static const float kLess = 0.4f;       /* one sees it at a sharp angle: all of the paint would flicker */
    const float north = v[0].y - v[1].y, south = v[3].y - v[2].y, drop = fmaxf(fabsf(north), fabsf(south));
    if (w->flat || drop < kDrop || north * south < 0) return 0;
    const int left = north + south > 0, way = left ? -1 : 1;           /* the higher side; which way its ground lies */
    const M3dTexture *t = &m->texture[texture];
    const int row = (int)v[0].v, edge = (int)(left ? v[0].u : v[1].u), first = left ? edge - 1 : edge;
    const float half = (fmaxf(v[0].y, v[1].y) + fmaxf(v[3].y, v[2].y)) / 2 - drop / 2;
    int run = 0;
    for (; run < kWide; run++) {
        const int x = first + way * run;
        if (x < t->x || x >= t->x + t->w || row < t->y || row + kM3dNode > t->y + t->h || height[row / kM3dNode * w->nodes_w + x / kM3dNode] < half) break;
        int bare = 0;
        for (int k = 0; k < kM3dNode; k++) bare |= !t->argb[(size_t)(row + k - t->y) * (size_t)t->w + (size_t)(x - t->x)];
        if (bare) break;
    }
    if (run < kM3dNode) return 0;
    const float paint = fmaxf(kM3dNode, drop * kLess);
    const M3dVertex *top[2] = { left ? &v[0] : &v[1], left ? &v[3] : &v[2] }, *foot[2] = { left ? &v[1] : &v[0], left ? &v[2] : &v[3] };
    for (int k = 0; (float)(k * run) < paint; k++) {
        const float a = (float)(k * run), b = fminf(a + (float)run, paint);
        M3dVertex q[4] = { Between(top[0], foot[0], a / paint), Between(top[0], foot[0], b / paint), Between(top[1], foot[1], b / paint), Between(top[1], foot[1], a / paint) };
        q[0].u = q[3].u = (float)edge + (float)way * (k & 1 ? (float)run : 0), q[1].u = q[2].u = (float)edge + (float)way * (k & 1 ? (float)run - (b - a) : b - a);
        if (left) M3dQuad(m, q[0], q[1], q[2], q[3]);
        else M3dQuad(m, q[1], q[0], q[3], q[2]);
    }
    return 1;
}

/* One sees through it somewhere: a railing, leaves. */
static int Bared(const M3dModel *m, int texture, const M3dVertex v[4])
{
    const M3dTexture *t = &m->texture[texture];
    for (int k = 0; k < kM3dNode * kM3dNode; k++) if (!t->argb[(size_t)((int)v[0].v + k / kM3dNode - t->y) * (size_t)t->w + (size_t)((int)v[0].u + k % kM3dNode - t->x)]) return 1;
    return 0;
}

/* Level ground in one piece as far as it goes on eastward, up to kLong pixels: a dot less wide than its paint is nowhere, for along a row of the picture nothing
 * comes nearer. Most of a room is level, and half of all triangles go. The bones show every node by itself: there a net's edges are counted. */
static void LevelQuad(const M3dWorld *w, M3dModel *m, const M3dVertex v[4], int *strip)
{
    enum { kLong = 32 };
    const int level = !w->nodes && v[0].y == v[1].y && v[0].y == v[2].y && v[0].y == v[3].y && v[0].light == v[1].light && v[0].light == v[2].light && v[0].light == v[3].light;
    if (level && *strip == m->vertices && !m->failed && *strip >= 6) {
        M3dVertex *q = &m->vertex[*strip - 6];               /* a b c, a c d */
        if (q[1].x == v[0].x && q[1].z == v[0].z && q[1].y == v[0].y && q[1].v == v[0].v && q[1].u == v[0].u && q[1].light == v[0].light && v[1].x - q[0].x <= kLong) {
            q[1].x = q[2].x = q[4].x = v[1].x, q[1].u = q[2].u = q[4].u = v[1].u;
            return;
        }
    }
    M3dQuad(m, v[0], v[1], v[2], v[3]);
    *strip = level ? m->vertices : -1;
}

/* The heights the ground's net has at the corners of each node, west to east and north to south; none: NAN. What has the same corner at two heights is torn there. */
static float (*s_net)[4];
static size_t s_nets;

static void ForgetNet(const M3dWorld *w)
{
    const size_t n = (size_t)w->nodes_w * (size_t)w->nodes_h;
    if (n > s_nets) free(s_net), s_net = malloc(n * sizeof *s_net), s_nets = s_net ? n : 0;
    for (size_t i = 0; i < s_nets; i++) for (int k = 0; k < 4; k++) s_net[i][k] = NAN;
}

/* Between two neighbours whose nets do not meet: a piece from the one's edge to the other's, in the dark of the higher one's last dot. Where a side of its own was
 * built, or the floor goes on behind, that is what one sees: a seam shows only where else nothing would, a hole right through the ground. */
static void Seam(M3dModel *m, float x0, float row0, float x1, float row1, const float a[2], const float b[2], float u, float v)
{
    const float gap = M3dMost(fabsf(a[0] - b[0]), fabsf(a[1] - b[1]));
    if (!(gap > 0.5f)) return;                   /* also where one of them has no net */
    M3dQuad(m, (M3dVertex){ x0, a[0], row0 + a[0], u, v, 0.55f }, (M3dVertex){ x1, a[1], row1 + a[1], u, v, 0.55f },
            (M3dVertex){ x1, b[1], row1 + b[1], u, v, 0.55f }, (M3dVertex){ x0, b[0], row0 + b[0], u, v, 0.55f });
}

static void Seams(const M3dWorld *w, M3dModel *m, int texture)
{
    if (!s_nets || w->flat) return;
    M3dBeginMesh(m, texture, kM3dFills);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            const int i = gy * w->nodes_w + gx;
            const float x = (float)(gx * kM3dNode), row = (float)(gy * kM3dNode), *h = s_net[i];
            if (gx + 1 < w->nodes_w) {
                const float *e = s_net[i + 1], mine[2] = { h[1], h[2] }, its[2] = { e[0], e[3] };
                const int west = h[1] + h[2] > e[0] + e[3];      /* the higher one lends its dots */
                Seam(m, x + kM3dNode, row, x + kM3dNode, row + kM3dNode, mine, its, x + kM3dNode + (west ? -0.5f : 0.5f), row + kM3dNode / 2);
            }
            if (gy + 1 < w->nodes_h) {
                const float *e = s_net[i + w->nodes_w], mine[2] = { h[3], h[2] }, its[2] = { e[0], e[1] };
                const int north = h[3] + h[2] > e[0] + e[1];
                Seam(m, x, row + kM3dNode, x + kM3dNode, row + kM3dNode, mine, its, x + kM3dNode / 2, row + kM3dNode + (north ? -0.5f : 0.5f));
            }
        }
}

static void Sheet(const M3dWorld *w, M3dModel *m, int texture, const float *height, const uint8_t *only)
{
    int strip = -1;
    M3dBeginMesh(m, texture, 0);
    for (int gy = w->y / kM3dNode; gy < (w->y + w->view_h) / kM3dNode; gy++)
        for (int gx = w->x / kM3dNode; gx < (w->x + w->view_w) / kM3dNode; gx++) {
            if (!w->flat && (gx < w->west || gx >= w->east || gy < w->north)) continue;      /* Border goes on from here */
            if (only && !only[gy * w->nodes_w + gx]) continue;
            M3dVertex v[4];
            const int hide = w->edged[gy * w->nodes_w + gx] == 8;       /* a giant's: it hangs together, whatever its neighbours do */
            const int all = w->edges && !hide && !only == !w->cover[gy * w->nodes_w + gx];       /* what one sees hangs together, whichever layer it is on */
            for (int k = 0; k < 4; k++) {
                const int cx = gx + (k == 1 || k == 2), cy = gy + (k >= 2);
                const float px = (float)(cx * kM3dNode), py = (float)(cy * kM3dNode), h = w->halls ? Corner(w, height, only, cx, cy, gy * w->nodes_w + gx) : M3dCornerOf(w, all ? w->high : height, all ? NULL : only, cx, cy, height[gy * w->nodes_w + gx], hide ? 0 : w->edges);
                v[k] = (M3dVertex){ px, h, py + h, px, py, w->wood && !w->flat && cx < w->nodes_w && cy < w->nodes_h ? w->gloom[cy * w->nodes_w + cx] : 1 };
            }
            const int edged = w->edges && !hide && !w->flat && (all || fabsf(height[gy * w->nodes_w + gx] - w->high[gy * w->nodes_w + gx]) < 1) ? w->edged[gy * w->nodes_w + gx] : 0;
            if (edged == 2 || edged & 4) for (int k = 0; k < 4; k++) v[k].y = Rounded(w, gx + (k == 1 || k == 2), gy + (k >= 2), gy * w->nodes_w + gx), v[k].z = v[k].v + v[k].y;
            if (edged == 4 && all) PipeSides(w, m, gx, gy, v);
            if (all && !w->flat && w->edged[gy * w->nodes_w + gx] & 1) Sides(w, m, gx, gy, v);
            /* Below a rim of bare rock the ground goes on too: the rim's own paint has holes. */
            if (w->edges == 2 ? !w->flat && !hide && w->edged[gy * w->nodes_w + gx] != 1 && w->edged[gy * w->nodes_w + gx] != 2 : all && !w->flat && !w->edged[gy * w->nodes_w + gx]) Under(w, m, gx, gy, v, w->edges == 2 && all ? w->high : w->low);
            const int pit = !w->flat && w->pits && w->pit[gy * w->nodes_w + gx] && (w->pits != 2 || !only || w->pit_over[gy * w->nodes_w + gx]);
            for (int k = 0; pit && k < 4; k++) v[k].y -= Depth(w, gx, gy, k), v[k].z = v[k].v + v[k].y;
            if (pit && !only) PitSides(w, m, gx, gy, v);
            if (only && w->creature && !w->flat && v[0].y + v[1].y < v[2].y + v[3].y - 24) continue;
            /* The side of a house, seen from beside it: nobody drew it. Dark, so its stretched dots do not show. */
            if (w->described && fabsf(v[0].y - v[1].y) > 16 && fabsf(v[3].y - v[2].y) > 16) for (int k = 0; k < 4; k++) v[k].light = 0.6f;
            /* A cliff's side is no paint either: beside a rim it would be the sand of the floor below, stretched. */
            if (w->terraces && !w->edges && !w->flat && !only && (w->walk[gy * w->nodes_w + gx] || w->cover[gy * w->nodes_w + gx]) && w->over[gy * w->nodes_w + gx] != kM3dFoliage && (fabsf(v[0].y - v[1].y) > 7 || fabsf(v[3].y - v[2].y) > 7 || fabsf(v[0].y - v[3].y) > 12)) {
                if (w->face.n && SetAside(w, v)) continue;
                for (int k = 0; k < 4; k++) v[k].light = 0.6f;
            }
            for (int k = 0; !only && s_nets && k < 4; k++) s_net[gy * w->nodes_w + gx][k] = v[k].y;
            if (!Bared(m, texture, v) && M3dSide(w, gx, gy, v)) continue;
            if (Wrapped(w, m, texture, all ? w->high : height, v)) continue;
            LevelQuad(w, m, v, &strip);
        }
}

static int Lifted(const M3dWorld *w, int x, int y) { return w->described && w->meant[(y / kM3dNode) * w->nodes_w + x / kM3dNode] & 4; }

/* Behind the wall that ends the map here the floor goes on (Apron). */
static int Aproned(const M3dWorld *w, int x) { return Lifted(w, x, w->h - 1) && w->low[(w->nodes_h - 1) * w->nodes_w + x / kM3dNode] <= 8; }

/* How many nodes inwards from the border's node (gx, gy) the ground is of one kind: as high, as covered, painted or plain. Only that much of it goes on
 * past the border. A whole wall with its windows stood there once more, mirrored. */
static int OneKind(const M3dWorld *w, int gx, int gy, int dx, int dy, int most)
{
    enum { kLeast = 4, kSame = 3 };         /* nodes; pixels */
    const int first = gy * w->nodes_w + gx, plain = w->plain[first] & kM3dPlain;
    int n = 1;
    for (; n < most; n++) {
        const int x = gx + n * dx, y = gy + n * dy, i = y * w->nodes_w + x;
        if (x < 0 || y < 0 || x >= w->nodes_w || y >= w->nodes_h || (w->plain[i] & kM3dPlain) != plain) break;
        if (w->cover[i] != w->cover[first] || fabsf(w->low[i] - w->low[first]) > kSame || (w->cover[i] && fabsf(w->high[i] - w->high[first]) > kSame)) break;
    }
    return n < kLeast ? kLeast : n;
}

/* `far` nodes past the border: the corner of the ground that is shown there, so many nodes inside it. There and back again. */
static int Mirrored(int far, int run) { const int at = far % (2 * run); return at < run ? at : 2 * run - at; }

/* Past the room's border nobody drew anything, and with depth one looks there: a black wedge, in the south a strip below water. The ground goes on
 * at the height it has at the border, its picture mirrored, and fades. BG1 goes on with it: it hides the ground's holes. */
static void Border(const M3dWorld *w, M3dModel *m, int texture, const float *height, const uint8_t *only)
{
    enum { kPast = 24 };         /* nodes */
    const int gw = w->nodes_w, a = w->west, b = w->east, top = w->north, end = w->nodes_h;
    const int x0 = w->x / kM3dNode, x1 = (w->x + w->view_w) / kM3dNode, y0 = w->y / kM3dNode, y1 = (w->y + w->view_h) / kM3dNode;
    const int west = x0 <= a, east = x1 >= b, north = y0 <= top, south = y1 >= end;
    if (w->flat || w->apart || x1 - x0 <= 2 * kPast || y1 - y0 <= 2 * kPast) return;
    M3dBeginMesh(m, texture, 0);
    for (int gy = north ? top - kPast : y0; gy < (south ? end + kPast : y1); gy++)
        for (int gx = west ? a - kPast : x0; gx < (east ? b + kPast : x1); gx++) {
            if (gy >= top && gy < end && gx >= a && gx < b) { gx = b - 1 < x1 ? b - 1 : x1; continue; }        /* the room itself */
            /* The border's node nearest to it, and how much of the ground from there inwards goes on out here. */
            const int bx = gx < a ? a : gx >= b ? b - 1 : gx, by = gy < top ? top : gy >= end ? end - 1 : gy;
            const int run_x = gx == bx ? 1 : OneKind(w, bx, by, gx < a ? 1 : -1, 0, kPast), run_y = gy == by ? 1 : OneKind(w, bx, by, 0, gy < top ? 1 : -1, kPast);
            float u[2], t[2];
            for (int k = 0; k < 2; k++) {
                u[k] = (float)((gx < a ? a + Mirrored(a - gx - k, run_x) : gx >= b ? b - Mirrored(gx + k - b, run_x) : gx + k) * kM3dNode);
                t[k] = (float)((gy < top ? top + Mirrored(top - gy - k, run_y) : gy >= end ? end - Mirrored(gy + k - end, run_y) : gy + k) * kM3dNode);
            }
            const int ix = (int)fminf(u[0], u[1]) / kM3dNode, iy = (int)fminf(t[0], t[1]) / kM3dNode;
            if (only && !only[iy * gw + ix]) continue;
            if (gy >= end && !only && Aproned(w, ix * kM3dNode)) continue;
            M3dVertex v[4];
            for (int k = 0; k < 4; k++) {
                const int right = k == 1 || k == 2, below = k >= 2, cx = gx + right, cy = gy + below;
                const int ex = cx < a ? a : cx > b ? b : cx, ey = cy < top ? top : cy > end ? end : cy;        /* the border's corner nearest to it */
                const int nx = ex < b ? ex : b - 1, ny = ey < w->nodes_h ? ey : w->nodes_h - 1;
                const float h = Corner(w, height, only, ex, ey, ny * gw + nx), far = fmaxf((float)abs(cx - ex), (float)abs(ey - cy));
                v[k] = (M3dVertex){ (float)(cx * kM3dNode), h, (float)(cy * kM3dNode) + h, u[right], t[below], 1 - far / kPast };
            }
            M3dQuad(m, v[0], v[1], v[2], v[3]);
        }
}

static int Shaded(const M3dWorld *w, int x, int y) { return (w->described ? w->shadows : w->halls) && w->meant[(y / kM3dNode) * w->nodes_w + x / kM3dNode] & 16; }

/* BG2's dot of the bare ground that belongs here. */
static int Bare(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y)
{
    const int gw = w->nodes_w, from = (y / kM3dNode) * gw + x / kM3dNode, to = from + w->beside[from];
    return M3dWorldDot(vram, tiles2, w->bg2[(to / gw >> 2) * w->cells_w + (to % gw >> 2)], to % gw * kM3dNode + (x & (kM3dNode - 1)), to / gw * kM3dNode + (y & (kM3dNode - 1)));
}

/* What nobody painted of a block: its two sides and, where the picture has none, its top, with the front's dots mirrored into the
 * depth. In a view from straight above there is nothing of it to see. */

static void BlockQuad(const M3dWorld *w, M3dModel *m, const M3dVertex v[4])
{
    for (int k = 0; k < 4; k++)
        if (v[k].u < (float)w->x || v[k].v < (float)w->y || v[k].u > (float)(w->x + w->view_w) || v[k].v > (float)(w->y + w->view_h)) return;
    M3dQuad(m, v[0], v[1], v[2], v[3]);
}

/* How many pixels of a block's front, from one of its ends inwards, show that front and nothing else: no door, no stall before it, not the roof
 * of the next house. */
static int CleanRun(const M3dWorld *w, const M3dBlock *b, int side)
{
    const int gw = w->nodes_w, first = side ? b->x1 / kM3dNode - 1 : (b->x0 + kM3dNode - 1) / kM3dNode, step = side ? -1 : 1;
    int n = 0;
    for (int x = first; x >= 0 && x < gw && x * kM3dNode >= b->x0 && (x + 1) * kM3dNode <= b->x1; x += step, n++)
        for (int row = b->foot - (int)b->height + 2; row < b->foot && row < w->h; row += kM3dNode) {
            const int i = row / kM3dNode * gw + x;
            const float h = w->cover[i] ? w->high[i] : w->low[i];
            if (row >= 0 && fabsf(h - b->base - (float)(b->foot - row)) > 6) return n * kM3dNode;
            if (w->tinted[i] && n) return n * kM3dNode;       /* a drain hole, a flower pot */
        }
    return n * kM3dNode;
}

enum { kLeastRun = 12 };

static void FindTints(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    for (int i = 0; i < w->nodes_w * w->nodes_h; i++) {
        const int x = i % w->nodes_w, y = i / w->nodes_w, cell = (y >> 2) * w->cells_w + (x >> 2);
        int strong = 0;
        for (int k = 0; k < 16; k++) {
            const int px = (x & 3) * 4 + (k & 3), py = (y & 3) * 4 + (k >> 2);
            int dot = M3dWorldDot(vram, tiles1, w->bg1[cell], px, py);
            if (!dot) dot = M3dWorldDot(vram, tiles2, w->bg2[cell], px, py);
            const int c = cgram[dot], r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31, most = r > g ? (r > b ? r : b) : g > b ? g : b, least = r < g ? (r < b ? r : b) : g < b ? g : b;
            strong += most >= 5 && 2 * (most - least) >= most;
        }
        w->tinted[i] = strong >= 4;
    }
}

/* The best front of the room, for the houses whose own is hidden. */
static void FindFront(M3dWorld *w)
{
    M3dBlock b;
    int best = 0;
    for (int next = 0; M3dShapeBlock(w->room, &next, &b);)
        for (int side = 0; side < 2; side++) {
            const int run = CleanRun(w, &b, side);
            if (run < kLeastRun || run <= best || b.height > kFaceTall || b.foot > w->h) continue;
            best = run, w->face.n = run / kM3dNode < 64 ? run / kM3dNode : 64, w->face.tall = (int)b.height;
            w->face.x = side ? b.x1 / kM3dNode - w->face.n : (b.x0 + kM3dNode - 1) / kM3dNode;
            for (int k = 0; k < w->face.n; k++) w->face.foot[k] = (int16_t)b.foot;
        }
}

/* A block's side: the front's own stone, mirrored into the depth. Where too little of that front is to be seen, another house's. */
static void BlockSide(const M3dWorld *w, M3dModel *m, const M3dBlock *b, int side, int own)
{
    const float front = (float)b->foot + b->base, step = 8, x = (float)(side ? b->x1 : b->x0), inward = side ? -1 : 1;
    const float from = side ? (float)(b->x1 / kM3dNode * kM3dNode) : (float)((b->x0 + kM3dNode - 1) / kM3dNode * kM3dNode);
    if (x <= 0 || x >= (float)w->w) return;
    for (float t = 0; t < b->deep; t += step) {
        const float t1 = fminf(t + step, b->deep), h0 = b->height + (b->ridge - b->base - b->height) * t / b->deep, h1 = b->height + (b->ridge - b->base - b->height) * t1 / b->deep;
        const float u0 = own ? from + inward * (0.5f + Fold(t, (float)own - 1)) : t, u1 = own ? from + inward * (0.5f + Fold(t1, (float)own - 1)) : t1;
        for (float e = 0; e < 1; e += 0.125f) {
            const float e1 = e + 0.125f, foot = own ? (float)b->foot : kFaceTall, most = b->height;
            const M3dVertex v[4] = {
                { x, b->base + h0 * e1, front - t, u0, foot - fminf(h0, most) * e1, kSide }, { x, b->base + h1 * e1, front - t1, u1, foot - fminf(h1, most) * e1, kSide },
                { x, b->base + h1 * e, front - t1, u1, foot - fminf(h1, most) * e, kSide }, { x, b->base + h0 * e, front - t, u0, foot - fminf(h0, most) * e, kSide } };
            if (own) BlockQuad(w, m, v);
            else M3dQuad(m, v[0], v[1], v[2], v[3]);
        }
    }
}

/* Whether a house takes its stone from the best front of the room, having too little of its own to show. */
static int Lends(const M3dWorld *w, const M3dBlock *b, int run)
{
    return w->face.n && run < kLeastRun && b->height <= kFaceTall && b->x1 - b->x0 >= kLeastRun - 4 && b->height <= (float)w->face.tall + 12;
}

static void Blocks3d(const M3dWorld *w, M3dModel *m, int texture)
{
    M3dBlock b;
    M3dBeginMesh(m, texture, 0);
    for (int next = 0; !w->flat && M3dShapeBlock(w->room, &next, &b);) {
        const float front = (float)b.foot + b.base, wide = (float)(b.x1 - b.x0), step = 8;
        for (int side = 0; side < 2; side++) {
            const int run = CleanRun(w, &b, side), lends = Lends(w, &b, run);
            if (!lends) BlockSide(w, m, &b, side, run >= kM3dNode ? run : b.x1 - b.x0);
        }
        for (float t = 0; b.lid && t < b.deep; t += step)
            for (float x = 0; x < wide; x += step) {
                const float t1 = fminf(t + step, b.deep), x1 = fminf(x + step, wide), y = b.base + b.height - 0.25f, top = (float)b.foot - b.height;
                const float v0 = top + 0.5f + Fold(t, b.height - 1), v1 = top + 0.5f + Fold(t1, b.height - 1);
                BlockQuad(w, m, (M3dVertex[4]){ { (float)b.x0 + x, y, front - t1, (float)b.x0 + x, v1, 1 }, { (float)b.x0 + x1, y, front - t1, (float)b.x0 + x1, v1, 1 },
                                                { (float)b.x0 + x1, y, front - t, (float)b.x0 + x1, v0, 1 }, { (float)b.x0 + x, y, front - t, (float)b.x0 + x, v0, 1 } });
            }
    }
    if (w->flat || !w->face.n) return;
    M3dBeginMesh(m, 4, 0);
    for (int next = 0; M3dShapeBlock(w->room, &next, &b);) {
        for (int side = 0; side < 2; side++) if (Lends(w, &b, CleanRun(w, &b, side))) BlockSide(w, m, &b, side, 0);
        /* What another house hides of the front was never painted: right behind the painted part there is a front without a hole. */
        if (!Lends(w, &b, 0)) continue;
        const float beyond = b.x0 ? 0 : 64;       /* over the map's edge the house goes on */
        for (float x = (float)b.x0 - beyond; x < (float)b.x1; x += 16) {
            const float x1 = fminf(x + 16, (float)b.x1), z = (float)b.foot + b.base - 0.5f;
            for (float e = 0; e < b.height; e += 16) {
                const float e1 = fminf(e + 16, b.height), u = fmodf(x + 64, 64), u1 = u + x1 - x;
                M3dQuad(m, (M3dVertex){ x, b.base + e1, z, u, kFaceTall - e1, 0.9f }, (M3dVertex){ x1, b.base + e1, z, u1, kFaceTall - e1, 0.9f },
                        (M3dVertex){ x1, b.base + e, z, u1, kFaceTall - e, 0.9f }, (M3dVertex){ x, b.base + e, z, u, kFaceTall - e, 0.9f });
            }
        }
    }
}

/* Behind a wall at the map's southern end the floor goes on for a while: its last row again. */
static void Apron(const M3dWorld *w, M3dModel *m, int texture)
{
    if (w->flat || w->y + w->view_h < w->h) return;
    M3dBeginMesh(m, texture, 0);
    for (int x = w->x; x < w->x + w->view_w; x += 16) {
        const float h = w->low[(w->nodes_h - 1) * w->nodes_w + x / kM3dNode], x0 = (float)x, x1 = x0 + 16, v0 = (float)w->h - 16, v1 = (float)w->h;
        if (!Aproned(w, x)) continue;
        for (int k = 0; k < 4; k++) {
            const float z0 = (float)(w->h + 16 * k) + h, z1 = z0 + 16;
            M3dQuad(m, (M3dVertex){ x0, h, z0, x0, v0, 1 }, (M3dVertex){ x1, h, z0, x1, v0, 1 }, (M3dVertex){ x1, h, z1, x1, v1, 1 }, (M3dVertex){ x0, h, z1, x0, v1, 1 });
        }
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

/* A line of a layer: per dot its CGRAM index, and 0x80 where its tile has priority; 0 outside the room. */
static void Line(const M3dWorld *w, const uint16_t *map, const uint16_t *vram, uint32_t tiles, int x0, int y, int n, uint8_t *out)
{
    memset(out, 0, (size_t)n);
    if (y < 0 || y >= w->h) return;
    for (int x = x0 < 0 ? 0 : x0; x < x0 + n && x < w->w;) {
        const uint16_t word = map[(y >> 4) * w->cells_w + (x >> 4)];
        const int row = word & 0x8000 ? 15 - (y & 15) : y & 15, end = (x | 15) + 1;
        const uint8_t base = (uint8_t)((word >> 10 & 7) * 16 | (word & kPriority ? 0x80 : 0));
        for (; x < end && x < x0 + n && x < w->w;) {
            const int in = word & 0x4000 ? 15 - (x & 15) : x & 15;      /* one 8x8 tile's worth */
            const uint32_t a = tiles + ((word + (uint32_t)(row >> 3) * 16 + (uint32_t)(in >> 3)) & 0x3FF) * 16 + (uint32_t)(row & 7);
            const uint32_t lo = vram[a & 0x7FFF], hi = vram[(a + 8) & 0x7FFF];
            const int stop = (x | 7) + 1;
            for (; x < stop && x < x0 + n && x < w->w; x++) {
                const int bit = word & 0x4000 ? x & 7 : 7 - (x & 7);
                const uint32_t dot = (lo >> bit & 1) | (lo >> (bit + 8) & 1) << 1 | (hi >> bit & 1) << 2 | (hi >> (bit + 8) & 1) << 3;
                if (dot) out[x - x0] = (uint8_t)(base | dot);
            }
        }
    }
}

/* A layer's line where the room shifts it by itself: its map goes round, as wide as the room. */
static void ShiftedLine(const M3dWorld *w, const uint16_t *map, const uint16_t *vram, uint32_t tiles, int shift, int y, uint8_t *out)
{
    memset(out, 0, (size_t)w->view_w);
    for (int x = 0, n; x < w->view_w; x += n) {
        const int from = ((w->x + x + shift) % w->w + w->w) % w->w;
        n = w->w - from < w->view_w - x ? w->w - from : w->view_w - x;
        Line(w, map, vram, tiles, from, y, n, out + x);
    }
}

/* What was painted, and from what. Most of a room looks the same as in the frame before: a cell is painted again only when it is seen, and when a tile the room
 * uses, a colour or something else it depends on has changed since. */
typedef struct Cause {
    int room, x, y, view_w, view_h, shift_x, shift_y, veil, view, flat, shadows, smoke, bands, planes;
    unsigned measured;
    uint32_t tiles1, tiles2;
    struct { int y, shift[2]; } band[kM3dMaxBands];
    uint16_t cgram[128];
    uint8_t brightness[32], cgadsub, sub;
} Cause;
static struct {
    Cause cause;
    uint16_t vram[0x8000], *map;     /* the graphics and both maps as they were */
    uint8_t used[0x800];             /* the room shows this graphic */
    uint32_t now, *cell;             /* counts the changes; per cell of the room the one it was painted with */
    uint8_t *seen, *need;            /* per cell: one sees it now; it is painted now */
    size_t cells;
    int whole;                       /* this frame all of the window is painted already */
} s_paint;

/* Whether anything the paint depends on is other than in the frame before. The rest of VRAM belongs to the characters, who change with every step. */
static int Repaint(const M3dWorld *w, int planes, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    const size_t cells = (size_t)w->cells_w * (size_t)w->cells_h, map = cells * sizeof *w->bg1;
    if (cells > s_paint.cells) {
        free(s_paint.cell), free(s_paint.seen), free(s_paint.need), free(s_paint.map);
        s_paint.cell = calloc(cells, sizeof *s_paint.cell), s_paint.seen = malloc(cells), s_paint.need = malloc(cells), s_paint.map = calloc(cells * 2, sizeof *s_paint.map);
        s_paint.cells = s_paint.cell && s_paint.seen && s_paint.need && s_paint.map ? cells : 0, s_paint.cause.room = -1;
        if (!s_paint.cells) return -1;
    }
    static Cause now;
    memset(&now, 0, sizeof now);
    now.room = w->room, now.x = w->x, now.y = w->y, now.view_w = w->view_w, now.view_h = w->view_h, now.shift_x = w->shift_x, now.shift_y = w->shift_y, now.veil = w->veil;
    now.view = w->view, now.flat = w->flat, now.shadows = w->shadows, now.smoke = w->smoke, now.bands = w->bands, now.planes = planes, now.measured = w->measured, now.tiles1 = tiles1, now.tiles2 = tiles2;
    for (int i = 0; i < w->bands; i++) now.band[i].y = w->band[i].y, memcpy(now.band[i].shift, w->band[i].shift, sizeof now.band[i].shift);
    memcpy(now.cgram, c->cgram, sizeof now.cgram), memcpy(now.brightness, c->brightness, sizeof now.brightness), now.cgadsub = c->cgadsub, now.sub = c->sub;
    int news = memcmp(&now, &s_paint.cause, sizeof now) != 0;
    if (now.measured != s_paint.cause.measured || now.room != s_paint.cause.room || memcmp(s_paint.map, w->bg1, map) || memcmp(s_paint.map + cells, w->bg2, map)) {
        news = 1;
        memcpy(s_paint.map, w->bg1, map), memcpy(s_paint.map + cells, w->bg2, map), memset(s_paint.used, 0, sizeof s_paint.used);
        for (size_t i = 0; i < cells; i++)
            for (uint32_t t = 0; t < 4; t++) {
                const uint32_t part = (t & 1) + (t >> 1) * 16;
                s_paint.used[(tiles1 / 16 + ((w->bg1[i] + part) & 0x3FF)) & 0x7FF] = s_paint.used[(tiles2 / 16 + ((w->bg2[i] + part) & 0x3FF)) & 0x7FF] = 1;
            }
    }
    for (int t = 0; t < 0x800; t++) if (s_paint.used[t] && memcmp(s_paint.vram + t * 16, vram + t * 16, 32)) memcpy(s_paint.vram + t * 16, vram + t * 16, 32), news = 1;
    s_paint.cause = now;
    if (news) s_paint.now++;
    return news;
}

typedef struct Painting { const M3dWorld *w; M3dModel *m; const uint16_t *vram; uint32_t tiles1, tiles2; const M3dColours *c; } Painting;

/* Behind a statue nobody painted the ground: what is painted beside it goes on there. 0: nothing near, or no known thing stands here. */
static int Beside(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int row)
{
    const int cx = x >> 4, cy = row >> 4, cell = cy * w->cells_w + cx;
    if (x < 0 || row < 0 || cx >= w->cells_w || cy >= w->cells_h || !w->tile1[cell] || w->tile1[cell]->stands != kStands) return 0;
    for (int k = 2; k < 8; k++) {
        const int at = cx + (k & 1 ? k / 2 : -k / 2);
        const int dot = at < 0 || at >= w->cells_w ? 0 : M3dWorldDot(vram, tiles2, w->bg2[cy * w->cells_w + at], x & 15, row & 15) & 0x7F;
        if (dot) return dot;
    }
    return 0;
}

/* The ground below an awning: what BG2 paints there, or where it paints nothing the paving some cells further on. */
static int BelowRoof(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y)
{
    static const signed char kWay[8][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 }, { -2, 0 }, { 2, 0 }, { 0, -2 }, { 0, 2 } };
    for (int k = 0; k < 8; k++) {
        const int cx = (x >> 4) + kWay[k][0], cy = (y >> 4) + kWay[k][1];
        if (cx < 0 || cy < 0 || cx >= w->cells_w || cy >= w->cells_h || !w->walk[(cy * 4 + 1) * w->nodes_w + cx * 4 + 1]) continue;
        const int dot = M3dWorldDot(vram, tiles2, w->bg2[cy * w->cells_w + cx], x & 15, y & 15) & 0x7F;
        if (dot) return dot;
    }
    return 0;
}

/* Beneath the wall of a hall that is painted on BG1, BG2 is empty: where the lifted wall slides off it, the floor it stands on goes on. 0: none near. */
static int FloorBelow(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y)
{
    static const signed char kWay[3][2] = { { 0, -1 }, { -1, 0 }, { 1, 0 } };
    const int node = y / kM3dNode * w->nodes_w + x / kM3dNode;
    if (w->high[node] < w->low[node] + 10) return 0;
    for (int k = 0; k < 9; k++) {
        const int cx = (x >> 4) + kWay[k % 3][0] * (k / 3 + 1), cy = (y >> 4) + kWay[k % 3][1] * (k / 3 + 1), at = (cy * 4 + 1) * w->nodes_w + cx * 4 + 1;
        if (cx < 0 || cy < 0 || cx >= w->cells_w || cy >= w->cells_h || !w->walk[at] || w->cover[at] || fabsf(w->low[at] - w->low[node]) > 4) continue;
        const int dot = M3dWorldDot(vram, tiles2, w->bg2[cy * w->cells_w + cx], x & 15, y & 15) & 0x7F;
        if (dot) return dot;
    }
    return 0;
}

/* In a room of exact pieces: hidden ground at a deep shaft. Its sides that face away from us were never drawn, and the floor beside it would run down them. */
static int OverShaft(const M3dWorld *w, int x, int y, int hidden)
{
    enum { kDeep = 24 };
    const int gx = x / kM3dNode, gy = y / kM3dNode, i = gy * w->nodes_w + gx;
    const float own = w->low[i];
    if (gy && w->low[i - w->nodes_w] < own - kDeep) return 1;       /* its southern rim */
    return hidden && (own < -kDeep || (gx && w->low[i - 1] < own - kDeep) || (gx + 1 < w->nodes_w && w->low[i + 1] < own - kDeep));
}

/* A few dots at the foot of a wall that neither layer paints: black specks in the game, holes in 3D. The nearest dot of a layer that has some on both sides. */
static int Speck(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int x, int y)
{
    enum { kFar = 10 };
    int best = 0, near = kFar;
    for (int k = 0; k < 2; k++) {
        int far[2] = { kFar, kFar }, dot[2] = { 0, 0 };
        for (int s = 0; s < 2; s++)
            for (int d = 1; d < kFar && !dot[s]; d++) {
                const int px = x + (k ? 0 : s ? d : -d), py = y + (k ? s ? d : -d : 0), cell = (py >> 4) * w->cells_w + (px >> 4);
                if (px < 0 || py < 0 || px >= w->w || py >= w->h) break;
                dot[s] = M3dWorldDot(vram, tiles2, w->bg2[cell], px & 15, py & 15) & 0x7F;
                if (!dot[s]) dot[s] = M3dWorldDot(vram, tiles1, w->bg1[cell], px & 15, py & 15) & 0x7F;
                far[s] = d;
            }
        if (!dot[0] || !dot[1]) continue;
        for (int s = 0; s < 2; s++) if (far[s] < near) near = far[s], best = dot[s];
    }
    return best;
}

/* BG1 has the palette here that the beam has on BG2 further down. */
static int BeamsOwn(const M3dWorld *w, int x, int y)
{
    const int cell = (y >> 4) * w->cells_w + (x >> 4);
    while (y + 1 < w->h && M3dWorldMark(w, (float)x, (float)(y + 1), kM3dBeam)) y++;
    return (w->bg1[cell] >> 10 & 7) == (w->bg2[(y >> 4) * w->cells_w + (x >> 4)] >> 10 & 7);
}

enum { kAbyss = 100 };       /* ground this deep in a room of exact pieces is the dark below its bridges: nothing is painted down there */
static void Paint(int band, int bands, void *data)
{
    const Painting *p = data;
    const M3dWorld *w = p->w;
    M3dModel *m = p->m;
    const uint16_t *vram = p->vram;
    const uint32_t tiles1 = p->tiles1, tiles2 = p->tiles2;
    const M3dColours *c = p->c;
    uint32_t colour[128];
    const uint8_t *b = c->brightness;
#define ARGB(v) (0xFF000000u | (uint32_t)b[(v) & 31] << 16 | (uint32_t)b[(v) >> 5 & 31] << 8 | b[(v) >> 10 & 31])
    for (int i = 0; i < 128; i++) colour[i] = ARGB(c->cgram[i]);
    const int math = c->cgadsub & 3, planes = m->texture[5].w > 1;
    /* Someone under a window's light or a polished floor is seen through it. */
    const int through1 = (c->cgadsub & 1) && (c->sub & 0x10), through2 = M3dGlows(c, 0x10);
    const int rows = w->view_h >> 4, first = (w->y >> 4) * w->cells_w;
    for (int y = rows * band / bands * 16; y < rows * (band + 1) / bands * 16; y++) {
        uint8_t line1[kMaxSide * 16], line2[kMaxSide * 16];
        const int ry = y + w->y;
        const uint8_t *need = s_paint.need + first + (y >> 4) * w->cells_w;
        int from = w->x >> 4, to = (w->x + w->view_w) >> 4;
        while (from < to && !need[from]) from++;
        while (to > from && !need[to - 1]) to--;
        if (from == to) { y |= 15; continue; }
        const int x0 = from * 16 - w->x, x1 = to * 16 - w->x;
        int band = w->bands - 1;
        while (band >= 0 && ry < w->band[band].y) band--;
        if (band >= 0 && w->band[band].shift[0]) ShiftedLine(w, w->bg1, vram, tiles1, w->band[band].shift[0], ry, line1);
        else Line(w, w->bg1, vram, tiles1, w->x + w->shift_x + x0, ry + w->shift_y, x1 - x0, line1 + x0);
        if (band >= 0 && w->band[band].shift[1]) ShiftedLine(w, w->bg2, vram, tiles2, w->band[band].shift[1], ry, line2);
        else Line(w, w->bg2, vram, tiles2, w->x + x0, ry, x1 - x0, line2 + x0);
        for (int x = x0; x < x1; x++) {
            if (!(x & 15) && !need[(x + w->x) >> 4]) { x += 15; continue; }
            const int rx = x + w->x;
            int one = w->veil || (w->shade && !w->flat && w->shadows && ((line1[x] & 0x7F) == w->shade || (M3dWorldShade(w, line1[x] & 0x7F) && M3dWorldAt(w, w->high, (float)rx, (float)ry) < 1))) ? 0 : line1[x] & 0x7F;
            int two = line2[x] & 0x7F;
            /* A lifting beam stands free (soe_maps3d_beam.c); the wall it is painted over is whole. Its upper end may be on BG1, over nothing. */
            const int beam = !w->flat && M3dWorldMark(w, (float)rx, (float)ry, kM3dBeam);
            if (beam && !two) { if (ry < w->h - 1 && BeamsOwn(w, rx, ry)) one = 0; }
            else if (beam) two = 0;
            const int abyss = planes && !w->flat && w->low[ry / kM3dNode * w->nodes_w + rx / kM3dNode] < -kAbyss;
            if (planes && !one && !two && !w->flat && !abyss) two = Speck(w, vram, tiles1, tiles2, rx, ry);
            if (one && !w->flat && one == w->backing[(ry >> 4) * w->cells_w + (rx >> 4)]) one = 0;
            const int over = one && (!two || line1[x] >= 0x80 || line2[x] < 0x80);
            const size_t o = (size_t)y * (size_t)w->view_w + (size_t)x;
            uint32_t ground = colour[two];
            uint32_t cover = colour[one];
            const int roof1 = line1[x] >= 0x80 && !through1 ? kM3dIsRoof : kM3dIsGround, roof2 = line2[x] >= 0x80 && !through2 ? kM3dIsRoof : kM3dIsGround;
            if (math && one && two) {
                if (over) { const uint16_t v = M3dThrough(c, 1, c->cgram[one], c->cgram[two], 2); cover = ARGB(v); }
                else { const uint16_t v = M3dThrough(c, 2, c->cgram[two], c->cgram[one], 1); ground = ARGB(v); }
            }
            /* What the cover hides was often never painted: where the lifted cover slides off it, a dark copy of the cover
             * instead of a black hole. */
            if (over && !w->flat) { const int floor = M3dHiddenDot(w, vram, tiles2, rx, ry); if (floor) two = floor, ground = colour[two]; }
            if (over && !two && !w->flat && !w->terraces) two = Beside(w, vram, tiles2, rx, ry), ground = colour[two];
            if (over && !two && !w->flat && w->halls && rx >= 0 && ry >= 0 && rx < w->w && ry < w->h) two = FloorBelow(w, vram, tiles2, rx, ry), ground = colour[two];
            if (over && !(ground & 0xF0F0F0)) ground = 0xFF000000u | (colour[one] >> 2 & 0x3F3F3F);
            if (!w->flat && w->huts && w->hutted[(ry >> 4) * w->cells_w + (rx >> 4)]) {
                /* Paint of a hut: the body has it. */
                const int cell = (ry >> 4) * w->cells_w + (rx >> 4), mine = w->hutted[cell], from = w->hut_bare[cell];
                if (mine & 2 || !two) ground = colour[M3dWorldDot(vram, tiles2, w->bg2[from], from % w->cells_w * 16 + (rx & 15), from / w->cells_w * 16 + (ry & 15))];
                else ground = colour[two];
                m->texture[0].argb[o] = w->view ? Tinted(w, w->ground, w->low, rx, ry, ground) : ground;
                m->texture[3].argb[o] = 0;
                m->texture[1].argb[o] = mine & 1 || !over ? 0 : M3dAs(w->view ? Tinted(w, w->over, w->high, rx, ry, cover) : cover, roof1);
                continue;
            }
            /* What stands on its own (soe_maps3d_props.c) goes to a sheet of its own. */
            m->texture[3].argb[o] = 0;
            if (planes) m->texture[5].argb[o] = 0;
            int fill = -1;
            if (M3dPropsColumn(w, vram, tiles2, rx, ry, over != 0, &fill)) {
                m->texture[3].argb[o] = M3dAs(over ? cover : ground, kM3dIsThing);
                m->texture[0].argb[o] = M3dAs(colour[fill], roof2), m->texture[1].argb[o] = 0;
                continue;
            }
            const int cell = (ry >> 4) * w->cells_w + (rx >> 4);
            if (M3dHedgeAt(cell)) {
                m->texture[3].argb[o] = M3dHedgeDot(w, vram, tiles1, tiles2, cell, rx, ry, over != 0, &fill) ? M3dAs(over ? cover : ground, kM3dIsThing) : 0;
                m->texture[0].argb[o] = M3dAs(colour[fill], roof2), m->texture[1].argb[o] = 0;
                if (over && M3dHedgeBelow(cell)) m->texture[3].argb[o] = M3dAs(two ? colour[two] : colour[fill], kM3dIsThing), m->texture[1].argb[o] = M3dAs(cover, roof1);
                continue;
            }
            if (M3dTreeDot(w, vram, tiles2, rx, ry, one, two, &fill)) {
                m->texture[3].argb[o] = M3dAs(over ? cover : ground, kM3dIsThing);
                m->texture[0].argb[o] = M3dAs(colour[fill], kM3dIsThing), m->texture[1].argb[o] = 0;
                continue;
            }
            const int block = M3dBlockDot(w, vram, tiles1, tiles2, rx, ry, one, two, &fill);
            if (block) {
                const uint32_t seen = over ? cover : ground;
                m->texture[3].argb[o] = block == 1 ? M3dAs(seen, kM3dIsThing) : 0;
                m->texture[0].argb[o] = M3dAs(block == 1 ? colour[fill] : seen, kM3dIsThing), m->texture[1].argb[o] = 0;
                continue;
            }
            const int prop = M3dPropsDot(cell, rx, ry, &fill);
            if (prop == kM3dPropShadow && over) { m->texture[0].argb[o] = M3dAs(cover, kM3dIsGround), m->texture[1].argb[o] = 0; continue; }
            if (prop && prop != kM3dPropShadow && M3dPropsBare(cell)) {
                const uint32_t bare = colour[M3dWorldDot(vram, tiles2, w->bg2[cell + 1], rx, ry)];
                m->texture[3].argb[o] = M3dAs(over ? cover : ground, kM3dIsThing);
                m->texture[0].argb[o] = M3dAs(bare, roof2), m->texture[1].argb[o] = 0;
                continue;
            }
            if (prop == 1 && over) {
                m->texture[3].argb[o] = M3dAs(cover, kM3dIsThing);
                m->texture[0].argb[o] = M3dAs(two ? ground : 0xFF000000u, roof2);
                m->texture[1].argb[o] = fill < 0 ? 0 : M3dAs(colour[M3dWorldDot(vram, tiles1, w->bg1[cell], fill & 15, fill >> 4)], roof1);
                continue;
            }
            if (prop == 2 && (!over || w->apart)) {
                m->texture[3].argb[o] = M3dAs(ground, kM3dIsThing);
                ground = colour[M3dWorldDot(vram, tiles2, w->bg2[cell], fill & 15, fill >> 4)];
            }
            if (over && !two && w->halls && !w->flat && w->moving[cell]) ground = cover;      /* round a torch's flame BG2 is empty, the floor is on BG1 */
            if (over && w->smoke) { const int bare = M3dPitDot(w, cell, rx, ry, one); if (bare != one) cover = colour[bare]; }
            /* The artist hid things under the leaves that hang over the room: halves of bushes, bare edges. With depth one looks a little
             * under the leaves, and finds more leaves. */
            if (over && !w->flat && !w->apart && w->tile1[cell] && w->tile1[cell]->stands == kHangs && w->roofed[cell]) { if (!two && (two = BelowRoof(w, vram, tiles2, rx, ry))) ground = colour[two]; }
            else if (over && !w->flat && !w->apart && w->tile1[cell] && w->tile1[cell]->stands == kHangs) ground = 0xFF000000u | (cover >> 1 & 0x7F7F7F) + (cover >> 2 & 0x3F3F3F);
            /* Under the rim of a pit the picture has bones nobody was meant to see. */
            if (over && w->pits == 2 && !w->flat && w->pit[ry / kM3dNode * w->nodes_w + rx / kM3dNode]) ground = 0xFF000000u | (ground >> 3 & 0x1F1F1F);
            /* A wall that is a plane: all its paint goes there, also what a statue before it hides. */
            const int plane = planes && M3dPlaneDot(w, rx, ry), card = (over || plane) && M3dPanelDot(w, rx, ry, over), lifted = planes ? plane : Lifted(w, rx, ry);
            if (planes) {
                const uint32_t paint = over && !card ? M3dAs(cover, roof1) : two ? M3dAs(ground, roof2) : 0;
                m->texture[5].argb[o] = plane ? paint : 0;
            }
            if (lifted && !over) cover = ground;
            if (lifted || Shaded(w, rx, ry)) ground = !lifted && w->meant[ry / kM3dNode * w->nodes_w + rx / kM3dNode] & 32 ? colour[w->black] : colour[Bare(w, vram, tiles2, rx, ry)];
            else if (over && w->halls && !w->flat && w->plain[ry / kM3dNode * w->nodes_w + rx / kM3dNode] & kM3dBlackNode) ground = colour[one];      /* black that BG1 has is black below it too */
            if (abyss && (over || lifted)) ground = 0xFF000000u;
            else if (planes && !w->flat && OverShaft(w, rx, ry, over || lifted)) ground = 0xFF0C0C0Cu;
            m->texture[0].argb[o] = M3dAs(w->view ? Tinted(w, w->ground, w->low, rx, ry, ground) : ground, lifted ? kM3dIsGround : roof2);
            /* The black round a floor lies on the ground and hides nobody: as a roof it would cut people off a little above their feet. */
            const int node = (ry / kM3dNode) * w->nodes_w + rx / kM3dNode, black = over && !(cover & 0xF0F0F0) && w->high[node] < w->low[node] + 4;
            if (planes ? card : (over || lifted) && M3dPanelDot(w, rx, ry, over)) {
                m->texture[3].argb[o] = M3dAs(w->view ? Tinted(w, w->over, w->high, rx, ry, cover) : cover, kM3dIsThing);
                const int under = over && !plane && !w->flat ? M3dPanelUnder(w, rx, ry, vram, tiles1) : 0;
                m->texture[1].argb[o] = under ? M3dAs(colour[under], roof1) : 0;
                continue;
            }
            if (plane) { m->texture[1].argb[o] = 0; continue; }
            m->texture[1].argb[o] = !over && !lifted ? 0 : M3dAs(w->view && !w->apart ? Tinted(w, w->over, w->high, rx, ry, cover) : cover, black ? kM3dIsGround : over ? roof1 : roof2);
        }
    }
#undef ARGB
}

/* Those of the seen cells that are not up to date. */
static void PaintSeen(M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    int any = 0;
    for (int y = w->y >> 4; y < (w->y + w->view_h) >> 4; y++)
        for (int x = w->x >> 4, i = y * w->cells_w + x; x < (w->x + w->view_w) >> 4; x++, i++) {
            s_paint.need[i] = s_paint.seen[i] && s_paint.cell[i] != s_paint.now;
            if (s_paint.need[i]) s_paint.cell[i] = s_paint.now, any = 1;
        }
    Painting p = { w, m, vram, tiles1, tiles2, c };
    if (any) M3dParallel(Paint, &p);
    if (w->water && w->view != kM3dShape) M3dWaterPaint(w, m, vram, tiles1, tiles2, c, s_paint.seen);
}

/* The one drawing all huts are painted with, put together from the room's tiles. They never move: only the colours are new each frame. */
static void PaintHut(const M3dWorld *w, M3dTexture *t, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    static uint8_t dots[kM3dHutSize * kM3dHutSize];
    static unsigned read;
    if (read != w->measured)
        for (int i = 0; i < kM3dHutSize * kM3dHutSize; i++) {
            const int x = i % kM3dHutSize, y = i / kM3dHutSize, part = (y >> 4) * kM3dHutCells + (x >> 4), layer = w->hut_layer[part];
            dots[i] = (uint8_t)(layer ? M3dWorldDot(vram, layer == 2 ? tiles2 : tiles1, w->hut_word[part], x, y) : 0);
        }
    read = w->measured;
    const uint8_t *b = c->brightness;
    const uint32_t wall = 0xFF000000u | M3dSurfaceColour(kM3dWall);
    uint32_t colour[128] = { 0 };
    for (int i = 1; i < 128; i++) {
        const uint16_t v = c->cgram[i];
        const int bright = (v & 31) + (v >> 5 & 31) + (v >> 10 & 31) > 30;
        colour[i] = w->view == kM3dShape ? (bright ? wall : 0xFF000000u | (wall >> 1 & 0x7F7F7F))
            : 0xFF000000u | (uint32_t)b[v & 31] << 16 | (uint32_t)b[v >> 5 & 31] << 8 | b[v >> 10 & 31];
    }
    for (int y = 0; y < kM3dHutSize; y++) {
        uint32_t *row = t->argb + y * t->w;
        for (int x = 0; x < kM3dHutSize; x++) row[x] = M3dAs(colour[dots[y * kM3dHutSize + x]], kM3dIsThing);
        for (int x = kM3dHutSize; x < kM3dHutTexture; x++) row[x] = M3dAs(0xFF060404u, kM3dIsThing);
    }
}

int M3dWorldModel(M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c,
                  int x0, int y0, int x1, int y1)
{
    /* A window that moves in big steps and keeps its size: the shape is built anew only when it has moved. */
    const int wide = (x1 - x0 + 2 * kWindow - 1) & -kWindow, tall = (y1 - y0 + 2 * kWindow - 1) & -kWindow;
    x0 &= -kWindow, y0 &= -kWindow, x1 = x0 + wide, y1 = y0 + tall;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > w->w) x1 = w->w;
    if (y1 > w->h) y1 = w->h;
    if (x1 <= x0 || y1 <= y0) return 0;
    w->x = x0, w->y = y0, w->view_w = x1 - x0, w->view_h = y1 - y0;
    const int planes = M3dPanelsPlane() ? w->view_w : 1;
    if (m->textures != 7 || m->texture[5].w != planes || m->texture[4].w != w->h + kFaceTall || m->texture[0].w != w->view_w || m->texture[0].h != w->view_h) {
        M3dFreeModel(m);
        M3dAddTexture(m, x0, y0, w->view_w, w->view_h);
        M3dAddTexture(m, x0, y0, w->view_w, w->view_h);
        M3dAddTexture(m, 0, 0, kM3dHutTexture, kM3dHutSize);
        M3dAddTexture(m, x0, y0, w->view_w, w->view_h);
        M3dAddTexture(m, 0, 0, w->h + kFaceTall, kFaceTall);
        M3dAddTexture(m, x0, y0, planes, planes > 1 ? w->view_h : 1);
        M3dSideTexture(m);
        if (m->failed) { M3dFreeModel(m); return 0; }
        s_paint.cause.room = -1;
    }
    const int news = Repaint(w, planes, vram, tiles1, tiles2, c);
    if (news < 0) return 0;
    if (news) {
        PaintFace(w, &m->texture[4], vram, tiles1, tiles2, c);
        M3dSidePaint(w, m, 6, vram, tiles1, tiles2, c);
        if (w->huts) PaintHut(w, &m->texture[2], vram, tiles1, tiles2, c);
        M3dPropsLook(vram, tiles2);
    }
    m->texture[0].x = m->texture[1].x = m->texture[3].x = x0, m->texture[0].y = m->texture[1].y = m->texture[3].y = y0;
    if (planes > 1) m->texture[5].x = x0, m->texture[5].y = y0;
    s_paint.whole = 0;
    if (m->vertices && w->built == w->measured && w->built_x == x0 && w->built_y == y0 && w->built_flat == w->flat && w->built_nodes == w->nodes) return 1;
    w->built = w->measured, w->built_x = x0, w->built_y = y0, w->built_flat = w->flat, w->built_nodes = w->nodes;
    /* Some shapes ask what is painted. */
    memset(s_paint.seen, 1, s_paint.cells);
    PaintSeen(w, m, vram, tiles1, tiles2, c);
    s_paint.whole = 1;
    m->vertices = m->meshes = 0, s_side.n = 0, M3dSideBegin();
    /* The cover first: where both lie at one height the first drawn stays. */
    if (w->apart && !w->veil) Overhead(w, m, 1);
    else if (!w->veil) Sheet(w, m, 1, w->high, w->cover), Border(w, m, 1, w->high, w->cover);
    ForgetNet(w);
    Sheet(w, m, 0, w->low, NULL);
    Border(w, m, 0, w->low, NULL);
    if (w->described) Blocks3d(w, m, 1), Apron(w, m, 0);
    FaceSides(w, m, 4), M3dSideJoins(w), M3dSideEnd(m, 6);
    M3dHallGaps(w, m, 0);
    M3dHiddenFloor(w, m, 0);
    Below(w, m, 0);
    M3dPropsModel(w, m, 3), M3dHedgesModel(w, m), M3dBlocksModel(w, m), M3dTreesModel(w, m);
    if (planes > 1) M3dPanelsModel(w, m, 5, 1), M3dBacksModel(w, m, 4, kFaceTall);
    M3dPanelsModel(w, m, 3, 0);
    for (int n = 0; !w->flat && n < w->huts; n++)
        if (w->hut[n].x < x1 && w->hut[n].x + kM3dHutSize > x0 && w->hut[n].y < y1 && w->hut[n].y + kM3dHutSize > y0)
            M3dHut(m, 2, (float)w->hut[n].x, (float)w->hut[n].y, w->hut[n].ground, 0, 0, kM3dHutSize + 8);
    Seams(w, m, 0);
    return !m->failed;
}

void M3dWorldPaint(M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c)
{
    static const int kSheets[] = { 0, 1, 3, 5 };             /* those whose dots lie where the room's do */
    if (s_paint.whole || !s_paint.cells) return;
    memset(s_paint.seen, 0, s_paint.cells);
    for (int i = 0; i < 4; i++) M3dSeen(kSheets[i], s_paint.seen, w->cells_w, w->cells_h);
    PaintSeen(w, m, vram, tiles1, tiles2, c);
}
