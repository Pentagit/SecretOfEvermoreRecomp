/*
 * $8D:CEE4 ring_menu_render_description_box_frame, RTL, 16-bit A, 16-bit X and Y.
 * Render decorative border frame for ring menu description box.
 *
 * Draws the decorative window border frame for description boxes. Reads descriptor index from `$0B3B`, loads vertical
 * position and height from `$8D:CF06,X` and `$8D:CF10,X`, and jumps to frame drawer `window_box_frame_render`
 * (`$8C:B647`).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(ring_menu_render_description_box_frame, 0x8CB647)

SOE_BIND(ring_menu_render_description_box_frame, 0x8DCEE4, RTL)
{
    SOE_AT(0xCEE4);
    r->x = ABS16(r, ACTIVE_SAVE_SLOT_ADDR);
    SOE_LOAD(0xCEE4, r->x);
    if ((int16_t)r->x < 0) {
        SOE_AT(0xCEE9);
        r->x = 8u;
    }
    SOE_AT(0xCEEC);
    DP16(r, 0x02u) = 1u;
    DP16(r, 0x04u) = ROM16(0x8DCF06u + r->x);
    DP16(r, 0x06u) = 0x001Eu;
    r->a = ROM16(0x8DCF10u + r->x);
    DP16(r, 0x08u) = r->a;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CB647u, r);   /* window_box_frame_render */
}
