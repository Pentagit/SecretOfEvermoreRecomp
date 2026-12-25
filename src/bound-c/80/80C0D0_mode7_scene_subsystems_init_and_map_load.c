/*
 * $80:C0D0 mode7_scene_subsystems_init_and_map_load, RTS, 16-bit A, 16-bit X and Y.
 * Initializes Mode 7 flight scene graphics, clearing collision queues and loading world map tile patterns.
 *
 * Low confidence — Initializes Mode 7 flight scene graphics, clearing collision queues and loading world map tile
 * patterns.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_upload_512_bytes_bind(soe_regs r);   /* $80:C17F */

SOE_ENTRY_DB(mode7_scene_subsystems_init_and_map_load, 0x8C988D, 0x80C15B, 0x80C17F, 0x80C16D)

SOE_BIND(mode7_scene_subsystems_init_and_map_load, 0x80C0D0, RTS)
{
    SOE_AT(0xC0D0);
    DP16(r, 0x1Eu) = ABS16(r, MODE7_CAMERA_WAYPOINT_ALT_ADDR);
    DP16(r, 0x20u) = ABS16(r, MODE7_CAMERA_WAYPOINT_HEADING_ADDR);
    r->a = (uint16_t)(DP16(r, 0x1Eu) + 2u);
    DP16(r, 0x36u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, LONG16(SOE_DPPTR(r, 0x1Eu)));
    SOE_AT(0xC0E5);
    DP16(r, 0x1Eu) = r->a;
    DP16(r, 0x38u) = DP16(r, 0x20u);
    DP16(r, 0x3Au) = 0u;
    DP16(r, 0x3Cu) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    DP16(r, 0x26u) = 0u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rts(0x80C15Bu, r);   /* vram_dma_upload_tile_plane_0 */
    r->a = (uint16_t)(DP16(r, 0x1Eu) + 2u);
    DP16(r, 0x36u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, LONG16(SOE_DPPTR(r, 0x1Eu)));
    SOE_AT(0xC10F);
    DP16(r, 0x1Eu) = r->a;
    DP16(r, 0x38u) = DP16(r, 0x20u);
    DP16(r, 0x3Au) = 0u;
    DP16(r, 0x3Cu) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    DP16(r, 0x26u) = 0u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    cgram_palette_dma_upload_512_bytes_bind(soe_pass(r));
    r->a = (uint16_t)(DP16(r, 0x1Eu) + 2u);
    DP16(r, 0x36u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, LONG16(SOE_DPPTR(r, 0x1Eu)));
    SOE_AT(0xC139);
    DP16(r, 0x1Eu) = r->a;
    DP16(r, 0x38u) = DP16(r, 0x20u);
    DP16(r, 0x3Au) = 0u;
    DP16(r, 0x3Cu) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C988Du, r);   /* decompression_dispatcher_reads_sub_flag_jumps_th */
    DP16(r, 0x26u) = 0u;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = 0x007Fu;
    soe_nz16(r, r->a);
    soe_call_rts(0x80C16Du, r);   /* vram_dma_upload_tile_plane_1 */
}
