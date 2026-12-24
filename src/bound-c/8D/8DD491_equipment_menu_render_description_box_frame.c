/*
 * $8D:D491 equipment_menu_render_description_box_frame, RTL, 16-bit A, 16-bit X and Y.
 * Render description box window border on equipment screen.
 *
 * Draws description box border on equipment screen. Reads selection index from `$0B3B`, loads vertical offset from table
 * `$8D:D4AD,X`, sets dimensions (X=1, Y, W=30, H=5), and jumps to `window_box_frame_render` (`$8C:B647`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(equipment_menu_render_description_box_frame, 0x8CB647)

SOE_BIND(equipment_menu_render_description_box_frame, 0x8DD491, RTL)
{
    SOE_AT(0xD491);
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xD491, r->x);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = ROM16(0x8DD4ADu + r->x);
    DP16(r, 0x06u) = 0x001Eu;
    DP16(r, 0x08u) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
}
