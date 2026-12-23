/*
 * 3D maps, living water (docs/renderer/water.md): waves on the pools somebody described (kWater tiles), what one sees through
 * them and in them, and how they throw a light back.
 */
#ifndef SOE_MAPS3D_WATER_H
#define SOE_MAPS3D_WATER_H

#include "soe_maps3d_world.h"

/* After the room was measured: finds its pools and their bed. */
void M3dWaterFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2);
void M3dWaterForget(void);
/* Someone (`who`, below kM3dMaxWaders) stands at a map pixel: whoever moves in the water makes waves. */
enum { kM3dMaxWaders = 64 };
void M3dWaterTouch(int who, float x, float row);
/* A frame further; then paints the pools into the model's textures, over the art that is there. */
void M3dWaterPaint(const M3dWorld *w, M3dModel *m, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const M3dColours *c);
/* The slope of the water one sees at a map pixel; 0 where one sees none. */
int M3dWaterSlope(float x, float row, float *across, float *down);

#endif
