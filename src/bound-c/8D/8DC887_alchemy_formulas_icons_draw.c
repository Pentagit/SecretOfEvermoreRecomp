/*
 * $8D:C887 alchemy_formulas_icons_draw, RTS, 16-bit A, 16-bit X and Y.
 * Alchemy Formulas screen: the ingredient icons of each formula.
 *
 * Draws two ingredient icons per formula on the ring. The place goes by ring slot (slot 8 on top), while the text rows
 * skip empty slots. That fits as long as the ring is filled from slot 8 down, as `alchemy_ring_put` does. A ring filled
 * from slot 0, as our test kit did until 2026-12-22, shows its icons apart from their rows. A gap in the ring moves the
 * icons below it, too.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_formulas_icons_draw, 0x809033)

SOE_BIND(alchemy_formulas_icons_draw, 0x8DC887, RTS)
{
    uint16_t saved_x;
    uint16_t saved_x_2;

    SOE_AT(0xC887);
    r->y = 8u;
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0xC88A, r);
        r->a = ABSI16(r, RING_EQUIPPED_ALCH_0_ADDR, r->y) & 0x00FFu;
        soe_cmp16(r, r->a, 0x00FFu);
        if (r->a != 0x00FFu) {
            SOE_AT(0xC895);
            r->x = (uint16_t)(r->a << 1);
            SOE_LOAD(0xC896, r->x);
            saved_x = r->x;
            SOE_PUSH(0xC89B, saved_x);
            r->a = ROM16(0xC4601Fu + r->x) & 0x00FFu;
            DP16(r, 0x12u) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
            r->x = r->a;
            SOE_LOAD(0xC8A5, r->x);
            DP16(r, 0x26u) = ROM16(0xC45CC7u + r->x);
            DP16(r, 0x27u) = ROM16(0xC45CC8u + r->x);
            DP16(r, 0x02u) = 0x00C2u;
            DP16(r, 0x04u) = ROM16(0x8DC8FCu + r->y) & 0x00FFu;
            saved_x_2 = r->y;
            SOE_PUSH(0xC8C1, saved_x_2);
            DP16(r, 0x06u) = 0x0036u;
            r->a = 0x0036u;
            r->x = r->y;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            r->x = saved_x;
            SOE_LOAD(0xC8CD, r->x);
            r->a = ROM16(0xC46020u + r->x) & 0x00FFu;
            DP16(r, 0x12u) = r->a;
            soe_carry(r, false);
            r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x12u));
            r->x = r->a;
            SOE_LOAD(0xC8DB, r->x);
            DP16(r, 0x26u) = ROM16(0xC45CC7u + r->x);
            DP16(r, 0x27u) = ROM16(0xC45CC8u + r->x);
            DP16(r, 0x02u) = 0x00E2u;
            DP16(r, 0x06u) = 0x0036u;
            r->a = 0x0036u;
            soe_nz16(r, r->a);
            soe_call_rtl(0x809033u, r);   /* direct_sprite_draw_oam */
            r->x = saved_x;
            r->y = saved_x_2;
        }
        SOE_AT(0xC8F8);
        r->y--;
        soe_nz16(r, r->y);
    } while ((int16_t)r->y >= 0);
    SOE_AT(0xC8FB);
}
