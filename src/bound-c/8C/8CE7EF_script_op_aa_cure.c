/*
 * $8C:E7EF script_op_aa_cure, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0xAA: cure Boy and Dog.
 *
 * Handler of script opcode 0xAA. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/aa.md`, served at `soe://rom/assets/scripts/opcodes/aa.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_WRAM_DB(script_op_aa_cure)

SOE_BIND(script_op_aa_cure, 0x8CE7EF, RTS)
{
    SOE_AT(0xE7EF);
    r->a = ABS16(r, STATUS_CLEANSE_MODE_ADDR);
    if (r->a != 0) {
        SOE_AT(0xE806);
        ABS16(r, STATUS_CLEANSE_MODE_ADDR) = 0u;
        r->y = 0x4E89u;
        soe_nz16(r, r->y);
        soe_carry(r, false);
        soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
        r->y = 0x4F37u;
        soe_nz16(r, r->y);
        soe_carry(r, false);
        soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
        soe_carry(r, true);
        return;
    }
    SOE_AT(0xE7F4);
    r->y = 0x4E89u;
    soe_nz16(r, r->y);
    soe_carry(r, true);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    r->y = 0x4F37u;
    soe_nz16(r, r->y);
    soe_carry(r, true);
    soe_call_rtl(0x91B9A7u, r);   /* status_effect_cure_and_remove */
    soe_carry(r, true);
}
