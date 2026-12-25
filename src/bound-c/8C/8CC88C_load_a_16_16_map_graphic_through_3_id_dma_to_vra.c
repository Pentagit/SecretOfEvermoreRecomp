/*
 * $8C:C88C load_a_16_16_map_graphic_through_3_id_dma_to_vra, RTL, 16-bit A, 16-bit X and Y.
 * Load a 16×16 map graphic through `$EE:0000 + 3·id`, DMA to VRAM.
 *
 * Load a 16×16 map graphic through `$EE:0000 + 3·id`, DMA to VRAM.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (likely).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define VMADDL      0x2116u
#define VMDATAL     0x2118u

SOE_BIND(load_a_16_16_map_graphic_through_3_id_dma_to_vra, 0x8CC88C, RTL)
{
    uint8_t caller_db;
    uint8_t saved_a;
    uint8_t before;
    bool kept;

    SOE_AT(0xC88C);
    caller_db = r->db;
    soe_db_write16(r, VMADDL, DP16(r, 0x2Eu));
    DP16(r, 0x14u) = r->a;
    soe_carry(r, (r->a & 0x8000u) != 0);
    r->a = soe_adc16(r, (uint16_t)(r->a << 1), DP16(r, 0x14u));
    r->x = r->a;
    SOE_LOAD(0xC897, r->x);
    DP16(r, 0x12u) = ROM16(0xEE0000u + r->x);
    r->a = r->d;
    r->p |= SOE_M;
    soe_set_a8(r, ROM8(0xEE0002u + r->x));
    saved_a = SOE_A8(r);
    SOE_PUSH(0xC8A5, saved_a);
    r->db = saved_a;
    DP8(r, 0x14u) = SOE_A8(r);
    soe_set_a8(r, ABS8(r, DP16(r, 0x12u)));
    if ((int8_t)SOE_A8(r) >= 0) {
        goto at_C8B0;
    }
    SOE_AT(0xC8AD);
    SOE_AT(0xC9C0);
    DP16(r, 0x06u) = (uint16_t)(DP16(r, 0x12u) + 1u);
    r->p &= (uint8_t)~SOE_M;
    soe_carry(r, false);
    r->a = soe_adc16(r, r->a & 0x007Fu, DP16(r, 0x12u));
    r->y = r->a;
    SOE_LOAD(0xC9CC, r->y);
    DP16(r, 0x04u) = 0x001Fu;
    DP16(r, 0x08u) = 0u;
    DP16(r, 0x0Cu) = 0u;
    DP16(r, 0x10u) = 0u;
    r->x = 0x001Fu;
    soe_nz16(r, r->x);
at_C9D8:
    SOE_AT_LOOP(0xC9D8, r);
    r->p |= SOE_M;
at_C9DA:
    SOE_AT_LOOP(0xC9DA, r);
    DP8(r, 0x10u)--;
    if ((int8_t)DP8(r, 0x10u) >= 0) {
        goto at_C9E8;
    }
    SOE_AT(0xC9DE);
    DP8(r, 0x10u) = 7u;
    DP8(r, 0x0Eu) = ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    soe_set_a8(r, ABSI8(r, DIRECT_PAGE_BLOCK_ADDR, r->y));
    r->y++;
at_C9E8:
    SOE_AT(0xC9E8);
    soe_carry(r, (DP8(r, 0x0Eu) & 0x80u) != 0);
    DP8(r, 0x0Eu) = (uint8_t)(DP8(r, 0x0Eu) << 1);
    if (r->p & SOE_C) {
        goto at_CA1A;
    }
    SOE_AT(0xC9EC);
    r->p &= (uint8_t)~SOE_M;
    r->a = ABSI16(r, DIRECT_PAGE_BLOCK_ADDR, r->y);
    DP16(r, 0x08u) = r->a;
    soe_io_write16(VMDATAL, r->a);
    r->p |= SOE_M;
    DP8(r, 0x04u)--;
    r->y += 2u;
    soe_nz8(r, DP8(r, 0x04u));
    if ((int8_t)DP8(r, 0x04u) >= 0) {
        goto at_C9DA;
    }
    SOE_AT(0xC9FF);
    r->p &= (uint8_t)~SOE_M;
    r->a = DP16(r, 0x2Eu);
    if ((r->a & 0x0100u) != 0) {
        goto at_CA18;
    }
    SOE_AT(0xCA08);
    r->a |= 0x0100u;
    soe_io_write16(VMADDL, r->a);
    DP16(r, 0x2Eu) = r->a;
    DP16(r, 0x04u) = 0x001Fu;
    r->x = 0x001Fu;
    soe_nz16(r, r->x);
    goto at_C9D8;
at_CA18:
    SOE_AT(0xCA18);
    r->db = caller_db;
    soe_nz8(r, caller_db);
    return;
at_CA1A:
    SOE_AT(0xCA1A);
    if (DP8(r, 0x0Cu) != 0) {
        goto at_CA36;
    }
    SOE_AT(0xCA1E);
    DP8(r, 0x0Cu)++;
    soe_set_a8(r, ABS8(r, DP16(r, 0x06u)));
    DP8(r, 0x06u)++;
    if (DP8(r, 0x06u) != 0) {
        goto at_CA28;
    }
    SOE_AT(0xCA26);
    DP8(r, 0x07u)++;
at_CA28:
    SOE_AT(0xCA28);
    DP8(r, 0x0Au) = SOE_A8(r);
    kept = ((SOE_A8(r) >> 2) & 1u) != 0;
    soe_set_a8(r, SOE_A8(r) >> 3);
    r->p &= (uint8_t)~SOE_M;
    r->a &= 0x001Eu;
    r->x = r->a;
    SOE_LOAD(0xCA32, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, kept);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xCC40u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_CA36:
    SOE_AT(0xCA36);
    DP8(r, 0x0Cu) = 0u;
    soe_set_a8(r, DP8(r, 0x0Au));
    before = SOE_A8(r);
    soe_set_a8(r, (uint8_t)(before << 1));
    r->p &= (uint8_t)~SOE_M;
    r->a &= 0x001Eu;
    r->x = r->a;
    SOE_LOAD(0xCA40, r->x);
    soe_nz16(r, r->x);
    soe_carry(r, (before & 0x80u) != 0);
    soe_call_rtl(0x8C0000u | LONG16(0x8C0000u | (0xCC40u + r->x)), r);   /* a jump: the handler returns for this routine */
    return;
at_C8B0:
    SOE_AT(0xC8B0);
    r->db = 0x8Cu;
    DP8(r, 0x0Au) = 0u;
    DP8(r, 0x0Bu) = 0u;
    if ((SOE_A8(r) & 0x40u) != 0) {
        goto at_C8C0;
    }
    SOE_AT(0xC8BA);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + 1u));
    DP8(r, 0x02u) = 0u;
    r->x = r->a;
    goto at_C915;
at_C8C0:
    SOE_AT(0xC8C0);
    DP8(r, 0x04u) = SOE_A8(r) & 0x3Fu;
    DP8(r, 0x0Au)++;
    soe_set_a8(r, LONG8(SOE_DPPTR(r, 0x12u) + 1u));
    r->y = 1u;
    if ((SOE_A8(r) & 0x80u) == 0) {
        goto at_C8EF;
    }
    SOE_AT(0xC8CF);
    soe_set_a8(r, SOE_A8(r) & 0x3Fu);
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x02u) = r->a;
    r->y++;
    r->a = DP16(r, 0x02u);
    r->x = LONG16(SOE_DPPTR(r, 0x12u) + r->y);
    soe_nz16(r, r->a);
    soe_call_rts(0x8CCC62u, r);   /* map_tile_decompression_jump_table_entry */
    DP16(r, 0x12u) += 3u;
    r->a = r->d;
    r->p |= SOE_M;
    DP8(r, 0x0Au)++;
    DP8(r, 0x0Au)++;
    goto at_C90E;
at_C8EF:
    SOE_AT(0xC8EF);
    DP8(r, 0x02u) = SOE_A8(r);
    soe_io_write8(0x4315u, (uint8_t)(SOE_A8(r) << 1));
    soe_io_write8(0x4316u, 0u);
    soe_io_write16(0x4312u, 0xCC60u);
    soe_io_write8(0x4314u, 0x8Cu);
    soe_io_write16(0x4310u, 0x1809u);
    soe_io_write8(MDMAEN, 2u);
at_C90E:
    SOE_AT(0xC90E);
    soe_set_a8(r, (uint8_t)(DP8(r, 0x04u) + 1u));
    r->x = r->a;
    soe_set_a8(r, (uint8_t)(SOE_A8(r) + DP8(r, 0x02u)));
at_C915:
    SOE_AT(0xC915);
    if ((int8_t)(SOE_A8(r) - 0x21u) < 0) {
        goto at_C954;
    }
    SOE_AT(0xC919);
    DP8(r, 0x06u) = SOE_A8(r);
    soe_set_a8(r, (uint8_t)(0x20u - DP8(r, 0x02u)));
    if (SOE_A8(r) == 0) {
        goto at_C944;
    }
    SOE_AT(0xC922);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
    soe_io_write8(0x4315u, SOE_A8(r));
    soe_io_write8(0x4316u, 0u);
    DP8(r, 0x0Au) = (uint8_t)(SOE_A8(r) + DP8(r, 0x0Au));
    soe_io_write16(0x4312u, (uint16_t)(DP16(r, 0x12u) + 1u));
    soe_io_write8(0x4314u, DP8(r, 0x14u));
    soe_io_write16(0x4310u, 0x1801u);
    soe_io_write8(MDMAEN, 2u);
at_C944:
    SOE_AT(0xC944);
    DP8(r, 0x2Fu)++;
    soe_io_write16(VMADDL, DP16(r, 0x2Eu));
    soe_set_a8(r, DP8(r, 0x06u));
    DP8(r, 0x02u) = SOE_A8(r);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) - 0x20u));
    goto at_C957;
at_C954:
    SOE_AT(0xC954);
    DP8(r, 0x02u) = SOE_A8(r);
    soe_set_a8(r, (uint8_t)r->x);
at_C957:
    SOE_AT(0xC957);
    soe_set_a8(r, (uint8_t)(SOE_A8(r) << 1));
    soe_io_write8(0x4315u, SOE_A8(r));
    soe_io_write8(0x4316u, 0u);
    r->y = r->a;
    soe_set_a8(r, DP8(r, 0x0Au));
    r->p &= (uint8_t)~SOE_M;
    r->a = (uint16_t)((r->a & 0x00FFu) + DP16(r, 0x12u) + 1u);
    soe_io_write16(0x4312u, r->a);
    r->p |= SOE_M;
    DP8(r, 0x0Au) = (uint8_t)(((uint8_t)r->y) + DP8(r, 0x0Au));
    soe_io_write8(0x4314u, DP8(r, 0x14u));
    soe_io_write16(0x4310u, 0x1801u);
    soe_io_write8(MDMAEN, 2u);
    soe_carry(r, true);
    soe_set_a8(r, soe_sbc8(r, 0x40u, DP8(r, 0x02u)));
    r->x = 0x1801u;
    if (!(r->p & SOE_Z)) {
        goto at_C98F;
    }
    SOE_AT(0xC98B);
    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    soe_nz8(r, caller_db);
    return;
at_C98F:
    SOE_AT(0xC98F);
    r->p &= (uint8_t)~SOE_M;
    DP16(r, 0x02u) = r->a;
    r->y = (uint16_t)(DP16(r, 0x0Au) - 1u);
    r->a = DP16(r, 0x02u) & 0x00FFu;
    r->x = LONG16(SOE_DPPTR(r, 0x12u) + r->y);
    if ((int16_t)(r->a - 0x0021u) < 0) {
        goto at_C9B9;
    }
    SOE_AT(0xC9A3);
    soe_carry(r, true);
    r->a = soe_sbc16(r, r->a, 0x0020u);
    soe_call_rts(0x8CCC62u, r);   /* map_tile_decompression_jump_table_entry */
    goto at_C9AA;
at_C9B9:
    SOE_AT(0xC9B9);
    soe_cmp16(r, r->a, 0x0020u);
    if (r->a == 0x0020u) {
        goto at_C9AA;
    }
    SOE_AT(0xC9BE);
    goto at_C9B4;
at_C9AA:
    SOE_AT(0xC9AA);
    DP16(r, 0x2Fu)++;
    soe_io_write16(VMADDL, DP16(r, 0x2Eu));
    r->a = 0x0020u;
    soe_nz16(r, r->a);
at_C9B4:
    SOE_AT(0xC9B4);
    soe_call_rts(0x8CCC62u, r);   /* map_tile_decompression_jump_table_entry */
    r->db = caller_db;
    soe_nz8(r, caller_db);
}
