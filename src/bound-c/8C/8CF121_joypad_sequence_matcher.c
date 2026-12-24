/*
 * $8C:F121 joypad_sequence_matcher, RTL, 16-bit A, 16-bit X and Y.
 * Joypad chord matcher left over from the prototype's cheat codes (Select = switch).
 *
 * Records each new chord of held buttons and matches the newest chords against its table. In the US game the only entry
 * is Select alone, which switches control between the boy and the dog (`$8C:F17C`). Runs only while the field tick runs
 * (not during the boot logos, $0F42 = 0), and on the title screen and in cutscenes too.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_OWN_DB(joypad_sequence_matcher)

SOE_BIND(joypad_sequence_matcher, 0x8CF121, RTL)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint8_t saved_x;
    uint16_t saved_a_2;

    SOE_AT(0xF121);
    caller_db = r->db;
    r->db = 0x7Eu;
    r->p |= SOE_X;
    r->x = RAM8(JOYPAD_CHORD_INDEX_ADDR);
    SOE_LOAD(0xF12C, r->x);
    r->a = RAM16(INPUT_P1_HELD_BUTTONS_ADDR);
    r->y &= 0x00FFu;
    soe_cmp16(r, r->a, RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x));
    if (r->a == RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x)) {
        goto at_F16C;
    }
    SOE_AT(0xF134);
    saved_a = r->a;
    SOE_PUSH(0xF134, saved_a);
    if (RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x) == 0) {
        goto at_F13F;
    }
    SOE_AT(0xF13A);
    r->x = (uint8_t)(r->x - 2u);
    RAM8(JOYPAD_CHORD_INDEX_ADDR) = (uint8_t)r->x;
at_F13F:
    SOE_AT(0xF13F);
    RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x) = saved_a;
    DP16(r, 0x28u) = 0x008Cu;
    r->a = 0x008Cu;
    r->x = 0u;
    soe_nz8(r, r->x);
at_F166:
    SOE_AT_LOOP(0xF166, r);
    r->a = ROM16(0x8CF216u + r->x);
    if (r->a == 0) {
        goto at_F16C;
    }
    SOE_AT(0xF14C);
    DP16(r, 0x26u) = r->a;
    saved_x = (uint8_t)r->x;
    SOE_PUSH(0xF14E, saved_x);
    r->x = RAM8(JOYPAD_CHORD_INDEX_ADDR);
    SOE_LOAD(0xF14F, r->x);
    r->y = 0u;
    soe_nz8(r, r->y);
at_F15A:
    SOE_AT_LOOP(0xF15A, r);
    r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
    if (r->a == 0) {
        goto at_F170;
    }
    SOE_AT(0xF15E);
    soe_cmp16(r, r->a, RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x));
    if (r->a == RAM16(JOYPAD_CHORD_HISTORY_ADDR + r->x)) {
        goto at_F156;
    }
    SOE_AT(0xF163);
    r->x = (uint8_t)(saved_x + 2u);
    soe_nz8(r, r->x);
    goto at_F166;
at_F156:
    SOE_AT(0xF156);
    r->x = (uint8_t)(r->x + 2u);
    r->y = (uint8_t)(r->y + 2u);
    soe_nz8(r, r->x);
    goto at_F15A;
at_F170:
    SOE_AT(0xF170);
    r->y = (uint8_t)(r->y + 2u);
    r->a = LONG16(SOE_DPPTR(r, 0x26u) + r->y);
    saved_a_2 = r->a;
    SOE_PUSH(0xF178, saved_a_2);
    r->p &= (uint8_t)~SOE_X;
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_own_return(r);
    return;
at_F16C:
    SOE_AT(0xF16C);
    r->p &= (uint8_t)~SOE_X;
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
