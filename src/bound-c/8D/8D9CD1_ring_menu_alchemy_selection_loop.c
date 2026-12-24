/*
 * $8D:9CD1 ring_menu_alchemy_selection_loop, RTL, 16-bit A, 16-bit X and Y.
 * Alchemy formula ring menu navigation and icon selection loop.
 *
 * Interactive ring menu selection loop for equipped alchemy formulas. Renders the revolving circular spell icons,
 * rotates available formulas on directional input, and stores the chosen formula in $0B17.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void sprite_tile_vram_dma_enqueue_bind(soe_regs r);   /* $90:CFB8 */
void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void joypad_button_typematic_repeat_bind(soe_regs r);   /* $80:8838 */
void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(ring_menu_alchemy_selection_loop, 0x8CAC16)

SOE_BIND(ring_menu_alchemy_selection_loop, 0x8D9CD1, RTL)
{
    SOE_AT(0x9CD1);
    r->a = 0xA98Bu;
    r->x = 0x000Au;
    soe_nz16(r, r->x);
    sprite_tile_vram_dma_enqueue_bind(soe_pass(r));
    ABS16(r, JOYPAD_REPEAT_DELAY_ADDR) = 0x000Fu;
    ABS16(r, JOYPAD_REPEAT_RATE_ADDR) = 5u;
    r->a = 5u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0x9CE7, r);
        soe_call_rtl(0x8D9D7Au, r);   /* ring_menu_draw_system_options_cursor */
        oam_finalize_and_blank_unused_bind(soe_pass(r));
        soe_call_rtl(0x8CB63Bu, r);   /* wait_for_vblank_with_engine_tick */
        r->a = ABS16(r, JOYPAD1_HELD_ADDR) & 0x5F00u;
        soe_nz16(r, r->a);
        joypad_button_typematic_repeat_bind(soe_pass(r));
        if (!(r->p & SOE_Z)) {
            SOE_AT(0x9CFF);
            if ((r->a & 0x0200u) == 0) {
                SOE_AT(0x9D19);
                if ((r->a & 0x0100u) == 0) {
                    SOE_AT(0x9D47);
                    if ((r->a & 0x0800u) == 0) {
                        SOE_AT(0x9D58);
                        if ((r->a & 0x0400u) == 0) {
                            SOE_AT(0x9D72);
                            soe_bit_imm(r, r->a, 0x5000u);
                            if ((r->a & 0x5000u) != 0) {
                                SOE_AT(0x9D7A);
                                soe_call_rtl(0x8D9D7Au, r);   /* ring_menu_draw_system_options_cursor */
                                return;
                            }
                            SOE_AT(0x9D77);
                            continue;
                        }
                        SOE_AT(0x9D5D);
                        r->a = (uint16_t)(ABS16(r, NEW_GAME_INIT_FLAG_ADDR) + 2u);
                        soe_cmp16(r, r->a, 0x0016u);
                        if (r->a == 0x0016u) {
                            SOE_AT(0x9D67);
                            r->a = r->d;
                            soe_nz16(r, r->a);
                        }
                    } else {
                        SOE_AT(0x9D4C);
                        r->a = (uint16_t)(ABS16(r, NEW_GAME_INIT_FLAG_ADDR) - 2u);
                        soe_nz16(r, r->a);
                        if ((int16_t)r->a < 0) {
                            SOE_AT(0x9D53);
                            r->a = 0x0014u;
                            soe_nz16(r, r->a);
                        }
                    }
                    SOE_AT(0x9D68);
                    ABS16(r, NEW_GAME_INIT_FLAG_ADDR) = r->a;
                    soe_call_rtl(0x8CAC16u, r);   /* dialogue_window_border_and_cursor_vram_init */
                    continue;
                }
                SOE_AT(0x9D1E);
                r->a = ABS16(r, GAME_BOOT_SIGNATURE_ADDR);
                soe_cmp16(r, r->a, 0x19A4u);
                if (r->a != 0x19A4u) {
                    SOE_AT(0x9D2B);
                    soe_carry(r, false);
                    r->a = soe_adc16(r, r->a, 0x0010u);
                } else {
                    SOE_AT(0x9D26);
                    r->a = 0x1924u;
                }
            } else {
                SOE_AT(0x9D04);
                r->a = ABS16(r, GAME_BOOT_SIGNATURE_ADDR);
                soe_cmp16(r, r->a, 0x1924u);
                if (r->a != 0x1924u) {
                    SOE_AT(0x9D11);
                    soe_carry(r, true);
                    r->a = soe_sbc16(r, r->a, 0x0010u);
                } else {
                    SOE_AT(0x9D0C);
                    r->a = 0x19A4u;
                }
            }
            SOE_AT(0x9D2F);
            ABS16(r, GAME_BOOT_SIGNATURE_ADDR) = r->a;
            DP16(r, 0x26u) = r->a;
            DP16(r, 0x28u) = 0x00C4u;
            DP16(r, 0x2Eu) = 0x1F78u;
            r->a = 0x1F78u;
            r->x = 0x0010u;
            soe_nz16(r, r->x);
            vram_dma_upload_tile_block_bind(soe_pass(r));
        }
    }
}
