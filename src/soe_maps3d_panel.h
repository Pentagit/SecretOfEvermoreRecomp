/*
 * 3D maps, panels (docs/renderer/panels.md): pieces of the drawing, cut out exactly along an outline, each on a plane of its own.
 */
#ifndef SOE_MAPS3D_PANEL_H
#define SOE_MAPS3D_PANEL_H

#include "soe_maps3d_world.h"

/* Which pieces the room has: those somebody described, and elsewhere every painted animal or person. Once the heights are known. */
void M3dPanelsFind(M3dWorld *w, int room, const uint16_t *vram, uint32_t tiles1);
/* Whether the dot the room shows here belongs to one; over: it is BG1's. */
int M3dPanelDot(const M3dWorld *w, int x, int y, int over);
/* Where a dove sits on a roof the drawing has no roof: the dot a tile or two beside it that has. 0: nothing to put there. */
int M3dPanelUnder(const M3dWorld *w, int x, int y, const uint16_t *vram, uint32_t tiles1);
/* The pieces themselves; the texture holds their dots at their place in the room. */
/* plane: the room's walls and rims instead of what stands before them. */
void M3dPanelsModel(const M3dWorld *w, M3dModel *m, int texture, int plane);
/* The room's walls are planes: how many, and whether this dot lies on one. */
int M3dPanelsPlane(void);
int M3dPlaneDot(const M3dWorld *w, int x, int y);
/* The sides to the north that nobody painted, with the paint of a front. */
void M3dBacksModel(const M3dWorld *w, M3dModel *m, int texture, float tall);

#endif
