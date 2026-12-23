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

/* The rows top to bottom - 1 of one triangle. */
static void Triangle(const M3dVertex *v, const Dot p[3], const M3dTexture *t, int one_sided, int lit, uint32_t *out,
                     float *depth, int w, int top, int bottom)
{
    const float ex1 = p[1].x - p[0].x, ey1 = p[1].y - p[0].y, ex2 = p[2].x - p[0].x, ey2 = p[2].y - p[0].y;
    const float area = ex1 * ey2 - ex2 * ey1;
    if (area == 0 || (one_sided && area < 0) || p[0].depth < 1 || p[1].depth < 1 || p[2].depth < 1) return;
    const int xa = (int)fmaxf(0, ceilf(fminf(p[0].x, fminf(p[1].x, p[2].x)) - 0.5f));
    const int xb = (int)fminf((float)w - 1, floorf(fmaxf(p[0].x, fmaxf(p[1].x, p[2].x)) - 0.5f));
    const int ya = (int)fmaxf((float)top, ceilf(fminf(p[0].y, fminf(p[1].y, p[2].y)) - 0.5f));
    const int yb = (int)fminf((float)bottom - 1, floorf(fmaxf(p[0].y, fmaxf(p[1].y, p[2].y)) - 0.5f));
    if (ya > yb || xa > xb) return;
    const float inv = 1 / area, db1 = ey2 * inv, db2 = -ey1 * inv;
    const float du1 = v[1].u - v[0].u, du2 = v[2].u - v[0].u, dv1 = v[1].v - v[0].v, dv2 = v[2].v - v[0].v;
    const float dl1 = v[1].light - v[0].light, dl2 = v[2].light - v[0].light;
    const float dd1 = p[1].depth - p[0].depth, dd2 = p[2].depth - p[0].depth;
    for (int y = ya; y <= yb; y++) {
        const float fy = (float)y + 0.5f - p[0].y, fx = (float)xa + 0.5f - p[0].x;
        float b1 = (fx * ey2 - ex2 * fy) * inv, b2 = (ex1 * fy - fx * ey1) * inv;
        for (int x = xa, in = 0; x <= xb; x++, b1 += db1, b2 += db2) {
            if (b1 < -1e-4f || b2 < -1e-4f || b1 + b2 > 1.0001f) { if (in) break; continue; }
            in = 1;
            const size_t o = (size_t)y * (size_t)w + (size_t)x;
            const float d = p[0].depth + b1 * dd1 + b2 * dd2;
            if (d >= depth[o]) continue;
            const int tu = (int)floorf(v[0].u + b1 * du1 + b2 * du2 + 1e-3f) - t->x;
            const int tv = (int)floorf(v[0].v + b1 * dv1 + b2 * dv2 + 1e-3f) - t->y;
            if (tu < 0 || tv < 0 || tu >= t->w || tv >= t->h) continue;
            uint32_t c = t->argb[(size_t)tv * (size_t)t->w + (size_t)tu];
            if (!c) continue;
            depth[o] = d;
            if (lit) {
                const uint32_t l = (uint32_t)(M3dClamp(v[0].light + b1 * dl1 + b2 * dl2, 0, 1) * 256);
                c = (c & 0xFF000000u) | (((c & 0xFF00FF) * l >> 8) & 0xFF00FF) | (((c & 0x00FF00) * l >> 8) & 0x00FF00);
            }
            out[o] = c;
        }
    }
}

/* ---- work in bands, on a few threads ---- */

enum { kBands = 16, kMaxWorkers = 3 };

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
typedef struct Rows { float top, bottom; } Rows;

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
        for (int k = g * kGroup; k < (g + 1) * kGroup && k < m->vertices; k++) {
            const M3dVertex *v = &m->vertex[k];
            Dot *d = &p->dot[k];
            M3dProject(p->camera, v->x, v->y, v->z, &d->x, &d->y, &d->depth);
            if (d->y < r.top) r.top = d->y;
            if (d->y > r.bottom) r.bottom = d->y;
        }
        p->group[g] = r;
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

void M3dDraw(const M3dModel *m, const M3dCamera *c, int lit, uint32_t back, uint32_t *out, float *depth, int w, int h)
{
    static Dot *dot;
    static Rows *group;
    static int capacity;
    if (m->vertices > capacity) {
        Dot *grown = realloc(dot, (size_t)m->vertices * sizeof *grown);
        if (!grown) return;
        dot = grown;
        Rows *more = realloc(group, ((size_t)m->vertices / kGroup + 1) * sizeof *more);
        if (!more) return;
        group = more;
        capacity = m->vertices;
    }
    Picture p = { m, c, dot, group, lit, w, h, back, out, depth };
    M3dParallel(ProjectBand, &p);
    M3dParallel(DrawBand, &p);
}
