/*
 * $8C:E17A script_op_7f_name_entry, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x7F: name entry screen.
 *
 * Handler of script opcode 0x7F. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/7f.md`, served at `soe://rom/assets/scripts/opcodes/7f.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void oam_finalize_and_blank_unused_bind(soe_regs r);   /* $80:8FEE */
void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void field_screen_ppu_layers_and_hud_vram_init_bind(soe_regs r);   /* $8E:E08B */

SOE_OWN_DB(script_op_7f_name_entry)

SOE_BIND(script_op_7f_name_entry, 0x8CE17A, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE17A);
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    soe_call_rtl(0x8EE56Au, r);   /* menu_open_delay_frames_and_input_flush */
    oam_finalize_and_blank_unused_bind(soe_pass(r));
    soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    soe_call_rtl(0x8CAF23u, r);   /* dialogue_window_flush_to_vram */
    soe_call_rtl(0x8CB743u, r);   /* video_subsystem_hardware_registers_and_ppu_reset */
    soe_call_rtl(0x8D8000u, r);   /* title_screen_load_game_menu_layout_init */
    RAM16(JOYPAD1_TRIGGERED_ADDR) = 0u;
    RAM16(AUDIO_TARGET_VOLUME_ADDR) = 0x800Fu;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    DP16(r, 0x82u)++;
    r->x = r->a;
    SOE_LOAD(0xE1A7, r->x);
    DP16(r, 0x24u) = ROM16(0x8CE1FFu + r->x) & 0x00FFu;
    r->a = ROM16(0x8CE1FDu + r->x);
    DP16(r, 0x22u) = r->a;
    soe_cmp16(r, r->a, 0x2234u);
    if (r->a == 0x2234u) {
        SOE_AT(0xE1BC);
        DP16(r, 0x26u) = 0x60ACu;
        DP16(r, 0x28u) = 0x00C4u;
        r->a = 0x00C4u;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
    }
    SOE_AT(0xE1CA);
    soe_call_rtl(0x8D82CBu, r);   /* menu_string_table_entry_lookup_or_fallback */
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
