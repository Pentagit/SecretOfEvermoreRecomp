/*
 * 3D maps: a model's memory, and drawing it: textured triangles with a depth buffer on the CPU, nearest pixel. Every
 * triangle covers a few map pixels, so stepping its texture and light straight across it is as good as dividing per dot.
 */
#include "soe_maps3d_model.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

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
    const float toward = y + z - c->z;
    const float s = c->distance > 0 ? c->scale * c->distance / (c->distance - toward) : c->scale;
    *sx = c->half_w + s * (x - c->x);
    *sy = c->half_h + s * (z - y - c->z);
    *depth = (c->distance > 0 ? c->distance : 4096.0f) - toward;
}

typedef struct Dot { float x, y, depth; } Dot;

static void Triangle(const M3dVertex *v, const Dot p[3], const M3dTexture *t, int one_sided, int lit, uint32_t *out,
                     float *depth, int w, int h)
{
    const float ex1 = p[1].x - p[0].x, ey1 = p[1].y - p[0].y, ex2 = p[2].x - p[0].x, ey2 = p[2].y - p[0].y;
    const float area = ex1 * ey2 - ex2 * ey1;
    if (area == 0 || (one_sided && area < 0) || p[0].depth < 1 || p[1].depth < 1 || p[2].depth < 1) return;
    const int xa = (int)fmaxf(0, ceilf(fminf(p[0].x, fminf(p[1].x, p[2].x)) - 0.5f));
    const int xb = (int)fminf((float)w - 1, floorf(fmaxf(p[0].x, fmaxf(p[1].x, p[2].x)) - 0.5f));
    const int ya = (int)fmaxf(0, ceilf(fminf(p[0].y, fminf(p[1].y, p[2].y)) - 0.5f));
    const int yb = (int)fminf((float)h - 1, floorf(fmaxf(p[0].y, fmaxf(p[1].y, p[2].y)) - 0.5f));
    const float inv = 1 / area, db1 = ey2 * inv, db2 = -ey1 * inv;
    const float du1 = v[1].u - v[0].u, du2 = v[2].u - v[0].u, dv1 = v[1].v - v[0].v, dv2 = v[2].v - v[0].v;
    const float dl1 = v[1].light - v[0].light, dl2 = v[2].light - v[0].light;
    const float dd1 = p[1].depth - p[0].depth, dd2 = p[2].depth - p[0].depth;
    for (int y = ya; y <= yb; y++) {
        const float fy = (float)y + 0.5f - p[0].y, fx = (float)xa + 0.5f - p[0].x;
        float b1 = (fx * ey2 - ex2 * fy) * inv, b2 = (ex1 * fy - fx * ey1) * inv;
        for (int x = xa; x <= xb; x++, b1 += db1, b2 += db2) {
            if (b1 < -1e-4f || b2 < -1e-4f || b1 + b2 > 1.0001f) continue;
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
                c = 0xFF000000u | (((c & 0xFF00FF) * l >> 8) & 0xFF00FF) | (((c & 0x00FF00) * l >> 8) & 0x00FF00);
            }
            out[o] = c;
        }
    }
}

void M3dDraw(const M3dModel *m, const M3dCamera *c, int lit, uint32_t back, uint32_t *out, float *depth, int w, int h)
{
    const size_t n = (size_t)w * (size_t)h;
    for (size_t i = 0; i < n; i++) out[i] = back, depth[i] = 1e9f;
    for (int i = 0; i < m->meshes; i++) {
        const M3dMesh *mesh = &m->mesh[i];
        for (int k = mesh->first; k < mesh->first + mesh->count; k += 3) {
            const M3dVertex *v = &m->vertex[k];
            Dot p[3];
            for (int j = 0; j < 3; j++) M3dProject(c, v[j].x, v[j].y, v[j].z, &p[j].x, &p[j].y, &p[j].depth);
            Triangle(v, p, &m->texture[mesh->texture], mesh->one_sided, lit, out, depth, w, h);
        }
    }
}
