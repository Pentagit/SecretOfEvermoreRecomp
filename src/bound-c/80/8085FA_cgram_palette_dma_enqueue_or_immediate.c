/*
 * $80:85FA cgram_palette_dma_enqueue_or_immediate (knowledge/routines/cgram_palette_dma_enqueue_or_immediate.md), RTL, 16-bit X.
 *
 * Transfers or queues a block of palette color data for PPU CGRAM:
 *  - In: DP $26..$28 = 24-bit source pointer, DP $2E = destination CGRAM palette index, X = byte count.
 *  - When the PPU INIDISP shadow ($0106) has bit 7 set (forced blank), executes an immediate DMA channel 1 transfer
 *    to CGDATA ($2122) under the CGRAM lock byte ($0F3C), returning with 16-bit A/X/Y, X = $2200, A low byte = $02,
 *    and N Z from DEC $0F3C.
 *  - When $0106 bit 7 is clear (display active), writes a 7-byte descriptor into the CGRAM DMA queue at $1292,x
 *    (indexed by cursor $128E, wrapping at 224 bytes = 32 slots * 7).
 *    Leaves A = new cursor, X = old cursor, and flags from the cursor advance.
 */

#include "soe.h"
#include "soe_ram.h"

#define CGADD       0x2121u
#define MDMAEN      0x420Bu

/* The body is a draft (tools/c-to-rom/draft.mts --replace): the hand-written one was off where the recordings do not go
 * (the recomp's bind check: registers, flags or clocks). */
SOE_BIND(cgram_palette_dma_enqueue_or_immediate, 0x8085FA, RTL)
{
    SOE_AT(0x85FA);
    if ((int8_t)ABS8(r, JOYPAD1_TRIGGERED_ADDR) >= 0) {
        SOE_AT(0x8627);
        DP16(r, 0x12u) = r->x;
        r->x = ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR);
        ABSI8(r, CGRAM_DMA_QUEUE_ADDR + 2u, r->x) = DP8(r, 0x28u);
        soe_set_a8(r, DP8(r, 0x28u));
        ABSI16(r, CGRAM_DMA_QUEUE_ADDR + 3u, r->x) = DP16(r, 0x2Eu);
        ABSI16(r, CGRAM_DMA_QUEUE_ADDR, r->x) = DP16(r, 0x26u);
        ABSI16(r, CGRAM_DMA_QUEUE_ADDR + 5u, r->x) = DP16(r, 0x12u);
        soe_carry(r, false);
        r->a = soe_adc16(r, r->x, 7u);
        soe_cmp16(r, r->a, 0x00E0u);
        if ((int16_t)(r->a - 0x00E0u) < 0) {
            SOE_AT(0x864C);
            ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR) = r->a;
            return;
        }
        SOE_AT(0x864B);
        r->a = r->d;
        soe_nz16(r, r->a);
        SOE_AT(0x864C);
        ABS16(r, CGRAM_DMA_QUEUE_HEAD_ADDR) = r->a;
        return;
    }
    SOE_AT(0x8601);
    ABS8(r, CGRAM_DMA_LOCK_ADDR)++;
    soe_db_write8(r, CGADD, DP8(r, 0x2Eu));
    soe_db_write16(r, 0x4315u, r->x);
    soe_db_write16(r, 0x4312u, DP16(r, 0x26u));
    soe_db_write8(r, 0x4314u, DP8(r, 0x28u));
    soe_db_write16(r, 0x4310u, 0x2200u);
    soe_db_write8(r, MDMAEN, 2u);
    ABS8(r, CGRAM_DMA_LOCK_ADDR)--;
    soe_set_a8(r, 2u);
    r->x = 0x2200u;
    soe_nz8(r, ABS8(r, CGRAM_DMA_LOCK_ADDR));
}
