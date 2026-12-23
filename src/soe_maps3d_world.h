/*
 * 3D maps, any room (docs/renderer/world.md): a shape for rooms nobody made a profile for, and what in them shines.
 *
 * The ground (BG2) and what covers it (BG1) are two sheets of the picture, lifted by a height per 4x4 pixels. A lifted
 * pixel moves along the line of sight, so the game's own projection still gives the game's picture back.
 */
#ifndef SOE_MAPS3D_WORLD_H
#define SOE_MAPS3D_WORLD_H

#include "soe_maps3d_model.h"

enum { kM3dNode = 4, kM3dMaxEmitters = 512 };

/* How much of a cell's graphic changes. A flame draws itself anew (33 dots of 256 and more in every room of the game), a
 * guard shifts his weight (4). */
enum { kM3dStill, kM3dStirs, kM3dBurns };

/* A place in the room whose graphic keeps changing and has the colours of fire or magic. */
typedef struct M3dEmitter { int id, x0, y0, x1, y1, liquid; } M3dEmitter;   /* room pixels, exclusive */

typedef struct M3dWorld {
    int room, cells_w, cells_h, w, h, nodes_w, nodes_h;
    uint32_t hash;
    uint16_t *bg1, *bg2, *collision;
    uint8_t *walk;               /* per node: one can stand here, or it is a liquid */
    uint8_t *cover;              /* per node: BG1 draws here */
    float *low, *high;           /* per node: height of BG2 and of BG1 */
    float *top;                  /* per 4x4 of the ground (x, z): how high something stands there; what stops a ray */
    uint8_t *moving;             /* per cell: kM3dStirs or more when its graphic changed since the room was entered */
    int shift_x, shift_y;        /* BG1 scrolls ahead of BG2 by this much now: a canopy nearer than the ground */
    int apart;                   /* BG1 has a scroll of its own in this room: its cells do not lie over BG2's */
    int outdoors;                /* the picture has next to no black in it */
    M3dEmitter emitter[kM3dMaxEmitters];
    int emitters;
    int x, y, view_w, view_h;    /* the piece of the room the model covers now */
} M3dWorld;

/* Reads the room; 0 when WRAM holds none. Shapes are measured again when the grid or the set of moving graphics changed. */
int M3dWorldUpdate(M3dWorld *w, int room, const uint8_t *wram, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2,
                   const uint16_t *cgram, int shift_x, int shift_y);
/* The model of the piece around the screen, painted with this frame's tiles and colours. */
int M3dWorldModel(M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c,
                  int x0, int y0, int x1, int y1);
/* The CGRAM index each layer has at a room pixel. */
int M3dWorldDot(const uint16_t *vram, uint32_t tiles, uint16_t word, int x, int y);
/* The height of something standing at ground point (x, z); 0 on open ground and outside the room. */
static inline float M3dWorldTop(const M3dWorld *w, float x, float z)
{
    if (x < 0 || z < 0) return 0;
    const int gx = (int)x / kM3dNode, gz = (int)z / kM3dNode;
    return gx < w->nodes_w && gz < w->nodes_h ? w->top[gz * w->nodes_w + gx] : 0;
}

#endif
