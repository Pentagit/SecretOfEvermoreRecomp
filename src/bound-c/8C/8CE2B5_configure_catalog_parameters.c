/*
 * $8C:E2B5 configure_catalog_parameters, RTS, 16-bit A, 16-bit X and Y.
 * Configure catalog parameter state.
 *
 * Handler of script opcode 0x89. What it does, why it exists and how scripts use it: the opcode entry
 * `knowledge/opcodes/89.md`, served at `soe://rom/assets/scripts/opcodes/89.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

SOE_ENTRY_DB(configure_catalog_parameters, 0x8CEA43)

SOE_BIND(configure_catalog_parameters, 0x8CE2B5, RTS)
{
    uint16_t saved_x;
    uint16_t saved_a;

    SOE_AT(0xE2B5);
    r->p |= SOE_M;
    r->x = 0xFFFFu;
    soe_nz16(r, r->x);
    do {
        SOE_AT_LOOP(0xE2BA, r);
        r->x++;
        soe_set_a8(r, ABSI8(r, SHOP_ITEM_STREAM_BUF_ADDR, r->x));
        soe_nz8(r, SOE_A8(r));
    } while ((int8_t)SOE_A8(r) >= 0);
    SOE_AT(0xE2C0);
    r->p &= (uint8_t)~SOE_M;
    saved_x = r->x;
    SOE_PUSH(0xE2C2, saved_x);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    r->x = r->a;
    SOE_LOAD(0xE2C7, r->x);
    if ((int16_t)(r->a - 8u) >= 0) {
        SOE_AT(0xE2D8);
        if ((int16_t)(r->a - 0x0030u) >= 0) {
            SOE_AT(0xE2E8);
            ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR) |= 8u;
        } else {
            SOE_AT(0xE2DD);
            ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR) |= 4u;
        }
    } else {
        SOE_AT(0xE2CD);
        ABS16(r, SHOP_MODE_CONFIG_MASK_ADDR) |= 2u;
    }
    SOE_AT(0xE2F3);
    r->p |= SOE_M;
    ABSI8(r, SHOP_ITEM_STREAM_BUF_ADDR, saved_x) = ROM8(0x8CE311u + r->x);
    ABSI8(r, SHOP_ITEM_STREAM_BUF_ADDR + 1u, saved_x) = 0xFFu;
    soe_set_a8(r, 0xFFu);
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)(saved_x << 1);
    saved_a = r->a;
    SOE_PUSH(0xE306, saved_a);
    r->x = saved_x;
    soe_nz16(r, r->a);
    soe_carry(r, (saved_x & 0x8000u) != 0);
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    ABSI16(r, SHOP_CATALOG_PRICES_BUF_ADDR, saved_a) = r->a;
    r->x = saved_a;
    soe_nz16(r, r->x);
    soe_carry(r, true);
}
