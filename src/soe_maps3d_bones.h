/*
 * 3D maps, debugging: the bones of a room, its lines without its paint (docs/renderer/bones.md).
 */
#ifndef SOE_MAPS3D_BONES_H
#define SOE_MAPS3D_BONES_H

#include <stdio.h>

#include "soe_maps3d_world.h"

/* Finds the lines of a model, once for every `stamp`: call it each frame with a number that changes with the shape. world: what the
 * surfaces are, for the colours; NULL: all are walls. handmade: a model with black round it on purpose, no holes are looked for. Returns how many lines there are. */
int M3dBonesFind(const M3dModel *m, const M3dWorld *world, int handmade, uint64_t stamp);
/* What is wrong with that model: jumps (edges that climb with hardly any paint, the worst in pixels and where on the map), tears in the
 * ground and where the first one is, and how many of the game's dots showed nothing at all in the picture drawn last. */
typedef struct M3dFaults { int jumps, x, row, tears, tear_x, tear_row, dots; float worst; } M3dFaults;
const M3dFaults *M3dBonesFaults(void);
void M3dBonesTell(FILE *to);          /* the net's faults, cell by cell */
/* Takes the paint off a finished picture, whose alpha and depth stay as they are, and draws the lines. fade: the screen's brightness, 0 .. 1. */
void M3dBonesDraw(uint32_t *out, const float *depth, int w, int h, int scale, const M3dCamera *camera, float fade);

#endif
