/*
 * 3D maps (docs/mods/maps3d.md): rooms with a profile drawn as models through the game's own fixed camera.
 *
 * Presentation only: reads WRAM, VRAM, CGRAM, OAM and PPU registers, writes no guest state. Off (the default), and in
 * every room without a profile, the picture is the game's own.
 */
#ifndef SOE_MAPS3D_H
#define SOE_MAPS3D_H

#include <stdint.h>

#include "host_main.h"

/* From prepare_frame, once the frame size is known: how many dots of the window a game pixel gets. */
void SoeMaps3dPrepareFrame(int drawable_h, int frame_w, int frame_h);
/* From begin_sim_frame: what the PPU is about to draw with. */
void SoeMaps3dBeginFrame(void);
/* From end_sim_frame, before the other mods draw: replaces the room in the field. */
void SoeMaps3dEndFrame(uint8_t *field, unsigned number);
/* SnesDesktopHostGame.present_frame: the same picture at the window's resolution, or 0 for the host's own path. */
int SoeMaps3dPresent(const uint8_t *field, int field_width, int field_height, int drawable_width, int drawable_height,
                     SnesDesktopPresentSurface *out);

#endif
