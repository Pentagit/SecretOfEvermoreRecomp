/*
 * $8C:879B combat_target_list_build_enemies, RTL, 16-bit A, 16-bit X and Y.
 * Combat hostile target list builder and candidate filter.
 *
 * Scans all active field entity slots to identify valid hostile enemies, filtering out defeated or invulnerable entities
 * and populating the selectable candidate array for the targeting cursor.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

SOE_WRAM_DB(combat_target_list_build_enemies)

SOE_ENTRY_DB(combat_target_list_build_enemies, 0x8C8658, 0x8C8719)

SOE_BIND(combat_target_list_build_enemies, 0x8C879B, RTL)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t pulled;
    uint16_t pulled_2;
    uint16_t pulled_3;
    uint16_t pulled_4;

    SOE_AT(0x879B);
    ABS16(r, TARGET_REQUEST_MASK_ADDR) |= 0x0100u;
    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, 0x0010u);
    DP16(r, 0x12u) = r->a;
    r->y = ABS16(r, ACTIVE_ENTITY_HEAD_ADDR);
    soe_nz16(r, r->y);
    do {
        SOE_AT_LOOP(0x87AE, r);
        soe_call_rtl(0x8C8658u, r);   /* target_candidate_filter */
        if (!(r->p & SOE_C)) {
            SOE_AT(0x87B4);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = r->y;
            r->x += 2u;
            soe_cmp16(r, r->x, DP16(r, 0x12u));
            if (r->x == DP16(r, 0x12u)) {
                break;
            }
        }
        SOE_AT(0x87BE);
        r->a = ABSI16(r, 0x005Eu, r->y);
        r->y = r->a;
        soe_nz16(r, r->y);
    } while (r->y != 0);
    SOE_AT(0x87C4);
    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0u;
    r->y = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x12u) = r->a;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0x87EB);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0x87D1);
    r->a = ABSI16(r, 0x0002u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0x87D9);
        r->y = DP16(r, 0x12u);
        ABS16(r, TARGET_REQUEST_MASK_ADDR) |= 1u;
        r->a = ABS16(r, TARGET_REQUEST_MASK_ADDR);
        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
        soe_bit_imm(r, r->a, 0x2000u);
        if ((r->a & 0x2000u) != 0) {
            SOE_AT(0x87ED);
            soe_carry(r, true);
            r->a = soe_sbc16(r, r->x, ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR));
            soe_cmp16(r, r->a, 8u);
            if ((int16_t)(r->a - 8u) < 0) {
                SOE_AT(0x87E9);
                soe_carry(r, false);
                return;
            }
            SOE_AT(0x87F7);
            DP16(r, 0x06u) = 0xFFFFu;
            saved_a = r->d;
            SOE_PUSH(0x87FD, saved_a);
            DP16(r, 0x0Au) = r->d;
            DP16(r, 0x42u) = 3u;
            r->a = 3u;
            r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
            soe_nz16(r, r->x);
            for (;;) {
                SOE_AT_LOOP(0x8808, r);
                r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x);
                if (r->a != 0) {
                    SOE_AT(0x8831);
                    soe_cmp16(r, r->a, 0xFFFFu);
                    if (r->a != 0xFFFFu) {
                        SOE_AT(0x8839);
                        r->y = r->a;
                        r->a = (uint16_t)(ABSI16(r, 0x001Au, r->a) - ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x1Au));
                        if ((int16_t)r->a < 0) {
                            SOE_AT(0x8843);
                            r->a = (uint16_t)((r->a ^ 0xFFFFu) + 1u);
                        }
                        SOE_AT(0x8847);
                        DP16(r, 0x02u) = r->a;
                        r->a = (uint16_t)(ABSI16(r, 0x001Cu, r->y) - ABS16(r, ENTITY_PLAYER_BOY_ADDR + 0x1Cu));
                        if ((int16_t)r->a < 0) {
                            SOE_AT(0x8852);
                            r->a = (uint16_t)((r->a ^ 0xFFFFu) + 1u);
                        }
                        SOE_AT(0x8856);
                        DP16(r, 0x04u) = r->a;
                        soe_io_write16(WRMPYA, (uint16_t)((DP16(r, 0x02u) << 8 | DP16(r, 0x02u) >> 8) | DP16(r, 0x02u)));
                        SOE_AT(0x8863);
                        r->a = soe_io_read16(RDMPYL);
                        DP16(r, 0x02u) = r->a >> 1;
                        soe_io_write16(WRMPYA, (uint16_t)((DP16(r, 0x04u) << 8 | DP16(r, 0x04u) >> 8) | DP16(r, 0x04u)));
                        SOE_AT(0x8876);
                        r->a = soe_io_read16(RDMPYL);
                        soe_carry(r, false);
                        r->a = soe_adc16(r, r->a >> 1, DP16(r, 0x02u));
                        soe_cmp16(r, r->a, DP16(r, 0x06u));
                        if (r->a < DP16(r, 0x06u)) {
                            SOE_AT(0x8883);
                            DP16(r, 0x06u) = r->a;
                            SOE_PUSH(0x8886, r->y);
                            DP16(r, 0x0Au) = r->x;
                            r->a = r->y;
                        }
                    } else {
                        SOE_AT(0x8836);
                    }
                    SOE_AT(0x888A);
                    r->x += 2u;
                    soe_nz16(r, r->x);
                } else {
                    SOE_AT(0x880D);
                    saved_a_2 = r->a;
                    SOE_PUSH(0x880D, saved_a_2);
                    DP16(r, 0x06u) = 0xFFFFu;
                    r->x = DP16(r, 0x0Au);
                    ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = 0xFFFFu;
                    r->x = ABS16(r, TARGET_SELECTION_ACTOR_LIST_PTR_ADDR);
                    DP16(r, 0x42u)--;
                    r->a = 0xFFFFu;
                    soe_nz16(r, DP16(r, 0x42u));
                    if (DP16(r, 0x42u) == 0) {
                        break;
                    }
                }
            }
            SOE_AT(0x881F);
            pulled = soe_pull16(0x8C881Fu);
            ABSI16(r, 0x0006u, r->x) = pulled;
            pulled_2 = soe_pull16(0x8C8823u);
            ABSI16(r, 0x0004u, r->x) = pulled_2;
            pulled_3 = soe_pull16(0x8C8827u);
            ABSI16(r, 0x0002u, r->x) = pulled_3;
            pulled_4 = soe_pull16(0x8C882Bu);
            ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->x) = pulled_4;
            r->a = pulled_4;
            soe_nz16(r, r->a);
            soe_carry(r, false);
            return;
        }
        SOE_AT(0x87E9);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x87D6);
    soe_call_rtl(0x8C8719u, r);   /* target_list_builders */
}
