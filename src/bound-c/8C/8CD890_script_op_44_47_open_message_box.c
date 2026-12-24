/*
 * $8C:D890 script_op_44_47_open_message_box, RTS, 16-bit A, 16-bit X and Y.
 * Script opcodes 0x44-0x47: open a message box.
 *
 * Handler of script opcodes 0x44, 0x45, 0x46, and 0x47. The first three use the player's window style; `0x47` selects
 * the confirmed transparent-centered style. The host-side model is documented in
 * `docs/disassembly/script-vm/opcode-44-47-open-message-box.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cutscene_pause_activate_bind(soe_regs r);   /* $8C:C543 */
void script_window_record_operand_bind(soe_regs r);   /* $8C:D967 */

SOE_OWN_DB(script_op_44_47_open_message_box)

SOE_BIND(script_op_44_47_open_message_box, 0x8CD890, RTS)
{
    uint8_t caller_db;
    uint16_t saved_x;
    uint16_t pushed_2;

    SOE_AT(0xD890);
    caller_db = r->db;
    r->db = 0x80u;
    saved_x = r->x;
    soe_nz8(r, 0x80u);
    cutscene_pause_activate_bind(soe_pass(r));
    script_window_record_operand_bind(soe_pass(r));
    r->y = r->a;
    SOE_LOAD(0xD89E, r->y);
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    LONG16(0x800016u + r->y) = r->a & 0x00FFu;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    LONG16(0x800014u + r->y) = r->a & 0x00FFu;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    LONG16(0x80001Cu + r->y) = r->a & 0x00FFu;
    r->a = LONG16(SOE_DPPTR(r, 0x82u));
    DP16(r, 0x82u)++;
    r->a &= 0x00FFu;
    LONG16(0x80001Eu + r->y) = r->a;
    LONG16(0x800020u + r->y) = (uint16_t)(r->a << 3);
    LONG16(0x800028u + r->y) = r->d;
    soe_cmp16(r, saved_x, 0x008Eu);
    if (saved_x != 0x008Eu) {
        SOE_AT(0xD8EF);
        LONG16(0x800026u + r->y) = RAM16(GAME_BOOT_SIGNATURE_ADDR);
        LONG16(0x80002Au + r->y) = r->d;
        pushed_2 = 0u;
    } else {
        SOE_AT(0xD8D7);
        LONG16(0x800026u + r->y) = 0x1924u;
        LONG16(0x80002Au + r->y) = 1u;
        LONG16(0x80000Au + r->y) = r->d;
        LONG16(0x80000Cu + r->y) = r->d;
        pushed_2 = 0x0010u;
    }
    SOE_AT(0xD941);
    LONG16(0x800006u + r->y) = 1u;
    LONG16(0x800008u + r->y) = 0u;
    LONG16(0x800004u + r->y) = 4u;
    LONG16(0x80000Cu + r->y) = 4u;
    LONG16(0x80000Au + r->y) = 4u;
    r->a = 4u;
    soe_nz16(r, r->a);
    soe_call_rtl(0x8CAC8Au, r);   /* window_open_setup */
    r->a = pushed_2 | LONG16(0x800012u + r->y);
    LONG16(0x800012u + r->y) = r->a;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
