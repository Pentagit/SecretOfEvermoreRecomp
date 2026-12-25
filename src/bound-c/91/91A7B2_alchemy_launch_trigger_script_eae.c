/*
 * $91:A7B2 alchemy_launch_trigger_script_eae, RTS, 16-bit A, 16-bit X and Y.
 * Evaluate trigger condition $0EAE and launch event script.
 *
 * Checks trigger execution flag `$0EAE`. If non-negative and target entity `+$2E,Y != 0`, executes event script via
 * `launch_trigger_script` (`$8C:CE5C`). Advances script PC `+$14,Y` by 2.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_launch_trigger_script_eae, 0x8CCE5C)

SOE_BIND(alchemy_launch_trigger_script_eae, 0x91A7B2, RTS)
{
    uint16_t saved_y;

    SOE_AT(0xA7B2);
    saved_y = r->y;
    r->x = ABS16(r, ROOM_HOOK_1_SCRIPT_ID_ADDR);
    if ((int16_t)r->x >= 0) {
        SOE_AT(0xA7B8);
        r->a = ABSI16(r, 0x002Eu, r->y);
        if (r->a != 0) {
            SOE_AT(0xA7BD);
            r->y = r->a;
            soe_nz16(r, r->y);
            soe_call_rtl(0x8CCE5Cu, r);   /* launch_trigger_script */
        }
    }
    SOE_AT(0xA7C2);
    r->a = (uint16_t)(ABSI16(r, 0x0014u, saved_y) + 2u);
    ABSI16(r, 0x0014u, saved_y) = r->a;
    r->y = saved_y;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
