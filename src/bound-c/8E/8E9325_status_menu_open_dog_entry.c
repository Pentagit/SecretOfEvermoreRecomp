/*
 * $8E:9325 status_menu_open_dog_entry, RTL, 16-bit A, 16-bit X and Y.
 * Character status menu entrypoint (opens with Dog selected).
 *
 * Top-level menu activation routine that launches the character status screen starting on the Dog companion. Builds the
 * dog stats card via $8D:A9A0, runs the interactive input loop, and restores field graphics on exit.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_ENTRY_DB(status_menu_open_dog_entry, 0x80858C, 0x8CB743, 0x8DA9A0, 0x8DAFDA, 0x8EE08B, 0x8CAB10, 0x8F87FE)

SOE_BIND(status_menu_open_dog_entry, 0x8E9325, RTL)
{
    uint16_t pulled;

    SOE_AT(0x9325);
    ABS16(r, RING_MENU_DEPTH_ADDR) = 0u;
    r->a = ABS16(r, RING_MENU_SAVED_STACK_PTR_ADDR);
    soe_tcs(0x8E932Bu, r);
    pulled = soe_pull16(0x8E932Cu);
    r->x = ABS16(r, RING_MENU_CALLER_ACTOR_ADDR);
    SOE_LOAD(0x932D, r->x);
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
    DP16(r, 0x4Cu) = 0x4F37u;
    r->a = 0x4F37u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DA9A0u, r);   /* status_menu_dog_stats_screen_formatter */
    ABS16(r, JOYPAD1_TRIGGERED_ADDR) = 0u;
    ABS16(r, AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DAFDAu, r);   /* stats_page_dog_loop */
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
