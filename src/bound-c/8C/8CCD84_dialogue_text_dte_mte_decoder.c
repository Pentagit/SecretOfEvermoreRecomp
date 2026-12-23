/*
 * $8C:CD84 dialogue_text_dte_mte_decoder (knowledge/routines/dialogue_text_dte_mte_decoder.md), RTL, 16-bit A, X, Y; its
 * pieces $CDC6 (dialogue_dte_digraph_expand), $CDDE (dialogue_mte_word_expand) and $CE09 (dialogue_extended_phrase_expand).
 *
 * Unpacks one text: from the 24-bit pointer DP $22 to $7F:Y, a 0 at its end (Y is left on it). A code byte is
 *   00cccccc  one character, from the table at $91:F3AE (the entry that holds 0 ends the text);
 *   01nnnnnn  n bytes as they are, to the end of the text when the last one is 0;
 *   10pppppp  two characters, from the pairs at $91:F32E (a 0 as the second one ends the text);
 *   11wwwwww  a word: a 0-terminated string of $91:F66C..., its offset in the table at $91:F3EC;
 *   11000000  a phrase: the next byte picks its offset in the table at $91:F46C, from $91:F7D5 on.
 * DP $26..$28 = the word being copied. The routine runs with an 8-bit accumulator whose high byte is D's (TDC), 0 in
 * this game, and that A becomes the 16-bit index X.
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   dialogue_text_dte_mte_decoder ($8CCD84) [RTL]
 * - Test Method:      G1 differential testing (trampoline + 4th MB bridge in snes9x / cpu65816)
 * - Initial ROM ASM:  86 instructions (166 bytes)
 * - Compiled C ASM:   618 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   7.2x instructions vs ROM
 * - ASM Closeness:    100% state parity per call (A, X, Y, S, D, DB, P, WRAM, I/O order match ROM)
 * - Rating Hash:      641cd11a1d21468f
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"

#define DP_TEXT       0x22          /* 24-bit, moves on byte by byte (its bank never does) */
#define DP_WORD       0x26          /* 24-bit */
#define DP_WORD_BANK  0x28

#define TEXT_BANK     0x7F
#define DICTIONARY    0x91
#define PAIRS         0x91F32Eu     /* 2 characters each */
#define CHARACTERS    0x91F3AEu
#define WORD_OFFSETS  0x91F3ECu
#define PHRASE_OFFSETS 0x91F46Cu
#define WORDS         0xF66Cu       /* the strings' base in the dictionary's bank */
#define PHRASES       0xF7D5u

#define CODE_GROUP    0x80
#define CODE_SECOND   0x40

/** INY; STA $0000,y: the next byte of the unpacked text. */
static void put(soe_regs r, uint8_t c)
{
    r->y++;
    ABSI8(r, 0x0000, r->y) = c;
}

/** The word loop $CE02: copies the 0-terminated string at DP $26. */
static void put_word(soe_regs r)
{
    uint32_t at;

    for (;;) {
        SOE_AT(0xCE02);
        at = SOE_DPPTR(r, DP_WORD);
        soe_set_a8(r, LONG8(at));
        if (SOE_A8(r) == 0) return;
        SOE_AT(0xCDF8);
        put(r, SOE_A8(r));
        DP8(r, DP_WORD)++;
        if (DP8(r, DP_WORD) == 0) { SOE_AT(0xCE00); DP8(r, DP_WORD + 1)++; }
    }
}

/** LDA table,x; CLC; ADC #base; STA $26; TDC: points DP $26 at a word or phrase; A = D again. */
static void find_word(soe_regs r, uint32_t offsets, uint16_t base)
{
    uint16_t offset = ROM16(offsets + r->x);

    soe_carry(r, false);
    DP16(r, DP_WORD) = soe_adc16(r, offset, base);
    r->a = r->d;
}

SOE_BIND(dialogue_text_dte_mte_decoder, 0x8CCD84, RTL)
{
    uint8_t caller_db = r->db, code;
    uint32_t at;

    SOE_AT(0xCD84);
    r->db = TEXT_BANK;                                      /* PHB; PEA $7F7F; PLB; PLB */
    r->y--;
    r->a = r->d;                                            /* TDC */
    soe_nz16(r, r->a);
    r->p |= SOE_M;

    for (;;) {
        SOE_AT_LOOP(0xCD96, r);
        at = SOE_DPPTR(r, DP_TEXT);
        code = LONG8(at);
        soe_carry(r, (code & CODE_GROUP) != 0);             /* ASL A */

        if (!(code & CODE_GROUP) && !(code & CODE_SECOND)) {
            SOE_AT(0xCD9D);                                 /* one character */
            soe_carry(r, false);                            /* LSR A of an even value */
            soe_set_a8(r, code);
            r->x = r->a;
            soe_set_a8(r, ROM8(CHARACTERS + r->x));
            put(r, SOE_A8(r));
            if (SOE_A8(r) == 0) { SOE_AT(0xCDA9); break; }
        } else if (!(code & CODE_GROUP)) {
            SOE_AT(0xCDAD);                                 /* a run of plain bytes */
            soe_set_a8(r, code & 0x3F);
            r->x = r->a;
            do {
                SOE_AT(0xCDB1);
                DP8(r, DP_TEXT)++;
                if (DP8(r, DP_TEXT) == 0) { SOE_AT(0xCDB5); DP8(r, DP_TEXT + 1)++; }
                else SOE_AT(0xCDB7);
                at = SOE_DPPTR(r, DP_TEXT);
                soe_set_a8(r, LONG8(at));
                put(r, SOE_A8(r));
                r->x--;
            } while (r->x != 0);
            SOE_AT(0xCDC0);
            soe_carry(r, true);                             /* CMP #$00 */
            if (SOE_A8(r) == 0) { SOE_AT(0xCDC4); break; }
        } else if (!(code & CODE_SECOND)) {
            SOE_AT(0xCDC6);                                 /* a pair */
            SOE_AT(0xCDC9);
            soe_set_a8(r, (uint8_t)(code << 1));
            r->x = r->a;
            soe_set_a8(r, ROM8(PAIRS + r->x));
            put(r, SOE_A8(r));
            soe_set_a8(r, ROM8(PAIRS + 1u + r->x));
            put(r, SOE_A8(r));
            if (SOE_A8(r) == 0) { SOE_AT(0xCDA9); break; }
        } else {
            SOE_AT(0xCDC6);
            SOE_AT(0xCDDE);
            soe_set_a8(r, (uint8_t)(code << 1) & 0x7E);
            if (SOE_A8(r) != 0) {
                SOE_AT(0xCDE2);                             /* a word */
                r->x = r->a;
                DP8(r, DP_WORD_BANK) = DICTIONARY;
                find_word(r, WORD_OFFSETS, WORDS);
            } else {
                SOE_AT(0xCE09);                             /* a phrase */
                DP8(r, DP_TEXT)++;
                if (DP8(r, DP_TEXT) == 0) { SOE_AT(0xCE0D); DP8(r, DP_TEXT + 1)++; }
                else SOE_AT(0xCE0F);
                RAM8(DP_WORD_BANK) = DICTIONARY;            /* STA $000028: a long store, not through D */
                at = SOE_DPPTR(r, DP_TEXT);
                soe_set_a8(r, LONG8(at));
                r->x = (uint16_t)(r->a << 1);
                find_word(r, PHRASE_OFFSETS, PHRASES);
            }
            put_word(r);
        }

        SOE_AT(0xCD90);                                     /* the next code */
        DP8(r, DP_TEXT)++;
        soe_nz8(r, DP8(r, DP_TEXT));
        if (DP8(r, DP_TEXT) == 0) {
            SOE_AT(0xCD94);
            DP8(r, DP_TEXT + 1)++;
            soe_nz8(r, DP8(r, DP_TEXT + 1));
        }
    }

    r->p &= (uint8_t)~SOE_M;
    r->db = caller_db;
    soe_nz8(r, caller_db);                                  /* PLB */
}
