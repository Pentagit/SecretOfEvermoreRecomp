/*
 * $8E:990A ring_menu_indirect_command_dispatch, RTS, 16-bit A, 16-bit X and Y.
 * Dispatch ring menu command through indirect vector table.
 *
 * Dispatches ring menu action command at indirect vector `($99CA,X)`. Acknowledges controller input via
 * `joypad_acknowledge_or_clear_buttons` (`$80:8597`), executes command, sets state `$99C2` into `<$97`, and returns with
 * `SEC` and A=8.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_BIND(ring_menu_indirect_command_dispatch, 0x8E990A, RTS)
{
    SOE_AT(0x990A);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    soe_call_rts(0x8E0000u | LONG16(0x8E0000u | (0x99CAu + r->x)), r);
    r->y = DP16(r, 0x97u);
    DP16(r, 0x97u) = 0x99C2u;
    r->a = 8u;
    r->x = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
