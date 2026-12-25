/*
 * $8C:DA28 — script_op_6f_walk_by_direct (RTS)
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */
void script_face_target_or_jitter_bind(soe_regs r);   /* $8C:DAA6 */

SOE_ENTRY_DB(script_op_6f_walk_by_direct, 0x8CEA43, 0x8CDAA6)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_6f_walk_by_direct, 0x8CDA28, RTS)
{
    uint16_t saved_a;
    bool kept;

    SOE_AT(0xDA28);
    DP16(r, 0x12u) = 1u;
    r->a = 1u;
    soe_nz16(r, r->a);
    SOE_AT(0xDA31);
    script_entity_operand_bind(soe_pass(r));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    kept = ((r->a << 3) & 0x8000u) != 0;
    r->a = (uint16_t)(r->a << 4);
    saved_a = r->a;
    SOE_PUSH(0xDA3D, saved_a);
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = (uint16_t)(r->a << 4);
    DP16(r, 0x46u) = saved_a;
    r->y = DP16(r, 0x4Cu);
    DP16(r, 0x46u) = (uint16_t)(ABSI16(r, 0x001Au, r->y) + DP16(r, 0x46u));
    soe_carry(r, false);
    r->a = soe_adc16(r, ABSI16(r, 0x001Cu, r->y), DP16(r, 0x48u));
    DP16(r, 0x48u) = r->a;
    script_face_target_or_jitter_bind(soe_pass(r));
}
