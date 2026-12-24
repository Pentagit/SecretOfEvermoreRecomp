/*
 * $8C:CE5C launch_trigger_script, RTL, 16-bit A, 16-bit X and Y.
 * Launch script thread from trigger activation.
 *
 * Spawns a new script thread in the Script VM when an event trigger or B-button interaction activates. Resolves the
 * 24-bit packed script address from the ROM table at `$92:8000`, allocates a thread slot via `script_vm_alloc_slot`
 * (`$8C:CF18`), attaches the triggering entity to slot `+0x0D`, and appends the slot to the active thread run list at
 * `$7E:2F28,x`, scheduling it for execution in the next turn pass. Full disassembly and clean C reconstruction:
 * `docs/disassembly/maps/trigger-scanner.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void script_queue_thread_bind(soe_regs r);   /* $8C:CE86 */

SOE_BIND(launch_trigger_script, 0x8CCE5C, RTL)
{
    uint16_t saved_y;

    SOE_AT(0xCE5C);
    soe_carry(r, false);
    r->a = soe_adc16(r, r->x, ROM16(0x928000u));
    r->x = r->a;
    SOE_LOAD(0xCE62, r->x);
    DP16(r, 0x26u) = ROM16(0x928000u + r->x);
    r->a = ROM16(0x928002u + r->x) & 0x00FFu;
    DP16(r, 0x28u) = r->a;
    saved_y = r->y;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CCF18u, r);   /* script_allocate_slot */
    RAM16(0x000Du + r->x) = saved_y;
    r->a = saved_y;
    soe_nz16(r, r->a);
    if (r->a == 0) {
        SOE_AT(0xCE86);
        script_queue_thread_bind(soe_pass(r));
        return;
    }
    SOE_AT(0xCE7E);
    r->y = r->a;
    r->a = (uint16_t)(ABSI16(r, 0x003Eu, r->a) + 1u);
    ABSI16(r, 0x003Eu, r->y) = r->a;
    soe_nz16(r, r->a);
    script_queue_thread_bind(soe_pass(r));
}
