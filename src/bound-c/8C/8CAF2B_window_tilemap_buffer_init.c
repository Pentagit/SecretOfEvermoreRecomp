/*
 * $8C:AF2B window_tilemap_buffer_init
 * (src/games/evermore/localizations/knowledge/routines/window_tilemap_buffer_init.md), RTL.
 *
 * Window tilemap buffer initializer and font DMA staging:
 * - Computes total rows product +$1C,y * +$1E,y via hardware multiplication $4202/$4216.
 * - Streams font glyph tiles via DMA channel 1 to WRAM $7F:C800 shadow buffer.
 * - Enqueues VRAM DMA uploads in chunks of $0800 bytes via $80:8650 and $80:858C.
 * - Copies +$0A,y to +$00,y and +$0C,y to +$02,y.
 *
 * G1-UNTESTABLE: it waits for the NMI ($80:858C) between chunks, which the G1 harness never raises
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   window_tilemap_buffer_init ($8CAF2B) [RTL]
 * - Test Method:      none: G1 cannot run it (it waits for the NMI ($80:858C) between chunks, which the G1 harness never raises)
 * - Initial ROM ASM:  72 instructions (165 bytes)
 * - Compiled C ASM:   694 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   9.6x instructions vs ROM
 * - ASM Closeness:    unverified (prove it in a replay)
 * - Rating Hash:      d22097813d085781
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

SOE_BIND(window_tilemap_buffer_init, 0x8CAF2B, RTL)
{
    SOE_AT(0xAF2B);
    /* Glyph rows = width * height: the byte-swapped +$1C ORed with +$1E (XBA; ORA) gives the two factors. */
    uint16_t w = ABS16(r, (uint16_t)(0x001Cu + r->y));
    uint16_t factors = (uint16_t)(((uint16_t)(w << 8) | (uint16_t)(w >> 8)) | ABS16(r, (uint16_t)(0x001Eu + r->y)));
    soe_io_write16(0x4202u, factors);                       /* then BRA; NOP: the multiplier's wait */
    uint16_t count = soe_io_read16(0x4216u);
    DP16(r, 0x32u) = count;
    uint16_t a = count;
    for (int i = 0; i < 4; i++) {                            /* ASL A x4: 16 bytes a glyph row */
        soe_carry(r, (a & 0x8000u) != 0u);
        a = (uint16_t)(a << 1);
    }
    soe_nz16(r, a);
    r->a = a;
    DP16(r, 0x06u) = a;
    DP16(r, 0x02u) = 0x0000u;

    /* One DMA of 16 bytes a row from $C4 to the $7F shadow; a count of 0 runs 65536 rows (DEC; BNE).
     * The recomp may hand the loop to the ROM at its head when the frame has no time left. */
    do {
        SOE_AT_LOOP(0xAF45, r);
        r->p &= (uint8_t)~SOE_C;                            /* CLC */
        uint16_t dest = soe_adc16(r, ABS16(r, (uint16_t)(0x0018u + r->y)), DP16(r, 0x02u));
        r->a = dest;
        soe_io_write16(0x2181u, dest);
        SOE_AT(0xAF4E);
        r->p |= SOE_M;                                       /* SEP #$20 */
        soe_set_a8(r, 0x7Fu);
        DP8(r, 0x28u) = 0x7Fu;
        soe_io_write8(0x2183u, 0x7Fu);
        soe_io_write8(0x4311u, 0x80u);
        r->x = ABS16(r, (uint16_t)(0x0026u + r->y));
        soe_io_write16(0x4312u, r->x);
        soe_io_write8(0x4314u, 0xC4u);
        r->x = 0x0010u;
        soe_io_write16(0x4315u, r->x);
        soe_io_write8(0x4310u, 0x00u);
        soe_set_a8(r, 0x02u);
        soe_nz8(r, 0x02u);
        soe_io_write8(0x420Bu, 0x02u);
        SOE_AT(0xAF77);
        r->p &= (uint8_t)~SOE_M;                             /* REP #$20 */
        r->p &= (uint8_t)~SOE_C;                             /* CLC */
        DP16(r, 0x02u) = soe_adc16(r, DP16(r, 0x02u), 0x0010u);
        /* No CLC here: the carry out of $02 + $10 goes into $04. */
        r->a = soe_adc16(r, DP16(r, 0x04u), 0x0008u);
        DP16(r, 0x04u) = r->a;
        SOE_AT(0xAF88);
        uint16_t left = (uint16_t)(DP16(r, 0x32u) - 1u);   /* DEC $32 */
        DP16(r, 0x32u) = left;
        soe_nz16(r, left);
    } while (!(r->p & SOE_Z));
    SOE_AT(0xAF8C);                                          /* past BNE $AF45 */

    DP16(r, 0x26u) = ABS16(r, (uint16_t)(0x0018u + r->y));
    r->a = ABS16(r, (uint16_t)(0x001Au + r->y));
    DP16(r, 0x2Eu) = r->a;

    /* Upload the shadow to VRAM 0x800 bytes a frame: queue a chunk, wait for the NMI, step both addresses. */
    for (;;) {
        SOE_AT(0xAF96);
        r->p |= SOE_C;                                       /* SEC */
        r->a = soe_sbc16(r, DP16(r, 0x06u), 0x0800u);
        if (r->p & SOE_N) {
            break;
        }
        SOE_AT(0xAF9E);
        DP16(r, 0x06u) = r->a;
        r->x = 0x0800u;
        soe_nz16(r, r->x);
        soe_call_rtl(0x808650, r);
        SOE_AT(0xAFA7);
        soe_call_rtl(0x80858C, r);
        SOE_AT(0xAFAB);
        r->p &= (uint8_t)~SOE_C;                             /* CLC */
        DP16(r, 0x26u) = soe_adc16(r, 0x0800u, DP16(r, 0x26u));
        soe_carry(r, false);                                 /* LDA #$0800; LSR: bit 0 is clear */
        r->a = soe_adc16(r, 0x0400u, DP16(r, 0x2Eu));
        DP16(r, 0x2Eu) = r->a;
    }
    SOE_AT(0xAFBD);

    r->x = DP16(r, 0x06u);
    soe_nz16(r, r->x);
    soe_call_rtl(0x808650, r);
    SOE_AT(0xAFC3);

    r->a = ABS16(r, (uint16_t)(0x000Au + r->y));
    ABS16(r, (uint16_t)(0x0000u + r->y)) = r->a;
    r->a = ABS16(r, (uint16_t)(0x000Cu + r->y));
    ABS16(r, (uint16_t)(0x0002u + r->y)) = r->a;
    soe_nz16(r, r->a);
}
