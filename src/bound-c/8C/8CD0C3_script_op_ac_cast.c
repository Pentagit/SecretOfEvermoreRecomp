/*
 * $8C:D0C3 script_op_ac_cast, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xAC: cast a spell, leaving out a dead Dog.
 *
 * Handler of script opcode 0xAC. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/ac.md`, served at `soe://rom/assets/scripts/opcodes/ac.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void alloc_anim_alchemy_slot_bind(soe_regs r);   /* $91:9759 */
void alchemy_effect_slot_set_timer_bind(soe_regs r);   /* $91:973E */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_WRAM_DB(script_op_ac_cast)

SOE_ENTRY_DB(script_op_ac_cast, 0x8CEA43)

SOE_BIND(script_op_ac_cast, 0x8CD0C3, RTS)
{
    uint16_t saved_y;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_y_2;
    uint16_t saved_y_4;
    uint16_t saved_y_3;
    uint8_t caller_db;
    uint16_t saved_x;

    SOE_AT(0xD0C3);
    r->a = ABSI16(r, 0x002Au, 0x4F37u);
    r->x = 0x4F37u;
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xD0D0);
        ABS16(r, SCRIPT_SPELL_TARGET_FILTER_ADDR) = 0u;
    } else {
        SOE_AT(0xD0CB);
        ABS16(r, SCRIPT_SPELL_TARGET_FILTER_ADDR) = r->x;
    }
    SOE_AT(0xD0D3);
    script_entity_operand_bind(soe_pass(r));
    saved_y = r->y;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_2 = r->a;
    r->a = saved_a;
    soe_cmp16(r, saved_a, 2u);
    if (saved_a != 2u) {
        SOE_AT(0xD0E9);
        soe_cmp16(r, r->a, 0x0016u);
        if (r->a != 0x0016u) {
            SOE_AT(0xD0EE);
            SOE_AT(0xD19E);
            alloc_anim_alchemy_slot_bind(soe_pass(r));
            soe_nz16(r, r->y);
            soe_carry(r, true);
            if (r->y == 0) {
                goto at_D1F6;
            }
            SOE_AT(0xD1A7);
            saved_y_2 = r->y;
            SOE_PUSH(0xD1A7, saved_y_2);
            saved_y_4 = r->y;
            SOE_PUSH(0xD1A8, saved_y_4);
            for (;;) {
                SOE_AT_LOOP(0xD1A9, r);
                soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
                if (r->p & SOE_Z) {
                    break;
                }
                SOE_AT(0xD1AF);
                r->a ^= RAM16(SCRIPT_SPELL_TARGET_FILTER_ADDR);
                soe_nz16(r, r->a);
                if (r->a != 0) {
                    SOE_AT(0xD1B5);
                    r->a ^= RAM16(SCRIPT_SPELL_TARGET_FILTER_ADDR);
                    ABSI16(r, 0x002Eu, saved_y_4) = r->a;
                    r->x = (uint16_t)(saved_y_4 + 2u);
                    saved_y_4 = r->x;
                    SOE_PUSH(0xD1BF, saved_y_4);
                    soe_nz16(r, r->x);
                }
            }
            SOE_AT(0xD1C2);
            DP16(r, 0x02u) = saved_a_2;
            DP16(r, 0x4Cu) = saved_y;
            r->a = saved_y_2;
            r->x = saved_a;
            r->y = saved_y_2;
            soe_nz16(r, r->y);
            soe_call_rtl(0x91AD17u, r);   /* status_effect_cleanse_single_ailment */
            DP16(r, 0x22u) = ROM16(0xC45FC5u + saved_a);
            DP16(r, 0x24u) = 0x00C4u;
            r->a = ROM16(0xC45F97u + saved_a);
            r->x = r->a;
            soe_nz16(r, r->x);
            alchemy_effect_slot_set_timer_bind(soe_pass(r));
            cutscene_script_enqueue_bind(soe_pass(r));
            SOE_AT(0xD1F0);
            r->a = saved_y;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
    }
    SOE_AT(0xD0F1);
    soe_call_rtl(0x919777u, r);   /* alloc_proj_alchemy_slot */
    soe_nz16(r, r->y);
    soe_carry(r, true);
    if (r->y != 0) {
        SOE_AT(0xD0FD);
        saved_y_2 = r->y;
        SOE_PUSH(0xD0FD, saved_y_2);
        saved_y_3 = r->y;
        SOE_PUSH(0xD0FE, saved_y_3);
        for (;;) {
            SOE_AT_LOOP(0xD0FF, r);
            soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
            if (r->p & SOE_Z) {
                break;
            }
            SOE_AT(0xD105);
            r->a ^= ABS16(r, SCRIPT_SPELL_TARGET_FILTER_ADDR);
            soe_nz16(r, r->a);
            if (r->a != 0) {
                SOE_AT(0xD10A);
                r->a ^= ABS16(r, SCRIPT_SPELL_TARGET_FILTER_ADDR);
                ABSI16(r, 0x002Eu, saved_y_3) = r->a;
                r->x = (uint16_t)(saved_y_3 + 2u);
                saved_y_3 = r->x;
                SOE_PUSH(0xD113, saved_y_3);
                soe_nz16(r, r->x);
            }
        }
        SOE_AT(0xD116);
        DP16(r, 0x02u) = saved_a_2;
        DP16(r, 0x4Cu) = saved_y;
        r->a = saved_y_2;
        r->x = saved_a;
        r->y = saved_y_2;
        soe_nz16(r, r->y);
        soe_call_rtl(0x91AD17u, r);   /* status_effect_cleanse_single_ailment */
        DP16(r, 0x22u) = ROM16(0xC45FC5u + saved_a);
        DP16(r, 0x24u) = 0x00C4u;
        r->a = ROM16(0xC45F97u + saved_a);
        r->x = r->a;
        soe_nz16(r, r->x);
        alchemy_effect_slot_set_timer_bind(soe_pass(r));
        cutscene_script_enqueue_bind(soe_pass(r));
        caller_db = r->db;
        r->db = 0x7Eu;
        DP16(r, 0x10u) = saved_y_2;
        r->a = RAM16(0x002Au + r->y);
        DP16(r, 0x0Eu) = r->a;
        r->x = saved_y_2;
        soe_nz16(r, r->a);
        for (;;) {
            SOE_AT_LOOP(0xD154, r);
            r->a = RAM16(0x0030u + r->x);
            soe_nz16(r, r->a);
            if (r->a == 0) {
                break;
            }
            SOE_AT(0xD159);
            soe_call_rtl(0x919777u, r);   /* alloc_proj_alchemy_slot */
            soe_carry(r, true);
            if (r->y == 0) {
                break;
            }
            SOE_AT(0xD162);
            RAM16(0x002Eu + r->y) = RAM16(0x0030u + r->x);
            RAM16(0x0030u + r->y) = r->d;
            RAM16(0x0028u + r->y) = DP16(r, 0x4Cu);
            RAM16(0x002Au + r->y) = DP16(r, 0x0Eu);
            RAM16(0x0030u + r->x) = r->d;
            saved_x = r->x;
            SOE_PUSH(0xD17A, saved_x);
            DP16(r, 0x22u) = ROM16(0xC45FC5u + saved_a);
            DP16(r, 0x24u) = 0x00C4u;
            r->a = ROM16(0xC45F97u + saved_a);
            r->x = r->a;
            soe_nz16(r, r->x);
            alchemy_effect_slot_set_timer_bind(soe_pass(r));
            cutscene_script_enqueue_bind(soe_pass(r));
            r->x = (uint16_t)(saved_x + 2u);
            soe_nz16(r, r->x);
        }
        SOE_AT(0xD19B);
        r->db = caller_db;
        SOE_AT(0xD1F0);
        r->a = saved_y;
        soe_nz16(r, r->a);
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xD0FA);
at_D1F6:
    SOE_AT(0xD1F6);
    r->a = saved_y;
    soe_nz16(r, r->a);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    do {
        SOE_AT_LOOP(0xD205, r);
        soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    } while (!(r->p & SOE_Z));
    SOE_AT(0xD20B);
    soe_carry(r, true);
}
