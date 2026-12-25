/*
 * $80:86B2 vram_dma_upload_tile_block_with_vmain, RTL, 16-bit A, 16-bit X and Y.
 * VMAIN-Configured VRAM DMA Block Uploader.
 *
 * Streams memory blocks to SNES PPU VRAM with custom VMAIN increment mode: - Configures PPU Video Port Control Register
 * `VMAIN` (`$2115`) from register `Y`. - Sets destination word address `$2116` (`VMADD`) from DP `$2E`. - Increments and
 * decrements VRAM lock flag `$7E:0F3A`. - Fires DMA Channel 1 (`$420B = 0x02`) in 2-register mode (`0x1801` to
 * `$2118`/`$2119`). Full clean C decompilation: `docs/disassembly/engine-core/hardware-utilities.md`.
 *
 * Drafted from the asm by tools/c-to-rom/draft.mts; the description is the knowledge entry's (confirmed).
 */
#include "soe.h"
#include "soe_ram.h"

#define MDMAEN      0x420Bu
#define VMADDL      0x2116u
#define VMAIN       0x2115u

SOE_BIND(vram_dma_upload_tile_block_with_vmain, 0x8086B2, RTL)
{
    uint16_t saved_x;

    SOE_AT(0x86B2);
    if ((int8_t)ABS8(r, JOYPAD1_TRIGGERED_ADDR) >= 0) {
        SOE_AT(0x86E3);
        saved_x = r->x;
        SOE_PUSH(0x86E3, saved_x);
        r->x = ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR);
        ABSI8(r, VRAM_DMA_QUEUE_ADDR, r->x) = (uint8_t)r->y;
        ABSI8(r, VRAM_DMA_QUEUE_ADDR + 3u, r->x) = DP8(r, 0x28u);
        soe_set_a8(r, DP8(r, 0x28u));
        ABSI16(r, VRAM_DMA_QUEUE_ADDR + 1u, r->x) = DP16(r, 0x26u);
        ABSI16(r, VRAM_DMA_QUEUE_ADDR + 4u, r->x) = DP16(r, 0x2Eu);
        ABSI16(r, VRAM_DMA_QUEUE_ADDR + 6u, r->x) = saved_x;
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 8u);
        r->a &= 0x01FFu;
        ABS16(r, VRAM_DMA_QUEUE_CURSOR_ADDR) = r->a;
        soe_nz16(r, r->a);
        return;
    }
    SOE_AT(0x86B9);
    ABS8(r, VRAM_DMA_LOCK_ADDR)++;
    soe_db_write8(r, VMAIN, (uint8_t)r->y);
    soe_db_write16(r, 0x4315u, r->x);
    soe_db_write16(r, VMADDL, DP16(r, 0x2Eu));
    soe_db_write16(r, 0x4312u, DP16(r, 0x26u));
    soe_db_write8(r, 0x4314u, DP8(r, 0x28u));
    soe_db_write16(r, 0x4310u, 0x1801u);
    soe_db_write8(r, MDMAEN, 2u);
    ABS8(r, VRAM_DMA_LOCK_ADDR)--;
    soe_set_a8(r, 2u);
    r->x = 0x1801u;
    soe_nz8(r, ABS8(r, VRAM_DMA_LOCK_ADDR));
}
