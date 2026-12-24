/*
 * $90:A2A2 map_anim_tile_channel_search_or_activate, RTL, 16-bit A, 16-bit X and Y.
 * Map Background Tile Animation Channel Search & Activator.
 *
 * Searches and activates background tile animation channels: - Scans descriptor slot table `$7E:507D`..`$7E:509D`
 * looking up property keys in room blob `[$A7]`. - Matches channel key against DP `$06`. - Initializes channel state:
 * sets frame index `$7E:4FE6,X = 0`, delay timer `$7E:5018,X` from descriptor byte, and loop repeat count `$7E:504A,X`
 * (`0xFF` for infinite looping). Full clean C decompilation: `docs/disassembly/maps/tile-animation.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(map_anim_tile_channel_search_or_activate, 0x90A2A2, RTL)
{
    SOE_AT(0xA2A2);
    r->y = ABSI16(r, MAP_ANIM_DESCRIPTORS_ADDR, 0u);
    SOE_LOAD(0xA2A5, r->y);
    r->x = 0u;
    soe_nz16(r, r->y);
    if ((int16_t)r->y < 0) {
        SOE_AT(0xA2BB);
        return;
    }
    SOE_AT(0xA2AA);
    r->a = DP16(r, 0x06u);
    r->p |= SOE_M;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xA2AE, r);
        soe_cmp8(r, SOE_A8(r), LONG8(SOE_DPPTR(r, 0xA7u) + r->y));
        if (SOE_A8(r) == LONG8(SOE_DPPTR(r, 0xA7u) + r->y)) {
            break;
        }
        SOE_AT(0xA2B2);
        r->x += 2u;
        r->y = ABSI16(r, MAP_ANIM_DESCRIPTORS_ADDR, r->x);
        SOE_LOAD(0xA2B4, r->y);
        soe_nz16(r, r->y);
        if ((int16_t)r->y < 0) {
            goto at_A2B9;
        }
    }
    SOE_AT(0xA2BC);
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x02u) = r->y;
    r->a = r->y >> 2;
    r->p |= SOE_M;
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, ((r->y >> 1) & 1u) != 0);
    for (;;) {
        SOE_AT_LOOP(0xA2C6, r);
        soe_set_a8(r, LONG8(SOE_DPPTR(r, 0xA7u) + r->y));
        r->y++;
        soe_cmp8(r, SOE_A8(r), DP8(r, 0x06u));
        if (SOE_A8(r) != DP8(r, 0x06u)) {
            break;
        }
        SOE_AT(0xA2CD);
        DP8(r, 0x12u) = LONG8(SOE_DPPTR(r, 0xA7u) + r->y);
        soe_set_a8(r, DP8(r, 0x0Au));
        r->y++;
        if (SOE_A8(r) != 0) {
            SOE_AT(0xA2DA);
            soe_cmp8(r, SOE_A8(r), 0xFFu);
            soe_carry(r, false);
            if (SOE_A8(r) == 0xFFu) {
                goto at_A2F5;
            }
            SOE_AT(0xA2DF);
            if (SOE_A8(r) >= DP8(r, 0x0Au)) {
                SOE_AT(0xA2E3);
                soe_set_a8(r, (uint8_t)(DP8(r, 0x0Au) - 1u));
            }
        } else {
            SOE_AT(0xA2D6);
            soe_set_a8(r, DP8(r, 0x0Au));
        }
        SOE_AT(0xA2E6);
        ABSI8(r, MAP_ANIM_FRAMES_ADDR, r->x) = (uint8_t)(SOE_A8(r) - 1u);
        ABSI8(r, MAP_ANIM_TIMERS_ADDR, r->x) = 0u;
        ABSI8(r, MAP_ANIM_CYCLES_ADDR, r->x) = 0xFFu;
        soe_carry(r, true);
    at_A2F5:
        SOE_AT(0xA2F5);
        if (DP8(r, 0x0Du) == 0) {
            SOE_AT(0xA302);
            soe_set_a8(r, DP8(r, 0x0Cu));
            if (SOE_A8(r) >= DP8(r, 0x12u)) {
                SOE_AT(0xA308);
                soe_cmp8(r, SOE_A8(r), 0xFFu);
                if (SOE_A8(r) == 0xFFu) {
                    goto at_A317;
                }
                SOE_AT(0xA30C);
                soe_set_a8(r, DP8(r, 0x12u));
            }
            SOE_AT(0xA30E);
            soe_carry(r, true);
            soe_set_a8(r, soe_sbc8(r, SOE_A8(r), ABSI8(r, MAP_ANIM_FRAMES_ADDR, r->x)));
            if (r->p & SOE_N) {
                SOE_AT(0xA314);
                soe_carry(r, false);
                soe_set_a8(r, soe_adc8(r, SOE_A8(r), DP8(r, 0x12u)));
            }
        at_A317:
            SOE_AT(0xA317);
            ABSI8(r, MAP_ANIM_CYCLES_ADDR, r->x) = SOE_A8(r);
        } else {
            SOE_AT(0xA2F9);
            soe_set_a8(r, soe_adc8(r, 0u, DP8(r, 0x0Cu)));
            ABSI8(r, MAP_ANIM_CYCLES_ADDR, r->x) = SOE_A8(r);
        }
        SOE_AT(0xA31A);
        r->x++;
        r->y += 2u;
        soe_nz16(r, r->x);
    }
at_A2B9:
    SOE_AT(0xA2B9);
    r->p &= (uint8_t)~SOE_M;
    SOE_AT(0xA2BB);
}
