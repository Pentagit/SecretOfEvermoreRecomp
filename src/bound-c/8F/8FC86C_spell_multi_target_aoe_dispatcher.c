/*
 * $8F:C86C spell_multi_target_aoe_dispatcher, RTL, 16-bit A, 16-bit X and Y.
 * Multi-target spell hit segment processor and particle compositor.
 *
 * Walks an array of 14-byte spell hit segment descriptors, applying signed offsets in screen space, filtering out
 * particles hidden beneath ground elevation, and submitting active visual slices to the OAM sprite compositor
 * (`$80:960A`). Full disassembly and clean C reconstruction: `docs/disassembly/combat/spell-collision.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(spell_multi_target_aoe_dispatcher, 0x8FC86C, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xC86C);
    r->a = ABSI16(r, 0x0002u, r->x);
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xC8DD);
        return;
    }
    SOE_AT(0xC871);
    DP16(r, 0x42u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 4u);
    r->x = r->a;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xC879, r);
        r->a = ABSI16(r, 0x0003u, r->x) | 0xFF00u;
        r->y = ABS16(r, SPRITE_FREE_LIST_HEAD_ADDR);
        if ((r->a & 0x0080u) == 0) {
            SOE_AT(0xC887);
            r->a &= 0x00FFu;
        }
        SOE_AT(0xC88A);
        r->a = (uint16_t)(r->a + DP16(r, 0x08u));
        soe_nz16(r, r->a);
        if ((int16_t)r->a >= 0) {
            SOE_AT(0xC88F);
            if (!(r->p & SOE_Z)) {
                SOE_AT(0xC891);
                ABSI16(r, 0x0004u, r->y) = r->a;
                r->a = ABSI16(r, 0x0007u, r->x) | 0xFF00u;
                if ((r->a & 0x0080u) == 0) {
                    SOE_AT(0xC89F);
                    r->a &= 0x00FFu;
                }
                SOE_AT(0xC8A2);
                ABSI16(r, 0x0006u, r->y) = (uint16_t)(r->a + DP16(r, 0x02u));
                r->a = ABSI16(r, 0x0009u, r->x) | 0xFF00u;
                if ((r->a & 0x0080u) == 0) {
                    SOE_AT(0xC8B3);
                    r->a &= 0x00FFu;
                }
                SOE_AT(0xC8B6);
                soe_carry(r, false);
                r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
                ABSI16(r, 0x0008u, r->y) = r->a;
                ABSI16(r, 0x000Au, r->y) = DP16(r, 0x06u);
                ABSI16(r, 0x000Cu, r->y) = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
                r->a = ABSI16(r, 0x0001u, r->x);
                ABSI16(r, 0x000Du, r->y) = r->a;
                saved_x = r->x;
                SOE_PUSH(0xC8CD, saved_x);
                soe_nz16(r, r->a);
                soe_call_rtl(0x80960Au, r);   /* oam_depth_sorted_sprite_insert_node */
                r->x = saved_x;
            }
        }
        SOE_AT(0xC8D3);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 0x000Eu);
        DP16(r, 0x42u)--;
        r->x = r->a;
        soe_nz16(r, DP16(r, 0x42u));
        if (DP16(r, 0x42u) == 0) {
            SOE_AT(0xC8DD);
            return;
        }
    }
}
