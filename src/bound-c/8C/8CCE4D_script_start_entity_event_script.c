/*
 * $8C:CE4D script_start_entity_event_script, RTL, 16-bit A, 16-bit X and Y.
 * Start an entity's event script as a thread.
 *
 * Starts the event script of an entity (Y): its trigger id at `+$66` is looked up in the script pointer table at
 * `$92:8000` (`$8C:CE5C`) and started as a new thread; the reason (A: `$0100` hit, `$0200` death, `$0400` started by
 * opcode `0x3F`) is stored in the new slot at `+$09`, where the script can read it.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(script_start_entity_event_script, 0x8CCE5C)

SOE_BIND(script_start_entity_event_script, 0x8CCE4D, RTL)
{
    uint16_t saved_y;
    uint16_t saved_a;

    SOE_AT(0xCE4D);
    saved_y = r->y;
    saved_a = r->a;
    r->x = ABSI16(r, 0x0066u, r->y);
    soe_nz16(r, r->x);
    soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
    ABSI16(r, 0x0009u, r->x) = saved_a;
    r->a = saved_a;
    r->y = saved_y;
    soe_nz16(r, r->y);
}
