/*
 * 3D maps, debugging: the bones of a room (docs/renderer/bones.md). A room's model is some ten thousand small squares; its shape is
 * the few lines where they do not go on straight. Found once per model:
 *
 *   weld       corners at one place become one, whichever sheet they belong to
 *   edges      an edge is a line of the shape where a surface that meets it does not go on past it, with the same corners or with
 *              others (Goes): a fold, a rim, the foot of a wall; or where a round body turns away from the camera: its outline
 *   chains     such edges in a row become a few straight lines: the nodes' little steps go, a diagonal is one line
 *   rings      where a surface that climbs crosses a multiple of a tile's height
 *   grid       the cells' borders on everything one could walk on
 *
 *   faults     what is wrong with the net itself: a tear in the ground, and a jump, where neighbouring corners are pulled so far apart in
 *              height that the paint between them is smeared
 *
 * What lies behind something is drawn too, dashed and dim, as in a construction drawing.
 */
#include "soe_maps3d_bones.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { kCell = 16, kMeet = 4 /* triangles remembered per edge */ };
typedef enum { kLineGrid, kLineRing, kLineBone, kLineJump, kLineTear } LineKind;
typedef struct Point { float x, y, z; } Point;
typedef struct Line { Point a, b; uint8_t kind, surface, strong; } Line;      /* strong: of a jump, how many pixels */
typedef struct Edge { int a, b, next, count, tri[kMeet]; uint8_t is, grid; } Edge;      /* is: a line of the shape, by the surface it belongs to */

static const float kWeld = 2.5f;       /* corners of two sheets that lie this near above each other are one */
static const float kStraight = 0.8f;   /* cosine: a surface that bends by less goes on */
static const float kFlush = 4.0f;      /* a step this small in level ground is a patch, no shape */
static const float kSteps = 3.6f;      /* what a chain may leave its line by: a staircase of nodes is a diagonal */
static const float kSmear = 3.0f;      /* paint drawn out to more than this many times its length is a jump, */
static const float kJump = 10.0f;      /* from this many pixels of height on */
static const float kCrumb = 20.0f;     /* shorter chains that hang together with nothing are noise of the guessed heights */

/* An array that grows. */
typedef struct Room { void *at; size_t size; } Room;
static void *Need(Room *r, size_t size)
{
    if (size > r->size) {
        void *more = realloc(r->at, size + size / 2);
        if (!more) return NULL;
        r->at = more, r->size = size + size / 2;
    }
    return r->at;
}

static struct {
    Room id_room, point_room, next_room, head_room, edge_room, line_room, used_room, path_room, box_room, entry_room;
    int *id;                     /* per vertex of the model: its point */
    Point *point;
    Edge *edge;
    Line *line;
    int points, edges, lines, found, handmade;
    M3dFaults faults;
    uint64_t stamp;
} s;

static Point Less(Point a, Point b) { return (Point){ a.x - b.x, a.y - b.y, a.z - b.z }; }
static float Dot3(Point a, Point b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static float Length(Point a) { return sqrtf(Dot3(a, a)); }

static void AddLine(Point a, Point b, LineKind kind, int surface, int strong)
{
    Line *l = Need(&s.line_room, (size_t)(s.lines + 1) * sizeof *l);
    if (!l) return;
    s.line = l;
    l[s.lines++] = (Line){ a, b, (uint8_t)kind, (uint8_t)surface, (uint8_t)strong };
}

/* ---- corners and edges ------------------------------------------------------------------------ */

static unsigned Mix(int a, int b) { return ((unsigned)a * 73856093u ^ (unsigned)b * 19349663u) * 2654435761u; }

/* Sheets are nets over the picture: corners that belong together share their place in it exactly, and their height nearly. */
static int Weld(const M3dModel *m, unsigned mask)
{
    int *head = s.head_room.at, *next = s.next_room.at;
    s.id = s.id_room.at, s.point = s.point_room.at, s.points = 0;
    memset(head, 0xFF, (mask + 1) * sizeof *head);
    for (int i = 0; i < m->vertices; i++) {
        const M3dVertex *v = &m->vertex[i];
        const unsigned h = Mix((int)floorf(v->x * 2 + 0.5f), (int)floorf((v->z - v->y) * 2 + 0.5f)) >> 8 & mask;
        int p = head[h];
        for (; p >= 0; p = next[p]) {
            const Point *q = &s.point[p];
            if (fabsf(q->x - v->x) < 0.5f && fabsf(q->z - q->y - v->z + v->y) < 0.5f && fabsf(q->y - v->y) < kWeld) break;
        }
        if (p < 0) p = s.points++, s.point[p] = (Point){ v->x, v->y, v->z }, next[p] = head[h], head[h] = p;
        s.id[i] = p;
    }
    return s.points;
}

/* Nothing is painted on it: it is a hole in its sheet. */
static int Unpainted(const M3dModel *m, const M3dTexture *t, int first)
{
    static const float kAt[4][3] = { { 0.34f, 0.33f, 0.33f }, { 0.7f, 0.15f, 0.15f }, { 0.15f, 0.7f, 0.15f }, { 0.15f, 0.15f, 0.7f } };
    const M3dVertex *v = &m->vertex[first];
    for (int k = 0; k < 4; k++) {
        const int u = (int)floorf(kAt[k][0] * v[0].u + kAt[k][1] * v[1].u + kAt[k][2] * v[2].u) - t->x;
        const int r = (int)floorf(kAt[k][0] * v[0].v + kAt[k][1] * v[1].v + kAt[k][2] * v[2].v) - t->y;
        if (u >= 0 && r >= 0 && u < t->w && r < t->h && t->argb[(size_t)r * (size_t)t->w + (size_t)u]) return 0;
    }
    return 1;
}

/* A cell's border in the picture, on ground flat enough to walk on: 1, every fourth 2. */
static int OnGrid(const M3dVertex *a, const M3dVertex *b)
{
    const float ua = a->x, va = a->z - a->y, ub = b->x, vb = b->z - b->y;
    const float along = ua == ub ? ua : fabsf(va - vb) < 0.01f ? floorf(va + 0.5f) : 1;
    if (fmodf(along, kCell) != 0 || fabsf(a->y - b->y) > 3) return 0;
    return fmodf(along, 4 * kCell) == 0 ? 2 : 1;
}

static void Edges(const M3dModel *m, unsigned mask)
{
    int *head = s.head_room.at;
    s.edge = s.edge_room.at, s.edges = 0;
    memset(head, 0xFF, (mask + 1) * sizeof *head);
    for (int i = 0; i < m->meshes; i++)
        for (int k = m->mesh[i].first; k < m->mesh[i].first + m->mesh[i].count; k += 3) {
            const int *id = &s.id[k];
            if (id[0] == id[1] || id[1] == id[2] || id[0] == id[2] || Unpainted(m, &m->texture[m->mesh[i].texture], k)) continue;
            const Point p = Less(s.point[id[1]], s.point[id[0]]), q = Less(s.point[id[2]], s.point[id[0]]);
            const float nx = p.y * q.z - p.z * q.y, ny = p.z * q.x - p.x * q.z, nz = p.x * q.y - p.y * q.x, n = sqrtf(nx * nx + ny * ny + nz * nz);
            if (n < 0.01f) continue;
            const int level = fabsf(ny) > 0.75f * n;
            for (int e = 0; e < 3; e++) {
                const int c = id[e], d = id[(e + 1) % 3], a = c < d ? c : d, b = c < d ? d : c;
                const unsigned h = Mix(a, b) >> 8 & mask;
                int at = head[h];
                while (at >= 0 && (s.edge[at].a != a || s.edge[at].b != b)) at = s.edge[at].next;
                if (at < 0) at = s.edges++, s.edge[at] = (Edge){ .a = a, .b = b, .next = head[h] }, head[h] = at;
                Edge *x = &s.edge[at];
                if (x->count < kMeet) x->tri[x->count++] = k;
                if (level && !x->grid) x->grid = (uint8_t)OnGrid(&m->vertex[k + e], &m->vertex[k + (e + 1) % 3]);
            }
        }
}

/* ---- where a surface goes on ------------------------------------------------------------------ */

enum { kBox = 8, kBoxes = 1 << 14 };
typedef struct Entry { int tri, next; } Entry;
static int s_entries;

static unsigned BoxOf(int bx, int by) { return Mix(bx, by) >> 8 & (kBoxes - 1); }

/* The painted triangles by their place in the game's picture. */
static void Boxes(const M3dModel *m)
{
    int *box = Need(&s.box_room, kBoxes * sizeof *box);
    s_entries = 0;
    if (!box) return;
    memset(box, 0xFF, kBoxes * sizeof *box);
    for (int i = 0; i < m->meshes; i++)
        for (int k = m->mesh[i].first; k < m->mesh[i].first + m->mesh[i].count; k += 3) {
            if (Unpainted(m, &m->texture[m->mesh[i].texture], k)) continue;
            float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;
            for (int c = 0; c < 3; c++) {
                const float x = m->vertex[k + c].x, row = m->vertex[k + c].z - m->vertex[k + c].y;
                x0 = fminf(x0, x), x1 = fmaxf(x1, x), y0 = fminf(y0, row), y1 = fmaxf(y1, row);
            }
            for (int by = (int)floorf(y0 / kBox); by <= (int)floorf(y1 / kBox); by++)
                for (int bx = (int)floorf(x0 / kBox); bx <= (int)floorf(x1 / kBox); bx++) {
                    Entry *e = Need(&s.entry_room, (size_t)(s_entries + 1) * sizeof *e);
                    if (!e) return;
                    const unsigned h = BoxOf(bx, by);
                    e[s_entries] = (Entry){ k, box[h] }, box[h] = s_entries++;
                }
        }
}

static Point Cross(Point a, Point b) { return (Point){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static Point At(const M3dVertex *v) { return (Point){ v->x, v->y, v->z }; }

/* Is there a surface at p, which lies a little past the edge of one with this normal? Other corners do not matter: two strips of a wall
 * may be cut into different steps. */
static int Goes(const M3dModel *m, Point p, Point normal, int own)
{
    const int *box = s.box_room.at;
    const Entry *entry = s.entry_room.at;
    const int by0 = (int)floorf((p.z - p.y - kFlush) / kBox), by1 = (int)floorf((p.z - p.y + kFlush) / kBox);
    for (int by = by0; box && by <= by1; by++)
        for (int at = box[BoxOf((int)floorf(p.x / kBox), by)]; at >= 0; at = entry[at].next) {
            if (entry[at].tri == own) continue;
            const Point a = At(&m->vertex[entry[at].tri]), b = At(&m->vertex[entry[at].tri + 1]), c = At(&m->vertex[entry[at].tri + 2]);
            const Point u = Less(b, a), v = Less(c, a), n = Cross(u, v), to = Less(p, a);
            const float area = Length(n), same = area > 0.01f ? fabsf(Dot3(n, normal)) / area : 0;
            if (same < kStraight) continue;
            const float off = fabsf(Dot3(to, n)) / area;
            if (off > (same > 0.95f && fabsf(normal.y) > 0.95f ? kFlush : 1.5f)) continue;
            const float s1 = Dot3(Cross(to, v), n) / (area * area), s2 = Dot3(Cross(u, to), n) / (area * area), slack = 0.12f;
            if (s1 >= -slack && s2 >= -slack && s1 + s2 <= 1 + slack) return 1;
        }
    return 0;
}

/* Does any surface pass through p, whichever way it lies? The side of a wall meets its front between two of the front's corners. */
static int Joined(const M3dModel *m, Point p, int own)
{
    const int *box = s.box_room.at;
    const Entry *entry = s.entry_room.at;
    for (int k = 0; box && k < 4; k++)
        for (int at = box[BoxOf((int)floorf((p.x + (k & 1 ? 0.5f : -0.5f)) / kBox), (int)floorf((p.z - p.y + (k & 2 ? 0.5f : -0.5f)) / kBox))]; at >= 0; at = entry[at].next) {
            if (entry[at].tri == own) continue;
            const Point a = At(&m->vertex[entry[at].tri]), u = Less(At(&m->vertex[entry[at].tri + 1]), a), v = Less(At(&m->vertex[entry[at].tri + 2]), a), n = Cross(u, v), to = Less(p, a);
            const float area = Length(n);
            if (area < 0.01f || fabsf(Dot3(to, n)) / area > 1) continue;
            const float s1 = Dot3(Cross(to, v), n) / (area * area), s2 = Dot3(Cross(u, to), n) / (area * area), slack = 0.05f;
            if (s1 >= -slack && s2 >= -slack && s1 + s2 <= 1 + slack) return 1;
        }
    return 0;
}

/* What the surface of a triangle is taken for. */
static int SurfaceOf(const M3dModel *m, const M3dWorld *w, int k)
{
    if (!w) return kM3dWall;
    const M3dVertex *v = &m->vertex[k];
    for (int i = 0; i < m->meshes; i++)      /* a round hut stands over the ground it is drawn on */
        if (k >= m->mesh[i].first && k < m->mesh[i].first + m->mesh[i].count && m->texture[m->mesh[i].texture].w == kM3dHutTexture && m->texture[m->mesh[i].texture].h == kM3dHutSize) return kM3dWall;
    const float x = (v[0].x + v[1].x + v[2].x) / 3, row = (v[0].z - v[0].y + v[1].z - v[1].y + v[2].z - v[2].y) / 3, y = (v[0].y + v[1].y + v[2].y) / 3;
    if (x < 0 || row < 0 || (int)x >= w->w || (int)row >= w->h) return kM3dVoid;
    const int i = (int)row / kM3dNode * w->nodes_w + (int)x / kM3dNode;
    const int is = w->cover[i] && fabsf(w->high[i] - y) <= fabsf(w->low[i] - y) ? w->over[i] : w->ground[i];
    return is == kM3dNothing ? kM3dWall : is;
}

/* From the edge towards a triangle's third corner, one long; `side`: on which side of the edge that corner lies in the game's own view. */
static Point Away(const Edge *e, int tri, float *side)
{
    const Point a = s.point[e->a], along = Less(s.point[e->b], a);
    int c = 0;
    while (c < 2 && (s.id[tri + c] == e->a || s.id[tri + c] == e->b)) c++;
    const Point to = Less(s.point[s.id[tri + c]], a);
    const float t = Dot3(to, along) / fmaxf(Dot3(along, along), 1e-6f);
    const Point off = { to.x - t * along.x, to.y - t * along.y, to.z - t * along.z };
    const float n = fmaxf(Length(off), 1e-6f);
    *side = along.x * (to.z - to.y) - (along.z - along.y) * to.x;
    return (Point){ off.x / n, off.y / n, off.z / n };
}

/* Which edges are lines of the shape. */
static void FindFolds(const M3dModel *m, const M3dWorld *w)
{
    for (int i = 0; i < s.edges; i++) {
        Edge *e = &s.edge[i];
        Point to[kMeet];
        float side[kMeet];
        int alone = -1, turns = 0;
        for (int k = 0; k < e->count; k++) to[k] = Away(e, e->tri[k], &side[k]);
        for (int k = 0; k < e->count; k++) {
            int on = 0;
            for (int n = 0; n < e->count && !on; n++) {
                on = n != k && Dot3(to[k], to[n]) < -kStraight;
                turns |= on && side[k] * side[n] > 1;      /* both on one side of it in the picture: the body goes round here */
            }
            if (!on) {
                const Point a = At(&m->vertex[e->tri[k]]), n = Cross(Less(At(&m->vertex[e->tri[k] + 1]), a), Less(At(&m->vertex[e->tri[k] + 2]), a));
                const Point p = s.point[e->a], q = s.point[e->b];
                const float size = Length(n);
                on = Goes(m, (Point){ (p.x + q.x) / 2 - 1.5f * to[k].x, (p.y + q.y) / 2 - 1.5f * to[k].y, (p.z + q.z) / 2 - 1.5f * to[k].z },
                          (Point){ n.x / size, n.y / size, n.z / size }, e->tri[k]);
            }
            if (!on && (alone < 0 || SurfaceOf(m, w, e->tri[k]) != kM3dFloor)) alone = k;
        }
        if (alone < 0 && turns) alone = 0;
        e->is = (uint8_t)(alone < 0 ? kM3dNothing : SurfaceOf(m, w, e->tri[alone]));
        if (e->is == kM3dNothing && e->grid) AddLine(s.point[e->a], s.point[e->b], kLineGrid, kM3dNothing, e->grid == 2);
    }
}

/* ---- faults ----------------------------------------------------------------------------------- */

/* Does the ground sheet itself lie over this place, higher up? Then nobody looks there: it is inside the rock. */
static int Buried(const M3dWorld *w, float x, float y, float z)
{
    enum { kOver = 2 };
    const int gx = (int)floorf(x / kM3dNode);
    if (gx < 0 || gx >= w->nodes_w) return 0;
    for (int gy = (int)floorf((z - y) / kM3dNode); gy >= 0; gy--) {
        if (gy >= w->nodes_h) continue;
        const int i = gy * w->nodes_w + gx;
        const float h = w->halls ? M3dHallTop(w, i) : w->low[i], at = (float)(gy * kM3dNode) + h;
        if (h > y + kOver && at <= z + 0.5f && at + kM3dNode >= z - 0.5f) return 1;
        if (z - (float)(gy * kM3dNode) > 400) return 0;      /* nothing is that high */
    }
    return 0;
}

/* The ground is painted everywhere, so its net has no end inside the room. */
static int Torn(const M3dModel *m, const M3dWorld *w, const Edge *e, int sheet)
{
    if (e->count != 1 || e->tri[0] < m->mesh[sheet].first || e->tri[0] >= m->mesh[sheet].first + m->mesh[sheet].count) return 0;
    const M3dVertex *v = &m->vertex[e->tri[0]];
    for (int k = 0; k < 3; k++) if (fabsf(v[k].u - v[k].x) > 0.1f || fabsf(v[k].v - v[k].z + v[k].y) > 0.1f) return 0;      /* a piece added out of sight */
    const M3dTexture *t = &m->texture[0];
    const float left = (float)(t->x > w->west * kM3dNode ? t->x : w->west * kM3dNode), right = (float)(t->x + t->w < w->east * kM3dNode ? t->x + t->w : w->east * kM3dNode);
    const float top = (float)(t->y > w->north * kM3dNode ? t->y : w->north * kM3dNode), bottom = (float)(t->y + t->h);
    const Point a = s.point[e->a], b = s.point[e->b];
    const float x = (a.x + b.x) / 2, row = (a.z - a.y + b.z - b.y) / 2;
    if (x < left + 1 || x > right - 1 || row < top + 1 || row > bottom - 1) return 0;
    const float ax = a.x == b.x ? 1 : 0, mx = x, my = (a.y + b.y) / 2, mz = (a.z + b.z) / 2;
    if (Buried(w, mx - ax, my, mz - (1 - ax)) && Buried(w, mx + ax, my, mz + (1 - ax))) return 0;
    float side;
    const Point to = Away(e, e->tri[0], &side), p = At(v), n = Cross(Less(At(v + 1), p), Less(At(v + 2), p));
    const float size = Length(n);
    return !Joined(m, (Point){ (a.x + b.x) / 2, (a.y + b.y) / 2, (a.z + b.z) / 2 }, e->tri[0]) &&
           !Goes(m, (Point){ (a.x + b.x) / 2 - 1.5f * to.x, (a.y + b.y) / 2 - 1.5f * to.y, (a.z + b.z) / 2 - 1.5f * to.z }, (Point){ n.x / size, n.y / size, n.z / size }, e->tri[0]);
}

/* How many pixels of height an edge jumps with hardly any paint to cover them; 0: it does not. */
static float Jumps(const M3dModel *m, const Edge *e)
{
    const M3dVertex *a = NULL, *b = NULL;
    for (int k = 0; k < 3; k++) {
        if (s.id[e->tri[0] + k] == e->a) a = &m->vertex[e->tri[0] + k];
        if (s.id[e->tri[0] + k] == e->b) b = &m->vertex[e->tri[0] + k];
    }
    const float high = fabsf(a->y - b->y), paint = hypotf(a->u - b->u, a->v - b->v);
    return high < kJump || paint < 0.5f || Length(Less(At(a), At(b))) < kSmear * paint ? 0 : high;
}

/* world: only the general rule's model has a ground sheet; its first mesh painted with texture 0. */
static void Faults(const M3dModel *m, const M3dWorld *w)
{
    int sheet = 0;
    while (sheet < m->meshes && m->mesh[sheet].texture) sheet++;
    s.faults = (M3dFaults){ 0 };
    for (int i = 0; i < s.edges; i++) {
        const Edge *e = &s.edge[i];
        const Point a = s.point[e->a], b = s.point[e->b];
        const float high = Jumps(m, e);
        if (high > 0) {
            AddLine(a, b, kLineJump, kM3dNothing, (int)fminf(high, 255));
            s.faults.jumps++;
            if (high <= s.faults.worst) continue;
            s.faults.worst = high, s.faults.x = (int)a.x, s.faults.row = (int)(a.z - a.y);
        } else if (w && sheet < m->meshes && Torn(m, w, e, sheet)) {
            AddLine(a, b, kLineTear, kM3dNothing, 0);
            if (!s.faults.tears++) s.faults.tear_x = (int)a.x, s.faults.tear_row = (int)(a.z - a.y);
        }
    }
}

const M3dFaults *M3dBonesFaults(void) { return &s.faults; }

/* Every fault of the net by the cell it lies in, for tools/renderer/survey.mts: `<column>,<row>:<tears>/<jumps>/<highest>`. */
void M3dBonesTell(FILE *to)
{
    enum { kSide = 256, kOff = 64 };         /* cells; what lies past the border has negative ones */
    typedef struct Cell { uint16_t tears, jumps, worst; } Cell;
    static Cell cell[kSide][kSide];
    memset(cell, 0, sizeof cell);
    for (int i = 0; i < s.lines; i++) {
        const Line *l = &s.line[i];
        if (l->kind != kLineTear && l->kind != kLineJump) continue;
        const int x = (int)floorf((l->a.x + l->b.x) / 2 / kCell) + kOff, y = (int)floorf((l->a.z - l->a.y + l->b.z - l->b.y) / 2 / kCell) + kOff;
        if (x < 0 || y < 0 || x >= kSide || y >= kSide) continue;
        Cell *c = &cell[y][x];
        if (l->kind == kLineTear) c->tears++;
        else c->jumps++, c->worst = (uint16_t)(l->strong > c->worst ? l->strong : c->worst);
    }
    fputs("[maps3d] net", to);
    for (int y = 0; y < kSide; y++)
        for (int x = 0; x < kSide; x++) if (cell[y][x].tears || cell[y][x].jumps) fprintf(to, " %d,%d:%d/%d/%d", x - kOff, y - kOff, cell[y][x].tears, cell[y][x].jumps, cell[y][x].worst);
    fputc('\n', to);
}

/* ---- chains ----------------------------------------------------------------------------------- */

typedef struct Step { int point; uint8_t surface; } Step;

static float FromLine(Point p, Point a, Point b)
{
    const Point along = Less(b, a), to = Less(p, a);
    const float n = Dot3(along, along), t = n > 0 ? M3dClamp(Dot3(to, along) / n, 0, 1) : 0;
    return Length((Point){ to.x - t * along.x, to.y - t * along.y, to.z - t * along.z });
}

/* The path between two of its steps as few straight lines (Douglas and Peucker). */
static void Straighten(const Step *path, int from, int to, int depth)
{
    const Point a = s.point[path[from].point], b = s.point[path[to].point];
    float most = 0;
    int at = from;
    for (int i = from + 1; i < to; i++) {
        const float d = FromLine(s.point[path[i].point], a, b);
        if (d > most) most = d, at = i;
    }
    if (most > kSteps && depth < 200) { Straighten(path, from, at, depth + 1), Straighten(path, at, to, depth + 1); return; }
    int votes[kM3dSurfaces] = { 0 }, best = kM3dWall;
    for (int i = from + 1; i <= to; i++) votes[path[i].surface]++;
    for (int i = 1; i < kM3dSurfaces; i++) if (votes[i] > votes[best]) best = i;
    AddLine(a, b, kLineBone, best, 0);
}

/* Rows of folds: from each place where they end or branch to the next, then the closed ones. */
static void Chains(void)
{
    int *first = s.head_room.at, *next = s.next_room.at;      /* per point its first fold's end, per end the point's next one */
    uint8_t *used = Need(&s.used_room, (size_t)s.edges + 1 + (size_t)s.points * sizeof(int));
    Step *path = Need(&s.path_room, (size_t)(s.edges + 2) * sizeof *path);
    if (!used || !path) return;
    memset(used, 0, (size_t)s.edges);
    memset(first, 0xFF, (size_t)s.points * sizeof *first);
    for (int i = 0; i < s.edges; i++) {
        if (s.edge[i].is == kM3dNothing) continue;
        next[2 * i] = first[s.edge[i].a], first[s.edge[i].a] = 2 * i;
        next[2 * i + 1] = first[s.edge[i].b], first[s.edge[i].b] = 2 * i + 1;
    }
#define DEGREE(p) (first[p] < 0 ? 0 : next[first[p]] < 0 ? 1 : next[next[first[p]]] < 0 ? 2 : 3)
    for (int closed = 0; closed < 2; closed++)
        for (int i = 0; i < 2 * s.edges; i++) {
            const Edge *e = &s.edge[i / 2];
            const int from = i & 1 ? e->b : e->a;
            if (used[i / 2] || e->is == kM3dNothing || (!closed && DEGREE(from) == 2)) continue;
            int n = 0, at = from, end = i;
            float length = 0;
            path[n++] = (Step){ from, 0 };
            while (end >= 0 && !used[end / 2]) {
                const Edge *f = &s.edge[end / 2];
                used[end / 2] = 1;
                const int to = end & 1 ? f->a : f->b;
                length += Length(Less(s.point[to], s.point[at]));
                path[n++] = (Step){ to, f->is };
                at = to;
                if (DEGREE(at) != 2) break;
                end = first[at] / 2 == end / 2 ? next[first[at]] : first[at];
            }
            const int loose = at == from || (DEGREE(from) == 1) + (DEGREE(at) == 1);
            if (loose && length < (loose == 2 || at == from ? kCrumb : kCrumb / 2)) continue;
            if (at != from) { Straighten(path, 0, n - 1, 0); continue; }
            int far = 0;         /* a ring is two halves, or it would be a line from a point to itself */
            for (int k = 1; k < n; k++)
                if (Length(Less(s.point[path[k].point], s.point[from])) > Length(Less(s.point[path[far].point], s.point[from]))) far = k;
            Straighten(path, 0, far, 0), Straighten(path, far, n - 1, 0);
        }
#undef DEGREE
}

/* ---- rings ------------------------------------------------------------------------------------ */

static void Rings(const M3dModel *m)
{
    for (int i = 0; i < m->meshes; i++)
        for (int k = m->mesh[i].first; k < m->mesh[i].first + m->mesh[i].count; k += 3) {
            const M3dVertex *v = &m->vertex[k];
            const float low = fminf(v[0].y, fminf(v[1].y, v[2].y)), high = fmaxf(v[0].y, fmaxf(v[1].y, v[2].y));
            const float at = ceilf(low / kCell) * kCell + 0.01f;
            if (high < at || high - low < 0.5f || Unpainted(m, &m->texture[m->mesh[i].texture], k)) continue;
            for (float y = at; y < high; y += kCell) {
                Point p[3];
                int n = 0;
                for (int e = 0; e < 3; e++) {
                    const M3dVertex *a = &v[e], *b = &v[(e + 1) % 3];
                    if ((a->y < y) == (b->y < y)) continue;
                    const float t = (y - a->y) / (b->y - a->y);
                    p[n++] = (Point){ a->x + t * (b->x - a->x), y, a->z + t * (b->z - a->z) };
                }
                if (n == 2) AddLine(p[0], p[1], kLineRing, kM3dNothing, 0);
            }
        }
}

int M3dBonesFind(const M3dModel *m, const M3dWorld *world, int handmade, uint64_t stamp)
{
    if (s.found && s.stamp == stamp) return s.lines;
    unsigned mask = 0xFFFF;
    while (mask < (unsigned)m->vertices) mask = mask * 2 + 1;
    const size_t n = (size_t)m->vertices + 1;
    s.lines = 0, s.found = 1, s.stamp = stamp, s.handmade = handmade;
    if (!Need(&s.id_room, n * sizeof(int)) || !Need(&s.point_room, n * sizeof(Point)) || !Need(&s.next_room, 2 * n * sizeof(int)) ||
        !Need(&s.head_room, (size_t)(mask + 1) * sizeof(int)) || !Need(&s.edge_room, n * sizeof(Edge))) return 0;
    Weld(m, mask);
    Edges(m, mask);
    Boxes(m);
    FindFolds(m, world);
    Rings(m);
    Faults(m, handmade ? NULL : world);
    Chains();
    return s.lines;
}

/* ---- drawing ---------------------------------------------------------------------------------- */

typedef struct Canvas { uint32_t *out; const float *depth; int w, h, scale; const M3dCamera *camera; } Canvas;

static void Blend(uint32_t *o, uint32_t c, float k)
{
    const uint32_t a = (uint32_t)(M3dClamp(k, 0, 1) * 256), was = *o;
    *o = (was & 0xFF000000u) | (((was & 0xFF00FF) * (256 - a) + (c & 0xFF00FF) * a) >> 8 & 0xFF00FF) | (((was & 0x00FF00) * (256 - a) + (c & 0x00FF00) * a) >> 8 & 0x00FF00);
}

/* near: how far behind the surface in front of it a dot may lie and still be seen; hidden: how strong it is otherwise, dashed. */
static void Stroke(const Canvas *c, Point a, Point b, uint32_t colour, float strength, float hidden, float width, float near)
{
    float p[3], q[3];
    M3dProject(c->camera, a.x, a.y, a.z, &p[0], &p[1], &p[2]);
    M3dProject(c->camera, b.x, b.y, b.z, &q[0], &q[1], &q[2]);
    if (p[2] < 1 || q[2] < 1) return;
    const int steep = fabsf(q[1] - p[1]) > fabsf(q[0] - p[0]), across = steep ? c->w : c->h, limit = steep ? c->h : c->w;
    if (p[steep] > q[steep]) for (int k = 0; k < 3; k++) { const float t = p[k]; p[k] = q[k], q[k] = t; }
    const float run = q[steep] - p[steep], slope = run > 0 ? (q[!steep] - p[!steep]) / run : 0, deeper = run > 0 ? (q[2] - p[2]) / run : 0;
    const float reach = width / 2 * sqrtf(1 + slope * slope);
    const int from = (int)fmaxf(0, floorf(p[steep])), to = (int)fminf((float)limit - 1, floorf(q[steep]));
    for (int i = from; i <= to; i++) {
        const float t = M3dClamp((float)i + 0.5f - p[steep], 0, run), mid = p[!steep] + slope * t, d = p[2] + deeper * t - near;
        /* Lines that meet in a row of short pieces: each covers its part of the dot. */
        const float part = fminf((float)i + 1, q[steep]) - fmaxf((float)i, p[steep]);
        const int dash = i / (2 * c->scale) & 1;
        for (int j = (int)floorf(mid - reach); j <= (int)floorf(mid + reach); j++) {
            if (j < 0 || j >= across) continue;
            const float cover = fminf((float)j + 1, mid + reach) - fmaxf((float)j, mid - reach);
            const size_t o = steep ? (size_t)i * (size_t)c->w + (size_t)j : (size_t)j * (size_t)c->w + (size_t)i;
            const float k = d <= c->depth[o] ? strength : dash ? hidden : 0;
            if (k > 0 && cover > 0) Blend(&c->out[o], colour, k * fminf(cover, 1) * M3dClamp(part, 0, 1));
        }
    }
}

static uint32_t Dimmed(uint32_t c, float k)
{
    return (uint32_t)((float)(c >> 16 & 255) * k) << 16 | (uint32_t)((float)(c >> 8 & 255) * k) << 8 | (uint32_t)((float)(c & 255) * k);
}

/* A surface's colour, lighter: on the dark ground lines are thin. */
static uint32_t Lighter(int surface)
{
    const uint32_t c = M3dSurfaceColour(surface);
    uint32_t out = 0;
    for (int k = 0; k < 24; k += 8) out |= (uint32_t)(255 - (255 - (float)(c >> k & 255)) * 0.6f) << k;
    return out;
}

void M3dBonesDraw(uint32_t *out, const float *depth, int w, int h, int scale, const M3dCamera *camera, float fade)
{
    const uint32_t back = Dimmed(0x1C1D21, fade);
    const float bone = scale > 1 ? 0.6f * (float)scale : 1, thin = scale > 1 ? 0.36f * (float)scale : 0.8f;
    const Canvas c = { out, depth, w, h, scale, camera };
    s.faults.dots = 0;
    for (size_t i = 0; i < (size_t)w * (size_t)h; i++) {
        const int hole = !s.handmade && depth[i] >= 1e8f;       /* one looks through the net, or past it */
        s.faults.dots += hole;
        out[i] = (out[i] & 0xFF000000u) | (hole ? Dimmed((i % (size_t)w + i / (size_t)w) / (size_t)scale % 4 < 2 ? 0xFF00D0 : 0x700060, fade) : back);
    }
    s.faults.dots /= scale * scale;
    for (int kind = kLineGrid; kind <= kLineTear; kind++)
        for (int i = 0; i < s.lines; i++) {
            const Line *l = &s.line[i];
            if (l->kind != kind) continue;
            if (kind == kLineGrid) Stroke(&c, l->a, l->b, Dimmed(0x8A93A6, fade), l->strong ? 0.5f : 0.22f, 0, thin, 4);
            else if (kind == kLineRing) Stroke(&c, l->a, l->b, Dimmed(0xB8C4DC, fade), 0.3f, 0, thin, 4);
            else if (kind == kLineBone) Stroke(&c, l->a, l->b, Dimmed(Lighter(l->surface), fade), 0.8f, 0.25f, bone, 7);
            else if (kind == kLineTear) Stroke(&c, l->a, l->b, Dimmed(0xFF00D0, fade), 1, 0.5f, 2 * bone, 7);
            else Stroke(&c, l->a, l->b, Dimmed(l->strong >= 48 ? 0xFF1010 : l->strong >= 24 ? 0xFF7000 : 0xFFD000, fade), 1, 0.35f, l->strong >= 48 ? 1.6f * bone : bone, 7);
        }
}
