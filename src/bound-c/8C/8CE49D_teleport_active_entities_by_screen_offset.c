/*
 * $8C:E49D teleport_active_entities_by_screen_offset, RTS, 16-bit A, 16-bit X and Y.
 * Teleport the camera and active entities by screen offsets.
 *
 * Handler of script opcode 0x96. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/96.md`, served at `soe://rom/assets/scripts/opcodes/96.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(teleport_active_entities_by_screen_offset, 0x8CEA43, 0x90A001)

SOE_BIND(teleport_active_entities_by_screen_offset, 0x8CE49D, RTS)
{
    uint16_t saved_a;

    SOE_AT(0xE49D);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x10u) = r->a;
    DP16(r, 0x0Eu) = saved_a;
    r->a = saved_a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90A001u, r);   /* script_op_teleport_screens */
    soe_carry(r, true);
}
