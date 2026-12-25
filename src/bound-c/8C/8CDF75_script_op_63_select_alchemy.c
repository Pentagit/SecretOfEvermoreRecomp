/*
 * $8C:DF75 script_op_63_select_alchemy, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x63: alchemy selection screen.
 *
 * Handler of script opcode 0x63. Switches DBR to `$80`, executes field/menu setup calls, runs alchemy selection at
 * `$8D:B98F`, restores field/camera state using the observed engine-call sequence (including entity `$0F3E` to
 * `$8F:87FE`), writes `$0106 = 0` and `$0B83 = $800F` before and after the menu, restores DBR, then returns carry set.
 * Host-side call-order model: `docs/disassembly/script-vm/opcode-63-select-alchemy.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_OWN_DB(script_op_63_select_alchemy)

SOE_BIND(script_op_63_select_alchemy, 0x8CDF75, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xDF75);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
    soe_call_rtl(0x8DB7D6u, r);   /* alchemy_menu_window_init */
    RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
    RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = 0x800Fu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8DB98Fu, r);   /* alchemy_menu_selection_loop */
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    field_screen_ppu_layers_and_hud_vram_init_bind(soe_pass(r));
    soe_call_rtl(0x9092C7u, r);   /* ui_dialog_decompression_bootstrap */
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAB10u, r);   /* window_system_reset_and_buffers_clear */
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
