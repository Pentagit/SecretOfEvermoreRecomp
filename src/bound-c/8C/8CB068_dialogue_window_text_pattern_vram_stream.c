/*
 * $8C:B068 dialogue_window_text_pattern_vram_stream, RTL, 16-bit A, 16-bit X and Y.
 * Dialogue window text tile patterns and border VRAM stream.
 *
 * Streams decoded window border graphics and font character bitmap tile blocks directly into SNES VRAM memory spaces via
 * DMA.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define RDMPYL      0x4216u
#define WMADDL      0x2181u
#define WMDATA      0x2180u
#define WRMPYA      0x4202u

void vram_dma_upload_tile_block_bind(soe_regs r);   /* $80:8650 */

SOE_ENTRY_DB(dialogue_window_text_pattern_vram_stream, 0x8086B2)

SOE_BIND(dialogue_window_text_pattern_vram_stream, 0x8CB068, RTL)
{
    uint16_t io_value;
    uint16_t before;
    uint16_t before_2;
    uint16_t io_value_2;
    uint16_t before_3;

    SOE_AT(0xB068);
    soe_db_write16(r, 0x2182u, 0x7FD7u);
    soe_db_write16(r, WMADDL, 0xD71Eu);
    r->a = 0x2570u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0x2571u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)((DP16(r, 0x06u) >> 1) - 2u);
    soe_cmp16(r, r->a, 1u);
    if (r->a != 1u) {
        SOE_AT(0xB09A);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB09B, r);
            r->a = 0x2572u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB0AC);
    r->a = DP16(r, 0x06u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB0B3);
        r->a = 0x2573u;
        r->p |= SOE_M;
        soe_db_write8(r, WMDATA, SOE_A8(r));
        soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
        r->p &= (uint8_t)~SOE_M;
    }
    SOE_AT(0xB0C1);
    r->a = DP16(r, 0x06u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB0C8);
        r->a = 0x6573u;
        r->p |= SOE_M;
        soe_db_write8(r, WMDATA, SOE_A8(r));
        soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
        r->p &= (uint8_t)~SOE_M;
    }
    SOE_AT(0xB0D6);
    r->a = (uint16_t)((DP16(r, 0x06u) >> 1) - 2u);
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) >= 0) {
        SOE_AT(0xB0E0);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB0E1, r);
            r->a = 0x6572u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB0F2);
    r->a = 0x6571u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0x6570u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0x2574u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)(DP16(r, 0x08u) - 2u);
    if (r->a != 0) {
        SOE_AT(0xB122);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB123, r);
            r->a = 0x2575u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB134);
    r->a = 0xA574u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0x6574u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)(DP16(r, 0x08u) - 2u);
    if (r->a != 0) {
        SOE_AT(0xB156);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB157, r);
            r->a = 0x6575u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB168);
    r->a = 0xE574u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0xA570u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0xA571u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)((DP16(r, 0x06u) >> 1) - 2u);
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) >= 0) {
        SOE_AT(0xB19C);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB19D, r);
            r->a = 0xA572u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB1AE);
    r->a = DP16(r, 0x06u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB1B7);
        r->a = 0xA573u;
        r->p |= SOE_M;
        soe_db_write8(r, WMDATA, SOE_A8(r));
        soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    }
    SOE_AT(0xB1C3);
    r->p &= (uint8_t)~SOE_M;
    r->a = DP16(r, 0x06u);
    if ((r->a & 1u) == 0) {
        SOE_AT(0xB1CC);
        r->a = 0xE573u;
        r->p |= SOE_M;
        soe_db_write8(r, WMDATA, SOE_A8(r));
        soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    }
    SOE_AT(0xB1D8);
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)((DP16(r, 0x06u) >> 1) - 2u);
    soe_cmp16(r, r->a, 1u);
    if ((int16_t)(r->a - 1u) >= 0) {
        SOE_AT(0xB1E4);
        r->x = r->a;
        soe_nz16(r, r->x);
        do {
            SOE_AT_LOOP(0xB1E5, r);
            r->a = 0xE572u;
            r->p |= SOE_M;
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->a = (uint16_t)(r->a << 8 | r->a >> 8);
            soe_db_write8(r, WMDATA, SOE_A8(r));
            r->p &= (uint8_t)~SOE_M;
            r->x--;
            soe_nz16(r, r->x);
        } while (r->x != 0);
    }
    SOE_AT(0xB1F6);
    r->a = 0xE571u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    r->a = 0xE570u;
    r->p |= SOE_M;
    soe_db_write8(r, WMDATA, SOE_A8(r));
    soe_db_write8(r, WMDATA, (uint8_t)(r->a << 8 | r->a >> 8));
    r->p &= (uint8_t)~SOE_M;
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x04u) - 1u) | 0x2000u));
    io_value = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x02u) - 1u), io_value);
    r->a = soe_adc16(r, r->a, 0x0800u);
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x26u) = 0xD71Eu;
    DP16(r, 0x28u) = 0x007Fu;
    r->a = (uint16_t)(DP16(r, 0x06u) + 2u);
    before = r->a;
    r->a = (uint16_t)(before << 1);
    DP16(r, 0x12u) = r->a;
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x12u), DP16(r, 0x26u));
    DP16(r, 0x26u) = r->a;
    r->a = soe_adc16(r, DP16(r, 0x2Eu), 0x0020u);
    DP16(r, 0x2Eu) = r->a;
    r->a = DP16(r, 0x08u);
    before_2 = r->a;
    r->a = (uint16_t)(before_2 << 1);
    DP16(r, 0x12u) = r->a;
    r->x = r->a;
    r->y = 0x0081u;
    soe_nz16(r, r->y);
    soe_carry(r, (before_2 & 0x8000u) != 0);
    soe_call_rtl(0x8086B2u, r);   /* vram_dma_upload_tile_block_with_vmain */
    soe_carry(r, false);
    r->a = soe_adc16(r, DP16(r, 0x12u), DP16(r, 0x26u));
    DP16(r, 0x26u) = r->a;
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x06u) + 1u), DP16(r, 0x2Eu));
    DP16(r, 0x2Eu) = r->a;
    r->x = DP16(r, 0x12u);
    r->y = 0x0081u;
    soe_nz16(r, r->y);
    soe_call_rtl(0x8086B2u, r);   /* vram_dma_upload_tile_block_with_vmain */
    DP16(r, 0x26u) = (uint16_t)(DP16(r, 0x12u) + DP16(r, 0x26u));
    r->y = DP16(r, 0x8Eu);
    soe_db_write16(r, WRMPYA, (uint16_t)((DP16(r, 0x04u) + DP16(r, 0x08u)) | 0x2000u));
    io_value_2 = soe_db_read16(r, RDMPYL);
    soe_carry(r, false);
    r->a = soe_adc16(r, (uint16_t)(DP16(r, 0x02u) - 1u), io_value_2);
    r->a = soe_adc16(r, r->a, 0x0800u);
    DP16(r, 0x2Eu) = r->a;
    r->a = (uint16_t)(DP16(r, 0x06u) + 2u);
    before_3 = r->a;
    r->a = (uint16_t)(before_3 << 1);
    r->x = r->a;
    soe_nz16(r, r->x);
    soe_carry(r, (before_3 & 0x8000u) != 0);
    vram_dma_upload_tile_block_bind(soe_pass(r));
}
