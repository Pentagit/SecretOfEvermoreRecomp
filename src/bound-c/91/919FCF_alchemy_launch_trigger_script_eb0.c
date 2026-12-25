/*
 * $91:9FCF alchemy_launch_trigger_script_eb0, RTS, 16-bit A, 16-bit X and Y.
 * Evaluate trigger condition $0EB0 and launch event script.
 *
 * Checks trigger execution condition `$0EB0`. If non-negative, extracts target entity from `+$2E,Y` into Y and invokes
 * event script launcher `launch_trigger_script` (`$8C:CE5C`). Advances script PC `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_launch_trigger_script_eb0, 0x8CCE5C)

SOE_BIND(alchemy_launch_trigger_script_eb0, 0x919FCF, RTS)
{
    uint16_t saved_y;

    SOE_AT(0x9FCF);
    saved_y = r->y;
    r->x = ABS16(r, ROOM_HOOK_2_SCRIPT_ID_ADDR);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0x9FD5);
        r->a = ABSI16(r, 0x002Eu, r->y);
        r->y = r->a;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
    }
    SOE_AT(0x9FDD);
    r->a = ABSI16(r, 0x0014u, saved_y);
    r->x = r->a;
    r->a += 2u;
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
