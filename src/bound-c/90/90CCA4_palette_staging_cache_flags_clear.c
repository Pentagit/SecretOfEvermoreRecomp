/*
 * $90:CCA4 palette_staging_cache_flags_clear, RTL, 16-bit A, 16-bit X and Y.
 * Clear palette staging buffer dirty / update flags.
 *
 * Clears the CGRAM palette upload staging flags `$7E:1288`, `$7E:128A`, and `$7E:128C` to prevent redundant palette DMA
 * transfers during shop screen initialization.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(palette_staging_cache_flags_clear)

SOE_BIND(palette_staging_cache_flags_clear, 0x90CCA4, RTL)
{
    uint8_t caller_db;

    SOE_AT(0xCCA4);
    caller_db = r->db;
    r->db = 0x7Eu;
    RAM16(SPRITE_VRAM_CACHE_ADDR) = 0u;
    RAM16(SPRITE_VRAM_CACHE_ADDR + 2u) = 0u;
    RAM16(SPRITE_VRAM_CACHE_ADDR + 4u) = 0u;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
