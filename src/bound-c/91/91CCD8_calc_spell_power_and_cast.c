/*
 * $91:CCD8 calc_spell_power_and_cast, RTL, 16-bit A, 16-bit X and Y.
 * Formula power calculator & cast execution.
 *
 * Core alchemy formula execution and spell power calculation engine: 1. Counts active targets in spell slot list at
 * `+0x2E`. 2. Computes Gross Power: Base Power (`$C4:5E6B`) $\times$ Level Multiplier (`$C4:5BA5`) via hardware
 * multiplier `$4202`. 3. Splits power across multi-targets: Divided Power = Gross Power / (Targets + 1) via hardware
 * divider `$4204`/`$4206`. 4. Adds random variance: Final Power = 50% min + RNG(0 .. 50% Divided Power) via `$80:AD62`.
 * 5. Progresses formula experience points (`$7E:2F52`), leveling up formula at 100 XP. Full disassembly and clean C
 * reconstruction: `docs/disassembly/combat/alchemy-formulas.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDDIVL      0x4214u
#define RDMPYL      0x4216u
#define WRDIVB      0x4206u
#define WRDIVL      0x4204u
#define WRMPYA      0x4202u

void strcpy_24bit_pointers_bind(soe_regs r);   /* $80:B149 */
void cutscene_script_enqueue_bind(soe_regs r);   /* $8C:C521 */

SOE_OWN_DB(calc_spell_power_and_cast)

SOE_BIND(calc_spell_power_and_cast, 0x91CCD8, RTL)
{
    uint8_t caller_db;
    uint16_t saved_y;
    uint16_t saved_y_2;
    uint16_t saved_x;
    uint16_t saved_x_2;
    uint16_t saved_y_3;
    uint16_t saved_y_4;
    uint16_t saved_x_3;
    uint16_t saved_x_4;
    uint16_t saved_x_5;
    uint16_t saved_word;

    SOE_AT(0xCCD8);
    caller_db = r->db;
    r->db = 0x7Eu;
    saved_y = r->y;
    r->a = DP16(r, 0x4Cu);
    RAM16(0x0028u + r->y) = r->a;
    saved_y_2 = r->y;
    DP16(r, 0x42u) = 0u;
    soe_nz16(r, r->a);
    for (;;) {
        SOE_AT_LOOP(0xCCE7, r);
        r->a = RAM16(0x002Eu + r->y);
        if (r->a == 0) {
            break;
        }
        SOE_AT(0xCCEC);
        DP16(r, 0x42u)++;
        r->y += 2u;
        soe_nz16(r, r->y);
    }
    SOE_AT(0xCCF2);
    saved_x = r->x;
    SOE_PUSH(0xCCF3, saved_x);
    r->x = RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + r->x);
    SOE_LOAD(0xCCF8, r->x);
    r->a = (uint16_t)(((ROM16(0xC45BA5u + r->x) & 0x00FFu) << 8 | (ROM16(0xC45BA5u + r->x) & 0x00FFu) >> 8) | ROM16(0xC45E6Bu +
        saved_x));
    soe_io_write16(WRMPYA, r->a);
    r->x = saved_x;
    r->y = saved_y_2;
    SOE_AT(0xCD0C);
    r->a = soe_io_read16(RDMPYL);
    soe_io_write16(WRDIVL, r->a);
    r->p |= SOE_M;
    soe_io_write8(WRDIVB, (uint8_t)(DP8(r, 0x42u) + 1u));
    soe_set_a8(r, (uint8_t)(DP8(r, 0x42u) + 1u));
    r->p &= (uint8_t)~SOE_M;
    SOE_AT(0xCD22);
    SOE_AT(0xCD25);
    r->a = soe_io_read16(RDDIVL);
    DP16(r, 0x12u) = r->a;
    DP16(r, 0x02u) = r->a >> 1;
    soe_carry(r, true);
    r->a = soe_sbc16(r, DP16(r, 0x12u), DP16(r, 0x02u));
    DP16(r, 0x12u) = r->a;
    saved_x_2 = r->x;
    SOE_PUSH(0xCD36, saved_x_2);
    saved_y_3 = r->y;
    SOE_PUSH(0xCD37, saved_y_3);
    soe_call_rtl(0x80AD62u, r);   /* random_below */
    RAM16(0x002Au + saved_y_3) = (uint16_t)(r->a + DP16(r, 0x12u));
    saved_y_4 = saved_y_3;
    SOE_PUSH(0xCD44, saved_y_4);
    saved_x_3 = saved_x_2;
    SOE_PUSH(0xCD49, saved_x_3);
    r->x = RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + saved_x_2);
    SOE_LOAD(0xCD4A, r->x);
    soe_carry(r, false);
    r->a = soe_adc16(r, ROM16(0xC45B9Cu + r->x) & 0x00FFu, RAM16(FORMULA_XP_ACID_RAIN_ADDR + saved_x_3));
    r->x = saved_x_3;
    r->y = saved_y_3;
    soe_cmp16(r, r->a, 0x0064u);
    if ((int16_t)(r->a - 0x0064u) >= 0) {
        SOE_AT(0xCD5D);
        saved_x_4 = r->x;
        SOE_PUSH(0xCD5D, saved_x_4);
        r->x = saved_x_4;
        SOE_LOAD(0xCD60, r->x);
        DP16(r, 0x28u) = 0x00C4u;
        r->a = ROM16(0xC45D09u + r->x);
        DP16(r, 0x26u) = r->a;
        soe_nz16(r, r->a);
        soe_call_rtl(0x80B37Au, r);   /* alloc_circular_hud_text_buffer_slot */
        r->a = DP16(r, 0x22u);
        DP16(r, 0x12u) = r->a;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        soe_carry(r, false);
        r->a = soe_adc16(r, r->y, DP16(r, 0x22u));
        DP16(r, 0x22u) = r->a;
        DP16(r, 0x26u) = 0xCE2Cu;
        DP16(r, 0x28u) = 0x0091u;
        r->a = 0x0091u;
        soe_nz16(r, r->a);
        strcpy_24bit_pointers_bind(soe_pass(r));
        r->a = (uint16_t)(RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + saved_x_4) + 1u);
        r->x = saved_x_4;
        if (r->a == 0x000Au) {
            goto at_CDC9;
        }
        SOE_AT(0xCD96);
        RAM16(FORMULA_COMBAT_POWER_ARRAY_ADDR + r->x) = r->a;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->a, 0x0030u);
        LONG16(SOE_DPPTR(r, 0x22u) + r->y) = r->a;
        r->a = DP16(r, 0x12u);
        SOE_AT(0xCDA1);
        DP16(r, 0x22u) = r->a;
        saved_x_5 = r->x;
        SOE_PUSH(0xCDA3, saved_x_5);
        saved_word = DP16(r, 0x22u);
        SOE_PUSH(0xCDA4, saved_word);
        soe_nz16(r, r->a);
        soe_call_rtl(0x8CC4F6u, r);   /* cutscene_dialogue_queue_reset */
        DP16(r, 0x22u) = 0x60ADu;
        DP16(r, 0x24u) = 0x00C4u;
        r->a = 0x00C4u;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        DP16(r, 0x24u) = 0x007Eu;
        DP16(r, 0x22u) = saved_word;
        r->a = saved_word;
        soe_nz16(r, r->a);
        cutscene_script_enqueue_bind(soe_pass(r));
        r->a = r->d;
        r->x = saved_x_5;
    }
    SOE_AT(0xCDC6);
    RAM16(FORMULA_XP_ACID_RAIN_ADDR + r->x) = r->a;
at_CDC9:
    SOE_AT(0xCDC9);
    r->a = (uint16_t)(r->x << 1);
    DP16(r, 0x02u) = r->a;
    r->x = r->a;
    SOE_LOAD(0xCDD0, r->x);
    r->a = ROM16(0xC4601Fu + r->x) & 0x00FFu;
    DP16(r, 0x12u) = r->a;
    r->y = r->a;
    SOE_LOAD(0xCDDA, r->y);
    r->a = ROM16(0xC46021u + r->x) & 0x00FFu;
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0xCDE2, r->x);
    DP16(r, 0x12u) = r->a;
    r->p |= SOE_M;
    RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y) = (uint8_t)(SOE_A8(r) + RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y));
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y)));
    r->p &= (uint8_t)~SOE_M;
    RAM16(ING_QTY_WAX_ADDR + r->x) -= DP16(r, 0x12u);
    r->x = DP16(r, 0x02u);
    SOE_LOAD(0xCDFC, r->x);
    r->a = ROM16(0xC46020u + r->x) & 0x00FFu;
    DP16(r, 0x12u) = r->a;
    r->y = r->a;
    SOE_AT(0xCE07);
    SOE_LOAD(0xCE07, r->y);
    r->a = ROM16(0xC46022u + r->x) & 0x00FFu;
    r->x = DP16(r, 0x12u);
    SOE_LOAD(0xCE0F, r->x);
    DP16(r, 0x12u) = r->a;
    r->p |= SOE_M;
    RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y) = (uint8_t)(SOE_A8(r) + RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y));
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + RAM8(FORMULA_USAGE_ACID_RAIN_ADDR + r->y)));
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, true);
    r->a = soe_sbc16(r, RAM16(ING_QTY_WAX_ADDR + r->x), DP16(r, 0x12u));
    RAM16(ING_QTY_WAX_ADDR + r->x) = r->a;
    r->db = caller_db;
    r->y = saved_y;
    soe_nz8(r, caller_db);
}
