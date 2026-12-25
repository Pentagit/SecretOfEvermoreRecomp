/*
 * $80:DA6B angle_to_first_quadrant_index, RTS, 16-bit A, 16-bit X and Y.
 * 8-bit circle angle first-quadrant sine/cosine index fold.
 *
 * Maps an 8-bit circle angle (0..255) into a 64-step first-quadrant sine and cosine table index (0..64) using quadrant
 * symmetry and reflection.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(angle_to_first_quadrant_index, 0x80DA6B, RTS)
{
    SOE_AT(0xDA6B);
    if (r->a >= 0x00C1u) {
        SOE_AT(0xDA7B);
        DP16(r, 0x16u) = (uint16_t)(r->a - 0x00C0u);
        soe_carry(r, true);
        r->a = soe_sbc16(r, 0x0040u, DP16(r, 0x16u));
        return;
    }
    SOE_AT(0xDA70);
    if (r->a >= 0x0081u) {
        SOE_AT(0xDA88);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->a, 0x0080u);
        return;
    }
    SOE_AT(0xDA75);
    soe_cmp16(r, r->a, 0x0041u);
    if (r->a >= 0x0041u) {
        SOE_AT(0xDA8D);
        DP16(r, 0x16u) = (uint16_t)(r->a - 0x0040u);
        soe_carry(r, true);
        r->a = soe_sbc16(r, 0x0040u, DP16(r, 0x16u));
        return;
    }
    SOE_AT(0xDA7A);
}
