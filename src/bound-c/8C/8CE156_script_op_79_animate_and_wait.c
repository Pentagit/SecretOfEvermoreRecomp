/*
 * $8C:E156 script_op_79_animate_and_wait, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x79: play an entity animation and wait.
 *
 * Handler of script opcode 0x79. Calls opcode `$8C:E0B0`, then checks entity `+$88`; if no waiter is set, registers the
 * current script slot there, sets slot `+$03 = 6`, entity `+$8A = $20`, slot `+$05 = $20`, and slot `+$09 = 0`. Both
 * paths return carry clear to yield. Host-side model: `docs/disassembly/script-vm/opcode-79-animate-and-wait.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_op_79_animate_and_wait, 0x8CE0B0)

SOE_BIND(script_op_79_animate_and_wait, 0x8CE156, RTS)
{
    SOE_AT(0xE156);
    soe_call_rts(0x8CE0B0u, r);   /* script_op_78_animate */
    r->y = DP16(r, 0x4Cu);
    r->a = ABSI16(r, 0x0088u, r->y);
    soe_nz16(r, r->a);
    if (r->a != 0) {
        SOE_AT(0xE178);
        soe_carry(r, false);
        return;
    }
    SOE_AT(0xE160);
    r->x = DP16(r, 0x7Eu);
    ABSI16(r, 0x0088u, r->y) = r->x;
    ABSI16(r, 0x0003u, r->x) = 6u;
    ABSI16(r, 0x008Au, r->y) = 0x0020u;
    ABSI16(r, 0x0005u, r->x) = 0x0020u;
    ABSI16(r, 0x0009u, r->x) = 0u;
    r->a = 0x0020u;
    soe_nz16(r, r->a);
    SOE_AT(0xE178);
    soe_carry(r, false);
}
