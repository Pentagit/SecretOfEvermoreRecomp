/*
 * $8E:8E39 shop_weapon_sale_price_and_balance_refresh, RTS, 16-bit A, 16-bit X and Y.
 * Shop weapon sale price and currency balance window refresh.
 *
 * Refreshes the merchant dialogue window ($03DD) with the weapon trade-in credit and updated purse balance when selling
 * weapons or armor.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

void joypad_acknowledge_or_clear_buttons_bind(soe_regs r);   /* $80:8597 */
void play_sound_bind(soe_regs r);   /* $8C:82DC */

SOE_OWN_DB(shop_weapon_sale_price_and_balance_refresh, 0x8CAF2B, 0x8C9E03)

SOE_BIND(shop_weapon_sale_price_and_balance_refresh, 0x8E8E39, RTS)
{
    uint8_t caller_db;
    uint16_t saved_a;
    uint16_t saved_x;
    uint16_t saved_y;

    SOE_AT(0x8E39);
    joypad_acknowledge_or_clear_buttons_bind(soe_pass(r));
    caller_db = r->db;
    r->db = 0x7Eu;
    r->y = DP16(r, 0x95u);
    r->y = (uint16_t)((RAM16(0x0002u + r->y) << 1) + 4u);
    r->x = RAM16(DP16(r, 0x95u) + r->y);
    SOE_LOAD(0x8E50, r->x);
    r->x = ROM16(0x8E8000u + r->x);
    SOE_LOAD(0x8E55, r->x);
    DP16(r, 0x12u) = LONG16(0x8E0006u + r->x);
    r->y = DP16(r, 0x95u);
    r->x = (uint16_t)(RAM16(0x0002u + r->y) << 1);
    SOE_LOAD(0x8E62, r->x);
    DP16(r, 0x02u) = LONG16(0x000BC5u + r->x);
    r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x8E6F, r->x);
    DP16(r, 0x0Cu) = LONG16(0x000AC8u + r->x) & 0x00FFu;
    soe_carry(r, true);
    r->a = soe_sbc16(r, LONG16(0x000AC6u + r->x), DP16(r, 0x02u));
    DP16(r, 0x0Au) = r->a;
    if (!(r->p & SOE_C)) {
        SOE_AT(0x8E84);
        DP16(r, 0x0Cu)--;
        if ((int16_t)DP16(r, 0x0Cu) < 0) {
            SOE_AT(0x8E88);
            RAM16(RING_MENU_STATUS_FLAGS_ADDR) |= 0x0010u;
            r->db = caller_db;
            r->a = 0x0010u;
            soe_nz8(r, caller_db);
            soe_call_rtl(0x8EAD67u, r);   /* ring_close */
            return;
        }
    }
    SOE_AT(0x8E92);
    DP16(r, 0x0Au) = r->a;
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0x8E94, r->x);
    soe_set_a8(r, (uint8_t)(RAM8(ITEM_QTY_PETALS_ADDR + r->x) + 1u));
    soe_cmp8(r, SOE_A8(r), 7u);
    if ((int8_t)(SOE_A8(r) - 7u) < 0) {
        SOE_AT(0x8EAC);
        RAM8(ITEM_QTY_PETALS_ADDR + r->x) = SOE_A8(r);
        r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
        SOE_LOAD(0x8EB8, r->x);
        LONG16(0x000AC6u + r->x) = DP16(r, 0x0Au);
        r->a = DP16(r, 0x0Bu);
        LONG16(0x000AC7u + r->x) = r->a;
        r->db = caller_db;
        saved_a = r->a;
        SOE_PUSH(0x8EC6, saved_a);
        saved_x = r->x;
        SOE_PUSH(0x8EC7, saved_x);
        saved_y = r->y;
        SOE_PUSH(0x8EC8, saved_y);
        r->a = 0x0043u;
        soe_nz16(r, r->a);
        play_sound_bind(soe_pass(r));
        r->a = saved_a;
        r->x = saved_x;
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8CAF2Bu, r);   /* window_tilemap_buffer_init */
        r->x = RAM16(AMMO_RESERVED_2348_ADDR) & 0x00FFu;
        SOE_LOAD(0x8EE1, r->x);
        DP16(r, 0x02u) = ABSI16(r, CURRENCY_TALONS_ADDR, r->x);
        DP16(r, 0x04u) = ABSI16(r, CURRENCY_TALONS_ADDR + 2u, r->x) & 0x00FFu;
        DP16(r, 0x22u) = 0x2FF4u;
        DP16(r, 0x24u) = 0x007Eu;
        r->a = 0x007Eu;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
        r->y = 0x03DDu;
        soe_nz16(r, r->y);
        soe_call_rtl(0x8C9E03u, r);   /* dialogue_format_and_append_line */
        soe_carry(r, false);
        return;
    }
    SOE_AT(0x8EA0);
    RAM16(RING_MENU_STATUS_FLAGS_ADDR) |= 0x0020u;
    r->db = caller_db;
    r->a = 0x0020u;
    soe_nz8(r, caller_db);
    soe_call_rtl(0x8EAD67u, r);   /* ring_close */
}
