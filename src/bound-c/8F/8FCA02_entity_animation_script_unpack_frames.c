/*
 * $8F:CA02 entity_animation_script_unpack_frames, RTL, 16-bit A, 16-bit X and Y.
 * Unpack multi-frame animation stream descriptors to entity buffer.
 *
 * Unpacks multi-frame entity animation definition stream from `[<$5D]`. Reads frame count, duration, and 24-bit sprite
 * definitions, storing into entity animation record buffer at X stepping by 14 bytes per frame.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(entity_animation_script_unpack_frames, 0x8FCA02, RTL)
{
    SOE_AT(0xCA02);
    r->y = DP16(r, 0x5Du);
    SOE_LOAD(0xCA02, r->y);
    DP16(r, 0x5Du) = 0u;
    r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) & 0x00FFu;
    ABSI16(r, 0x0002u, r->x) = r->a;
    DP16(r, 0x16u) = r->a;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 4u);
    r->x = r->a;
    r->y++;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xCA17, r);
        DP16(r, 0x18u) = LONG16(SOE_DPPTR(r, 0x5Du) + r->y) & 0x00FFu;
        r->y++;
        r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
        DP16(r, 0x1Au) = r->a;
        ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->a;
        r->y++;
        r->a = LONG16(SOE_DPPTR(r, 0x5Du) + r->y);
        DP16(r, 0x1Bu) = r->a;
        ABSI16(r, 0x0001u, r->x) = r->a;
        r->y += 2u;
        soe_nz16(r, r->y);
        for (;;) {
            SOE_AT_LOOP(0xCA3C, r);
            DP16(r, 0x16u)--;
            soe_nz16(r, DP16(r, 0x16u));
            if (DP16(r, 0x16u) == 0) {
                SOE_AT(0xCA4D);
                DP16(r, 0x5Du) = r->y;
                return;
            }
            SOE_AT(0xCA40);
            soe_carry(r, false);
            r->a = soe_adc16(r, r->x, 0x000Eu);
            DP16(r, 0x18u)--;
            r->x = r->a;
            soe_nz16(r, DP16(r, 0x18u));
            if (DP16(r, 0x18u) == 0) {
                break;
            }
            SOE_AT(0xCA32);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = DP16(r, 0x1Au);
            r->a = DP16(r, 0x1Bu);
            ABSI16(r, 0x0001u, r->x) = r->a;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xCA4A);
    }
}
