/*
 * $8C:BAAB dialogue_window_border_tilemap_clear, RTL, 16-bit A, 16-bit X and Y.
 * Clears dialogue window interior tiles and draws ornamental border and corner tiles in the UI tilemap buffer.
 *
 * Low confidence — Clears dialogue window interior tiles and draws ornamental border and corner tiles in the UI tilemap
 * buffer.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

SOE_ENTRY_DB(dialogue_window_border_tilemap_clear, 0x8CA5A2)

SOE_BIND(dialogue_window_border_tilemap_clear, 0x8CBAAB, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xBAAB);
    soe_db_write16(r, WRMPYA, (uint16_t)((ABSI16(r, 0x002Eu, r->y) << 8 | ABSI16(r, 0x002Eu, r->y) >> 8) | ABSI16(r, 0x002Cu,
        r->y)));
    SOE_AT(0xBAB7);
    r->a = soe_db_read16(r, RDMPYL);
    ABSI16(r, 0x0030u, r->y) = r->a;
    ABSI16(r, 0x0036u, r->y) = r->d;
    soe_db_write16(r, WRDIVL, ABSI16(r, 0x000Eu, r->y));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, 0x002Eu, r->y));
    soe_set_a8(r, ABSI8(r, 0x002Eu, r->y));
    r->p &= (uint8_t)~SOE_M;
    r->x = 0u;
    SOE_AT(0xBAD7);
    SOE_AT(0xBADA);
    SOE_AT(0xBADC);
    r->a = soe_db_read16(r, RDDIVL);
    ABSI16(r, 0x0032u, r->y) = r->a;
    soe_db_write16(r, WRDIVL, (uint16_t)(ABSI16(r, 0x0020u, r->y) - ABSI16(r, 0x000Cu, r->y)));
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, 4u);
    soe_set_a8(r, 4u);
    r->p &= (uint8_t)~SOE_M;
    SOE_AT(0xBAF7);
    SOE_AT(0xBAFA);
    SOE_AT(0xBAFC);
    r->a = soe_db_read16(r, RDDIVL);
    ABSI16(r, 0x0034u, r->y) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x0032u, r->y) >> 1, ABSI16(r, 0x000Au, r->y));
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
    r->a = ABSI16(r, 0x000Cu, r->y);
    ABSI16(r, 0x0002u, r->y) = r->a;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xBB13, r);
        r->a = ROM16(0x8CB5F2u + r->x) & 0x00FFu;
        r->x++;
        soe_nz16(r, r->a);
        if (r->a == 0) {
            SOE_AT(0xBB71);
            return;
        }
        SOE_AT(0xBB1D);
        DP16(r, 0x12u) = r->a;
        r->y = (uint16_t)(r->a - 0x0020u);
        SOE_LOAD(0xBB23, r->y);
        r->a = LONG16(SOE_DPPTR(r, 0x92u) + r->y) & 0x00FFu;
        r->y = DP16(r, 0x8Eu);
        SOE_LOAD(0xBB29, r->y);
        r->a = r->a >> 1;
        DP16(r, 0x14u) = r->a;
        r->a = (uint16_t)(r->a + ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) - ABSI16(r, 0x000Au, r->y));
        if ((int16_t)(r->a - ABSI16(r, 0x000Eu, r->y)) >= 0) {
            SOE_AT(0xBB3B);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = (uint16_t)((ABSI16(r, 0x0032u, r->y) >> 1) + ABSI16(r, 0x000Au, r->y));
            ABSI16(r, 0x0002u, r->y) = (uint16_t)(ABSI16(r, 0x0034u, r->y) + ABSI16(r, 0x0002u, r->y));
        }
        SOE_AT(0xBB50);
        soe_carry(r, true);
        r->a = soe_sbc16(r, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y), DP16(r, 0x14u));
        DP16(r, 0x46u) = r->a;
        DP16(r, 0x48u) = ABSI16(r, 0x0002u, r->y);
        saved_x = r->x;
        SOE_PUSH(0xBB5D, saved_x);
        r->a = DP16(r, 0x12u);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CA5A2u, r);   /* font_glyph_bitmap_blit */
        soe_carry(r, false);
        r->a = soe_adc16(r, ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y), ABSI16(r, 0x0032u, r->y));
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) = r->a;
        r->x = saved_x;
    }
}
