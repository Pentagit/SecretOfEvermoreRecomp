/*
 * $8C:DCC3 — script_op_c2_spawn_spawner (RTS)
 * $8C:DCD9 — script_op_ba_spawn (RTS)
 * $8C:DCEC — script_op_3c_spawn (RTS)
 */

#include "soe.h"

void sub_8CDD01_bind(soe_regs r);   /* $8C:DD01 */

static void spawn_tail(soe_regs r)
{
    uint16_t tx = (uint16_t)((LONG8(((uint32_t)DP8(r, 0x84) << 16) | DP16(r, 0x82)) & 0x00FFu) << 3);
    DP16(r, 0x82) = (uint16_t)(DP16(r, 0x82) + 1u);
    DP16(r, 0x46) = tx;

    uint16_t ty = (uint16_t)((LONG8(((uint32_t)DP8(r, 0x84) << 16) | DP16(r, 0x82)) & 0x00FFu) << 3);
    DP16(r, 0x82) = (uint16_t)(DP16(r, 0x82) + 1u);
    DP16(r, 0x48) = ty;

    soe_call_rtl(0x8FA933u, r);

    uint16_t flags = DP16(r, 0x08);
    r->a = flags;
    if ((flags & 0x8000u) == 0) {
        soe_call_rtl(0x8FB094u, r);
        RAM16(0x0341u) = r->x;
        soe_nz16(r, r->x);
    } else {
        SOE_AT(0xDD2D);
        soe_call_rtl(0x8FDE98u, r);
    }
    r->p |= SOE_C;
}

SOE_BIND(script_op_c2_spawn_spawner, 0x8CDCC3, RTS);
void script_op_c2_spawn_spawner_bind(soe_regs r)
{
    SOE_AT(0xDCC3);
    uint16_t id = (uint16_t)(LONG8(((uint32_t)DP8(r, 0x84) << 16) | DP16(r, 0x82)) & 0x00FFu);
    DP16(r, 0x82) = (uint16_t)(DP16(r, 0x82) + 1u);
    r->x = (uint16_t)(id << 1);
    DP16(r, 0x02) = ROM16(0x8EB55Au + r->x);
    DP16(r, 0x08) = 0x8000u;
    spawn_tail(r);
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_ba_spawn, 0x8CDCD9, RTS)
{
    SOE_AT(0xDCD9);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->x = (uint16_t)((r->a & 0x00FFu) << 1);
    SOE_LOAD(0xDCE1, r->x);
    r->a = ROM16(0x8EB55Au + r->x);
    DP16(r, 0x02u) = r->a;
    DP16(r, 0x08u) = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, false);
    sub_8CDD01_bind(soe_pass(r));
}

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(script_op_3c_spawn, 0x8CDCEC, RTS)
{
    SOE_AT(0xDCEC);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xDCF2, r->x);
    DP16(r, 0x02u) = ROM16(0x8EB55Au + r->x);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    DP16(r, 0x08u) = r->a;
    soe_nz16(r, DP16(r, 0x82u));
    sub_8CDD01_bind(soe_pass(r));
}
