/*
 * $8C:E5B0 initialize_script_text_window, RTS, 16-bit A, 16-bit X and Y.
 * Initialize a script text window.
 *
 * Handler of script opcode 0x9F. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/9f.md`, served at `soe://rom/assets/scripts/opcodes/9f.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void anim_record_init_from_script_ref_bind(soe_regs r);   /* $90:817B */

SOE_OWN_DB(initialize_script_text_window, 0x90817B)

SOE_BIND(initialize_script_text_window, 0x8CE5B0, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE5B0);
    caller_db = r->db;
    r->db = 0x8Cu;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x0Au) = 0u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x0Cu) = 0u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 4u) = 4u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 6u) = 1u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 8u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x16u) = 0x000Du;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x14u) = 0x0014u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x1Cu) = 8u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x1Eu) = 2u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x20u) = 0x0010u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x24u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x28u) = 0u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x26u) = 0x1924u;
    RAM16(WINDOW_DESCRIPTOR_5_ADDR + 0x2Au) = 1u;
    r->a = 1u;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    RAM16(RING_MENU_ALCH_ALIGN_PAD_ADDR)++;
    r->db = caller_db;
    r->x = 0x56E6u;
    r->y = 0x0DEBu;
    soe_nz16(r, r->x);
    anim_record_init_from_script_ref_bind(soe_pass(r));
    r->a = 0xAACBu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x90CE92u, r);   /* palette_steal_slot_4 */
    ABS16(r, MODE7_SPRITE_CACHE_SLOT_1_ADDR) = r->a;
    soe_carry(r, true);
}
