/*
 * 3D maps, lifting beams (docs/renderer/light.md): columns of light that stand free in the room. Drawing only.
 */
#ifndef SOE_MAPS3D_BEAM_H
#define SOE_MAPS3D_BEAM_H

#include "soe_maps3d_world.h"

/* The beams that are on in this frame, and their light on what is around them. Between M3dLightsBegin and M3dLightsEnd. */
void M3dBeamsFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, const uint16_t *cgram);
/* Over the finished, lit picture; what stands before a beam (depth) covers it. power: 1, less in a fade. */
void M3dBeamsDraw(uint32_t *px, const float *depth, int w, int h, int scale, const M3dCamera *c, float power);

#endif
