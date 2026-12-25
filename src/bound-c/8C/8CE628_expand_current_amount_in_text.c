/*
 * $8C:E628 expand_current_amount_in_text, RTS, 16-bit A, 16-bit X and Y.
 * Expand the selected amount in text.
 *
 * Handler of script opcode 0xA0. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/a0.md`, served at `soe://rom/assets/scripts/opcodes/a0.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(expand_current_amount_in_text)

SOE_BIND(expand_current_amount_in_text, 0x8CE628, RTS)
{
    uint8_t caller_db;

    SOE_AT(0xE628);
    caller_db = r->db;
    r->db = 0x8Cu;
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0xE639, r->x);
    DP16(r, 0x02u) = LONG16(0x8C0AC6u + r->x);
    DP16(r, 0x04u) = LONG16(0x8C0AC8u + r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x0435u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, true);
}
