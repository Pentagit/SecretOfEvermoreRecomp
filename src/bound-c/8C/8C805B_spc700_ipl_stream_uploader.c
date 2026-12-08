/*
 * $8C:805B spc700_ipl_stream_uploader (knowledge/routines/spc700_ipl_bootloader_handshake_block_upload.md), RTS.
 *
 * Uploads a music soundbank package to the SPC700 via the IPL bootloader handshake:
 * - Reads transfer count $0E47 from descriptor [$A0],y.
 * - Spin-waits on $2140 for initial ready signature $BBAA.
 * - Streams each memory block via byte-by-byte handshake on $2140.
 * - Sets final execution entry point $0700 in $2142, clears $2141, signals execution,
 *   waits for echo, sets $9F = 1, restores $0E65.
 *
 * Rewritten from the asm on 2026-12-06 (the older C sent the wrong counter and port widths), and on 2026-12-08 with the
 * asm's A, X, Y and P at each of the five APU waits (SOE_AT_LOOP: the recomp may hand a wait to the ROM there).
 * G1-UNTESTABLE: it waits on the SPC700, which the G1 harness does not emulate
 */

/*
 * Routine Rating & Verification:
 * - Target Routine:   spc700_ipl_stream_uploader ($8C805B) [RTS]
 * - Test Method:      none: G1 cannot run it (it waits on the SPC700, which the G1 harness does not emulate)
 * - Initial ROM ASM:  80 instructions (179 bytes)
 * - Compiled C ASM:   701 instructions [Calypsi 65816 -O1 --speed]
 * - Code Expansion:   8.8x instructions vs ROM
 * - ASM Closeness:    unverified (prove it in a replay)
 * - Rating Hash:      39cdd2bb203cff06
 * - Rating Status:    VALID (unmodified since rating)
 */
#include "soe.h"
#include "soe_ram.h"

void spc700_stream_advance_bank_pointer_short_bind(soe_regs r);
void spc700_stream_advance_bank_pointer_bind(soe_regs r);

#define APU_PORT0 0x2140u
#define APU_PORT1 0x2141u
#define APU_PORT2 0x2142u
#define APU_PORT3 0x2143u
#define IPL_READY 0xBBAAu        /* what the IPL ROM shows on ports 0-1 while it waits */
#define IPL_FIRST_TOKEN 0x00CCu  /* the first block's kick value */
#define SPC_ENTRY 0x0700u        /* where the uploaded driver starts */
#define DESC_SKIP 7u             /* an empty block's descriptor: its length word and five more bytes */

/* [$A0],y with $A0/$A1 zero: bank $A2, offset Y. */
static uint32_t desc_at(soe_regs r) { return (uint32_t)DP8(r, 0xA2) << 16 | r->y; }

static void set_m8(soe_regs r) { r->p = (uint8_t)(r->p | SOE_M); }                          /* SEP #$20 */
static void set_m16(soe_regs r) { r->p = (uint8_t)(r->p & ~SOE_M); }                        /* REP #$20 */
static void lda8(soe_regs r, uint8_t v) { soe_set_a8(r, v); soe_nz8(r, v); }
static void xba(soe_regs r) { r->a = (uint16_t)(r->a << 8 | r->a >> 8); soe_nz8(r, (uint8_t)r->a); }

/* LDA [$9C],y; INY; BNE +; INC $9E; LDY #$8000: the next source byte, the bank stepping at the end of one. Returns
 * whether Y wrapped (the BNE not taken). */
static bool next_source_byte(soe_regs r) {
    lda8(r, soe_bus_read8((uint32_t)DP8(r, 0x9E) << 16 | r->y));
    r->y = (uint16_t)(r->y + 1u);
    soe_nz16(r, r->y);
    if (r->y != 0) return false;
    uint8_t bank = (uint8_t)(DP8(r, 0x9E) + 1u);
    DP8(r, 0x9E) = bank;
    soe_nz8(r, bank);
    r->y = 0x8000u;
    soe_nz16(r, r->y);
    return true;
}

/* CMP $2140 (8-bit) against A's low byte: Z when port 0 echoes it. */
static bool echoed(soe_regs r) {
    soe_cmp8(r, (uint8_t)r->a, soe_io_read8(APU_PORT0));
    return (r->p & SOE_Z) != 0;
}

/* $8C:819E: streams X bytes from [$9C],y (bank $9E) through ports 0-1, each written as one word: the byte above, the
 * running counter below (0 for the first byte), waiting for each echo. Then the counter plus 4, never 0, is the next
 * block's kick value (A's low byte). */
static void stream_block(soe_regs r) {
    if (!next_source_byte(r)) SOE_AT(0x81A8);
    xba(r);
    lda8(r, 0x00u);                                                              /* LDA #$00; BRA $81BF */
    for (;;) {
        set_m16(r);
        soe_io_write16(APU_PORT0, r->a);                                         /* $81C1 STA $2140 (16-bit) */
        set_m8(r);
        do { SOE_AT_LOOP(0x81C6, r); } while (!echoed(r));     /* the recomp may hand the wait to the ROM here */
        SOE_AT(0x81CB);                                                          /* echo seen: past BNE $81C6 */
        r->x = (uint16_t)(r->x - 1u);                                            /* DEX */
        soe_nz16(r, r->x);
        if (r->x == 0) break;
        SOE_AT(0x81AD);
        xba(r);
        if (!next_source_byte(r)) SOE_AT(0x81B8);
        xba(r);                                                                  /* counter below, byte above */
        do { SOE_AT_LOOP(0x81B9, r); } while (!echoed(r));     /* the recomp may hand the wait to the ROM here */
        SOE_AT(0x81BE);                                                          /* past BNE $81B9 */
        lda8(r, (uint8_t)(r->a + 1u));                                           /* INC A */
    }
    do {                                                                         /* CLC; ADC #$04; BEQ $81CE */
        SOE_AT(0x81CE);
        r->p = (uint8_t)(r->p & ~SOE_C);
        soe_set_a8(r, soe_adc8(r, (uint8_t)r->a, 0x04u));
    } while (r->p & SOE_Z);
}

SOE_BIND(spc700_ipl_stream_uploader, 0x8C805B, RTS)
{
    SOE_AT(0x805B);
    const uint8_t saved_p = r->p;                                                /* PHP */
    r->p = (uint8_t)((r->p | SOE_M) & ~SOE_X);                                   /* SEP #$20; REP #$10 */
    const uint16_t saved_0e65 = RAM16(0x0E65);                                   /* LDY $0E65 (16-bit Y) */
    r->y = saved_0e65;
    soe_nz16(r, r->y);
    RAM8(0x0E65) = 0;                                                            /* STZ $0E65 (8-bit) */
    SOE_PUSH(0x8066, saved_0e65);                                                /* PHY */
    lda8(r, (uint8_t)(r->a | 0x80u));                                            /* ORA #$80 */
    DP8(r, 0xA2) = (uint8_t)r->a;
    DP8(r, 0xA1) = 0;
    DP8(r, 0xA0) = 0;
    RAM16(0x0E49) = r->x;
    r->y = r->x;                                                                 /* TXY */
    soe_nz16(r, r->y);
    set_m16(r);

    r->a = soe_bus_read16(desc_at(r));                                           /* LDA [$A0],y: the block count */
    soe_nz16(r, r->a);
    RAM16(0x0E47) = r->a;
    spc700_stream_advance_bank_pointer_short_bind(r);
    RAM16(0x0E49) = r->y;
    DP16(r, 0x9C) = 0;                                                           /* STZ $9C, STZ $9D (16-bit): $9C-$9E */
    DP16(r, 0x9D) = 0;

    r->a = IPL_READY;
    soe_nz16(r, r->a);
    do {                                                                         /* CMP $2140 (16-bit); BNE */
        SOE_AT_LOOP(0x8087, r);
        soe_cmp16(r, r->a, soe_io_read16(APU_PORT0));
    } while (!(r->p & SOE_Z));
    r->a = IPL_FIRST_TOKEN;
    soe_nz16(r, r->a);

    for (;;) {
        SOE_AT(0x808F);
        set_m16(r);
        const uint16_t count = (uint16_t)(RAM16(0x0E47) - 1u);                   /* DEC $0E47 */
        RAM16(0x0E47) = count;
        soe_nz16(r, count);
        set_m8(r);
        if (r->p & SOE_N) { SOE_AT(0x80F3); break; }
        const uint8_t token = (uint8_t)r->a;
        SOE_PUSH(0x8098, token);                                                 /* PHA (8-bit): the kick value */
        set_m16(r);
        r->y = RAM16(0x0E49);
        soe_nz16(r, r->y);
        r->a = soe_bus_read16(desc_at(r));                                       /* the block's length */
        soe_nz16(r, r->a);
        if (r->a == 0) {                                                         /* an empty block: skip its descriptor */
            r->p = (uint8_t)(r->p & ~SOE_C);                                     /* TYA; CLC; ADC #$0007 */
            r->a = soe_adc16(r, r->y, DESC_SKIP);
            if (!(r->p & SOE_C)) {
                SOE_AT(0x80AE);
            } else {
                const uint16_t bank = (uint16_t)(DP16(r, 0xA2) + 1u);            /* INC $A2 (16-bit) */
                DP16(r, 0xA2) = bank;
                r->a = (uint16_t)(r->a | 0x8000u);                               /* ORA #$8000 */
                soe_nz16(r, r->a);
            }
            r->y = r->a;                                                         /* TAY */
            soe_nz16(r, r->y);
            RAM16(0x0E49) = r->y;
            set_m8(r);
            lda8(r, token);                                                      /* PLA */
            continue;                                                            /* JMP $808F */
        }
        SOE_AT(0x80B8);
        r->x = r->a;                                                             /* TAX: bytes to send */
        soe_nz16(r, r->x);
        spc700_stream_advance_bank_pointer_short_bind(r);
        const uint16_t src_offset = soe_bus_read16(desc_at(r));                  /* where the block's bytes start */
        r->a = src_offset;
        soe_nz16(r, r->a);
        SOE_PUSH(0x80BE, src_offset);                                            /* PHA (16-bit) */
        spc700_stream_advance_bank_pointer_short_bind(r);
        set_m8(r);
        lda8(r, soe_bus_read8(desc_at(r)));                                      /* the source bank */
        DP8(r, 0x9E) = (uint8_t)r->a;
        spc700_stream_advance_bank_pointer_bind(r);
        lda8(r, soe_bus_read8(desc_at(r)));
        soe_io_write8(APU_PORT2, (uint8_t)r->a);                                 /* the SPC address, low */
        spc700_stream_advance_bank_pointer_bind(r);
        lda8(r, soe_bus_read8(desc_at(r)));
        soe_io_write8(APU_PORT3, (uint8_t)r->a);                                 /* and high */
        spc700_stream_advance_bank_pointer_bind(r);
        RAM16(0x0E49) = r->y;
        r->y = src_offset;                                                       /* PLY */
        soe_nz16(r, r->y);
        lda8(r, 0x01u);
        soe_io_write8(APU_PORT1, 0x01u);                                         /* a block follows */
        lda8(r, token);                                                          /* PLA */
        soe_io_write8(APU_PORT0, token);
        do { SOE_AT_LOOP(0x80E8, r); } while (!echoed(r));     /* the recomp may hand the wait to the ROM here */
        SOE_AT(0x80ED);                                                          /* past BNE $80E8 */
        stream_block(r);
    }

    r->x = SPC_ENTRY;                                                            /* LDX #$0700 */
    soe_nz16(r, r->x);
    soe_io_write16(APU_PORT2, SPC_ENTRY);
    soe_io_write8(APU_PORT1, 0);                                                 /* no more blocks: run */
    soe_io_write8(APU_PORT0, (uint8_t)r->a);
    do { SOE_AT_LOOP(0x80FF, r); } while (!echoed(r));     /* the recomp may hand the wait to the ROM here */
    lda8(r, 0x01u);
    DP8(r, 0x9F) = 0x01u;
    r->y = saved_0e65;                                                           /* PLY */
    soe_nz16(r, r->y);
    RAM16(0x0E65) = saved_0e65;
    r->p = saved_p;                                                              /* PLP */
}
