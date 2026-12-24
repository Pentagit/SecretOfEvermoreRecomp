/*
 * 3D maps, props (docs/renderer/props.md): gourds as round bodies, flowers as upright cutouts, and where a fire smokes.
 *
 * The rooms' two sheets bend with the ground. What stands on it bent with them: a gourd at a cliff was torn askew, a flower smeared over
 * the leaves it is painted on. So their dots are taken out of the sheets, and the ground goes on below them.
 */
#include "soe_maps3d_props.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kMaxMasks = 200, kMaxFerns = 128, kMaxGourds = 64, kMaxFlowers = 2048, kMaxHearths = 24, kMaxBushes = 16, kMaxCrystals = 8, kGourd = 32, kBush = 48, kPetal = 9 /* in every palette the leaves come first */ };

/* The gourd's outline without its painted shadow, measured in the drawing: a bit per dot, the leftmost highest. */
static const uint32_t kOutline[kGourd] = {
    0x0003E000, 0x0007F000, 0x0007F000, 0x001FF000, 0x007FFE00, 0x01FFFF80, 0x07FFFFE0, 0x0FFFFFF0, 0x1FFFFFF8, 0x3FFFFFFC, 0x3FFFFFFC,
    0x7FFFFFFE, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x7FFFFFFE, 0x3FFFFFFC, 0x7FFFFFFE, 0x1FFFFFFC,
    0x3FFFFF9E, 0x7FF3EF9E, 0x71F7EF0E, 0x6003C006, 0x2003C004, 0x0003C000, 0x0001C000, 0x00018000, 0, 0 };
#define kFoot 30.0f              /* the row it stands on */
#define kBushFoot 46.0f
#define kBushDeep 18.0f          /* from its middle to its front */

/* The upper left tile of a gourd: closed; opened; both, painted together with the ground (BG2). */
static const uint32_t kGourds[4] = { 0xCCEB0F4F, 0x86EB9E91, 0x4994EFA5, 0x3EEA4DD5 };
/* A small pyramid of stone on BG1, two tiles wide, drawn in two ways: its tip in the middle of three rows of tiles, or in the upper of two.
 * The tile on the left with the tip's row in it, and how far that lies below the tile's upper edge. */
static const uint32_t kTip[2] = { 0x5100F0B2, 0x93000621 };
static const int kTipRow[2] = { -7, 1 };
enum { kMaxPyramids = 64, kPyramid = 32, kTall = 21, kBackRow = 10, kPartPyramid = 36 };     /* dots: how wide, how high, the row of its hidden northern edge */
/* What one opens and takes from, two tiles by two on BG1; all that is drawn there is the thing. A kind has one body wherever it stands, and its looks,
 * closed first, are told by the upper left tile: a look nobody named would be a piece of ground, and the ground beside it would move when it opens. */
enum { kLooks = 3 };
typedef enum Body { kRoundBody, kChestBody } Body;
static const struct { uint32_t look[kLooks]; Body body; } kVessels[] = {
    { { 0x6CB74AAE, 0x2E62FD20 }, kRoundBody },                  /* the urn with two handles, of brass, sand or clay */
    { { 0x3D9452EB, 0x7C20053A }, kRoundBody },                  /* the wide pot with a lid */
    { { 0x79048E24, 0x43D9E6F6, 0x09F815BA }, kRoundBody },      /* the metal bowl of act 4 */
    { { 0x0AB3E8DD, 0x0A085980 }, kChestBody } };
enum { kVesselKinds = sizeof kVessels / sizeof *kVessels };
/* An urn behind an altar: its lower half is hidden by the altar, whose left tile this is. */
static const uint32_t kAltar = 0x52720FB1;
/* That of a great round column of the halls, four tiles wide on BG1: a black top, a capital, two flames on the shaft (which is on BG2), a foot. The drawing is
 * put on a body of rings, each an ellipse as wide and as deep as it is drawn. A ring: the row of its middle on the drawing, half its width, half its depth. */
static const uint32_t kColumn = 0xF15E0B77;
static const float kRingOf[][3] = { { 14.5f, 24, 14.5f }, { 21.5f, 24, 14.5f }, { 30, 16, 10 }, { 140, 16, 10 }, { 141, 20, 12 }, { 146, 24, 14.5f }, { 154.5f, 24, 14.5f } };
enum { kMaxColumns = 32, kColumnMid = 32, kColumnTall = 169, kColumnRings = sizeof kRingOf / sizeof *kRingOf, kRound = 20, kFlamesFrom = 64, kFlamesTo = 128, kPastShaft = 8 };
/* The upper left tile of a big round bush, three tiles by three on BG1, also drawn mirrored. */
static const uint32_t kBushy = 0x3C7A564D;
/* That of a crystal as tall as a house, two tiles wide and four or five tall, in a palette of its own. Where BG2 has its inside too, the ground below it
 * is that of the next tile to the right. */
static const uint32_t kCrystal = 0x5DA3802E;
/* The crown of a great fern on BG2, three tiles by three: the middle one of its upper row, then the tiles of each row. */
static const uint32_t kFern = 0x88014E26, kFronds[3][6] = { { 0xA8A9E7C2, 0x88014E26, 0x21FDF2B2 }, { 0xCAFF7658, 0xE1D72FCE, 0x6A2CE012 },
    { 0x16A96E18, 0xFE8F4980, 0x58F9A207, 0x12D7B9DB, 0x7EBCB475, 0x5B5629E1 } };
/* Leaf tiles with flowers on them, all on BG2. */
static const uint32_t kFlowers[5] = { 0x8066C6EF, 0xAFEE4285, 0x92215D98, 0x241F0254, 0xFB73B28B };
/* Tufts of grass and small bushes, a tile each; then those painted together with the ground: their dots are the second half of the palette from 10 on. */
static const uint32_t kTufts[8] = { 0xC371885D, 0xB5F9E88F, 0x5B2F3EE7, 0xE69A9D20, 0x4F527EDF, 0xBD43A81E, 0xB2F4E1D0, 0xF3B2DB6A };
enum { kLowBush = 4, kBushTop, kInGround, kBlade = 10 };         /* the bush whose top is in the cell above, and that top */
/* A ring of stones round a fire: its upper left tile; the two upper tiles of a cold one's inside, and those below. */
static const uint32_t kRing = 0xA64DCE59, kCold[4] = { 0xB44644B9, 0xC33B815D, 0xE9EEBCD9, 0x524F6881 };

/* Tiles the game redraws while one looks: a mushroom that comes out of the grass and goes back (the bare grass, three sizes), and the face in a hole
 * in a cliff, left halves, above and below (the empty hole, two steps). Which dots stand is asked again each frame. */
static const uint32_t kMushroom[4] = { 0xEDC89A26, 0xCC81EF98, 0x392CE08A, 0x3DA042DC };
static const uint32_t kFace[2][3] = { { 0xE277C7D9, 0x10B0452B, 0x2D118FB4 }, { 0x0D51FDF0, 0xA9623D61, 0x4E6FD215 } };
static const uint8_t kHole[2][16] = { { 16, 16, 16, 16, 16, 16, 12, 11, 10, 10, 10, 10, 10, 10, 10, 10 }, { 10, 12, 13, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16 } };
enum { kPartMushroom = 20, kPartFace /* and below it */, kPartBush = 30, kPartFern = 40 /* and the eight cells after it */, kPartTuft = 50, kPartInGround, kMushroomFoot = 12 /* rows */ };

/* What of a cell is taken out: the dots of one word, the way the cell shows it. */
typedef struct Mask { uint16_t word, body[16], shadow[16]; uint8_t fill[256]; int part; uint8_t rects, rect[4][4]; uint32_t seen; } Mask;
static Mask s_mask[kMaxMasks];
static int s_masks;
static uint8_t *s_cell[2];       /* per cell, BG1 and BG2: mask + 1 */
static uint8_t *s_bare;          /* per cell: BG2 has no ground here, the next cell's fits */
static uint8_t *s_pit;           /* per cell: a part of a cold pit's inside + 1 */
static size_t s_cells;
static struct { int x, y; float ground; Body body; int rows /* painted ones */; } s_gourd[kMaxGourds];       /* gourds and vessels */
static struct { int x, y; float ground; } s_bush[kMaxBushes];
static struct { int x, y; float ground; } s_pyramid[kMaxPyramids];
static int s_pyramids;
static struct { int x, y; float ground; } s_column[kMaxColumns];
static int s_columns;
static struct { int x, y, tall; float ground; } s_crystal[kMaxCrystals];
static struct { int16_t x0, y0, x1, y1; float ground; } s_flower[kMaxFlowers];
static M3dHearth s_hearth[kMaxHearths];
static struct { int x, y; float ground[13][13]; } s_fern[kMaxFerns];
static int s_ferns, s_gourds, s_bushes, s_crystals, s_flowers, s_blossoms, s_hearths;

int M3dIsGourd(uint32_t graphic) { return graphic == kGourds[0] || graphic == kGourds[1]; }

/* ---- finding them ---- */

static int Bit(const uint16_t rows[16], int x, int y) { return rows[y & 15] >> (15 - (x & 15)) & 1; }

/* Per dot taken out the nearest one of the cell that stays, up and down first: leaves are drawn as upright strokes. */
static void Fill(Mask *m)
{
    for (int i = 0; i < 256; i++) {
        const int x = i & 15, y = i >> 4;
        m->fill[i] = (uint8_t)i;
        if (!Bit(m->body, x, y)) continue;
        int best = 1 << 20;
        for (int k = 0; k < 256; k++) {
            const int dx = abs((k & 15) - x), dy = abs((k >> 4) - y), far = dx * 3 + dy;
            if (far < best && !Bit(m->body, k & 15, k >> 4)) best = far, m->fill[i] = (uint8_t)k;
        }
    }
}

static int NewMask(uint16_t word, int part)
{
    for (int i = 0; i < s_masks; i++) if (s_mask[i].word == word && s_mask[i].part == part) return -i - 1;      /* known */
    if (s_masks == kMaxMasks) return 0;
    memset(&s_mask[s_masks], 0, sizeof *s_mask);
    s_mask[s_masks].word = word, s_mask[s_masks].part = part;
    return ++s_masks;
}

/* A quarter of a gourd: the outline says what is body. An opened one has a rim of its own above. */
static int GourdMask(const uint16_t *vram, uint32_t tiles, uint16_t word, int quarter, int layer, int opened)
{
    const int n = NewMask(word, quarter + 1 + 4 * layer + 8 * opened);
    if (n <= 0) return -n;
    Mask *m = &s_mask[n - 1];
    for (int i = 0; i < 256; i++) {
        const int x = i & 15, y = i >> 4, row = y + (quarter >> 1) * 16, dot = M3dWorldDot(vram, tiles, word, x, y);
        const int col = x + (quarter & 1) * 16;
        const int in = opened && row < 12 && !layer ? dot != 0 : opened && row < 4 ? row && abs(2 * col - 31) < 14 + 4 * row : kOutline[row] >> (31 - col) & 1;
        if (dot && in) m->body[y] |= (uint16_t)(1 << (15 - x));
        else if (dot && !layer) m->shadow[y] |= (uint16_t)(1 << (15 - x));
    }
    if (layer) Fill(m);
    return n;
}

/* All that is drawn on such a tile is bush. */
static int BushMask(const uint16_t *vram, uint32_t tiles, uint16_t word, int layer)
{
    const int n = NewMask(word, kPartBush + layer);
    if (n <= 0) return -n;
    for (int i = 0; i < 256; i++) if (M3dWorldDot(vram, tiles, word, i & 15, i >> 4)) s_mask[n - 1].body[i >> 4] |= (uint16_t)(1 << (15 - (i & 15)));
    return n;
}

static int TuftMask(const uint16_t *vram, uint32_t tiles, uint16_t word, int inside)
{
    const int n = NewMask(word, inside ? kPartInGround : kPartTuft);
    if (n <= 0) return -n;
    Mask *m = &s_mask[n - 1];
    for (int i = 0; i < 256; i++) if ((M3dWorldDot(vram, tiles, word, i & 15, i >> 4) & 15) >= (inside ? kBlade : 1)) m->body[i >> 4] |= (uint16_t)(1 << (15 - (i & 15)));
    if (inside) Fill(m);
    return n;
}

/* The fronds of a crown: its bright leaves round the middle. The dark between them stays below. */
static int FernMask(const uint16_t *vram, uint32_t tiles, uint16_t word, int part)
{
    enum { kDark = 6 };
    const int n = NewMask(word, kPartFern + part);
    if (n <= 0) return -n;
    Mask *m = &s_mask[n - 1];
    for (int i = 0; i < 256; i++) {
        const int x = i & 15, y = i >> 4, dot = M3dWorldDot(vram, tiles, word, x, y) & 15;
        const float a = ((float)(part % 3 * 16 + x) - 24) / 25, b = ((float)(part / 3 * 16 + y) - 22) / 23;
        if (dot && dot < kDark && a * a + b * b < 1) m->body[y] |= (uint16_t)(1 << (15 - x));
    }
    Fill(m);
    return n;
}

/* The petals of a leaf tile: its bright second half of the palette and the dark dots between them. Each group of them is a flower. */
static int FlowerMask(const uint16_t *vram, uint32_t tiles, uint16_t word)
{
    enum { kLeast = 6 };         /* dots */
    const int n = NewMask(word, 0);
    if (n <= 0) return -n;
    Mask *m = &s_mask[n - 1];
    uint8_t is[256], group[256] = { 0 };
    for (int i = 0; i < 256; i++) is[i] = (M3dWorldDot(vram, tiles, word, i & 15, i >> 4) & 15) >= kPetal;
    for (int i = 0; i < 256; i++) {
        const int x = i & 15, y = i >> 4;
        const int near = (x && is[i - 1] == 1) + (x < 15 && is[i + 1] == 1) + (y && is[i - 16] == 1) + (y < 15 && is[i + 16] == 1);
        if (!is[i] && near >= 2 && (M3dWorldDot(vram, tiles, word, x, y) & 15) == kPetal - 1) is[i] = 2;
    }
    int rects = 0, r[32][4];
    for (int s = 0; s < 256; s++) {
        int todo[256], end = 1, x0 = 16, y0 = 16, x1 = 0, y1 = 0;
        if (!is[s] || group[s]) continue;
        todo[0] = s, group[s] = 1;
        for (int k = 0; k < end; k++) {
            const int x = todo[k] & 15, y = todo[k] >> 4;
            x0 = x < x0 ? x : x0, x1 = x >= x1 ? x + 1 : x1, y0 = y < y0 ? y : y0, y1 = y >= y1 ? y + 1 : y1;
            for (int j = y - 1; j <= y + 1; j++) for (int i = x - 1; i <= x + 1; i++)
                if (i >= 0 && j >= 0 && i < 16 && j < 16 && is[j * 16 + i] && !group[j * 16 + i]) group[j * 16 + i] = 1, todo[end++] = j * 16 + i;
        }
        if (end < kLeast || rects == 32) continue;
        for (int k = 0; k < end; k++) m->body[todo[k] >> 4] |= (uint16_t)(1 << (15 - (todo[k] & 15)));
        r[rects][0] = x0, r[rects][1] = y0, r[rects][2] = x1, r[rects++][3] = y1;
    }
    /* Cutouts are rectangles: two that overlap would show each other's dots, so they are one. */
    for (int more = 1; more;) {
        more = 0;
        for (int a = 0; a < rects && !more; a++) for (int b = a + 1; b < rects && !more; b++)
            if (rects > 4 || (r[a][0] < r[b][2] && r[b][0] < r[a][2] && r[a][1] < r[b][3] && r[b][1] < r[a][3])) {
                r[a][0] = r[a][0] < r[b][0] ? r[a][0] : r[b][0], r[a][1] = r[a][1] < r[b][1] ? r[a][1] : r[b][1];
                r[a][2] = r[a][2] > r[b][2] ? r[a][2] : r[b][2], r[a][3] = r[a][3] > r[b][3] ? r[a][3] : r[b][3];
                memcpy(r[b], r[--rects], sizeof *r);
                more = 1;
            }
    }
    m->rects = (uint8_t)rects;
    for (int k = 0; k < rects; k++) for (int c = 0; c < 4; c++) m->rect[k][c] = (uint8_t)r[k][c];
    Fill(m);
    return n;
}

/* The dots of a live tile that stand now. A mushroom is drawn in colours the grass lacks, from edge to edge of each row; the face is what is not the
 * hole's dark. */
static void Look(Mask *m, const uint16_t *vram, uint32_t tiles)
{
    uint8_t dot[256];
    uint32_t seen = 0x811C9DC5u;
    for (int i = 0; i < 256; i++) dot[i] = (uint8_t)(M3dWorldDot(vram, tiles, m->word, i & 15, i >> 4) & 15), seen = (seen ^ dot[i]) * 0x01000193u;
    if (seen == m->seen) return;
    m->seen = seen;
    for (int y = 0; y < 16; y++) {
        const uint8_t *row = dot + 16 * y;
        m->body[y] = 0;
        if (m->part == kPartMushroom) {
            int a = 16, b = -1;
            for (int x = 0; x < 16; x++) if (row[x] >= 7 && row[x] != 9 && row[x] != 13) a = x < a ? x : a, b = x;
            for (int x = a; x <= b && y < kMushroomFoot; x++) m->body[y] |= (uint16_t)(1 << (15 - x));
        } else for (int x = kHole[m->part - kPartFace][y]; x < 16; x++) {
            const int at = m->word & 0x4000 ? 15 - x : x;
            if (row[at] != 8 && row[at] != 12) m->body[y] |= (uint16_t)(1 << (15 - at));
        }
    }
    Fill(m);
}

void M3dPropsLook(const uint16_t *vram, uint32_t tiles2)
{
    for (int i = 0; i < s_masks; i++) if (s_mask[i].part >= kPartMushroom && s_mask[i].part < kPartBush) Look(&s_mask[i], vram, tiles2);
}

static int LiveMask(const uint16_t *vram, uint32_t tiles, uint16_t word, int part)
{
    const int n = NewMask(word, part);
    if (n > 0) Look(&s_mask[n - 1], vram, tiles);
    return abs(n);
}

static void Stand(int x0, int y0, int x1, int y1)
{
    if (s_flowers == kMaxFlowers) return;
    s_flower[s_flowers].x0 = (int16_t)x0, s_flower[s_flowers].y0 = (int16_t)y0, s_flower[s_flowers].x1 = (int16_t)x1, s_flower[s_flowers++].y1 = (int16_t)y1;
}

static int Room(size_t cells)
{
    if (cells > s_cells) {
        free(s_cell[0]), free(s_cell[1]), free(s_pit), free(s_bare);
        s_cell[0] = malloc(cells), s_cell[1] = malloc(cells), s_pit = malloc(cells), s_bare = malloc(cells);
        s_cells = s_cell[0] && s_cell[1] && s_pit && s_bare ? cells : 0;
    }
    return s_cells != 0;
}

void M3dPropsFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2)
{
    static uint32_t hash[2][0x400];
    static uint8_t looked[2][0x400];
    const int cw = w->cells_w, cells = cw * w->cells_h;
    memset(looked, 0, sizeof looked);
    s_pyramids = s_columns = 0;
    s_masks = s_ferns = s_gourds = s_bushes = s_crystals = s_flowers = s_blossoms = s_hearths = 0;
    if (!Room((size_t)cells)) return;
    memset(s_cell[0], 0, (size_t)cells), memset(s_cell[1], 0, (size_t)cells), memset(s_pit, 0, (size_t)cells), memset(s_bare, 0, (size_t)cells);
    if (w->veil) return;
    for (int c = 0; c < cells; c++)
        for (int k = w->apart; k < 2; k++) {      /* a BG1 that scrolls by itself is no part of the ground */
            const uint16_t word = k ? w->bg2[c] : w->bg1[c], slot = word & 0x3FF;
            const uint32_t tiles = k ? tiles2 : tiles1;
            if (!looked[k][slot]) looked[k][slot] = 1, hash[k][slot] = M3dGraphicHash(vram, tiles, word);
            const uint32_t is = hash[k][slot];
            for (int g = 0; g < 4; g++) {
                if (is != kGourds[g] || k != g >> 1 || word & 0xC000 || c % cw + 1 >= cw || c + cw >= cells || s_gourds == kMaxGourds) continue;
                for (int q = 0; q < 4; q++) { const int at = c + (q & 1) + (q >> 1) * cw; s_cell[k][at] = (uint8_t)GourdMask(vram, tiles, k ? w->bg2[at] : w->bg1[at], q, k, g & 1); }
                s_gourd[s_gourds].x = c % cw * 16, s_gourd[s_gourds].y = c / cw * 16, s_gourd[s_gourds].body = kRoundBody, s_gourd[s_gourds].rows = kGourd, s_gourd[s_gourds++].ground = 0;
            }
            for (int v = 0; !k && v < kVesselKinds * kLooks; v++) {
                if (is != kVessels[v / kLooks].look[v % kLooks] || word & 0xC000 || c % cw + 1 >= cw || c + cw >= cells || s_gourds == kMaxGourds) continue;
                const int rows = M3dGraphicHash(vram, tiles, w->bg1[c + cw]) == kAltar ? kGourd / 2 : kGourd;
                for (int q = 0; q < rows / 8; q++) { const int at = c + (q & 1) + (q >> 1) * cw; s_cell[0][at] = (uint8_t)BushMask(vram, tiles, w->bg1[at], 0); }
                s_gourd[s_gourds].x = c % cw * 16, s_gourd[s_gourds].y = c / cw * 16, s_gourd[s_gourds].body = kVessels[v / kLooks].body, s_gourd[s_gourds].rows = rows, s_gourd[s_gourds++].ground = 0;
            }
            for (int f = 0; !k && f < 2; f++) {
                const int x0 = c % cw * 16, y0 = c / cw * 16 + kTipRow[f], up = y0 / 16;
                if (is != kTip[f] || word & 0xC000 || y0 < 0 || c % cw + 1 >= cw || y0 + kPyramid > w->h || s_pyramids == kMaxPyramids) continue;
                for (int q = up * 2; q < (y0 + kPyramid + 14) / 16 * 2; q++) { const int at = q / 2 * cw + c % cw + (q & 1); if (at < cells && !s_cell[0][at]) s_cell[0][at] = (uint8_t)BushMask(vram, tiles, w->bg1[at], kPartPyramid - kPartBush); }
                s_pyramid[s_pyramids].x = x0, s_pyramid[s_pyramids].y = y0, s_pyramid[s_pyramids++].ground = 0;
            }
            if (!k && is == kColumn && !(word & 0xC000) && c % cw + 3 < cw && s_columns < kMaxColumns)
                s_column[s_columns].x = c % cw * 16, s_column[s_columns].y = c / cw * 16, s_column[s_columns++].ground = 0;
            const int left = word & 0x4000 ? c - 2 : c;
            if (!k && is == kBushy && !(word & 0x8000) && left >= 0 && left % cw + 2 < cw && left / cw + 2 < w->cells_h && s_bushes < kMaxBushes) {
                for (int q = 0; q < 9; q++) { const int at = left + q % 3 + q / 3 * cw; s_cell[0][at] = (uint8_t)BushMask(vram, tiles, w->bg1[at], 0); }
                s_bush[s_bushes].x = left % cw * 16, s_bush[s_bushes].y = left / cw * 16, s_bush[s_bushes++].ground = 0;
            }
            if (!k && is == kCrystal && !(word & 0xC000) && c % cw + 2 < cw && s_crystals < kMaxCrystals) {
                int rows = 0;
                for (; rows < 5 && c + rows * cw < cells && !((w->bg1[c + rows * cw] ^ word) & 0x1C00); rows++)
                    for (int q = 0; q < 2; q++) {
                        const int at = c + rows * cw + q;
                        if (!((w->bg1[at] ^ word) & 0x1C00)) s_cell[0][at] = (uint8_t)BushMask(vram, tiles, w->bg1[at], 0);
                        if (!((w->bg2[at] ^ word) & 0x1C00)) s_cell[1][at] = (uint8_t)BushMask(vram, tiles2, w->bg2[at], 1), s_bare[at] = 1;
                    }
                s_crystal[s_crystals].x = c % cw * 16, s_crystal[s_crystals].y = c / cw * 16, s_crystal[s_crystals++].tall = rows * 16;
            }
            if (k && is == kFern && !(word & 0x8000) && c % cw && c % cw + 1 < cw && c + 2 * cw < cells && s_ferns < kMaxFerns) {
                for (int q = 0; q < 9; q++) {
                    const int at = c - 1 + q % 3 + q / 3 * cw;
                    int known = 0;
                    for (int t = 0; t < 6; t++) known |= M3dGraphicHash(vram, tiles, w->bg2[at]) == kFronds[q / 3][t];
                    if (known && !s_cell[1][at]) s_cell[1][at] = (uint8_t)FernMask(vram, tiles, w->bg2[at], q);
                }
                s_fern[s_ferns].x = (c % cw - 1) * 16, s_fern[s_ferns++].y = c / cw * 16;
            }
            for (int f = 0; k && f < 5; f++) {
                if (is != kFlowers[f]) continue;
                const int n = FlowerMask(vram, tiles, word);
                s_cell[1][c] = (uint8_t)n;
                for (int r = 0; n && r < s_mask[n - 1].rects; r++, s_blossoms++) {
                    const uint8_t *b = s_mask[n - 1].rect[r];
                    Stand(c % cw * 16 + b[0], c / cw * 16 + b[1], c % cw * 16 + b[2], c / cw * 16 + b[3]);
                }
            }
            const int cx = c % cw * 16, cy = c / cw * 16;
            for (int f = 0; f < 8; f++) {
                if (is != kTufts[f] || (k && f < kInGround) || word & 0x8000) continue;
                s_cell[k][c] = (uint8_t)TuftMask(vram, tiles, word, f >= kInGround);
                const int below = c + cw < cells && M3dGraphicHash(vram, tiles, w->bg1[c + cw]) == kTufts[kLowBush];
                if (f == kLowBush && cy && M3dGraphicHash(vram, tiles, w->bg1[c - cw]) == kTufts[kBushTop]) continue;       /* one drawing with its top */
                if (s_cell[k][c] && !(k && s_cell[0][c])) Stand(cx, cy, cx + 16, cy + (f == kBushTop && below ? 32 : 16));
            }
            for (int f = 0; k && f < 4; f++) if (is == kMushroom[f] && (s_cell[1][c] = (uint8_t)LiveMask(vram, tiles, word, kPartMushroom))) Stand(cx, cy, cx + 16, cy + kMushroomFoot);
            for (int f = 0; k && f < 6; f++) {
                if (is != kFace[f / 3][f % 3] || word & 0x8000) continue;
                s_cell[1][c] = (uint8_t)LiveMask(vram, tiles, word, kPartFace + f / 3);
                if (s_cell[1][c] && f < 3 && !(word & 0x4000)) Stand(cx + 10, cy + 6, cx + 22, cy + 19);
            }
            for (int p = 0; !k && p < 4; p++) if (is == kCold[p]) s_pit[c] = (uint8_t)(p + 1);
            if (!k && is == kRing && s_hearths < kMaxHearths)
                s_hearth[s_hearths++] = (M3dHearth){ 0x100000 + c, (float)(c % cw * 16 + 34), (float)(c / cw * 16 + 27), 0, 9, 1, 1 };
        }
    for (int i = 0; i < s_hearths; i++) {
        const int c = (int)(s_hearth[i].row / 16 - 1) * cw + (int)s_hearth[i].x / 16;
        if (c >= 0 && c < cells && (s_pit[c] || s_pit[c - 1])) s_hearth[i].burns = 0;
    }
    /* Embers in a bowl or a hearth smoke a little. A sign that shines does not, nor does a candle. */
    for (int i = 0; i < w->emitters && s_hearths < kMaxHearths; i++) {
        const M3dEmitter *e = &w->emitter[i];
        const float x = (float)(e->x0 + e->x1) / 2, y = (float)(e->y0 + e->y1) / 2;
        const int c = ((e->y1 - 1) >> 4) * cw + ((int)x >> 4), wide = e->x1 - e->x0, tall = e->y1 - e->y0;
        const M3dTile *t = c >= 0 && c < cells ? (w->tile1[c] && w->tile1[c]->shines ? w->tile1[c] : w->tile2[c]) : NULL;
        int known = e->kind != kEmitStill || !t || !t->shines || t->is != kM3dDecor || wide < 32 || wide > 80 || tall > 64 || wide < tall;
        for (int k = 0; k < s_hearths; k++) known |= fabsf(s_hearth[k].x - x) < 40 && fabsf(s_hearth[k].row - y) < 40;
        if (!known) s_hearth[s_hearths++] = (M3dHearth){ 0x200000 + e->id, x, y, 0, fminf((float)wide / 5, 9), 0.45f, 1 };
    }
}

int M3dFlower(int any, float *x, float *row, float *ground)
{
    if (!s_flowers) return 0;
    const int n = any % s_flowers;
    *x = (float)(s_flower[n].x0 + s_flower[n].x1 + 1) / 2, *row = (float)s_flower[n].y1, *ground = s_flower[n].ground;
    return 1;
}

int M3dPropsFlowers(void) { return s_blossoms; }

/* Is this dot of the room in the outline of column n? */
static int InColumn(int n, int x, int y)
{
    const float dx = fabsf((float)(x - s_column[n].x - kColumnMid) + 0.5f), row = (float)(y - s_column[n].y) + 0.5f;
    if (dx >= 24 || row < 0 || row >= kColumnTall) return 0;
    const float a = 14.5f * sqrtf(1 - dx * dx / 576);
    return (dx < 16 && row > 20 && row < 150) || (row >= 14.5f - a && row <= 29) || (row > 29 && row < 38 && dx < 24 - (row - 29)) || (row >= 151 - a && row <= 154.5f + a) ||
           (row >= kFlamesFrom && row < kFlamesTo && dx < 16 + kPastShaft);
}

int M3dPropsColumn(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y, int over, int *under)
{
    for (int i = 0; i < s_columns; i++) {
        if (!InColumn(i, x, y)) continue;
        const int px = x - s_column[i].x - kColumnMid, row = y - s_column[i].y, cell = (y >> 4) * w->cells_w, aside = px < -16 || px >= 16;
        /* Which layer has the middle of its top and its foot differs from room to room. What shows inside the outline is always the column. */
        if (!over && aside) return 0;
        *under = aside || (over && (row < 48 || row >= kFlamesTo)) ? M3dWorldDot(vram, tiles2, w->bg2[cell + (x >> 4)], x, y) : 0;
        if (!*under) *under = M3dWorldDot(vram, tiles2, w->bg2[cell + (s_column[i].x >> 4)], x, y);
        return 1;
    }
    return 0;
}

int M3dPropsFlame(float x, float row, float *h)
{
    for (int i = 0; i < s_columns; i++) {
        const float up = (float)s_column[i].y + 154.5f + 10 - row;
        if (fabsf(x - (float)(s_column[i].x + kColumnMid)) >= 24 || up < 154.5f + 10 - kFlamesTo || up > 154.5f + 10 - kFlamesFrom) continue;
        *h = s_column[i].ground + up;
        return 1;
    }
    return 0;
}

/* 1 and 2: the upper and the lower half of a gourd or vessel. */
int M3dVesselNode(const M3dWorld *w, int node)
{
    const int x = node % w->nodes_w * kM3dNode, y = node / w->nodes_w * kM3dNode;
    for (int i = 0; i < s_gourds; i++)
        if (x >= s_gourd[i].x && y >= s_gourd[i].y && x < s_gourd[i].x + kGourd && y < s_gourd[i].y + s_gourd[i].rows) return y >= s_gourd[i].y + kGourd / 2 ? 2 : 1;
    return 0;
}

int M3dPropsNode(const M3dWorld *w, int node)
{
    const int x = node % w->nodes_w * kM3dNode, y = node / w->nodes_w * kM3dNode, vessel = M3dVesselNode(w, node);
    if (vessel) return vessel;
    for (int i = 0; i < s_bushes; i++) if (x >= s_bush[i].x && y >= s_bush[i].y && x < s_bush[i].x + kBush && y < s_bush[i].y + kBush) return 2;
    for (int i = 0; i < s_crystals; i++) if (x >= s_crystal[i].x && y >= s_crystal[i].y && x < s_crystal[i].x + 32 && y < s_crystal[i].y + s_crystal[i].tall) return 2;
    for (int i = 0; i < s_pyramids; i++) if (x >= s_pyramid[i].x && y >= s_pyramid[i].y && x < s_pyramid[i].x + kPyramid && y < s_pyramid[i].y + kPyramid) return 2;
    for (int i = 0; i < s_columns; i++)
        if (InColumn(i, x + 1, y + 1) || InColumn(i, x + 2, y + 2)) return w->walk[node + (s_column[i].x + 4 - x) / kM3dNode] ? 2 : 1;
    return 0;
}

/* ---- where they stand ---- */

static float GroundAt(const M3dWorld *w, int x, int y)
{
    const int gx = x / kM3dNode, gy = y / kM3dNode;
    return w->low[(gy < w->nodes_h ? gy : w->nodes_h - 1) * w->nodes_w + (gx < w->nodes_w ? gx : w->nodes_w - 1)];
}

void M3dPropsRings(M3dWorld *w)
{
    for (int n = 0; n < s_hearths; n++) {
        if (s_hearth[n].id >> 20 != 1) continue;
        const int cell = s_hearth[n].id & 0xFFFFF, x0 = cell % w->cells_w * 16, y0 = cell / w->cells_w * 16;
        const float level = M3dWorldLevel(w, (int)s_hearth[n].x, y0 + 50 < w->h ? y0 + 50 : w->h - 1);
        for (int y = y0; y < y0 + 48 && y < w->h; y += kM3dNode)
            for (int x = x0; x < x0 + 64 && x < w->w; x += kM3dNode) {
                const int i = y / kM3dNode * w->nodes_w + x / kM3dNode;
                const float dx = ((float)(x - x0) + 2 - 31.5f) / 31, dy = ((float)(y - y0) + 2 - 22) / 22, off = 1 - fabsf(sqrtf(dx * dx + dy * dy) - 0.74f) / 0.26f;
                w->low[i] = w->level[i] = level, w->high[i] = level + (off > 0 ? 7 * off * (2 - off) : 0);
            }
    }
}

void M3dPropsStand(M3dWorld *w)
{
    const int gw = w->nodes_w;
    for (int n = 0; n < s_gourds; n++) {
        const int x0 = s_gourd[n].x, y0 = s_gourd[n].y;
        const float ground = s_gourd[n].ground = M3dWorldLevel(w, x0 + kGourd / 2, y0 + kGourd + 2 < w->h ? y0 + kGourd + 2 : w->h - 1);
        for (int y = y0 + kGourd / 2; y < y0 + s_gourd[n].rows; y += kM3dNode)
            for (int x = x0; x < x0 + kGourd; x += kM3dNode) { const int i = y / kM3dNode * gw + x / kM3dNode; w->low[i] = w->high[i] = w->level[i] = ground; }
        /* To the light it is a round thing on its feet. */
        const float mx = (float)x0 + 16, mz = (float)y0 + 21 + ground;
        for (int z = (int)(mz - 9) / kM3dNode; z <= (int)(mz + 9) / kM3dNode; z++)
            for (int x = x0 / kM3dNode; x < (x0 + kGourd) / kM3dNode; x++) {
                const float dx = ((float)(x * kM3dNode + 2) - mx) / 15, dz = ((float)(z * kM3dNode + 2) - mz) / 9, in = 1 - dx * dx - dz * dz;
                if (in <= 0 || z < 0 || z >= w->nodes_h) continue;
                const float top = ground + 10 + 15 * sqrtf(in);
                w->top[z * gw + x] = fmaxf(w->top[z * gw + x], top), w->top_down[z * gw + x] = fmaxf(w->top_down[z * gw + x], top);
                w->tallest = fmaxf(w->tallest, top);
            }
    }
    for (int n = 0; n < s_bushes; n++) {
        const int x0 = s_bush[n].x, y0 = s_bush[n].y;
        const float ground = s_bush[n].ground = M3dWorldLevel(w, x0 + kBush / 2, y0 + kBush + 2 < w->h ? y0 + kBush + 2 : w->h - 1);
        for (int y = y0; y < y0 + kBush; y += kM3dNode)
            for (int x = x0; x < x0 + kBush; x += kM3dNode) { const int i = y / kM3dNode * gw + x / kM3dNode; w->low[i] = w->high[i] = w->level[i] = ground; }
        const float mx = (float)x0 + kBush / 2, mz = (float)y0 + kBushFoot - kBushDeep + ground;
        for (int z = (int)(mz - kBushDeep) / kM3dNode; z <= (int)(mz + kBushDeep) / kM3dNode; z++)
            for (int x = x0 / kM3dNode; x < (x0 + kBush) / kM3dNode; x++) {
                const float dx = ((float)(x * kM3dNode + 2) - mx) / 22, dz = ((float)(z * kM3dNode + 2) - mz) / kBushDeep, in = 1 - dx * dx - dz * dz;
                if (in <= 0 || z < 0 || z >= w->nodes_h) continue;
                const float top = ground + 8 + 24 * sqrtf(in);
                w->top[z * gw + x] = fmaxf(w->top[z * gw + x], top), w->top_down[z * gw + x] = fmaxf(w->top_down[z * gw + x], top);
                w->tallest = fmaxf(w->tallest, top);
            }
    }
    for (int n = 0; n < s_pyramids; n++) {
        const int x0 = s_pyramid[n].x, y0 = s_pyramid[n].y;
        const float ground = s_pyramid[n].ground = M3dWorldLevel(w, x0 + 16, y0 + kPyramid + 4 < w->h ? y0 + kPyramid + 4 : w->h - 1);
        for (int y = y0; y < y0 + kPyramid; y += kM3dNode)
            for (int x = x0; x < x0 + kPyramid; x += kM3dNode) { const int i = y / kM3dNode * gw + x / kM3dNode; w->low[i] = w->high[i] = w->level[i] = ground; }
        for (int y = y0 + kBackRow; y < y0 + kPyramid; y += kM3dNode)
            for (int x = x0; x < x0 + kPyramid; x += kM3dNode) {
                const int i = (y + (int)ground) / kM3dNode * gw + x / kM3dNode;
                const float dx = fabsf((float)(x - x0) + 2 - 16) / 16, dy = fabsf((float)(y - y0) + 2 - 21) / 11, top = ground + kTall * (1 - fmaxf(dx, dy));
                if (i < 0 || i >= gw * w->nodes_h || top <= ground) continue;
                w->top[i] = fmaxf(w->top[i], top), w->top_down[i] = fmaxf(w->top_down[i], top), w->tallest = fmaxf(w->tallest, top);
            }
    }
    for (int n = 0; n < s_columns; n++) {
        const int x0 = s_column[n].x, y0 = s_column[n].y;
        const float mx = (float)(x0 + kColumnMid), foot = (float)y0 + 154.5f, ground = s_column[n].ground = M3dWorldLevel(w, x0 + 4, (int)foot < w->h ? (int)foot : w->h - 1), top = ground + 140;
        /* What goes on behind it is what lies beside it. */
        for (int y = y0; y < y0 + kColumnTall && y < w->h; y += kM3dNode)
            for (int x = x0 + 8; x < x0 + 56; x += kM3dNode) {
                const int i = y / kM3dNode * gw + x / kM3dNode, from = y / kM3dNode * gw + x0 / kM3dNode + 1;
                if (InColumn(n, x + 1, y + 1) || InColumn(n, x + 2, y + 2)) w->low[i] = w->high[i] = w->low[from], w->level[i] = w->level[from];
            }
        for (int z = (int)(foot + ground - 12) / kM3dNode; z <= (int)(foot + ground + 12) / kM3dNode; z++)
            for (int x = x0 + 12; x < x0 + 52; x += kM3dNode) {
                const float dx = ((float)x + 2 - mx) / 17, dz = ((float)(z * kM3dNode) + 2 - foot - ground) / 11;
                const int i = z * gw + x / kM3dNode;
                if (dx * dx + dz * dz > 1 || z < 0 || z >= w->nodes_h) continue;
                w->top[i] = fmaxf(w->top[i], top), w->top_down[i] = fmaxf(w->top_down[i], top);
            }
        w->tallest = fmaxf(w->tallest, top);
    }
    for (int n = 0; n < s_crystals; n++) {
        const int x0 = s_crystal[n].x, y0 = s_crystal[n].y, foot = y0 + s_crystal[n].tall;
        const float ground = s_crystal[n].ground = M3dWorldLevel(w, x0 + 16, foot + 2 < w->h ? foot + 2 : w->h - 1), top = ground + (float)s_crystal[n].tall - 24;
        for (int y = y0; y < foot; y += kM3dNode)
            for (int x = x0; x < x0 + 32; x += kM3dNode) { const int i = y / kM3dNode * gw + x / kM3dNode; w->low[i] = w->high[i] = w->level[i] = ground; }
        for (int y = foot - 28; y < foot - 8; y += kM3dNode)
            for (int x = x0 + 4; x < x0 + 24; x += kM3dNode) {
                const int i = (y + (int)ground) / kM3dNode * gw + x / kM3dNode;
                if (i < 0 || i >= gw * w->nodes_h) continue;
                w->top[i] = fmaxf(w->top[i], top), w->top_down[i] = fmaxf(w->top_down[i], top);
            }
        w->tallest = fmaxf(w->tallest, top);
    }
    for (int n = 0; n < s_ferns; n++)
        for (int i = 0; i < 169; i++) s_fern[n].ground[i / 13][i % 13] = GroundAt(w, s_fern[n].x + i % 13 * 4, s_fern[n].y + i / 13 * 4);
    for (int n = 0; n < s_flowers; n++) {
        const float ground = GroundAt(w, (s_flower[n].x0 + s_flower[n].x1) / 2, s_flower[n].y1);
        s_flower[n].ground = w->apart ? fminf(ground, 20) : ground;       /* below the sheet of leaves over such a room */
    }
    for (int n = 0; n < s_hearths; n++) s_hearth[n].ground = M3dWorldLevel(w, (int)s_hearth[n].x, (int)s_hearth[n].row);
}

int M3dHearths(const M3dHearth **out) { *out = s_hearth; return s_hearths; }

/* ---- painting ---- */

int M3dPropsDot(int cell, int x, int y, int *fill)
{
    for (int k = 0; k < 2; k++) {
        if (!s_cell[k] || !s_cell[k][cell]) continue;
        const Mask *m = &s_mask[s_cell[k][cell] - 1];
        if (Bit(m->shadow, x, y)) return kM3dPropShadow;
        if (!Bit(m->body, x, y)) continue;
        *fill = k || m->part == kPartInGround ? m->fill[(y & 15) * 16 + (x & 15)] : -1;
        return k + 1;
    }
    return 0;
}

int M3dPropsBare(int cell) { return s_bare && s_bare[cell]; }

int M3dPitDot(const M3dWorld *w, int cell, int x, int y, int dot)
{
    if (!s_pit || !s_pit[cell] || (dot & 15) > 4) return dot;
    (void)w;
    /* Pale strokes over the charred wood, inside the stones: the wood's own dark instead. */
    const int part = s_pit[cell] - 1;
    const float dx = (float)((x & 15) + (part & 1) * 16) - 16.5f, dy = (float)((y & 15) + (part >> 1) * 16) - 20;
    if (dx * dx / (13.5f * 13.5f) + dy * dy / (9.5f * 9.5f) > 1) return dot;
    static const uint8_t kChar[5] = { 0, 5, 5, 6, 6 };
    return (dot & 0x70) | kChar[dot & 15];
}

/* ---- bodies ---- */

/* A point of the drawing: moved `back` along the line of sight it stays where it was drawn. The belly comes no nearer than the foot, so whoever
 * stands before it is seen whole. */
static M3dVertex GourdPoint(float x, float y, float ground, int px, int py)
{
    const float a = ((float)px - 16) / 16.5f, b = ((float)py - 17) / 13.5f, in = 1 - a * a - b * b, round = in > 0 ? sqrtf(in) : 0, up = (float)(kFoot - py);
    const float back = fminf(8 * (1 - round), fmaxf(up, 0));
    return (M3dVertex){ x + (float)px, ground + up - back, y + kFoot + ground - back, x + (float)px, y + (float)py, 0.82f + 0.18f * round };
}

static void Round(M3dModel *m, float x, float y, float ground, int rows)
{
    for (int py = 0; py < rows; py += 2)
        for (int px = 0; px < kGourd; px += 2)
            M3dQuad(m, GourdPoint(x, y, ground, px, py), GourdPoint(x, y, ground, px + 2, py), GourdPoint(x, y, ground, px + 2, py + 2), GourdPoint(x, y, ground, px, py + 2));
}

void M3dGourd(M3dModel *m, float x, float y, float ground) { Round(m, x, y, ground, kGourd); }

/* A chest: a front, a flat lid as deep as it is drawn, and what is drawn above it, the open lid, stands on its back edge. */
static M3dVertex ChestPoint(float x, float y, float ground, int px, int py)
{
    enum { kFront = 17, kBack = 9 };         /* rows: the lid's front edge and its back edge */
    const float up = (float)(kGourd - (py < kBack ? py + kFront - kBack : py < kFront ? kFront : py));
    return (M3dVertex){ x + (float)px, ground + up, y + (float)py + up + ground, x + (float)px, y + (float)py, 1 };
}

static void Chest(M3dModel *m, float x, float y, float ground)
{
    static const uint8_t kRow[] = { 0, 9, 17, 32 };
    for (int r = 0; r < 3; r++)
        M3dQuad(m, ChestPoint(x, y, ground, 0, kRow[r]), ChestPoint(x, y, ground, kGourd, kRow[r]), ChestPoint(x, y, ground, kGourd, kRow[r + 1]), ChestPoint(x, y, ground, 0, kRow[r + 1]));
}

/* A bush: a dome of leaves whose front comes down to its foot, and whose edge lies at its middle. Along the line of sight again. */
static M3dVertex BushPoint(int n, int px, int py)
{
    const float a = ((float)px - 24) / 25, b = py < 30 ? ((float)py - 30) / 31 : 0, in = 1 - a * a - b * b, up = kBushFoot - (float)py, round = in > 0 ? sqrtf(in) : 0;
    const float back = fminf(kBushDeep * (1 - round), up), x = (float)(s_bush[n].x + px), y = (float)s_bush[n].y, ground = s_bush[n].ground;
    return (M3dVertex){ x, ground + up - back, y + kBushFoot + ground - back, x, y + (float)py, 0.8f + 0.2f * round };
}

/* A crown of fronds: they rise from the bed, bow, and hang down at their tips. */
static M3dVertex FernPoint(int n, int i, int j)
{
    const float a = ((float)i * 4 - 24) / 25, b = ((float)j * 4 - 22) / 23, far = fminf(1, a * a + b * b), up = s_fern[n].ground[j][i] + 3 + 21 * (1 - far);
    const float x = (float)(s_fern[n].x + i * 4), y = (float)(s_fern[n].y + j * 4);
    return (M3dVertex){ x, up, y + up, x, y, 0.8f + 0.25f * (1 - far) };
}

static void Fern(M3dModel *m, int n)
{
    for (int j = 0; j < 12; j++) for (int i = 0; i < 12; i++) M3dQuad(m, FernPoint(n, i, j), FernPoint(n, i + 1, j), FernPoint(n, i + 1, j + 1), FernPoint(n, i, j + 1));
}

/* A crystal: a prism with six sides, whose front one lies between these two columns, cut to a point above the row of its shoulder. The two sides that
 * face away from us nobody drew: they get the dots of the edge beside them, darker. */
enum { kFacetWest = 8, kFacetEast = 18, kCrystalEast = 28, kShoulder = 27, kCrystalFoot = 5 /* rows from below */ };
static float CrystalBack(float px, int py)
{
    const float side = px < kFacetWest ? (kFacetWest - px) * 1.4f : px > kFacetEast ? (px - kFacetEast) * 1.2f : 0, cut = py < kShoulder ? (float)(kShoulder - py) * 0.55f : 0;
    return fmaxf(side, cut);
}

static M3dVertex CrystalPoint(int n, int px, int py)
{
    const float up = (float)(s_crystal[n].tall - kCrystalFoot - py), back = fminf(CrystalBack((float)px, py), fmaxf(up, 0)), ground = s_crystal[n].ground;
    const float x = (float)(s_crystal[n].x + px), y = (float)s_crystal[n].y;
    return (M3dVertex){ x, ground + up - back, y + (float)py + ground + up - back, x, y + (float)py, 1 };
}

static void Crystal(M3dModel *m, int n)
{
    static const uint8_t kAt[] = { 0, 4, kFacetWest, 13, kFacetEast, 23, kCrystalEast, 32 };
    const int tall = s_crystal[n].tall;
    for (int py = 0; py < tall; py += 4)
        for (int k = 0; k + 1 < (int)sizeof kAt; k++)
            M3dQuad(m, CrystalPoint(n, kAt[k], py), CrystalPoint(n, kAt[k + 1], py), CrystalPoint(n, kAt[k + 1], py + 4), CrystalPoint(n, kAt[k], py + 4));
    for (int east = 0; east < 2; east++)
        for (int py = kShoulder; py + 4 <= tall - 16; py += 4) {
            M3dVertex a = CrystalPoint(n, east ? kCrystalEast - 1 : 1, py), b = CrystalPoint(n, east ? kCrystalEast - 1 : 1, py + 4), c = b, d = a;
            c.x = d.x += east ? -8 : 8, c.z -= 14, d.z -= 14, c.u = d.u += east ? -5 : 4;
            a.light = b.light = 0.7f, c.light = d.light = 0.45f;
            M3dQuad(m, d, a, b, c);
        }
}

/* A pyramid: four sides on a square seen from above and before. The one to the north nobody drew: it has the western one's dots. */
static M3dVertex PyramidPoint(int n, float px, float py, float h, float u, float v, float light)
{
    const float x = (float)s_pyramid[n].x, y = (float)s_pyramid[n].y, ground = s_pyramid[n].ground;
    return (M3dVertex){ x + px, ground + h, y + py + h + ground, x + u, y + v, light };
}

static void Pyramid(M3dModel *m, int n)
{
    static const float kBase[5][2] = { { 0.5f, kBackRow }, { 0.5f, 31 }, { 31.5f, 31 }, { 31.5f, kBackRow }, { 0.5f, kBackRow } };
    for (int side = 0; side < 4; side++) {
        const float *a = kBase[side], *b = kBase[side + 1];
        const int back = side == 3;
        const M3dVertex tip = PyramidPoint(n, 16, 0.5f, kTall, 16, 0.5f, back ? 0.7f : 1);
        M3dTriangle(m, tip, PyramidPoint(n, a[0], a[1], 0, back ? kBase[1][0] : a[0], back ? kBase[1][1] : a[1], back ? 0.7f : 1),
                    PyramidPoint(n, b[0], b[1], 0, b[0], b[1], back ? 0.7f : 1));
    }
}

/* A point of ring r of a column, `at` of kRound steps round it, 0 in the east, then the front. What faces away from us has the dots of the front. */
static M3dVertex ColumnPoint(int n, int r, int at)
{
    const float turn = 6.2831853f * (float)at / kRound, side = cosf(turn), front = sinf(turn);
    const float *a = kRingOf[r], x = (float)(s_column[n].x + kColumnMid) + a[1] * side, h = s_column[n].ground + 154.5f - a[0];
    const float inside = 0.98f;                                     /* the outermost dots are the ground's already */
    float v = a[0] + a[2] * fabsf(front) * inside;
    /* The foot of one that stands behind another one's top was never drawn: its shaft goes on. */
    for (int k = 0; k < s_columns && r > 2; k++)
        if (s_column[k].x == s_column[n].x && s_column[k].y > s_column[n].y && (float)s_column[n].y + v >= (float)s_column[k].y) v = (float)(s_column[k].y - s_column[n].y) - 1;
    return (M3dVertex){ x, h, (float)s_column[n].y + 154.5f + s_column[n].ground + a[2] * front, (float)(s_column[n].x + kColumnMid) + a[1] * side * inside, (float)s_column[n].y + v, front < -0.01f ? 0.6f : 1 };
}

static void Column(M3dModel *m, int n)
{
    /* The lid, as drawn. */
    const float mx = (float)(s_column[n].x + kColumnMid), mv = (float)s_column[n].y + 14.5f, h = s_column[n].ground + 140, mz = (float)s_column[n].y + 154.5f + s_column[n].ground;
    for (int at = 0; at < kRound; at++) {
        M3dVertex a = ColumnPoint(n, 0, at), b = ColumnPoint(n, 0, at + 1);
        a.v = mv + (a.z - mz) * 0.95f, b.v = mv + (b.z - mz) * 0.95f, a.light = b.light = 1;
        M3dTriangle(m, (M3dVertex){ mx, h, mz, mx, mv, 1 }, a, b);
    }
    /* A step of the shaft is no taller than a tile, or the camera's depth would bend its paint. */
    for (int r = 0; r + 1 < kColumnRings; r++) {
        const int steps = (int)((kRingOf[r + 1][0] - kRingOf[r][0]) / 16) + 1;
        for (int s = 0; s < steps; s++)
            for (int at = 0; at < kRound; at++) {
                M3dVertex q[4] = { ColumnPoint(n, r, at), ColumnPoint(n, r, at + 1), ColumnPoint(n, r + 1, at + 1), ColumnPoint(n, r + 1, at) }, p[4];
                for (int k = 0; k < 4; k++) {
                    const M3dVertex *a = &q[k == 1 || k == 2], *b = &q[k == 1 || k == 2 ? 2 : 3];
                    const float t = (float)(s + (k > 1)) / (float)steps;
                    p[k] = (M3dVertex){ a->x + (b->x - a->x) * t, a->y + (b->y - a->y) * t, a->z + (b->z - a->z) * t, a->u + (b->u - a->u) * t, a->v + (b->v - a->v) * t, a->light };
                }
                M3dQuad(m, p[0], p[1], p[2], p[3]);
            }
    }
    /* What of the flames reaches past the shaft. */
    for (int east = 0; east < 2; east++) {
        const float x0 = mx + (east ? 15.0f : -16.0f - kPastShaft), x1 = x0 + kPastShaft + 1, y = (float)s_column[n].y, z = mz + 4;
        const float up = s_column[n].ground + 154.5f + 4;
        M3dQuad(m, (M3dVertex){ x0, up - kFlamesFrom, z, x0, y + kFlamesFrom, 1 }, (M3dVertex){ x1, up - kFlamesFrom, z, x1, y + kFlamesFrom, 1 },
                (M3dVertex){ x1, up - kFlamesTo, z, x1, y + kFlamesTo, 1 }, (M3dVertex){ x0, up - kFlamesTo, z, x0, y + kFlamesTo, 1 });
    }
}

static void Bush(M3dModel *m, int n)
{
    for (int py = 0; py < kBush; py += 4) for (int px = 0; px < kBush; px += 4)
        M3dQuad(m, BushPoint(n, px, py), BushPoint(n, px + 4, py), BushPoint(n, px + 4, py + 4), BushPoint(n, px, py + 4));
}

void M3dPropsModel(const M3dWorld *w, M3dModel *m, int texture)
{
    const int x1 = w->x + w->view_w, y1 = w->y + w->view_h;
    M3dBeginMesh(m, texture, 0);
    for (int n = 0; n < s_gourds; n++)
        if (s_gourd[n].x < x1 && s_gourd[n].x + kGourd > w->x && s_gourd[n].y < y1 && s_gourd[n].y + kGourd > w->y) {
            const float x = (float)s_gourd[n].x, y = (float)s_gourd[n].y, ground = s_gourd[n].ground;
            if (s_gourd[n].body == kChestBody) Chest(m, x, y, ground); else Round(m, x, y, ground, s_gourd[n].rows);
        }
    for (int n = 0; n < s_bushes; n++)
        if (s_bush[n].x < x1 && s_bush[n].x + kBush > w->x && s_bush[n].y < y1 && s_bush[n].y + kBush > w->y) Bush(m, n);
    for (int n = 0; n < s_pyramids; n++)
        if (s_pyramid[n].x < x1 && s_pyramid[n].x + kPyramid > w->x && s_pyramid[n].y < y1 && s_pyramid[n].y + kPyramid > w->y) Pyramid(m, n);
    for (int n = 0; n < s_columns; n++)
        if (s_column[n].x < x1 && s_column[n].x + 64 > w->x && s_column[n].y < y1 && s_column[n].y + kColumnTall > w->y) Column(m, n);
    for (int n = 0; n < s_ferns; n++)
        if (s_fern[n].x < x1 && s_fern[n].x + 48 > w->x && s_fern[n].y < y1 && s_fern[n].y + 48 > w->y) Fern(m, n);
    for (int n = 0; n < s_crystals; n++)
        if (s_crystal[n].x < x1 && s_crystal[n].x + 32 > w->x && s_crystal[n].y < y1 && s_crystal[n].y + s_crystal[n].tall > w->y) Crystal(m, n);
    for (int n = 0; n < s_flowers; n++) {
        const float u0 = s_flower[n].x0, u1 = s_flower[n].x1, v0 = s_flower[n].y0, v1 = s_flower[n].y1, h = s_flower[n].ground, z = v1 + h + 1, tall = v1 - v0 + 1;
        if (u0 >= (float)x1 || u1 <= (float)w->x || v0 >= (float)y1 || v1 <= (float)w->y) continue;
        M3dQuad(m, (M3dVertex){ u0, h + tall, z, u0, v0, 1 }, (M3dVertex){ u1, h + tall, z, u1, v0, 1 }, (M3dVertex){ u1, h + 1, z, u1, v1, 1 }, (M3dVertex){ u0, h + 1, z, u0, v1, 1 });
    }
}
