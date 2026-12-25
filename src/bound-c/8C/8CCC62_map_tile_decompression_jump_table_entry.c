/*
 * $8C:CC62 map_tile_decompression_jump_table_entry, RTS, 16-bit A, 16-bit X and Y.
 * Calculate dynamic unrolled map tile blitter entry point.
 *
 * Dynamically calculates jump destination into unrolled map tile blit routine `$8C:CCF1 - (A * 2)`. Pushes computed
 * return address, sets direct page to `$2100` (SNES PPU register space), and executes `RTS` trampoline to commence
 * high-speed VRAM streaming.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(map_tile_decompression_jump_table_entry, 0x8CCC62, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xCC62);
    soe_carry(r, true);
    r->a = soe_adc16(r, (uint16_t)((r->a << 1) ^ 0xFFFFu), 0xCCF1u);
    saved_a = r->a;
    SOE_PUSH(0xCC6A, saved_a);
    r->y = r->d;
    r->d = 0x2100u;
    r->a = 0x2100u;
    soe_nz16(r, 0x2100u);
    soe_own_return(r);
}
