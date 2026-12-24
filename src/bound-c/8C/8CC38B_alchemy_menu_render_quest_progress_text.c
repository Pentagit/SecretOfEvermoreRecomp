/*
 * $8C:C38B alchemy_menu_render_quest_progress_text, RTL, 16-bit A, 16-bit X and Y.
 * Prints the description of the picked named item.
 *
 * The line under the named items list: the description of the held item the cursor is on. The name (quest progress) is a
 * misreading.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(alchemy_menu_render_quest_progress_text, 0x8CAF2B, 0x8C9E03)

SOE_BIND(alchemy_menu_render_quest_progress_text, 0x8CC38B, RTL)
{
    uint16_t before;
    uint16_t saved_x;

    SOE_AT(0xC38B);
    r->a = ABS16(r, SAVE_PROMPT_YES_NO_SELECTION_ADDR);
    before = r->a;
    r->a = before >> 1;
    DP16(r, 0x42u) = r->a;
    r->x = 0u;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 1u) != 0);
    for (;;) {
        SOE_AT_LOOP(0xC394, r);
        saved_x = r->x;
        SOE_PUSH(0xC394, saved_x);
        DP16(r, 0x12u) = ROM16(0x8CBBD8u + r->x);
        r->x = ROM16(0x8CBBB0u + r->x);
        SOE_LOAD(0xC39F, r->x);
        r->a = RAM16(r->x);
        r->p = (uint8_t)((r->p & ~SOE_V) | ((DP16(r, 0x12u) & 0x4000u) != 0 ? SOE_V : 0));
        if ((r->a & DP16(r, 0x12u)) != 0) {
            SOE_AT(0xC3A8);
            DP16(r, 0x42u)--;
            if ((int16_t)DP16(r, 0x42u) < 0) {
                break;
            }
        }
        SOE_AT(0xC3AC);
        r->x = (uint16_t)(saved_x + 2u);
        soe_cmp16(r, r->x, 0x0028u);
        if (r->x == 0x0028u) {
            goto at_C3B4;
        }
    }
    SOE_AT(0xC3BA);
    DP16(r, 0x22u) = ROM16(0x8CC3D0u + saved_x);
    DP16(r, 0x24u) = 0x00C4u;
    r->a = 0x00C4u;
    r->x = saved_x;
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    return;
at_C3B4:
    SOE_AT(0xC3B4);
    r->y = 0x03A5u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
}
