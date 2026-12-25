/*
 * $8C:E4B1 script_op_97_palette_transfer, RTS, 16-bit A, 16-bit X and Y.
 * Script opcode 0x97 palette data transfer.
 *
 * Handler for script opcode 0x97. Its seven expression operands and palette data path are documented in
 * opcode-97-palette-transfer.md. Clean C reconstruction: `reconstructed-c/8C/8CE4B1_opcode_97_palette_transfer.c`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

void cgram_palette_dma_enqueue_or_immediate_bind(soe_regs r);   /* $80:85FA */

SOE_OWN_DB(script_op_97_palette_transfer, 0x8CEA43)

SOE_BIND(script_op_97_palette_transfer, 0x8CE4B1, RTS)
{
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;
    uint8_t caller_db;
    uint16_t before;

    SOE_AT(0xE4B1);
    ABS16(r, CGRAM_DMA_LOCK_ADDR)++;
    soe_nz16(r, ABS16(r, CGRAM_DMA_LOCK_ADDR));
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_2 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_3 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_4 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_5 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    saved_a_6 = r->a;
    soe_call_rtl(0x8CEA43u, r);   /* script_eval_expression */
    DP16(r, 0x1Cu) = r->a;
    DP16(r, 0x10u) = r->a;
    DP16(r, 0x14u) = 1u;
    DP16(r, 0x02u) = (uint16_t)(saved_a_6 << 1);
    DP16(r, 0x04u) = saved_a_5;
    DP16(r, 0x12u) = saved_a_4;
    DP16(r, 0x0Eu) = (uint16_t)((saved_a_3 << 8 | saved_a_3 >> 8) << 2);
    DP16(r, 0x0Au) = (uint16_t)(saved_a_2 << 5);
    DP16(r, 0x06u) = saved_a;
    DP16(r, 0x2Cu) = 0u;
    DP16(r, 0x2Au) = 4u;
    DP16(r, 0x28u) = 0x007Eu;
    DP16(r, 0x26u) = (uint16_t)(0x6187u + DP16(r, 0x02u));
    DP16(r, 0x30u) = 0x007Eu;
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x65F1u, DP16(r, 0x02u));
    DP16(r, 0x2Eu) = r->a;
    caller_db = r->db;
    r->db = 0x80u;
    soe_nz8(r, 0x80u);
    for (;;) {
        SOE_AT_LOOP(0xE57D, r);
        DP16(r, 0x10u)--;
        soe_nz16(r, DP16(r, 0x10u));
        if ((int16_t)DP16(r, 0x10u) < 0) {
            break;
        }
        SOE_AT(0xE526);
        soe_call_rtl(0x90D34Cu, r);   /* memory_block_copy_indirect_words */
        r->a = LONG16(SOE_DPPTR(r, 0x2Eu));
        DP16(r, 0x08u) = r->a;
        r->a = (uint16_t)((r->a & 0x001Fu) + DP16(r, 0x06u));
        if ((int16_t)r->a >= 0) {
            SOE_AT(0xE539);
            if ((int16_t)(r->a - 0x0020u) >= 0) {
                SOE_AT(0xE53E);
                r->a = 0x001Fu;
            }
        } else {
            SOE_AT(0xE536);
            r->a = r->d;
        }
        SOE_AT(0xE541);
        DP16(r, 0x0Cu) = r->a;
        r->a = (uint16_t)((DP16(r, 0x08u) & 0x03E0u) + DP16(r, 0x0Au));
        if ((int16_t)r->a >= 0) {
            SOE_AT(0xE550);
            if ((int16_t)(r->a - 0x0400u) >= 0) {
                SOE_AT(0xE555);
                r->a = 0x03E0u;
            }
        } else {
            SOE_AT(0xE54D);
            r->a = r->d;
        }
        SOE_AT(0xE558);
        DP16(r, 0x0Cu) = r->a | DP16(r, 0x0Cu);
        soe_carry(r, false);
        r->a = soe_adc16(r, DP16(r, 0x08u) & 0x7C00u, DP16(r, 0x0Eu));
        if (!(r->p & SOE_N)) {
            SOE_AT(0xE569);
            soe_cmp16(r, r->a, 0x8000u);
            if ((int16_t)(r->a - 0x8000u) >= 0) {
                SOE_AT(0xE56E);
                r->a = 0x7C00u;
            }
        } else {
            SOE_AT(0xE566);
            r->a = r->d;
        }
        SOE_AT(0xE571);
        r->a |= DP16(r, 0x0Cu);
        LONG16(SOE_DPPTR(r, 0x2Eu)) = r->a;
        DP16(r, 0x26u)++;
        DP16(r, 0x26u)++;
        DP16(r, 0x2Eu)++;
        DP16(r, 0x2Eu)++;
        soe_nz16(r, DP16(r, 0x2Eu));
    }
    SOE_AT(0xE581);
    DP16(r, 0x28u) = 0x007Eu;
    soe_carry(r, false);
    r->a = soe_adc16(r, 0x65F1u, DP16(r, 0x02u));
    DP16(r, 0x26u) = r->a;
    DP16(r, 0x2Eu) = DP16(r, 0x02u) >> 1;
    r->a = DP16(r, 0x1Cu);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    cgram_palette_dma_enqueue_or_immediate_bind(soe_pass(r));
    r->db = caller_db;
    ABS16(r, CGRAM_DMA_LOCK_ADDR)--;
    soe_nz16(r, ABS16(r, CGRAM_DMA_LOCK_ADDR));
    soe_carry(r, true);
}
