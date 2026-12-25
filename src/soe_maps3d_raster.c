/*
 * 3D maps: a model's memory, and drawing it: textured triangles with a depth buffer on the CPU, nearest pixel. Every
 * triangle covers a few map pixels, so stepping its texture and light straight across it is as good as dividing per dot.
 * The picture is cut into horizontal bands that a few threads take one after another: at three dots per pixel one core
 * alone needs most of a frame.
 */
#include "soe_maps3d_model.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "desktop/sdl_compat.h"

void M3dFreeModel(M3dModel *m)
{
    for (int i = 0; i < m->textures; i++) {
        free(m->texture[i].source);
        free(m->texture[i].argb);
    }
    free(m->vertex);
    memset(m, 0, sizeof *m);
}

int M3dAddTexture(M3dModel *m, int x, int y, int w, int h)
{
    const size_t n = (size_t)w * (size_t)h;
    if (m->textures >= kM3dMaxMeshes || w <= 0 || h <= 0) { m->failed = 1; return -1; }
    M3dTexture *t = &m->texture[m->textures++];
    *t = (M3dTexture){ x, y, w, h, malloc(n * sizeof *t->source), calloc(n, sizeof *t->argb) };
    if (!t->source || !t->argb) { m->failed = 1; return -1; }
    memset(t->source, 0xFF, n * sizeof *t->source);
    return m->textures - 1;
}

void M3dRefreshTextures(M3dModel *m, const uint32_t *pictures)
{
    for (int i = 0; i < m->textures; i++) {
        M3dTexture *t = &m->texture[i];
        const size_t n = (size_t)t->w * (size_t)t->h;
        for (size_t k = 0; k < n; k++) t->argb[k] = t->source[k] < 0 ? 0 : pictures[t->source[k]];
    }
}

void M3dBeginMesh(M3dModel *m, int texture, int one_sided)
{
    if (texture < 0 || m->meshes >= kM3dMaxMeshes) { m->failed = 1; return; }
    m->mesh[m->meshes++] = (M3dMesh){ texture, m->vertices, 0, one_sided };
}

void M3dTriangle(M3dModel *m, M3dVertex a, M3dVertex b, M3dVertex c)
{
    if (m->failed) return;
    if (m->vertices + 3 > m->capacity) {
        const int capacity = m->capacity ? m->capacity * 2 : 8192;
        M3dVertex *grown = realloc(m->vertex, (size_t)capacity * sizeof *grown);
        if (!grown) { m->failed = 1; return; }
        m->vertex = grown;
        m->capacity = capacity;
    }
    m->vertex[m->vertices++] = a;
    m->vertex[m->vertices++] = b;
    m->vertex[m->vertices++] = c;
    m->mesh[m->meshes - 1].count += 3;
}

void M3dQuad(M3dModel *m, M3dVertex a, M3dVertex b, M3dVertex c, M3dVertex d)
{
    M3dTriangle(m, a, b, c);
    M3dTriangle(m, a, c, d);
}

void M3dProject(const M3dCamera *c, float x, float y, float z, float *sx, float *sy, float *depth)
{
    const float toward = y + z - 2 * c->level - c->z;
    const float s = c->distance > 0 ? c->scale * c->distance / (c->distance - toward) : c->scale;
    *sx = c->half_w + s * (x - c->x);
    *sy = c->half_h + s * (z - y - c->z);
    *depth = (c->distance > 0 ? c->distance : 4096.0f) - toward;
}

typedef struct Dot { float x, y, depth; } Dot;

/* Where a value that grows by `step` a dot, `at` at dot 0, stays at or above 0: narrows the dots from *lo to *hi. */
static inline void Within(float at, float step, float over, int *lo, int *hi)
{
    if (step == 0) { if (at < 0) *hi = -1; return; }
    const float x = M3dClamp(-at * over, -1, 1e6f);
    const int whole = (int)(x + 1) - 1;                      /* rounded down: x is no less than -1 */
    if (step > 0) { const int first = whole + ((float)whole < x); if (first > *lo) *lo = first; }
    else if (whole < *hi) *hi = whole;
}

/* Between texture coordinates in 1/65536 pixels one dot is a step in whole numbers; a room is far smaller than 32768 pixels. */
static inline int Fixed(float v) { return (int)(v * 65536.0f); }

/* What lies in one plane was drawn first where it stays, however its triangles are cut: nearer by less than this is not nearer. */
#define kSame 0.02f

/* The rows top to bottom - 1 of one triangle: per row the dots inside it first, so the loop over them has nothing to ask but the depth. */
static void Triangle(const M3dVertex *v, const Dot p[3], const M3dTexture *t, int one_sided, int lit, uint32_t *out,
                     float *depth, int w, int top, int bottom)
{
    const float x_least = M3dLeast(p[0].x, M3dLeast(p[1].x, p[2].x)), x_most = M3dMost(p[0].x, M3dMost(p[1].x, p[2].x));
    const float y_least = M3dLeast(p[0].y, M3dLeast(p[1].y, p[2].y)), y_most = M3dMost(p[0].y, M3dMost(p[1].y, p[2].y));
    if (x_most < 0.5f || x_least > (float)w || y_most < (float)top + 0.5f || y_least > (float)bottom) return;
    const float ex1 = p[1].x - p[0].x, ey1 = p[1].y - p[0].y, ex2 = p[2].x - p[0].x, ey2 = p[2].y - p[0].y;
    const float area = ex1 * ey2 - ex2 * ey1;
    const int fills = one_sided == kM3dFills;
    if (area == 0 || (one_sided == 1 && area < 0) || p[0].depth < 1 || p[1].depth < 1 || p[2].depth < 1) return;
    const int xa = M3dCeil(M3dMost(0, x_least - 0.5f)), xb = M3dFloor(M3dLeast((float)w - 1, x_most - 0.5f));
    const int ya = M3dCeil(M3dMost((float)top, y_least - 0.5f)), yb = M3dFloor(M3dLeast((float)bottom - 1, y_most - 0.5f));
    if (ya > yb || xa > xb) return;
    const float inv = 1 / area, db1 = ey2 * inv, db2 = -ey1 * inv, db0 = -db1 - db2;
    const float over0 = db0 != 0 ? 1 / db0 : 0, over1 = db1 != 0 ? 1 / db1 : 0, over2 = db2 != 0 ? 1 / db2 : 0;
    const float du1 = v[1].u - v[0].u, du2 = v[2].u - v[0].u, dv1 = v[1].v - v[0].v, dv2 = v[2].v - v[0].v;
    const float dl1 = (v[1].light - v[0].light) * 256, dl2 = (v[2].light - v[0].light) * 256;
    const float dd1 = p[1].depth - p[0].depth, dd2 = p[2].depth - p[0].depth;
    const float du = db1 * du1 + db2 * du2, dv = db1 * dv1 + db2 * dv2, dl = db1 * dl1 + db2 * dl2, dd = db1 * dd1 + db2 * dd2;
    /* A sheet seen from its edge: its texture runs by too fast for whole numbers, and it is no wider than a dot or two. */
    if (fabsf(du) > 8000 || fabsf(dv) > 8000) return;
    const int step_u = Fixed(du), step_v = Fixed(dv), same = dl1 == 0 && dl2 == 0;
    const unsigned tw = (unsigned)t->w, th = (unsigned)t->h;
    const uint32_t *argb = t->argb;
    const uint32_t level = (uint32_t)M3dClamp(v[0].light * 256, 0, 256);
    const int shade = lit && !(same && level == 256);
    /* The paint of this triangle and no other: a dot on its very edge took the first one of the neighbour's, and an orange thread of lava ran through the rock. */
    const int u_least = Fixed(M3dLeast(v[0].u, M3dLeast(v[1].u, v[2].u)) - (float)t->x), u_top = Fixed(M3dMost(v[0].u, M3dMost(v[1].u, v[2].u)) - (float)t->x) - 1;
    const int v_least = Fixed(M3dLeast(v[0].v, M3dLeast(v[1].v, v[2].v)) - (float)t->y), v_top = Fixed(M3dMost(v[0].v, M3dMost(v[1].v, v[2].v)) - (float)t->y) - 1;
    const int u_most = u_top > u_least ? u_top : u_least, v_most = v_top > v_least ? v_top : v_least;
    for (int y = ya; y <= yb; y++) {
        const float fy = (float)y + 0.5f - p[0].y, fx = (float)xa + 0.5f - p[0].x;
        const float b1 = (fx * ey2 - ex2 * fy) * inv, b2 = (ex1 * fy - fx * ey1) * inv;
        int lo = 0, hi = xb - xa;
        Within(b1 + 1e-4f, db1, over1, &lo, &hi);
        Within(b2 + 1e-4f, db2, over2, &lo, &hi);
        Within(1.0001f - b1 - b2, db0, over0, &lo, &hi);
        if (lo > hi) continue;
        const float c1 = b1 + (float)lo * db1, c2 = b2 + (float)lo * db2;
        float d = p[0].depth + c1 * dd1 + c2 * dd2, l = v[0].light * 256 + c1 * dl1 + c2 * dl2;
        int tu = Fixed(v[0].u + c1 * du1 + c2 * du2 + 1e-3f - (float)t->x), tv = Fixed(v[0].v + c1 * dv1 + c2 * dv2 + 1e-3f - (float)t->y);
        const int end_u = tu + (hi - lo) * step_u, end_v = tv + (hi - lo) * step_v;
        const int past = tu < u_least || tu > u_most || end_u < u_least || end_u > u_most || tv < v_least || tv > v_most || end_v < v_least || end_v > v_most;
        float *deep = depth + (size_t)y * (size_t)w + (size_t)xa;
        uint32_t *dot = out + (size_t)y * (size_t)w + (size_t)xa;
        for (int x = lo; x <= hi; x++, d += dd, l += dl, tu += step_u, tv += step_v) {
            if (d >= deep[x] - kSame || (fills && deep[x] < 1e8f)) continue;
            const int in_u = past ? tu < u_least ? u_least : tu > u_most ? u_most : tu : tu, in_v = past ? tv < v_least ? v_least : tv > v_most ? v_most : tv : tv;
            const unsigned a = (unsigned)(in_u >> 16), b = (unsigned)(in_v >> 16);
            if (a >= tw || b >= th) continue;
            uint32_t c = argb[(size_t)b * tw + a];
            if (!c) continue;
            deep[x] = d;
            if (shade) {
                const uint32_t k = same ? level : (uint32_t)M3dClamp(l, 0, 256);
                c = (c & 0xFF000000u) | (((c & 0xFF00FF) * k >> 8) & 0xFF00FF) | (((c & 0x00FF00) * k >> 8) & 0x00FF00);
            }
            dot[x] = c;
        }
    }
}

/* ---- work in bands, on a few threads ---- */

enum { kBands = 32, kMaxWorkers = 7 };

/* What all threads do, set before they are woken. */
static struct {
    M3dBand *work;
    void *data;
    SDL_atomic_t next;           /* the next band nobody has taken */
    SDL_sem *start, *done;
    int workers;                 /* -1: not started yet */
} s_pool = { .workers = -1 };

static void TakeBands(void)
{
    for (int band; (band = SDL_AtomicAdd(&s_pool.next, 1)) < kBands;) s_pool.work(band, kBands, s_pool.data);
}

static int SDLCALL Worker(void *unused)
{
    (void)unused;
    for (;;) {
        SDL_SemWait(s_pool.start);
        TakeBands();
        SDL_SemPost(s_pool.done);
    }
    return 0;
}

/* Once: as many helpers as there are spare cores, up to kMaxWorkers; none where threads cannot be had. */
static void StartWorkers(void)
{
    const int spare = SDL_GetCPUCount() - 1;
    s_pool.workers = 0;
    s_pool.start = SDL_CreateSemaphore(0);
    s_pool.done = SDL_CreateSemaphore(0);
    while (s_pool.start && s_pool.done && s_pool.workers < kMaxWorkers && s_pool.workers < spare) {
        SDL_Thread *t = SDL_CreateThread(Worker, "maps3d", NULL);
        if (!t) break;
        SDL_DetachThread(t);
        s_pool.workers++;
    }
}

void M3dParallel(M3dBand *work, void *data)
{
    if (s_pool.workers < 0) StartWorkers();
    s_pool.work = work, s_pool.data = data;
    SDL_AtomicSet(&s_pool.next, 0);
    for (int i = 0; i < s_pool.workers; i++) SDL_SemPost(s_pool.start);
    TakeBands();
    for (int i = 0; i < s_pool.workers; i++) SDL_SemWait(s_pool.done);
}

/* ---- the picture ---- */

enum { kGroup = 96 };            /* vertices of neighbouring triangles, left out together where a band cannot see them */
typedef struct Rows { float top, bottom; } Rows;       /* top > bottom: beside the picture altogether */

typedef struct Picture {
    const M3dModel *model;
    const M3dCamera *camera;
    Dot *dot;                    /* the projected vertices */
    Rows *group;                 /* which rows each group of them reaches */
    int lit, w, h;
    uint32_t back, *out;
    float *depth;
} Picture;

static void ProjectBand(int band, int bands, void *data)
{
    const Picture *p = data;
    const M3dModel *m = p->model;
    const int groups = (m->vertices + kGroup - 1) / kGroup;
    for (int g = groups * band / bands; g < groups * (band + 1) / bands; g++) {
        Rows r = { 1e9f, -1e9f };
        float left = 1e9f, right = -1e9f;
        for (int k = g * kGroup; k < (g + 1) * kGroup && k < m->vertices; k++) {
            const M3dVertex *v = &m->vertex[k];
            Dot *d = &p->dot[k];
            M3dProject(p->camera, v->x, v->y, v->z, &d->x, &d->y, &d->depth);
            if (d->y < r.top) r.top = d->y;
            if (d->y > r.bottom) r.bottom = d->y;
            if (d->x < left) left = d->x;
            if (d->x > right) right = d->x;
        }
        p->group[g] = right < 0 || left > (float)p->w ? (Rows){ 1e9f, -1e9f } : r;
    }
}

static void DrawBand(int band, int bands, void *data)
{
    const Picture *p = data;
    const M3dModel *m = p->model;
    const int w = p->w, top = p->h * band / bands, bottom = p->h * (band + 1) / bands;
    for (size_t i = (size_t)top * (size_t)w; i < (size_t)bottom * (size_t)w; i++) p->out[i] = p->back, p->depth[i] = 1e9f;
    for (int i = 0; i < m->meshes; i++) {
        const M3dMesh *mesh = &m->mesh[i];
        for (int k = mesh->first; k < mesh->first + mesh->count; k += 3) {
            if (k % kGroup == 0 && (p->group[k / kGroup].bottom < (float)top || p->group[k / kGroup].top > (float)bottom)) { k += kGroup - 3; continue; }
            Triangle(&m->vertex[k], &p->dot[k], &m->texture[mesh->texture], mesh->one_sided, p->lit, p->out, p->depth, w, top, bottom);
        }
    }
}

static Picture s_picture;

int M3dLookAt(const M3dModel *m, const M3dCamera *c, int w, int h)
{
    static Dot *dot;
    static Rows *group;
    static int capacity;
    s_picture.model = NULL;
    if (m->vertices > capacity) {
        Dot *grown = realloc(dot, (size_t)m->vertices * sizeof *grown);
        if (!grown) return 0;
        dot = grown;
        Rows *more = realloc(group, ((size_t)m->vertices / kGroup + 1) * sizeof *more);
        if (!more) return 0;
        group = more;
        capacity = m->vertices;
    }
    s_picture = (Picture){ .model = m, .camera = c, .dot = dot, .group = group, .w = w, .h = h };
    M3dParallel(ProjectBand, &s_picture);
    return 1;
}

void M3dSeen(int texture, uint8_t *cell, int cells_w, int cells_h)
{
    const Picture *p = &s_picture;
    const M3dModel *m = p->model;
    for (int i = 0; m && i < m->meshes; i++) {
        const M3dMesh *mesh = &m->mesh[i];
        if (mesh->texture != texture) continue;
        for (int k = mesh->first; k < mesh->first + mesh->count; k += 3) {
            if (k % kGroup == 0 && (p->group[k / kGroup].bottom < 0 || p->group[k / kGroup].top > (float)p->h)) { k += kGroup - 3; continue; }
            const Dot *d = &p->dot[k];
            if (M3dMost(d[0].x, M3dMost(d[1].x, d[2].x)) < 0 || M3dLeast(d[0].x, M3dLeast(d[1].x, d[2].x)) > (float)p->w || M3dMost(d[0].y, M3dMost(d[1].y, d[2].y)) < 0 || M3dLeast(d[0].y, M3dLeast(d[1].y, d[2].y)) > (float)p->h) continue;
            const M3dVertex *v = &m->vertex[k];
            const int x0 = (int)M3dMost(M3dLeast(v[0].u, M3dLeast(v[1].u, v[2].u)), 0) >> 4, x1 = (int)M3dMost(M3dMost(v[0].u, M3dMost(v[1].u, v[2].u)), 0) >> 4;
            const int y0 = (int)M3dMost(M3dLeast(v[0].v, M3dLeast(v[1].v, v[2].v)), 0) >> 4, y1 = (int)M3dMost(M3dMost(v[0].v, M3dMost(v[1].v, v[2].v)), 0) >> 4;
            for (int y = y0; y <= y1 && y < cells_h; y++) for (int x = x0; x <= x1 && x < cells_w; x++) cell[y * cells_w + x] = 1;
        }
    }
}

void M3dDraw(int lit, uint32_t back, uint32_t *out, float *depth)
{
    s_picture.lit = lit, s_picture.back = back, s_picture.out = out, s_picture.depth = depth;
    if (s_picture.model) M3dParallel(DrawBand, &s_picture);
}
