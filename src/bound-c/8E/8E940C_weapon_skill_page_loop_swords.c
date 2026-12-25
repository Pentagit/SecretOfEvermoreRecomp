/*
 * $8E:940C weapon_skill_page_loop_swords, RTL, 16-bit A, 16-bit X and Y.
 * Weapon skill screen: run the sword page.
 *
 * Runs the sword page of the weapon skill screen until it is closed (`$8D:91AF`), then joins the other pages at
 * `$8E:941C` (fade back to the field).
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_ENTRY_DB(weapon_skill_page_loop_swords, 0x8D91AF, 0x80858C, 0x8EE08B, 0x8CAB10, 0x8F87FE)

SOE_BIND(weapon_skill_page_loop_swords, 0x8E940C, RTL)
{
    SOE_AT(0x940C);
    soe_call_rtl(0x8D91AFu, r);   /* ring_menu_boy_selection_loop */
    SOE_AT(0x941C);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x9092C7u, r);   /* ui_dialog_decompression_bootstrap */
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    ABS16(r, CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    r->x = ABS16(r, ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->x);
    soe_call_rtl(0x8F87FEu, r);   /* field_hud_meters_refresh_and_reactivate */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
}
