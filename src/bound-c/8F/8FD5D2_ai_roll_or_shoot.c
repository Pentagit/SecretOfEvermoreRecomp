/*
 * $8F:D5D2 ai_roll_or_shoot, RTL, 16-bit A, 16-bit X and Y.
 * Behaviour $10 ROLL_OR_SHOOT — at full charge shoot, or curl and roll at the target.
 *
 * Magmar's routine: half its charged decisions are a shot, half a roll that tracks the target along the diagonals until
 * it overshoots or hits a wall.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void entity_start_default_action_anim_bind(soe_regs r);   /* $90:828E */
void random_number_generator_bind(soe_regs r);   /* $80:859B */
void entity_set_flag_0040_bind(soe_regs r);   /* $90:811B */
void face_cardinal_bind(soe_regs r);   /* $80:AE78 */
void anim_start_record_bind(soe_regs r);   /* $90:8124 */

SOE_ENTRY_DB(ai_roll_or_shoot, 0x90828E, 0x90811B, 0x8FD879, 0x908124)

SOE_BIND(ai_roll_or_shoot, 0x8FD5D2, RTL)
{
    uint16_t saved_a;

    SOE_AT(0xD5D2);
    if (ABSI16(r, 0x002Eu, r->y) >= 0x0400u) {
        SOE_AT(0xD5E9);
        r->a = ABSI16(r, 0x0078u, r->y);
        soe_cmp16(r, r->a, 0x000Fu);
        if (r->a == 0x000Fu) {
            SOE_AT(0xD63C);
            r->a = ABS16(r, ENTITY_TICK_FLAGS_12_ADDR);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 3u);
            if ((r->a & 3u) != 0) {
                SOE_AT(0xD653);
                soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                r->a ^= ABSI16(r, 0x0022u, r->y);
                if ((r->a & 4u) == 0) {
                    goto at_D67A;
                }
            } else {
                SOE_AT(0xD644);
                r->a = ABSI16(r, 0x007Au, r->y);
                soe_cmp16(r, r->a, ABS16(r, FIELD_FRAME_COUNTER_ADDR));
                if ((int16_t)(r->a - ABS16(r, FIELD_FRAME_COUNTER_ADDR)) < 0) {
                    SOE_AT(0xD66C);
                    soe_call_rtl(0x80AE5Cu, r);   /* face_diagonal */
                    r->a ^= ABSI16(r, 0x0022u, r->y);
                    if (r->a != 0) {
                        SOE_AT(0xD675);
                        if ((r->a & 4u) == 0) {
                            goto at_D67A;
                        }
                    }
                } else {
                    SOE_AT(0xD64C);
                    r->x = 0x4DCEu;
                    soe_nz16(r, r->x);
                    anim_start_record_bind(soe_pass(r));
                    return;
                }
            }
            SOE_AT(0xD65F);
            r->a ^= ABSI16(r, 0x0022u, r->y);
            ABSI16(r, 0x0022u, r->y) = r->a;
            r->x = 0x4DCEu;
            soe_nz16(r, r->x);
            anim_start_record_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD5F1);
        soe_cmp16(r, r->a, 0x000Eu);
        if (r->a == 0x000Eu) {
            SOE_AT(0xD615);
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
        SOE_AT(0xD5F6);
        soe_carry(r, (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) & 1u) != 0);
        ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) >>= 1;
        soe_nz16(r, ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR));
        if (ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) == 0) {
            SOE_AT(0xD5FB);
            saved_a = r->a;
            SOE_PUSH(0xD5FB, saved_a);
            random_number_generator_bind(soe_pass(r));
            soe_carry(r, true);
            r->a = soe_ror16(r, r->a);
            ABS16(r, ANIM_SCRIPT_RANDOM_BIT_POOL_ADDR) = r->a;
            r->a = saved_a;
            soe_nz16(r, r->a);
        }
        SOE_AT(0xD606);
        if (r->p & SOE_C) {
            SOE_AT(0xD685);
            soe_call_rts(0x8FD879u, r);   /* ai_pick_target */
            face_cardinal_bind(soe_pass(r));
            r->x = 0x4DE6u;
            soe_cmp16(r, r->a, 8u);
            if (r->a == 8u) {
                SOE_AT(0xD697);
                entity_set_flag_0040_bind(soe_pass(r));
                return;
            }
            SOE_AT(0xD694);
            r->x = 0x4DDAu;
            soe_nz16(r, r->x);
            SOE_AT(0xD697);
            entity_set_flag_0040_bind(soe_pass(r));
            return;
        }
        SOE_AT(0xD608);
        ABSI16(r, 0x0078u, r->y) = 0x000Eu;
        r->a = 0x000Eu;
        r->x = 0x4DCAu;
        soe_nz16(r, r->x);
        entity_set_flag_0040_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD5DA);
    r->a = ABSI16(r, 0x0078u, r->y);
    soe_cmp16(r, r->a, 0x000Fu);
    if (r->a != 0x000Fu) {
        SOE_AT(0xD5E5);
        entity_start_default_action_anim_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xD5E2);
at_D67A:
    SOE_AT(0xD67A);
    ABSI16(r, 0x0078u, r->y) = r->d;
    r->a = r->d;
    r->x = 0x4DCAu;
    soe_nz16(r, r->x);
    entity_set_flag_0040_bind(soe_pass(r));
}
