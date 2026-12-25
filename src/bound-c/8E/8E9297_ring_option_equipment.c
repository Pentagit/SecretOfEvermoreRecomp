/*
 * $8E:9297 ring_option_equipment, RTS, 16-bit A, 16-bit X and Y.
 * Options ring: Equipment.
 *
 * What pressing the options ring's Equipment item does. Builds the armour rings
 * (ring_menu_inventory_item_availability_filter) and switches to the equipment flow $8E:99B4.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */

SOE_BIND(ring_option_equipment, 0x8E9297, RTS)
{
    SOE_AT(0x9297);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    soe_call_rtl(0x8E9DAEu, r);   /* ring_menu_inventory_item_availability_filter */
    r->y = DP16(r, 0x97u);
    DP16(r, 0x97u) = 0x99B4u;
    r->a = 8u;
    r->x = 0u;
    soe_nz16(r, r->a);
    soe_carry(r, true);
}
