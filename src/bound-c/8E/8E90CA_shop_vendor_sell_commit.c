/*
 * $8E:90CA shop_vendor_sell_commit, RTS, 16-bit A, 16-bit X and Y.
 * Add resale value to 24-bit purse, play cash chime, and update UI.
 *
 * Adds the item resale value in `$7E:0BF5` to the player's 24-bit currency purse (`$7E:0AC6,x` and `$7E:0AC8,x`),
 * triggers the cash register sound effect `$0043`, and refreshes the currency balance in dialogue window `$03DD`. Full
 * disassembly and clean C reconstruction: `docs/disassembly/ui/shop-transactions.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_BIND(shop_vendor_sell_commit, 0x8E90CA, RTS)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_x;

    SOE_AT(0x90CA);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x90DA, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, RAM16(CURRENCY_TALONS_ADDR + r->x), RAM16(WEAPON_NEXT_LEVEL_XP_THRESHOLD_ADDR));
    RAM16(CURRENCY_TALONS_ADDR + r->x) = r->a;
    soe_set_a8(r, soe_adc8(r, 0u, RAM8(CURRENCY_TALONS_ADDR + 2u + r->x)));
    RAM8(CURRENCY_TALONS_ADDR + 2u + r->x) = SOE_A8(r);
    r->db = 0x8Eu;
    saved_a = r->a;
    SOE_PUSH(0x90F4, saved_a);
    saved_x = r->x;
    SOE_PUSH(0x90F5, saved_x);
    r->a = 0x0043u;
    soe_nz16(r, r->a);
    play_sound_bind(soe_pass(r));
    r->a = saved_a;
    r->x = saved_x;
    r->y = 0x03DDu;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x910F, r->x);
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
    SOE_LOAD(0x9140, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x9145, r->x);
    r->y = r->a;
    r->a = LONG16(0x8E0006u + r->x);
    r->x = r->a;
    SOE_LOAD(0x914A, r->x);
    soe_set_a8(r, (uint8_t)(RAM8(ITEM_QTY_PETALS_ADDR + r->x) - 1u));
    RAM8(ITEM_QTY_PETALS_ADDR + r->x) = SOE_A8(r);
    if (SOE_A8(r) == 0) {
        SOE_AT(0x915B);
        r->db = caller_db;
        soe_nz8(r, caller_db);
        soe_call_rtl(0x8E9C68u, r);   /* shop_ingredient_catalog_populator */
        r->y = DP16(r, 0x95u);
        if (ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y) != 0) {
            SOE_AT(0x9171);
            ABSI16(r, 0x0002u, r->y) = r->d;
            r->a = 0x0080u;
            soe_nz16(r, r->a);
            soe_carry(r, true);
            return;
        }
        SOE_AT(0x9167);
        ABS16(r, RING_MENU_STATUS_FLAGS_ADDR) = 0x0010u;
        r->a = 0x0010u;
        soe_nz16(r, r->a);
        soe_call_rtl(0x8EAD67u, r);   /* ring_close */
        return;
    }
    SOE_AT(0x9158);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    soe_carry(r, false);
}
