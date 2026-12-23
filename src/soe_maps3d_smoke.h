/*
 * 3D maps, smoke (docs/renderer/smoke.md): what rises from the fires, as a small flow of air each. Drawing only.
 */
#ifndef SOE_MAPS3D_SMOKE_H
#define SOE_MAPS3D_SMOKE_H

#include "soe_maps3d_model.h"

/* Someone who walks through it. */
typedef struct M3dStir { float x, z, vx; } M3dStir;

/* One frame of all plumes on and near the screen. */
void M3dSmokeStep(int room, const M3dCamera *c, const M3dStir *stir, int stirs);
/* Over the finished, lit picture; what stands before a plume (depth) covers it. bright: how bright plain grey is now, 0 to 1. */
void M3dSmokeDraw(uint32_t *px, const float *depth, int w, int h, int scale, const M3dCamera *c, float bright, float power);

#endif
