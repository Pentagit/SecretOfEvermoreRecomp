/*
 * $80:DD1C vram_high_byte_dma_stream_ch5 and $80:DD47 vram_dma_channel_5_upload_16kb (knowledge entries of those names), RTS,
 * 16-bit A, X, Y.
 *
 * Mode 7 keeps its map in the low bytes of video memory and its tiles in the high ones. These two copy X bytes from the
 * pointer DP $26 to the word address DP $2E, one byte a word, by DMA channel 5: $DD1C the tiles (register $2119, stepping
 * after the high byte), $DD47 the map ($2118, stepping after the low byte).
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   vram_high_byte_dma_stream_ch5 ($80DD1C) [RTS]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  18 instructions (43 bytes)
 * - Compiled C ASM:   12 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   0.7x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      7833aefe207ac5c2
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_SOURCE      0x26         /* 24-bit */
#define DP_VRAM        0x2E

#define REG_VMAIN      0x002115u
#define REG_VMADD      0x002116u
#define REG_MDMAEN     0x00420Bu
#define REG_DMAP5      0x004350u
#define REG_BBAD5      0x004351u
#define REG_A1T5       0x004352u
#define REG_A1B5       0x004354u
#define REG_DAS5       0x004355u

#define VMDATAL        0x18
#define VMDATAH        0x19
#define STEP_AFTER_LOW 0x00
#define STEP_AFTER_HIGH 0x80
#define ONE_BYTE       0x00         /* DMA mode 0: one register, one byte */
#define CHANNEL_5      0x20

static void copy_to_every_word(soe_regs r, uint8_t port, uint8_t step)
{
    soe_io_write16(REG_DAS5, r->x);
    soe_io_write8(REG_BBAD5, port);
    soe_io_write8(REG_DMAP5, ONE_BYTE);
    soe_io_write8(REG_VMAIN, step);
    soe_io_write16(REG_VMADD, DP16(r, DP_VRAM));
    r->x = DP16(r, DP_SOURCE);
    soe_io_write16(REG_A1T5, r->x);
    soe_io_write8(REG_A1B5, DP8(r, DP_SOURCE + 2));
    soe_io_write8(REG_MDMAEN, CHANNEL_5);
    soe_set_a8(r, CHANNEL_5);
    soe_nz8(r, CHANNEL_5);
    r->p &= (uint8_t)~(SOE_M | SOE_X);
}

SOE_BIND(vram_high_byte_dma_stream_ch5, 0x80DD1C, RTS)
{
    SOE_AT(0xDD1C);
    copy_to_every_word(r, VMDATAH, STEP_AFTER_HIGH);
}

SOE_BIND(vram_dma_channel_5_upload_16kb, 0x80DD47, RTS)
{
    SOE_AT(0xDD47);
    copy_to_every_word(r, VMDATAL, STEP_AFTER_LOW);
}
