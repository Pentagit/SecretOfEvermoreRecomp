/*
 * 3D maps, props (docs/renderer/props.md): drawings that are taken out of the room's two sheets and stand on their own. A gourd is one
 * round body, a flower an upright cutout; the ground goes on below them.
 */
#ifndef SOE_MAPS3D_PROPS_H
#define SOE_MAPS3D_PROPS_H

#include "soe_maps3d_world.h"

/* Which props the room has, and where a fire smokes. After the room's tiles are read. */
void M3dPropsFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2);
/* Once per frame, before painting: what the game redrew of the live ones, a mushroom that grows, a face in a hole. */
void M3dPropsLook(const uint16_t *vram, uint32_t tiles2);
int M3dFlower(int any, float *x, float *row, float *ground);      /* one of them, for insects: its blossom on the map; 0: there are none */
int M3dPropsFlowers(void);       /* how many flowers: where they grow there are beds of leaves, even under a roof of trees */
/* A gourd's nodes: 0 none; 1 the wall may be behind it; 2 its foot, where the floor goes on. */
int M3dVesselNode(const M3dWorld *w, int node);
int M3dPropsNode(const M3dWorld *w, int node);
/* A ring of stones is round and low, and the soil painted around it is ground. Before the light's heights are taken. */
void M3dPropsRings(M3dWorld *w);
/* Once the ground is measured: they stand on it, and stop light. */
void M3dPropsStand(M3dWorld *w);
/* What a dot of a cell is: 0 no prop's; else the layer it is taken from, and in *fill the dot of the same cell to show there instead (-1: what
 * lies under it). A gourd's painted shadow stays on the ground: kM3dPropShadow. */
enum { kM3dPropShadow = 4 };
int M3dPropsDot(int cell, int x, int y, int *fill);
/* Is this dot of the room one of a great round column of the halls? *under: the dot of the ground behind it. */
int M3dPropsColumn(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y, int over, int *under);
/* A flame drawn there that hangs on such a column: how high. */
int M3dPropsFlame(float x, float row, float *h);
/* What stands in this cell is painted on BG2 too: the ground of the cell to its right goes on below it. */
int M3dPropsBare(int cell);
/* Their bodies; `texture` holds the dots taken out, at their place in the room. */
void M3dPropsModel(const M3dWorld *w, M3dModel *m, int texture);
/* The gourd's round front, for any picture of one: a drawing 32 dots wide and high whose upper left corner is (x, y). */
void M3dGourd(M3dModel *m, float x, float y, float ground);
int M3dIsGourd(uint32_t graphic);

/* Clipped hedges are blocks (soe_maps3d_hedge.c): which cells, 0 for none; whether the dot shown is theirs, and the lawn below; their heights; their bodies. */
void M3dHedgesFind(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2);
int M3dHedgeAt(int cell);
int M3dHedgeBelow(int cell);
int M3dHedgeDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int cell, int x, int y, int over, int *under);
void M3dHedgesStand(M3dWorld *w);
void M3dHedgesModel(const M3dWorld *w, M3dModel *m);

/* Blocks and cutouts (soe_maps3d_block.c): a table, a slab, chairs, signs. */
void M3dBlocksFind(const M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2);
void M3dBlockShade(M3dWorld *w, int x0, int x1, float z0, float z1, float top);
void M3dTreesFind(const M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram);      /* soe_maps3d_tree.c */
int M3dTreeAt(int cell);
int M3dTreeDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y, int one, int two, int *under);
void M3dHiddenFind(M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, const uint16_t *cgram);
void M3dHiddenFloor(const M3dWorld *w, M3dModel *m, int texture);
int M3dHiddenDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles2, int x, int y);
void M3dTreesStand(M3dWorld *w);
void M3dTreesModel(const M3dWorld *w, M3dModel *m);
int M3dBlockNode(const M3dWorld *w, int node);
int M3dBlockDot(const M3dWorld *w, const uint16_t *vram, uint32_t tiles1, uint32_t tiles2, int x, int y, int one, int two, int *under);
void M3dBlocksStand(M3dWorld *w);
void M3dBlocksModel(const M3dWorld *w, M3dModel *m);

/* A fire that smokes: the middle of its embers. */
typedef struct M3dHearth { int id; float x, row, ground, wide, strength; int burns; } M3dHearth;
int M3dHearths(const M3dHearth **out);
/* The cold fire pit has its smoke painted on: the darker dot of the same palette to show there instead, or the dot itself. */
int M3dPitDot(const M3dWorld *w, int cell, int x, int y, int dot);

#endif
