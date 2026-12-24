/*
 * $90:8D79 sprite_oam_perspective_scaling_and_draw, RTS, 8-bit A, 16-bit X and Y.
 * Scales sprite dimensions and position by depth perspective ratios before drawing to OAM.
 *
 * Low confidence — Scales sprite dimensions and position by depth perspective ratios before drawing to OAM.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (guess).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u

SOE_ENTRY_DB(sprite_oam_perspective_scaling_and_draw, 0x809033)

SOE_BIND(sprite_oam_perspective_scaling_and_draw, 0x908D79, RTS)
{
    uint16_t saved_a;
    uint16_t saved_y;
    uint16_t saved_x;
    uint16_t saved_y_2;
    bool kept;

    SOE_AT(0x8D79);
    r->p &= (uint8_t)~SOE_M;
    r->a = ((uint16_t)(ABSI16(r, 0x0010u, r->y) << 8 | ABSI16(r, 0x0010u, r->y) >> 8) >> 1) >> 1;
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a >> 1, DP16(r, 0x12u));
    soe_db_write16(r, WRDIVL, r->a);
    r->p |= SOE_M;
    soe_db_write8(r, WRDIVB, ABSI8(r, 0x0012u, r->y));
    soe_set_a8(r, ABSI8(r, 0x0012u, r->y));
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x02u) = ABSI16(r, 0x0014u, r->y);
    DP16(r, 0x04u) = ABSI16(r, 0x0016u, r->y);
    r->a = soe_db_read16(r, RDDIVL);
    saved_a = r->a;
    SOE_PUSH(0x8DA1, saved_a);
    kept = ((r->a >> 3) & 1u) != 0;
    r->a = r->a >> 4;
    soe_carry(r, kept);
    if (r->a != 0) {
        SOE_AT(0x8DA8);
        DP16(r, 0x42u) = r->a;
        DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x5Du));
        DP16(r, 0x5Du)++;
        r->a = LONG16(SOE_DPPTR(r, 0x5Du));
        DP16(r, 0x27u) = r->a;
        soe_nz16(r, r->a);
        do {
            SOE_AT_LOOP(0x8DB4, r);
            r->a = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
            DP16(r, 0x06u) = r->a;
            saved_y = r->y;
            SOE_PUSH(0x8DBC, saved_y);
            saved_x = r->x;
            SOE_PUSH(0x8DBD, saved_x);
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x02u), 0x0010u);
            DP16(r, 0x02u) = r->a;
            DP16(r, 0x42u)--;
            r->x = saved_x;
            r->y = saved_y;
            soe_nz16(r, DP16(r, 0x42u));
        } while (DP16(r, 0x42u) != 0);
        SOE_AT(0x8DD0);
        DP16(r, 0x5Du)--;
    }
    SOE_AT(0x8DD2);
    r->a = saved_a & 0x000Fu;
    if (r->a == 0) {
        SOE_AT(0x8DFE);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x5Du), 0x0030u);
        DP16(r, 0x5Du) = r->a;
        r->p |= SOE_M;
        return;
    }
    SOE_AT(0x8DD8);
    DP16(r, 0x12u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
    r->a = soe_adc16(r, r->a, DP16(r, 0x5Du));
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x14u) = DP16(r, 0x5Fu);
    DP16(r, 0x26u) = LONG16(SOE_DPPTR(r, 0x12u));
    DP16(r, 0x12u)++;
    DP16(r, 0x27u) = LONG16(SOE_DPPTR(r, 0x12u));
    r->a = ABSI16(r, 0x000Cu, r->y) | 0x0030u;
    DP16(r, 0x06u) = r->a;
    saved_y_2 = r->y;
    SOE_PUSH(0x8DF8, saved_y_2);
    soe_nz16(r, r->a);
    soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
    r->y = saved_y_2;
    SOE_AT(0x8DFE);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x5Du), 0x0030u);
    DP16(r, 0x5Du) = r->a;
    r->p |= SOE_M;
}
