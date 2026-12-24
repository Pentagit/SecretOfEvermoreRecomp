/*
 * $8C:AC8A window_open_setup, RTL, 16-bit A, 16-bit X and Y.
 * Initialize window frame dimensions, cursor, and prepare tile staging.
 *
 * Initializes window frame geometry, cursor coordinates, and visibility flags in the window descriptor. Calls `$8C:ACD0`
 * to synthesize window border and background tile patterns into shadow RAM at `$7F:C800` and queue DMA uploads to VRAM.
 * Full disassembly and clean C reconstruction: `docs/disassembly/ui/dialogue-box-frame.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(window_open_setup, 0x80858C, 0x8CACD0)

SOE_BIND(window_open_setup, 0x8CAC8A, RTL)
{
    SOE_AT(0xAC8A);
    r->a = DP16(r, 0x72u);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xAC8E);
        DP16(r, 0x72u) = 0u;
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    }
    SOE_AT(0xAC94);
    DP16(r, 0x8Eu) = r->y;
    r->a = ABSI16(r, 0x002Au, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) == 0) {
        SOE_AT(0xAC9F);
        soe_call_rtl(0x8CACD0u, r);   /* window_tilemap_dma_commit */
        soe_carry(r, true);
        r->a = soe_sbc16(r, (uint16_t)(ABSI16(r, 0x001Cu, r->y) << 3), ABSI16(r, 0x000Au, r->y));
        r->a = soe_sbc16(r, r->a, ABSI16(r, 0x000Au, r->y));
        ABSI16(r, 0x000Eu, r->y) = r->a;
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = ABSI16(r, 0x000Au, r->y);
        ABSI16(r, 0x0002u, r->y) = ABSI16(r, 0x000Cu, r->y);
        ABSI16(r, 0x002Au, r->y) = 2u | ABSI16(r, 0x002Au, r->y);
        ABS16(r, DIALOGUE_TOKEN_CALL_DEPTH_ADDR) = r->d;
        ABSI16(r, 0x0012u, r->y) = r->d;
        r->a = r->d;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xAC9E);
}
