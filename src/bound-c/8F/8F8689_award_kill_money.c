/*
 * $8F:8689 award_kill_money, RTL, 16-bit A, 16-bit X and Y.
 * Award a defeated enemy's money in the current era's currency.
 *
 * On death the enemy's money (`+$27`) goes into the currency of the era the party is in, not always the first one.
 * `$2348` picks the counter and the currency's name.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_WRAM_DB(award_kill_money)

SOE_BIND(award_kill_money, 0x8F8689, RTL)
{
    uint16_t saved_word;

    SOE_AT(0x8689);
    r->y = DP16(r, 0x4Cu);
    SOE_LOAD(0x8689, r->y);
    r->x = ABSI16(r, 0x0060u, r->y);
    SOE_LOAD(0x868B, r->x);
    DP16(r, 0x02u) = LONG16(0x8E0027u + r->x);
    DP16(r, 0x04u) = 0u;
    r->x = ABS16(r, AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x869C, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x02u), ABSI16(r, CURRENCY_TALONS_ADDR, r->x));
    ABSI16(r, CURRENCY_TALONS_ADDR, r->x) = r->a;
    if (r->p & SOE_C) {
        SOE_AT(0x86A8);
        ABSI16(r, CURRENCY_TALONS_ADDR + 2u, r->x)++;
    }
    SOE_AT(0x86AB);
    r->a = DP16(r, 0x02u);
    soe_cmp16(r, r->a, 0x01F4u);
    if ((int16_t)(r->a - 0x01F4u) < 0) {
        SOE_AT(0x86F9);
        return;
    }
    SOE_AT(0x86B2);
    soe_call_rtl(0x80B37Au, r);   /* alloc_circular_hud_text_buffer_slot */
    saved_word = DP16(r, 0x22u);
    SOE_PUSH(0x86B6, saved_word);
    DP16(r, 0x26u) = 0x86FAu;
    DP16(r, 0x28u) = 0x008Fu;
    r->a = 0x008Fu;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
    DP16(r, 0x22u) = r->a;
    soe_call_rtl(0x80B21Fu, r);   /* format_32bit_integer_to_decimal_ascii */
    LONG16(SOE_DPPTR(r, 0x22u) + r->y) = 0x0020u;
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(r->y + 1u), DP16(r, 0x22u));
    SOE_AT(0x86DA);
    DP16(r, 0x22u) = r->a;
    r->x = ABS16(r, AMMO_RESERVED_2348_ADDR) & 0x00FFu;
    SOE_LOAD(0x86E2, r->x);
    DP16(r, 0x26u) = ROM16(0x8F8704u + r->x);
    DP16(r, 0x28u) = 0x00C4u;
    r->a = 0x00C4u;
    soe_nz16(r, r->a);
    strcpy_24bit_pointers_bind(soe_pass(r));
    DP16(r, 0x22u) = saved_word;
    r->a = saved_word;
    soe_nz16(r, r->a);
    cutscene_script_enqueue_bind(soe_pass(r));
    SOE_AT(0x86F9);
}
