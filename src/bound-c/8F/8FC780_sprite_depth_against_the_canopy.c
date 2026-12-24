/*
 * $8F:C780 sprite_depth_against_the_canopy, RTL, 16-bit A, 16-bit X and Y.
 * Sprite depth against the canopy.
 *
 * Sprite depth against the canopy.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sub_8FC7C4_bind(soe_regs r);   /* $8F:C7C4 */

SOE_ENTRY_DB(sprite_depth_against_the_canopy, 0x8FC7C4)

SOE_BIND(sprite_depth_against_the_canopy, 0x8FC780, RTL)
{
    SOE_AT(0xC780);
    r->a = ABSI16(r, 0x003Cu, r->y);
    r->x = r->a;
    r->a ^= 0x0800u;
    if ((r->a & 0x0F00u) != 0) {
        SOE_AT(0xC793);
        DP16(r, 0x12u) = r->a & 0x0030u;
        r->a = ABSI16(r, 0x0018u, r->y) & 0x0030u;
        soe_cmp16(r, r->a, DP16(r, 0x12u));
        if (r->a == DP16(r, 0x12u)) {
            SOE_AT(0xC7A9);
            r->a = r->x;
            if ((r->a & 0x1000u) != 0) {
                SOE_AT(0xC7C1);
                r->a = 0xCC30u;
                soe_nz16(r, r->a);
                sub_8FC7C4_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xC7AF);
            r->a ^= 0x0400u;
            if ((r->a & 0x0F00u) == 0) {
                SOE_AT(0xC7BC);
                r->a = 0xFC20u;
                soe_nz16(r, r->a);
                sub_8FC7C4_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xC7B7);
            r->a = 0xCC20u;
            soe_nz16(r, r->a);
            sub_8FC7C4_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xC7A2);
        if (r->p & SOE_N) {
            SOE_AT(0xC7C1);
            r->a = 0xCC30u;
            soe_nz16(r, r->a);
            sub_8FC7C4_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xC7A4);
        r->a = 0xCC20u;
        soe_nz16(r, r->a);
        sub_8FC7C4_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xC78C);
    DP16(r, 0x08u) = r->d;
    ABSI16(r, 0x0084u, r->y) = r->d;
    r->a = r->d;
    soe_nz16(r, r->a);
}
