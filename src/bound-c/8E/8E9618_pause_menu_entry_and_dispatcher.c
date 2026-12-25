/*
 * $8E:9618 pause_menu_entry_and_dispatcher, RTL, 16-bit A, 16-bit X and Y.
 * Pause menu session manager and graphics restore dispatcher.
 *
 * Top-level session manager for the game pause screen, preserving runtime execution registers, dispatching to the pause
 * or options submenu, and restoring field graphics and tilemaps on resume.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_OWN_DB(pause_menu_entry_and_dispatcher, 0x80858C, 0x8CB743, 0x8CAB10, 0x8F87FE)

SOE_BIND(pause_menu_entry_and_dispatcher, 0x8E9618, RTL)
{
    uint16_t pulled;
    uint8_t caller_db;

    SOE_AT(0x9618);
    ABS16(r, RING_MENU_DEPTH_ADDR) = 0u;
    r->a = ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR);
    soe_tcs(0x8E961Eu, r);
    pulled = soe_pull16(0x8E961Fu);
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0x9620, r->x);
    RAM16(0x0090u + r->x) = pulled;
    DP16(r, 0x02u) = 0x0010u;
    DP16(r, 0x04u) = 0x00E0u;
    r->a = 0x00E0u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
    caller_db = r->db;
    r->db = 0x8Eu;
    soe_nz8(r, 0x8Eu);
    soe_call_rtl(0x8CC41Bu, r);   /* sum_collected_chest_flags_tally */
    if (!(r->p & SOE_Z)) {
        SOE_AT(0x9661);
        soe_call_rtl(0x8CBC42u, r);   /* pause_menu_window_init */
        RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
        RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
        r->a = 0x800Fu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CBE28u, r);   /* pause_menu_loop */
    } else {
        SOE_AT(0x964E);
        soe_call_rtl(0x8CBF01u, r);   /* pause_menu_sound_and_options_window_formatter */
        RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
        RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
        r->a = 0x800Fu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CC16Cu, r);   /* sub_8CC16C */
    }
    SOE_AT(0x9672);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x9092C7u, r);   /* ui_dialog_decompression_bootstrap */
    r->db = caller_db;
    soe_nz8(r, caller_db);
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
