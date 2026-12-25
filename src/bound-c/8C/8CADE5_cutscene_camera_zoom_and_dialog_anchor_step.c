/*
 * $8C:ADE5 cutscene_camera_zoom_and_dialog_anchor_step, RTL, 16-bit A, 16-bit X and Y.
 * Cutscene camera zoom and dialogue anchor step using Mode 7 matrix.
 *
 * Adjusts camera zoom and anchors dialogue speech bubble windows above the talking entity using Mode 7 hardware matrix
 * registers $211B and $211C during cutscenes and merchant interactions.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define M7A         0x211Bu
#define M7B         0x211Cu
#define MDMAEN      0x420Bu
#define RDMPYL      0x4216u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(cutscene_camera_zoom_and_dialog_anchor_step, 0x80858C, 0x8CB05F, 0x8EE41E)

SOE_BIND(cutscene_camera_zoom_and_dialog_anchor_step, 0x8CADE5, RTL)
{
    uint16_t io_value;
    uint16_t io_value_2;
    uint16_t before;
    uint16_t saved_y;
    uint16_t saved_a;
    uint16_t saved_a_2;
    uint16_t saved_a_3;
    uint16_t saved_a_4;
    uint16_t saved_a_5;
    uint16_t saved_a_6;
    uint16_t before_2;

    SOE_AT(0xADE5);
    if (!(r->p & SOE_Z)) {
        SOE_AT(0xADE7);
        DP16(r, 0x72u) = 0u;
        soe_call_rtl(0x80858Cu, r);   /* wait_for_nmi */
    }
    SOE_AT(0xADED);
    r->a = ABSI16(r, 0x002Au, r->y);
    r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
    soe_bit_imm(r, r->a, 2u);
    if ((r->a & 2u) != 0) {
        SOE_AT(0xADF6);
        DP16(r, 0x8Eu) = r->y;
        r->a = 0x03FFu;
        r->p |= SOE_M;
        soe_db_write8(r, M7A, SOE_A8(r));
        soe_db_write8(r, M7A, (uint8_t)(r->a << 8 | r->a >> 8));
        soe_db_write8(r, M7B, 1u);
        soe_set_a8(r, 1u);
        r->p &= (uint8_t)~SOE_M;
        DP16(r, 0x04u) = ABSI16(r, 0x0014u, r->y);
        DP16(r, 0x02u) = ABSI16(r, 0x0016u, r->y);
        DP16(r, 0x06u) = ABSI16(r, 0x001Cu, r->y);
        soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x04u) - 1u) | 0x4000u));
        io_value = soe_db_read16(r, RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)((DP16(r, 0x02u) - 1u) << 1), io_value);
        DP16(r, 0x0Eu) = r->a;
        r->a = ABSI16(r, 0x001Eu, r->y);
        DP16(r, 0x08u) = r->a;
        r->a += 2u;
        DP16(r, 0x32u) = r->a;
        soe_nz16(r, r->a);
        do {
            SOE_AT_LOOP(0xAE36, r);
            soe_db_write16(r, 0x4312u, (uint16_t)(DP16(r, 0x0Eu) + 0xC800u));
            soe_db_write16(r, 0x4315u, (uint16_t)((DP16(r, 0x06u) + 2u) << 1));
            r->p |= SOE_M;
            soe_db_write8(r, 0x4314u, 0x7Fu);
            soe_db_write8(r, 0x4311u, 0x34u);
            soe_db_write8(r, 0x4310u, 0x81u);
            soe_db_write8(r, MDMAEN, 2u);
            soe_set_a8(r, 2u);
            r->p &= (uint8_t)~SOE_M;
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x0Eu), 0x0040u);
            DP16(r, 0x0Eu) = r->a;
            DP16(r, 0x32u)--;
            soe_nz16(r, DP16(r, 0x32u));
        } while (DP16(r, 0x32u) != 0);
        SOE_AT(0xAE6B);
        soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x04u) + DP16(r, 0x08u)) | 0x4000u));
        io_value_2 = soe_db_read16(r, RDMPYL);
        soe_carry(r, false);
        r->a = soe_adc16(r, (uint16_t)((DP16(r, 0x02u) - 1u) << 1), io_value_2);
        DP16(r, 0x0Eu) = r->a;
        for (;;) {
            SOE_AT_LOOP(0xAE80, r);
            DP16(r, 0x28u) = 0x007Fu;
            r->a = DP16(r, 0x08u);
            soe_cmp16(r, r->a, 3u);
            if ((int16_t)(r->a - 3u) < 0) {
                break;
            }
            SOE_AT(0xAE8C);
            DP16(r, 0x26u) = (uint16_t)(DP16(r, 0x0Eu) + 0xC800u);
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x0Eu) >> 1, 0x0800u);
            DP16(r, 0x2Eu) = r->a;
            r->a = (uint16_t)(DP16(r, 0x06u) + 2u);
            before = r->a;
            r->a = (uint16_t)(before << 1);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_carry(r, (before & 0x8000u) != 0);
            vram_dma_upload_tile_block_bind(soe_pass(r));
            soe_carry(r, true);
            r->a = soe_sbc16(r, DP16(r, 0x0Eu), 0x0040u);
            DP16(r, 0x0Eu) = r->a;
            DP16(r, 0x08u)--;
            r->a = ABSI16(r, 0x002Au, r->y);
            r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
            soe_bit_imm(r, r->a, 1u);
            if ((r->a & 1u) == 0) {
                SOE_AT(0xAEB9);
                soe_call_rtl(0x8CB05Fu, r);   /* dialogue_window_pointer_tail_vram_upload */
                saved_y = r->y;
                saved_a = DP16(r, 0x02u);
                SOE_PUSH(0xAEC0, saved_a);
                saved_a_2 = DP16(r, 0x04u);
                SOE_PUSH(0xAEC3, saved_a_2);
                saved_a_3 = DP16(r, 0x06u);
                SOE_PUSH(0xAEC6, saved_a_3);
                saved_a_4 = DP16(r, 0x08u);
                SOE_PUSH(0xAEC9, saved_a_4);
                saved_a_5 = DP16(r, 0x0Eu);
                SOE_AT(0xAECC);
                SOE_PUSH(0xAECC, saved_a_5);
                saved_a_6 = DP16(r, 0x10u);
                SOE_PUSH(0xAECF, saved_a_6);
                r->a = ABS16(r, JOYPAD1_TRIGGERED_ADDR);
                r->p = (uint8_t)((r->p & ~SOE_N) | ((int16_t)r->a < 0 ? SOE_N : 0));
                soe_bit_imm(r, r->a, 0x0080u);
                if ((r->a & 0x0080u) == 0) {
                    SOE_AT(0xAED8);
                    soe_call_rtl(0x8EE41Eu, r);   /* per_frame_field_tick */
                }
                SOE_AT(0xAEDC);
                DP16(r, 0x10u) = saved_a_6;
                DP16(r, 0x0Eu) = saved_a_5;
                DP16(r, 0x08u) = saved_a_4;
                DP16(r, 0x06u) = saved_a_3;
                DP16(r, 0x04u) = saved_a_2;
                DP16(r, 0x02u) = saved_a;
                r->a = saved_a;
                r->y = saved_y;
                soe_nz16(r, r->y);
            }
        }
        SOE_AT(0xAEF1);
        DP16(r, 0x08u)++;
        DP16(r, 0x08u)++;
        soe_nz16(r, DP16(r, 0x08u));
        do {
            SOE_AT_LOOP(0xAEF5, r);
            DP16(r, 0x26u) = (uint16_t)(DP16(r, 0x0Eu) + 0xC800u);
            soe_carry(r, false);
            r->a = soe_adc16(r, DP16(r, 0x0Eu) >> 1, 0x0800u);
            DP16(r, 0x2Eu) = r->a;
            r->a = (uint16_t)(DP16(r, 0x06u) + 2u);
            before_2 = r->a;
            r->a = (uint16_t)(before_2 << 1);
            r->x = r->a;
            soe_nz16(r, r->x);
            soe_carry(r, (before_2 & 0x8000u) != 0);
            vram_dma_upload_tile_block_bind(soe_pass(r));
            soe_carry(r, true);
            r->a = soe_sbc16(r, DP16(r, 0x0Eu), 0x0040u);
            DP16(r, 0x0Eu) = r->a;
            DP16(r, 0x08u)--;
            soe_nz16(r, DP16(r, 0x08u));
        } while ((int16_t)DP16(r, 0x08u) >= 0);
        SOE_AT(0xAF1C);
        ABSI16(r, 0x002Au, r->y) = r->d;
        r->a = r->d;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0xADF5);
}
