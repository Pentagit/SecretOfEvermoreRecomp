/*
 * Routine: script_face_target_or_jitter ($8C:DAA6)
 * Script VM: calculates 8-way face direction towards target entity or with jitter.
 */

#include "soe.h"

void script_entity_operand_bind(soe_regs r);   /* $8C:EC8E */

SOE_BIND(script_face_target_or_jitter, 0x8CDAA6, RTS) {
    SOE_AT(0xDAA6);
    uint16_t y = DP16(r, 0x4Cu);
    r->y = y;
    soe_cmp16(r, y, 0x4E89u);
    if ((r->p & SOE_C) == 0u) {
        SOE_AT(0xDAAD);
        uint16_t a2a = ABSI16(r, 0x002Au, y);
        r->a = a2a;
        soe_nz16(r, a2a);
        if (a2a == 0u) {
            SOE_AT(0xDABD);
            r->p |= SOE_C;
            return;
        }
    } else {
        SOE_AT(0xDAB2);
    }
    r->a = 0x0000u;
    soe_nz16(r, 0u);
    r->y = DP16(r, 0x12u);
    soe_nz16(r, r->y);
    if (r->y == 0u) {
        soe_call_rtl(0x8FAA82u, r);
    } else {
        SOE_AT(0xDABF);
        soe_call_rtl(0x8FAAD3u, r);
    }
    r->p |= SOE_C;
}

SOE_ENTRY_DB(sub_8CDA69, 0x8CDAA6)

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(sub_8CDA69, 0x8CDA69, RTS)
{
    bool kept;

    SOE_AT(0xDA69);
    script_entity_operand_bind(soe_pass(r));
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x46u) = (uint16_t)((r->a & 0x00FFu) << 3);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    kept = (((r->a & 0x00FFu) << 2) & 0x8000u) != 0;
    r->a = (uint16_t)((r->a & 0x00FFu) << 3);
    DP16(r, 0x48u) = r->a;
    soe_nz16(r, r->a);
    soe_carry(r, kept);
    script_face_target_or_jitter_bind(soe_pass(r));
}
