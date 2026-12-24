/*
 * 3D maps: rooms of bare rock, read off their paint (docs/renderer/terraces.md, "By light"). A desert between plateaus, Bugmuck: rock has a palette of
 * its own, its tops are light and even, its faces dark, loose stones a mixture of both. So the paint says where a plateau ends and its wall begins,
 * dot by dot, where the collision only knows squares and triangles. How high a floor lies comes from the lines of soe_maps3d_rough.inc and from where
 * one can walk (soe_maps3d_terrace.c); how high a top nobody reaches lies, from the wall below it.
 */
#include "soe_maps3d_world.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kGround, kTop, kFace, kLoose, kOther, kRim };      /* Other: neither rock nor ground (the giant's hide): not this file's business; Rim: Walls */
enum { kFew = 48, kSpeck = 6, kNarrow = 7, kBit = 12, kHole = 100 };        /* nodes: a light patch in a face; a dark one in a top; a ridge; a bit of ground among stones; a hole */
/* Against the ground one walks on: the room fades in while it is measured. */
#define kLight 0.86f             /* brightness from which rock is a top */
#define kMixed 0.38f             /* its spread from which it is loose stones */
#define kNobody 1e6f

typedef struct Stone {
    M3dWorld *w;
    int gw, gh, n;
    uint8_t *is, *below, *thing;      /* per node: what one sees, things aside; what BG2 paints; a thing on BG1 is drawn here */
    float *at;                        /* how high it lies */
    int *todo;
    int apart;                        /* no ground lies on this room's rock: wherever they meet is an edge */
} Stone;

static int Near(const Stone *s, int i, int d)
{
    const int x = i % s->gw;
    return d == 0 ? (x ? i - 1 : -1) : d == 1 ? (x + 1 < s->gw ? i + 1 : -1) : d == 2 ? i - s->gw : i + s->gw < s->n ? i + s->gw : -1;
}

/* What a layer, or both, paint. `rocks` and `grounds` are palettes as bits. */
static void Read(Stone *s, int rocks, int grounds, const uint16_t *vram, const uint32_t tiles[2], const uint16_t *cgram, int seen, uint8_t *out)
{
    const M3dWorld *w = s->w;
    float *sum = calloc((size_t)s->n, sizeof *sum), *two = calloc((size_t)s->n, sizeof *two);
    int *dots = calloc((size_t)s->n, sizeof *dots);
    for (int i = 0; sum && two && dots && i < s->n; i++) {
        const int x = i % s->gw, y = i / s->gw, cell = (y >> 2) * w->cells_w + (x >> 2);
        int things = 0, ground = 0;
        for (int k = 0; k < 16; k++) {
            const int px = (x & 3) * 4 + (k & 3), py = (y & 3) * 4 + (k >> 2);
            int dot = seen ? M3dWorldDot(vram, tiles[0], w->bg1[cell], px, py) : 0;
            const int own = dot && (rocks | grounds) >> (dot >> 4) & 1;
            things += dot && !own;
            if (!own) dot = M3dWorldDot(vram, tiles[1], w->bg2[cell], px, py);
            if (!dot) continue;
            const float g = (float)(cgram[dot] >> 5 & 31);
            if (rocks >> (dot >> 4) & 1) sum[i] += g, two[i] += g * g, dots[i]++;
            else ground += grounds >> (dot >> 4) & 1;
        }
        out[i] = dots[i] >= 8 ? kTop : ground || !things ? kGround : kOther;
        if (seen) s->thing[i] = things > 0 && w->cover[i];
    }
    float plain = 0, all = 0.001f;
    for (int i = 0; sum && two && dots && i < s->n; i++) if (dots[i] == 16 && w->walk[i] && !w->cover[i]) plain += sum[i], all += 16;
    plain /= all;
    /* Where one can walk through the walls too, the darker half of that is wall. */
    if (s->apart && sum && two && dots) {
        float light = 0, some = 0.001f;
        for (int i = 0; i < s->n; i++) if (dots[i] == 16 && w->walk[i] && !w->cover[i] && sum[i] > 16 * plain) light += sum[i], some += 16;
        plain = light / some;
    }
    for (int i = 0; sum && two && dots && i < s->n; i++) {
        if (out[i] != kTop) continue;
        float a = 0, b = 0, c = 0;
        for (int k = 0; k < 9; k++) {
            const int x = i % s->gw + k % 3 - 1, y = i / s->gw + k / 3 - 1, o = y * s->gw + x;
            if (x >= 0 && y >= 0 && x < s->gw && y < s->gh && dots[o] >= 8) a += sum[o], b += two[o], c += (float)dots[o];
        }
        a /= c, b = b / c - a * a;
        out[i] = a < kLight * plain ? kFace : b > kMixed * kMixed * plain * plain ? kLoose : kTop;
    }
    free(sum), free(two), free(dots);
}

/* A light strip in a face is face, a dark speck in a top is top: what lies all round it decides. */
static void Clean(Stone *s, uint8_t *is, int what, int into, int most)
{
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (int start = 0; seen && start < s->n; start++) {
        if (seen[start] || is[start] != what) continue;
        int end = 1, edge = 0, same = 0, stood = 0;
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++) {
            stood += s->w->walk[s->todo[k]] && !M3dBehindRim(s->w, s->todo[k]);
            for (int d = 0; d < 4; d++) {
                const int o = Near(s, s->todo[k], d);
                if (o < 0) continue;
                if (is[o] != what) edge++, same += is[o] == into;
                else if (!seen[o]) seen[o] = 1, s->todo[end++] = o;
            }
        }
        /* A bit of ground or rock among the other is what lies there: stones. */
        const int bit = what == kGround || (what == kTop && into == kGround);
        if (end <= most && (bit ? what == kGround || same * 4 > edge * 3 : same * (what == kTop ? 4 : 2) > edge && (what != kTop || stood * 2 < end))) for (int k = 0; k < end; k++) is[s->todo[k]] = (uint8_t)(bit ? kLoose : into);
    }
    free(seen);
}

/* The lit ridges of a face are as light as a top, and hang together with it. They are narrow, with face on both sides. */
static void Ridges(const Stone *s, uint8_t *is)
{
    for (int y = 0; y < s->gh; y++)
        for (int x = 1; x < s->gw; x++) {
            const int row = y * s->gw;
            if (is[row + x] != kTop || is[row + x - 1] != kFace) continue;
            int end = x;
            while (end < s->gw && is[row + end] == kTop) end++;
            if (end < s->gw && end - x < kNarrow && is[row + end] == kFace) memset(is + row + x, kFace, (size_t)(end - x));
            x = end;
        }
}

/* Where a thing is painted on BG2 the rock below it is not to be seen: a hole of ground in rock takes the kind of most of what lies round it. */
static void Holes(Stone *s, uint8_t *is)
{
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (int start = 0; seen && start < s->n; start++) {
        if (seen[start] || is[start] != kGround) continue;
        int end = 1, round[2] = { 0 };
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++)
            for (int d = 0; d < 4; d++) {
                const int o = Near(s, s->todo[k], d);
                if (o < 0) continue;
                if (is[o] == kGround) { if (!seen[o]) seen[o] = 1, s->todo[end++] = o; }
                else round[is[o] == kTop]++;
            }
        if (end <= kHole) for (int k = 0; k < end; k++) is[s->todo[k]] = round[1] > round[0] ? kTop : kFace;
    }
    free(seen);
}

static int Stood(const Stone *s, int i) { return s->w->walk[i] && !M3dBehindRim(s->w, i) && (s->is[i] == kGround || s->is[i] == kTop); }

/* A patch of one kind whose height nobody knows takes the height most of its columns tell: that of the floor that goes on south of it, or a cliff more
 * for each cliff's height of wall below it. */
static void Patches(Stone *s, int what, float tall)
{
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (int start = 0; seen && start < s->n; start++) {
        if (seen[start] || s->is[start] != what || s->at[start] < kNobody) continue;
        enum { kSteps = 12 };
        int end = 1, vote[kSteps] = { 0 }, beside[kSteps] = { 0 };
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++) {
            const int i = s->todo[k];
            for (int d = 0; d < 4; d++) {
                const int o = Near(s, i, d);
                if (o < 0) continue;
                if (s->is[o] == what && s->at[o] >= kNobody) { if (!seen[o]) seen[o] = 1, s->todo[end++] = o; continue; }
                if (s->at[o] < kNobody && s->is[o] != kFace) beside[(int)M3dClamp(s->at[o] / tall * 2 + 0.5f, 0, kSteps - 1)] += d == 3 ? 4 : 1;
                if (d != 3 || s->is[o] != kFace) continue;
                int foot = o, rows = 0;
                while (foot < s->n && s->is[foot] == kFace) foot += s->gw, rows++;
                while (foot < s->n && s->is[foot] == kLoose) foot += s->gw;       /* stones at its foot */
                if (foot >= s->n || s->at[foot] >= kNobody || rows * kM3dNode < tall / 3) continue;
                const float up = rows * kM3dNode > 2.2f * tall ? 2 : 1;
                vote[(int)M3dClamp((s->at[foot] / tall + up) * 2 + 0.5f, 0, kSteps - 1)]++;
            }
        }
        int best = -1;
        /* Ground lies as high as what is beside it; a rock is told by its walls first. */
        for (int k = 0; k < kSteps && what == kTop; k++) if (vote[k] * 3 >= 6 && (best < 0 || vote[k] > vote[best])) best = k;
        const int walls = best < 0 ? 0 : vote[best];
        int round = -1;
        for (int k = 0; k < kSteps; k++) if (beside[k] && (round < 0 || beside[k] > beside[round])) round = k;
        /* A rim of a floor one walks on: it is that floor, although it hangs over the wall. */
        if (best < 0 || (round >= 0 && (end <= kFew || (end < 600 && beside[round] > 3 * walls)))) best = round >= 0 ? round : best;
        if (best < 0) continue;
        for (int k = 0; k < end; k++) s->at[s->todo[k]] = (float)best / 2 * tall;
    }
    free(seen);
}

/* Loose stones lie on the lowest ground they touch. */
static void Loose(Stone *s)
{
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (int start = 0; seen && start < s->n; start++) {
        if (seen[start] || s->is[start] != kLoose) continue;
        int end = 1;
        float low = kNobody;
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++)
            for (int d = 0; d < 4; d++) {
                const int o = Near(s, s->todo[k], d);
                if (o < 0) continue;
                if (s->is[o] == kLoose) { if (!seen[o]) seen[o] = 1, s->todo[end++] = o; }
                else if (s->is[o] != kFace && (s->is[o] != kTop || d == 3)) low = fminf(low, s->at[o]);
            }
        /* Loose stones with no floor beside or below them hang in a wall: they are a piece of it. */
        if (low >= kNobody) { for (int k = 0; k < end; k++) s->is[s->todo[k]] = kFace; continue; }
        for (int k = 0; k < end; k++) s->at[s->todo[k]] = low < kNobody ? low : 0;
    }
    free(seen);
}

/* The highest floor beside a column of wall, from row `a` to row `b`. */
static float Beside(const Stone *s, int x, int a, int b)
{
    float most = -1;
    for (int y = a; y <= b; y++)
        for (int d = -1; d <= 1; d += 2) {
            int n = x + d;
            while (n >= 0 && n < s->gw && (s->is[y * s->gw + n] == kFace || s->is[y * s->gw + n] == kRim)) n += d;
            if (n >= 0 && n < s->gw && s->at[y * s->gw + n] < kNobody) most = fmaxf(most, s->at[y * s->gw + n]);
        }
    return most < 0 ? kNobody : most;
}

/* A wall stands upright on what is south of it and ends at the top north of it. Painted a little too short or too long for that, it is stretched. */
static void Walls(Stone *s, float tall)
{
    const int gw = s->gw;
    for (int x = 0; x < gw; x++)
        for (int y = s->gh - 1; y >= 0; y--) {
            const int i = y * gw + x;
            if (s->is[i] != kFace) continue;
            int top = y;
            while (top >= 0 && s->is[top * gw + x] == kFace) top--;
            const float base = i + gw < s->n && s->at[i + gw] < kNobody ? s->at[i + gw] : 0;
            float cap = top >= 0 && s->is[top * gw + x] == kTop && s->at[top * gw + x] < kNobody ? s->at[top * gw + x] : base + tall;
            /* No top north of it: the side of a rock. It is as tall as the highest floor beside it, and where it stands on that very
             * floor it is painted on the rim: the side below it is drawn. */
            if (top < 0 || s->is[top * gw + x] != kTop) cap = Beside(s, x, top + 1, y);
            if (cap >= kNobody) cap = base + tall;
            if (cap <= base) {
                for (int r = y; r > top; r--) s->at[r * gw + x] = base, s->is[r * gw + x] = kRim;
                y = top + 1;
                continue;
            }
            const float rows = (float)((y - top) * kM3dNode), fit = (cap - base) / rows, up = fit > 0.7f && fit < 1.4f ? fit : 1;
            for (int r = y; r > top; r--) s->at[r * gw + x] = fminf(cap, base + up * (float)((y + 1 - r) * kM3dNode));
            y = top + 1;
        }
}

/* What stands on the ground (a dry bush, a skull): upright on its lowest row. A mass of bushes is no single thing: each column by itself. */
static void Things(Stone *s, uint8_t *hangs)
{
    M3dWorld *w = s->w;
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (int start = 0; seen && start < s->n; start++) {
        if (seen[start] || !s->thing[start]) continue;
        int end = 1, x0 = s->gw, x1 = 0, foot = 0;
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++) {
            const int i = s->todo[k];
            x0 = i % s->gw < x0 ? i % s->gw : x0, x1 = i % s->gw > x1 ? i % s->gw : x1, foot = i / s->gw > foot ? i / s->gw : foot;
            for (int d = 0; d < 4; d++) { const int o = Near(s, i, d); if (o >= 0 && s->thing[o] && !seen[o]) seen[o] = 1, s->todo[end++] = o; }
        }
        for (int k = 0; k < end; k++) {
            const int i = s->todo[k], x = i % s->gw, y = i / s->gw;
            int f = foot;
            if (x1 - x0 >= 16) for (f = y; (f + 1) * s->gw + x < s->n && s->thing[(f + 1) * s->gw + x]; ) f++;
            const int on = (f + 1 < s->gh ? f + 1 : f) * s->gw + x, here = f * s->gw + x;
            float base = s->at[on] < kNobody ? s->at[on] : s->at[here] < kNobody ? s->at[here] : 0;
            /* In front of a rock it hides the rock's top, and stands on the ground it hides too. */
            for (int r = y; r <= f; r++) if (s->is[r * s->gw + x] == kGround || s->is[r * s->gw + x] == kLoose) base = fminf(base, s->at[r * s->gw + x]);
            w->high[i] = fmaxf(w->low[i], base + fminf(48, (float)((f + 1 - y) * kM3dNode))), w->edged[i] = 2, hangs[i] = kM3dFree;
        }
    }
    free(seen);
}

/* Where no ground lies on rock, a top a line names has that height as far as it goes. What one walks on and what one does not are two: often
 * nothing is painted between them. */
static void Named(Stone *s, int room)
{
    int next = 0;
    uint8_t *seen = calloc((size_t)s->n, 1);
    for (const M3dRough *l; seen && (l = M3dRoughOf(room, &next));) {
        const int start = l->y0 / kM3dNode * s->gw + l->x0 / kM3dNode;
        if (l->kind != kRoughLevel || start >= s->n || s->is[start] != kTop || seen[start]) continue;
        int end = 1;
        s->todo[0] = start, seen[start] = 1;
        for (int k = 0; k < end; k++)
            for (int d = 0; d < 4; d++) { const int o = Near(s, s->todo[k], d); if (o >= 0 && s->is[o] == kTop && s->w->walk[o] == s->w->walk[start] && !seen[o]) seen[o] = 1, s->todo[end++] = o; }
        for (int k = 0; k < end; k++) s->at[s->todo[k]] = l->v;
    }
    free(seen);
}

static const M3dRough *LineOf(int room)
{
    int next = 0;
    const M3dRough *line = NULL;
    for (const M3dRough *l; (l = M3dRoughOf(room, &next));) if (l->kind == kRoughStone) line = l;
    return line;
}

static void Drop(Stone *s) { free(s->is), free(s->below), free(s->thing), free(s->at), free(s->todo); }

static int Begin(Stone *s, M3dWorld *w, const M3dRough *line, const uint16_t *vram, const uint32_t tiles[2], const uint16_t *cgram)
{
    const size_t n = (size_t)(w->nodes_w * w->nodes_h);
    *s = (Stone){ w, w->nodes_w, w->nodes_h, (int)n, calloc(n, 1), calloc(n, 1), calloc(n, 1), malloc(n * sizeof(float)), malloc(n * sizeof(int)), line->x1 == 2 };
    if (!s->is || !s->below || !s->thing || !s->at || !s->todo) { Drop(s); return 0; }
    Read(s, line->x0, line->y0, vram, tiles, cgram, 0, s->below), Read(s, line->x0, line->y0, vram, tiles, cgram, 1, s->is);
    for (int k = 0; k < 2; k++) {
        uint8_t *is = k ? s->is : s->below;
        if (s->apart) Holes(s, is);
        Ridges(s, is);
        Clean(s, is, kTop, kFace, kFew), Clean(s, is, kLoose, kFace, kFew), Clean(s, is, kLoose, kTop, kSpeck), Clean(s, is, kFace, kTop, kSpeck), Clean(s, is, kFace, kLoose, kFew), Clean(s, is, kTop, kLoose, kFew);
        Clean(s, is, kGround, kLoose, kBit), Clean(s, is, kTop, kGround, kBit);
    }
    return 1;
}

/* Before the floors are found: where BG1's rock ends beside ground, a rim hangs over it, and no floor goes on across it (`w->rim`: another number is
 * another side). What the collision says there is not enough: at some rims it lets both sides pass. */
void M3dStoneRims(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram)
{
    const M3dRough *line = LineOf(room);
    Stone s;
    memset(w->rim, 0, (size_t)(w->nodes_w * w->nodes_h));
    if (!line || w->apart || !Begin(&s, w, line, vram, (uint32_t[2]){ tiles1, tiles2 }, cgram)) return;
    const int apart = s.apart;
    for (int i = 0; i < s.n; i++)
        w->rim[i] = s.is[i] == kGround ? 1 : s.is[i] == kTop ? apart || (w->cover[i] && !s.thing[i]) ? 2 : 3 : s.is[i] == kFace ? 4 : apart ? 1 : 0;
    Drop(&s);
}

int M3dStone(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram, uint8_t *hangs)
{
    const M3dRough *line = LineOf(room);
    Stone s;
    if (!line || w->apart) return 0;
    const float tall = line->v;
    const int good = Begin(&s, w, line, vram, (uint32_t[2]){ tiles1, tiles2 }, cgram);
    if (good) {
        for (int i = 0; i < s.n; i++) {
            const M3dRough *ramp = M3dRampAt(room, i % s.gw, i / s.gw);
            if (ramp && s.is[i] == kFace) s.is[i] = kGround;       /* painted steps */
            s.at[i] = (Stood(&s, i) && !(s.apart && s.is[i] == kTop && w->level[i] < tall / 2)) || ramp ? w->level[i] : kNobody;
        }
        if (s.apart) Named(&s, room);
        for (int turn = 0; turn < 3; turn++) Patches(&s, kGround, tall), Patches(&s, kTop, tall);
        Loose(&s);
        for (int i = 0; i < s.n; i++) if (s.is[i] == kOther) s.at[i] = 0;
        for (int i = 0; i < s.n; i++) if (s.at[i] >= kNobody && s.is[i] != kFace) s.at[i] = tall;
        Walls(&s, tall);
        for (int i = 0; i < s.n; i++) {
            const int hidden = w->cover[i] && s.is[i] != s.below[i];
            const float under = w->walk[i] ? w->level[i] : 0;
            w->edged[i] = s.is[i] == kFace ? 1 : s.is[i] == kTop || s.is[i] == kRim ? 3 : 0;
            w->high[i] = s.at[i], w->low[i] = hidden && s.below[i] == kGround ? fminf(under, s.at[i]) : s.at[i], hangs[i] = 0;
            if (!w->walk[i] || (s.apart && s.is[i] == kTop)) w->level[i] = s.is[i] == kFace ? w->low[i] : s.at[i];
        }
        Things(&s, hangs);
        w->edges = 2;
        Drop(&s);
    }
    return good;
}
