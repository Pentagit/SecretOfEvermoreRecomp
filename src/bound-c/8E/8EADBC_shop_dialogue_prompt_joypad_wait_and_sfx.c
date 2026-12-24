/*
 * $8E:ADBC shop_dialogue_prompt_joypad_wait_and_sfx, RTS, 16-bit A, 16-bit X and Y.
 * Shop dialogue prompt joypad debounce and chime wait loop.
 *
 * Standard joypad wait and debounce loop for merchant shop dialogue prompts, handling cursor confirmation sound effects
 * and button acknowledge signals.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_ENTRY_DB(shop_dialogue_prompt_joypad_wait_and_sfx, 0x8EAE85, 0x8EAFF4, 0x8EAF1E)

SOE_BIND(shop_dialogue_prompt_joypad_wait_and_sfx, 0x8EADBC, RTS)
{
    for (;;) {
        SOE_AT_LOOP(0xADBC, r);
        soe_call_rtl(0x8EAE85u, r);   /* ring_menu_close_and_restore_screen */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR);
        soe_nz16(r, r->a);
        if (r->a != 0) {
            SOE_AT(0xADC5);
            r->a = ABS16(r, JOYPAD1_HELD_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 0x0200u);
            if ((r->a & 0x0200u) == 0) {
                SOE_AT(0xADD3);
                soe_bit_imm(r, r->a, 0x0100u);
                if ((r->a & 0x0100u) == 0) {
                    SOE_AT(0xADDE);
                    if ((r->a & 0x0400u) == 0) {
                        SOE_AT(0xADEF);
                        if ((r->a & 0x0800u) == 0) {
                            SOE_AT(0xAE00);
                            r->a &= 0x8000u;
                            soe_nz16(r, r->a);
                            if (r->a == 0) {
                                SOE_AT(0xAE2C);
                                r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x4000u;
                                soe_nz16(r, r->a);
                                if (r->a == 0) {
                                    SOE_AT(0xAE59);
                                    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
                                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                                    soe_bit_imm(r, r->a, 1u);
                                    if ((r->a & 1u) == 0) {
                                        SOE_AT(0xAE61);
                                        r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR) ^ 0x01BEu;
                                        SOE_LOAD(0xAE67, r->x);
                                        r->a = RAM16(0x0010u + r->x);
                                        r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                                        soe_bit_imm(r, r->a, 0x1021u);
                                        if ((r->a & 0x1021u) == 0) {
                                            SOE_AT(0xAE71);
                                            r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x0040u;
                                            soe_nz16(r, r->a);
                                            if (r->a != 0) {
                                                SOE_AT(0xAE79);
                                                joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
                                                r->a = 0x0020u;
                                                soe_nz16(r, r->a);
                                                soe_carry(r, true);
                                                return;
                                            }
                                        }
                                    }
                                    SOE_AT(0xAE82);
                                } else {
                                    SOE_AT(0xAE34);
                                    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
                                    r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
                                    r->y = DP16(r, 0x95u);
                                    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                                    soe_bit_imm(r, r->a, 2u);
                                    if ((r->a & 2u) == 0) {
                                        SOE_AT(0xAE50);
                                        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
                                        r->a = 0u;
                                        soe_nz16(r, r->a);
                                        soe_carry(r, true);
                                        return;
                                    }
                                    SOE_AT(0xAE42);
                                    r->a = ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR);
                                    soe_nz16(r, r->a);
                                    if ((int16_t)r->a < 0) {
                                        SOE_AT(0xAE50);
                                        joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
                                        r->a = 0u;
                                        soe_nz16(r, r->a);
                                        soe_carry(r, true);
                                        return;
                                    }
                                    SOE_AT(0xAE47);
                                    ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR) = 0xFFFFu;
                                    r->a = 0xFFFFu;
                                    soe_nz16(r, r->a);
                                }
                            } else {
                                SOE_AT(0xAE05);
                                joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
                                r->a = ABS16(r, RING_MENU_CATEGORY_INDEX_ADDR);
                                r->y = DP16(r, 0x95u);
                                if ((r->a & 2u) == 0) {
                                    SOE_AT(0xAE27);
                                    r->a = 0x0040u;
                                    soe_nz16(r, r->a);
                                    soe_carry(r, true);
                                    return;
                                }
                                SOE_AT(0xAE13);
                                r->a = ABSI16(r, 0x0002u, r->y);
                                soe_cmp16(r, r->a, ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR));
                                if (r->a == ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR)) {
                                    goto at_AE21;
                                }
                                SOE_AT(0xAE1B);
                                ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR) = r->a;
                            }
                        } else {
                            SOE_AT(0xADF4);
                            r->a = LONG16(SOE_DPPTR(r, 0x97u));
                            soe_cmp16(r, r->a, 1u);
                            if (r->a != 1u) {
                                goto at_ADFB;
                            }
                        }
                    } else {
                        SOE_AT(0xADE3);
                        r->a = LONG16(SOE_DPPTR(r, 0x97u));
                        soe_cmp16(r, r->a, 1u);
                        if (r->a != 1u) {
                            break;
                        }
                    }
                } else {
                    SOE_AT(0xADD8);
                    soe_call_rtl(0x8EAF1Eu, r);   /* ring_menu_rotate_previous_item */
                    soe_carry(r, false);
                    return;
                }
            } else {
                SOE_AT(0xADCD);
                soe_call_rtl(0x8EAFF4u, r);   /* ring_menu_rotate_next_item */
                soe_carry(r, false);
                return;
            }
        }
    }
    SOE_AT(0xADEA);
    r->a = 1u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_ADFB:
    SOE_AT(0xADFB);
    r->a = 2u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
    return;
at_AE21:
    SOE_AT(0xAE21);
    ABS16(r, RING_MENU_CURSOR_SECTOR_ADDR) = 0xFFFFu;
    SOE_AT(0xAE27);
    r->a = 0x0040u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
