/*
 * $8E:8FD0 shop_sell_armour, RTS, 16-bit A, 16-bit X and Y.
 * A shop buys a piece of armour from the party.
 *
 * The sell side of an armour shop. The last piece of a kind that is worn is not bought. The price goes into the act's
 * purse. It has nothing to do with quantities or with weapon experience, as earlier notes on this address and on
 * `$8E:9000` said: `$0AC6` and `$0AC8` are the purse, `$0ABE`-`$0AC4` the worn armour.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(shop_sell_armour, 0x8E8FD0, RTS)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;
    uint16_t before;

    SOE_AT(0x8FD0);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = DP16(r, 0x95u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(RAM16(0x0002u + r->y) << 1), 4u);
    r->x = RAM16(DP16(r, 0x95u) + r->a);
    SOE_LOAD(0x8FE7, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x8FEC, r->x);
    r->x = LONG16(0x8E0006u + r->x);
    SOE_LOAD(0x8FF1, r->x);
    r->y = r->a;
    r->a = ROM16(0xC43894u + r->x);
    if (r->a != RAM16(EQUIPPED_ACCESSORY_ADDR)) {
        SOE_AT(0x8FFB);
        if (r->a != RAM16(EQUIPPED_BRACERS_ADDR)) {
            SOE_AT(0x9000);
            if (r->a != RAM16(EQUIPPED_BODY_ARMOR_ADDR)) {
                SOE_AT(0x9005);
                if (r->a != RAM16(EQUIPPED_HELMET_ADDR)) {
                    goto at_9022;
                }
            }
        }
    }
    SOE_AT(0x900A);
    r->x = r->x >> 1;
    SOE_LOAD(0x900C, r->x);
    r->a = RAM16(ITEM_QTY_CALL_BEADS_ADDR + r->x) & 0x00FFu;
    soe_cmp16(r, r->a, 2u);
    if ((int16_t)(r->a - 2u) < 0) {
        SOE_AT(0x9018);
        RAM16(RING_MENU_STATUS_FLAGS_ADDR) |= 0x0040u;
        r->db = caller_db;
        r->a = 0x0040u;
        soe_nz8(r, caller_db);
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
at_9022:
    SOE_AT(0x9022);
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x9029, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, RAM16(CURRENCY_TALONS_ADDR + r->x), RAM16(WEAPON_NEXT_LEVEL_XP_THRESHOLD_ADDR));
    RAM16(CURRENCY_TALONS_ADDR + r->x) = r->a;
    soe_set_a8(r, soe_adc8(r, 0u, RAM8(CURRENCY_TALONS_ADDR + 2u + r->x)));
    RAM8(CURRENCY_TALONS_ADDR + 2u + r->x) = SOE_A8(r);
    r->db = 0x8Eu;
    saved_a = r->a;
    SOE_PUSH(0x9043, saved_a);
    saved_x = r->x;
    SOE_PUSH(0x9044, saved_x);
    saved_y = r->y;
    SOE_PUSH(0x9045, saved_y);
    r->a = 0x0043u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a;
    r->x = saved_x;
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x905E, r->x);
    DP16(r, 0x02u) = LONG16(0x8E0AC6u + r->x);
    DP16(r, 0x04u) = LONG16(0x8E0AC8u + r->x) & 0x00FFu;
    DP16(r, 0x22u) = 0x2FF4u;
    DP16(r, 0x24u) = 0x007Eu;
    r->a = 0x007Eu;
    soe_nz16(r, r->a);
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
    r->db = 0x7Eu;
    r->y = DP16(r, 0x95u);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(RAM16(0x0002u + r->y) << 1), 4u);
    r->x = RAM16(DP16(r, 0x95u) + r->a);
    SOE_LOAD(0x908F, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x9094, r->x);
    r->y = r->a;
    r->a = LONG16(0x8E0006u + r->x);
    before = r->a;
    r->a = before >> 1;
    r->x = r->a;
    SOE_LOAD(0x909A, r->x);
    soe_set_a8(r, (uint8_t)(RAM8(ITEM_QTY_CALL_BEADS_ADDR + r->x) - 1u));
    RAM8(ITEM_QTY_CALL_BEADS_ADDR + r->x) = SOE_A8(r);
    soe_carry(r, (before & 1u) != 0);
    if (SOE_A8(r) == 0) {
        SOE_AT(0x90AB);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_call_rtl(0x8E9CA1u, r);   /* shop_populate_sell_list */
        r->y = DP16(r, 0x95u);
        if (ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) != 0) {
            SOE_AT(0x90C1);
            ABSI16(r, 0x0002u, r->y) = r->d;
            r->a = 0x0080u;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x90B7);
        ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) = 0x0010u;
        r->a = 0x0010u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x90A8);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, false);
}
