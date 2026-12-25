/*
 * $8C:A753 dialogue_glyph_stream_vram, RTL, 16-bit A, 16-bit X and Y.
 * Commit dialogue window glyph tiles to VRAM via DMA channel 1.
 *
 * Streams newly rasterized dialogue window glyph tiles from Bank `$7F` into SNES VRAM: - Configures DMA channel 1 source
 * address to `$7FA0` in Bank `$7F`. - Sets destination VRAM word address into `DP $2E`. - Determines tile transfer byte
 * count based on character height in tiles. - Calls `$80:8650` (`vram_dma_upload_tile_block`) to initiate the DMA
 * transfer. - Updates cursor position by looking up character width in table `$C4:0C02`. - Full clean C decompilation:
 * `docs/disassembly/ui/dialogue-glyphs.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_OWN_DB(dialogue_glyph_stream_vram)

SOE_BIND(dialogue_glyph_stream_vram, 0x8CA753, RTL)
{
    uint16_t saved_x_2;
    uint16_t before;
    uint16_t saved_x;
    uint8_t pulled;
    uint16_t before_2;
    uint16_t pulled_2;

    SOE_AT(0xA753);
    saved_x_2 = r->x;
    r->db = 0u;
    DP16(r, 0x27u) = 0x7FA0u;
    DP16(r, 0x26u) = DP16(r, 0x0Au);
    DP16(r, 0x2Eu) = DP16(r, 0x0Cu);
    r->a = (uint16_t)(RAM16(FONT_GLYPH_HEIGHT_ADDR) + 1u);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->db = 0x7Fu;
    r->a = DP16(r, 0x42u);
    r->x = saved_x_2;
    if ((int16_t)(r->a - DP16(r, 0x08u)) >= 0) {
        SOE_AT(0xA798);
        pulled = soe_pull8(0x8CA798u);
        r->db = pulled;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x06u) >> 1, DP16(r, 0x08u));
        soe_cmp16(r, r->a, DP16(r, 0x42u));
        if ((int16_t)(r->a - DP16(r, 0x42u)) < 0) {
            SOE_AT(0xA7C2);
            pulled_2 = soe_pull16(0x8CA7C4u);
            r->a = DP16(r, 0x08u);
            r->y = pulled_2;
            soe_nz16(r, r->y);
            return;
        }
        SOE_AT(0xA7A3);
        DP16(r, 0x27u) = 0x7FA0u;
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x02u));
        DP16(r, 0x26u) = (uint16_t)(r->a + DP16(r, 0x02u) + (r->p & SOE_C));
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x0Cu), DP16(r, 0x02u));
        DP16(r, 0x2Eu) = r->a;
        r->a = (uint16_t)(ABS16(r, FONT_GLYPH_HEIGHT_ADDR) + 1u);
        before_2 = r->a;
        r->a = (uint16_t)(before_2 << 1);
        r->x = r->a;
        soe_nz16(r, r->x);
        soe_carry(r, (before_2 & 0x8000u) != 0);
        vram_dma_upload_tile_block_bind(soe_pass(r));
        SOE_AT(0xA7C2);
        pulled_2 = soe_pull16(0x8CA7C4u);
        r->a = DP16(r, 0x08u);
        r->y = pulled_2;
        soe_nz16(r, r->y);
        return;
    }
    SOE_AT(0xA778);
    DP16(r, 0x42u) = (uint16_t)(r->a + 8u);
    DP16(r, 0x32u) = RAM16(FONT_GLYPH_HEIGHT_ADDR);
    DP16(r, 0x0Cu) += DP16(r, 0x02u);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x02u));
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x0Au) = r->a;
    r->y = r->a;
    SOE_AT(0xA60C);
    saved_x = r->x;
    SOE_PUSH(0xA610, saved_x);
    r->a = ROM16(0xC40000u + r->x);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xA611, r->x);
    r->a &= 0x00FFu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA619u + r->x)), r);   /* a jump: the handler returns for this routine */
}
