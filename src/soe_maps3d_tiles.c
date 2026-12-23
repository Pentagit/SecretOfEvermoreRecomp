/*
 * 3D maps: what is known about single tiles (docs/3d/tiles.md). Someone looked at them; the general rule only guesses.
 */
#include "soe_maps3d_world.h"

#include <stddef.h>

static const M3dTile kTiles[] = {
#include "soe_maps3d_tiles.inc"
};

const M3dTile *M3dTileOf(uint32_t graphic)
{
    size_t low = 0, high = sizeof kTiles / sizeof *kTiles;
    while (low < high) {
        const size_t mid = (low + high) / 2;
        if (kTiles[mid].graphic == graphic) return &kTiles[mid];
        if (kTiles[mid].graphic < graphic) low = mid + 1; else high = mid;
    }
    return NULL;
}
