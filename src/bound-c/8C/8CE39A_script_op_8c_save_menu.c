/*
 * $8C:E39A script_op_8c_save_menu, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x8C: save menu.
 *
 * Handler of script opcode 0x8C. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/8c.md`, served at `soe://rom/assets/scripts/opcodes/8c.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_OWN_DB(script_op_8c_save_menu)

SOE_BIND(script_op_8c_save_menu, 0x8CE39A, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE39A);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
    soe_call_rtl(0x8DCF1Au, r);   /* save_menu_slot_stats_formatter */
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    soe_nz16(r, DP16(r, 0x82u));
    soe_call_rtl(0x8CCD33u, r);   /* string_resolve_and_decompress */
    RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
    RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DD303u, r);   /* save_menu_slot_picker_loop */
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x9092C7u, r);   /* ui_dialog_decompression_bootstrap */
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
    RAM16(CAMERA_SECONDARY_ACTOR_PTR_ADDR) = 0u;
    r->x = RAM16(ENTITY_PTR_BOY_ADDR);
    soe_nz16(r, r->x);
    soe_call_rtl(0x8F87FEu, r);   /* field_hud_meters_refresh_and_reactivate */
    RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
    RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->db = caller_db;
    r->a = 0x800Fu;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
