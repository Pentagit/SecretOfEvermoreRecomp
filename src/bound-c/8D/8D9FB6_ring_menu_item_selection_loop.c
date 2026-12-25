/*
 * $8D:9FB6 ring_menu_item_selection_loop, RTL, 16-bit A, 16-bit X and Y.
 * Consumable item ring menu interactive navigation loop.
 *
 * Interactive navigation loop for selecting consumable items from the circular ring menu, handling rotation animation
 * and input selection.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void ring_menu_draw_cursor_arrow_prompt_bind(soe_regs r);   /* $8D:A0B6 */
void ring_menu_draw_title_header_marker_bind(soe_regs r);   /* $8D:A099 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void ring_menu_load_icon_palette_attributes_bind(soe_regs r);   /* $8D:A07F */

SOE_ENTRY_DB(ring_menu_item_selection_loop, 0x8C81FD)

SOE_BIND(ring_menu_item_selection_loop, 0x8D9FB6, RTL)
{
    bool kept;

    SOE_AT(0x9FB6);
    r->a = 0xA98Bu;
    r->x = 0x000Au;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    for (;;) {
        SOE_AT_LOOP(0x9FC0, r);
        soe_call_rtl(0x8DA01Du, r);   /* ring_menu_draw_prompt_cursor_sprite */
        ring_menu_draw_cursor_arrow_prompt_bind(soe_pass(r));
        ring_menu_draw_title_header_marker_bind(soe_pass(r));
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x0F00u);
        ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x0F00u;
        if (r->p & SOE_Z) {
            SOE_AT(0x9FEF);
            soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x2000u);
            ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x2000u;
            if (r->p & SOE_Z) {
                SOE_AT(0xA014);
                soe_bit_imm(r, ABS16(r, JOYPAD1_HELD_ADDR), 0x5000u);
                ABS16(r, JOYPAD1_HELD_ADDR) &= (uint16_t)~0x5000u;
                r->a = 0x5000u;
                kept = r->p & SOE_Z;
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                if (!kept) {
                    break;
                }
            } else {
                SOE_AT(0x9FF7);
                r->a = LONG16(0x306000u) ^ 1u;
                LONG16(0x306000u) = r->a;
                r->x = r->a;
                r->y = ROM16(0xC459A2u + r->a) & 0x00FFu;
                r->a = 0x0016u;
                soe_nz16(r, r->a);
                soe_call_rtl(0x8C81FDu, r);   /* apu_command_handshake */
            }
        } else {
            SOE_AT(0x9FDC);
            r->a = ABS16(r, CONTROL_CONFIGURATION_ADDR) ^ 2u;
            ABS16(r, CONTROL_CONFIGURATION_ADDR) = r->a;
            soe_nz16(r, r->a);
            ring_menu_load_icon_palette_attributes_bind(soe_pass(r));
            soe_call_rtl(0x8D9F1Cu, r);   /* ring_menu_render_item_description */
        }
    }
    SOE_AT(0xA01C);
}
