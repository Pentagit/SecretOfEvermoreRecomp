/*
 * $8C:A928 dialogue_glyph_decode_and_width_lookup, RTL, 16-bit A, 16-bit X and Y.
 * "Dialogue window: decode character code and lookup proportional width".
 *
 * Evaluates a character code for dialogue rendering: 1. Compares with ASCII space (`0x0020`); if matched, returns
 * default space width (4 pixels). 2. Otherwise, calculates relative offset from space and indexes the font table in ROM
 * Bank `$C4` (`$C4:0000,X`) to extract proportional width (`header + 1`) and scanline bitplane offsets.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_BIND(dialogue_glyph_decode_and_width_lookup, 0x8CA928, RTL)
{
    uint16_t io_value;
    uint16_t saved_y;
    uint16_t before;
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t saved_y_2;
    uint16_t saved_x_2;
    uint16_t before_2;
    uint16_t before_3;

    SOE_AT(0xA928);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, 0x0020u);
    if (!(r->p & SOE_Z)) {
        goto at_A932;
    }
    SOE_AT(0xA92E);
    r->a = ABSI16(r, 0x0004u, r->y);
    soe_nz16(r, r->a);
    return;
at_A932:
    SOE_AT(0xA932);
    DP16(r, 0x12u) = r->a;
    r->x = (uint16_t)(r->a + DP16(r, 0x92u));
    SOE_LOAD(0xA937, r->x);
    DP16(r, 0x08u) = (uint16_t)((ROM16(0xC40000u + r->x) & 0x00FFu) + 1u);
    DP16(r, 0x16u) = ABSI16(r, 0x0026u, r->y);
    r->a = (uint16_t)(((DP16(r, 0x46u) & 0x00F8u) << 8 | (DP16(r, 0x46u) & 0x00F8u) >> 8) | ABSI16(r, 0x001Eu, r->y));
    r->x = (uint16_t)(((DP16(r, 0x48u) & 7u) << 1) + ABSI16(r, 0x0026u, r->y));
    soe_db_write16(r, WRMPYA, r->a);
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x48u), io_value);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x0Cu) = (uint16_t)(r->a + ABSI16(r, 0x001Au, r->y) + (r->p & SOE_C));
    DP16(r, 0x02u) = ABSI16(r, 0x0020u, r->y);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x12u) << 1), ABSI16(r, 0x0018u, r->y));
    saved_y = r->y;
    SOE_PUSH(0xA977, saved_y);
    DP16(r, 0x0Au) = r->a;
    r->y = r->a;
    r->a = DP16(r, 0x46u) & 7u;
    before = r->a;
    DP16(r, 0x06u) = (uint16_t)(before << 1);
    DP16(r, 0x42u) = 8u;
    r->a = (uint16_t)(ABS16(r, FONT_GLYPH_HEIGHT_ADDR) + 1u);
    DP16(r, 0x32u) = r->a;
    caller_db = r->db;
    r->db = 0x7Fu;
    soe_nz8(r, 0x7Fu);
    soe_carry(r, (before & 0x8000u) != 0);
at_A994:
    SOE_AT_LOOP(0xA994, r);
    saved_x = r->x;
    SOE_PUSH(0xA994, saved_x);
    r->x = DP16(r, 0x06u);
    SOE_LOAD(0xA998, r->x);
    r->a = 0x00FFu;
    soe_nz16(r, r->x);
    switch (r->x) {
    case 0u: goto at_A9AF;
    case 2u: goto at_A9B2;
    case 4u: goto at_A9B6;
    case 6u: goto at_A9BB;
    case 8u: goto at_A9BC;
    case 0x000Au: goto at_A9BD;
    case 0x000Cu: goto at_A9BE;
    case 0x000Eu: goto at_A9BF;
    case 0x0010u: goto at_A9C0;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA99Du + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A9BB:
    SOE_AT(0xA9BB);
    r->a = (uint16_t)(r->a << 1);
at_A9BC:
    SOE_AT(0xA9BC);
    r->a = (uint16_t)(r->a << 1);
at_A9BD:
    SOE_AT(0xA9BD);
    r->a = (uint16_t)(r->a << 1);
at_A9BE:
    SOE_AT(0xA9BE);
    r->a = (uint16_t)(r->a << 1);
at_A9BF:
    SOE_AT(0xA9BF);
    r->a = (uint16_t)(r->a << 1);
    goto at_A9C0;
at_A9B6:
    SOE_AT(0xA9B6);
    r->a = ((uint16_t)(r->a << 8 | r->a >> 8) >> 1) >> 1;
    goto at_A9C0;
at_A9B2:
    SOE_AT(0xA9B2);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8) >> 1;
    goto at_A9C0;
at_A9AF:
    SOE_AT(0xA9AF);
    r->a = (uint16_t)(r->a << 8 | r->a >> 8);
at_A9C0:
    SOE_AT(0xA9C0);
    DP16(r, 0x0Eu) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x46u) & 7u, DP16(r, 0x08u));
    r->a++;
    if ((int16_t)(r->a - DP16(r, 0x42u)) >= 0) {
        goto at_AA01;
    }
    SOE_AT(0xA9CF);
    r->a = (uint16_t)((r->a & 7u) << 1);
    r->x = r->a;
    SOE_LOAD(0xA9D3, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, false);
    switch (r->x) {
    case 4u: goto at_A9F0;
    case 6u: goto at_A9F5;
    case 8u: goto at_A9F6;
    case 0x000Au: goto at_A9F7;
    case 0x000Cu: goto at_A9F8;
    case 0x000Eu: goto at_A9F9;
    case 0x0010u: goto at_A9FA;
    default: break;
    }
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xA9D7u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_A9F5:
    SOE_AT(0xA9F5);
    r->a = (uint16_t)(r->a << 1);
at_A9F6:
    SOE_AT(0xA9F6);
    r->a = (uint16_t)(r->a << 1);
at_A9F7:
    SOE_AT(0xA9F7);
    r->a = (uint16_t)(r->a << 1);
at_A9F8:
    SOE_AT(0xA9F8);
    r->a = (uint16_t)(r->a << 1);
at_A9F9:
    SOE_AT(0xA9F9);
    r->a = (uint16_t)(r->a << 1);
    goto at_A9FA;
at_A9F0:
    SOE_AT(0xA9F0);
    r->a = ((uint16_t)(r->a << 8 | r->a >> 8) >> 1) >> 1;
at_A9FA:
    SOE_AT(0xA9FA);
    DP16(r, 0x0Eu) = (r->a ^ DP16(r, 0x0Eu)) & 0xFF00u;
at_AA01:
    SOE_AT(0xAA01);
    r->p |= SOE_M;
    DP8(r, 0x12u) = (DP8(r, 0x0Fu) ^ 0xFFu) & RAM8(ROOM_METATILE_GRID_ADDR + r->y);
    RAM8(ROOM_METATILE_GRID_ADDR + r->y) = (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Fu)) | DP8(r, 0x12u);
    DP8(r, 0x12u) = (DP8(r, 0x0Fu) ^ 0xFFu) & RAM8(0x10001u + r->y);
    RAM8(0x10001u + r->y) = (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Fu)) | DP8(r, 0x12u);
    soe_set_a8(r, (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Fu)) | DP8(r, 0x12u));
    r->p &= (uint8_t)~SOE_M;
    saved_y_2 = r->y;
    SOE_PUSH(0xAA2E, saved_y_2);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, DP16(r, 0x02u));
    r->y = (uint16_t)(r->a + DP16(r, 0x02u) + (r->p & SOE_C));
    r->p |= SOE_M;
    DP8(r, 0x12u) = (DP8(r, 0x0Eu) ^ 0xFFu) & RAM8(ROOM_METATILE_GRID_ADDR + r->y);
    RAM8(ROOM_METATILE_GRID_ADDR + r->y) = (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Eu)) | DP8(r, 0x12u);
    DP8(r, 0x12u) = (DP8(r, 0x0Eu) ^ 0xFFu) & RAM8(0x10001u + r->y);
    RAM8(0x10001u + r->y) = (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Eu)) | DP8(r, 0x12u);
    soe_set_a8(r, (ROM8(0xC40000u + saved_x) & DP8(r, 0x0Eu)) | DP8(r, 0x12u));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)(saved_x + 2u);
    soe_carry(r, true);
    r->x = r->a;
    r->a = soe_sbc16(r, r->a, 0x0010u);
    r->y = saved_y_2;
    soe_cmp16(r, r->a, DP16(r, 0x16u));
    if ((int16_t)(r->a - DP16(r, 0x16u)) < 0) {
        goto at_AA72;
    }
    SOE_AT(0xAA6F);
    r->a = DP16(r, 0x16u);
    r->x = r->a;
at_AA72:
    SOE_AT(0xAA72);
    DP16(r, 0x32u)--;
    r->y += 2u;
    soe_nz16(r, DP16(r, 0x32u));
    if (DP16(r, 0x32u) == 0) {
        goto at_AA7B;
    }
    SOE_AT(0xAA78);
    goto at_A994;
at_AA7B:
    SOE_AT(0xAA7B);
    saved_x_2 = r->x;
    SOE_PUSH(0xAA7B, saved_x_2);
    r->db = 0u;
    DP16(r, 0x27u) = 0x7FA0u;
    DP16(r, 0x26u) = DP16(r, 0x0Au);
    DP16(r, 0x2Eu) = DP16(r, 0x0Cu);
    r->a = (uint16_t)(RAM16(FONT_GLYPH_HEIGHT_ADDR) + 1u);
    before_2 = r->a;
    r->a = (uint16_t)(before_2 << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before_2 & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    r->db = 0x7Fu;
    r->a = DP16(r, 0x42u);
    r->x = (uint16_t)(((DP16(r, 0x48u) & 7u) << 1) + RAM16(0x0016u));
    if ((int16_t)(r->a - DP16(r, 0x08u)) >= 0) {
        goto at_AACC;
    }
    SOE_AT(0xAAAC);
    DP16(r, 0x42u) = (uint16_t)(r->a + 8u);
    DP16(r, 0x32u) = RAM16(FONT_GLYPH_HEIGHT_ADDR);
    DP16(r, 0x0Cu) += DP16(r, 0x02u);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x02u));
    r->a = soe_adc16(r, r->a, DP16(r, 0x02u));
    DP16(r, 0x0Au) = r->a;
    r->y = r->a;
    soe_nz16(r, r->y);
    goto at_A994;
at_AACC:
    SOE_AT(0xAACC);
    r->db = caller_db;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x06u) >> 1, DP16(r, 0x08u));
    soe_cmp16(r, r->a, DP16(r, 0x42u));
    if ((int16_t)(r->a - DP16(r, 0x42u)) < 0) {
        goto at_AAF6;
    }
    SOE_AT(0xAAD7);
    DP16(r, 0x27u) = 0x7FA0u;
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Au), DP16(r, 0x02u));
    DP16(r, 0x26u) = (uint16_t)(r->a + DP16(r, 0x02u) + (r->p & SOE_C));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x0Cu), DP16(r, 0x02u));
    DP16(r, 0x2Eu) = r->a;
    r->a = (uint16_t)(ABS16(r, FONT_GLYPH_HEIGHT_ADDR) + 1u);
    before_3 = r->a;
    r->a = (uint16_t)(before_3 << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before_3 & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
at_AAF6:
    SOE_AT(0xAAF6);
    r->a = DP16(r, 0x08u);
    r->y = saved_y;
    soe_nz16(r, r->y);
}
