/*
 * $8C:98C9 method_0x03_lzss_window, RTL, 16-bit A, X, Y: the LZSS decompressor, method 3 of the dispatcher $8C:988D, with all
 * its pieces up to $9B63 (lz_reference, lz_copy_loop and the 24 bit-offset handlers $9A76-$9B63).
 *
 * The packed data is a stream of bits, most significant first, behind a 3-byte header. Each token starts with one bit:
 *   1 cccccccc                 a byte;
 *   0 oooooooo oooo llll       a copy of l + 2 bytes from the window, at its place o - 1; o = 0 ends the data.
 * The window is the last 4,096 bytes written, a ring at $7F:A000..$AFFF: every output byte goes to the output and to the
 * window. A copy's source wraps too, but the ROM only checks for that when o is $FEE or more (17 bytes may cross the end).
 *
 * The reader keeps the byte offset in Y and the bit offset in DP $0A (0..8; 8 is "the next byte, bit 0", which the next
 * read settles). For each of the eight offsets there is a handler that shifts two source bytes until the wanted eight
 * bits are A's high byte: left up to four times, or right through the swapped word, whichever is shorter. There is one
 * set for a plain byte and two for the halves of a reference. A's low byte is leftovers.
 *   - In: DP $36 = the packed data (24-bit), DP $3A = the output (24-bit, only its low word is used: DB is $7F).
 *   - DP $2A = the data behind the header, $02 = output, $08 = window position, $0C = window end, $0E = the token's bit
 *     mask, $12 = the reference's high byte.
 *   - The end is a trick: the routine drops Y's push and returns to $98E8 (PLB; RTL) by an RTS of its own making.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   method_0x03_lzss_window ($8C98C9) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  183 instructions (325 bytes)
 * - Compiled C ASM:   783 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   4.3x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      572f222f5d96cc77
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_OUTPUT       0x02
#define DP_WINDOW       0x08
#define DP_BIT          0x0A
#define DP_WINDOW_END   0x0C
#define DP_BIT_MASK     0x0E
#define DP_REFERENCE    0x12        /* its high byte, in place */
#define DP_DATA         0x2A
#define DP_PACKED       0x36
#define DP_DESTINATION  0x3A

#define HEADER_BYTES    3u
#define OUTPUT_BANK     0x7F
#define WINDOW          0xA000u
#define WINDOW_BYTES    0x1000u
#define BIT_MASKS       0x8C9A46u   /* $8000 >> bit offset, words */
#define MAY_CROSS_END   0xFEE0u     /* references from here on check the source for the window's end */
#define SHORTEST_COPY   2u
#define END_OF_DATA_RTS 0x98E7u     /* the RTS goes to the byte behind it */

/** The two source bytes at Y, the first one as the high byte (LDA [$2A],y; XBA). */
static uint16_t two_bytes(soe_regs r)
{
    uint32_t at = SOE_DPPTR(r, DP_DATA) + r->y;
    uint16_t word = LONG16(at);

    return (uint16_t)(word << 8 | word >> 8);
}

/**
 * @brief What a bit-offset handler does: brings the eight bits behind the first `skip` ones into A's high byte.
 * @param skip 1..8.
 * @return A, with C as the last shift leaves it. The low byte matters only to X at the end of the data.
 */
static uint16_t eight_bits(soe_regs r, uint16_t skip)
{
    uint16_t word = two_bytes(r);

    if (skip == 8) return (uint16_t)(word << 8 | word >> 8);            /* the second byte as it was loaded */
    if (skip <= 4) {
        for (; skip != 0; skip--) {
            soe_carry(r, (word & 0x8000) != 0);
            word = (uint16_t)(word << 1);
        }
        return word;
    }
    for (; skip != 8; skip++) word = soe_ror16(r, word);
    return (uint16_t)(word << 8 | word >> 8);
}

/** The eight bits of a plain byte ($9B12's handlers). */
static uint16_t literal_bits(soe_regs r, uint16_t bit)
{
    switch (bit) {
    case 0: SOE_AT(0x9B22); break;
    case 1: SOE_AT(0x9B29); break;
    case 2: SOE_AT(0x9B31); break;
    case 3: SOE_AT(0x9B3A); break;
    case 4: SOE_AT(0x9B44); break;
    case 5: SOE_AT(0x9B4E); break;
    case 6: SOE_AT(0x9B57); break;
    default: SOE_AT(0x9B5F); break;
    }
    return eight_bits(r, (uint16_t)(bit + 1u));
}

/** The first eight bits of a reference ($9A66's handlers); bit 7 has code of its own. */
static uint16_t reference_high_bits(soe_regs r, uint16_t bit)
{
    switch (bit) {
    case 0: SOE_AT(0x9A76); break;
    case 1: SOE_AT(0x9A7D); break;
    case 2: SOE_AT(0x9A85); break;
    case 3: SOE_AT(0x9A8E); break;
    case 4: SOE_AT(0x9A98); break;
    case 5: SOE_AT(0x9AA2); break;
    default: SOE_AT(0x9AAB); break;
    }
    return eight_bits(r, (uint16_t)(bit + 1u));
}

/** The other eight ($9AB8's handlers). */
static uint16_t reference_low_bits(soe_regs r, uint16_t bit)
{
    switch (bit) {
    case 1: SOE_AT(0x9AD0); break;
    case 2: SOE_AT(0x9AD7); break;
    case 3: SOE_AT(0x9ADF); break;
    case 4: SOE_AT(0x9AE8); break;
    case 5: SOE_AT(0x9AF2); break;
    case 6: SOE_AT(0x9AFC); break;
    default: SOE_AT(0x9B05); break;
    }
    return eight_bits(r, bit);
}

/**
 * @brief One output byte: to the output and into the window; A = the window's position behind it.
 * @return true when the window has come round to its start (the callers mark their own copies of this code).
 */
static bool put(soe_regs r, uint8_t byte)
{
    uint16_t window;

    ABS8(r, DP16(r, DP_OUTPUT)) = byte;
    ABS8(r, DP16(r, DP_WINDOW)) = byte;
    DP16(r, DP_OUTPUT)++;
    DP16(r, DP_WINDOW)++;
    window = DP16(r, DP_WINDOW);
    r->a = window;
    soe_cmp16(r, window, DP16(r, DP_WINDOW_END));
    if (!(r->p & SOE_Z)) return false;
    r->a = WINDOW;
    soe_nz16(r, WINDOW);
    DP16(r, DP_WINDOW) = WINDOW;
    return true;
}

/* It sets DB = $7F itself before the first DB-relative access; the loop's JMPs keep the manifest from seeing that. */
SOE_DB_GATE(method_0x03_lzss_window) { (void)r; return true; }

SOE_BIND(method_0x03_lzss_window, 0x8C98C9, RTL)
{
    uint8_t caller_db = r->db;
    uint16_t bit, mask, bits, reference, next_byte;
    uint8_t shifts;

    SOE_AT(0x98C9);
    DP16(r, DP_DATA) = (uint16_t)(DP16(r, DP_PACKED) + HEADER_BYTES);
    DP16(r, DP_DATA + 2) = DP16(r, DP_PACKED + 2);
    DP16(r, DP_OUTPUT) = DP16(r, DP_DESTINATION);
    DP16(r, DP_OUTPUT + 2) = DP16(r, DP_DESTINATION + 2);
    r->db = OUTPUT_BANK;                                    /* PHB; PEA $7F7F; PLB; PLB */
    DP16(r, DP_WINDOW) = WINDOW;
    soe_carry(r, false);
    r->a = soe_adc16(r, WINDOW, WINDOW_BYTES);
    DP16(r, DP_WINDOW_END) = r->a;
    DP16(r, DP_BIT) = 0;
    r->y = 0;
    soe_nz16(r, 0);

    for (;;) {
        SOE_AT_LOOP(0x98FD, r);
        bit = DP16(r, DP_BIT);
        mask = ROM16(BIT_MASKS + (uint16_t)(bit << 1));
        DP16(r, DP_BIT_MASK) = mask;
        r->p = (uint8_t)((r->p & ~SOE_V) | (mask & 0x4000 ? SOE_V : 0));            /* BIT $0E */

        if (two_bytes(r) & mask) {
            SOE_AT(0x9910);
            if (bit >= 8) {
                SOE_AT(0x9917);
                bit &= 7;
                DP16(r, DP_BIT) = bit;
                r->y++;
            } else {
                SOE_AT(0x991D);
            }
            r->x = (uint16_t)(bit << 1);
            soe_carry(r, false);
            bits = literal_bits(r, bit);
            DP16(r, DP_BIT)++;
            r->y++;
            if (put(r, (uint8_t)(bits >> 8))) SOE_AT(0x9938); else SOE_AT(0x993D);
            continue;
        }

        SOE_AT(0x9940);
        if (bit == 7) {
            SOE_AT(0x9981);                                 /* both halves are whole bytes, shifted up bit by bit */
            bits = two_bytes(r);
            DP16(r, DP_REFERENCE) = (uint16_t)(bits << 8);
            DP16(r, DP_BIT)++;
            r->y++;
            SOE_AT(0x99A3);
            bits = two_bytes(r);
            r->x = DP16(r, DP_BIT);                         /* 8 here, so all eight shifts run */
            for (shifts = 0; shifts < 8; shifts++) {
                r->x--;
                if (r->x & 0x8000) { SOE_AT(0x996E); break; }
                soe_carry(r, (bits & 0x8000) != 0);
                bits = (uint16_t)(bits << 1);
            }
            if (shifts == 8) r->y++;
        } else {
            if (bit > 7) {
                SOE_AT(0x9949);
                bit &= 7;
                DP16(r, DP_BIT) = bit;
                r->y++;
            } else {
                SOE_AT(0x994F);
            }
            soe_carry(r, false);
            DP16(r, DP_REFERENCE) = reference_high_bits(r, bit) & 0xFF00;
            bit++;
            DP16(r, DP_BIT) = bit;
            r->y++;
            SOE_AT(0x9969);
            soe_carry(r, false);
            bits = reference_low_bits(r, bit);
        }
        r->x = bits;
        DP16(r, DP_BIT) &= 7;
        r->y++;
        reference = (uint16_t)(bits >> 8) | DP16(r, DP_REFERENCE);

        next_byte = r->y;                                   /* PHY */
        r->y = reference;
        soe_carry(r, (reference & 0x0008) != 0);            /* the fourth LSR */
        if (reference < MAY_CROSS_END) {
            if (reference >> 4 == 0) { SOE_AT(0x9A04); break; }
            r->x = (uint16_t)((reference >> 4) + (WINDOW - 1u));
            r->y = (uint16_t)((reference & 0x000F) + SHORTEST_COPY);
            do {
                SOE_AT(0x99E3);
                if (put(r, ABSI8(r, 0x0000, r->x))) SOE_AT(0x99F8); else SOE_AT(0x99FD);
                r->x++;
                r->y--;
            } while (r->y != 0);
        } else {
            SOE_AT(0x9A0A);
            r->x = (uint16_t)((reference >> 4) + (WINDOW - 1u));
            r->y = (uint16_t)((reference & 0x000F) + SHORTEST_COPY);
            do {
                SOE_AT(0x9A1D);
                if (put(r, ABSI8(r, 0x0000, r->x))) SOE_AT(0x9A32); else SOE_AT(0x9A37);
                r->x++;
                soe_cmp16(r, r->x, DP16(r, DP_WINDOW_END));
                if (r->p & SOE_Z) { SOE_AT(0x9A3C); r->x = WINDOW; }
                else SOE_AT(0x9A3F);
                r->y--;
            } while (r->y != 0);
        }
        r->p &= (uint8_t)~SOE_V;                            /* ADC #$9FFF, ADC #$0002 */
        r->y = next_byte;                                   /* PLY */
        soe_nz16(r, next_byte);
    }

    r->a = END_OF_DATA_RTS;                                 /* PLA; LDA #$98E7; PHA; RTS */
    SOE_AT(0x98E8);
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
