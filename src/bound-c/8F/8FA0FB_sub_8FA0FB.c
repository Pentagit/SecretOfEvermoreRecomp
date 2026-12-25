/*
 * $8F:A0FB sub_8FA0FB, RTS, 16-bit A, 16-bit X and Y.
 * CDL subroutine.
 *
 * CDL-identified subroutine entry point in ROM at $8F:A0FB.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void eval_tile_collision_bind(soe_regs r);   /* $90:9DE8 */
void update_entity_plane_bind(soe_regs r);   /* $8F:A914 */

SOE_BIND(sub_8FA0FB, 0x8FA0FB, RTS)
{
    uint16_t pulled;
    uint16_t saved_a;
    uint16_t stacked;
    uint16_t pulled_2;
    uint16_t pulled_3;
    uint16_t pulled_4;

    SOE_AT(0xA0FB);
    r->x = DP16(r, 0x52u);
    SOE_LOAD(0xA0FB, r->x);
    r->a = ROM16(0x8FA3F8u + r->x) & 0x000Eu;
    if (r->a != 0) {
        SOE_AT(0xA106);
        DP16(r, 0x02u) = r->a;
        r->x = DP16(r, 0x56u);
        SOE_LOAD(0xA108, r->x);
        r->x = RAM16(0x10002u + r->x);
        SOE_LOAD(0xA10E, r->x);
        r->a = RAM16(0x10004u + r->x);
        DP16(r, 0x50u) = r->a;
        DP16(r, 0x06u) = r->a;
        soe_nz16(r, r->a);
        eval_tile_collision_bind(soe_pass(r));
        DP16(r, 0x54u) = r->a;
        r->x = r->a;
        SOE_LOAD(0xA11D, r->x);
        r->a = ROM16(0x8FA408u + r->x) & DP16(r, 0x02u);
        if (r->a != 0) {
            SOE_AT(0xA126);
            if ((r->a & 4u) == 0) {
                SOE_AT(0xA139);
                if ((r->a & 2u) == 0) {
                    SOE_AT(0xA14C);
                    if ((r->a & 8u) == 0) {
                        goto at_A15F;
                    }
                    SOE_AT(0xA151);
                    DP16(r, 0x56u) += 2u;
                    DP16(r, 0x66u)++;
                    r->a = 9u;
                } else {
                    SOE_AT(0xA13E);
                    DP16(r, 0x56u) += 2u;
                    DP16(r, 0x66u)++;
                    r->a = 8u;
                }
            } else {
                SOE_AT(0xA12B);
                DP16(r, 0x56u) += 2u;
                DP16(r, 0x66u)++;
                r->a = 2u;
            }
            SOE_AT(0xA3B1);
            DP16(r, 0x08u) = r->a;
            DP16(r, 0x52u) = DP16(r, 0x54u);
            r->a = DP16(r, 0x06u);
            DP16(r, 0x50u) = r->a;
            soe_nz16(r, r->a);
            update_entity_plane_bind(soe_pass(r));
            DP8(r, 0x68u) = DP8(r, 0x44u);
            soe_set_a8(r, DP8(r, 0x44u));
            pulled = soe_pull16(0x8FA3C7u);
            r->a = (uint16_t)(pulled - 1u);
            if (r->a == 0) {
                SOE_AT(0xA3CF);
                pulled_2 = soe_pull16(0x8FA3CFu);
                r->a = pulled_2;
                soe_nz16(r, r->a);
                soe_carry(r, true);
                return;
            }
            SOE_AT(0xA3CB);
            saved_a = r->a;
            SOE_PUSH(0xA3CB, saved_a);
            SOE_AT(0x9F43);
            stacked = soe_stack16(0x8F9F43u);
            r->x = stacked;
            SOE_LOAD(0x9F45, r->x);
            r->a = stacked;
            soe_nz16(r, r->x);
            soe_call_rts(0x8F0000u | LONG16(0x8F0000u | (0xA3D8u + r->x)), r);   /* a jump: the handler returns for this routine
                */
            return;
        }
    }
at_A15F:
    SOE_AT(0xA15F);
    SOE_AT(0xA3D4);
    pulled_3 = soe_pull16(0x8FA3D4u);
    pulled_4 = soe_pull16(0x8FA3D5u);
    r->a = pulled_4;
    soe_nz16(r, r->a);
    soe_carry(r, false);
}
