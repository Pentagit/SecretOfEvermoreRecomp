/**
 * Routine: $8C:E81B (configure_projectile_motion)
 * Bank: $8C (ROM Offset: $0CE81B)
 * Calling convention: RTS
 */

#include "soe.h"


SOE_ENTRY_DB(configure_projectile_motion, 0x8CEA43, 0x90DCC0)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(configure_projectile_motion, 0x8CE81B, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;

    SOE_AT(0xE81B);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_2 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x46u) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x48u) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x4Au) = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_3 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_4 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x08u) = r->a;
    DP16(r, 0x04u) = saved_a_4;
    DP16(r, 0x02u) = saved_a_3;
    DP16(r, 0x4Cu) = saved_a_2;
    r->a = ROM16(0x90D986u + saved_a);
    DP16(r, 0x06u) = r->a;
    r->x = saved_a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90DCC0u, r);   /* projectile_spawn_from_script_opcode_ce */
    soe_carry(r, true);
}
