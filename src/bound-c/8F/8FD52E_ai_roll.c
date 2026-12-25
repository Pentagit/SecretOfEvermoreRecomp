/*
 * $8F:D52E ai_roll, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $1A ROLL — at full charge curl and roll diagonally at the target.
 *
 * Megataur's routine: every charged decision is a roll (`ROLL_OR_SHOOT` without the shot).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(ai_roll, 0x90828E, 0x90811B, 0x8FD879, 0x908124)

SOE_BIND(ai_roll, 0x8FD52E, RTL)
{
    SOE_AT(0xD52E);
    if (ABSI16(r, 0x002Eu, r->y) >= 0x0400u) {
        SOE_AT(0xD545);
        r->a = ABSI16(r, 0x0078u, r->y);
        soe_cmp16(r, r->a, 0x000Fu);
        if (r->a == 0x000Fu) {
            SOE_AT(0xD586);
            r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 3u);
            if ((r->a & 3u) != 0) {
                SOE_AT(0xD59D);
                soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                r->a ^= ABSI16(r, 0x0022u, r->y);
                if ((r->a & 4u) == 0) {
                    goto at_D5C4;
                }
            } else {
                SOE_AT(0xD58E);
                r->a = ABSI16(r, 0x007Au, r->y);
                soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) < 0) {
                    SOE_AT(0xD5B6);
                    soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                    r->a ^= ABSI16(r, 0x0022u, r->y);
                    if (r->a != 0) {
                        SOE_AT(0xD5BF);
                        if ((r->a & 4u) == 0) {
                            goto at_D5C4;
                        }
                    }
                } else {
                    SOE_AT(0xD596);
                    r->x = 0x4DCEu;
                    soe_nz16(r, r->x);
                    anim_start_record_bind(soe_pass(r));
                    return;
                }
            }
            SOE_AT(0xD5A9);
            r->a ^= ABSI16(r, 0x0022u, r->y);
            ABSI16(r, 0x0022u, r->y) = r->a;
            r->x = 0x4DCEu;
            soe_nz16(r, r->x);
            anim_start_record_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD54D);
        soe_cmp16(r, r->a, 0x000Eu);
        if (r->a == 0x000Eu) {
            SOE_AT(0xD55F);
            random_number_generator_bind(soe_pass(r));
            r->a = soe_adc16(r, r->a & 0x001Fu, 0x001Eu);
            r->a = soe_adc16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
            ABSI16(r, 0x007Au, r->y) = r->a;
            soe_call_rts(0x8FD879u, r);   /* ai_pick_target */
            soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
            ABSI16(r, 0x0022u, r->y) = r->a;
            ABSI16(r, 0x0078u, r->y) = 0x000Fu;
            r->a = 0x000Fu;
            r->x = 0x4DCEu;
            soe_nz16(r, r->x);
            entity_set_flag_0040_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD552);
        ABSI16(r, 0x0078u, r->y) = 0x000Eu;
        r->a = 0x000Eu;
        r->x = 0x546Au;
        soe_nz16(r, r->x);
        entity_set_flag_0040_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD536);
    r->a = ABSI16(r, 0x0078u, r->y);
    soe_cmp16(r, r->a, 0x000Fu);
    if (r->a != 0x000Fu) {
        SOE_AT(0xD541);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD53E);
at_D5C4:
    SOE_AT(0xD5C4);
    ABSI16(r, 0x002Eu, r->y) = r->d;
    ABSI16(r, 0x0078u, r->y) = r->d;
    r->a = r->d;
    r->x = 0x546Au;
    soe_nz16(r, r->x);
    entity_set_flag_0040_bind(soe_pass(r));
}
