/*
 * 3D maps, panels (docs/renderer/panels.md): pieces of the drawing, cut out exactly along an outline, each on a plane of its own.
 *
 * The room's two sheets are nets with a knot every four pixels. That bends a painted person like a cloth over the counter, and gives a
 * slanted edge steps. A panel has the outline's own corners and one plane, so its edges are straight and it cannot bend.
 */
#include "soe_maps3d_panel.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { kMaxPanels = 1024, kMaxCorners = 128, kPieces = 512 };
enum { kColumn = 100 };          /* a bow above it: a column, round from side to side only */
#define kSpan 16.0f              /* no edge is longer: the camera's depth bends a long one */

static M3dPanel s_panel[kMaxPanels];
static int16_t s_corner[kPieces][2];      /* outlines found here, not described */
static int s_panels, s_corners;
static uint8_t *s_dot;           /* per dot of the room: 1 BG1's, 2 BG2's belongs to a panel, 4 to an animal or a person, 8 both to a plane */
static size_t s_dots;

static int Inside(const M3dPanel *p, float x, float y)
{
    int in = 0;
    for (int i = 0, j = p->points - 1; i < p->points; j = i++) {
        const float xi = p->point[i * 2], yi = p->point[i * 2 + 1], xj = p->point[j * 2], yj = p->point[j * 2 + 1];
        if ((yi > y) != (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi) in = !in;
    }
    return in;
}

static void Bounds(const M3dPanel *p, int box[4])
{
    box[0] = box[1] = 1 << 20, box[2] = box[3] = -(1 << 20);
    for (int i = 0; i < p->points * 2; i++) {
        const int v = p->point[i], k = i & 1;
        if (v < box[k]) box[k] = v;
        if (v > box[k + 2]) box[k + 2] = v;
    }
}

/* Every animal and person the room's tiles name, as one upright card. It stands where its lowest row was before: a seller's feet are hidden
 * behind the counter, and what is seen of them begins at its top. */
static void Creatures(M3dWorld *w, const uint16_t *vram, uint32_t tiles1)
{
    const int cw = w->cells_w, cells = cw * w->cells_h, gw = w->nodes_w;
    uint8_t *left = calloc((size_t)cells, 1);
    int *todo = malloc((size_t)cells * sizeof *todo);
    for (int c = 0; left && todo && c < cells; c++)
        for (int k = 0; k < 16 && !left[c]; k++) { const int i = (c / cw * 4 + (k >> 2)) * gw + c % cw * 4 + (k & 3); left[c] = w->over[i] == kM3dCreature && !(w->marks[i] & kM3dBeam) && !(w->edges && w->edged[i] & 1); }      /* a lifting beam's plate shares a graphic, a corner of the volcano's rock too */
    for (int c = 0; left && todo && c < cells; c++) {
        if (!left[c] || s_panels == kMaxPanels || s_corners + 4 > kPieces) continue;
        int end = 1, x0 = cw, y0 = w->cells_h, x1 = 0, y1 = 0, row = -1;
        todo[0] = c, left[c] = 0;
        for (int n = 0; n < end; n++) {
            const int at = todo[n], x = at % cw, y = at / cw;
            x0 = x < x0 ? x : x0, x1 = x > x1 ? x : x1, y0 = y < y0 ? y : y0, y1 = y > y1 ? y : y1;
            for (int k = 0; k < 4; k++) {
                const int nx = x + (k == 0) - (k == 1), ny = y + (k == 2) - (k == 3), to = ny * cw + nx;
                if (nx >= 0 && ny >= 0 && nx < cw && ny < w->cells_h && left[to]) left[to] = 0, todo[end++] = to;
            }
        }
        for (int y = y1 * 16 + 15; y >= y0 * 16 && row < 0; y--)
            for (int x = x0 * 16; x < x1 * 16 + 16 && row < 0; x++) if (M3dWorldDot(vram, tiles1, w->bg1[(y >> 4) * cw + (x >> 4)], x & 15, y & 15)) row = y;
        if (row < 0) continue;
        float base = INFINITY;
        for (int x = x0 * 4; x <= x1 * 4 + 3; x++) {
            const int i = row / kM3dNode * gw + x;
            if (w->over[i] == kM3dCreature) base = fminf(base, w->high[i]);
        }
        if (base == INFINITY) continue;
        const int16_t box[4][2] = { { (int16_t)(x0 * 16), (int16_t)(y0 * 16) }, { (int16_t)(x1 * 16 + 16), (int16_t)(y0 * 16) },
                                    { (int16_t)(x1 * 16 + 16), (int16_t)(y1 * 16 + 16) }, { (int16_t)(x0 * 16), (int16_t)(y1 * 16 + 16) } };
        memcpy(s_corner[s_corners], box, sizeof box);
        s_panel[s_panels++] = (M3dPanel){ .layers = 1, .points = 4, .point = s_corner[s_corners], .at = { 0, (float)row + 1, base }, .up = { 0, -1 } };
        s_corners += 4;
    }
    free(left), free(todo);
}

void M3dPanelsFind(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1)
{
    const size_t dots = (size_t)w->w * (size_t)w->h;
    s_panels = s_corners = 0;
    if (w->apart || w->veil) return;
    M3dPanel p;
    for (int next = 0; w->described && s_panels < kMaxPanels && M3dShapePanel(room, &next, &p);) if (p.points >= 3 && p.points <= kMaxCorners) s_panel[s_panels++] = p;
    if (!w->described) Creatures(w, vram, tiles1);
    if (!s_panels) return;
    if (dots > s_dots) free(s_dot), s_dot = malloc(dots), s_dots = s_dot ? dots : 0;
    if (!s_dot) { s_panels = 0; return; }
    memset(s_dot, 0, dots);
    for (int n = 0; n < s_panels; n++) {
        int b[4];
        Bounds(&s_panel[n], b);
        for (int y = b[1] > 0 ? b[1] : 0; y < b[3] && y < w->h; y++)
            for (int x = b[0] > 0 ? b[0] : 0; x < b[2] && x < w->w; x++)
                if (Inside(&s_panel[n], (float)x + 0.5f, (float)y + 0.5f)) s_dot[(size_t)y * (size_t)w->w + (size_t)x] |= (uint8_t)(s_panel[n].plane ? 8 : s_panel[n].layers | (s_panel[n].alive ? 4 : 0));
    }
}

int M3dPanelDot(const M3dWorld *w, int x, int y, int over)
{
    return s_panels && s_dot[(size_t)y * (size_t)w->w + (size_t)x] & (over ? 1 : 2);
}

int M3dPlaneDot(const M3dWorld *w, int x, int y) { return s_panels && s_dot[(size_t)y * (size_t)w->w + (size_t)x] & 8; }

int M3dPanelsPlane(void)
{
    int planes = 0;
    for (int n = 0; n < s_panels; n++) planes += s_panel[n].plane;
    return planes;
}

int M3dPanelUnder(const M3dWorld *w, int x, int y, const uint16_t *vram, uint32_t tiles1)
{
    static const int kBeside[8][2] = { { 16, 0 }, { -16, 0 }, { 32, 0 }, { -32, 0 }, { 0, 16 }, { 0, -16 }, { 48, 0 }, { -48, 0 } };
    const int node = y / kM3dNode * w->nodes_w + x / kM3dNode;
    if (!w->described || !(s_dot[(size_t)y * (size_t)w->w + (size_t)x] & 4) || isnan(w->said[1][node]) || w->high[node] < w->low[node] + 8) return 0;
    /* A sheet that stands where the card does, or nearer, would cover it. */
    for (int n = 0; n < s_panels; n++) {
        const M3dPanel *p = &s_panel[n];
        if (p->alive && Inside(p, (float)x + 0.5f, (float)y + 0.5f) && w->high[node] > p->at[2] + ((float)x - p->at[0]) * p->up[0] + ((float)y - p->at[1]) * p->up[1] - 8) return 0;
    }
    for (int k = 0; k < 8; k++) {
        const int at = x + kBeside[k][0], row = y + kBeside[k][1], n = row / kM3dNode * w->nodes_w + at / kM3dNode;
        if (at < 0 || row < 0 || at >= w->w || row >= w->h || s_dot[(size_t)row * (size_t)w->w + (size_t)at] || fabsf(w->high[n] - w->high[node]) > 24) continue;
        const int dot = M3dWorldDot(vram, tiles1, w->bg1[(row >> 4) * w->cells_w + (at >> 4)], at & 15, row & 15);
        if (dot) return dot;
    }
    return 0;
}

/* A place of the drawing on its panel. What bows comes towards the viewer: seen as the game shows it, nothing moves. */
static M3dVertex On(const M3dPanel *p, const int box[4], float x, float y)
{
    float h = p->at[2] + (x - p->at[0]) * p->up[0] + (y - p->at[1]) * p->up[1];
    if (p->bow) {
        const float dx = (2 * x - (float)(box[0] + box[2])) / (float)(box[2] - box[0]), dy = (2 * y - (float)(box[1] + box[3])) / (float)(box[3] - box[1]);
        h += p->bow > kColumn ? (float)(p->bow - kColumn) * sqrtf(fmaxf(0, 1 - dx * dx)) : (float)p->bow * sqrtf(fmaxf(0, 1 - dx * dx - dy * dy));
    }
    return (M3dVertex){ x, h, y + h, x, y, 1 };
}

/* A triangle in pieces: its longest edge is halved until none is long. Neighbours halve a shared edge at the same place. */
static void Piece(M3dModel *m, const M3dPanel *p, const int box[4], float ax, float ay, float bx, float by, float cx, float cy)
{
    const float ab = hypotf(ax - bx, ay - by), bc = hypotf(bx - cx, by - cy), ca = hypotf(cx - ax, cy - ay), most = fmaxf(ab, fmaxf(bc, ca));
    if (most <= (p->bow ? kSpan / 2 : kSpan)) { M3dTriangle(m, On(p, box, ax, ay), On(p, box, bx, by), On(p, box, cx, cy)); return; }
    if (most > ab && most == bc) { Piece(m, p, box, bx, by, cx, cy, ax, ay); return; }
    if (most > ab) { Piece(m, p, box, cx, cy, ax, ay, bx, by); return; }
    const float mx = (ax + bx) / 2, my = (ay + by) / 2;
    Piece(m, p, box, ax, ay, mx, my, cx, cy);
    Piece(m, p, box, mx, my, bx, by, cx, cy);
}

static float Turn(const int16_t *a, const int16_t *b, const int16_t *c) { return (float)(b[0] - a[0]) * (float)(c[1] - a[1]) - (float)(b[1] - a[1]) * (float)(c[0] - a[0]); }

/* The outline in triangles, ear by ear. */
static void Cut(M3dModel *m, const M3dPanel *p, const int box[4])
{
    int at[kMaxCorners], n = p->points;
    float area = 0;
    for (int i = 0; i < n; i++) {
        const int16_t *a = p->point + i * 2, *b = p->point + (i + 1) % n * 2;
        at[i] = i, area += (float)a[0] * b[1] - (float)b[0] * a[1];
    }
    const float way = area < 0 ? -1.0f : 1.0f;
    for (int i = 0, idle = 0; n >= 3 && idle <= n; ) {
        const int16_t *a = p->point + at[i % n] * 2, *b = p->point + at[(i + 1) % n] * 2, *c = p->point + at[(i + 2) % n] * 2;
        const float turn = Turn(a, b, c) * way;
        int ear = turn >= 0;
        for (int k = 0; ear && turn > 0 && k < n; k++) {
            const int16_t *q = p->point + at[k] * 2;
            if ((q[0] == a[0] && q[1] == a[1]) || (q[0] == b[0] && q[1] == b[1]) || (q[0] == c[0] && q[1] == c[1])) continue;
            ear = !(Turn(a, b, q) * way >= 0 && Turn(b, c, q) * way >= 0 && Turn(c, a, q) * way >= 0);
        }
        if (!ear) { i++, idle++; continue; }
        if (turn > 0) Piece(m, p, box, a[0], a[1], b[0], b[1], c[0], c[1]);
        const int gone = (i + 1) % n;
        memmove(at + gone, at + gone + 1, (size_t)(n - gone - 1) * sizeof *at);
        n--, idle = 0, i = 0;
    }
}

void M3dPanelsModel(const M3dWorld *w, M3dModel *m, int texture, int plane)
{
    if (!s_panels) return;
    M3dBeginMesh(m, texture, 0);
    for (int n = 0; n < s_panels; n++) {
        int b[4];
        if (s_panel[n].plane != plane) continue;
        Bounds(&s_panel[n], b);
        if (b[0] < w->x + w->view_w && b[2] > w->x && b[1] < w->y + w->view_h && b[3] > w->y) Cut(m, &s_panel[n], b);
    }
}

void M3dBacksModel(const M3dWorld *w, M3dModel *m, int texture, float tall)
{
    float v[6];
    if (w->flat || !w->face.n || !s_panels) return;
    M3dBeginMesh(m, texture, 0);
    for (int next = 0, kind; (kind = M3dShapeBack(w->room, &next, v)) != 0;) {
        if (kind == 2) {
            const float n = ceilf(fabsf(v[3] - v[1]) / kSpan);
            for (int i = 0; i < (int)n; i++) {
                const float a = (float)i / n, b = (float)(i + 1) / n, y0 = v[1] + (v[3] - v[1]) * a, y1 = v[1] + (v[3] - v[1]) * b, h0 = v[2] + (v[4] - v[2]) * a, h1 = v[2] + (v[4] - v[2]) * b;
                M3dQuad(m, (M3dVertex){ v[0], h0, y0 + h0, fmodf(y0, 64), tall - v[5], 0.7f }, (M3dVertex){ v[0], h1, y1 + h1, fmodf(y0, 64) + y1 - y0, tall - v[5], 0.7f },
                        (M3dVertex){ v[0], h1 - v[5], y1 + h1, fmodf(y0, 64) + y1 - y0, tall, 0.7f }, (M3dVertex){ v[0], h0 - v[5], y0 + h0, fmodf(y0, 64), tall, 0.7f });
            }
            continue;
        }
        if (v[0] >= (float)(w->x + w->view_w) || v[1] <= (float)w->x || v[2] >= (float)(w->y + w->view_h) || v[2] + v[3] <= (float)w->y) continue;
        for (float x = v[0]; x < v[1]; x += kSpan)
            for (float e = v[4]; e < v[3]; e += kSpan) {
                const float x1 = fminf(x + kSpan, v[1]), e1 = fminf(e + kSpan, v[3]), z = v[2] + v[3], u = fmodf(x, 64), u1 = u + x1 - x;
                M3dQuad(m, (M3dVertex){ x, e1, z, u, tall - e1, 0.7f }, (M3dVertex){ x1, e1, z, u1, tall - e1, 0.7f },
                        (M3dVertex){ x1, e, z, u1, tall - e, 0.7f }, (M3dVertex){ x, e, z, u, tall - e, 0.7f });
            }
    }
}
