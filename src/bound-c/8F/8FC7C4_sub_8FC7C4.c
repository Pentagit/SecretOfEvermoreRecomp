/*
 * Routine: sub_8FC7C4 ($8F:C7C4)
 * Screen/camera coordinate projection and depth bounds calculation for entity slot Y.
 */

#include "soe.h"
#include "soe_ram.h"

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8FC7C4, 0x8FC7C4, RTL)
{
    SOE_AT(0xC7C4);
    DP16(r, 0x06u) = r->a;
    r->a = ABSI16(r, 0x000Cu, r->y);
    if (r->a == 0) {
        SOE_AT(0xC7CB);
        r->a |= 0x0200u;
    }
    SOE_AT(0xC7CE);
    DP16(r, 0x06u) |= r->a;
    DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) - DP16(r, 0x59u));
    DP16(r, 0x04u) = (uint16_t)(ABSI16(r, 0x001Cu, r->y) - DP16(r, 0x5Bu));
    r->a = ABSI16(r, 0x0018u, r->y) & 0x0030u;
    if (r->a == 0) {
        SOE_AT(0xC7E8);
        r->a = RAM16(CAMERA_SCROLL_MODE_ADDR);
        if (r->a == 2u) {
            SOE_AT(0xC7F1);
            DP16(r, 0x02u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) - ABS16(r, PPU_SHADOW_BG1HOFS_ADDR));
            DP16(r, 0x04u) = (uint16_t)(ABSI16(r, 0x001Cu, r->y) - ABS16(r, PPU_SHADOW_BG1VOFS_ADDR) + 1u);
        }
        SOE_AT(0xC804);
        r->a = r->d;
    }
    SOE_AT(0xC805);
    soe_carry(r, ((r->a ^ 0x0030u) & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)((r->a ^ 0x0030u) << 1), 0x0040u);
    r->a = soe_adc16(r, r->a, DP16(r, 0x04u));
    if ((r->a & 0xFE00u) != 0) {
        SOE_AT(0xC81D);
        DP16(r, 0x08u) = r->d;
        ABSI16(r, 0x0084u, r->y) = r->d;
        r->a = r->d;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xC813);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, 0x0080u);
    DP16(r, 0x08u) = r->a;
    ABSI16(r, 0x0084u, r->y) = r->a;
}
