/*
 * $90:8A13 sprite_pattern_and_palette_record_stream_dma, RTS, 8-bit A, 16-bit X and Y.
 * Streams sprite CHR tile patterns and 16-color palette descriptors from indirect tables into staging buffers.
 *
 * Low confidence — Streams sprite CHR tile patterns and 16-color palette descriptors from indirect tables into staging
 * buffers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_OWN_DB(sprite_pattern_and_palette_record_stream_dma, 0x8085FA)

SOE_BIND(sprite_pattern_and_palette_record_stream_dma, 0x908A13, RTS)
{
    uint16_t saved_y;
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0x8A13);
    saved_y = r->y;
    DP16(r, 0x02u) = LONG16(SOE_DPPTR(r, 0x5Du) + 0u);
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du) + 2u);
    DP16(r, 0x2Au) = LONG16(SOE_DPPTR(r, 0x5Du) + 4u);
    DP16(r, 0x14u) = LONG16(SOE_DPPTR(r, 0x5Du) + 6u);
    DP16(r, 0x28u) = 0x0090u;
    DP16(r, 0x2Cu) = 0x0090u;
    DP16(r, 0x2Eu) = 0x08CCu;
    DP16(r, 0x30u) = 0u;
    r->a = ABS16(r, ANIM_SCRIPT_OAM_BUFFER_OFFSET_ADDR);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 4u);
    r->y = 6u;
    soe_cmp16(r, r->a, 0x00FFu);
    if (r->a >= 0x00FFu) {
        SOE_AT(0x8A4E);
        r->a = 0x00FFu;
    }
    SOE_AT(0x8A51);
    ABS16(r, ANIM_SCRIPT_OAM_BUFFER_OFFSET_ADDR) = r->a;
    caller_db = r->db;
    r->db = 0x90u;
    soe_nz8(r, 0x90u);
    r->p &= (uint8_t)~SOE_M;
    soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
    r->db = caller_db;
    ABS16(r, CGRAM_UPLOAD_HEADER_ADDR) = 0x0F01u;
    DP16(r, 0x2Eu) = (uint16_t)((DP16(r, 0x02u) << 3) | 0x0080u);
    DP16(r, 0x26u) = 0x08CAu;
    DP16(r, 0x28u) = 0u;
    r->a = DP16(r, 0x14u);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 8u);
    DP16(r, 0x5Du) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->y);
    r->p |= SOE_M;
}
