/*
 * $91:97E5 alchemy_effect_check_target_proximity, RTL, 16-bit A, 16-bit X and Y.
 * Check collision proximity between alchemy effect slot and target entity.
 *
 * Target proximity / collision detection check for alchemy particle slots. Reads target entity position `(+$1A,X,
 * +$1C,X)` and calculates horizontal delta relative to particle `+$48,Y` and vertical delta relative to `+$4A,Y`
 * (adjusting for sprite elevation `+$1E,X`). Returns `SEC` if within collision box ($|\Delta X| < 16$ and $|\Delta Y| <
 * 32$), else `CLC`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(alchemy_effect_check_target_proximity, 0x9197E5, RTL)
{
    SOE_AT(0x97E5);
    r->x = ABSI16(r, 0x002Cu, r->y);
    r->x = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABSI16(r, 0x001Au, r->x), ABSI16(r, 0x0048u, r->y));
    r->a = soe_sbc16(r, r->a, 0xFFF8u);
    r->a &= 0x7FFFu;
    soe_cmp16(r, r->a, 0x0010u);
    if ((int16_t)(r->a - 0x0010u) >= 0) {
        SOE_AT(0x9821);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x97FE);
    soe_carry(r, true);
    r->a = soe_sbc16(r, (uint16_t)(((ABSI16(r, 0x001Eu, r->x) ^ 0x7FFFu) >> 4) - 0x0800u + ABSI16(r, 0x001Cu, r->x)), ABSI16(r,
        0x004Au, r->y));
    r->a = soe_sbc16(r, r->a, 0xFFF0u);
    r->a &= 0x7FFFu;
    soe_cmp16(r, r->a, 0x0020u);
    if ((int16_t)(r->a - 0x0020u) >= 0) {
        SOE_AT(0x9821);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x981F);
    soe_carry(r, true);
}
