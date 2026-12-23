/*
 * 3D maps: which rooms, and what their pictures cannot say about their own shape (docs/renderer/README.md §5; the same
 * numbers as tools/renderer/profiles.mts, with colours as CGRAM indexes and graphics as hashes: the running game has
 * neither the prototype's RGB values during a fade nor its ROM graphic numbers).
 */
#include "soe_maps3d_model.h"

static const M3dProfile kProfiles[] = {
    {   /* Strong Heart's hut, outside */
        .room = 0x33, .outdoor = 1, .cells_w = 20, .cells_h = 16,
        .ground = { 3, 1 << 10 | 1 << 11 | 1 << 13 | 1 << 14 | 1 << 15 },
        .rise = { 26, 42, 12 },
        .canopy = { 44, 20 },
        .building = { 0x5AA28CA6, 152, 164, 53, 0.4f },
    },
    {   /* Strong Heart's hut, inside */
        .room = 0x34, .cells_w = 18, .cells_h = 18,
        .ground = { 3, 1 << 1 | 1 << 2 | 1 << 3 | 1 << 4 },
        .wall = { 3, 1 << 11 | 1 << 12 | 1 << 13 },
        .door0 = 128, .door1 = 160,
    },
};

/* No gourd: its feet and its painted shadow are part of the drawing, and turned round they made a sack of it. */
static const M3dShape kShapes[] = {
    { 0x2A1F62EA, 0.4f, 1 },    /* stump table */
    { 0x3D9452EB, 0.3f, 0 },    /* pot */
    { 0x7C20053A, 0.35f, 1 },   /* opened pot */
    { 0xC07D0F94, 0.4f, 1 },    /* bowl */
};

const M3dProfile *M3dProfileOf(int room)
{
    for (size_t i = 0; i < sizeof kProfiles / sizeof *kProfiles; i++) if (kProfiles[i].room == room) return &kProfiles[i];
    return NULL;
}

const M3dShape *M3dShapeOf(uint32_t graphic)
{
    for (size_t i = 0; i < sizeof kShapes / sizeof *kShapes; i++) if (kShapes[i].graphic == graphic) return &kShapes[i];
    return NULL;
}

int M3dBuild(M3dModel *m, const M3dScene *s, const M3dProfile *p)
{
    if (s->cells_w != p->cells_w || s->cells_h != p->cells_h) return 0;
    return p->outdoor ? M3dBuildOutdoor(m, s, p) : M3dBuildInterior(m, s, p);
}
