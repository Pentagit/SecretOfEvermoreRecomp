/*
 * $8C:ACD0 window_tilemap_dma_commit, RTL, 16-bit A, 16-bit X and Y.
 * Synthesize window tilemap in shadow buffer and commit via DMA to VRAM.
 *
 * Synthesizes the window frame tilemap directly into shadow RAM at `$7F:C800`. Iterates over the window's height in
 * tiles, calculating line strides of 64 bytes (32 tiles per row), and triggers synchronous DMA uploads to SNES VRAM at
 * base word offset `+0x0800` via `$80:8650`. Full disassembly and clean C reconstruction:
 * `docs/disassembly/ui/dialogue-box-frame.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */
void dialogue_window_glyph_vram_buffer_alloc_bind(soe_regs r);   /* $8C:B5A4 */

SOE_ENTRY_DB(window_tilemap_dma_commit, 0x8CAF2B, 0x8CB05F, 0x8EE41E, 0x8CB5A4)

SOE_BIND(window_tilemap_dma_commit, 0x8CACD0, RTL)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t before_2;
    uint16_t before_3;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;

    SOE_AT(0xACD0);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    DP16(r, 0x08u) = 0u;
    DP16(r, 0x04u) = ABSI16(r, 0x0014u, r->y);
    DP16(r, 0x02u) = ABSI16(r, 0x0016u, r->y);
    DP16(r, 0x06u) = ABSI16(r, 0x001Cu, r->y);
    soe_db_write16(r, WRMPYA, DP16(r, 0x04u) | 0x4000u);
    io_value = soe_db_read16(r, RDMPYL);
    DP16(r, 0x0Eu) = (uint16_t)((DP16(r, 0x02u) << 1) + io_value);
    DP16(r, 0x10u) = (ABSI16(r, 0x001Au, r->y) >> 3) | 0x2000u | ABSI16(r, 0x0028u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x06u) << 1), DP16(r, 0x0Eu));
    DP16(r, 0x12u) = r->a;
    r->x = DP16(r, 0x0Eu);
    SOE_LOAD(0xAD0E, r->x);
    r->a = DP16(r, 0x10u);
    soe_nz16(r, r->a);
    do {
        SOE_AT_LOOP(0xAD11, r);
        RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Eu, r->y));
        r->x += 2u;
        soe_cmp16(r, r->x, DP16(r, 0x12u));
    } while (r->x != DP16(r, 0x12u));
    SOE_AT(0xAD1F);
    DP16(r, 0x26u) = (uint16_t)(DP16(r, 0x0Eu) + 0xC800u);
    DP16(r, 0x28u) = 0x007Fu;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Eu) >> 1, 0x0800u);
    DP16(r, 0x2Eu) = r->a;
    r->a = DP16(r, 0x06u);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Eu), 0x0040u);
    DP16(r, 0x0Eu) = r->a;
    DP16(r, 0x10u)++;
    DP16(r, 0x08u)++;
    soe_nz16(r, DP16(r, 0x08u));
    for (;;) {
        SOE_AT_LOOP(0xAD49, r);
        r->a = DP16(r, 0x06u);
        before_2 = r->a;
        soe_carry(r, (before_2 & 0x8000u) != 0);
        r->a = soe_adc16(r, (uint16_t)(before_2 << 1), DP16(r, 0x0Eu));
        DP16(r, 0x12u) = r->a;
        r->x = DP16(r, 0x0Eu);
        SOE_LOAD(0xAD53, r->x);
        r->a = DP16(r, 0x10u);
        soe_nz16(r, r->a);
        soe_carry(r, false);
        do {
            SOE_AT_LOOP(0xAD56, r);
            RAM16(SHADOW_TILEMAP_BUF_ADDR + r->x) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, r->a, ABSI16(r, 0x001Eu, r->y));
            r->x += 2u;
            soe_cmp16(r, r->x, DP16(r, 0x12u));
        } while (r->x != DP16(r, 0x12u));
        SOE_AT(0xAD64);
        DP16(r, 0x26u) = (uint16_t)(DP16(r, 0x0Eu) + 0xC800u);
        DP16(r, 0x28u) = 0x007Fu;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Eu) >> 1, 0x0800u);
        DP16(r, 0x2Eu) = r->a;
        r->a = DP16(r, 0x06u);
        before_3 = r->a;
        r->a = (uint16_t)(before_3 << 1);
        r->x = r->a;
        soe_nz16(r, r->x);
        soe_carry(r, (before_3 & 0x8000u) != 0);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Eu), 0x0040u);
        DP16(r, 0x0Eu) = r->a;
        DP16(r, 0x10u)++;
        DP16(r, 0x08u)++;
        r->a = ABSI16(r, 0x002Au, r->y);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 1u);
        if ((r->a & 1u) == 0) {
            SOE_AT(0xAD9E);
            soe_call_rtl(0x8CB05Fu, r);   /* dialogue_window_pointer_tail_vram_upload */
            r->a = DP16(r, 0x08u);
            soe_cmp16(r, r->a, ABSI16(r, 0x001Eu, r->y));
            if (r->a == ABSI16(r, 0x001Eu, r->y)) {
                SOE_AT(0xADE0);
                dialogue_window_glyph_vram_buffer_alloc_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xADA9);
            saved_y = r->y;
            SOE_PUSH(0xADA9, saved_y);
            saved_x = r->x;
            SOE_PUSH(0xADAA, saved_x);
            saved_a = DP16(r, 0x02u);
            SOE_PUSH(0xADAD, saved_a);
            saved_a_2 = DP16(r, 0x04u);
            SOE_PUSH(0xADB0, saved_a_2);
            saved_a_3 = DP16(r, 0x06u);
            SOE_AT(0xADB3);
            SOE_PUSH(0xADB3, saved_a_3);
            saved_a_4 = DP16(r, 0x08u);
            SOE_PUSH(0xADB6, saved_a_4);
            saved_a_5 = DP16(r, 0x0Eu);
            SOE_PUSH(0xADB9, saved_a_5);
            saved_a_6 = DP16(r, 0x10u);
            SOE_PUSH(0xADBC, saved_a_6);
            r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0080u);
            if ((r->a & 0x0080u) == 0) {
                SOE_AT(0xADC5);
                soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
            }
            SOE_AT(0xADC9);
            DP16(r, 0x10u) = saved_a_6;
            DP16(r, 0x0Eu) = saved_a_5;
            DP16(r, 0x08u) = saved_a_4;
            DP16(r, 0x06u) = saved_a_3;
            DP16(r, 0x04u) = saved_a_2;
            DP16(r, 0x02u) = saved_a;
            r->a = saved_a;
            r->x = saved_x;
            r->y = saved_y;
            soe_nz16(r, r->y);
        } else {
            SOE_AT(0xAD96);
            r->a = DP16(r, 0x08u);
            soe_cmp16(r, r->a, ABSI16(r, 0x001Eu, r->y));
            if (r->a == ABSI16(r, 0x001Eu, r->y)) {
                break;
            }
        }
    }
    SOE_AT(0xAD9D);
}
