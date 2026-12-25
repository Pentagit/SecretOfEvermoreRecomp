/*
 * $90:D858 combat_damage_popup_number_enqueue, RTL, 16-bit A, 16-bit X and Y.
 * Combat floating damage pop-up digit sprite enqueue.
 *
 * Enqueues floating damage pop-up number digit sprites whenever an entity takes physical or magical damage in combat,
 * configuring vertical rise velocity and fade-out timers.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void format_16bit_integer_to_decimal_digits_bind(soe_regs r);   /* $80:870C */

SOE_BIND(combat_damage_popup_number_enqueue, 0x90D858, RTL)
{
    uint16_t saved_x;

    SOE_AT(0xD858);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x14u) = r->x;
    r->x = 0x0051u;
    soe_nz16(r, r->x);
    for (;;) {
        SOE_AT_LOOP(0xD85F, r);
        if (r->y == ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 4u, r->x)) {
            SOE_AT(0xD865);
            r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x19u, r->x);
            if (r->a == DP16(r, 0x14u)) {
                SOE_AT(0xD86C);
                r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x);
                if (r->a != 0) {
                    SOE_AT(0xD871);
                    soe_cmp16(r, r->a, 0xD66Bu);
                    if (r->a < 0xD66Bu) {
                        SOE_AT(0xD876);
                        if ((int16_t)ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, r->x) >= 0) {
                            break;
                        }
                    }
                    SOE_AT(0xD889);
                    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x) = 0u;
                }
            }
        }
        SOE_AT(0xD88C);
        soe_carry(r, true);
        r->a = soe_sbc16(r, r->x, 0x001Bu);
        r->x = r->a;
        soe_nz16(r, r->x);
        if ((int16_t)r->x < 0) {
            goto at_D894;
        }
    }
    SOE_AT(0xD87B);
    r->a = DP16(r, 0x12u);
    soe_nz16(r, r->a);
    if ((int16_t)r->a < 0) {
        SOE_AT(0xD8DA);
        return;
    }
    SOE_AT(0xD87F);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a, ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, r->x));
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, r->x) = r->a;
    goto at_D902;
at_D894:
    SOE_AT(0xD894);
    soe_carry(r, true);
    r->a = soe_sbc16(r, ABS16(r, PROJECTILE_ACTIVE_SLOT_INDEX_ADDR), 0x001Bu);
    if (r->p & SOE_N) {
        SOE_AT(0xD89D);
        r->a = 0x0051u;
    }
    SOE_AT(0xD8A0);
    ABS16(r, PROJECTILE_ACTIVE_SLOT_INDEX_ADDR) = r->a;
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR, r->a) = 0u;
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 4u, r->a) = r->y;
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x19u, r->a) = DP16(r, 0x14u);
    r->x = r->a;
    r->a = DP16(r, 0x12u);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, r->x) = r->a;
    soe_cmp16(r, r->a, 0xFFFFu);
    if (r->a != 0xFFFFu) {
        SOE_AT(0xD8DB);
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x) = 0xD657u;
        r->p |= SOE_M;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->x) = 0u;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, r->x) = 0u;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x) = 0x12u;
        soe_set_a8(r, 0x12u);
        r->p &= (uint8_t)~SOE_M;
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 9u, r->x) = 0u;
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Eu, r->x) = 0x1614u;
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Bu, r->x) = 0u;
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x10u, r->x) = 0x1511u;
    } else {
        SOE_AT(0xD8BA);
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 2u, r->x) = 0xD67Bu;
        r->a = 1u;
        r->p |= SOE_M;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 6u, r->x) = SOE_A8(r);
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 7u, r->x) = 0u;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x12u, r->x) = 0x1Eu;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 8u, r->x) = 0u;
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x0Du, r->x) = 0x14u;
        soe_set_a8(r, 0x14u);
        r->p &= (uint8_t)~SOE_M;
        soe_nz8(r, SOE_A8(r));
        SOE_AT(0xD8DA);
        return;
    }
at_D902:
    SOE_AT(0xD902);
    saved_x = r->x;
    SOE_PUSH(0xD902, saved_x);
    r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, r->x);
    soe_nz16(r, r->a);
    format_16bit_integer_to_decimal_digits_bind(soe_pass(r));
    r->p |= SOE_M;
    ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 6u, saved_x) = (uint8_t)r->x;
    ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x12u, saved_x) = DP8(r, 0x02u);
    soe_set_a8(r, DP8(r, 0x02u));
    r->p &= (uint8_t)~SOE_M;
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x13u, saved_x) = DP16(r, 0x03u);
    ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x15u, saved_x) = DP16(r, 0x05u);
    r->a = ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x17u, saved_x);
    r->x = saved_x;
    if (r->a >= 0x0096u) {
        SOE_AT(0xD945);
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x12u, r->x) = (uint16_t)(0x1414u + ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR +
            0x12u, r->x));
        r->a = (uint16_t)(0x1414u + ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x14u, r->x));
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x14u, r->x) = r->a;
        r->p |= SOE_M;
        soe_carry(r, false);
        soe_set_a8(r, soe_adc8(r, 0x14u, ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x16u, r->x)));
        ABSI8(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x16u, r->x) = SOE_A8(r);
        r->p &= (uint8_t)~SOE_M;
        return;
    }
    SOE_AT(0xD92A);
    soe_cmp16(r, r->a, 0x0032u);
    if (r->a >= 0x0032u) {
        SOE_AT(0xD930);
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x12u, r->x) = (uint16_t)(0x0A0Au + ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR +
            0x12u, r->x));
        soe_carry(r, false);
        r->a = soe_adc16(r, 0x0A0Au, ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x14u, r->x));
        ABSI16(r, PROJECTILE_ACTIVE_SLOT_0_ADDR + 0x14u, r->x) = r->a;
        return;
    }
    SOE_AT(0xD92F);
}
